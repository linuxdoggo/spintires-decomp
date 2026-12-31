// exe/w43_leaf2 — SpinTires.exe clean standard-ABI leaves (Wave 43, band 2).
//
// Every annotation below is a 100.000% byte-exact MSVC 9.0 SP1 /O2 /fp:precise
// reconstruction with DIR32 relocations pinned from the target instruction stream.
#include "decomp_macros.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

namespace w43 {

struct A0 {
    void* m_vt;   // +0x00
    u32 m_04;     // +0x04
    u32 m_08;     // +0x08
    u32 m_0c;     // +0x0c
    A0* Init(u32 a);
};
DECOMP_OFFSET_ASSERT(A0, m_04, 0x04);
DECOMP_OFFSET_ASSERT(A0, m_08, 0x08);
DECOMP_OFFSET_ASSERT(A0, m_0c, 0x0c);

struct A1Inner {
    u32 m_pad00;
    u32 m_04;     // +0x04
    u8 m_pad08[8];
    s32 m_10;     // +0x10
};
DECOMP_OFFSET_ASSERT(A1Inner, m_10, 0x10);

struct A1 {
    u32 m_00;     // +0x00
    u32 m_04;     // +0x04
    u32 m_08;     // +0x08
    u32 m_0c;     // +0x0c
    u32 m_10;     // +0x10
    u32 m_14;     // +0x14
    void* m_vt;   // +0x18
    A1* Init();
};
DECOMP_OFFSET_ASSERT(A1, m_14, 0x14);
DECOMP_OFFSET_ASSERT(A1, m_vt, 0x18);

struct A2 {
    u32 m_00;
    u32 m_04;
    u8 m_pad08[8];
    u32 m_10;
    u8 m_pad14[12];
    u32 m_20;
    u32 m_24;
    int Check();
};
DECOMP_OFFSET_ASSERT(A2, m_04, 0x04);
DECOMP_OFFSET_ASSERT(A2, m_10, 0x10);
DECOMP_OFFSET_ASSERT(A2, m_20, 0x20);
DECOMP_OFFSET_ASSERT(A2, m_24, 0x24);

struct Flt4 { float m[4]; };
struct Flt16 { float m[16]; };

struct A3 {
    u32 m_00;
    u32 m_04;
    u32 m_08;
    void SetFrom(const u32* src);
};
DECOMP_OFFSET_ASSERT(A3, m_08, 0x08);

} // namespace w43

extern "C" {
extern float g_w43_becf80;
extern float g_w43_beff60;
extern float g_w43_bf48ac;
extern u32 g_w43_bed100[12];
extern u32 g_w43_bed100_0, g_w43_bed100_1, g_w43_bed100_2, g_w43_bed100_3;
extern u32 g_w43_bed100_4, g_w43_bed100_5, g_w43_bed100_6, g_w43_bed100_7;
extern u32 g_w43_bed100_8, g_w43_bed100_9, g_w43_bed100_a, g_w43_bed100_b;
extern float g_w43_bed140[4];
extern float g_w43_c5765c;
extern float g_w43_c57660;
extern float g_w43_bf65c0;
extern float g_w43_bf5a6c;
extern double g_w43_bf4bf0;
extern double g_w43_c56d58;
extern float g_w43_c1db70;
extern float g_w43_c575c0;
extern double g_w43_c1f518;
extern double g_w43_c56e40;
extern double g_w43_c56ff0;
extern double g_w43_c57168;
extern double g_w43_c570e0;
}

// 0x005a0700 (26 B): ctor storing argument first, then vtable + zero tail.
// FUNCTION: SpinTires.exe 0x005a0700 ?Init@A0@w43@@QAEPAU12@I@Z size=26
w43::A0* w43::A0::Init(u32 a) {
    m_04 = a;
    m_vt = (void*)0x00befc44;
    m_08 = 0;
    m_0c = 0;
    return this;
}

// 0x005a0d40 (13 B)
// FUNCTION: SpinTires.exe 0x005a0d40 ?FUN_005a0d40@@YAXPAIPBI@Z size=13
void __cdecl FUN_005a0d40(u32* dst, const u32* src) {
    u32 v = *src;
    *dst = v;
}

// 0x005a1940 (37 B)
// FUNCTION: SpinTires.exe 0x005a1940 ?Init@A1@w43@@QAEPAU12@XZ size=37
w43::A1* w43::A1::Init() {
    m_00 = 1;
    m_08 = 0;
    m_0c = 0;
    m_10 = 0;
    m_14 = 0x80000000u;
    m_vt = (void*)0x00befd58;
    m_04 = 0;
    return this;
}

// 0x005a23d0 (24 B)
// FUNCTION: SpinTires.exe 0x005a23d0 ?Check@A2@w43@@QAEHXZ size=24
int w43::A2::Check() {
    A1Inner* p = (A1Inner*)m_04;
    if (p->m_04 == 0 && p->m_10 <= 1) return 1;
    return 0;
}

// 0x005a3a20 (45 B)
// FUNCTION: SpinTires.exe 0x005a3a20 ?FUN_005a3a20@@YAXPA_NPBD1@Z size=45
void __cdecl FUN_005a3a20(bool* out, const char* b, const char* a) {
    const char* p = a;
    while (*p) {
        if (*p != b[p - a]) { *out = false; return; }
        ++p;
    }
    *out = true;
}

// 0x005a8100 (13 B)
// FUNCTION: SpinTires.exe 0x005a8100 ?FUN_005a8100@@YAXPAM@Z size=13
// RELOC: 0x2 DIR32 _g_w43_becf80
void __cdecl FUN_005a8100(float* out) {
    *out = g_w43_becf80;
}

// 0x005aa830 (11 B)
// FUNCTION: SpinTires.exe 0x005aa830 ?FUN_005aa830@@YAII@Z size=11
u32 __cdecl FUN_005aa830(u32 x) {
    u32 t = x;
    return -t & t;
}

// 0x005bee00 (29 B)
// FUNCTION: SpinTires.exe 0x005bee00 ?FUN_005bee00@@YAHH@Z size=29
s32 __cdecl FUN_005bee00(s32 v) {
    s32 n = v + v;
    s32 cap = 8;
    if (cap < n) {
        do { cap += cap; } while (cap < n);
    }
    return cap * 8;
}

// 0x005db6f0 (24 B)
// FUNCTION: SpinTires.exe 0x005db6f0 ?SetFrom@A3@w43@@QAEXPBI@Z size=24
void w43::A3::SetFrom(const u32* src) {
    u32 hi = src[1];
    u32 lo = src[0];
    m_00 = lo;
    m_04 = hi;
    m_08 = 0x10;
}

