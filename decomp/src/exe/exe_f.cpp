// ---------------------------------------------------------------------------
// SpinTires.exe 0x004a0000..0x004bffff (unit exe/exe_f).
//
// Blocked (documented LTCG custom-reg evidence, per PROJECT.md §5.5/§7.2 —
// these read input registers before writing them, which single-TU cl.exe
// never emits for standard C++ ABIs):
//   0x004a6400 (13B) `fstps 0x1c0(%eax)` — %eax is an input (this).
//   0x004a64a0 (12B) `subb %cl, %al` — %cl is a byte input argument.
//   0x004b04c0/0x004b0960/0x004b0980/0x004b0990 (10B) `fstps off(%eax)` —
//       %eax is an input (this).
//   0x004af080/0x004af870 (35B), 0x004afe20 (38B), 0x004af730 (40B),
//   0x004b02d0 (39B), 0x004b0320 (42B), 0x004ba800/0x004bbfe0 (21B),
//   0x004bb4c0 (52B), 0x004bb6a0 (59B), 0x004bc070 (47B), 0x004bc340 (64B),
//   0x004bcd80 (41B, sret in %eax), 0x004bcef0 (62B), 0x004bd960 (66B),
//   0x004be100 (64B), 0x004be4a0 (51B), 0x004be830 (66B), 0x004beb10 (54B):
//       copy/copy_backward helpers with %eax (dst), %ecx (src or count) and
//       %edx (end) all read before write.
//   0x004a0050 (67B): a/b passed in ECX/EDX plus out/t on the stack, but the
//       epilogue is a caller-clean `ret` (cl.exe emits `ret 0x8` for the
//       __fastcall shape) — LTCG-rewritten convention.
//   0x004bece0 (26B, float fabsf): target prologue `push ebp; mov ebp,esp;
//       and esp,-0x8; sub esp,0x8` with the float temp at [esp+0x4]. The
//       round-trip (fld/fabs/fstp/fld) is reproduced under /fp:precise, but
//       the and-aligned frame with an esp-relative temp is an LTCG-backend
//       artifact: 15+ source shapes and flag combos tested (/O1 /O2 /Ox /Od,
//       /fp:precise /fp:strict, /Oy±, /arch:SSE /arch:SSE2, /G5 /G6 /GB /GA,
//       /GL+/LTCG probe) never emit it for a fabsf-shaped cdecl leaf.
// ---------------------------------------------------------------------------

#include "exe/exe_f.h"
#include <math.h>

// ===== simple __fastcall leaves (this-ptr style) ==========================

// FUNCTION: SpinTires.exe 0x004a1680 @FUN_004a1680@4 size=9
extern "C" s32 __fastcall FUN_004a1680(exe_f::Flag1C* self) {
    return self->m_1c == 0;
}

// FUNCTION: SpinTires.exe 0x004a26e0 @FUN_004a26e0@4 size=9
extern "C" s32 __fastcall FUN_004a26e0(exe_f::Flag1C* self) {
    return self->m_1c == 0;
}

// FUNCTION: SpinTires.exe 0x004a6410 @FUN_004a6410@4 size=9
extern "C" s32 __fastcall FUN_004a6410(exe_f::Flag68* self) {
    return self->m_68 != 0;
}

// FUNCTION: SpinTires.exe 0x004bf010 @FUN_004bf010@4 size=9
extern "C" s32 __fastcall FUN_004bf010(exe_f::Flag64* self) {
    return self->m_64 != 0;
}

// FUNCTION: SpinTires.exe 0x004a6490 @FUN_004a6490@4 size=9
extern "C" void* __fastcall FUN_004a6490(exe_f::S_004a6490* self) {
    self->m_0 = 0;
    return self;
}

// FUNCTION: SpinTires.exe 0x004a6cb0 @FUN_004a6cb0@4 size=10
extern "C" s32 __fastcall FUN_004a6cb0(exe_f::Span* self) {
    return (self->m_end - self->m_beg) >> 2;
}

// FUNCTION: SpinTires.exe 0x004a7ae0 @FUN_004a7ae0@4 size=10
extern "C" s32 __fastcall FUN_004a7ae0(exe_f::Span* self) {
    return (self->m_end - self->m_beg) >> 3;
}

// FUNCTION: SpinTires.exe 0x004b1a50 @FUN_004b1a50@4 size=10
extern "C" s32 __fastcall FUN_004b1a50(exe_f::Span* self) {
    return (self->m_end - self->m_beg) >> 5;
}

