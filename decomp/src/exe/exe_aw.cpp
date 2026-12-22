#include <math.h>

#include "exe/exe_aw.h"

// Referenced global (SpinTires.exe 0x00ccc734; address pinned by // RELOC:).
extern "C" int g_AW_SymbolicLinks;

// Float constants referenced by Mix86::Mix86 (addresses pinned by RELOCs).
extern "C" const float g_AW_C1;  // 0x00c202f4
extern "C" const float g_AW_C2;  // 0x00c202f0
extern "C" const float g_AW_C3;  // 0x00bf4d64
extern "C" const float g_AW_C4;  // 0x00bf4a50
extern "C" const float g_AW_C5;  // 0x00bfa4b4
extern "C" const float g_AW_C6;  // 0x00c1dc04
extern "C" const float g_AW_C7;  // 0x00bf4c28

namespace exe_aw {

// ---------------------------------------------------------------------------
// Code at 0x00a00820: compare two 4-byte fields and report inequality through
// an out-parameter.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00a00820 ?Check@CmpA@exe_aw@@QAEPA_NPA_N@Z size=17
bool* CmpA::Check(bool* out) {
    *out = m_last != m_first;
    return out;
}

// FUNCTION: SpinTires.exe 0x00a00840 ?At@Base16@exe_aw@@QAEPAEH@Z size=12
u8* Base16::At(int i) {
    return m_base + (i << 4);
}

// ---------------------------------------------------------------------------
// Word/byte fill loops over a single source element. The source is reloaded
// each iteration because dst and src may alias.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00a00870 _fill_words size=35
extern "C" void __cdecl fill_words(u16* dst, int count, const u16* src) {
    for (int i = 0; i < count; ++i) {
        dst[i] = *src;
    }
}

// FUNCTION: SpinTires.exe 0x00a008a0 ?Set@Vec3i@exe_aw@@QAEXHHH@Z size=23
void Vec3i::Set(int x, int y, int z) {
    m_x = x;
    m_y = y;
    m_z = z;
}

// FUNCTION: SpinTires.exe 0x00a008c0 _fill_bytes size=33
extern "C" void __cdecl fill_bytes(u8* dst, int count, const u8* src) {
    for (int i = 0; i < count; ++i) {
        dst[i] = *src;
    }
}

// ---------------------------------------------------------------------------
// 16-bit flag clear helpers.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00a05650 ?Clear@Flag6@exe_aw@@QAEPAU12@XZ size=9
Flag6* Flag6::Clear() {
    m_flag = 0;
    return this;
}

// ---------------------------------------------------------------------------
// Indexed accessors over arrays with various stride.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00a05660 ?At@Idx16A@exe_aw@@QAEPAEH@Z size=13
u8* Idx16A::At(int base) {
    return reinterpret_cast<u8*>(base) + (m_index << 4);
}

// FUNCTION: SpinTires.exe 0x00a05670 ?At@Idx16B@exe_aw@@QAEPAEH@Z size=14
u8* Idx16B::At(int base) {
    return reinterpret_cast<u8*>(base) + (m_index << 3);
}

// FUNCTION: SpinTires.exe 0x00a05680 ?At@Idx16C@exe_aw@@QAEPAEH@Z size=14
u8* Idx16C::At(int base) {
    return reinterpret_cast<u8*>(base) + (m_index << 3);
}

// ---------------------------------------------------------------------------
// Byte-order swaps (PhysFS). 16-bit forms in this range; the 64-bit forms are
// identity on little-endian.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00a139d0 _PHYSFS_swapSLE64 size=9
extern "C" u64 __cdecl PHYSFS_swapSLE64(u64 val) {
    return val;
}

// FUNCTION: SpinTires.exe 0x00a139e0 _PHYSFS_swapULE64 size=9
extern "C" u64 __cdecl PHYSFS_swapULE64(u64 val) {
    return val;
}

// FUNCTION: SpinTires.exe 0x00a13a60 @swap16@4 size=14
extern "C" unsigned short __fastcall swap16(unsigned short v) {
    return static_cast<unsigned short>((v >> 8) | (v << 8));
}

// FUNCTION: SpinTires.exe 0x00a13ad0 _PHYSFS_swapSBE16 size=16
extern "C" unsigned short __cdecl PHYSFS_swapSBE16(unsigned short v) {
    return static_cast<unsigned short>((v >> 8) | (v << 8));
}

// FUNCTION: SpinTires.exe 0x00a13ae0 _PHYSFS_swapUBE16 size=16
extern "C" unsigned short __cdecl PHYSFS_swapUBE16(unsigned short v) {
    return static_cast<unsigned short>((v >> 8) | (v << 8));
}

// ---------------------------------------------------------------------------
// Single-field mutators at +4.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00a0e860 ?Set@SetA@exe_aw@@QAEXH@Z size=10
void SetA::Set(int v) {
    m_value = v;
}

// FUNCTION: SpinTires.exe 0x00a0ea50 ?Sub@SubA@exe_aw@@QAEXH@Z size=10
void SubA::Sub(int v) {
    m_value -= v;
}

// ---------------------------------------------------------------------------
// Flag resets at +4.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00a0e570 ?Reset@ResetA@exe_aw@@QAEXXZ size=8
void ResetA::Reset() { m_flag = 0; }

// FUNCTION: SpinTires.exe 0x00a0e5b0 ?Reset@ResetB@exe_aw@@QAEXXZ size=8
void ResetB::Reset() { m_flag = 0; }

// FUNCTION: SpinTires.exe 0x00a0e890 ?Reset@ResetC@exe_aw@@QAEXXZ size=8
void ResetC::Reset() { m_flag = 0; }

// FUNCTION: SpinTires.exe 0x00a0e8e0 ?Reset@ResetD@exe_aw@@QAEXXZ size=8
void ResetD::Reset() { m_flag = 0; }

// FUNCTION: SpinTires.exe 0x00a0ee50 ?Reset@ResetE@exe_aw@@QAEXXZ size=8
void ResetE::Reset() { m_flag = 0; }

// FUNCTION: SpinTires.exe 0x00a0ee60 ?Reset@ResetF@exe_aw@@QAEXXZ size=8
void ResetF::Reset() { m_flag = 0; }

// ---------------------------------------------------------------------------
// Masked bit accessors at +8.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00a0e010 ?Get@MaskA@exe_aw@@QBEIXZ size=9
u32 MaskA::Get() const { return m_bits & 0x3fffffffu; }

// FUNCTION: SpinTires.exe 0x00a0e060 ?Get@MaskB@exe_aw@@QBEIXZ size=9
u32 MaskB::Get() const { return m_bits & 0x3fffffffu; }

// FUNCTION: SpinTires.exe 0x00a0e130 ?Get@MaskC@exe_aw@@QBEIXZ size=9
u32 MaskC::Get() const { return m_bits & 0x3fffffffu; }

// FUNCTION: SpinTires.exe 0x00a0e460 ?Get@MaskD@exe_aw@@QBEIXZ size=9
u32 MaskD::Get() const { return m_bits & 0x3fffffffu; }

// FUNCTION: SpinTires.exe 0x00a0e4c0 ?Get@MaskE@exe_aw@@QBEIXZ size=9
u32 MaskE::Get() const { return m_bits & 0x3fffffffu; }

// FUNCTION: SpinTires.exe 0x00a0e540 ?Get@MaskF@exe_aw@@QBEIXZ size=9
u32 MaskF::Get() const { return m_bits & 0x3fffffffu; }

// ---------------------------------------------------------------------------
// 4-byte element container accessors.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00a0dc90 ?Check@CmpB@exe_aw@@QAEPA_NPA_N@Z size=17
bool* CmpB::Check(bool* out) {
    *out = m_last != m_first;
    return out;
}

// FUNCTION: SpinTires.exe 0x00a0dcf0 ?At@Base32@exe_aw@@QAEPAEH@Z size=12
u8* Base32::At(int i) {
    return m_base + (i << 5);
}

// FUNCTION: SpinTires.exe 0x00a0dd10 ?At@Base20@exe_aw@@QAEPAEH@Z size=15
u8* Base20::At(int i) {
    return m_base + i * 20;
}

// FUNCTION: SpinTires.exe 0x00a0dd20 ?At@Base4@exe_aw@@QAEPAHH@Z size=15
int* Base4::At(int i) {
    return m_base + i * 5;
}

// FUNCTION: SpinTires.exe 0x00a0dd50 ?At@Base8@exe_aw@@QAEPAHH@Z size=12
int* Base8::At(int i) {
    return m_base + i;
}

// FUNCTION: SpinTires.exe 0x00a0dd70 ?At2@Base16@exe_aw@@QAEPAEH@Z size=12
u8* Base16::At2(int i) {
    return m_base + (i << 4);
}

// FUNCTION: SpinTires.exe 0x00a0dd90 ?At2@Base8@exe_aw@@QAEPAHH@Z size=12
int* Base8::At2(int i) {
    return m_base + (i << 1);
}

// FUNCTION: SpinTires.exe 0x00a0ddd0 ?At@Elem4A@exe_aw@@QBEPAHXZ size=9
int* Elem4A::At() const {
    return m_data + m_index;
}

// FUNCTION: SpinTires.exe 0x00a0fd00 ?Last@Elem4B@exe_aw@@QBEPAHXZ size=10
int* Elem4B::Last() const {
    return m_data + m_index - 1;
}

// FUNCTION: SpinTires.exe 0x00a0eaa0 ?Push@Elem4C@exe_aw@@QAEAAHPBH@Z size=22
int& Elem4C::Push(const int* value) {
    int& slot = m_data[m_index];
    slot = *value;
    ++m_index;
    return slot;
}

// ---------------------------------------------------------------------------
// Addition helpers (three identical bodies).
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00a0e4b0 _add_a size=11
extern "C" u8* __cdecl add_a(u8* p, int n) {
    return n + p;
}

// FUNCTION: SpinTires.exe 0x00a0e510 _add_b size=11
extern "C" u8* __cdecl add_b(u8* p, int n) {
    return n + p;
}

// FUNCTION: SpinTires.exe 0x00a0e5a0 _add_c size=11
extern "C" u8* __cdecl add_c(u8* p, int n) {
    return n + p;
}

// ---------------------------------------------------------------------------
// Two-level indirection accessors.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00a19190 _get_inner20 size=12
extern "C" u64 __cdecl get_inner20(Outer* o) {
    return o->m_inner->m_field20;
}

// FUNCTION: SpinTires.exe 0x00a191a0 _get_holder_c size=10
extern "C" u64 __cdecl get_holder_c(Holder* h) {
    return h->m_value;
}

// FUNCTION: SpinTires.exe 0x00a191b0 _range_check size=16
extern "C" int __cdecl range_check(RangeCheck* p) {
    return p->m_value >= p->m_inner->m_field20;
}

// ---------------------------------------------------------------------------
// Compare helper (stdcall).
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00a0fd30 _lt@8 size=20
extern "C" int __stdcall lt(const int* a, const int* b) {
    return *a < *b;
}

// ---------------------------------------------------------------------------
// Float absolute value with a float roundtrip (x87).
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00a057c0 _fabs_roundtrip_a size=15
extern "C" float __cdecl fabs_roundtrip_a(float x) {
    x = static_cast<float>(fabs(x));
    return x;
}

// FUNCTION: SpinTires.exe 0x00a10b20 _fabs_roundtrip_b size=15
extern "C" float __cdecl fabs_roundtrip_b(float x) {
    x = static_cast<float>(fabs(x));
    return x;
}

// ---------------------------------------------------------------------------
// Magic-value predicate.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00a1af50 _is_magic size=14
extern "C" int __cdecl is_magic(unsigned x) {
    return x == 0xa000000cu;
}

// ---------------------------------------------------------------------------
// PhysFS: enable/disable symbolic links and report the linked version.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00a1db10 _PHYSFS_permitSymbolicLinks size=10
// RELOC: 0x5 DIR32 _g_AW_SymbolicLinks
extern "C" void __cdecl PHYSFS_permitSymbolicLinks(int allow) {
    g_AW_SymbolicLinks = allow;
}

// FUNCTION: SpinTires.exe 0x00a1df20 _PHYSFS_getLinkedVersion size=20
extern "C" void __cdecl PHYSFS_getLinkedVersion(PHYSFS_version* v) {
    if (v) {
        v->major = 2;
        v->minor = 0;
        v->patch = 3;
    }
}

// ---------------------------------------------------------------------------
// Dword fill loops (source element reloaded each iteration; may alias).
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00a0e080 _fill_dwords_a size=33
extern "C" void __cdecl fill_dwords_a(u32* dst, int count, const u32* src) {
    for (int i = 0; i < count; ++i) {
        dst[i] = *src;
    }
}

// FUNCTION: SpinTires.exe 0x00a0e480 _fill_dwords_b size=33
extern "C" void __cdecl fill_dwords_b(u32* dst, int count, const u32* src) {
    for (int i = 0; i < count; ++i) {
        dst[i] = *src;
    }
}

// ---------------------------------------------------------------------------
// Copy loops; the source is not advanced, so the same 8/20-byte block is
// replicated. A null destination skips the store but still advances.
// ---------------------------------------------------------------------------
// Residue: target `mov eax, [esp+0x4]` vs base `mov edx, [esp+0xc]` (register/schedule).
// FUNCTION: SpinTires.exe 0x00a0eb80 _copy8_a size=41
extern "C" void __cdecl copy8_a(int* dst, int count, int* src) {
    for (int i = 0; i < count; ++i) {
        if (dst) {
            dst[0] = src[0];
            dst[1] = src[1];
        }
        dst += 2;
    }
}

// Residue: target `mov eax, [esp+0x4]` vs base `mov edx, [esp+0xc]` (register/schedule).
// FUNCTION: SpinTires.exe 0x00a0ed30 _copy8_b size=41
extern "C" void __cdecl copy8_b(int* dst, int count, const int* src) {
    for (int i = 0; i < count; ++i) {
        if (dst) {
            dst[0] = src[0];
            dst[1] = src[1];
        }
        dst += 2;
    }
}

// Residue: target `mov eax, [esp+0x4]` vs base `mov ecx, [esp+0xc]` (register/schedule).
// FUNCTION: SpinTires.exe 0x00a0ebf0 _copy20 size=59
extern "C" void __cdecl copy20(int* dst, int count, const int* src) {
    const int* s = src;
    for (int i = 0; i < count; ++i) {
        if (dst) {
            dst[0] = s[0];
            dst[1] = s[1];
            dst[2] = s[2];
            dst[3] = s[3];
            dst[4] = s[4];
        }
        dst += 5;
    }
}

// Residue: target `mov eax, [esp+0x4]` vs base `mov ecx, [esp+0x8]` (register/schedule).
// FUNCTION: SpinTires.exe 0x00a0e620 _copy2_a size=41
extern "C" void __cdecl copy2_a(int* dst, const int* src, int count) {
    if (count > 0) {
        do {
            dst[0] = src[0];
            dst[1] = src[1];
            dst += 2;
            src += 2;
        } while (--count);
    }
}

// Residue: target `mov edx, [esp+0x8]` vs base `mov edx, [esp+0xc]` (register/schedule).
// FUNCTION: SpinTires.exe 0x00a0e650 _copy2_b size=45
extern "C" void __cdecl copy2_b(int* dst, const int* src, int count) {
    if (count > 0) {
        do {
            if (dst) {
                dst[0] = src[0];
                dst[1] = src[1];
            }
            dst += 2;
            src += 2;
        } while (--count);
    }
}

// ---------------------------------------------------------------------------
// 12-float vector accumulate (x87, unrolled 4x by the compiler).
// ---------------------------------------------------------------------------
// Residue: target `fld st, dword ptr [ecx+0x10]` vs base `fld st, dword ptr [eax+0x10]` (register/schedule).
// FUNCTION: SpinTires.exe 0x00a03500 ?Add@Float12@exe_aw@@QAEXPBM@Z size=112
void Float12::Add(const float* src) {
    for (int i = 0; i < 4; ++i) {
        m_v[i] += src[i];
    }
    for (int i = 0; i < 4; ++i) {
        m_v[i + 4] += src[i + 4];
    }
    for (int i = 0; i < 4; ++i) {
        m_v[i + 8] += src[i + 8];
    }
}

// ---------------------------------------------------------------------------
// Advance the index and return the previous element (20-byte stride).
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00a0e870 ?Advance@Elem20Arr@exe_aw@@QAEPAUElem20@2@H@Z size=23
Elem20* Elem20Arr::Advance(int n) {
    int old = m_index;
    m_index += n;
    return m_data + old;
}

// FUNCTION: SpinTires.exe 0x00a03e00 ?Set@Mix3f@exe_aw@@QAEXHMM@Z size=23
void Mix3f::Set(int i, float a, float b) {
    m_i = i;
    m_f4 = a;
    m_f8 = b;
}

// FUNCTION: SpinTires.exe 0x00a0dfc0 ?Set@Vec3j@exe_aw@@QAEXHHH@Z size=23
void Vec3j::Set(int x, int y, int z) {
    m_x = x;
    m_y = y;
    m_z = z;
}

// ---------------------------------------------------------------------------
// Inline-buffer container initialisers.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00a0f5d0 ?Init@C24K@exe_aw@@QAEPAU12@H@Z size=24
C24K* C24K::Init(int n) {
    m_data = m_buf;
    m_size = n;
    m_capacity = 0x80000040;
    return this;
}

// FUNCTION: SpinTires.exe 0x00a0f5f0 ?Init@C24A@exe_aw@@QAEPAU12@H@Z size=24
C24A* C24A::Init(int n) {
    m_data = m_buf;
    m_size = n;
    m_capacity = 0x80000003;
    return this;
}

// FUNCTION: SpinTires.exe 0x00a0f650 ?Init@C24B@exe_aw@@QAEPAU12@H@Z size=24
C24B* C24B::Init(int n) {
    m_data = m_buf;
    m_size = n;
    m_capacity = 0x80000040;
    return this;
}

// FUNCTION: SpinTires.exe 0x00a0f6b0 ?Init@C24C@exe_aw@@QAEPAU12@H@Z size=24
C24C* C24C::Init(int n) {
    m_data = m_buf;
    m_size = n;
    m_capacity = 0x80000080;
    return this;
}

// FUNCTION: SpinTires.exe 0x00a0f710 ?Init@C24D@exe_aw@@QAEPAU12@H@Z size=24
C24D* C24D::Init(int n) {
    m_data = m_buf;
    m_size = n;
    m_capacity = 0x80000040;
    return this;
}

// FUNCTION: SpinTires.exe 0x00a0f730 ?Init@C24E@exe_aw@@QAEPAU12@H@Z size=24
C24E* C24E::Init(int n) {
    m_data = m_buf;
    m_size = n;
    m_capacity = 0x80000002;
    return this;
}

// FUNCTION: SpinTires.exe 0x00a0f790 ?Init@C24F@exe_aw@@QAEPAU12@H@Z size=24
C24F* C24F::Init(int n) {
    m_data = m_buf;
    m_size = n;
    m_capacity = 0x80000080;
    return this;
}

// FUNCTION: SpinTires.exe 0x00a0fb30 ?Init@C24L@exe_aw@@QAEPAU12@H@Z size=24
C24L* C24L::Init(int n) {
    m_data = m_buf;
    m_size = n;
    m_capacity = 0x80000040;
    return this;
}

// FUNCTION: SpinTires.exe 0x00a0fb90 ?Init@C24G@exe_aw@@QAEPAU12@H@Z size=24
C24G* C24G::Init(int n) {
    m_data = m_buf;
    m_size = n;
    m_capacity = 0x80000001;
    return this;
}

// FUNCTION: SpinTires.exe 0x00a0fbb0 ?Init@C24H@exe_aw@@QAEPAU12@H@Z size=24
C24H* C24H::Init(int n) {
    m_data = m_buf;
    m_size = n;
    m_capacity = 0x80000010;
    return this;
}

// FUNCTION: SpinTires.exe 0x00a10960 ?Init@C24I@exe_aw@@QAEPAU12@H@Z size=24
C24I* C24I::Init(int n) {
    m_data = m_buf;
    m_size = n;
    m_capacity = 0x80000400;
    return this;
}

// FUNCTION: SpinTires.exe 0x00a10980 ?Init@C24J@exe_aw@@QAEPAU12@H@Z size=24
C24J* C24J::Init(int n) {
    m_data = m_buf;
    m_size = n;
    m_capacity = 0x80000040;
    return this;
}

// FUNCTION: SpinTires.exe 0x00a0dcc0 ?Init@C23A@exe_aw@@QAEPAU12@XZ size=23
C23A* C23A::Init() {
    m_data = 0;
    m_size = 0;
    m_capacity = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x00a0e700 ?Init@C23B@exe_aw@@QAEPAU12@XZ size=23
C23B* C23B::Init() {
    m_data = 0;
    m_size = 0;
    m_capacity = 0x80000000;
    return this;
}

// ---------------------------------------------------------------------------
// 3-argument inline-buffer initialisers (eight identical instantiations).
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00a0eac0 ?Init@C31A@exe_aw@@QAEPAU12@PAHHH@Z size=31
C31A* C31A::Init(int* data, int size, int cap) {
    m_data = data;
    m_size = size;
    m_capacity = cap | 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x00a0eae0 ?Init@C31B@exe_aw@@QAEPAU12@PAHHH@Z size=31
C31B* C31B::Init(int* data, int size, int cap) {
    m_data = data;
    m_size = size;
    m_capacity = cap | 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x00a0eb00 ?Init@C31C@exe_aw@@QAEPAU12@PAHHH@Z size=31
C31C* C31C::Init(int* data, int size, int cap) {
    m_data = data;
    m_size = size;
    m_capacity = cap | 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x00a0eb20 ?Init@C31D@exe_aw@@QAEPAU12@PAHHH@Z size=31
C31D* C31D::Init(int* data, int size, int cap) {
    m_data = data;
    m_size = size;
    m_capacity = cap | 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x00a0eb40 ?Init@C31E@exe_aw@@QAEPAU12@PAHHH@Z size=31
C31E* C31E::Init(int* data, int size, int cap) {
    m_data = data;
    m_size = size;
    m_capacity = cap | 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x00a0eb60 ?Init@C31F@exe_aw@@QAEPAU12@PAHHH@Z size=31
C31F* C31F::Init(int* data, int size, int cap) {
    m_data = data;
    m_size = size;
    m_capacity = cap | 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x00a0fd10 ?Init@C31G@exe_aw@@QAEPAU12@PAHHH@Z size=31
C31G* C31G::Init(int* data, int size, int cap) {
    m_data = data;
    m_size = size;
    m_capacity = cap | 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x00a10800 ?Init@C31H@exe_aw@@QAEPAU12@PAHHH@Z size=31
C31H* C31H::Init(int* data, int size, int cap) {
    m_data = data;
    m_size = size;
    m_capacity = cap | 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x00a0df90 ?Init@C31I@exe_aw@@QAEPAU12@PAHHH@Z size=31
C31I* C31I::Init(int* data, int size, int cap) {
    m_data = data;
    m_size = size;
    m_capacity = cap | 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x00a0dfe0 ?Init@C31J@exe_aw@@QAEPAU12@PAHHH@Z size=31
C31J* C31J::Init(int* data, int size, int cap) {
    m_data = data;
    m_size = size;
    m_capacity = cap | 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x00a0e0b0 ?Init@C31K@exe_aw@@QAEPAU12@PAHHH@Z size=31
C31K* C31K::Init(int* data, int size, int cap) {
    m_data = data;
    m_size = size;
    m_capacity = cap | 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x00a0e100 ?Init@C31L@exe_aw@@QAEPAU12@PAHHH@Z size=31
C31L* C31L::Init(int* data, int size, int cap) {
    m_data = data;
    m_size = size;
    m_capacity = cap | 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x00a0e430 ?Init@C31M@exe_aw@@QAEPAU12@PAHHH@Z size=31
C31M* C31M::Init(int* data, int size, int cap) {
    m_data = data;
    m_size = size;
    m_capacity = cap | 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x00a0e030 ?Init@C31N@exe_aw@@QAEPAU12@PAHHH@Z size=31
C31N* C31N::Init(int* data, int size, int cap) {
    m_data = data;
    m_size = size;
    m_capacity = cap | 0x80000000;
    return this;
}

// ---------------------------------------------------------------------------
// Small state-object accessors.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00a01d90 ?Set@ByteSet@exe_aw@@QAEXE@Z size=9
void ByteSet::Set(u8 v) {
    m_b0 = v;
}

// FUNCTION: SpinTires.exe 0x00a01da0 ?Or@WordOr@exe_aw@@QAEXG@Z size=11
void WordOr::Or(u16 v) {
    m_w0 |= v;
}

// FUNCTION: SpinTires.exe 0x00a01db0 ?And@WordAnd@exe_aw@@QAEXG@Z size=11
void WordAnd::And(u16 v) {
    m_w0 &= v;
}

// FUNCTION: SpinTires.exe 0x00a01dd0 ?SetState@SubSetC@exe_aw@@QAEXE@Z size=10
void SubSetC::SetState(u8 v) {
    m_state = v;
}

// FUNCTION: SpinTires.exe 0x00a01de0 ?SetSub@SubSetC@exe_aw@@QAEXE@Z size=10
void SubSetC::SetSub(u8 v) {
    m_sub = v;
}

// FUNCTION: SpinTires.exe 0x00a01df0 _transition size=25
extern "C" void __cdecl transition(SubSetC* s) {
    if (s->m_state == 0x14 && s->m_sub == 2) {
        s->m_state = 0x1d;
        s->m_sub = 0;
    }
}

// ---------------------------------------------------------------------------
// Clear the trailing u16 of every 8-byte element, skipping null slots.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00a0de00 _clear8 size=35
extern "C" void __cdecl clear8(E8* dst, int count) {
    for (int i = 0; i < count; ++i) {
        if (dst) {
            dst->m_flag = 0;
        }
        ++dst;
    }
}

// ---------------------------------------------------------------------------
// Three-field equality test.
// ---------------------------------------------------------------------------
// Residue: target `mov eax, [esp+0x4]` vs base `mov edx, [esp+0x4]` (register/schedule).
// FUNCTION: SpinTires.exe 0x00a05690 ?Equals@C48@exe_aw@@QBEXPA_NPBU12@@Z size=48
void C48::Equals(bool* out, const C48* other) const {
    bool r = m_a == other->m_a && m_b == other->m_b && m_c == other->m_c;
    *out = r;
}

// ---------------------------------------------------------------------------
// Float equality probes (x87 fcompp + fnstsw).
// ---------------------------------------------------------------------------
// Residue: target `mov eax, [esp+0x4]` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x00a05a70 _cmp_f4 size=37
extern "C" void __cdecl cmp_f4(bool* out, const FA4* a, const FA4* b) {
    *out = a->m_f < b->m_f;
}

// Residue: target `mov eax, [esp+0x4]` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x00a05aa0 _cmp_f16 size=37
extern "C" void __cdecl cmp_f16(bool* out, const FA16* a, const FA16* b) {
    *out = a->m_f < b->m_f;
}

// ---------------------------------------------------------------------------
// Sort three u16 keys by pointer.
// ---------------------------------------------------------------------------
// Residue: target `mov eax, [ecx+0x10]` vs base `mov edx, [ecx+0x10]` (register/schedule).
// FUNCTION: SpinTires.exe 0x00a05c40 ?Sort@Sort3@exe_aw@@QAEXXZ size=73
void Sort3::Sort() {
    if (*m_p0 > *m_p1) {
        u16* t = m_p0;
        m_p0 = m_p1;
        m_p1 = t;
    }
    if (*m_p1 > *m_p2) {
        u16* t = m_p1;
        m_p1 = m_p2;
        m_p2 = t;
    }
    if (*m_p0 > *m_p1) {
        u16* t = m_p0;
        m_p0 = m_p1;
        m_p1 = t;
    }
}

// ---------------------------------------------------------------------------
// Swap two 48-byte elements of an array.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00a18f80 _swap48 size=80
extern "C" void __cdecl swap48(Big48* arr, int a, int b) {
    if (a != b) {
        Big48* pa = arr + a;
        Big48* pb = arr + b;
        Big48 tmp = *pa;
        *pa = *pb;
        *pb = tmp;
    }
}

// ---------------------------------------------------------------------------
// 32-bit byte swap helpers (PhysFS). The 0xa13a30 copy takes its input in ecx.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00a13a30 @swap32@4 size=36
extern "C" u32 __fastcall swap32(u32 v) {
    return (v >> 24) | ((v >> 8) & 0xff00) | ((v << 8) & 0xff0000) | (v << 24);
}

// FUNCTION: SpinTires.exe 0x00a13a70 _PHYSFS_swapSBE32 size=40
extern "C" u32 __cdecl PHYSFS_swapSBE32(u32 v) {
    return (v >> 24) | ((v >> 8) & 0xff00) | ((v << 8) & 0xff0000) | (v << 24);
}

// FUNCTION: SpinTires.exe 0x00a13aa0 _PHYSFS_swapUBE32 size=40
extern "C" u32 __cdecl PHYSFS_swapUBE32(u32 v) {
    return (v >> 24) | ((v >> 8) & 0xff00) | ((v << 8) & 0xff0000) | (v << 24);
}

// ---------------------------------------------------------------------------
// XOR-fold of a bit mask over a dword array.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00a1d050 @xor_fold@8 size=23
extern "C" u32 __fastcall xor_fold(u32 mask, const u32* data) {
    u32 acc = 0;
    while (mask) {
        if (mask & 1) {
            acc ^= *data;
        }
        mask >>= 1;
        ++data;
    }
    return acc;
}

// ---------------------------------------------------------------------------
// Mix86 default constructor.
// ---------------------------------------------------------------------------
// Residue: target `fld st, dword ptr [_g_AW_C1]` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x00a0e6a0 ??0Mix86@exe_aw@@QAE@XZ size=86
// RELOC: 0x02 DIR32 _g_AW_C1
// RELOC: 0x10 DIR32 _g_AW_C2
// RELOC: 0x19 DIR32 _g_AW_C3
// RELOC: 0x22 DIR32 _g_AW_C4
// RELOC: 0x2b DIR32 _g_AW_C5
// RELOC: 0x3c DIR32 _g_AW_C6
// RELOC: 0x48 DIR32 _g_AW_C7
Mix86::Mix86() {
    m_flag = 1;
    m_f4 = g_AW_C1;
    m_f8 = g_AW_C2;
    m_fc = g_AW_C3;
    m_f10 = g_AW_C4;
    m_f14 = g_AW_C5;
    m_f18 = g_AW_C3;
    m_f1c = g_AW_C3;
    m_f20 = g_AW_C6;
    m_f24 = g_AW_C3;
    m_f28 = g_AW_C7;
    m_f2c = g_AW_C4;
    m_f30 = g_AW_C1;
}

} // namespace exe_aw

namespace exe_aw {

// FUNCTION: SpinTires.exe 0x00a19010 ?Valid@State28@exe_aw@@QBEHXZ size=28
int State28::Valid() const {
    if (m_state == 1 || m_state == 5 || m_b != 0) {
        return 1;
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x00a01cd0 ??0Vt26@exe_aw@@QAE@XZ size=26
Vt26::Vt26() {
    m_w06 = 1;
    m_vtbl = (void*) 0x00c1fce8;
    m_08 = 0;
    m_0C = 0;
}

// Residue: target `mov [eax+0xc], cl` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x00a01e10 _update100 size=100
extern "C" void __cdecl update100(State100* self) {
    if (self->m_state == 0x13) {
        self->m_state = self->m_sub;
        self->m_sub = 0;
        self->m_flags |= 0x400;
    }
    if (self->m_state == 0x18 || self->m_state == 0x1f) {
        u16 mask = 8;
        if (self->m_lo & mask) {
            self->m_sub = 4;
            self->m_flags &= ~mask;
        }
        if (self->m_lo & 0x10) {
            self->m_sub = 6;
            self->m_flags &= ~0x10;
        }
        if (self->m_lo & 0x20) {
            self->m_sub = 8;
            self->m_flags &= ~0x20;
        }
    }
}

// Residue: target `push ebp` vs base `<nop>` (FP/frame/EH).
// FUNCTION: SpinTires.exe 0x00a1afd0 @wcslen64@4 size=35
extern "C" u64 __fastcall wcslen64(const u16* s) {
    u64 n = 0;
    while (*s) {
        ++s;
        ++n;
    }
    return n;
}

} // namespace exe_aw

// ---------------------------------------------------------------------------
// Documented blockers (not annotated; evidence only).
//
// FCMOV-select float min/max, 23B each, five copies in this range:
//   0x00a03e20 (max)  0x00a03e40 (min)  0x00a05740 (max)
//   0x00a05760 (min)  0x00a0fd50 (min)
// Retail form: `fucomi %st(1), %st` then `fcmovnb %st(1), %st` (max) or
// `fcmovb %st(1), %st` (min), with the result round-tripped through a 4-byte
// stack slot. MSVC 9 under /fp:precise emits a branchy fcom/fnstsw/jp sequence
// from C++ instead of the conditional move (no float_control pragma in
// VS2008), so these cannot be expressed in single-TU source.
//
// 0x00a01080 31B `__allshl` - CRT 64-bit shift helper. Custom register
//   convention (value in edx:eax, count in cl), not a standard C++ ABI.
//
// 0x00a168e0 89B large object reset - edx is live-in before any write
//   (xor ecx,ecx; cmp ecx,edx), the signature of an /LTCG custom calling
//   convention that single-TU cl.exe /c cannot produce.
// ---------------------------------------------------------------------------