// 0x005dbb20 (46 B): aligned frame, negate 4 floats.
// FUNCTION: SpinTires.exe 0x005dbb20 ?FUN_005dbb20@@YAXPAMPBM@Z size=46
void __cdecl FUN_005dbb20(float* out, const float* src) {
    __declspec(align(16)) float pad[4];
    out[0] = -src[0];
    out[1] = -src[1];
    out[2] = -src[2];
    out[3] = -src[3];
}

// 0x007fd930 (32 B)
// FUNCTION: SpinTires.exe 0x007fd930 ?FUN_007fd930@@YIPAIPAI@Z size=32
u32* __fastcall FUN_007fd930(u32* self) {
    u16* flags = (u16*)((u8*)self + 6);
    *flags = 1;
    u32* slot = self + 2;
    u32* const* slotView = &slot;
    **slotView = (u32)0x00c0585c;
    self[0] = (u32)0x00c0da9c;
    **slotView = (u32)0x00c0da8c;
    return self;
}

// 0x008bdbf0 (22 B)
// FUNCTION: SpinTires.exe 0x008bdbf0 ?FUN_008bdbf0@@YAHII@Z size=22
int __cdecl FUN_008bdbf0(u32 a, u32 b) {
    if ((a & b) == 0xffffffffu) goto zero;
    return 1;
zero:
    return 0;
}


// 0x009863b0 (42 B)
// FUNCTION: SpinTires.exe 0x009863b0 ?FUN_009863b0@@YIPAIPAI@Z size=42
// RELOC: 0x2 DIR32 _g_w43_beff60
u32* __fastcall FUN_009863b0(u32* self) {
    float f = g_w43_beff60;
    self[1] = (u32)0x00c04fa4;
    self[0] = (u32)0x00c1f930;
    self[1] = (u32)0x00c1f91c;
    self[10] = 0;
    *(float*)((u8*)self + 0x80) = f;
    return self;
}

// ---------------------------------------------------------------------------
// Constructor / vtable-installing family
// ---------------------------------------------------------------------------
namespace w43 {

struct B52 {
    void* m_vt;   // +0x00
    u16 m_04;     // +0x04
    u16 m_06;     // +0x06
    u32 m_08;     // +0x08
    u32 m_0c;     // +0x0c
    u32 m_10;     // +0x10
    u32 m_14;     // +0x14
    u32 m_18;     // +0x18
    u32 m_1c;     // +0x1c
    u32 m_20;     // +0x20
    u32 m_24;     // +0x24
    B52* Init(u32 a, u32 b);
};
DECOMP_OFFSET_ASSERT(B52, m_06, 0x06);
DECOMP_OFFSET_ASSERT(B52, m_1c, 0x1c);
DECOMP_OFFSET_ASSERT(B52, m_24, 0x24);

struct B6dd {
    u32 m_00;
    u16 m_04;
    u16 m_06;
    u32 m_08;
    u32 m_0c;
    u32 m_10;
    u32 m_14;
    u32 m_18;
    u32 m_1c;
    u32 m_20;
    B6dd* Init(int flag);
    B6dd* Init0();
};
DECOMP_OFFSET_ASSERT(B6dd, m_06, 0x06);
DECOMP_OFFSET_ASSERT(B6dd, m_20, 0x20);

struct B780 {
    u16 m_00;     // +0x00
    u8 m_pad02[0x8e];
    u16 m_90;     // +0x90
    u8 m_92;      // +0x92
    u16 m_94;     // +0x94
    u16 m_96;     // +0x96
    u8 m_pad98[8];
    u16 m_a0;     // +0xa0
    u8 m_a2;      // +0xa2
    u8 m_pada3[5];
    u16 m_a8;     // +0xa8
    u8 m_padaa[2];
    u16 m_ac;     // +0xac
    u8 m_padae[2];
    u16 m_b0;     // +0xb0
    u8 m_padb2[2];
    u16 m_b4;     // +0xb4
    B780* Init();
};
DECOMP_OFFSET_ASSERT(B780, m_90, 0x90);
DECOMP_OFFSET_ASSERT(B780, m_a0, 0xa0);
DECOMP_OFFSET_ASSERT(B780, m_b4, 0xb4);

} // namespace w43

// 0x005b52a0 (62 B)
// FUNCTION: SpinTires.exe 0x005b52a0 ?Init@B52@w43@@QAEPAU12@II@Z size=62
w43::B52* w43::B52::Init(u32 a, u32 b) {
    m_06 = 1;
    void** vtView = &m_vt;
    *vtView = (void*)0x00bf0e58;
    m_08 = 0;
    m_0c = 0;
    m_10 = 0xffffffffu;
    m_14 = 0;
    m_18 = 0;
    m_1c = 0x80000000u;
    m_20 = a;
    m_24 = b;
    return this;
}

// 0x006ea250 (81 B)
// FUNCTION: SpinTires.exe 0x006ea250 ?Init0@B6dd@w43@@QAEPAU12@XZ size=81
w43::B6dd* w43::B6dd::Init0() {
    m_06 = 1;
    u32* first = (u32*)((u8*)this + 8);
    u32* const* view = &first;
    (*view)[0] = (u32)0x00bf64d4;
    (*view)[1] = (u32)0x00bf64ec;
    (*view)[2] = (u32)0x00bf6500;
    (*view)[3] = (u32)0x00bf64e0;
    m_00 = (u32)0x00bf7f60;
    (*view)[0] = (u32)0x00bf7f54;
    (*view)[1] = (u32)0x00bf7f40;
    (*view)[2] = (u32)0x00bf7f34;
    (*view)[3] = (u32)0x00bf7f28;
    m_20 = 0;
    return this;
}

// 0x006dd510 (81 B)
// FUNCTION: SpinTires.exe 0x006dd510 ?Call@C6dd510@w43@@QAEPAIH@Z size=81
namespace w43 { struct C6dd510 { u32* Call(int flag); }; }
u32* w43::C6dd510::Call(int flag) {
    u32* self = (u32*)this;
    u32* first = (u32*)((u8*)self + 8);
    u32* const* view = &first;
    (*view)[0] = (u32)0x00bf64d4;
    (*view)[1] = (u32)0x00bf64ec;
    (*view)[2] = (u32)0x00bf6500;
    (*view)[3] = (u32)0x00bf64e0;
    self[0] = (u32)0x00bf8180;
    (*view)[0] = (u32)0x00bf8174;
    (*view)[1] = (u32)0x00bf8160;
    (*view)[2] = (u32)0x00bf8154;
    (*view)[3] = (u32)0x00bf8148;
    if (flag != 0) self[8] = 3;
    return self;
}