// FUNCTION: SpinTires.exe 0x004b1cc0 @FUN_004b1cc0@4 size=10
extern "C" s32 __fastcall FUN_004b1cc0(exe_f::Span* self) {
    return (self->m_end - self->m_beg) >> 2;
}

// FUNCTION: SpinTires.exe 0x004b1ed0 @FUN_004b1ed0@4 size=10
extern "C" s32 __fastcall FUN_004b1ed0(exe_f::Span* self) {
    return (self->m_end - self->m_beg) >> 2;
}

// FUNCTION: SpinTires.exe 0x004b3f20 @FUN_004b3f20@4 size=10
extern "C" s32 __fastcall FUN_004b3f20(exe_f::Span* self) {
    return (self->m_end - self->m_beg) >> 4;
}

// FUNCTION: SpinTires.exe 0x004bf970 @FUN_004bf970@4 size=10
extern "C" s32 __fastcall FUN_004bf970(exe_f::Span* self) {
    return (self->m_end - self->m_beg) >> 2;
}

// FUNCTION: SpinTires.exe 0x004bfae0 @FUN_004bfae0@4 size=10
extern "C" s32 __fastcall FUN_004bfae0(exe_f::Span* self) {
    return (self->m_end - self->m_beg) >> 2;
}

// FUNCTION: SpinTires.exe 0x004bfbb0 @FUN_004bfbb0@4 size=10
extern "C" s32 __fastcall FUN_004bfbb0(exe_f::Span* self) {
    return (self->m_end - self->m_beg) >> 2;
}

// FUNCTION: SpinTires.exe 0x004b1ee0 @FUN_004b1ee0@4 size=15
extern "C" s32 __fastcall FUN_004b1ee0(exe_f::Span* self) {
    return ((self->m_end - self->m_beg) & 0xfffffffc) == 0;
}

// ===== pool element-count leaves (thiscall-0 shape) =======================

// FUNCTION: SpinTires.exe 0x004a1e90 @FUN_004a1e90@4 size=31
extern "C" s32 __fastcall FUN_004a1e90(exe_f::Pool* self) {
    s32 beg = self->m_beg;
    if (beg == 0) {
        return 0;
    }
    return (self->m_end - beg) / 80;
}

// FUNCTION: SpinTires.exe 0x004a8ba0 @FUN_004a8ba0@4 size=31
extern "C" s32 __fastcall FUN_004a8ba0(exe_f::Pool* self) {
    s32 beg = self->m_beg;
    if (beg == 0) {
        return 0;
    }
    return (self->m_end - beg) / 88;
}

// FUNCTION: SpinTires.exe 0x004adad0 @FUN_004adad0@4 size=33
extern "C" s32 __fastcall FUN_004adad0(exe_f::Pool* self) {
    s32 beg = self->m_beg;
    if (beg == 0) {
        return 0;
    }
    return (self->m_end - beg) / 56;
}

// FUNCTION: SpinTires.exe 0x004b2be0 @FUN_004b2be0@4 size=31
extern "C" s32 __fastcall FUN_004b2be0(exe_f::Pool* self) {
    s32 beg = self->m_beg;
    if (beg == 0) {
        return 0;
    }
    return (self->m_end - beg) / 96;
}

// FUNCTION: SpinTires.exe 0x004b2db0 @FUN_004b2db0@4 size=31
extern "C" s32 __fastcall FUN_004b2db0(exe_f::Pool* self) {
    s32 beg = self->m_beg;
    if (beg == 0) {
        return 0;
    }
    return (self->m_end - beg) / 84;
}

// FUNCTION: SpinTires.exe 0x004b3170 @FUN_004b3170@4 size=31
extern "C" s32 __fastcall FUN_004b3170(exe_f::Pool* self) {
    s32 beg = self->m_beg;
    if (beg == 0) {
        return 0;
    }
    return (self->m_end - beg) / 144;
}

// FUNCTION: SpinTires.exe 0x004b3340 @FUN_004b3340@4 size=31
extern "C" s32 __fastcall FUN_004b3340(exe_f::Pool* self) {
    s32 beg = self->m_beg;
    if (beg == 0) {
        return 0;
    }
    return (self->m_end - beg) / 100;
}

