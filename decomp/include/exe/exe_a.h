#pragma once

#include "decomp_macros.h"

// ---------------------------------------------------------------------------
// SpinTires.exe 0x00400000..0x0041ffff clean ABI leaves (first exe unit).
// Compiled with no_sse2 (the whole range is x87-heavy for FP code).
// SpinTires.exe has no PE .reloc section: every data reference (global,
// string, vtable, float constant) is pinned with an explicit
// `// RELOC: <off> DIR32 <symbol>` annotation in exe_a.cpp; the extern
// globals below are declared so the base object emits the matching DIR32.
// ---------------------------------------------------------------------------

extern "C" {
extern u32 g_exe_00c9d034;    // 0x00c9d034 (0x00403b10)
extern u32 g_exe_00bece58;    // 0x00bece58 hkBaseObject vtable (0x00404570)
extern u32 g_exe_00bece60;    // 0x00bece60 hkReferencedObject vtable (0x00404540)
extern float g_exe_00becf90;  // 0x00becf90 = 0.0f (0x0040b510)
extern float g_exe_00becfa0;  // 0x00becfa0 = 1.0f (0x0040b6f0)
// 0x00bed130: identity quaternion {0,0,0,1} const block (0x0040b0c0/0x0040b0f0)
struct Quat4 { u32 a; u32 b; u32 c; u32 d; };
extern Quat4 g_exe_00bed130;
extern double g_exe_00c56e88; // 0x00c56e88 = 1e-4 double (0x0040c140)
extern double g_exe_00c56d58; // 0x00c56d58 = 0.0 double (0x40b4c0/0x40b370/0x403c90/0x403cd0)
extern u8* g_exe_00ccc4ac;    // 0x00ccc4ac state base ptr (0x0040c8f0/0x0040c900/0x0040c930/0x0040c940)
extern u32 g_exe_00ccf328;    // 0x00ccf328 (0x00418800, 0x0041f6c0, 0x00412a20)
extern u32 g_exe_00ccf324;    // 0x00ccf324 (0x0041f6c0, 0x00412a20)
extern u32 g_exe_00ccf320;    // 0x00ccf320 (0x00412a20)
extern s32* g_exe_00ccefa4;   // 0x00ccefa4 id array (0x0040fd50)
extern s32 g_exe_00ccefa8;     // 0x00ccefa8 id count (0x0040fd50)
extern u32* g_exe_00ccd408;  // 0x00ccd408 (0x00415750/0x00415760)
extern u32* g_exe_00ccd488;  // 0x00ccd488 (0x00416230/0x00416240)
extern u32* g_exe_00ccd4a8;  // 0x00ccd4a8 (0x00416390/0x004163a0)
extern s32 g_exe_00ccd67c;    // 0x00ccd67c (0x00412830)
extern s32 g_exe_00ccd678;    // 0x00ccd678 (0x00412830)
extern s32 g_exe_00ccd680;    // 0x00ccd680 (0x00418500)
extern s32 g_exe_00ccd660;    // 0x00ccd660 vector begin (0x00410050)
extern s32 g_exe_00ccd664;    // 0x00ccd664 vector end (0x00410050)
extern s32 g_exe_00ccd434;    // 0x00ccd434 begin (0x00410cd0)
extern s32 g_exe_00ccd438;    // 0x00ccd438 end (0x00410cd0)
extern s32 g_exe_00ccd4bc;    // 0x00ccd4bc begin (0x00411350)
extern s32 g_exe_00ccd4c0;    // 0x00ccd4c0 end (0x00411350)
extern s32 g_exe_00ccd514;    // 0x00ccd514 begin (0x00411610, 0x004169d0)
extern s32 g_exe_00ccd518;    // 0x00ccd518 end (0x00411610)
extern s32 g_exe_00ccd51c;    // 0x00ccd51c end (0x004169d0)
extern s32 g_exe_00ccd5a0;    // 0x00ccd5a0 begin (0x00411930, 0x00416fe0)
extern s32 g_exe_00ccd5a4;    // 0x00ccd5a4 end (0x00411930)
extern s32 g_exe_00ccd5a8;    // 0x00ccd5a8 end (0x00416fe0)
extern s32 g_exe_00ccd5b8;    // 0x00ccd5b8 begin (0x00411b40, 0x004172e0)
extern s32 g_exe_00ccd5bc;    // 0x00ccd5bc end (0x00411b40)
extern s32 g_exe_00ccd5c0;    // 0x00ccd5c0 end (0x004172e0)
extern s32 g_exe_00ccd5d0;    // 0x00ccd5d0 begin (0x00411d50, 0x00411d70, 0x004175e0)
extern s32 g_exe_00ccd5d4;    // 0x00ccd5d4 end (0x00411d50, 0x00411d70)
extern s32 g_exe_00ccd5d8;    // 0x00ccd5d8 end (0x004175e0)
extern s32 g_exe_00ccd5e8;    // 0x00ccd5e8 begin (0x00411f90, 0x004178e0)
extern s32 g_exe_00ccd5ec;    // 0x00ccd5ec end (0x00411f90)
extern s32 g_exe_00ccd5f0;    // 0x00ccd5f0 end (0x004178e0)
extern s32 g_exe_00ccd600;    // 0x00ccd600 begin (0x004121a0, 0x00417be0)
extern s32 g_exe_00ccd604;    // 0x00ccd604 end (0x004121a0)
extern s32 g_exe_00ccd608;    // 0x00ccd608 end (0x00417be0)
extern s32 g_exe_00ccd618;    // 0x00ccd618 begin (0x004123b0, 0x00417f30)
extern s32 g_exe_00ccd61c;    // 0x00ccd61c end (0x004123b0)
extern s32 g_exe_00ccd620;    // 0x00ccd620 end (0x00417f30)
extern s32 g_exe_00ccd630;    // 0x00ccd630 begin (0x004125c0, 0x00418270, 0x004182d0)
extern s32 g_exe_00ccd634;    // 0x00ccd634 end (0x004125c0, 0x00418270, 0x004182d0)
extern s32 g_exe_00ccd638;    // 0x00ccd638 end (0x00418270)
}