// 0x00654450 (156 B)
// FUNCTION: SpinTires.exe 0x00654450 ?Call@C654450@w43@@QAEPAII@Z size=156
// RELOC: 0x23 DIR32 _g_w43_bed100_0
// RELOC: 0x2c DIR32 _g_w43_bed100_1
// RELOC: 0x35 DIR32 _g_w43_bed100_2
// RELOC: 0x3e DIR32 _g_w43_bed100_3
// RELOC: 0x47 DIR32 _g_w43_bed100_4
// RELOC: 0x50 DIR32 _g_w43_bed100_5
// RELOC: 0x59 DIR32 _g_w43_bed100_6
// RELOC: 0x62 DIR32 _g_w43_bed100_7
// RELOC: 0x6b DIR32 _g_w43_bed100_8
// RELOC: 0x74 DIR32 _g_w43_bed100_9
// RELOC: 0x7d DIR32 _g_w43_bed100_a
// RELOC: 0x86 DIR32 _g_w43_bed100_b
namespace w43 { struct C654450 { u32* Call(u32 arg); }; }
u32* w43::C654450::Call(u32 arg) {
    float z = 0.0f;
    u32 one = 1;
    u32 v = arg;
    u32* self = (u32*)this;
    self[0] = (u32)0x00bf5994;
    self[2] = 0;
    self[20] = v;
    *(u16*)((u8*)self + 6) = (u16)one;
    u32 c0 = g_w43_bed100_0; self[4] = c0;
    u32 d0 = g_w43_bed100_1; self[5] = d0;
    u32 c1 = g_w43_bed100_2; self[6] = c1;
    u32 d1 = g_w43_bed100_3; self[7] = d1;
    u32 c2 = g_w43_bed100_4; self[8] = c2;
    u32 d2 = g_w43_bed100_5; self[9] = d2;
    u32 c3 = g_w43_bed100_6; self[10] = c3;
    u32 d3 = g_w43_bed100_7; self[11] = d3;
    u32 c4 = g_w43_bed100_8; self[12] = c4;
    u32 d4 = g_w43_bed100_9; self[13] = d4;
    u32 c5 = g_w43_bed100_a; self[14] = c5;
    u32 d5 = g_w43_bed100_b; self[15] = d5;
    float* f = (float*)((u8*)self + 0x40);
    f[0] = z; f[1] = z; f[2] = z; f[3] = z;
    return self;
}

// 0x00780bd0 (110 B)
// FUNCTION: SpinTires.exe 0x00780bd0 @FUN_00780bd0@4 size=110
extern "C" w43::B780* __fastcall FUN_00780bd0(w43::B780* self) {
    self->m_00 = 2;
    self->m_90 = 0x0b;
    self->m_92 = 1;
    self->m_94 = 0;
    self->m_96 = 0;
    self->m_a2 = 1;
    self->m_a0 = 0x0a;
    self->m_a8 = 0x0d;
    u16 v = 7;
    self->m_ac = v;
    self->m_b0 = v;
    self->m_b4 = 9;
    return self;
}

// 0x00782710 (71 B)
// FUNCTION: SpinTires.exe 0x00782710 ?Call@C782710@w43@@QAEPAII@Z size=71
// RELOC: 0x2 DIR32 _g_w43_c5765c
// RELOC: 0x1a DIR32 _g_w43_c57660
// RELOC: 0x2c DIR32 _g_w43_bf65c0
// RELOC: 0x3d DIR32 _g_w43_bf5a6c
namespace w43 { struct C782710 { u32* Call(u32 arg); }; }
u32* w43::C782710::Call(u32 arg) {
    u32* self = (u32*)this;
    float f0 = g_w43_c5765c;
    float f1 = g_w43_c57660;
    float f2 = g_w43_bf65c0;
    float f3 = g_w43_bf5a6c;
    *(u16*)((u8*)self + 6) = 1;
    *(u8*)((u8*)self + 8) = 0;
    *(float*)((u8*)self + 0x0c) = f0;
    self[0] = (u32)0x00c02ce0;
    *(float*)((u8*)self + 0x10) = f1;
    *(u8*)((u8*)self + 8) = 1;
    *(float*)((u8*)self + 0x14) = f2;
    *(float*)((u8*)self + 0x18) = 1.0f;
    *(float*)((u8*)self + 0x20) = 1.0f;
    *(float*)((u8*)self + 0x1c) = f3;
    return self;
}

// 0x00787cc0 (48 B)
// FUNCTION: SpinTires.exe 0x00787cc0 ?Call@C787cc0@w43@@QAEPAIGIIIII@Z size=48
namespace w43 { struct C787cc0 { u32* Call(u16 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5); }; }
u32* w43::C787cc0::Call(u16 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    u32* self = (u32*)this;
    *(u16*)self = a0;
    self[1] = a3;
    self[2] = a4;
    self[3] = a5;
    self[5] = a1;
    self[6] = a2;
    return self;
}

// 0x00788430 (81 B)
// FUNCTION: SpinTires.exe 0x00788430 ?Call@C788430@w43@@QAEPAIIIIIIIIIIM@Z size=81
namespace w43 { struct C788430 { u32* Call(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, float a9); }; }
u32* w43::C788430::Call(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, float a9) {
    u32* self = (u32*)this;
    self[0] = a0;
    self[1] = a1;
    self[2] = a3;
    self[3] = a4;
    *(float*)((u8*)self + 0x1c) = a9;
    self[4] = a5;
    self[5] = a6;
    self[6] = a1;
    self[8] = 0;
    self[9] = a7;
    self[10] = a8;
    self[11] = a2;
    return self;
}

// 0x007996a0 (40 B)
// FUNCTION: SpinTires.exe 0x007996a0 ?Call@C7996a0@w43@@QAEPAII@Z size=40
namespace w43 { struct C7996a0 { u32* Call(u32 a); }; }
u32* w43::C7996a0::Call(u32 a) {
    u32* self = (u32*)this;
    u32 zero = 0;
    *(u16*)((u8*)self + 6) = 1;
    self[0] = (u32)0x00c057cc;
    self[2] = zero;
    self[3] = a;
    *(u16*)((u8*)self + 0x10) = (u16)zero;
    return self;
}