// FUNCTION: SpinTires.exe 0x004b3530 @FUN_004b3530@4 size=31
extern "C" s32 __fastcall FUN_004b3530(exe_f::Pool* self) {
    s32 beg = self->m_beg;
    if (beg == 0) {
        return 0;
    }
    return (self->m_end - beg) / 52;
}

// FUNCTION: SpinTires.exe 0x004b3fe0 @FUN_004b3fe0@4 size=33
extern "C" s32 __fastcall FUN_004b3fe0(exe_f::Pool* self) {
    s32 beg = self->m_beg;
    if (beg == 0) {
        return 0;
    }
    return (self->m_end - beg) / 28;
}

// FUNCTION: SpinTires.exe 0x004b8620 @FUN_004b8620@4 size=31
extern "C" s32 __fastcall FUN_004b8620(exe_f::Pool* self) {
    s32 beg = self->m_beg;
    if (beg == 0) {
        return 0;
    }
    return (self->m_end - beg) / 52;
}

// FUNCTION: SpinTires.exe 0x004b8870 @FUN_004b8870@4 size=31
extern "C" s32 __fastcall FUN_004b8870(exe_f::Pool* self) {
    s32 beg = self->m_beg;
    if (beg == 0) {
        return 0;
    }
    return (self->m_end - beg) / 24;
}

// FUNCTION: SpinTires.exe 0x004b8980 @FUN_004b8980@4 size=31
extern "C" s32 __fastcall FUN_004b8980(exe_f::Pool* self) {
    s32 beg = self->m_beg;
    if (beg == 0) {
        return 0;
    }
    return (self->m_end - beg) / 52;
}

// FUNCTION: SpinTires.exe 0x004b8a80 @FUN_004b8a80@4 size=31
extern "C" s32 __fastcall FUN_004b8a80(exe_f::Pool* self) {
    s32 beg = self->m_beg;
    if (beg == 0) {
        return 0;
    }
    return (self->m_end - beg) / 100;
}

// FUNCTION: SpinTires.exe 0x004bcbc0 @FUN_004bcbc0@4 size=31
extern "C" s32 __fastcall FUN_004bcbc0(exe_f::Pool* self) {
    s32 beg = self->m_beg;
    if (beg == 0) {
        return 0;
    }
    return (self->m_end - beg) / 96;
}

// ===== __cdecl leaves =====================================================

// FUNCTION: SpinTires.exe 0x004a6340 _FUN_004a6340 size=9
extern "C" s32 __cdecl FUN_004a6340(s32 a, s32 b) {
    return b - a;
}

// FUNCTION: SpinTires.exe 0x004a6350 _FUN_004a6350 size=9
extern "C" s32 __cdecl FUN_004a6350(s32 a, s32 b) {
    return b - a;
}

// FUNCTION: SpinTires.exe 0x004a0170 _FUN_004a0170 size=9
// RELOC: 0x1 DIR32 _g_exe_f_00CCC4D8
extern "C" u8 __cdecl FUN_004a0170(void) {
    return *(u8*)((u8*)g_exe_f_00CCC4D8 + 0x39);
}

// FUNCTION: SpinTires.exe 0x004a6db0 _FUN_004a6db0 size=26
// RELOC: 0x1 DIR32 _g_exe_f_00CCE63C
// RELOC: 0x7 DIR32 _g_exe_f_00CCE638
// RELOC: 0x14 DIR32 _g_exe_f_00CCE63C
extern "C" void __cdecl FUN_004a6db0(void) {
    if (((g_exe_f_00CCE63C - g_exe_f_00CCE638) & 0xfffffffc) != 0) {
        g_exe_f_00CCE63C -= 4;
    }
}

// FUNCTION: SpinTires.exe 0x004a6f00 _FUN_004a6f00 size=15
// RELOC: 0x1 DIR32 _g_exe_f_00CCE5E4
// RELOC: 0x7 DIR32 _g_exe_f_00CCE5E0
extern "C" s32 __cdecl FUN_004a6f00(void) {
    return (g_exe_f_00CCE5E4 - g_exe_f_00CCE5E0) >> 2;
}

// FUNCTION: SpinTires.exe 0x004a7180 _FUN_004a7180 size=15
// RELOC: 0x1 DIR32 _g_exe_f_00CCE654
// RELOC: 0x7 DIR32 _g_exe_f_00CCE650
extern "C" s32 __cdecl FUN_004a7180(void) {
    return (g_exe_f_00CCE654 - g_exe_f_00CCE650) >> 2;
}