namespace exe_a {

// 0x00404a20: byte field at +0x00, byte arg forced into CL (ECX clobber).
struct S4a20 {
    u8 m_c;                   // +0x00
    void* Set(u8 c);
};
DECOMP_OFFSET_ASSERT(S4a20, m_c, 0x00);

// 0x00405c00: byte field at +0x00, byte arg in AL.
struct S5c00 {
    u8 m_c;                   // +0x00
    void Set(u8 c);
};
DECOMP_OFFSET_ASSERT(S5c00, m_c, 0x00);

// 0x0040b2a0: float at +0x00, float* arg (loaded into ECX, ECX clobber).
struct Sb2a0 {
    float m_f;                // +0x00
    Sb2a0* Set(float* p);
};
DECOMP_OFFSET_ASSERT(Sb2a0, m_f, 0x00);

// 0x0040b560: float at +0x00; *out = -m_f.
struct Sb560 {
    float m_f;                // +0x00
    void NegTo(float* out);
};
DECOMP_OFFSET_ASSERT(Sb560, m_f, 0x00);

// 0x0040aba0: float at +0x00; m_f = 1.0f / *p.
struct Saba0 {
    float m_f;                // +0x00
    void SetInv(float* p);
};
DECOMP_OFFSET_ASSERT(Saba0, m_f, 0x00);

// 0x0040b550: float at +0x00; m_f = 1.0f / *p (identical body, distinct type).
struct Sb550 {
    float m_f;                // +0x00
    void SetInv(float* p);
};
DECOMP_OFFSET_ASSERT(Sb550, m_f, 0x00);

// 0x0040b610 / 0x0040b6e0: four floats at +0x00..+0x0C zeroed via fldz.
struct Sb610 {
    float m_x;                // +0x00
    float m_y;                // +0x04
    float m_z;                // +0x08
    float m_w;                // +0x0C
    void Clear();
};
DECOMP_OFFSET_ASSERT(Sb610, m_x, 0x00);
DECOMP_OFFSET_ASSERT(Sb610, m_y, 0x04);
DECOMP_OFFSET_ASSERT(Sb610, m_z, 0x08);
DECOMP_OFFSET_ASSERT(Sb610, m_w, 0x0C);
DECOMP_SIZE_ASSERT(Sb610, 0x10);

struct Sb6e0 {
    float m_x;                // +0x00
    float m_y;                // +0x04
    float m_z;                // +0x08
    float m_w;                // +0x0C
    void Clear();
};
DECOMP_OFFSET_ASSERT(Sb6e0, m_x, 0x00);
DECOMP_OFFSET_ASSERT(Sb6e0, m_y, 0x04);
DECOMP_OFFSET_ASSERT(Sb6e0, m_z, 0x08);
DECOMP_OFFSET_ASSERT(Sb6e0, m_w, 0x0C);
DECOMP_SIZE_ASSERT(Sb6e0, 0x10);

// 0x00408e50: u32* base at +0x00; At(i) = base + i.
struct S8e50 {
    u32* m_base;              // +0x00
    u32* At(int i);
};
DECOMP_OFFSET_ASSERT(S8e50, m_base, 0x00);

// 0x00408cd0: u8* base at +0x00; At(i) = base + 48*i.
struct S8cd0 {
    u8* m_ptr;                // +0x00
    u8* At(int i);
};
DECOMP_OFFSET_ASSERT(S8cd0, m_ptr, 0x00);

// 0x004015e0: dword flag at +0x50 written to a bool* out arg.
struct S15e0 {
    u8 pad00[0x50];           // +0x00..+0x4F
    s32 m_flag;               // +0x50
    bool* Get(bool* out);
};
DECOMP_OFFSET_ASSERT(S15e0, m_flag, 0x50);

// 0x00401590: two dwords at +0x20 / +0x40.
struct S1590 {
    u8 pad00[0x20];           // +0x00..+0x1F
    s32 m_20;                 // +0x20
    u8 pad24[0x1C];           // +0x24..+0x3F
    s32 m_40;                 // +0x40
    void Init();
};
DECOMP_OFFSET_ASSERT(S1590, m_20, 0x20);
DECOMP_OFFSET_ASSERT(S1590, m_40, 0x40);

// 0x00401570: float at +0x10, two dwords at +0x14 / +0x18.
struct S1570 {
    u8 pad00[0x10];           // +0x00..+0x0F
    float m_10;               // +0x10
    s32 m_14;                 // +0x14
    s32 m_18;                 // +0x18
    S1570* Init();
};
DECOMP_OFFSET_ASSERT(S1570, m_10, 0x10);
DECOMP_OFFSET_ASSERT(S1570, m_14, 0x14);
DECOMP_OFFSET_ASSERT(S1570, m_18, 0x18);

// 0x004015c0: float at +0x10, dwords at +0x14/+0x18/+0x20/+0x40/+0x50.
struct S15c0 {
    u8 pad00[0x10];           // +0x00..+0x0F
    float m_10;               // +0x10
    s32 m_14;                 // +0x14
    s32 m_18;                 // +0x18
    u8 pad1c[0x04];           // +0x1C..+0x1F
    s32 m_20;                 // +0x20
    u8 pad24[0x1C];           // +0x24..+0x3F
    s32 m_40;                 // +0x40
    u8 pad44[0x0C];           // +0x44..+0x4F
    s32 m_50;                 // +0x50
    S15c0* Init();
};
DECOMP_OFFSET_ASSERT(S15c0, m_10, 0x10);
DECOMP_OFFSET_ASSERT(S15c0, m_14, 0x14);
DECOMP_OFFSET_ASSERT(S15c0, m_18, 0x18);
DECOMP_OFFSET_ASSERT(S15c0, m_20, 0x20);
DECOMP_OFFSET_ASSERT(S15c0, m_40, 0x40);
DECOMP_OFFSET_ASSERT(S15c0, m_50, 0x50);

// 0x004055f0/0x00405b90/0x00405c10/0x00408ca0/0x00408d70/0x00408e20:
// three dwords at +0x00/+0x04/+0x08 set to (0, 0, INT_MIN).
struct S55f0 { s32 m_0; s32 m_4; s32 m_8; S55f0* Init(); };
DECOMP_OFFSET_ASSERT(S55f0, m_0, 0x00);
DECOMP_OFFSET_ASSERT(S55f0, m_4, 0x04);
DECOMP_OFFSET_ASSERT(S55f0, m_8, 0x08);
struct S5b90 { s32 m_0; s32 m_4; s32 m_8; S5b90* Init(); };
DECOMP_OFFSET_ASSERT(S5b90, m_0, 0x00);
DECOMP_OFFSET_ASSERT(S5b90, m_4, 0x04);
DECOMP_OFFSET_ASSERT(S5b90, m_8, 0x08);
struct S5c10 { s32 m_0; s32 m_4; s32 m_8; S5c10* Init(); };
DECOMP_OFFSET_ASSERT(S5c10, m_0, 0x00);
DECOMP_OFFSET_ASSERT(S5c10, m_4, 0x04);
DECOMP_OFFSET_ASSERT(S5c10, m_8, 0x08);
struct S8ca0 { s32 m_0; s32 m_4; s32 m_8; S8ca0* Init(); };
DECOMP_OFFSET_ASSERT(S8ca0, m_0, 0x00);
DECOMP_OFFSET_ASSERT(S8ca0, m_4, 0x04);
DECOMP_OFFSET_ASSERT(S8ca0, m_8, 0x08);
struct S8d70 { s32 m_0; s32 m_4; s32 m_8; S8d70* Init(); };
DECOMP_OFFSET_ASSERT(S8d70, m_0, 0x00);
DECOMP_OFFSET_ASSERT(S8d70, m_4, 0x04);
DECOMP_OFFSET_ASSERT(S8d70, m_8, 0x08);
struct S8e20 { s32 m_0; s32 m_4; s32 m_8; S8e20* Init(); };
DECOMP_OFFSET_ASSERT(S8e20, m_0, 0x00);
DECOMP_OFFSET_ASSERT(S8e20, m_4, 0x04);
DECOMP_OFFSET_ASSERT(S8e20, m_8, 0x08);

// 0x00404540: vtable ptr at +0x00, bool pair at +0x06/+0x07.
struct S4540 {
    void* m_vt;               // +0x00
    u8 pad04[0x02];           // +0x04..+0x05
    u16 m_w;                  // +0x06
    S4540* Init();
};
DECOMP_OFFSET_ASSERT(S4540, m_vt, 0x00);
DECOMP_OFFSET_ASSERT(S4540, m_w, 0x06);
DECOMP_SIZE_ASSERT(S4540, 0x08);

// 0x0040ba80: four floats set from *p four times.
struct Sba80 {
    float m_0;                // +0x00
    float m_4;                // +0x04
    float m_8;                // +0x08
    float m_c;                // +0x0C
    void Set(float* p);
};
DECOMP_OFFSET_ASSERT(Sba80, m_0, 0x00);
DECOMP_OFFSET_ASSERT(Sba80, m_4, 0x04);
DECOMP_OFFSET_ASSERT(Sba80, m_8, 0x08);
DECOMP_OFFSET_ASSERT(Sba80, m_c, 0x0C);
DECOMP_SIZE_ASSERT(Sba80, 0x10);

// 0x0040b690: four floats from four float params.
struct Sb690 {
    float m_0;                // +0x00
    float m_4;                // +0x04
    float m_8;                // +0x08
    float m_c;                // +0x0C
    void Set(float x, float y, float z, float w);
};
DECOMP_OFFSET_ASSERT(Sb690, m_0, 0x00);
DECOMP_OFFSET_ASSERT(Sb690, m_4, 0x04);
DECOMP_OFFSET_ASSERT(Sb690, m_8, 0x08);
DECOMP_OFFSET_ASSERT(Sb690, m_c, 0x0C);
DECOMP_SIZE_ASSERT(Sb690, 0x10);

// 0x0040b630: same stores as Sb690 but returns this.
struct Sb630 {
    float m_0;                // +0x00
    float m_4;                // +0x04
    float m_8;                // +0x08
    float m_c;                // +0x0C
    Sb630* Set(float x, float y, float z, float w);
};
DECOMP_OFFSET_ASSERT(Sb630, m_0, 0x00);
DECOMP_OFFSET_ASSERT(Sb630, m_4, 0x04);
DECOMP_OFFSET_ASSERT(Sb630, m_8, 0x08);
DECOMP_OFFSET_ASSERT(Sb630, m_c, 0x0C);
DECOMP_SIZE_ASSERT(Sb630, 0x10);

// 0x0040b880/0x0040b8a0/0x0040bab0: 16-byte copy from a const struct.
struct Sb880 { u32 m_0; u32 m_4; u32 m_8; u32 m_c; void Set(const Sb880* p); };
DECOMP_OFFSET_ASSERT(Sb880, m_0, 0x00);
DECOMP_OFFSET_ASSERT(Sb880, m_4, 0x04);
DECOMP_OFFSET_ASSERT(Sb880, m_8, 0x08);
DECOMP_OFFSET_ASSERT(Sb880, m_c, 0x0C);
DECOMP_SIZE_ASSERT(Sb880, 0x10);
struct Sb8a0 { u32 m_0; u32 m_4; u32 m_8; u32 m_c; void Set(const Sb8a0* p); };
DECOMP_OFFSET_ASSERT(Sb8a0, m_0, 0x00);
DECOMP_OFFSET_ASSERT(Sb8a0, m_4, 0x04);
DECOMP_OFFSET_ASSERT(Sb8a0, m_8, 0x08);
DECOMP_OFFSET_ASSERT(Sb8a0, m_c, 0x0C);
DECOMP_SIZE_ASSERT(Sb8a0, 0x10);
struct Sbab0 { u32 m_0; u32 m_4; u32 m_8; u32 m_c; void Set(const Sbab0* p); };
DECOMP_OFFSET_ASSERT(Sbab0, m_0, 0x00);
DECOMP_OFFSET_ASSERT(Sbab0, m_4, 0x04);
DECOMP_OFFSET_ASSERT(Sbab0, m_8, 0x08);
DECOMP_OFFSET_ASSERT(Sbab0, m_c, 0x0C);
DECOMP_SIZE_ASSERT(Sbab0, 0x10);

// 0x0040b8c0: same 16-byte copy but to +0x10.
struct Sb8c0 {
    u8 pad00[0x10];           // +0x00..+0x0F
    u32 m_10;                 // +0x10
    u32 m_14;                 // +0x14
    u32 m_18;                 // +0x18
    u32 m_1c;                 // +0x1C
    void Set(const struct Sb880* p);
};
DECOMP_OFFSET_ASSERT(Sb8c0, m_10, 0x10);
DECOMP_OFFSET_ASSERT(Sb8c0, m_14, 0x14);
DECOMP_OFFSET_ASSERT(Sb8c0, m_18, 0x18);
DECOMP_OFFSET_ASSERT(Sb8c0, m_1c, 0x1C);

// 0x0040b0c0: identity-quat const block copy.
struct Sb0c0 {
    Quat4 m_q;                // +0x00..+0x0F
    void Set(void);
};
DECOMP_OFFSET_ASSERT(Sb0c0, m_q, 0x00);
DECOMP_SIZE_ASSERT(Sb0c0, 0x10);

// 0x0040b0f0: 12 floats: 0,0,0,0 | quat const | 1,1,1,1.
struct Sb0f0 {
    float m_0;                // +0x00
    float m_4;                // +0x04
    float m_8;                // +0x08
    float m_c;                // +0x0C
    Quat4 m_q;                // +0x10..+0x1F
    float m_ones[4];          // +0x20..+0x2F
    void Init(void);
};
DECOMP_OFFSET_ASSERT(Sb0f0, m_0, 0x00);
DECOMP_OFFSET_ASSERT(Sb0f0, m_q, 0x10);
DECOMP_OFFSET_ASSERT(Sb0f0, m_ones, 0x20);
DECOMP_SIZE_ASSERT(Sb0f0, 0x30);

// 0x0040c140: float at +0x3e0, flag dword at +0x3fc.
struct Sc140 {
    u8 pad00[0x3e0];          // +0x00..+0x3DF
    float m_f;                // +0x3E0
    u8 pad3e4[0x18];          // +0x3E4..+0x3FB
    u32 m_3fc;                // +0x3FC
    bool Check(bool arg);
};
DECOMP_OFFSET_ASSERT(Sc140, m_f, 0x3e0);
DECOMP_OFFSET_ASSERT(Sc140, m_3fc, 0x3fc);

// 0x0040b660/0x0040b700/0x0040b740/0x0040b2b0/0x0040b300/0x0040b5c0/
// 0x0040b570: 4-float vector ops (x87, /fp:precise).
struct Svec4 {
    float m_x;                // +0x00
    float m_y;                // +0x04
    float m_z;                // +0x08
    float m_w;                // +0x0C
    void Add(const Svec4* a, const Svec4* b);
    void SetMul(const Svec4* a, const float* p);
    void MulThis(const float* p);
    void AddMul(const Svec4* a, const float* p);
    void AddMulTP(const float* p, const Svec4* a);
    void SetAddMul(const Svec4* b, const Svec4* a, const float* p);
};
DECOMP_OFFSET_ASSERT(Svec4, m_x, 0x00);
DECOMP_OFFSET_ASSERT(Svec4, m_y, 0x04);
DECOMP_OFFSET_ASSERT(Svec4, m_z, 0x08);
DECOMP_OFFSET_ASSERT(Svec4, m_w, 0x0C);
DECOMP_SIZE_ASSERT(Svec4, 0x10);

// 0x0040b4c0/0x403c90/0x403cd0/0x40b370: x87 dot products / squared lengths.
struct Svec4d {
    float m_x;                // +0x00
    float m_y;                // +0x04
    float m_z;                // +0x08
    float m_w;                // +0x0C
    void Dot(float* out, const Svec4d* a) const;
    void LenSq(float* out) const;
};
DECOMP_OFFSET_ASSERT(Svec4d, m_x, 0x00);
DECOMP_OFFSET_ASSERT(Svec4d, m_w, 0x0C);
DECOMP_SIZE_ASSERT(Svec4d, 0x10);

struct Svec3 {
    float m_x;                // +0x00
    float m_y;                // +0x04
    float m_z;                // +0x08
    void Dot(float* out, const Svec3* a) const;
    void LenSq(float* out) const;
};
DECOMP_OFFSET_ASSERT(Svec3, m_x, 0x00);
DECOMP_OFFSET_ASSERT(Svec3, m_z, 0x08);
DECOMP_SIZE_ASSERT(Svec3, 0x0C);

// 0x0040c8c0: word/bool zero-init pattern.
struct Sc8c0 {
    u16 m_0;                  // +0x00
    u16 m_2;                  // +0x02
    bool m_4;                 // +0x04
    bool m_5;                 // +0x05
    u16 m_6;                  // +0x06
    u16 m_8;                  // +0x08
    u16 m_a;                  // +0x0A
    Sc8c0* Init();
};
DECOMP_OFFSET_ASSERT(Sc8c0, m_0, 0x00);
DECOMP_OFFSET_ASSERT(Sc8c0, m_2, 0x02);
DECOMP_OFFSET_ASSERT(Sc8c0, m_4, 0x04);
DECOMP_OFFSET_ASSERT(Sc8c0, m_5, 0x05);
DECOMP_OFFSET_ASSERT(Sc8c0, m_6, 0x06);
DECOMP_OFFSET_ASSERT(Sc8c0, m_8, 0x08);
DECOMP_OFFSET_ASSERT(Sc8c0, m_a, 0x0a);
DECOMP_SIZE_ASSERT(Sc8c0, 0x0C);

// 0x0040b520: float at +0x00 selected from two sources by a flag byte.
struct Sb520 {
    float m_f;                // +0x00
    void Select(const u8* p, const float* a, const float* b);
};
DECOMP_OFFSET_ASSERT(Sb520, m_f, 0x00);

// 0x004015a0: float at +0x10, dwords at +0x14/+0x18/+0x20/+0x40.
struct S15a0 {
    u8 pad00[0x10];           // +0x00..+0x0F
    float m_10;               // +0x10
    s32 m_14;                 // +0x14
    s32 m_18;                 // +0x18
    u8 pad1c[0x04];           // +0x1C..+0x1F
    s32 m_20;                 // +0x20
    u8 pad24[0x1C];           // +0x24..+0x3F
    s32 m_40;                 // +0x40
    S15a0* Init();
};
DECOMP_OFFSET_ASSERT(S15a0, m_10, 0x10);
DECOMP_OFFSET_ASSERT(S15a0, m_20, 0x20);
DECOMP_OFFSET_ASSERT(S15a0, m_40, 0x40);

// 0x0040b8e0/0x0040b900/0x0040b940: 16-byte copies to +0x10/+0x20/+0x30.
struct Sb8e0 {
    u8 pad00[0x10];           // +0x00..+0x0F
    u32 m_10; u32 m_14; u32 m_18; u32 m_1c;
    void Set(const struct Sb880* p);
};
DECOMP_OFFSET_ASSERT(Sb8e0, m_10, 0x10);
DECOMP_OFFSET_ASSERT(Sb8e0, m_1c, 0x1c);
struct Sb900 {
    u8 pad00[0x20];           // +0x00..+0x1F
    u32 m_20; u32 m_24; u32 m_28; u32 m_2c;
    void Set(const struct Sb880* p);
};
DECOMP_OFFSET_ASSERT(Sb900, m_20, 0x20);
DECOMP_OFFSET_ASSERT(Sb900, m_2c, 0x2c);
struct Sb940 {
    u8 pad00[0x30];           // +0x00..+0x2F
    u32 m_30; u32 m_34; u32 m_38; u32 m_3c;
    void Set(const struct Sb880* p);
};
DECOMP_OFFSET_ASSERT(Sb940, m_30, 0x30);
DECOMP_OFFSET_ASSERT(Sb940, m_3c, 0x3c);

// 0x00419d30/0x00419d90: std::_Tree-style RB rotations (Node11 layout).
struct Node19;
struct Tree19 {
    u8 pad00[0x18];           // +0x00..+0x17
    Node19* m_myhead;         // +0x18
};
DECOMP_OFFSET_ASSERT(Tree19, m_myhead, 0x18);
struct Node19 {
    Node19* m_left;           // +0x00
    Node19* m_parent;         // +0x04
    Node19* m_right;          // +0x08
    u8 pad0C[0x05];           // +0x0C..+0x10
    u8 m_isNil;               // +0x11
    u8 pad12[0x02];           // +0x12..+0x13
    void lrotate(Tree19* tree);
    void rrotate(Tree19* tree);
};
DECOMP_OFFSET_ASSERT(Node19, m_left, 0x00);
DECOMP_OFFSET_ASSERT(Node19, m_parent, 0x04);
DECOMP_OFFSET_ASSERT(Node19, m_right, 0x08);
DECOMP_OFFSET_ASSERT(Node19, m_isNil, 0x11);

// 0x00412e60/0x00418e90: base ptr at +0x00, stride at +0x04.
struct S12e60 {
    u8* m_base;               // +0x00
    s32 m_w;                  // +0x04
    u8* At(int x, int y);
};
DECOMP_OFFSET_ASSERT(S12e60, m_base, 0x00);
DECOMP_OFFSET_ASSERT(S12e60, m_w, 0x04);
struct S18e90 {
    u8* m_base;               // +0x00
    s32 m_w;                  // +0x04
    u8* At(int x, int y);
};
DECOMP_OFFSET_ASSERT(S18e90, m_base, 0x00);
DECOMP_OFFSET_ASSERT(S18e90, m_w, 0x04);

// 0x0040fad0: 0x58-byte cells.
struct Sfad0 {
    u8* m_base;               // +0x00
    s32 m_w;                  // +0x04
    u8* At(int x, int y);
};
DECOMP_OFFSET_ASSERT(Sfad0, m_base, 0x00);
DECOMP_OFFSET_ASSERT(Sfad0, m_w, 0x04);

} // namespace exe_a