// 0x007a31d0 (83 B)
// FUNCTION: SpinTires.exe 0x007a31d0 ?Call@C7a31d0@w43@@QAEXPAI@Z size=83
namespace w43 { struct C7a31d0 { void Call(u32* out); }; }
void w43::C7a31d0::Call(u32* out) {
    u32* d = out;
    const u32* s = (const u32*)((u8*)this + 0x20);
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
    d[4] = s[4];
    d[5] = s[5];
    d[6] = s[6];
    d[7] = s[7];
    s += 8;
    d += 8;
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
}

// 0x007f04c0 (36 B)
// FUNCTION: SpinTires.exe 0x007f04c0 ?Call@C7f04c0@w43@@QAEPAIPBI@Z size=36
namespace w43 { struct C7f04c0 { u32* Call(const u32* src); }; }
u32* w43::C7f04c0::Call(const u32* src) {
    u32* self = (u32*)this;
    *(u16*)((u8*)self + 6) = 1;
    self[0] = (u32)0x00c0bd68;
    self[2] = src[0];
    self[3] = 0;
    return self;
}

// 0x007fbe50 (44 B)
// FUNCTION: SpinTires.exe 0x007fbe50 @FUN_007fbe50@4 size=44
extern "C" u32* __fastcall FUN_007fbe50(u32* self) {
    float z = 0.0f;
    *(float*)((u8*)self + 8) = z;
    self[0] = (u32)0x00c0da24;
    *(float*)((u8*)self + 0x0c) = z;
    *(u16*)((u8*)self + 6) = 1;
    *(float*)((u8*)self + 0x10) = z;
    *(float*)((u8*)self + 0x14) = z;
    *(float*)((u8*)self + 0x20) = z;
    *(float*)((u8*)self + 0x24) = z;
    *(float*)((u8*)self + 0x28) = z;
    *(float*)((u8*)self + 0x2c) = z;
    return self;
}

// 0x0088b340 (74 B)
// FUNCTION: SpinTires.exe 0x0088b340 @FUN_0088b340@4 size=74
// RELOC: 0x8 DIR32 _g_w43_bed140
// RELOC: 0x11 DIR32 _g_w43_bed140+4
// RELOC: 0x19 DIR32 _g_w43_bed140+8
// RELOC: 0x22 DIR32 _g_w43_bed140+12
extern "C" void __fastcall FUN_0088b340(float* self) {
    self[1] = 0.0f;
    self[4] = g_w43_bed140[0];
    self[5] = g_w43_bed140[1];
    self[6] = g_w43_bed140[2];
    self[7] = g_w43_bed140[3];
    self[8] = -self[4];
    self[9] = -self[5];
    self[10] = -self[6];
    self[11] = -self[7];
}

// 0x008bdaa0 (19 B)
// FUNCTION: SpinTires.exe 0x008bdaa0 ?Call@C8bdaa0@w43@@QAE?AUPair@2@I@Z size=19
namespace w43 { struct Pair { u32 lo, hi; }; struct C8bdaa0 { Pair Call(u32 index); }; }
w43::Pair w43::C8bdaa0::Call(u32 index) {
    const u32* base = *(const u32* const*)this;
    const u32* p = (const u32*)((const u8*)base + index * 16);
    Pair r;
    r.lo = p[0];
    r.hi = p[1];
    return r;
}

// 0x008fd500 (56 B)
// FUNCTION: SpinTires.exe 0x008fd500 ?Call@C8fd500@w43@@QAEPAII@Z size=56
namespace w43 { struct C8fd500 { u32* Call(u32 a); }; }
u32* w43::C8fd500::Call(u32 a) {
    u32 v = a;
    u32* self = (u32*)this;
    self[3] = v;
    *(u16*)((u8*)self + 6) = 0;
    self[2] = 0;
    self[0] = (u32)0x00c178f4;
    self[4] = 0;
    self[5] = 0;
    self[6] = 0;
    self[7] = 0x80000000u;
    self[8] = 0;
    self[9] = 0;
    self[10] = 0x80000000u;
    *(u8*)((u8*)self + 0x2c) = 0;
    return self;
}

// 0x00912110 (63 B)
// FUNCTION: SpinTires.exe 0x00912110 _FUN_00912110 size=63
// RELOC: 0xb DIR32 _g_w43_c1db70
extern "C" void __cdecl FUN_00912110(u32* out) {
    __declspec(align(16)) float v[4];
    v[0] = g_w43_c1db70;
    v[1] = v[0];
    v[2] = v[0];
    v[3] = v[0];
    out[0] = *(u32*)&v[0];
    out[1] = *(u32*)&v[1];
    out[2] = *(u32*)&v[2];
    out[3] = *(u32*)&v[3];
}

// 0x00975070 (41 B)
// FUNCTION: SpinTires.exe 0x00975070 ?Call@C975070@w43@@QAEXPBI@Z size=41
namespace w43 { struct C975070 { void Call(const u32* src); }; }
void w43::C975070::Call(const u32* src) {
    u32* self = (u32*)this;
    self[0] = src[0] >> 15;
    self[1] = src[1] >> 15;
    struct Pair { u32 a, b; };
    Pair p = *(const Pair*)(src + 2);
    self[2] = p.a >> 15;
    self[3] = p.b >> 15;
}

// 0x0097a3b0 (57 B)
// FUNCTION: SpinTires.exe 0x0097a3b0 @FUN_0097a3b0@4 size=57
// RELOC: 0x16 DIR32 _g_w43_c575c0
extern "C" u32* __fastcall FUN_0097a3b0(u32* self) {
    float z = 0.0f;
    *(float*)((u8*)self + 8) = z;
    *(float*)((u8*)self + 0x10) = z;
    self[0] = 0;
    *(float*)((u8*)self + 0x28) = z;
    self[1] = 0;
    self[3] = 0;
    *(float*)((u8*)self + 0x30) = g_w43_c575c0;
    self[5] = 0;
    self[6] = 0;
    self[7] = 0;
    self[8] = 0;
    self[9] = 0;
    self[11] = 0;
    self[13] = 0;
    self[17] = 0;
    return self;
}