// FUNCTION: SpinTires.exe 0x004a73b0 _FUN_004a73b0 size=15
// RELOC: 0x1 DIR32 _g_exe_f_00CCE6A0
// RELOC: 0x7 DIR32 _g_exe_f_00CCE69C
extern "C" s32 __cdecl FUN_004a73b0(void) {
    return (g_exe_f_00CCE6A0 - g_exe_f_00CCE69C) >> 2;
}

// FUNCTION: SpinTires.exe 0x004a73c0 _FUN_004a73c0 size=20
// RELOC: 0x1 DIR32 _g_exe_f_00CCE6A0
// RELOC: 0x7 DIR32 _g_exe_f_00CCE69C
extern "C" s32 __cdecl FUN_004a73c0(void) {
    return ((g_exe_f_00CCE6A0 - g_exe_f_00CCE69C) & 0xfffffffc) == 0;
}

// FUNCTION: SpinTires.exe 0x004a78f0 _FUN_004a78f0 size=30
// RELOC: 0x2 DIR32 _g_exe_f_00CCE624
// RELOC: 0x8 DIR32 _g_exe_f_00CCE620
extern "C" s32 __cdecl FUN_004a78f0(void) {
    return (g_exe_f_00CCE624 - g_exe_f_00CCE620) / 88;
}

// FUNCTION: SpinTires.exe 0x004a8150 _FUN_004a8150 size=24
// RELOC: 0x2 DIR32 _g_exe_f_00CCE5E0
// RELOC: 0xe DIR32 _g_exe_f_00CCE5E8
extern "C" s32 __cdecl FUN_004a8150(void) {
    s32 beg = g_exe_f_00CCE5E0;
    if (beg == 0) {
        return 0;
    }
    return (g_exe_f_00CCE5E8 - beg) >> 2;
}

// FUNCTION: SpinTires.exe 0x004a88d0 _FUN_004a88d0 size=24
// RELOC: 0x2 DIR32 _g_exe_f_00CCE69C
// RELOC: 0xe DIR32 _g_exe_f_00CCE6A4
extern "C" s32 __cdecl FUN_004a88d0(void) {
    s32 beg = g_exe_f_00CCE69C;
    if (beg == 0) {
        return 0;
    }
    return (g_exe_f_00CCE6A4 - beg) >> 2;
}

// FUNCTION: SpinTires.exe 0x004a9f30 _FUN_004a9f30 size=24
// RELOC: 0x2 DIR32 _g_exe_f_00CCE650
// RELOC: 0xe DIR32 _g_exe_f_00CCE658
extern "C" s32 __cdecl FUN_004a9f30(void) {
    s32 beg = g_exe_f_00CCE650;
    if (beg == 0) {
        return 0;
    }
    return (g_exe_f_00CCE658 - beg) >> 2;
}

// FUNCTION: SpinTires.exe 0x004a90f0 _FUN_004a90f0 size=36
// RELOC: 0x1 DIR32 _g_exe_f_00CCE620
// RELOC: 0xc DIR32 _g_exe_f_00CCE628
extern "C" s32 __cdecl FUN_004a90f0(void) {
    s32 beg = g_exe_f_00CCE620;
    if (beg == 0) {
        return 0;
    }
    return (g_exe_f_00CCE628 - beg) / 88;
}

// ===== __fastcall multi-arg ===============================================

// (0x004a0050, 67B, is blocked: it passes a/b in ECX/EDX plus two stack args
// but ends in a caller-clean `ret` — an LTCG-rewritten convention; cl.exe
// emits `ret 0x8` for the __fastcall shape and plain stack args for cdecl.)

// ===== __thiscall methods =================================================

