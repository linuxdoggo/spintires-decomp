#include <math.h>
#include <string.h>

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
// FUNCTION: SpinTires.exe 0x00a0eb80 _copy8_a size=41
extern "C" void __cdecl copy8_a(int* dst, int count, int* src) {
    if (count <= 0) return;
    int* d = dst;
    int* s = src;
    do {
        if (d) { d[0] = s[0]; d[1] = s[1]; }
        d += 2;
    } while (--count);
}

// FUNCTION: SpinTires.exe 0x00a0ed30 _copy8_b size=41
extern "C" void __cdecl copy8_b(int* dst, int count, const int* src) {
    if (count <= 0) return;
    int* d = dst;
    const int* s = src;
    do {
        if (d) { d[0] = s[0]; d[1] = s[1]; }
        d += 2;
    } while (--count);
}

// BLOCKED (register/schedule, 99.48%, 59B): first differing instruction at
// +0x8 target `mov eax, [esp+0x4]` vs base `mov ecx, [esp+0xc]` (the two
// adjacent parameter loads are swapped).  Invariant across 20+ source spellings
// (loop forms, guards, hoisted locals, non-CSE aliases, qualifiers, /O1).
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

// FUNCTION: SpinTires.exe 0x00a0e650 _copy2_b size=45
extern "C" void __cdecl copy2_b(int* dst, int count, const int* src) {
    if (count <= 0) return;
    int* d = dst;
    const int* s = src;
    int c = count;
    do {
        if (d) { d[0] = s[0]; d[1] = s[1]; }
        d += 2;
        s += 2;
    } while (--c);
}
// ---------------------------------------------------------------------------
// 12-float vector accumulate (x87, unrolled 4x by the compiler).
// ---------------------------------------------------------------------------
// BLOCKED (register/schedule, 99.47%, 112B): first differing instruction at
// +0x25 target `fld st, dword ptr [ecx+0x10]; fadd st, dword ptr [eax+0x10]`
// vs base `fld st, dword ptr [eax+0x10]; fadd st, dword ptr [ecx+0x10]`;
// same swap again at +0x49.  MSVC 9 canonicalises commutative x87 FADD load
// order regardless of source operand order, hoisted locals or loop shape.
// FUNCTION: SpinTires.exe 0x00a03500 ?Add@Float12@exe_aw@@QAEXPBM@Z size=112
void Float12::Add(const float* src) {
    float* self = m_v;
    const float* p = src + 4;
    for (int i = 0; i < 4; ++i) self[i] += src[i];
    for (int i = 0; i < 4; ++i) self[i + 4] += p[i];
    for (int i = 0; i < 4; ++i) self[i + 8] += p[i + 4];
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
// Second sweep: field getters, constant getters, int swap and empty bodies.
// ---------------------------------------------------------------------------
namespace exe_aw {

// FUNCTION: SpinTires.exe 0x00a00850 ?Get@Get4A@exe_aw@@QBEHXZ size=4
int Get4A::Get() const { return m_value; }

// FUNCTION: SpinTires.exe 0x00a00860 ?Get@Get0A@exe_aw@@QBEHXZ size=3
int Get0A::Get() const { return m_value; }

// FUNCTION: SpinTires.exe 0x00a01cc0 ?Get@Get8A@exe_aw@@QBEHXZ size=4
int Get8A::Get() const { return m_value; }

// FUNCTION: SpinTires.exe 0x00a01d80 ?GetBuffer@BufA@exe_aw@@QAEPAEXZ size=4
u8* BufA::GetBuffer() { return m_buf; }

// FUNCTION: SpinTires.exe 0x00a0dcb0 ?Get@Get0B@exe_aw@@QBEHXZ size=3
int Get0B::Get() const { return m_value; }

// FUNCTION: SpinTires.exe 0x00a0dd00 ?Get@Get4B@exe_aw@@QBEHXZ size=4
int Get4B::Get() const { return m_value; }

// FUNCTION: SpinTires.exe 0x00a0dd30 ?Get@Get4C@exe_aw@@QBEHXZ size=4
int Get4C::Get() const { return m_value; }

// FUNCTION: SpinTires.exe 0x00a0dd40 ?Get@Get0C@exe_aw@@QBEHXZ size=3
int Get0C::Get() const { return m_value; }

// FUNCTION: SpinTires.exe 0x00a0dd60 ?Get@Get4D@exe_aw@@QBEHXZ size=4
int Get4D::Get() const { return m_value; }

// FUNCTION: SpinTires.exe 0x00a0dd80 ?Get@Get4E@exe_aw@@QBEHXZ size=4
int Get4E::Get() const { return m_value; }

// FUNCTION: SpinTires.exe 0x00a0dda0 ?Get@Get4F@exe_aw@@QBEHXZ size=4
int Get4F::Get() const { return m_value; }

// FUNCTION: SpinTires.exe 0x00a0ddb0 ?Get@Get0D@exe_aw@@QBEHXZ size=3
int Get0D::Get() const { return m_value; }

// FUNCTION: SpinTires.exe 0x00a0ddc0 ?Get@Get4G@exe_aw@@QBEHXZ size=4
int Get4G::Get() const { return m_value; }

// FUNCTION: SpinTires.exe 0x00a0dde0 ?swapInts@exe_aw@@YAXPAH0@Z size=19
void swapInts(int* a, int* b) {
    int t = *a;
    *a = *b;
    *b = t;
}

// FUNCTION: SpinTires.exe 0x00a1ae80 ?zeroInt@exe_aw@@YAHXZ size=3
int zeroInt() { return 0; }

// FUNCTION: SpinTires.exe 0x00a13250 ?const55@exe_aw@@YAHXZ size=6
int const55() { return 0x55; }

// FUNCTION: SpinTires.exe 0x00a13260 ?addrCAAB7C@exe_aw@@YAPAXXZ size=6
void* addrCAAB7C() { return (void*) 0x00caab7c; }

// FUNCTION: SpinTires.exe 0x00a1d6a0 ?addrC25EA0@exe_aw@@YAPAXXZ size=6
void* addrC25EA0() { return (void*) 0x00c25ea0; }

// FUNCTION: SpinTires.exe 0x00a01cf0 _setTrueA@4 size=10
extern "C" void __stdcall setTrueA(bool* p) { *p = true; }

// FUNCTION: SpinTires.exe 0x00a01d00 _setTrueB@4 size=10
extern "C" void __stdcall setTrueB(bool* p) { *p = true; }

// ---------------------------------------------------------------------------
// Empty bodies: the whole function is a single `ret`.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00a057d0 ?emptyA@exe_aw@@YAXXZ size=1
void emptyA() {}
// FUNCTION: SpinTires.exe 0x00a0dce0 ?emptyB@exe_aw@@YAXXZ size=1
void emptyB() {}
// FUNCTION: SpinTires.exe 0x00a0dfb0 ?emptyC@exe_aw@@YAXXZ size=1
void emptyC() {}
// FUNCTION: SpinTires.exe 0x00a0e000 ?emptyD@exe_aw@@YAXXZ size=1
void emptyD() {}
// FUNCTION: SpinTires.exe 0x00a0e020 ?emptyE@exe_aw@@YAXXZ size=1
void emptyE() {}
// FUNCTION: SpinTires.exe 0x00a0e050 ?emptyF@exe_aw@@YAXXZ size=1
void emptyF() {}
// FUNCTION: SpinTires.exe 0x00a0e070 ?emptyG@exe_aw@@YAXXZ size=1
void emptyG() {}
// FUNCTION: SpinTires.exe 0x00a0e0d0 ?emptyH@exe_aw@@YAXXZ size=1
void emptyH() {}
// FUNCTION: SpinTires.exe 0x00a0e0e0 ?emptyI@exe_aw@@YAXXZ size=1
void emptyI() {}
// FUNCTION: SpinTires.exe 0x00a0e0f0 ?emptyJ@exe_aw@@YAXXZ size=1
void emptyJ() {}
// FUNCTION: SpinTires.exe 0x00a0e120 ?emptyK@exe_aw@@YAXXZ size=1
void emptyK() {}
// FUNCTION: SpinTires.exe 0x00a0e180 ?emptyL@exe_aw@@YAXXZ size=1
void emptyL() {}
// FUNCTION: SpinTires.exe 0x00a0e190 ?emptyM@exe_aw@@YAXXZ size=1
void emptyM() {}
// FUNCTION: SpinTires.exe 0x00a0e450 ?emptyN@exe_aw@@YAXXZ size=1
void emptyN() {}
// FUNCTION: SpinTires.exe 0x00a0e470 ?emptyO@exe_aw@@YAXXZ size=1
void emptyO() {}
// FUNCTION: SpinTires.exe 0x00a0e680 ?emptyP@exe_aw@@YAXXZ size=1
void emptyP() {}
// FUNCTION: SpinTires.exe 0x00a0e690 ?emptyQ@exe_aw@@YAXXZ size=1
void emptyQ() {}
// FUNCTION: SpinTires.exe 0x00a12450 ?emptyR@exe_aw@@YAXXZ size=1
void emptyR() {}

// ---------------------------------------------------------------------------
// Square-root wrappers over the CRT _CIsqrt entry with a float roundtrip.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00a03e60 _sqrt_rt_a size=18
extern "C" float __cdecl sqrt_rt_a(float x) {
    x = static_cast<float>(sqrt(x));
    return x;
}

// FUNCTION: SpinTires.exe 0x00a05780 _sqrt_rt_b size=18
extern "C" float __cdecl sqrt_rt_b(float x) {
    x = static_cast<float>(sqrt(x));
    return x;
}

// FUNCTION: SpinTires.exe 0x00a0fd70 _sqrt_rt_c size=18
extern "C" float __cdecl sqrt_rt_c(float x) {
    x = static_cast<float>(sqrt(x));
    return x;
}

// FUNCTION: SpinTires.exe 0x00a03e80 _inv_sqrt_a size=30
extern "C" float __cdecl inv_sqrt_a(float x) {
    return 1.0f / static_cast<float>(sqrt(x));
}

// FUNCTION: SpinTires.exe 0x00a057a0 _inv_sqrt_b size=30
extern "C" float __cdecl inv_sqrt_b(float x) {
    return 1.0f / static_cast<float>(sqrt(x));
}

// FUNCTION: SpinTires.exe 0x00a0fd90 _inv_sqrt_c size=30
extern "C" float __cdecl inv_sqrt_c(float x) {
    return 1.0f / static_cast<float>(sqrt(x));
}

// ---------------------------------------------------------------------------
// Capacity-grow helpers (tagged capacity at +0x08).
// ---------------------------------------------------------------------------
extern "C" int __cdecl FUN_005973d0(int* p, void* self, int cap, int elemSize);

// FUNCTION: SpinTires.exe 0x00a0e140 ?Reserve@ResA@exe_aw@@QAEHPAHH@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
int ResA::Reserve(int* p, int n) {
    int cap = m_capacity & 0x3fffffff;
    if (cap < n) {
        cap *= 2;
        if (n >= cap) {
            cap = n;
        }
        return FUN_005973d0(p, this, cap, 8);
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x00a0e5e0 ?Reserve@ResB@exe_aw@@QAEHPAHH@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
int ResB::Reserve(int* p, int n) {
    int cap = m_capacity & 0x3fffffff;
    if (cap < n) {
        cap *= 2;
        if (n >= cap) {
            cap = n;
        }
        return FUN_005973d0(p, this, cap, 8);
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x00a0ebb0 ?Reserve@ResC@exe_aw@@QAEHPAHH@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
int ResC::Reserve(int* p, int n) {
    int cap = m_capacity & 0x3fffffff;
    if (cap < n) {
        cap *= 2;
        if (n >= cap) {
            cap = n;
        }
        return FUN_005973d0(p, this, cap, 0x20);
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x00a0ecb0 ?Reserve@ResD@exe_aw@@QAEHPAHH@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
int ResD::Reserve(int* p, int n) {
    int cap = m_capacity & 0x3fffffff;
    if (cap < n) {
        cap *= 2;
        if (n >= cap) {
            cap = n;
        }
        return FUN_005973d0(p, this, cap, 0x10);
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x00a0e750 ?Reserve@ResE@exe_aw@@QAEHPAHH@Z size=42
// RELOC: 0x1b REL32 _FUN_005973d0
int ResE::Reserve(int* p, int n) {
    if ((m_capacity & 0x3fffffff) < n) {
        return FUN_005973d0(p, this, n, 8);
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x00a0ee70 ?Reserve@ResF@exe_aw@@QAEHH@Z size=42
// RELOC: 0x1b REL32 _FUN_005973d0
int ResF::Reserve(int n) {
    if ((m_capacity & 0x3fffffff) < n) {
        return FUN_005973d0((int*) 0x00c9d034, this, n, 8);
    }
    return 0;
}

// ---------------------------------------------------------------------------
// push_back over a tagged-capacity vector, growing through FUN_00597460.
// ---------------------------------------------------------------------------
extern "C" void __cdecl FUN_00597460(int* p, void* self, int elemSize);

// FUNCTION: SpinTires.exe 0x00a0ea60 ?Push@PushA@exe_aw@@QAEAAHPAHPBH@Z size=55
// RELOC: 0x19 REL32 _FUN_00597460
int& PushA::Push(int* p, const int* value) {
    if (m_size == (m_capacity & 0x3fffffff)) {
        FUN_00597460(p, this, 4);
    }
    return m_data[m_size++] = *value;
}

// FUNCTION: SpinTires.exe 0x00a0eea0 ?Push@PushB@exe_aw@@QAEAAHPBH@Z size=55
// RELOC: 0x19 REL32 _FUN_00597460
int& PushB::Push(const int* value) {
    if (m_size == (m_capacity & 0x3fffffff)) {
        FUN_00597460((int*) 0x00c9d034, this, 4);
    }
    return m_data[m_size++] = *value;
}

// FUNCTION: SpinTires.exe 0x00a0ef70 ?Push@PushC@exe_aw@@QAEAAHPBH@Z size=55
// RELOC: 0x19 REL32 _FUN_00597460
int& PushC::Push(const int* value) {
    if (m_size == (m_capacity & 0x3fffffff)) {
        FUN_00597460((int*) 0x00c9d034, this, 4);
    }
    return m_data[m_size++] = *value;
}

// Residue: target loads m_data first and adds m_size (`mov eax,[esi]; add eax,
// [esi+4]`); base loads the index first and folds the store into `[ecx+edx]`
// (register/schedule).
// FUNCTION: SpinTires.exe 0x00a01c10 ?Push@PushD@exe_aw@@QAEXPBE@Z size=52
// RELOC: 0x19 REL32 _FUN_00597460
void PushD::Push(const u8* value) {
    if (m_size == (m_capacity & 0x3fffffff)) {
        FUN_00597460((int*) 0x00c9d02c, this, 1);
    }
    u8* slot = m_data + m_size;
    *slot = *value;
    ++m_size;
}

} // namespace exe_aw

// ---------------------------------------------------------------------------
// Tagged-capacity vector release: hand the buffer back to the allocator's
// vtable slot 4, then reset to the empty tagged state.
// ---------------------------------------------------------------------------
namespace exe_aw {

// FUNCTION: SpinTires.exe 0x00a0ec30 ?Release@RelA@exe_aw@@QAEXPAUAlloc@2@@Z size=58
void RelA::Release(Alloc* alloc) {
    m_size = 0;
    if ((m_capacity & 0x80000000) == 0) {
        alloc->Free(m_data, (m_capacity & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_capacity = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00a0ec70 ?Release@RelB@exe_aw@@QAEXPAUAlloc@2@@Z size=57
void RelB::Release(Alloc* alloc) {
    m_size = 0;
    if ((m_capacity & 0x80000000) == 0) {
        alloc->Free(m_data, (m_capacity & 0x3fffffff) * 16);
    }
    m_data = 0;
    m_capacity = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00a0ecf0 ?Release@RelC@exe_aw@@QAEXPAUAlloc@2@@Z size=60
void RelC::Release(Alloc* alloc) {
    m_size = 0;
    if ((m_capacity & 0x80000000) == 0) {
        alloc->Free(m_data, (m_capacity & 0x3fffffff) * 8);
    }
    m_data = 0;
    m_capacity = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00a0ed60 ?Release@RelD@exe_aw@@QAEXPAUAlloc@2@@Z size=58
void RelD::Release(Alloc* alloc) {
    m_size = 0;
    if ((m_capacity & 0x80000000) == 0) {
        alloc->Free(m_data, (m_capacity & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_capacity = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00a0f300 ?Release@RelE@exe_aw@@QAEXPAUAlloc@2@@Z size=57
void RelE::Release(Alloc* alloc) {
    m_size = 0;
    if ((m_capacity & 0x80000000) == 0) {
        alloc->Free(m_data, (m_capacity & 0x3fffffff) * 32);
    }
    m_data = 0;
    m_capacity = 0x80000000;
}


// FUNCTION: SpinTires.exe 0x00a0f340 ?Release@RelF@exe_aw@@QAEXPAUAlloc@2@@Z size=61
void RelF::Release(Alloc* alloc) {
    m_size = 0;
    if ((m_capacity & 0x80000000) == 0) {
        alloc->Free(m_data, (m_capacity & 0x3fffffff) * 20);
    }
    m_data = 0;
    m_capacity = 0x80000000;
}


// ---------------------------------------------------------------------------
// Virtual dispatchers: the second argument is scaled by the element size and
// the call to vtable slot 4 is left as a tail jump.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00a0e4d0 ?Invoke@DispA@exe_aw@@QAEXHH@Z size=18
void DispA::Invoke(int a, int b) { At(a, b * 32); }

// FUNCTION: SpinTires.exe 0x00a0e4f0 ?Invoke@DispB@exe_aw@@QAEXHH@Z size=22
void DispB::Invoke(int a, int b) { At(a, b * 20); }

// FUNCTION: SpinTires.exe 0x00a0e520 ?Invoke@DispC@exe_aw@@QAEXHH@Z size=19
void DispC::Invoke(int a, int b) { At(a, b * 4); }

// FUNCTION: SpinTires.exe 0x00a0e550 ?Invoke@DispD@exe_aw@@QAEXHH@Z size=18
void DispD::Invoke(int a, int b) { At(a, b * 16); }

// FUNCTION: SpinTires.exe 0x00a0e580 ?Invoke@DispE@exe_aw@@QAEXHH@Z size=21
void DispE::Invoke(int a, int b) { At(a, b * 8); }

// FUNCTION: SpinTires.exe 0x00a0e5c0 ?Invoke@DispF@exe_aw@@QAEXHH@Z size=19
void DispF::Invoke(int a, int b) { At(a, b * 4); }

// FUNCTION: SpinTires.exe 0x00a0dc80 ?retSecond@exe_aw@@YAHHH@Z size=5
int retSecond(int a, int b) { return b; }


// ---------------------------------------------------------------------------
// Identity byte-order swaps (little-endian is the native order).
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00a139f0 _PHYSFS_swapSLE32 size=5
extern "C" u32 __cdecl PHYSFS_swapSLE32(u32 v) { return v; }

// FUNCTION: SpinTires.exe 0x00a13a00 _PHYSFS_swapULE32 size=5
extern "C" u32 __cdecl PHYSFS_swapULE32(u32 v) { return v; }

// FUNCTION: SpinTires.exe 0x00a13a10 _PHYSFS_swapSLE16 size=6
extern "C" u16 __cdecl PHYSFS_swapSLE16(u16 v) { return v; }

// FUNCTION: SpinTires.exe 0x00a13a20 _PHYSFS_swapULE16 size=6
extern "C" u16 __cdecl PHYSFS_swapULE16(u16 v) { return v; }


// ---------------------------------------------------------------------------
// 64-bit big-endian swap: a two-word helper assembles the 64-bit result.
// ---------------------------------------------------------------------------
extern "C" u64 __cdecl swap64_hl(u32 lo, u32 hi);

// Residue: target keeps an aligned frame (`push ebp; and esp,-8`) for the 64-bit
// return temporary; base tail-calls without one (FP/frame convention).
// FUNCTION: SpinTires.exe 0x00a13b50 _PHYSFS_swapSBE64 size=26
// RELOC: 0x0f REL32 _swap64_hl
extern "C" u64 __cdecl PHYSFS_swapSBE64(u64 val) {
    return swap64_hl((u32) val, (u32) (val >> 32));
}

// Residue: target keeps an aligned frame (`push ebp; and esp,-8`) for the 64-bit
// return temporary; base tail-calls without one (FP/frame convention).
// FUNCTION: SpinTires.exe 0x00a13b70 _PHYSFS_swapUBE64 size=26
// RELOC: 0x0f REL32 _swap64_hl
extern "C" u64 __cdecl PHYSFS_swapUBE64(u64 val) {
    return swap64_hl((u32) val, (u32) (val >> 32));
}


// ---------------------------------------------------------------------------
// Element-range destroy helpers: call the range destructor when more than one
// element remains.
// ---------------------------------------------------------------------------
extern "C" void __cdecl FUN_00a0e1a0(void* a, int from, int count, int extra);
extern "C" void __cdecl FUN_00a0e320(void* a, int from, int count, int extra);
extern "C" void __cdecl FUN_00a10820(void* a, int from, int count, int extra);

// FUNCTION: SpinTires.exe 0x00a0e9c0 _trim_a size=32
// RELOC: 0x18 REL32 _FUN_00a0e1a0
extern "C" void __cdecl trim_a(void* a, int n, int x) {
    if (n > 1) {
        FUN_00a0e1a0(a, 0, n - 1, x);
    }
}

// FUNCTION: SpinTires.exe 0x00a0ea30 _trim_b size=32
// RELOC: 0x18 REL32 _FUN_00a0e320
extern "C" void __cdecl trim_b(void* a, int n, int x) {
    if (n > 1) {
        FUN_00a0e320(a, 0, n - 1, x);
    }
}

// FUNCTION: SpinTires.exe 0x00a10900 _trim_c size=32
// RELOC: 0x18 REL32 _FUN_00a10820
extern "C" void __cdecl trim_c(void* a, int n, int x) {
    if (n > 1) {
        FUN_00a10820(a, 0, n - 1, x);
    }
}


// FUNCTION: SpinTires.exe 0x00a0efb0 ?Push@PushE@exe_aw@@QAEAAUPair8@2@PAHPBU32@@Z size=65
// RELOC: 0x19 REL32 _FUN_00597460
Pair8& PushE::Push(int* p, const Pair8* value) {
    if (m_size == (m_capacity & 0x3fffffff)) {
        FUN_00597460(p, this, 8);
    }
    Pair8* slot = m_data + m_size;
    if (slot) {
        *slot = *value;
    }
    ++m_size;
    return *slot;
}


// FUNCTION: SpinTires.exe 0x00a0f150 ?Release@RelG@exe_aw@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_aw_alloc
// RELOC: 0x28 DIR32 _g_aw_alloc
void RelG::Release() {
    m_size = 0;
    if ((m_capacity & 0x80000000) == 0) {
        AllocVtbl* vt = *(AllocVtbl**)&g_aw_alloc;
        vt->m_deallocate(&g_aw_alloc, m_data, (m_capacity & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_capacity = 0x80000000;
}


// FUNCTION: SpinTires.exe 0x00a0f100 ?Push@PushF@exe_aw@@QAEAAUPair8@2@PAHPBU32@@Z size=65
// RELOC: 0x19 REL32 _FUN_00597460
Pair8& PushF::Push(int* p, const Pair8* value) {
    if (m_size == (m_capacity & 0x3fffffff)) {
        FUN_00597460(p, this, 8);
    }
    Pair8* slot = m_data + m_size;
    if (slot) {
        *slot = *value;
    }
    ++m_size;
    return *slot;
}

// FUNCTION: SpinTires.exe 0x00a0f050 ?Push@PushG@exe_aw@@QAEAAUPair20@2@PAHPBU32@@Z size=86
// RELOC: 0x19 REL32 _FUN_00597460
Pair20& PushG::Push(int* p, const Pair20* value) {
    if (m_size == (m_capacity & 0x3fffffff)) {
        FUN_00597460(p, this, 0x14);
    }
    Pair20* slot = m_data + m_size;
    if (slot) {
        *slot = *value;
    }
    ++m_size;
    return *slot;
}

// FUNCTION: SpinTires.exe 0x00a0f380 ?Push@PushH@exe_aw@@QAEAAUPair8@2@PBU32@@Z size=65
// RELOC: 0x19 REL32 _FUN_00597460
Pair8& PushH::Push(const Pair8* value) {
    if (m_size == (m_capacity & 0x3fffffff)) {
        FUN_00597460((int*) 0x00c9d034, this, 8);
    }
    Pair8* slot = m_data + m_size;
    if (slot) {
        *slot = *value;
    }
    ++m_size;
    return *slot;
}

// FUNCTION: SpinTires.exe 0x00a0f420 ?Push@PushI@exe_aw@@QAEAAUPair20@2@PBU32@@Z size=86
// RELOC: 0x19 REL32 _FUN_00597460
Pair20& PushI::Push(const Pair20* value) {
    if (m_size == (m_capacity & 0x3fffffff)) {
        FUN_00597460((int*) 0x00c9d034, this, 0x14);
    }
    Pair20* slot = m_data + m_size;
    if (slot) {
        *slot = *value;
    }
    ++m_size;
    return *slot;
}

// FUNCTION: SpinTires.exe 0x00a0f4d0 ?Push@PushJ@exe_aw@@QAEAAUPair8@2@PBU32@@Z size=65
// RELOC: 0x19 REL32 _FUN_00597460
Pair8& PushJ::Push(const Pair8* value) {
    if (m_size == (m_capacity & 0x3fffffff)) {
        FUN_00597460((int*) 0x00c9d034, this, 8);
    }
    Pair8* slot = m_data + m_size;
    if (slot) {
        *slot = *value;
    }
    ++m_size;
    return *slot;
}


// FUNCTION: SpinTires.exe 0x00a107a0 ?Resize@ResizeA@exe_aw@@QAEXPAHH@Z size=90
// RELOC: 0x26 REL32 _FUN_005973d0
void ResizeA::Resize(int* p, int n) {
    if ((m_capacity & 0x3fffffff) < n) {
        int c = (m_capacity & 0x3fffffff) * 2;
        if (n >= c) {
            c = n;
        }
        FUN_005973d0(p, this, c, 8);
    }
    int old = m_size;
    int count = n - old;
    E8* slot = m_data + old;
    for (int i = 0; i < count; ++i) {
        if (slot) {
            slot->m_flag = 0;
        }
        ++slot;
    }
    m_size = n;
}

// FUNCTION: SpinTires.exe 0x00a108a0 ?Resize@ResizeB@exe_aw@@QAEXH@Z size=90
// RELOC: 0x26 REL32 _FUN_005973d0
void ResizeB::Resize(int n) {
    if ((m_capacity & 0x3fffffff) < n) {
        int c = (m_capacity & 0x3fffffff) * 2;
        if (n >= c) {
            c = n;
        }
        FUN_005973d0((int*) 0x00c9d034, this, c, 8);
    }
    int old = m_size;
    int count = n - old;
    E8* slot = m_data + old;
    for (int i = 0; i < count; ++i) {
        if (slot) {
            slot->m_flag = 0;
        }
        ++slot;
    }
    m_size = n;
}


// FUNCTION: SpinTires.exe 0x00a0f190 ?Release@RelH@exe_aw@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_aw_alloc
// RELOC: 0x27 DIR32 _g_aw_alloc
void RelH::Release() {
    m_size = 0;
    if ((m_capacity & 0x80000000) == 0) {
        AllocVtbl* vt = *(AllocVtbl**)&g_aw_alloc;
        vt->m_deallocate(&g_aw_alloc, m_data, (m_capacity & 0x3fffffff) * 16);
    }
    m_data = 0;
    m_capacity = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00a0f1d0 ?Release@RelI@exe_aw@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_aw_alloc
// RELOC: 0x2a DIR32 _g_aw_alloc
void RelI::Release() {
    m_size = 0;
    if ((m_capacity & 0x80000000) == 0) {
        AllocVtbl* vt = *(AllocVtbl**)&g_aw_alloc;
        vt->m_deallocate(&g_aw_alloc, m_data, (m_capacity & 0x3fffffff) * 8);
    }
    m_data = 0;
    m_capacity = 0x80000000;
}


// Residue: target assigns the counter to eax and the slot pointer to edx; base
// mirrors them (register/schedule).
// FUNCTION: SpinTires.exe 0x00a0e780 ?Grow@GrowA@exe_aw@@QAEPAUE8@2@H@Z size=59
E8* GrowA::Grow(int n) {
    int old = m_size;
    m_size = old + n;
    E8* p = m_data + old;
    for (int i = 0; i < n; ++i) {
        if (p) {
            p->m_flag = 0;
        }
        ++p;
    }
    return m_data + old;
}


// ---------------------------------------------------------------------------
// Thin CRT allocator wrappers.
// ---------------------------------------------------------------------------
extern "C" __declspec(dllimport) void __cdecl free(void* p);
extern "C" __declspec(dllimport) void* __cdecl malloc(unsigned int size);

// FUNCTION: SpinTires.exe 0x00a13200 _free_second size=13
extern "C" void __cdecl free_second(int unused, void* p) {
    free(p);
}

// FUNCTION: SpinTires.exe 0x00a13210 _alloc_mul size=20
extern "C" void* __cdecl alloc_mul(int a, int n, int size) {
    return malloc(n * size);
}


// ---------------------------------------------------------------------------
// Release through the per-thread allocator.
// ---------------------------------------------------------------------------
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// FUNCTION: SpinTires.exe 0x00a0e720 ?tls_release_720@exe_aw@@YAXPAX@Z size=39
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
void __cdecl tls_release_720(void* p) {
    if (!p) {
        return;
    }
    TlsBlock* tb = (TlsBlock*) TlsGetValue(*(unsigned long*) 0x00cba834);
    tb->m_alloc->Free(p, 0x14c);
}

} // namespace exe_aw

// ---------------------------------------------------------------------------
// Third sweep (coverage): global getters, CRT wrappers, forwarders and the
// u16/int push and resize families.
// ---------------------------------------------------------------------------
extern "C" char* g_AW_UserDir;                    // 0x00ccc730
extern "C" char* g_AW_BaseDir;                    // 0x00ccc72c
extern "C" int g_AW_IsInit;                       // 0x00ccc714
extern "C" const char g_AW_DirSeparator[];        // 0xcab4a8
extern "C" const char* const g_AW_ArchiveTypes[]; // 0xcab5e4

namespace exe_aw {

// FUNCTION: SpinTires.exe 0x00a1db00 _PHYSFS_symbolicLinksPermitted size=6
// RELOC: 0x1 DIR32 _g_AW_SymbolicLinks
extern "C" int __cdecl PHYSFS_symbolicLinksPermitted() {
    return g_AW_SymbolicLinks;
}

// FUNCTION: SpinTires.exe 0x00a1dba0 _PHYSFS_getUserDir size=6
// RELOC: 0x1 DIR32 _g_AW_UserDir
extern "C" char* __cdecl PHYSFS_getUserDir() {
    return g_AW_UserDir;
}

// FUNCTION: SpinTires.exe 0x00a1dbb0 _PHYSFS_getBaseDir size=6
// RELOC: 0x1 DIR32 _g_AW_BaseDir
extern "C" char* __cdecl PHYSFS_getBaseDir() {
    return g_AW_BaseDir;
}

// FUNCTION: SpinTires.exe 0x00a1dbc0 _PHYSFS_getDirSeparator size=6
// RELOC: 0x1 DIR32 _g_AW_DirSeparator
extern "C" const char* __cdecl PHYSFS_getDirSeparator() {
    return g_AW_DirSeparator;
}

// FUNCTION: SpinTires.exe 0x00a1dc10 _PHYSFS_supportedArchiveTypes size=6
// RELOC: 0x1 DIR32 _g_AW_ArchiveTypes
extern "C" const char* const* __cdecl PHYSFS_supportedArchiveTypes() {
    return g_AW_ArchiveTypes;
}

// FUNCTION: SpinTires.exe 0x00a1dc20 _PHYSFS_isInit size=6
// RELOC: 0x1 DIR32 _g_AW_IsInit
extern "C" int __cdecl PHYSFS_isInit() {
    return g_AW_IsInit;
}

// ---------------------------------------------------------------------------
// Kernel mutex creation (attributes/owner/name all defaulted).
// ---------------------------------------------------------------------------
extern "C" __declspec(dllimport) void* __stdcall CreateMutexA(void* attrs, int initial, const char* name);

// FUNCTION: SpinTires.exe 0x00a1aed0 _create_mutex size=13
// RELOC: 0x8 DIR32 __imp__CreateMutexA@12
extern "C" void* __cdecl create_mutex() {
    return CreateMutexA(0, 0, 0);
}

// ---------------------------------------------------------------------------
// u16/int push_back over a tagged-capacity vector.
// ---------------------------------------------------------------------------
extern "C" void __cdecl FUN_00597460(int* p, void* self, int elemSize);

// FUNCTION: SpinTires.exe 0x00a008f0 ?Push@PushK@exe_aw@@QAEAAGPAGPBG@Z size=57
// RELOC: 0x19 REL32 _FUN_00597460
u16& PushK::Push(u16* p, const u16* value) {
    if (m_size == (m_capacity & 0x3fffffff)) {
        FUN_00597460((int*) p, this, 2);
    }
    return m_data[m_size++] = *value;
}

// FUNCTION: SpinTires.exe 0x00a00a50 ?Push@PushL@exe_aw@@QAEAAGPBG@Z size=57
// RELOC: 0x19 REL32 _FUN_00597460
u16& PushL::Push(const u16* value) {
    if (m_size == (m_capacity & 0x3fffffff)) {
        FUN_00597460((int*) 0x00c9d034, this, 2);
    }
    return m_data[m_size++] = *value;
}

// FUNCTION: SpinTires.exe 0x00a0e8a0 ?Push@PushM@exe_aw@@QAEAAHPAHPBH@Z size=55
// RELOC: 0x19 REL32 _FUN_00597460
int& PushM::Push(int* p, const int* value) {
    if (m_size == (m_capacity & 0x3fffffff)) {
        FUN_00597460(p, this, 4);
    }
    return m_data[m_size++] = *value;
}

// ---------------------------------------------------------------------------
// Range destroy helpers (three more copies of the trim shape).
// ---------------------------------------------------------------------------
extern "C" void __cdecl FUN_00a0de30(void* a, int from, int count, int extra);

// FUNCTION: SpinTires.exe 0x00a0e7c0 _trim_d size=32
// RELOC: 0x18 REL32 _FUN_00a0de30
extern "C" void __cdecl trim_d(void* a, int n, int x) {
    if (n > 1) {
        FUN_00a0de30(a, 0, n - 1, x);
    }
}

// ---------------------------------------------------------------------------
// Tagged-capacity release through the global allocator (inline spelling).
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00a0f210 ?Release@RelJ@exe_aw@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_aw_alloc
// RELOC: 0x28 DIR32 _g_aw_alloc
void RelJ::Release() {
    m_size = 0;
    if ((m_capacity & 0x80000000) == 0) {
        AllocVtbl* vt = *(AllocVtbl**)&g_aw_alloc;
        vt->m_deallocate(&g_aw_alloc, m_data, (m_capacity & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_capacity = 0x80000000;
}

// ---------------------------------------------------------------------------
// Accumulate and keep the running maximum; only the second argument is used.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00a01c50 ?Add@Acc8@exe_aw@@QAEXHH@Z size=32
void Acc8::Add(int unused, int n) {
    m_value += n;
    m_max = m_value > m_max ? m_value : m_max;
}

// ---------------------------------------------------------------------------
// Key triple equality through pointers.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00a056c0 ?Equals@CKey3@exe_aw@@QBEXPA_NPBU12@@Z size=63
void CKey3::Equals(bool* out, const CKey3* other) const {
    if (*m_p0 == *other->m_p0 && *m_p1 == *other->m_p1 && m_c == other->m_c) {
        *out = true;
    } else {
        *out = false;
    }
}

// ---------------------------------------------------------------------------
// Two-argument wrapper around a thiscall method.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00a034f0 _wrap_2d10 size=15
// RELOC: 0xa REL32 ?Method@WCall@exe_aw@@QAEXH@Z
extern "C" void __cdecl wrap_2d10(WCall* self, int x) {
    self->Method(x);
}

// ---------------------------------------------------------------------------
// IAT thunks: tail jumps into the import slots.
// ---------------------------------------------------------------------------
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

// FUNCTION: SpinTires.exe 0x00a0107a _floor_thunk size=6
extern "C" double __cdecl floor_thunk(double x) {
    return floor(x);
}

// FUNCTION: SpinTires.exe 0x00a1af60 _get_tid size=6
// RELOC: 0x2 DIR32 __imp__GetCurrentThreadId@0
extern "C" unsigned long __cdecl get_tid() {
    return GetCurrentThreadId();
}

// ---------------------------------------------------------------------------
// Last-error accessor: drop the pending error and return its message buffer.
// ---------------------------------------------------------------------------
extern "C" int* __cdecl FUN_00a1df70();

// FUNCTION: SpinTires.exe 0x00a1e1a0 _PHYSFS_getLastError size=29
// RELOC: 0x1 REL32 _FUN_00a1df70
extern "C" char* __cdecl PHYSFS_getLastError() {
    int* e = FUN_00a1df70();
    if (!e || !e[1]) {
        return 0;
    }
    e[1] = 0;
    return (char*) (e + 2);
}

// ---------------------------------------------------------------------------
// Import thunk and thin PhysFS wrappers.
// ---------------------------------------------------------------------------
extern "C" __declspec(dllimport) void __cdecl free(void* p);

// FUNCTION: SpinTires.exe 0x00a1d840 _free_thunk size=6
extern "C" void __cdecl free_thunk(void* p) {
    free(p);
}

extern "C" int __cdecl PHYSFS_removeFromSearchPathCheck(const char* dir, int removeAll);

// FUNCTION: SpinTires.exe 0x00a1fba0 _PHYSFS_removeFromSearchPath size=16
// RELOC: 0x8 REL32 _PHYSFS_removeFromSearchPathCheck
extern "C" int __cdecl PHYSFS_removeFromSearchPath(const char* dir) {
    return PHYSFS_removeFromSearchPathCheck(dir, 1);
}

extern "C" char* __cdecl PHYSFS_getRealDir(const char* p);

// FUNCTION: SpinTires.exe 0x00a1fd60 _PHYSFS_exists size=20
// RELOC: 0x6 REL32 _PHYSFS_getRealDir
extern "C" int __cdecl PHYSFS_exists(const char* p) {
    return PHYSFS_getRealDir(p) != 0;
}

// ---------------------------------------------------------------------------
// Resize to n elements without initialising the tail.
// ---------------------------------------------------------------------------
extern "C" int __cdecl FUN_005973d0(int* p, void* self, int cap, int elemSize);

// FUNCTION: SpinTires.exe 0x00a0e930 ?Resize@ResizeC@exe_aw@@QAEXPAHH@Z size=53
// RELOC: 0x26 REL32 _FUN_005973d0
void ResizeC::Resize(int* p, int n) {
    if ((m_capacity & 0x3fffffff) < n) {
        int c = (m_capacity & 0x3fffffff) * 2;
        if (n >= c) {
            c = n;
        }
        FUN_005973d0(p, this, c, 8);
    }
    m_size = n;
}

// FUNCTION: SpinTires.exe 0x00a0eee0 ?Resize@ResizeD@exe_aw@@QAEXH@Z size=53
// RELOC: 0x26 REL32 _FUN_005973d0
void ResizeD::Resize(int n) {
    if ((m_capacity & 0x3fffffff) < n) {
        int c = (m_capacity & 0x3fffffff) * 2;
        if (n >= c) {
            c = n;
        }
        FUN_005973d0((int*) 0x00c9d034, this, c, 8);
    }
    m_size = n;
}

} // namespace exe_aw

// ---------------------------------------------------------------------------
// Fourth sweep (coverage): the global-allocator release template family.
// Each instantiation clears the size, calls vtable slot 4 of the allocator
// pinned at 0x00c9d034 with (m_capacity & 0x3fffffff) * ElemSize bytes, then
// resets the tagged capacity.
// ---------------------------------------------------------------------------
namespace exe_aw {

template<int ElemSize, int Tag>
struct RelScale {
    void* m_data;        // +0x00
    int m_size;          // +0x04
    int m_capacity;      // +0x08
    void Release();
};
typedef RelScale<4, 1> RelScaleCheck;
DECOMP_OFFSET_ASSERT(RelScaleCheck, m_size, 0x04);
DECOMP_OFFSET_ASSERT(RelScaleCheck, m_capacity, 0x08);

extern "C" Alloc g_AW_Alloc; // 0x00c9d034

template<int ElemSize, int Tag>
void RelScale<ElemSize, Tag>::Release() {
    m_size = 0;
    if ((m_capacity & 0x80000000) == 0) {
        Alloc* a = (Alloc*)(void*)&g_AW_Alloc;
        a->Free(m_data, (m_capacity & 0x3fffffff) * ElemSize);
    }
    m_data = 0;
    m_capacity = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00a0f610 ?Release@?$RelScale@$03$00@exe_aw@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_AW_Alloc
// RELOC: 0x28 DIR32 _g_AW_Alloc
template void RelScale<4, 1>::Release();

// FUNCTION: SpinTires.exe 0x00a0f670 ?Release@?$RelScale@$0BA@$01@exe_aw@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_AW_Alloc
// RELOC: 0x27 DIR32 _g_AW_Alloc
template void RelScale<16, 2>::Release();

// FUNCTION: SpinTires.exe 0x00a0f6d0 ?Release@?$RelScale@$07$02@exe_aw@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_AW_Alloc
// RELOC: 0x2a DIR32 _g_AW_Alloc
template void RelScale<8, 3>::Release();

// FUNCTION: SpinTires.exe 0x00a0f750 ?Release@?$RelScale@$03$03@exe_aw@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_AW_Alloc
// RELOC: 0x28 DIR32 _g_AW_Alloc
template void RelScale<4, 4>::Release();

// FUNCTION: SpinTires.exe 0x00a0f7b0 ?Release@?$RelScale@$0CA@$04@exe_aw@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_AW_Alloc
// RELOC: 0x27 DIR32 _g_AW_Alloc
template void RelScale<32, 5>::Release();

// FUNCTION: SpinTires.exe 0x00a0f7f0 ?Release@?$RelScale@$0BE@$05@exe_aw@@QAEXXZ size=64
// RELOC: 0x15 DIR32 _g_AW_Alloc
// RELOC: 0x2b DIR32 _g_AW_Alloc
template void RelScale<20, 6>::Release();

// FUNCTION: SpinTires.exe 0x00a0f830 ?Release@?$RelScale@$0BA@$06@exe_aw@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_AW_Alloc
// RELOC: 0x27 DIR32 _g_AW_Alloc
template void RelScale<16, 7>::Release();

// FUNCTION: SpinTires.exe 0x00a0f870 ?Release@?$RelScale@$03$07@exe_aw@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_AW_Alloc
// RELOC: 0x28 DIR32 _g_AW_Alloc
template void RelScale<4, 8>::Release();

// FUNCTION: SpinTires.exe 0x00a0f8b0 ?Release@?$RelScale@$03$08@exe_aw@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_AW_Alloc
// RELOC: 0x28 DIR32 _g_AW_Alloc
template void RelScale<4, 9>::Release();

// FUNCTION: SpinTires.exe 0x00a0f8f0 ?Release@?$RelScale@$0BA@$09@exe_aw@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_AW_Alloc
// RELOC: 0x27 DIR32 _g_AW_Alloc
template void RelScale<16, 10>::Release();

// FUNCTION: SpinTires.exe 0x00a0f930 ?Release@?$RelScale@$07$0L@@exe_aw@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_AW_Alloc
// RELOC: 0x2a DIR32 _g_AW_Alloc
template void RelScale<8, 11>::Release();

// FUNCTION: SpinTires.exe 0x00a0fa70 ?Release@?$RelScale@$07$0M@@exe_aw@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_AW_Alloc
// RELOC: 0x2a DIR32 _g_AW_Alloc
template void RelScale<8, 12>::Release();

// FUNCTION: SpinTires.exe 0x00a0fab0 ?Release@?$RelScale@$03$0N@@exe_aw@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_AW_Alloc
// RELOC: 0x28 DIR32 _g_AW_Alloc
template void RelScale<4, 13>::Release();

// FUNCTION: SpinTires.exe 0x00a0faf0 ?Release@?$RelScale@$0CA@$0O@@exe_aw@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_AW_Alloc
// RELOC: 0x27 DIR32 _g_AW_Alloc
template void RelScale<32, 14>::Release();

// FUNCTION: SpinTires.exe 0x00a0fb50 ?Release@?$RelScale@$0BE@$0P@@exe_aw@@QAEXXZ size=64
// RELOC: 0x15 DIR32 _g_AW_Alloc
// RELOC: 0x2b DIR32 _g_AW_Alloc
template void RelScale<20, 15>::Release();

// FUNCTION: SpinTires.exe 0x00a0fbd0 ?Release@?$RelScale@$0CA@$0BA@@exe_aw@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_AW_Alloc
// RELOC: 0x27 DIR32 _g_AW_Alloc
template void RelScale<32, 16>::Release();

// FUNCTION: SpinTires.exe 0x00a0fc10 ?Release@?$RelScale@$0BE@$0BB@@exe_aw@@QAEXXZ size=64
// RELOC: 0x15 DIR32 _g_AW_Alloc
// RELOC: 0x2b DIR32 _g_AW_Alloc
template void RelScale<20, 17>::Release();

// FUNCTION: SpinTires.exe 0x00a0fc50 ?Release@?$RelScale@$0BE@$0BC@@exe_aw@@QAEXXZ size=64
// RELOC: 0x15 DIR32 _g_AW_Alloc
// RELOC: 0x2b DIR32 _g_AW_Alloc
template void RelScale<20, 18>::Release();

// FUNCTION: SpinTires.exe 0x00a109d0 ?Release@?$RelScale@$03$0BD@@exe_aw@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_AW_Alloc
// RELOC: 0x28 DIR32 _g_AW_Alloc
template void RelScale<4, 19>::Release();

// FUNCTION: SpinTires.exe 0x00a10a10 ?Release@?$RelScale@$03$0BE@@exe_aw@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_AW_Alloc
// RELOC: 0x28 DIR32 _g_AW_Alloc
template void RelScale<4, 20>::Release();

} // namespace exe_aw

// ---------------------------------------------------------------------------
// Fifth sweep (coverage): capacity-growth-and-append template family.
// Reserve room for n more ElemSize-byte elements through FUN_005973d0, then
// return the pointer to the newly reserved tail at the old size.
// ---------------------------------------------------------------------------
namespace exe_aw {

template<int ElemSize, int Tag>
struct GrowT {
    u8* m_data;          // +0x00
    int m_size;          // +0x04
    int m_capacity;      // +0x08
    u8* GrowCtx(int* ctx, int n);
    u8* GrowGlobal(int n);
private:
    __forceinline u8* Impl(int* ctx, int n) {
        int old = m_size;
        int want = old + n;
        if ((m_capacity & 0x3fffffff) < want) {
            int cap = (m_capacity & 0x3fffffff) * 2;
            if (want >= cap) {
                cap = want;
            }
            FUN_005973d0(ctx, this, cap, ElemSize);
        }
        u8* base = m_data;
        m_size += n;
        return base + old * ElemSize;
    }
};
typedef GrowT<8, 1> GrowTCheck;
DECOMP_OFFSET_ASSERT(GrowTCheck, m_size, 0x04);
DECOMP_OFFSET_ASSERT(GrowTCheck, m_capacity, 0x08);

template<int ElemSize, int Tag>
u8* GrowT<ElemSize, Tag>::GrowCtx(int* ctx, int n) {
    return Impl(ctx, n);
}

template<int ElemSize, int Tag>
u8* GrowT<ElemSize, Tag>::GrowGlobal(int n) {
    return Impl((int*) 0x00c9d034, n);
}

// FUNCTION: SpinTires.exe 0x00a0e970 ?GrowCtx@?$GrowT@$07$00@exe_aw@@QAEPAEPAHH@Z size=66
template u8* GrowT<8, 1>::GrowCtx(int*, int);

// FUNCTION: SpinTires.exe 0x00a0ef20 ?GrowGlobal@?$GrowT@$07$01@exe_aw@@QAEPAEH@Z size=66
template u8* GrowT<8, 2>::GrowGlobal(int);

// FUNCTION: SpinTires.exe 0x00a0f000 ?GrowCtx@?$GrowT@$0CA@$02@exe_aw@@QAEPAEPAHH@Z size=68
template u8* GrowT<32, 3>::GrowCtx(int*, int);

// FUNCTION: SpinTires.exe 0x00a0f0b0 ?GrowCtx@?$GrowT@$0BA@$03@exe_aw@@QAEPAEPAHH@Z size=68
template u8* GrowT<16, 4>::GrowCtx(int*, int);

// FUNCTION: SpinTires.exe 0x00a0f3d0 ?GrowGlobal@?$GrowT@$0CA@$04@exe_aw@@QAEPAEH@Z size=68
template u8* GrowT<32, 5>::GrowGlobal(int);

// FUNCTION: SpinTires.exe 0x00a0f480 ?GrowGlobal@?$GrowT@$0BA@$05@exe_aw@@QAEPAEH@Z size=68
template u8* GrowT<16, 6>::GrowGlobal(int);

} // namespace exe_aw

// ---------------------------------------------------------------------------
// Sixth sweep (coverage): small thiscall dispatchers and state updates.
// ---------------------------------------------------------------------------
namespace exe_aw {

struct InnerB {
    virtual void v0();
    virtual void v1();
    virtual void Fetch(u8* out);
};
struct HostB {
    u8 m_pad00[8];       // +0x00
    InnerB* m_inner;     // +0x08
    u8* Fetch(u8* out);
};
DECOMP_OFFSET_ASSERT(HostB, m_inner, 0x08);

// FUNCTION: SpinTires.exe 0x00a011b0 ?Fetch@HostB@exe_aw@@QAEPAEPAE@Z size=38
u8* HostB::Fetch(u8* out) {
    if (m_inner) {
        m_inner->Fetch(out);
    } else {
        *out = 0;
    }
    return out;
}

struct InnerC {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Apply(int value, int flag);
};
struct HostC {
    u8 m_pad00[8];       // +0x00
    InnerC* m_inner;     // +0x08
    HostC* Apply(int value);
};
DECOMP_OFFSET_ASSERT(HostC, m_inner, 0x08);

// FUNCTION: SpinTires.exe 0x00a015d0 ?Apply@HostC@exe_aw@@QAEPAU12@H@Z size=26
HostC* HostC::Apply(int value) {
    m_inner->Apply(value, 1);
    return this;
}

struct Cursor {
    u8 m_pad00[8];       // +0x00
    int m_pos;           // +0x08
    int m_max;           // +0x0c
    int Adjust(int delta, int mode);
};
DECOMP_OFFSET_ASSERT(Cursor, m_pos, 0x08);
DECOMP_OFFSET_ASSERT(Cursor, m_max, 0x0c);

// FUNCTION: SpinTires.exe 0x00a01c70 ?Adjust@Cursor@exe_aw@@QAEHHH@Z size=70
int Cursor::Adjust(int delta, int mode) {
    switch (mode) {
    case 0:
        m_pos = delta;
        break;
    case 1:
        m_pos += delta;
        break;
    case 2:
        m_pos = m_max - delta;
        break;
    }
    int pos = m_pos;
    int max = m_max;
    if (pos > max) {
        m_max = pos;
        return 0;
    } else {
        m_max = max;
        return 0;
    }
}

struct ApplyTarget {
    void Apply(void* p);
};
struct HostD {
    void ApplyAll(void* p);
};

// FUNCTION: SpinTires.exe 0x00a02160 ?ApplyAll@HostD@exe_aw@@QAEXPAX@Z size=61
// RELOC: 0x0a REL32 _FUN_005a3ea0
// RELOC: 0x16 REL32 _FUN_005a3ea0
// RELOC: 0x22 REL32 _FUN_005a3ea0
// RELOC: 0x34 REL32 _FUN_005a3ea0
void HostD::ApplyAll(void* p) {
    ((ApplyTarget*) this)->Apply(p);
    ((ApplyTarget*) ((u8*) this + 0x30))->Apply((u8*) p + 0x60);
    ((ApplyTarget*) ((u8*) this + 0x60))->Apply((u8*) p + 0x30);
    ((ApplyTarget*) ((u8*) this + 0x90))->Apply((u8*) p + 0x90);
}

// FUNCTION: SpinTires.exe 0x00a021a0 ?apply_all_pair@exe_aw@@YAXPAX0@Z size=63
// RELOC: 0x0e REL32 _FUN_005a3ea0
// RELOC: 0x1a REL32 _FUN_005a3ea0
// RELOC: 0x26 REL32 _FUN_005a3ea0
// RELOC: 0x38 REL32 _FUN_005a3ea0
void __cdecl apply_all_pair(void* b, void* a) {
    ((ApplyTarget*) b)->Apply(a);
    ((ApplyTarget*) ((u8*) b + 0x30))->Apply((u8*) a + 0x60);
    ((ApplyTarget*) ((u8*) b + 0x60))->Apply((u8*) a + 0x30);
    ((ApplyTarget*) ((u8*) b + 0x90))->Apply((u8*) a + 0x90);
}

} // namespace exe_aw

// ---------------------------------------------------------------------------
// Seventh sweep (coverage): resize-and-fill template family.
// ---------------------------------------------------------------------------
namespace exe_aw {

template<int ElemSize, int Tag>
struct AssignFill {
    u8* m_data;          // +0x00
    int m_size;          // +0x04
    int m_capacity;      // +0x08
    void AssignCtx(int* ctx, int n, const u8* value);
    void AssignGlobal(int n, const u8* value);
private:
    __forceinline void Impl(int* ctx, int n, const u8* value) {
        int cap0 = m_capacity & 0x3fffffff;
        if (cap0 < n) {
            int cap = cap0 * 2;
            if (n >= cap) {
                cap = n;
            }
            FUN_005973d0(ctx, this, cap, ElemSize);
        }
        int old = m_size;
        int count = n - old;
        u8* base = m_data + old;
        for (int i = 0; i < count; ++i) {
            base[i] = *value;
        }
        m_size = n;
    }
};
typedef AssignFill<1, 1> AssignFillCheck;
DECOMP_OFFSET_ASSERT(AssignFillCheck, m_size, 0x04);
DECOMP_OFFSET_ASSERT(AssignFillCheck, m_capacity, 0x08);

template<int ElemSize, int Tag>
void AssignFill<ElemSize, Tag>::AssignCtx(int* ctx, int n, const u8* value) {
    Impl(ctx, n, value);
}

template<int ElemSize, int Tag>
void AssignFill<ElemSize, Tag>::AssignGlobal(int n, const u8* value) {
    Impl((int*) 0x00c9d034, n, value);
}

// FUNCTION: SpinTires.exe 0x00a00b30 ?AssignCtx@?$AssignFill@$00$00@exe_aw@@QAEXPAHHPBE@Z size=88
template void AssignFill<1, 1>::AssignCtx(int*, int, const u8*);

// FUNCTION: SpinTires.exe 0x00a00c30 ?AssignGlobal@?$AssignFill@$00$01@exe_aw@@QAEXHPBE@Z size=88
template void AssignFill<1, 2>::AssignGlobal(int, const u8*);

struct U48 {
    int m_v0, m_v1, m_v2, m_v3, m_v4, m_v5;
    int m_v6, m_v7, m_v8, m_v9, m_v10, m_v11;
};
DECOMP_SIZE_ASSERT(U48, 0x30);

__forceinline void Copy48(U48& dst, const U48& src) {
    dst.m_v0 = src.m_v0;
    dst.m_v1 = src.m_v1;
    dst.m_v2 = src.m_v2;
    dst.m_v3 = src.m_v3;
    dst.m_v4 = src.m_v4;
    dst.m_v5 = src.m_v5;
    dst.m_v6 = src.m_v6;
    dst.m_v7 = src.m_v7;
    dst.m_v8 = src.m_v8;
    dst.m_v9 = src.m_v9;
    dst.m_v10 = src.m_v10;
    dst.m_v11 = src.m_v11;
}

template<int Tag>
struct Assign48 {
    U48* m_data;         // +0x00
    int m_size;          // +0x04
    int m_capacity;      // +0x08
    void AssignCtx(int* ctx, int n, const U48* value);
    void AssignGlobal(int n, const U48* value);
private:
    __forceinline void Impl(int* ctx, int n, const U48* value) {
        int cap0 = m_capacity & 0x3fffffff;
        if (cap0 < n) {
            int cap = cap0 * 2;
            if (n >= cap) {
                cap = n;
            }
            FUN_005973d0(ctx, this, cap, 0x30);
        }
        int old = m_size;
        int count = n - old;
        U48* base = m_data + old;
        for (int i = 0; i < count; ++i) {
            Copy48(base[i], *value);
        }
        m_size = n;
    }
};
typedef Assign48<1> Assign48Check;
DECOMP_OFFSET_ASSERT(Assign48Check, m_size, 0x04);
DECOMP_OFFSET_ASSERT(Assign48Check, m_capacity, 0x08);

template<int Tag>
void Assign48<Tag>::AssignCtx(int* ctx, int n, const U48* value) {
    Impl(ctx, n, value);
}

template<int Tag>
void Assign48<Tag>::AssignGlobal(int n, const U48* value) {
    Impl((int*) 0x00c9d034, n, value);
}

// Residue: target `add eax, 0x20` vs base `add eax, 0x8` (register/schedule).
// FUNCTION: SpinTires.exe 0x00a00a90 ?AssignCtx@?$Assign48@$00@exe_aw@@QAEXPAHHPBUU48@2@@Z size=159
template void Assign48<1>::AssignCtx(int*, int, const U48*);

// Residue: target `add eax, 0x20` vs base `add eax, 0x8` (register/schedule).
// FUNCTION: SpinTires.exe 0x00a00b90 ?AssignGlobal@?$Assign48@$01@exe_aw@@QAEXHPBUU48@2@@Z size=159
template void Assign48<2>::AssignGlobal(int, const U48*);

} // namespace exe_aw

// ---------------------------------------------------------------------------
// Eighth sweep (coverage): TLS bump-allocator reserve/release templates.
// ---------------------------------------------------------------------------
namespace exe_aw {

extern "C" unsigned long g_AW_TlsIndex; // 0x00cba834

extern "C" void __cdecl FUN_005a25a0(unsigned size);

struct TlsBumpBlock {
    u8 m_pad00[8];       // +0x00
    int m_limit;         // +0x08
    unsigned m_cursor;   // +0x0c
    unsigned m_end;      // +0x10
    void* GrowHook(unsigned size);
    void ShrinkHook(void* p, int aligned);
};
DECOMP_OFFSET_ASSERT(TlsBumpBlock, m_limit, 0x08);
DECOMP_OFFSET_ASSERT(TlsBumpBlock, m_cursor, 0x0c);
DECOMP_OFFSET_ASSERT(TlsBumpBlock, m_end, 0x10);

template<int Scale, int Tag>
struct TlsBump {
    static void* Grow(int n);
    static void Shrink(void* p, int n);
};

template<int Scale, int Tag>
void* TlsBump<Scale, Tag>::Grow(int n) {
    TlsBumpBlock* tb = (TlsBumpBlock*) TlsGetValue(g_AW_TlsIndex);
    int size = (n * Scale + 0x7f) & 0xffffff80;
    unsigned old = tb->m_cursor;
    unsigned end = old + size;
    if (size > tb->m_limit || end > tb->m_end) {
        return tb->GrowHook(size);
    }
    tb->m_cursor = end;
    return (void*) old;
}

template<int Scale, int Tag>
void TlsBump<Scale, Tag>::Shrink(void* p, int n) {
    TlsBumpBlock* tb = (TlsBumpBlock*) TlsGetValue(g_AW_TlsIndex);
    int size = (n * Scale + 0x7f) & 0xffffff80;
    int aligned = (size + 0xf) & 0xfffffff0;
    if (size > tb->m_limit || (u8*) p + aligned != (u8*) tb->m_cursor
        || *(unsigned*) ((u8*) tb + 0x14) == (unsigned) p) {
        tb->ShrinkHook(p, aligned);
        return;
    }
    tb->m_cursor = (unsigned) p;
}

// FUNCTION: SpinTires.exe 0x00a055c0 ?Grow@?$TlsBump@$0BA@$00@exe_aw@@SAPAXH@Z size=57
// RELOC: 0x01 DIR32 _g_AW_TlsIndex
// RELOC: 0x09 DIR32 __imp__TlsGetValue@4
// RELOC: 0x33 REL32 ?GrowHook@TlsBumpBlock@exe_aw@@QAEPAXI@Z
template void* TlsBump<16, 1>::Grow(int);

// FUNCTION: SpinTires.exe 0x00a05600 ?Shrink@?$TlsBump@$0BA@$00@exe_aw@@SAXPAXH@Z size=69
// RELOC: 0x01 DIR32 _g_AW_TlsIndex
// RELOC: 0x08 DIR32 __imp__TlsGetValue@4
// RELOC: 0x40 REL32 ?ShrinkHook@TlsBumpBlock@exe_aw@@QAEXPAXH@Z
template void TlsBump<16, 1>::Shrink(void*, int);

} // namespace exe_aw

// ---------------------------------------------------------------------------
// Ninth sweep (coverage): more TlsBump scales and the PhysFS runtime API.
// ---------------------------------------------------------------------------
namespace exe_aw {

// FUNCTION: SpinTires.exe 0x00a009c0 ?Grow@?$TlsBump@$01$01@exe_aw@@SAPAXH@Z size=55
// RELOC: 0x01 DIR32 _g_AW_TlsIndex
// RELOC: 0x09 DIR32 __imp__TlsGetValue@4
// RELOC: 0x31 REL32 ?GrowHook@TlsBumpBlock@exe_aw@@QAEPAXI@Z
template void* TlsBump<2, 2>::Grow(int);

// FUNCTION: SpinTires.exe 0x00a00a00 ?Shrink@?$TlsBump@$01$01@exe_aw@@SAXPAXH@Z size=67
// RELOC: 0x01 DIR32 _g_AW_TlsIndex
// RELOC: 0x3e REL32 _FUN_005a27d0
template void TlsBump<2, 2>::Shrink(void*, int);

// FUNCTION: SpinTires.exe 0x00a0e8f0 ?Grow@?$TlsBump@$0BEM@$02@exe_aw@@SAPAXH@Z size=60
// RELOC: 0x01 DIR32 _g_AW_TlsIndex
// RELOC: 0x09 DIR32 __imp__TlsGetValue@4
// RELOC: 0x36 REL32 ?GrowHook@TlsBumpBlock@exe_aw@@QAEPAXI@Z
template void* TlsBump<332, 3>::Grow(int);

// FUNCTION: SpinTires.exe 0x00a0e9e0 ?Shrink@?$TlsBump@$0BEM@$02@exe_aw@@SAXPAXH@Z size=72
// RELOC: 0x01 DIR32 _g_AW_TlsIndex
// RELOC: 0x43 REL32 _FUN_005a27d0
template void TlsBump<332, 3>::Shrink(void*, int);

} // namespace exe_aw

// ---------------------------------------------------------------------------
// PhysFS runtime structures and API (0x00a1d850..0x00a1fd50).
// ---------------------------------------------------------------------------
extern "C" void* g_PhysMutex;                 // 0x00ccc73c
extern "C" void* g_PhysSearchPathHead;        // 0x00ccc71c
extern "C" char* g_PhysWriteDirNode;          // 0x00ccc720
extern "C" void (__cdecl *g_PhysFree)(void*); // 0x00ccf910

struct PhysIoOps {
    void* m_pad00[15];                 // +0x00
    __int64 (*m_write)(void*, const void*, unsigned, int); // +0x3c
    int (*m_eof)(void*);               // +0x40
    __int64 (*m_tell)(void*);          // +0x44
    int (*m_seek)(void*, __int64);     // +0x48
    int (*m_fileLength)(void*);        // +0x4c
    int (*m_close)(void*);             // +0x50
};
DECOMP_OFFSET_ASSERT(PhysIoOps, m_write, 0x3c);
DECOMP_OFFSET_ASSERT(PhysIoOps, m_eof, 0x40);
DECOMP_OFFSET_ASSERT(PhysIoOps, m_tell, 0x44);
DECOMP_OFFSET_ASSERT(PhysIoOps, m_fileLength, 0x4c);
DECOMP_OFFSET_ASSERT(PhysIoOps, m_close, 0x50);

struct PhysFile {
    void* m_handle;                    // +0x00
    char m_buffered;                   // +0x04
    char m_pad05[7];                   // +0x05
    PhysIoOps* m_ops;                  // +0x0c
    char* m_buffer;                    // +0x10
    char m_pad14[4];                   // +0x14
    unsigned m_bufPos;                 // +0x18
    unsigned m_bufEnd;                 // +0x1c
};
DECOMP_OFFSET_ASSERT(PhysFile, m_handle, 0x00);
DECOMP_OFFSET_ASSERT(PhysFile, m_buffered, 0x04);
DECOMP_OFFSET_ASSERT(PhysFile, m_ops, 0x0c);
DECOMP_OFFSET_ASSERT(PhysFile, m_buffer, 0x10);
DECOMP_OFFSET_ASSERT(PhysFile, m_bufPos, 0x18);
DECOMP_OFFSET_ASSERT(PhysFile, m_bufEnd, 0x1c);

struct PhysSearchPath {
    char m_pad00[4];                   // +0x00
    const char* m_path;                // +0x04
    char m_pad08[8];                   // +0x08
    PhysSearchPath* m_next;            // +0x10
};
DECOMP_OFFSET_ASSERT(PhysSearchPath, m_path, 0x04);
DECOMP_OFFSET_ASSERT(PhysSearchPath, m_next, 0x10);

extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* h, unsigned long ms);
extern "C" __declspec(dllimport) int __stdcall ReleaseMutex(void* h);

// FUNCTION: SpinTires.exe 0x00a1d850 _PHYSFS_fileLength size=18
extern "C" int __cdecl PHYSFS_fileLength(PhysFile* f) {
    return f->m_ops->m_fileLength(f->m_handle);
}

// FUNCTION: SpinTires.exe 0x00a1d8c0 _PHYSFS_eof size=45
extern "C" int __cdecl PHYSFS_eof(PhysFile* f) {
    if (f->m_buffered && f->m_bufEnd == f->m_bufPos) {
        if (f->m_ops->m_eof(f->m_handle)) {
            return 1;
        }
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x00a1db20 _PHYSFS_getSearchPathCallback size=69
// RELOC: 0x01 DIR32 _g_PhysMutex
// RELOC: 0x11 DIR32 _g_PhysSearchPathHead
// RELOC: 0x38 DIR32 _g_PhysMutex
typedef void (__cdecl *PhysPathCallback)(void* data, const char* path);
extern "C" void __cdecl PHYSFS_getSearchPathCallback(PhysPathCallback cb, void* data) {
    WaitForSingleObject(g_PhysMutex, 0xffffffffu);
    for (PhysSearchPath* p = (PhysSearchPath*) g_PhysSearchPathHead; p; p = p->m_next) {
        cb(data, p->m_path);
    }
    ReleaseMutex(g_PhysMutex);
}

// FUNCTION: SpinTires.exe 0x00a1db70 _PHYSFS_getWriteDir size=46
// RELOC: 0x01 DIR32 _g_PhysMutex
// RELOC: 0x0d DIR32 __imp__WaitForSingleObject@8
// RELOC: 0x12 DIR32 _g_PhysWriteDirNode
// RELOC: 0x1f DIR32 _g_PhysMutex
// RELOC: 0x26 DIR32 __imp__ReleaseMutex@4
extern "C" const char* __cdecl PHYSFS_getWriteDir() {
    const char* result = 0;
    WaitForSingleObject(g_PhysMutex, 0xffffffffu);
    if (g_PhysWriteDirNode) {
        result = *(const char**) (g_PhysWriteDirNode + 4);
    }
    ReleaseMutex(g_PhysMutex);
    return result;
}

// FUNCTION: SpinTires.exe 0x00a1dbd0 _PHYSFS_freeList size=49
// RELOC: 0x13 DIR32 _g_PhysFree
// RELOC: 0x27 DIR32 _g_PhysFree
extern "C" void __cdecl PHYSFS_freeList(char** list) {
    char** p = list;
    char* s = *p;
    while (s) {
        g_PhysFree(s);
        s = *++p;
    }
    g_PhysFree(list);
}

extern "C" int __cdecl FUN_00a1e370(void* cb);

// FUNCTION: SpinTires.exe 0x00a1ec00 _PHYSFS_getSearchPath size=14
// RELOC: 0x01 DIR32 _PHYSFS_getSearchPathCallback
// RELOC: 0x06 REL32 _FUN_00a1e370
extern "C" int __cdecl PHYSFS_getSearchPath() {
    return FUN_00a1e370((void*) PHYSFS_getSearchPathCallback);
}

extern "C" void __cdecl FUN_00a1b010(void* cb);

// FUNCTION: SpinTires.exe 0x00a1ec10 _PHYSFS_getCdRomDirs size=14
// RELOC: 0x01 DIR32 _FUN_00a1b010
// RELOC: 0x06 REL32 _FUN_00a1e370
extern "C" int __cdecl PHYSFS_getCdRomDirs() {
    return FUN_00a1e370((void*) FUN_00a1b010);
}

// ---------------------------------------------------------------------------
// Tenth sweep (coverage): more PhysFS internals and forwarders.
// ---------------------------------------------------------------------------
extern "C" void* g_PhysArchiveHead;           // 0x00ccc718

struct PhysArchive {
    void* m_handle;                    // +0x00
    char m_pad04[8];                   // +0x04
    PhysIoOps* m_ops;                  // +0x0c
    char m_pad10[0x10];                // +0x10
    PhysArchive* m_next;               // +0x20
    char m_pad24[0x34];                // +0x24
    PhysArchive* m_freeNext;           // +0x58
};
DECOMP_OFFSET_ASSERT(PhysArchive, m_ops, 0x0c);
DECOMP_OFFSET_ASSERT(PhysArchive, m_next, 0x20);
DECOMP_OFFSET_ASSERT(PhysArchive, m_freeNext, 0x58);

extern "C" int __cdecl FUN_00a1bc70(const char* s);

extern "C" void __cdecl FUN_00a1b9a0(void* a, int b, int c, int d);

// FUNCTION: SpinTires.exe 0x00a1c370 _FUN_00a1c370 size=23
// RELOC: 0x0f REL32 _FUN_00a1b9a0
extern "C" void __cdecl FUN_00a1c370(void* a) {
    FUN_00a1b9a0(a, 0x40000000, 2, 0);
}

// FUNCTION: SpinTires.exe 0x00a1c390 _FUN_00a1c390 size=23
// RELOC: 0x0f REL32 _FUN_00a1b9a0
extern "C" void __cdecl FUN_00a1c390(void* a) {
    FUN_00a1b9a0(a, 0x80000000, 3, 1);
}

extern "C" void __cdecl FUN_00a1b010(void* cb);

// FUNCTION: SpinTires.exe 0x00a1e190 _PHYSFS_getCdRomDirsCallback size=5
// RELOC: 0x01 REL32 _FUN_00a1b010
extern "C" void __cdecl PHYSFS_getCdRomDirsCallback(void* cb) {
    FUN_00a1b010(cb);
}

#pragma optimize("y", off)
// FUNCTION: SpinTires.exe 0x00a1d870 _PHYSFS_tell size=77
extern "C" __int64 __cdecl PHYSFS_tell(PhysFile* f) {
    __int64 pos = f->m_ops->m_tell(f->m_handle);
    if (f->m_buffered) {
        return pos + ((__int64) f->m_bufEnd - f->m_bufPos);
    }
    return pos + f->m_bufPos;
}
#pragma optimize("y", on)

// FUNCTION: SpinTires.exe 0x00a1df40 _FUN_00a1df40 size=47
// RELOC: 0x01 DIR32 _g_PhysArchiveHead
// RELOC: 0x16 DIR32 _g_PhysFree
// RELOC: 0x26 DIR32 _g_PhysArchiveHead
extern "C" void __cdecl FUN_00a1df40() {
    PhysArchive* p = (PhysArchive*) g_PhysArchiveHead;
    while (p) {
        PhysArchive* next = p->m_freeNext;
        g_PhysFree(p);
        p = next;
    }
    g_PhysArchiveHead = 0;
}

// FUNCTION: SpinTires.exe 0x00a1dc30 _FUN_00a1dc30 size=76
// RELOC: 0x28 DIR32 _g_PhysFree
extern "C" int __cdecl FUN_00a1dc30(PhysArchive** head) {
    PhysArchive* p = *head;
    while (p) {
        PhysArchive* next = p->m_next;
        if (!p->m_ops->m_close(p->m_handle)) {
            break;
        }
        g_PhysFree(p);
        p = next;
    }
    *head = p;
    return p == 0;
}

// ---------------------------------------------------------------------------
// Eleventh sweep (coverage): PhysFS mutex bootstrap and buffer flush.
// ---------------------------------------------------------------------------
extern "C" void* g_PhysMutex2;                    // 0x00ccc738
extern "C" __declspec(dllimport) void* __stdcall CreateMutexA(void* attrs, int initial, const char* name);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* h);

// FUNCTION: SpinTires.exe 0x00a1dc80 _FUN_00a1dc80 size=105
// RELOC: 0x03 DIR32 __imp__CreateMutexA@12
// RELOC: 0x12 DIR32 __imp__CloseHandle@4
// RELOC: 0x17 DIR32 _g_PhysMutex2
// RELOC: 0x28 DIR32 _g_PhysMutex
// RELOC: 0x31 DIR32 _g_PhysMutex2
// RELOC: 0x3d DIR32 _g_PhysMutex
// RELOC: 0x4b DIR32 _g_PhysMutex
// RELOC: 0x55 DIR32 _g_PhysMutex2
extern "C" int __cdecl FUN_00a1dc80() {
    g_PhysMutex2 = CreateMutexA(0, 0, 0);
    if (g_PhysMutex2) {
        g_PhysMutex = CreateMutexA(0, 0, 0);
        if (!g_PhysMutex) {
            if (g_PhysMutex2) CloseHandle(g_PhysMutex2);
        } else {
            return 1;
        }
    }
    if (g_PhysMutex) CloseHandle(g_PhysMutex);
    g_PhysMutex = 0;
    g_PhysMutex2 = 0;
    return 0;
}

#pragma optimize("y", off)
// FUNCTION: SpinTires.exe 0x00a1e4a0 _PHYSFS_flush size=93
extern "C" int __cdecl PHYSFS_flush(PhysFile* f) {
    if (!f->m_buffered) {
        unsigned pos = f->m_bufPos;
        unsigned end = f->m_bufEnd;
        if (pos != end) {
            __int64 written = f->m_ops->m_write(
                f->m_handle, f->m_buffer + pos, pos - end, 1);
            if (written < 1) return 0;
            f->m_bufPos = 0;
            f->m_bufEnd = 0;
        }
    }
    return 1;
}
#pragma optimize("y", on)

// ---------------------------------------------------------------------------
// Twelfth sweep (coverage): PhysFS thread-guard and path-prefix helpers.
// ---------------------------------------------------------------------------
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) int __cdecl _strnicmp(const char* a, const char* b, unsigned n);

// FUNCTION: SpinTires.exe 0x00a1df70 _FUN_00a1df70 size=99
// RELOC: 0x01 DIR32 _g_PhysMutex2
// RELOC: 0x0e DIR32 __imp__WaitForSingleObject@8
// RELOC: 0x14 DIR32 _g_PhysArchiveHead
// RELOC: 0x1e DIR32 __imp__GetCurrentThreadId@0
// RELOC: 0x24 DIR32 _g_PhysArchiveHead
// RELOC: 0x3c DIR32 _g_PhysMutex2
// RELOC: 0x47 DIR32 __imp__ReleaseMutex@4
// RELOC: 0x50 DIR32 _g_PhysMutex2
// RELOC: 0x5b DIR32 __imp__ReleaseMutex@4
extern "C" PhysArchive* __cdecl FUN_00a1df70() {
    if (g_PhysMutex2) {
        WaitForSingleObject(g_PhysMutex2, 0xffffffffu);
    }
    if (g_PhysArchiveHead) {
        unsigned long tid = GetCurrentThreadId();
        for (PhysArchive* p = (PhysArchive*) g_PhysArchiveHead; p; p = p->m_freeNext) {
            if (*(unsigned long*) p == tid) {
                if (g_PhysMutex2) ReleaseMutex(g_PhysMutex2);
                return p;
            }
        }
    }
    if (g_PhysMutex2) ReleaseMutex(g_PhysMutex2);
    return 0;
}

#pragma optimize("y", off)
// FUNCTION: SpinTires.exe 0x00a1ddf0 _FUN_00a1ddf0 size=122
extern "C" int __cdecl FUN_00a1ddf0(PhysArchive* a, const char* path) {
    const char* base = *(const char**) ((char*) a + 8);
    if (!base) return 0;
    if (*path == 0) return 1;
    unsigned npath = strlen(path);
    unsigned nbase = strlen(base);
    if (npath > nbase || npath + 1 == nbase) return 0;
    if (_strnicmp(path, base, npath) != 0) return 0;
    return base[npath] == '/';
}
#pragma optimize("y", on)

// ---------------------------------------------------------------------------
// Thirteenth sweep (coverage): comparator, jump thunk, and x87 leaf.
// ---------------------------------------------------------------------------
extern "C" __declspec(dllimport) int __cdecl _stricmp(const char* a, const char* b);

// FUNCTION: SpinTires.exe 0x00a18fd0 _FUN_00a18fd0 size=49
// RELOC: 0x26 DIR32 __imp___stricmp
extern "C" int __cdecl FUN_00a18fd0(void* table, int a, int b) {
    if (a != b) {
        return _stricmp(*(const char**)((char*) table + a * 0x30),
                        *(const char**)((char*) table + b * 0x30));
    }
    return 0;
}

struct JumpInner {
    char m_pad00[0x0c];                // +0x00
    void (__cdecl *m_fn)();            // +0x0c
};
DECOMP_OFFSET_ASSERT(JumpInner, m_fn, 0x0c);

struct JumpOuter {
    JumpInner* m_inner;                // +0x00
};
DECOMP_OFFSET_ASSERT(JumpOuter, m_inner, 0x00);

struct JumpSelf {
    char m_pad00[8];                   // +0x00
    JumpOuter* m_outer;                // +0x08
};
DECOMP_OFFSET_ASSERT(JumpSelf, m_outer, 0x08);

// FUNCTION: SpinTires.exe 0x00a01690 @FUN_00a01690@4 size=10
extern "C" void __fastcall FUN_00a01690(JumpSelf* self) {
    self->m_outer->m_inner->m_fn();
}

extern "C" int __cdecl FUN_00a1baa0();
extern "C" int __cdecl FUN_00a1bea0();
extern "C" int __cdecl FUN_00a1ce40();

#pragma optimize("y", off)
// FUNCTION: SpinTires.exe 0x00a1cf50 _FUN_00a1cf50 size=45
// RELOC: 0x07 REL32 _FUN_00a1baa0
// RELOC: 0x16 REL32 _FUN_00a1bea0
// RELOC: 0x1f REL32 _FUN_00a1ce40
extern "C" int __cdecl FUN_00a1cf50() {
    if (FUN_00a1baa0() == 0) return 0;
    if (FUN_00a1bea0() == 0) return 0;
    return FUN_00a1ce40() != 0;
}
#pragma optimize("y", on)

extern "C" void __cdecl FUN_00a10820(void* a, int b, int c, int d);

// FUNCTION: SpinTires.exe 0x00a109a0 _FUN_00a109a0 size=37
// RELOC: 0x1c REL32 _FUN_00a10820
extern "C" void __cdecl FUN_00a109a0(void* a, int n) {
    if (n > 1) {
        FUN_00a10820(a, 0, n - 1, 0);
    }
}

extern "C" const double g_AW_CmpLow;   // 0x00c56da0
extern "C" const double g_AW_CmpNeg;   // 0x00c56ee8

// FUNCTION: SpinTires.exe 0x00a05700 _FUN_00a05700 size=64
// RELOC: 0x15 DIR32 _g_AW_CmpLow
// RELOC: 0x33 DIR32 _g_AW_CmpNeg
extern "C" double __cdecl FUN_00a05700(float a, float b) {
    if (a < 0.0f) {
        return (float) (g_AW_CmpLow - b);
    }
    float r;
    if (b > 0.0f) {
        r = b;
    } else {
        r = (float) (g_AW_CmpNeg - b);
    }
    return r;
}

// ---------------------------------------------------------------------------
// Documented blockers (near-match residue and unannotated custom-ABI bodies).
//
// 0x00a18110 16B - tail-call/stack-align residue: target
//   `push ecx; mov eax,[esp+8]; push eax; call _FUN_00a1bc70; add esp,4;
//    pop ecx; ret` vs base `jmp _FUN_00a1bc70` (5B); `#pragma optimize("t",off)`
//   does not suppress the tail merge.
// 0x00a01690 10B - 92.5% register-coloring residue (ecx/eax chain in target
//   vs eax/ecx/edx chain in base), LTCG backend artifact.
// 0x00a1d870 77B (69.9%), 0x00a1e4a0 93B (67.4%), 0x00a1dc30 76B (59.7%),
//   0x00a1ddf0 122B (70.9%), 0x00a1cf50 45B (65.0%), 0x00a109a0 37B (61.5%):
//   target keeps `and esp,-8` aligned frames, `push ebx/ecx` saves, non-CSE
//   arg reloads and `leal (%reg),%reg` alignment nops from /GL + /LTCG that
//   single-TU cl.exe /c cannot emit.
// TlsBump<*>::Grow (0x00a055c0 53.5%, 0x00a009c0 55.0%, 0x00a0e8f0 51.1%):
//   target saves esi for `end` and uses `push edx; call _FUN_005a25a0; pop esi;
//   ret` whereas base tail-merges to `mov [esp+4],ecx; jmp _FUN_005a25a0`.
// PhysFS callers of FUN_00a1e1c0 (error string in EDI), FUN_00a1bba0 (path in
//   EAX), FUN_00a1f080 (fname in EAX), FUN_00a1d3a0 (EAX/ECX inputs) and
//   FUN_00a01270 (EAX result pointer) are /LTCG custom-register ABI; skipped.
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
// 0x00a18170 9B / 0x00a181a0 9B forwarders - the target loads its argument
//   into eax (`mov eax,[esp+4]`) before the tail `jmp`, and the callee reads
//   `(%eax)` on entry (0x00a1b830 / 0x00a1b890): an /LTCG custom convention
//   with an EAX input that single-TU cl.exe /c cannot produce.
//
// 0x00a168e0 89B large object reset - edx is live-in before any write
//   (xor ecx,ecx; cmp ecx,edx), the signature of an /LTCG custom calling
//   convention that single-TU cl.exe /c cannot produce.
// ---------------------------------------------------------------------------

// === WAVE 31 HARVEST (exe_aw) ===
extern "C" void FUN_005bf130();
extern "C" void FUN_00a1c290();

// FUNCTION: SpinTires.exe 0x00a01dc0 _w31_thunk_00a01dc0 size=5
// RELOC: 0x1 REL32 _FUN_005bf130
extern "C" void w31_thunk_00a01dc0(void) {
    FUN_005bf130();
}

// FUNCTION: SpinTires.exe 0x00a18560 _w31_thunk_00a18560 size=5
// RELOC: 0x1 REL32 _FUN_00a1c290
extern "C" void w31_thunk_00a18560(void) {
    FUN_00a1c290();
}

// === WAVE 31 EXACT-TWIN HARVEST (exe_aw) ===
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern "C" unsigned long g_TlsIdx_00CBA834; // SpinTires.exe 0x00cba834
extern "C" char g_exe_00bece58[];
extern "C" char g_exe_00c9d034[];
extern "C" void __fastcall FUN_00a01190(void* self);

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
struct TlsContext28 { u8 m_pad00[0x2c]; TlsObj28* m_obj; };
DECOMP_OFFSET_ASSERT(TlsContext28, m_obj, 0x2c);
inline void NotifyTls28(void* p) {
    TlsContext28* ctx = (TlsContext28*)TlsGetValue(g_TlsIdx_00CBA834);
    TlsObj28* obj = ctx->m_obj;
    (obj->*obj->m_vt->m_notify)(p, *(u16*)((char*)p + 4));
}
inline void FreeTlsFlag28(void* self) {
    TlsContext28* tb = (TlsContext28*)TlsGetValue(g_TlsIdx_00CBA834);
    TlsObj28* obj = tb->m_obj;
    (obj->*obj->m_vt->m_notify)(self, *(u16*)((char*)self + 4));
}
struct FlagCtor28 { void* Construct(bool freeBlock); };
struct VtFlagCtor28 { void* m_vt; void* ConstructVt(bool freeBlock); };
}
DECOMP_OFFSET_ASSERT(exe_a::VtFlagCtor28, m_vt, 0x00);

struct W30_AfTlsArena {
    u8 m_pad00[8];
    u32 m_limit;
    u32 m_cur;
    u32 m_end;
    u32 m_guard;
};
DECOMP_OFFSET_ASSERT(W30_AfTlsArena, m_limit, 8);
DECOMP_OFFSET_ASSERT(W30_AfTlsArena, m_cur, 0x0c);
DECOMP_OFFSET_ASSERT(W30_AfTlsArena, m_guard, 0x14);
struct W30_Arena105Method { void* Alloc(u32 sz); };
namespace exe_q { struct TlsAllocHelper { void Alloc(void* p, u32 bytes); }; }
struct W30_Alloc2 {
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Deallocate(void* p, u32 bytes);
};
struct Reserve105_00a0f970 {
    void* m_data;  // +0x00
    u32 m_count;   // +0x04
    u32 m_cap;     // +0x08
    void* m_tail;  // +0x0c
    u32 m_n;       // +0x10
    void* Init(u32 n);
};
DECOMP_OFFSET_ASSERT(Reserve105_00a0f970, m_tail, 0x0c);
DECOMP_OFFSET_ASSERT(Reserve105_00a0f970, m_n, 0x10);
struct AfDestruct143_00a0f9e0 {
    void* m_data;
    u32 m_count;
    u32 m_capacity;
    void* m_tail;
    u32 m_n;
    void Destroy();
};
DECOMP_OFFSET_ASSERT(AfDestruct143_00a0f9e0, m_n, 0x10);

// FUNCTION: SpinTires.exe 0x00a01ba0 _FUN_00401250 size=35
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00401250(void* p) { exe_a::NotifyTls28(p); }

// FUNCTION: SpinTires.exe 0x00a01d10 _FUN_00401250_2 size=35
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00401250_2(void* p) { exe_a::NotifyTls28(p); }

// FUNCTION: SpinTires.exe 0x00a01bd0 ?Construct@FlagCtor28@exe_a@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_00a01190@4
// RELOC: 0x10 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
void* exe_a::FlagCtor28::Construct(bool freeBlock) {
    FUN_00a01190(this);
    if (freeBlock & 1) {
        exe_a::FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00a01d40 ?ConstructVt@VtFlagCtor28@exe_a@@QAEPAX_N@Z size=50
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

// FUNCTION: SpinTires.exe 0x00a0f970 ?Init@Reserve105_00a0f970@@QAEPAXI@Z size=105
// RELOC: 0x1e DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x26 DIR32 __imp__TlsGetValue@4
// RELOC: 0x4f REL32 @FUN_005a25a0@4
void* Reserve105_00a0f970::Init(u32 n) {
    m_data = 0; m_count = 0; m_cap = 0x80000000u; m_n = n;
    void* p = 0;
    if (n != 0) {
        W30_AfTlsArena* a = (W30_AfTlsArena*)TlsGetValue(g_TlsIdx_00CBA834);
        u32 sz = (n * 4 + 0x7f) & ~0x7fu;
        u32 cur = a->m_cur;
        u32 next = cur + sz;
        if ((s32)sz <= (s32)a->m_limit && next <= a->m_end) {
            a->m_cur = next;
            p = (void*)cur;
        } else {
            p = ((W30_Arena105Method*)a)->Alloc(sz);
        }
    }
    m_cap = n | 0x80000000u;
    m_data = p;
    m_tail = p;
    return this;
}

// FUNCTION: SpinTires.exe 0x00a0f9e0 ?Destroy@AfDestruct143_00a0f9e0@@QAEXXZ size=143
// RELOC: 0x13 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x1e DIR32 __imp__TlsGetValue@4
// RELOC: 0x4f REL32 ?Alloc@TlsAllocHelper@exe_q@@QAEXPAXI@Z
// RELOC: 0x68 DIR32 _g_exe_00c9d034
// RELOC: 0x7d DIR32 _g_exe_00c9d034
void AfDestruct143_00a0f9e0::Destroy() {
    void* p = m_tail;
    if (p == m_data) { m_count = 0; }
    u32 n = m_n;
    W30_AfTlsArena* a = (W30_AfTlsArena*)TlsGetValue(g_TlsIdx_00CBA834);
    u32 bytes = (n * 4 + 0x7f) & ~0x7fu;
    u32 aligned = (bytes + 0xf) & ~0xfu;
    if ((s32)bytes <= (s32)a->m_limit && (u32)p + aligned == a->m_cur && a->m_guard != (u32)p) {
        a->m_cur = (u32)p;
    } else {
        ((exe_q::TlsAllocHelper*)a)->Alloc(p, aligned);
    }
    m_count = 0;
    u32 cap = m_capacity;
    u32 own = 0x80000000u;
    if (!(cap & own)) {
        ((W30_Alloc2*)&g_exe_00c9d034)->Deallocate(m_data, (cap & 0x3fffffffu) * 4u);
    }
    m_capacity = own;
    m_data = 0;
}

// Big-body skip: 0x00a00ff0 (138 B, exact-byte twin of 0x00839db0 [76.1%]),
// register/schedule wall (class 4); first differing instruction at +0x2
// target `mov edi,[esi+0xc]; cmp edi,[esi]` vs compiled `push edi;
// mov eax,[esi+0xc]; cmp eax,[esi]` (documented in exe_ah.cpp).