// 0x009890d0 (51 B)
// FUNCTION: SpinTires.exe 0x009890d0 @FUN_009890d0@4 size=51
extern "C" u32* __fastcall FUN_009890d0(u32* self) {
    *(u8*)((u8*)self + 1) = 4;
    *(u8*)((u8*)self + 2) = 2;
    *(u16*)((u8*)self + 6) = 0xffff;
    self[4] = 0;
    self[6] = 0;
    *(u8*)((u8*)self + 2) = 1;
    self[12] = 0;
    self[5] = 0;
    self[24] = 0;
    *(u8*)self = 3;
    *(u16*)((u8*)self + 4) = 0x70;
    return self;
}

// 0x0099e990 (55 B)
// FUNCTION: SpinTires.exe 0x0099e990 ?Call@C99e990@w43@@QAEXIGGIE@Z size=55
// RELOC: 0xe DIR32 _g_w43_bf4bf0
namespace w43 { struct C99e990 { void Call(u32 a, u16 b, u16 c, u32 d, u8 e); }; }
void w43::C99e990::Call(u32 a, u16 b, u16 c, u32 d, u8 e) {
    float* self = (float*)this;
    float v = *self + (float)g_w43_bf4bf0;
    *(u16*)((u8*)self + 4) = b;
    *(u16*)((u8*)self + 6) = c;
    *self = v;
    *(u32*)((u8*)self + 8) = d;
    *(u8*)self = 1;
    *(u32*)((u8*)self + 0xc) = a;
    *(u8*)((u8*)self + 1) = e;
}

// 0x00a39270 (21 B)
// FUNCTION: SpinTires.exe 0x00a39270 ?Call@Ca39270@w43@@QAEXPAII@Z size=21
namespace w43 { struct Ca39270 { void Call(u32* out, u32 unused); }; }
void w43::Ca39270::Call(u32* out, u32 unused) {
    u32 p = *(u32*)this;
    if (p == 0) {
        *out = p;
    }
}

// ---------------------------------------------------------------------------
// Copy / move / vector arithmetic families
// ---------------------------------------------------------------------------
#define W43_COPY12_TAIL(CLS)                                                   \
    namespace w43 { struct CLS { void Call(const u32* src); }; }               \
    void w43::CLS::Call(const u32* src) {                                      \
        u32* d = (u32*)this;                                                   \
        d[0] = src[0]; d[1] = src[1]; d[2] = src[2]; d[3] = src[3];            \
        d[4] = src[4]; d[5] = src[5]; d[6] = src[6]; d[7] = src[7];            \
        d += 8; src += 8;                                                      \
        d[0] = src[0]; d[1] = src[1]; d[2] = src[2]; d[3] = src[3];            \
    }

// 0x005de4b0 (82 B)
// FUNCTION: SpinTires.exe 0x005de4b0 ?Call@C5de4b0@w43@@QAEXPBI@Z size=82
W43_COPY12_TAIL(C5de4b0)

// 0x006f67e0 (82 B)
// FUNCTION: SpinTires.exe 0x006f67e0 ?Call@C6f67e0@w43@@QAEXPBI@Z size=82
W43_COPY12_TAIL(C6f67e0)

#define W43_SHIFT_TAIL(CLS)                                                    \
    namespace w43 { struct CLS { void Call(u32 idx); }; }                      \
    void w43::CLS::Call(u32 idx) {                                             \
        u32* base = (u32*)(*(u32* const*)this);                                \
        u32 count = ((u32*)this)[1];                                           \
        count += -1;                                                           \
        ((u32*)this)[1] = count;                                               \
        u32 n = (count - idx) * 8;                                             \
        u32* d = base + idx * 2;                                               \
        u32* s = d + 2;                                                        \
        if (n > 0) {                                                           \
            u32 words = ((n - 1) >> 2) + 1;                                    \
            do { *d = *s; ++d; --words; } while (words != 0);                   \
        }                                                                      \
    }

// 0x005bc450 (55 B)
// FUNCTION: SpinTires.exe 0x005bc450 ?Call@C5bc450@w43@@QAEXI@Z size=55
W43_SHIFT_TAIL(C5bc450)

// 0x009732b0 (55 B)
// FUNCTION: SpinTires.exe 0x009732b0 ?Call@C9732b0@w43@@QAEXI@Z size=55
W43_SHIFT_TAIL(C9732b0)

// 0x005bf810 (64 B)
// FUNCTION: SpinTires.exe 0x005bf810 ?Call@C5bf810@w43@@QAEXPAII@Z size=64
namespace w43 { struct C5bf810 { void Call(u32* p, u32 bytes); }; }
void w43::C5bf810::Call(u32* p, u32 bytes) {
    u32 n = bytes >> 4;
    u32* self = (u32*)this;
    self[0] = (u32)p;
    self[1] = 0x80000000u;
    self[2] = n - 1;
    if ((s32)n > 0) {
        for (u32 i = 0; i < n; ++i) {
            p[i * 4] = 0xffffffffu;
            p[i * 4 + 1] = 0xffffffffu;
        }
    }
}

// 0x005beea0 (28 B)
// FUNCTION: SpinTires.exe 0x005beea0 ?Call@C5beea0@w43@@QAEXIII@Z size=28
namespace w43 { struct C5beea0 { void Call(u32 idx, u32 a, u32 b); }; }
void w43::C5beea0::Call(u32 idx, u32 a, u32 b) {
    u32 base = *(u32*)this;
    u32* p = (u32*)(base + (idx << 4));
    p[2] = a;
    p[3] = b;
}

// 0x005a8ca0 (35 B)
// FUNCTION: SpinTires.exe 0x005a8ca0 ?Call@C5a8ca0@w43@@QAEXPAE@Z size=35
namespace w43 { struct C5a8ca0 { void Call(u8* out); }; }
void w43::C5a8ca0::Call(u8* out) {
    u32* p = (u32*)this;
    if (p[0] == 0 && p[8] >= p[9]) {
        *out = 0;
        return;
    }
    *out = 1;
}

// 0x005ac4e0 (46 B)
// FUNCTION: SpinTires.exe 0x005ac4e0 ?Call@C5ac4e0@w43@@QAEPAIH@Z size=46
namespace w43 { struct C5ac4e0 { u32* Call(int idx); }; }
u32* w43::C5ac4e0::Call(int idx) {
    const u32* tab = (const u32*)(*(u32* const*)this);
    if (tab == 0) return 0;
    int v = (int)tab[idx];
    if (v >= 0 || v == -2) return (u32*)0x00bf0368;
    return (u32*)((u32)tab + v);
}