namespace exe_f {

// FUNCTION: SpinTires.exe 0x004a4060 ?lrot@S_004a4060@exe_f@@QAEXPAUTree45@2@@Z size=76
void S_004a4060::lrot(Tree45* tree) {
    S_004a4060* right = m_right;
    m_right = right->m_left;
    if (!right->m_left->m_isNil) {
        right->m_left->m_parent = this;
    }
    right->m_parent = m_parent;
    S_004a4060* head = (S_004a4060*)tree->m_head;
    if (this == head->m_parent) {
        head->m_parent = right;
        right->m_left = this;
        m_parent = right;
        return;
    }
    S_004a4060* parent = m_parent;
    if (this == parent->m_left) {
        parent->m_left = right;
        right->m_left = this;
        m_parent = right;
        return;
    }
    parent->m_right = right;
    right->m_left = this;
    m_parent = right;
}

// FUNCTION: SpinTires.exe 0x004a40b0 ?rrot@S_004a40b0@exe_f@@QAEXPAUTree45@2@@Z size=80
void S_004a40b0::rrot(Tree45* tree) {
    S_004a40b0* left = m_left;
    m_left = left->m_right;
    if (!left->m_right->m_isNil) {
        left->m_right->m_parent = this;
    }
    left->m_parent = m_parent;
    S_004a40b0* head = (S_004a40b0*)tree->m_head;
    if (this == head->m_parent) {
        head->m_parent = left;
        left->m_right = this;
        m_parent = left;
        return;
    }
    S_004a40b0* parent = m_parent;
    if (this == parent->m_right) {
        parent->m_right = left;
        left->m_right = this;
        m_parent = left;
        return;
    }
    parent->m_left = left;
    left->m_right = this;
    m_parent = left;
}

// FUNCTION: SpinTires.exe 0x004abe50 ?lrot@S_004abe50@exe_f@@QAEXPAUTree45@2@@Z size=76
void S_004abe50::lrot(Tree45* tree) {
    S_004abe50* right = m_right;
    m_right = right->m_left;
    if (!right->m_left->m_isNil) {
        right->m_left->m_parent = this;
    }
    right->m_parent = m_parent;
    S_004abe50* head = (S_004abe50*)tree->m_head;
    if (this == head->m_parent) {
        head->m_parent = right;
        right->m_left = this;
        m_parent = right;
        return;
    }
    S_004abe50* parent = m_parent;
    if (this == parent->m_left) {
        parent->m_left = right;
        right->m_left = this;
        m_parent = right;
        return;
    }
    parent->m_right = right;
    right->m_left = this;
    m_parent = right;
}

// FUNCTION: SpinTires.exe 0x004abeb0 ?rrot@S_004abeb0@exe_f@@QAEXPAUTree45@2@@Z size=80
void S_004abeb0::rrot(Tree45* tree) {
    S_004abeb0* left = m_left;
    m_left = left->m_right;
    if (!left->m_right->m_isNil) {
        left->m_right->m_parent = this;
    }
    left->m_parent = m_parent;
    S_004abeb0* head = (S_004abeb0*)tree->m_head;
    if (this == head->m_parent) {
        head->m_parent = left;
        left->m_right = this;
        m_parent = left;
        return;
    }
    S_004abeb0* parent = m_parent;
    if (this == parent->m_right) {
        parent->m_right = left;
        left->m_right = this;
        m_parent = left;
        return;
    }
    parent->m_left = left;
    left->m_right = this;
    m_parent = left;
}

// FUNCTION: SpinTires.exe 0x004a6360 ?set3@S_004a6360@exe_f@@QAEXPBUVecF3@2@@Z size=23
void S_004a6360::set3(const VecF3* src) {
    m_x = src->m_x;
    m_y = src->m_y;
    m_z = src->m_z;
}

// FUNCTION: SpinTires.exe 0x004a6380 ?set3@S_004a6380@exe_f@@QAEXPBUVecF3@2@@Z size=28
void S_004a6380::set3(const VecF3* src) {
    m_x = src->m_x;
    m_y = src->m_y;
    m_z = src->m_z;
    m_w = 0.0f;
}

// FUNCTION: SpinTires.exe 0x004a6460 ?set@S_004a6460@exe_f@@QAEXI@Z size=10
void S_004a6460::set(u32 v) {
    m_8 = v;
}

// FUNCTION: SpinTires.exe 0x004a64e0 ?set@S_004a64e0@exe_f@@QAEXI@Z size=10
void S_004a64e0::set(u32 v) {
    m_8 = v;
}

// FUNCTION: SpinTires.exe 0x004a65b0 ?set@S_004a65b0@exe_f@@QAEXI@Z size=10
void S_004a65b0::set(u32 v) {
    m_1c = v;
}

// FUNCTION: SpinTires.exe 0x004a6470 ?init@S_004a6470@exe_f@@QAEPAU12@II@Z size=32
S_004a6470* S_004a6470::init(u32 a, u32 b) {
    m_f0 = a;
    m_f8 = b;
    m_fc = 0;
    m_f4 = 0xffffffffu;
    return this;
}

// FUNCTION: SpinTires.exe 0x004a64b0 ?init@S_004a64b0@exe_f@@QAEPAU12@E@Z size=33
S_004a64b0* S_004a64b0::init(u8 v) {
    m_f0 = 0;
    m_f4 = v;
    m_f8 = 0;
    m_f6 = 0xff;
    m_f5 = 0x7f;
    return this;
}

// FUNCTION: SpinTires.exe 0x004bed30 ?copy4@S_004bed30@exe_f@@QAEXPBUQuad32@2@@Z size=30
void S_004bed30::copy4(const Quad32* src) {
    m_v[0] = src->m_a[0];
    m_v[1] = src->m_a[1];
    m_v[2] = src->m_a[2];
    m_v[3] = src->m_a[3];
}

// FUNCTION: SpinTires.exe 0x004bf5a0 ?at@S_004bf5a0@exe_f@@QAEPAXHH@Z size=20
void* S_004bf5a0::at(int x, int y) {
    return m_base + (m_w * y + x) * 0x68;
}

// FUNCTION: SpinTires.exe 0x004bf5c0 ?at@S_004bf5c0@exe_f@@QAEPAXHH@Z size=20
void* S_004bf5c0::at(int x, int y) {
    return m_base + (m_w * y + x) * 0x68;
}

// FUNCTION: SpinTires.exe 0x004beca0 ?scale@S_004beca0@exe_f@@QAEXPBM0@Z size=53
void S_004beca0::scale(const float* s, const float* v) {
    float t = *s;
    m_x = t * v[0];
    m_y = v[1] * t;
    m_z = v[2] * t;
    m_w = t * v[3];
}

// FUNCTION: SpinTires.exe 0x004bee20 ?clear@S_004bee20@exe_f@@QAEPAU12@XZ size=20
S_004bee20* S_004bee20::clear() {
    for (u32 i = 0; i < 16; i++) {
        m_a[i] = 0;
        m_a[i + 16] = 0;
    }
    return this;
}

// Residue: target `and esp, 0xfffffff0` vs base `<nop>` (FP/frame/EH: aligned frame).
// FUNCTION: SpinTires.exe 0x004b0560 ?project@S_004b0560@exe_f@@QAEXPBMPAM@Z size=202
// RELOC: 0xbd DIR32 _g_exe_f_00C56D58
// (Target prologue `and esp,-0x10; sub esp,0x20` with esp-relative float temps
// is an LTCG-backend frame not emitted by single-TU cl.exe for this body; the
// instruction sequence matches under /fp:precise with an /Oy- frame.)
#pragma optimize("y", off)
void S_004b0560::project(const float* p, float* out) {
    float dx = p[0] - m_pos[0];
    float dy = p[1] - m_pos[1];
    float dz = p[2] - m_pos[2];
    float cy = dx * m_axis[2] - dz * m_axis[0];
    float cz = dy * m_axis[0] - m_axis[1] * dx;
    out[0] = m_axis[1] * dz - dy * m_axis[2];
    out[1] = cy;
    out[2] = cz;
    out[3] = 0.0f;
    out[0] = m_origin[0] + out[0];
    out[1] = m_origin[1] + cy;
    out[2] = cz + m_origin[2];
    out[3] = m_origin[3] + g_exe_f_00C56D58;
}

// Residue: target `and esp, 0xfffffff0` vs base `<nop>` (FP/frame/EH: aligned frame).
// FUNCTION: SpinTires.exe 0x004b0700 ?project@S_004b0700@exe_f@@QAEXPBMPAM@Z size=211
// RELOC: 0xc6 DIR32 _g_exe_f_00C56D58
void S_004b0700::project(const float* p, float* out) {
    float dx = p[0] - m_pos[0];
    float dy = p[1] - m_pos[1];
    float dz = p[2] - m_pos[2];
    float cy = dx * m_axis[2] - dz * m_axis[0];
    float cz = dy * m_axis[0] - m_axis[1] * dx;
    out[0] = m_axis[1] * dz - dy * m_axis[2];
    out[1] = cy;
    out[2] = cz;
    out[3] = 0.0f;
    out[0] = out[0] + m_origin[0];
    out[1] = m_origin[1] + cy;
    out[2] = cz + m_origin[2];
    out[3] = m_origin[3] + g_exe_f_00C56D58;
}
#pragma optimize("y", on)

} // namespace exe_f