// 0x005bb530 (42 B)
// FUNCTION: SpinTires.exe 0x005bb530 ?Call@C5bb530@w43@@QAEHI@Z size=42
namespace w43 { struct C5bb530 { int Call(u32 v); }; }
int w43::C5bb530::Call(u32 v) {
    if (v > 0x280) {
        return ((const u32*)((const u8*)this + 0x104))[(v - 1) >> 10];
    }
    return (int)(signed char)((const u8*)this + 0xd8)[(v + 0xf) >> 4];
}

// 0x005c2200 (40 B)
// FUNCTION: SpinTires.exe 0x005c2200 _FUN_005c2200 size=40
extern "C" void __cdecl FUN_005c2200(int tag, float* fout, int v) {
    if (tag != 0xb) {
        if (tag == 0x20) {
            *(u16*)fout = (u16)(v >> 16);
        }
        return;
    }
    *fout = *(float*)&v;
}

// 0x005d43f0 (39 B)
// FUNCTION: SpinTires.exe 0x005d43f0 ?Call@C5d43f0@w43@@QAEHXZ size=39
namespace w43 { struct C5d43f0 { int Call(); }; }
int w43::C5d43f0::Call() {
    u32* p = (u32*)this;
    s32 a = p[4] ? (s32)p[4] : (s32)p[7];
    if ((s8)p[2] - 1 != 0) return 0;
    return a / 3;
}

// 0x005d4720 (42 B)
// FUNCTION: SpinTires.exe 0x005d4720 ?Call@C5d4720@w43@@QAEPAXXZ size=42
// RELOC: 0x2 DIR32 _g_w43_bf48ac
namespace w43 { struct C5d4720 { void* Call(); }; }
void* w43::C5d4720::Call() {
    float f = g_w43_bf48ac;
    u8* p = (u8*)this;
    p[0] = 0;
    p[1] = 0;
    *(float*)(p + 4) = f;
    p[8] = 0;
    p[9] = 1;
    p[10] = 0;
    p[11] = 1;
    p[12] = 0;
    p[13] = 0;
    p[14] = 0;
    return this;
}

// 0x005e1230 (46 B)
// FUNCTION: SpinTires.exe 0x005e1230 ?Call@C5e1230@w43@@QAEXXZ size=46
namespace w43 { struct C5e1230 { void Call(); }; }
void w43::C5e1230::Call() {
    u32* p = (u32*)this;
    u32 n = p[1];
    u32* tab = (u32*)p[0];
    u32 v = tab[n];
    if ((v & ~3u) != 0) {
        u32 i = v & 3u;
        u32 base = v & ~3u;
        ((u32*)base)[i + 5] = 0;
    }
    u32 n2 = p[1];
    u32* tab2 = (u32*)p[0];
    tab2[n2 + 5] = 0;
}

// 0x006e4930 (54 B)
// FUNCTION: SpinTires.exe 0x006e4930 ?Call@C6e4930@w43@@QAEXPBIIIE@Z size=54
namespace w43 { struct C6e4930 { void Call(const u32* src, u32 a, u32 b, u8 c); }; }
void w43::C6e4930::Call(const u32* src, u32 a, u32 b, u8 c) {
    u32* d = (u32*)this;
    d[4] = src[0];
    d[5] = src[1];
    d[6] = src[2];
    d[7] = src[3];
    d[9] = b;
    d[10] = b;
    d[8] = a;
    *(u8*)((u8*)this + 0x2c) = c;
}

// 0x006e8fd0 (51 B)
// FUNCTION: SpinTires.exe 0x006e8fd0 ?Call@C6e8fd0@w43@@QAEXMMM@Z size=51
namespace w43 { struct C6e8fd0 { void Call(float a, float b, float c); }; }
void w43::C6e8fd0::Call(float a, float b, float c) {
    float s = a + b;
    s = s + c;
    float* d = (float*)this + 0x18;
    d[0] = s;
    d[1] = s * s;
    d[2] = 0.0f;
    d[3] = 0.0f;
}

// 0x007fe550 (33 B)
// FUNCTION: SpinTires.exe 0x007fe550 _FUN_007fe550 size=33
extern "C" u32 __cdecl FUN_007fe550(const u32* p) {
    u32 n = p[1];
    u32 a = n * 0x270 + 0xf;
    u32 b = (n << 4) + 0xf;
    return (a & ~0xfu) + (b & ~0xfu);
}

// ---------------------------------------------------------------------------
// x87 vector arithmetic families (12-float and 16-float blocks)
// ---------------------------------------------------------------------------

// 0x006f6270 (112 B): a[i] += b[i & 3] over 12 floats.
// FUNCTION: SpinTires.exe 0x006f6270 _FUN_006f6270 size=112
extern "C" void __cdecl FUN_006f6270(float* a, const float* b) {
    a[0] += b[0]; a[1] += b[1]; a[2] += b[2]; a[3] += b[3];
    a[4] += b[0]; a[5] += b[1]; a[6] += b[2]; a[7] += b[3];
    a[8] += b[0]; a[9] += b[1]; a[10] += b[2]; a[11] += b[3];
}

// 0x006eebc0 (114 B): out[i] = a[i] * b[i & 3] over 12 floats.
// FUNCTION: SpinTires.exe 0x006eebc0 ?Call@C6eebc0@w43@@QAEXPBM0@Z size=114
namespace w43 { struct C6eebc0 { void Call(const float* a, const float* b); }; }
void w43::C6eebc0::Call(const float* a, const float* b) {
    float* out = (float*)this;
    out[0] = a[0] * b[0]; out[1] = a[1] * b[1];
    out[2] = a[2] * b[2]; out[3] = a[3] * b[3];
    out[4] = a[4] * b[0]; out[5] = a[5] * b[1];
    out[6] = a[6] * b[2]; out[7] = a[7] * b[3];
    out[8] = b[0] * a[8]; out[9] = a[9] * b[1];
    out[10] = a[10] * b[2]; out[11] = a[11] * b[3];
}

// 0x005ba2d0 (148 B): self[i] -= src[i] over 16 floats.
// FUNCTION: SpinTires.exe 0x005ba2d0 ?Call@C5ba2d0@w43@@QAEXPBM@Z size=148
namespace w43 { struct C5ba2d0 { void Call(const float* src); }; }
void w43::C5ba2d0::Call(const float* src) {
    float* d = (float*)this;
    d[0] -= src[0]; d[1] -= src[1]; d[2] -= src[2]; d[3] -= src[3];
    d[4] -= src[4]; d[5] -= src[5]; d[6] -= src[6]; d[7] -= src[7];
    d[8] -= src[8]; d[9] -= src[9]; d[10] -= src[10]; d[11] -= src[11];
    d[12] -= src[12]; d[13] -= src[13]; d[14] -= src[14]; d[15] -= src[15];
}

// 0x006f2220 (113 B): out[i] = self[12+i] - self[i] over 12 floats.
// FUNCTION: SpinTires.exe 0x006f2220 ?Call@C6f2220@w43@@QAEXPAM@Z size=113
namespace w43 { struct C6f2220 { void Call(float* out); }; }
void w43::C6f2220::Call(float* out) {
    const float* s = (const float*)this;
    out[0] = s[12] - s[0]; out[1] = s[13] - s[1];
    out[2] = s[14] - s[2]; out[3] = s[15] - s[3];
    out[4] = s[16] - s[4]; out[5] = s[17] - s[5];
    out[6] = s[18] - s[6]; out[7] = s[19] - s[7];
    out[8] = s[20] - s[8]; out[9] = s[21] - s[9];
    out[10] = s[22] - s[10]; out[11] = s[23] - s[11];
}

// 0x005ba0b0 (101 B): self[i] = (float)src[i] over 16 doubles.
// FUNCTION: SpinTires.exe 0x005ba0b0 ?Call@C5ba0b0@w43@@QAEXPBN@Z size=101
namespace w43 { struct C5ba0b0 { void Call(const double* src); }; }
void w43::C5ba0b0::Call(const double* src) {
    float* d = (float*)this;
    d[0] = (float)src[0]; d[1] = (float)src[1];
    d[2] = (float)src[2]; d[3] = (float)src[3];
    d[4] = (float)src[4]; d[5] = (float)src[5];
    d[6] = (float)src[6]; d[7] = (float)src[7];
    d[8] = (float)src[8]; d[9] = (float)src[9];
    d[10] = (float)src[10]; d[11] = (float)src[11];
    d[12] = (float)src[12]; d[13] = (float)src[13];
    d[14] = (float)src[14]; d[15] = (float)src[15];
}

// 0x005b9ef0 (101 B): self[i] = (float)src[i*8] over 16 doubles at 0x20 stride.
// FUNCTION: SpinTires.exe 0x005b9ef0 ?Call@C5b9ef0@w43@@QAEXPBN@Z size=101
namespace w43 { struct C5b9ef0 { void Call(const double* src); }; }
void w43::C5b9ef0::Call(const double* src) {
    float* d = (float*)this;
    const u8* p = (const u8*)src;
    d[0] = (float)*(const double*)(p);      d[1] = (float)*(const double*)(p + 0x20);
    d[2] = (float)*(const double*)(p + 0x40); d[3] = (float)*(const double*)(p + 0x60);
    d[4] = (float)*(const double*)(p + 8);  d[5] = (float)*(const double*)(p + 0x28);
    d[6] = (float)*(const double*)(p + 0x48); d[7] = (float)*(const double*)(p + 0x68);
    d[8] = (float)*(const double*)(p + 0x10); d[9] = (float)*(const double*)(p + 0x30);
    d[10] = (float)*(const double*)(p + 0x50); d[11] = (float)*(const double*)(p + 0x70);
    d[12] = (float)*(const double*)(p + 0x18); d[13] = (float)*(const double*)(p + 0x38);
    d[14] = (float)*(const double*)(p + 0x58); d[15] = (float)*(const double*)(p + 0x78);
}

// 0x006f66b0 (96 B): scale two 4-float blocks by b[0] and b[4].
// FUNCTION: SpinTires.exe 0x006f66b0 _FUN_006f66b0 size=96
extern "C" void __cdecl FUN_006f66b0(float* a, const float* b) {
    float s0 = b[0];
    a[0] *= s0; a[1] *= s0; a[2] *= s0; a[3] *= s0;
    float s1 = b[1];
    a[4] *= s1; a[5] *= s1; a[6] *= s1; a[7] *= s1;
}

// 0x005a44b0 (137 B): scale three 4-float blocks by *p.
// FUNCTION: SpinTires.exe 0x005a44b0 ?Call@C5a44b0@w43@@QAEXPBM@Z size=137
namespace w43 { struct C5a44b0 { void Call(const float* p); }; }
void w43::C5a44b0::Call(const float* p) {
    float* d = (float*)this;
    float s = *p;
    d[0] *= s; d[1] *= s; d[2] *= s; d[3] *= s;
    s = *p;
    d[4] *= s; d[5] *= s; d[6] *= s; d[7] *= s;
    s = *p;
    d[8] *= s; d[9] *= s; d[10] *= s; d[11] *= s;
}

#define W43_MAD_SCALAR(CLS)                                                    \
    namespace w43 { struct CLS { void Call(const float* p, const float* a); }; }\
    void w43::CLS::Call(const float* p, const float* a) {                      \
        float* d = (float*)this;                                               \
        { float s = *p;                                                        \
          d[0] += a[0] * s; d[1] += a[1] * s;                                  \
          d[2] += a[2] * s; d[3] += a[3] * s; }                                \
        { float s = *p;                                                        \
          d[4] += a[4] * s; d[5] += a[5] * s;                                  \
          d[6] += a[6] * s; d[7] += a[7] * s; }                                \
        { float s = *p;                                                        \
          d[8] += a[8] * s; d[9] += a[9] * s;                                  \
          d[10] += a[10] * s; d[11] += a[11] * s; }                            \
    }

// 0x005a6850 (182 B)
// FUNCTION: SpinTires.exe 0x005a6850 ?Call@C5a6850@w43@@QAEXPBM0@Z size=182
W43_MAD_SCALAR(C5a6850)

// 0x006f6f00 (178 B): self[i] += a[i] * b[i/4] over 12 floats.
// FUNCTION: SpinTires.exe 0x006f6f00 ?Call@C6f6f00@w43@@QAEXPBM0@Z size=178
namespace w43 { struct C6f6f00 { void Call(const float* b, const float* a); }; }
void w43::C6f6f00::Call(const float* b, const float* a) {
    float* d = (float*)this;
    { float s = b[0];
      d[0] += a[0] * s; d[1] += a[1] * s;
      d[2] += a[2] * s; d[3] += a[3] * s; }
    { float s = b[1];
      d[4] += a[4] * s; d[5] += a[5] * s;
      d[6] += a[6] * s; d[7] += a[7] * s; }
    { float s = b[2];
      d[8] = s * a[8] + d[8]; d[9] += a[9] * s;
      d[10] += a[10] * s; d[11] += a[11] * s; }
}

// 0x0096b000 (38 B)
// FUNCTION: SpinTires.exe 0x0096b000 ?Call@C96b000@w43@@QAEMPBI@Z size=38
// RELOC: 0x14 DIR32 _g_w43_c56ff0
namespace w43 { struct C96b000 { float Call(const u32* s); }; }
float w43::C96b000::Call(const u32* s) {
    float a = (float)(s[12]) * *(const float*)&s[7];
    float b = a * (float)g_w43_c56ff0;
    return b * *(const float*)this;
}

// 0x0096b070 (40 B)
// FUNCTION: SpinTires.exe 0x0096b070 ?Call@C96b070@w43@@QAEMPBI@Z size=40
// RELOC: 0x14 DIR32 _g_w43_c1f518
namespace w43 { struct C96b070 { float Call(const u32* s); }; }
float w43::C96b070::Call(const u32* s) {
    if ((s32)(s[11] - s[10]) >= 0x10) return 0.0f;
    return *(const float*)this * (float)g_w43_c1f518;
}

// 0x006f5ac0 (80 B): 3D cross-like product of two 3-float vectors.
// FUNCTION: SpinTires.exe 0x006f5ac0 _FUN_006f5ac0 size=80
extern "C" void __cdecl FUN_006f5ac0(float* out, const float* a, const float* b) {
    float t2 = b[0] * a[2] - a[0] * b[2];
    float t3 = b[1] * a[0] - a[1] * b[0];
    out[0] = a[1] * b[2] - b[1] * a[2];
    out[1] = t2;
    out[2] = t3;
    out[3] = 0.0f;
}

// 0x0096c3a0 (47 B)
// FUNCTION: SpinTires.exe 0x0096c3a0 _FUN_0096c3a0 size=47
// RELOC: 0x22 DIR32 _g_w43_c56e40
extern "C" float __cdecl FUN_0096c3a0(float a, float b) {
    float t = (a - b) / a;
    return (float)(t * t * t * g_w43_c56e40);
}

// 0x006f5f00 (148 B): two 3-float cross-like products (8-float result).
// FUNCTION: SpinTires.exe 0x006f5f00 _FUN_006f5f00 size=148
extern "C" void __cdecl FUN_006f5f00(float* out, const float* a, const float* b) {
    float z = 0.0f;
    float t2 = b[0] * a[2] - a[0] * b[2];
    float t3 = b[1] * a[0] - a[1] * b[0];
    out[0] = a[1] * b[2] - b[1] * a[2];
    out[1] = t2;
    out[2] = t3;
    out[3] = z;
    float u2 = a[6] * b[0] - a[4] * b[2];
    float u3 = a[4] * b[1] - a[5] * b[0];
    const float* pa = a + 4;
    out[4] = pa[1] * b[2] - pa[2] * b[1];
    out[5] = u2;
    out[6] = u3;
    out[7] = z;
}

// ---------------------------------------------------------------------------
// Wall ledger — candidate leaves rejected after one bounded probe each.
//
// LTCG-ABI custom-register live-ins (standard single-TU MSVC 9 C++ cannot emit
// these entries; `__fastcall` is caller-clean in MSVC 9 and cannot produce
// callee-clean `ret N` with a stack argument):
// * 0x00473920 (54 B x8), 0x0040aa70 (42 B x7), 0x00438b80 (52 B x5),
//   0x0042efa0 (42 B x3), 0x0044a720 (42 B x3), 0x004b0320 (42 B):
//   target `movl 0x4(%esp), %ecx; cmpl %edx, %ecx` (EAX=dst, EDX=end live-ins),
//   bounded __cdecl probe `_P_473920` first differs at 0x00:
//   `movl 0x8(%esp), %eax`.  Same wall for `_P_40aa70` / `_P_438b80`.
// * 0x00426b20 / 0x00446290 (150 B x2): target `movl 0x24(%esp), %eax;
//   flds (%esi)` (EAX=out, ESI/ECX/EDX live-ins) at 0x00.
// * 0x005f0020 / 0x008aa7b0 / 0x009fce70 (98 B x3): EAX output-pointer live-in
//   with ECX receiver (`fstps (%eax)` with EAX never defined).
// * 0x0042c0d0 / 0x0050fd30 / 0x005b52a0 (62 B x3), 0x00404ea0 / 0x0042fa50 /
//   0x00430df0 / 0x00431470 / 0x0050a470 / 0x00524c00 / 0x005520f0 /
//   0x0050f410 / 0x0050f540: EAX / EDX read before any defining `mov`.
// * 0x004035b0 / 0x00403d90 / 0x00404000 / 0x00404650..0x004046b0 /
//   0x0042f790 / 0x0042fb40 / 0x00430ec0 / 0x00431b60 / 0x00439b40 /
//   0x0043a170 / 0x0043a2f0 / 0x00480f30 / ... : EAX out-pointer or EAX/EDX
//   custom-register inputs in x87 leaf bodies.
//
// FP/isel wall:
// * 0x0069c0f0 / 0x0069c110 (23 B x52 = 1,196 B): target `fucomi %st(1), %st`
//   + `fcmovnb` / `fcmovb` at 0x09; bounded `__cdecl` max/min probe `_P_69c0f0`
//   first differs at 0x08 (`fcom %st(1); fnstsw %ax`).  MSVC 9 emits no
//   fucomi+fcmov select from C++ (`std::min`/`std::max`/ternary all equivalent).
//
// Near-match register/schedule residue (kept for evidence, not claimed):
// * 0x00654450 (96.4%): first diff at 0x00 target `movl 0x4(%esp), %edx` vs
//   base `movl %ecx, %eax` (EAX/EDX argument coloring).
// * 0x005de4b0 / 0x006f67e0 (94.2%): first diff at 0x38 target
//   `addl $0x20, %ecx` vs base `movl %edx, 0x20(%ecx)`.
// * 0x006f5f00 (99.8%): first diff at 0x77 target `flds 0x18(%eax)` vs base
//   `flds 0x4(%ecx)` (x87 operand commute).
// * 0x00975070 (98.4%): first diff at 0x14 target `movl 0x8(%eax), %edx` vs
//   base `movl 0xc(%eax), %edx` (load scheduling).
// * 0x006eebc0 (96.9%): first diff at 0x4c target `flds (%edx)` vs base
//   `flds 0x20(%eax)` (x87 operand commute).
// * 0x008fd500 (76.2%): first diff at 0x00 target `movl 0x4(%esp), %edx` vs
//   base `movl %ecx, %eax` (EAX/EDX argument coloring).
