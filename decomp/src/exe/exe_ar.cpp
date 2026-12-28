#include "exe/exe_ar.h"

#include <math.h>

namespace exe_ar {

// ---------------------------------------------------------------------------
// Intrusive owners: reset a single word at +0x04.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00966f90 ?Reset@WordRefA@exe_ar@@QAEXXZ size=8
void WordRefA::Reset() {
    m_value = 0;
}

// FUNCTION: SpinTires.exe 0x0096ad90 ?Reset@WordRefB@exe_ar@@QAEXXZ size=8
void WordRefB::Reset() {
    m_value = 0;
}

// FUNCTION: SpinTires.exe 0x0097ac10 ?Reset@WordRefC@exe_ar@@QAEXXZ size=8
void WordRefC::Reset() {
    m_value = 0;
}

// FUNCTION: SpinTires.exe 0x0097aed0 ?Reset@WordRefD@exe_ar@@QAEXXZ size=8
void WordRefD::Reset() {
    m_value = 0;
}

// FUNCTION: SpinTires.exe 0x0097aee0 ?Reset@WordRefE@exe_ar@@QAEXXZ size=8
void WordRefE::Reset() {
    m_value = 0;
}

// FUNCTION: SpinTires.exe 0x0097e610 ?Reset@WordRefF@exe_ar@@QAEXXZ size=8
void WordRefF::Reset() {
    m_value = 0;
}

// FUNCTION: SpinTires.exe 0x0097e650 ?Reset@WordRefG@exe_ar@@QAEXXZ size=8
void WordRefG::Reset() {
    m_value = 0;
}

// FUNCTION: SpinTires.exe 0x0097e680 ?Reset@WordRefH@exe_ar@@QAEXXZ size=8
void WordRefH::Reset() {
    m_value = 0;
}

// FUNCTION: SpinTires.exe 0x0097e920 ?Reset@WordRefI@exe_ar@@QAEXXZ size=8
void WordRefI::Reset() {
    m_value = 0;
}

// ---------------------------------------------------------------------------
// Single-value slots.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x009639a0 ?Set@IntSlotA@exe_ar@@QAEXH@Z size=9
void IntSlotA::Set(int value) {
    m_value = value;
}

// FUNCTION: SpinTires.exe 0x009661c0 ?Set@IntSlotB@exe_ar@@QAEXH@Z size=9
void IntSlotB::Set(int value) {
    m_value = value;
}

// FUNCTION: SpinTires.exe 0x009744f0 ?Set@IntSlotC@exe_ar@@QAEXH@Z size=9
void IntSlotC::Set(int value) {
    m_value = value;
}

// FUNCTION: SpinTires.exe 0x0096a560 ?Set@ByteSlotA@exe_ar@@QAEXE@Z size=9
void ByteSlotA::Set(u8 value) {
    m_value = value;
}

// FUNCTION: SpinTires.exe 0x0096a570 ?IsEqual@ByteSlotA@exe_ar@@QBEPA_NPA_NE@Z size=18
bool* ByteSlotA::IsEqual(bool* out, u8 value) const {
    *out = (m_value == value);
    return out;
}

// FUNCTION: SpinTires.exe 0x0096a5a0 ?Set@ByteSlotB@exe_ar@@QAEXE@Z size=9
void ByteSlotB::Set(u8 value) {
    m_value = value;
}

// FUNCTION: SpinTires.exe 0x0096a5b0 ?IsEqual@ByteSlotB@exe_ar@@QBEPA_NPA_NE@Z size=18
bool* ByteSlotB::IsEqual(bool* out, u8 value) const {
    *out = (m_value == value);
    return out;
}

// FUNCTION: SpinTires.exe 0x0097a4b0 ?Set@ByteSlotC@exe_ar@@QAEXE@Z size=9
void ByteSlotC::Set(u8 value) {
    m_value = value;
}

// FUNCTION: SpinTires.exe 0x0097a4c0 ?IsEqual@ByteSlotD@exe_ar@@QBEPA_NPA_NE@Z size=18
bool* ByteSlotD::IsEqual(bool* out, u8 value) const {
    *out = (m_value == value);
    return out;
}

// ---------------------------------------------------------------------------
// Three-word flag containers: empty state (0, 0, 0x80000000).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00966ec0 ??0Flags30A@exe_ar@@QAE@XZ size=23
Flags30A::Flags30A() {
    m_first = 0;
    m_count = 0;
    m_flags = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x00966ef0 ?GetCount@Flags30A@exe_ar@@QBEIXZ size=9
u32 Flags30A::GetCount() const {
    return m_flags & 0x3fffffffu;
}

// FUNCTION: SpinTires.exe 0x00966f30 ??0Flags30B@exe_ar@@QAE@XZ size=23
Flags30B::Flags30B() {
    m_first = 0;
    m_count = 0;
    m_flags = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x0096a600 ??0Flags30C@exe_ar@@QAE@XZ size=23
Flags30C::Flags30C() {
    m_first = 0;
    m_count = 0;
    m_flags = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x0097a500 ??0Flags30D@exe_ar@@QAE@XZ size=23
Flags30D::Flags30D() {
    m_first = 0;
    m_count = 0;
    m_flags = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x0097a550 ??0Flags30E@exe_ar@@QAE@XZ size=23
Flags30E::Flags30E() {
    m_first = 0;
    m_count = 0;
    m_flags = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x0097a5e0 ??0Flags30F@exe_ar@@QAE@XZ size=23
Flags30F::Flags30F() {
    m_first = 0;
    m_count = 0;
    m_flags = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x0097a9c0 ??0Flags30G@exe_ar@@QAE@XZ size=23
Flags30G::Flags30G() {
    m_first = 0;
    m_count = 0;
    m_flags = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x0097a9e0 ??0Flags30H@exe_ar@@QAE@XZ size=23
Flags30H::Flags30H() {
    m_first = 0;
    m_count = 0;
    m_flags = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x0097aa00 ??0Flags30I@exe_ar@@QAE@XZ size=23
Flags30I::Flags30I() {
    m_first = 0;
    m_count = 0;
    m_flags = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x0097e480 ??0Flags30J@exe_ar@@QAE@XZ size=23
Flags30J::Flags30J() {
    m_first = 0;
    m_count = 0;
    m_flags = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x0097e6f0 ??0Flags30K@exe_ar@@QAE@XZ size=23
Flags30K::Flags30K() {
    m_first = 0;
    m_count = 0;
    m_flags = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x0096a6b0 ?GetA@Flags30Bits@exe_ar@@QBEIXZ size=9
u32 Flags30Bits::GetA() const {
    return m_flags & 0x3fffffffu;
}

// FUNCTION: SpinTires.exe 0x0097a720 ?GetB@Flags30Bits@exe_ar@@QBEIXZ size=9
u32 Flags30Bits::GetB() const {
    return m_flags & 0x3fffffffu;
}

// FUNCTION: SpinTires.exe 0x0097a810 ?GetC@Flags30Bits@exe_ar@@QBEIXZ size=9
u32 Flags30Bits::GetC() const {
    return m_flags & 0x3fffffffu;
}

// FUNCTION: SpinTires.exe 0x0097a850 ?GetD@Flags30Bits@exe_ar@@QBEIXZ size=9
u32 Flags30Bits::GetD() const {
    return m_flags & 0x3fffffffu;
}

// FUNCTION: SpinTires.exe 0x0097e5b0 ?GetE@Flags30Bits@exe_ar@@QBEIXZ size=9
u32 Flags30Bits::GetE() const {
    return m_flags & 0x3fffffffu;
}

// FUNCTION: SpinTires.exe 0x0097e5d0 ?GetF@Flags30Bits@exe_ar@@QBEIXZ size=9
u32 Flags30Bits::GetF() const {
    return m_flags & 0x3fffffffu;
}

// FUNCTION: SpinTires.exe 0x0097e600 ?GetG@Flags30Bits@exe_ar@@QBEIXZ size=9
u32 Flags30Bits::GetG() const {
    return m_flags & 0x3fffffffu;
}

// FUNCTION: SpinTires.exe 0x0097e640 ?GetH@Flags30Bits@exe_ar@@QBEIXZ size=9
u32 Flags30Bits::GetH() const {
    return m_flags & 0x3fffffffu;
}

// ---------------------------------------------------------------------------
// Element tables.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0096a5d0 ?At@Table32A@exe_ar@@QBEPAEH@Z size=12
u8* Table32A::At(int index) const {
    return m_begin + (index << 5);
}

// FUNCTION: SpinTires.exe 0x0096af40 ?At@Table32B@exe_ar@@QBEPAEH@Z size=12
u8* Table32B::At(int index) const {
    return m_begin + (index << 5);
}

// FUNCTION: SpinTires.exe 0x00966230 ?At@Table3000A@exe_ar@@QBEHH@Z size=15
int Table3000A::At(int index) const {
    return m_base + index * 0x3000;
}

// ---------------------------------------------------------------------------
// Reference count release.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0096a510 ?Release@RefBodyA@exe_ar@@QAEXH@Z size=10
void RefBodyA::Release(int n) {
    m_count -= n;
}

// ---------------------------------------------------------------------------
// Limit arrays.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0096a520 _SetHigh@12 size=24
extern "C" void __stdcall SetHigh(LimitsA* limits, int index, int unused) {
    if (index <= 2) {
        limits->m_high[index] = 0x7fffffff;
    }
}

// FUNCTION: SpinTires.exe 0x0096a540 _SetLow@12 size=24
extern "C" void __stdcall SetLow(LimitsA* limits, int index, int unused) {
    if (index <= 2) {
        limits->m_low[index] = 0;
    }
}

// ---------------------------------------------------------------------------
// Three-word records.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0096a630 ?Set@TripleA@exe_ar@@QAEXHHH@Z size=23
void TripleA::Set(int a, int b, int c) {
    m_a = a;
    m_b = b;
    m_c = c;
}

// ---------------------------------------------------------------------------
// Float slot.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0096a6f0 ?Set@FloatSlotA@exe_ar@@QAEXM@Z size=10
void FloatSlotA::Set(float value) {
    m_value = value;
}

// ---------------------------------------------------------------------------
// Largest of the three extents.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0096a990 ?GetMax@BoundsMaxA@exe_ar@@QBEHXZ size=31
int BoundsMaxA::GetMax() const {
    int m = m_end0 - m_begin0;
    int n = m_end1 - m_begin1;
    if (m <= n) {
        m = n;
    }
    int o = m_end2 - m_begin2;
    if (m <= o) {
        m = o;
    }
    return m;
}

// ---------------------------------------------------------------------------
// Float comparison at +0x08.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0096afd0 ?IsGreater@FloatCmpA@exe_ar@@QBEPADPADPAU12@@Z size=37
char* FloatCmpA::IsGreater(char* out, FloatCmpA* other) const {
    *out = (m_value < other->m_value);
    return out;
}

// ---------------------------------------------------------------------------
// Table clear loop: zeroes elements [count-1 .. 1], then resets the header.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0096c260 ?Clear@ClearListA@exe_ar@@QAEXXZ size=34
void ClearListA::Clear() {
    for (int i = m_count - 1; i > 0; --i) {
        m_data[i] = 0;
    }
    m_cursor = 0;
    m_count = 0;
}

// ---------------------------------------------------------------------------
// Two-word pairs.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0096c3d0 ??0PairA@exe_ar@@QAE@XZ size=16
PairA::PairA() {
    m_a = 0;
    m_b = 0;
}

// FUNCTION: SpinTires.exe 0x0096c400 ?Reset@PairA@exe_ar@@QAEXXZ size=14
void PairA::Reset() {
    m_a = 0;
    m_b = 0;
}

// FUNCTION: SpinTires.exe 0x0096c420 ??0PairB@exe_ar@@QAE@XZ size=16
PairB::PairB() {
    m_a = 0;
    m_b = 0;
}

// FUNCTION: SpinTires.exe 0x0096c450 ?Reset@PairB@exe_ar@@QAEXXZ size=14
void PairB::Reset() {
    m_a = 0;
    m_b = 0;
}

// ---------------------------------------------------------------------------
// Singly linked list push.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0096c3e0 ?Push@ListA@exe_ar@@QAEXPAH@Z size=16
void ListA::Push(s32* node) {
    *node = (s32)m_head;
    ++m_count;
    m_head = node;
}

// FUNCTION: SpinTires.exe 0x0096c430 ?Push@ListB@exe_ar@@QAEXPAH@Z size=16
void ListB::Push(s32* node) {
    *node = (s32)m_head;
    ++m_count;
    m_head = node;
}

// ---------------------------------------------------------------------------
// 8-byte float pair array.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0096e8c0 ?GetX@FloatPairA@exe_ar@@QBEMH@Z size=10
float FloatPairA::GetX(int index) const {
    return m_data[index].x;
}

// FUNCTION: SpinTires.exe 0x0096e8d0 ?GetY@FloatPairA@exe_ar@@QBEMH@Z size=11
float FloatPairA::GetY(int index) const {
    return m_data[index].y;
}

// FUNCTION: SpinTires.exe 0x0096e8e0 ?SetX@FloatPairA@exe_ar@@QAEXHM@Z size=14
void FloatPairA::SetX(int index, float value) {
    m_data[index].x = value;
}

// FUNCTION: SpinTires.exe 0x0096e8f0 ?SetY@FloatPairA@exe_ar@@QAEXHM@Z size=15
void FloatPairA::SetY(int index, float value) {
    m_data[index].y = value;
}

// ---------------------------------------------------------------------------
// Mixed small composites.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0096e900 ??0ComboA@exe_ar@@QAE@XZ size=20
ComboA::ComboA() {
    m_b00 = 0;
    m_x04 = -1;
    m_b08 = 0;
    m_x0C = 0;
}

// FUNCTION: SpinTires.exe 0x0096f770 ??0ComboB@exe_ar@@QAE@XZ size=46
ComboB::ComboB() {
    m_x34 = 0;
    m_x38 = 0;
    m_x3C = 0x80000000u;
    m_bB0 = 0;
    m_xB4 = -1;
    m_bB8 = 0;
    m_xBC = 0;
}

// FUNCTION: SpinTires.exe 0x009716c0 ??0ComboC@exe_ar@@QAE@XZ size=24
ComboC::ComboC() {
    m_x10 = 1;
    m_x18 = 0x10;
    m_x1C = 0;
}

// FUNCTION: SpinTires.exe 0x00972a90 ??0ComboD@exe_ar@@QAE@XZ size=10
ComboD::ComboD() {
    m_x30 = 0;
}

// FUNCTION: SpinTires.exe 0x009754a0 ??0ComboE@exe_ar@@QAE@XZ size=25
ComboE::ComboE() {
    m_x08 = 0;
    m_w0C = 0;
    m_w0E = 0xffff;
}

// FUNCTION: SpinTires.exe 0x0097b910 ??0ComboF@exe_ar@@QAE@XZ size=23
ComboF::ComboF() {
    m_x00 = 0;
    m_x04 = 0;
    m_x08 = 0x80000000u;
    m_x0C = 0;
    m_x10 = 0;
}

// FUNCTION: SpinTires.exe 0x0097e6d0 ??0ComboG@exe_ar@@QAE@HH@Z size=25
ComboG::ComboG(int a, int b) {
    m_x00 = a;
    m_x04 = b;
    m_x08 = 0x10;
}

// FUNCTION: SpinTires.exe 0x0097e4f0 ??0ComboH@exe_ar@@QAE@HHI@Z size=31
ComboH::ComboH(int a, int b, u32 bits) {
    m_x00 = a;
    m_x04 = b;
    m_x08 = bits | 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x0097e580 ??0ComboI@exe_ar@@QAE@HHI@Z size=31
ComboI::ComboI(int a, int b, u32 bits) {
    m_x00 = a;
    m_x04 = b;
    m_x08 = bits | 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x0097e770 ??0ComboJ@exe_ar@@QAE@HHI@Z size=31
ComboJ::ComboJ(int a, int b, u32 bits) {
    m_x00 = a;
    m_x04 = b;
    m_x08 = bits | 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x0097e790 ??0ComboK@exe_ar@@QAE@HHI@Z size=31
ComboK::ComboK(int a, int b, u32 bits) {
    m_x00 = a;
    m_x04 = b;
    m_x08 = bits | 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x0097a3f0 ??0Negative5@exe_ar@@QAE@XZ size=20
Negative5::Negative5() {
    m_v[0] = -1;
    m_v[1] = -1;
    m_v[2] = -1;
    m_v[3] = -1;
    m_v[4] = -1;
}

// ---------------------------------------------------------------------------
// Small-buffer vectors.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0097ec90 ??0SboVecA@exe_ar@@QAE@PAH@Z size=24
SboVecA::SboVecA(s32* end) {
    m_begin = m_buf;
    m_end = end;
    m_capacity = 0x80000040u;
}

// FUNCTION: SpinTires.exe 0x0097ecb0 ??0SboVecB@exe_ar@@QAE@PAH@Z size=24
SboVecB::SboVecB(s32* end) {
    m_begin = m_buf;
    m_end = end;
    m_capacity = 0x80000008u;
}

// FUNCTION: SpinTires.exe 0x0097ed50 ??0SboVecC@exe_ar@@QAE@PAH@Z size=24
SboVecC::SboVecC(s32* end) {
    m_begin = m_buf;
    m_end = end;
    m_capacity = 0x80000020u;
}


// ---------------------------------------------------------------------------
// Integer helpers.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x009716e0 _AddA size=11
extern "C" int AddA(int a, int b) {
    return a + b;
}

// FUNCTION: SpinTires.exe 0x0097a8e0 _AddB size=11
extern "C" int AddB(int a, int b) {
    return a + b;
}

// FUNCTION: SpinTires.exe 0x0097a910 _AddC size=11
extern "C" int AddC(int a, int b) {
    return a + b;
}

// FUNCTION: SpinTires.exe 0x0097e6b0 _AddD size=11
extern "C" int AddD(int a, int b) {
    return a + b;
}

// ---------------------------------------------------------------------------
// Bulk element copy / fill helpers.
// ---------------------------------------------------------------------------

// Residue: target `<nop>` vs base `push ebx` (register/schedule).
// FUNCTION: SpinTires.exe 0x0097a630 _Copy48 size=100
extern "C" void __cdecl Copy48(Elem48* dst, int count, const Elem48* src) {
    for (int i = 0; i < count; ++i) {
        dst[i] = src[i];
    }
}

// Residue: target `mov ecx, [esp+0x8]` vs base `mov eax, [esp+0x8]` (register/schedule).
// FUNCTION: SpinTires.exe 0x0097a6e0 _Init16 size=52
extern "C" void __cdecl Init16(Elem16* p, int count) {
    for (int i = 0; i < count; ++i) {
        if (p) {
            p->m_x08 = 0;
            p->m_w0C = 0;
            p->m_w0E = 0xffff;
        }
        ++p;
    }
}

// Residue: target `add eax, 0x8` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x0097a780 _Fill20 size=50
extern "C" void __cdecl Fill20(Elem20* p, int count) {
    for (int i = 0; i < count; ++i) {
        if (p) {
            p->m_v0 = -1;
            p->m_v1 = -1;
            p->m_v2 = -1;
            p->m_v3 = -1;
            p->m_v4 = -1;
        }
        ++p;
    }
}

// Residue: target `mov eax, [esp+0x4]` vs base `mov ecx, [esp+0xc]` (register/schedule).
// FUNCTION: SpinTires.exe 0x0097a7c0 _Copy20 size=66
extern "C" void __cdecl Copy20(Elem20* dst, int count, const Elem20* src) {
    for (int i = 0; i < count; ++i) {
        if (dst) {
            dst->m_v0 = src->m_v0;
            dst->m_v1 = src->m_v1;
            dst->m_v2 = src->m_v2;
            dst->m_v3 = src->m_v3;
            dst->m_v4 = src->m_v4;
        }
        ++dst;
        ++src;
    }
}

// Residue: target `mov edx, [esp+0xc]` vs base `mov edx, [esp+0x8]` (register/schedule).
// FUNCTION: SpinTires.exe 0x0097a880 _Copy20b size=62
extern "C" void __cdecl Copy20b(Elem20* dst, int count, const Elem20* src) {
    for (int i = 0; i < count; ++i) {
        dst->m_v0 = src->m_v0;
        dst->m_v1 = src->m_v1;
        dst->m_v2 = src->m_v2;
        dst->m_v3 = src->m_v3;
        dst->m_v4 = src->m_v4;
        ++dst;
        ++src;
    }
}

// Residue: target `mov eax, [esp+0x4]` vs base `mov ecx, [esp+0xc]` (register/schedule).
// FUNCTION: SpinTires.exe 0x0097ad10 _Copy16_ size=53
extern "C" void __cdecl Copy16_(s32* dst, int count, const s32* src) {
    for (int i = 0; i < count; ++i) {
        if (dst) {
            dst[0] = src[0];
            dst[1] = src[1];
            dst[2] = src[2];
            dst[3] = src[3];
        }
        dst += 4;
        src += 4;
    }
}

// Residue: target `mov eax, [esp+0x4]` vs base `mov ecx, [esp+0xc]` (register/schedule).
// FUNCTION: SpinTires.exe 0x0097ae60 _Copy20c size=59
extern "C" void __cdecl Copy20c(Elem20* dst, int count, const Elem20* src) {
    for (int i = 0; i < count; ++i) {
        if (dst) {
            dst->m_v0 = src->m_v0;
            dst->m_v1 = src->m_v1;
            dst->m_v2 = src->m_v2;
            dst->m_v3 = src->m_v3;
            dst->m_v4 = src->m_v4;
        }
        ++dst;
        ++src;
    }
}

// Residue: target `<nop>` vs base `push ebx` (register/schedule).
// FUNCTION: SpinTires.exe 0x0097aea0 _Copy36 size=48
extern "C" void __cdecl Copy36(Elem36* dst, int count, const Elem36* src) {
    for (int i = 0; i < count; ++i) {
        if (dst) {
            *dst = *src;
        }
        ++dst;
        ++src;
    }
}

// FUNCTION: SpinTires.exe 0x0097e530 _Fill4 size=33
extern "C" void __cdecl Fill4(s32* dst, int count, const s32* value) {
    for (int i = 0; i < count; ++i) {
        dst[i] = *value;
    }
}

// Residue: target `mov ecx, [esp+0x8]` vs base `mov edx, [esp+0x8]` (register/schedule).
// FUNCTION: SpinTires.exe 0x0097e8f0 _Copy8 size=41
extern "C" void __cdecl Copy8(Elem8* dst, int count, const Elem8* src) {
    for (int i = 0; i < count; ++i) {
        if (dst) {
            dst->m_v[0] = src->m_v[0];
            dst->m_v[1] = src->m_v[1];
        }
        ++dst;
        ++src;
    }
}


// ---------------------------------------------------------------------------
// Free x87 helpers.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00963c40 _AbsFA size=15
extern "C" float AbsFA(float value) {
    float result = fabsf(value);
    return result;
}

// FUNCTION: SpinTires.exe 0x0096b3b0 _AbsFB size=15
extern "C" float AbsFB(float value) {
    float result = fabsf(value);
    return result;
}

// FUNCTION: SpinTires.exe 0x0096d930 _AbsFC size=15
extern "C" float AbsFC(float value) {
    float result = fabsf(value);
    return result;
}


// ---------------------------------------------------------------------------
// Standard-ABI leaf family: anonymous accessors, empty bodies, x87 wrappers.
// Each function is named after its address; the mangled symbol is the
// extern "C" decoration of that name.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00963c50 _FUN_00963c50 size=1
extern "C" void FUN_00963c50() {}

// FUNCTION: SpinTires.exe 0x00963cc0 _FUN_00963cc0 size=1
extern "C" void FUN_00963cc0() {}

// FUNCTION: SpinTires.exe 0x00966c80 _FUN_00966c80 size=1
extern "C" void FUN_00966c80() {}

// FUNCTION: SpinTires.exe 0x00966ee0 _FUN_00966ee0 size=1
extern "C" void FUN_00966ee0() {}

// FUNCTION: SpinTires.exe 0x00966f20 _FUN_00966f20 size=1
extern "C" void FUN_00966f20() {}

// FUNCTION: SpinTires.exe 0x0096a5e0 _FUN_0096a5e0 size=1
extern "C" void FUN_0096a5e0() {}

// FUNCTION: SpinTires.exe 0x0096a5f0 _FUN_0096a5f0 size=1
extern "C" void FUN_0096a5f0() {}

// FUNCTION: SpinTires.exe 0x0096a620 _FUN_0096a620 size=1
extern "C" void FUN_0096a620() {}

// FUNCTION: SpinTires.exe 0x0096a690 _FUN_0096a690 size=1
extern "C" void FUN_0096a690() {}

// FUNCTION: SpinTires.exe 0x0096a6a0 _FUN_0096a6a0 size=1
extern "C" void FUN_0096a6a0() {}

// FUNCTION: SpinTires.exe 0x0096a6e0 _FUN_0096a6e0 size=1
extern "C" void FUN_0096a6e0() {}

// FUNCTION: SpinTires.exe 0x00973450 _FUN_00973450 size=1
extern "C" void FUN_00973450() {}

// FUNCTION: SpinTires.exe 0x00973460 _FUN_00973460 size=1
extern "C" void FUN_00973460() {}

// FUNCTION: SpinTires.exe 0x00973470 _FUN_00973470 size=1
extern "C" void FUN_00973470() {}

// FUNCTION: SpinTires.exe 0x00973480 _FUN_00973480 size=1
extern "C" void FUN_00973480() {}

// FUNCTION: SpinTires.exe 0x0097a520 _FUN_0097a520 size=1
extern "C" void FUN_0097a520() {}

// FUNCTION: SpinTires.exe 0x0097a570 _FUN_0097a570 size=1
extern "C" void FUN_0097a570() {}

// FUNCTION: SpinTires.exe 0x0097a600 _FUN_0097a600 size=1
extern "C" void FUN_0097a600() {}

// FUNCTION: SpinTires.exe 0x0097a770 _FUN_0097a770 size=1
extern "C" void FUN_0097a770() {}

// FUNCTION: SpinTires.exe 0x0097a920 _FUN_0097a920 size=1
extern "C" void FUN_0097a920() {}

// FUNCTION: SpinTires.exe 0x0097a930 _FUN_0097a930 size=1
extern "C" void FUN_0097a930() {}

// FUNCTION: SpinTires.exe 0x0097e4a0 _FUN_0097e4a0 size=1
extern "C" void FUN_0097e4a0() {}

// FUNCTION: SpinTires.exe 0x0097e4e0 _FUN_0097e4e0 size=1
extern "C" void FUN_0097e4e0() {}

// FUNCTION: SpinTires.exe 0x0097e510 _FUN_0097e510 size=1
extern "C" void FUN_0097e510() {}

// FUNCTION: SpinTires.exe 0x0097e520 _FUN_0097e520 size=1
extern "C" void FUN_0097e520() {}

// FUNCTION: SpinTires.exe 0x0097e560 _FUN_0097e560 size=1
extern "C" void FUN_0097e560() {}

// FUNCTION: SpinTires.exe 0x0097e570 _FUN_0097e570 size=1
extern "C" void FUN_0097e570() {}

// FUNCTION: SpinTires.exe 0x0097e5a0 _FUN_0097e5a0 size=1
extern "C" void FUN_0097e5a0() {}

// FUNCTION: SpinTires.exe 0x0097e5c0 _FUN_0097e5c0 size=1
extern "C" void FUN_0097e5c0() {}

// FUNCTION: SpinTires.exe 0x0097e6c0 _FUN_0097e6c0 size=1
extern "C" void FUN_0097e6c0() {}

// FUNCTION: SpinTires.exe 0x00963990 @FUN_00963990@4 size=3
extern "C" void* __fastcall FUN_00963990(void* self) {
    return self;
}

// FUNCTION: SpinTires.exe 0x00963ae0 @FUN_00963ae0@4 size=3
extern "C" void* __fastcall FUN_00963ae0(void* self) {
    return self;
}

// FUNCTION: SpinTires.exe 0x00963af0 @FUN_00963af0@4 size=3
extern "C" void* __fastcall FUN_00963af0(void* self) {
    return self;
}

// FUNCTION: SpinTires.exe 0x00963b00 @FUN_00963b00@4 size=3
extern "C" void* __fastcall FUN_00963b00(void* self) {
    return self;
}

// FUNCTION: SpinTires.exe 0x009661f0 @FUN_009661f0@4 size=3
extern "C" void* __fastcall FUN_009661f0(void* self) {
    return self;
}

// FUNCTION: SpinTires.exe 0x00966220 @FUN_00966220@4 size=3
extern "C" void* __fastcall FUN_00966220(void* self) {
    return self;
}

// FUNCTION: SpinTires.exe 0x00966240 @FUN_00966240@4 size=3
extern "C" void* __fastcall FUN_00966240(void* self) {
    return self;
}

// FUNCTION: SpinTires.exe 0x009670d0 @FUN_009670d0@4 size=3
extern "C" void* __fastcall FUN_009670d0(void* self) {
    return self;
}

// FUNCTION: SpinTires.exe 0x009670e0 @FUN_009670e0@4 size=3
extern "C" void* __fastcall FUN_009670e0(void* self) {
    return self;
}

// FUNCTION: SpinTires.exe 0x009744d0 @FUN_009744d0@4 size=3
extern "C" void* __fastcall FUN_009744d0(void* self) {
    return self;
}

// FUNCTION: SpinTires.exe 0x00963980 @FUN_00963980@4 size=3
extern "C" void* __fastcall FUN_00963980(void** self) {
    return *self;
}

// FUNCTION: SpinTires.exe 0x009639b0 @FUN_009639b0@4 size=3
extern "C" void* __fastcall FUN_009639b0(void** self) {
    return *self;
}

// FUNCTION: SpinTires.exe 0x009661d0 @FUN_009661d0@4 size=3
extern "C" void* __fastcall FUN_009661d0(void** self) {
    return *self;
}

// FUNCTION: SpinTires.exe 0x009661e0 @FUN_009661e0@4 size=3
extern "C" void* __fastcall FUN_009661e0(void** self) {
    return *self;
}

// FUNCTION: SpinTires.exe 0x0096b240 @FUN_0096b240@4 size=3
extern "C" void* __fastcall FUN_0096b240(void** self) {
    return *self;
}

// FUNCTION: SpinTires.exe 0x009735f0 @FUN_009735f0@4 size=3
extern "C" void* __fastcall FUN_009735f0(void** self) {
    return *self;
}

// FUNCTION: SpinTires.exe 0x009744e0 @FUN_009744e0@4 size=3
extern "C" void* __fastcall FUN_009744e0(void** self) {
    return *self;
}

// FUNCTION: SpinTires.exe 0x0097a4f0 @FUN_0097a4f0@4 size=3
extern "C" void* __fastcall FUN_0097a4f0(void** self) {
    return *self;
}

// FUNCTION: SpinTires.exe 0x0097a5a0 @FUN_0097a5a0@4 size=3
extern "C" void* __fastcall FUN_0097a5a0(void** self) {
    return *self;
}

// FUNCTION: SpinTires.exe 0x00966a50 @FUN_00966a50@4 size=4
extern "C" s32 __fastcall FUN_00966a50(const void* self) {
    return *(const s32*)((const u8*)self + 0xc);
}

// FUNCTION: SpinTires.exe 0x009670f0 @FUN_009670f0@4 size=4
extern "C" s32 __fastcall FUN_009670f0(const void* self) {
    return *(const s32*)((const u8*)self + 0x60);
}

// FUNCTION: SpinTires.exe 0x0096af80 @FUN_0096af80@4 size=4
extern "C" s32 __fastcall FUN_0096af80(const void* self) {
    return *(const s32*)((const u8*)self + 0x40);
}

// FUNCTION: SpinTires.exe 0x0096b230 @FUN_0096b230@4 size=4
extern "C" s32 __fastcall FUN_0096b230(const void* self) {
    return *(const s32*)((const u8*)self + 0xc);
}

// FUNCTION: SpinTires.exe 0x0096c410 @FUN_0096c410@4 size=4
extern "C" s32 __fastcall FUN_0096c410(const void* self) {
    return *(const s32*)((const u8*)self + 0x4);
}

// FUNCTION: SpinTires.exe 0x0096c460 @FUN_0096c460@4 size=4
extern "C" s32 __fastcall FUN_0096c460(const void* self) {
    return *(const s32*)((const u8*)self + 0x4);
}

// FUNCTION: SpinTires.exe 0x0097a4e0 @FUN_0097a4e0@4 size=4
extern "C" s32 __fastcall FUN_0097a4e0(const void* self) {
    return *(const s32*)((const u8*)self + 0x4);
}

// FUNCTION: SpinTires.exe 0x0097a540 @FUN_0097a540@4 size=4
extern "C" s32 __fastcall FUN_0097a540(const void* self) {
    return *(const s32*)((const u8*)self + 0x4);
}

// FUNCTION: SpinTires.exe 0x0097a590 @FUN_0097a590@4 size=4
extern "C" s32 __fastcall FUN_0097a590(const void* self) {
    return *(const s32*)((const u8*)self + 0x4);
}

// FUNCTION: SpinTires.exe 0x0097a620 @FUN_0097a620@4 size=4
extern "C" s32 __fastcall FUN_0097a620(const void* self) {
    return *(const s32*)((const u8*)self + 0x4);
}

// FUNCTION: SpinTires.exe 0x0097e450 @FUN_0097e450@4 size=4
extern "C" s32 __fastcall FUN_0097e450(const void* self) {
    return *(const s32*)((const u8*)self + 0x4);
}

// FUNCTION: SpinTires.exe 0x0097e470 @FUN_0097e470@4 size=4
extern "C" s32 __fastcall FUN_0097e470(const void* self) {
    return *(const s32*)((const u8*)self + 0x4);
}

// FUNCTION: SpinTires.exe 0x0097e4d0 @FUN_0097e4d0@4 size=4
extern "C" s32 __fastcall FUN_0097e4d0(const void* self) {
    return *(const s32*)((const u8*)self + 0x4);
}

// FUNCTION: SpinTires.exe 0x0096a590 @FUN_0096a590@4 size=4
extern "C" int __fastcall FUN_0096a590(const signed char* self) {
    return *self;
}

// FUNCTION: SpinTires.exe 0x009716b0 @FUN_009716b0@4 size=4
extern "C" void* __fastcall FUN_009716b0(void* self) {
    return (u8*)self + 0x2c;
}

// FUNCTION: SpinTires.exe 0x00973490 @FUN_00973490@4 size=4
extern "C" void* __fastcall FUN_00973490(void* self) {
    return (u8*)self + 0x50;
}

// FUNCTION: SpinTires.exe 0x009734a0 @FUN_009734a0@4 size=4
extern "C" void* __fastcall FUN_009734a0(void* self) {
    return (u8*)self + 0x50;
}

// FUNCTION: SpinTires.exe 0x00966a40 _FUN_00966a40 size=6
extern "C" int FUN_00966a40() {
    return 0x1;
}

// FUNCTION: SpinTires.exe 0x00966a80 _FUN_00966a80 size=6
extern "C" int FUN_00966a80() {
    return 0x1;
}

// FUNCTION: SpinTires.exe 0x00966c00 _FUN_00966c00 size=6
extern "C" int FUN_00966c00() {
    return 0xccb0e8;
}

// FUNCTION: SpinTires.exe 0x0096af30 _FUN_0096af30 size=6
extern "C" int FUN_0096af30() {
    return 0xd;
}

// FUNCTION: SpinTires.exe 0x0097a820 _FUN_0097a820 size=11
extern "C" int FUN_0097a820(int a, int b) {
    return a + b;
}

// FUNCTION: SpinTires.exe 0x0097a830 _FUN_0097a830 size=11
extern "C" int FUN_0097a830(int a, int b) {
    return a + b;
}

// FUNCTION: SpinTires.exe 0x0097a840 _FUN_0097a840 size=11
extern "C" int FUN_0097a840(int a, int b) {
    return a + b;
}

// FUNCTION: SpinTires.exe 0x00970eb0 _FUN_00970eb0 size=15
extern "C" float FUN_00970eb0(float value) {
    float result = fabsf(value);
    return result;
}

// FUNCTION: SpinTires.exe 0x00975540 _FUN_00975540 size=15
extern "C" float FUN_00975540(float value) {
    float result = fabsf(value);
    return result;
}

// FUNCTION: SpinTires.exe 0x0097be00 _FUN_0097be00 size=15
extern "C" float FUN_0097be00(float value) {
    float result = fabsf(value);
    return result;
}

// FUNCTION: SpinTires.exe 0x0097f000 _FUN_0097f000 size=15
extern "C" float FUN_0097f000(float value) {
    float result = fabsf(value);
    return result;
}

// FUNCTION: SpinTires.exe 0x00963c00 _FUN_00963c00 size=18
extern "C" float FUN_00963c00(float value) {
    float result = sqrtf(value);
    return result;
}

// FUNCTION: SpinTires.exe 0x009671e0 _FUN_009671e0 size=18
extern "C" float FUN_009671e0(float value) {
    float result = sqrtf(value);
    return result;
}

// FUNCTION: SpinTires.exe 0x0096d910 _FUN_0096d910 size=18
extern "C" float FUN_0096d910(float value) {
    float result = sqrtf(value);
    return result;
}

// FUNCTION: SpinTires.exe 0x0096e9c0 _FUN_0096e9c0 size=18
extern "C" float FUN_0096e9c0(float value) {
    float result = sqrtf(value);
    return result;
}

// FUNCTION: SpinTires.exe 0x00970e70 _FUN_00970e70 size=18
extern "C" float FUN_00970e70(float value) {
    float result = sqrtf(value);
    return result;
}

// FUNCTION: SpinTires.exe 0x00972aa0 _FUN_00972aa0 size=18
extern "C" float FUN_00972aa0(float value) {
    float result = sqrtf(value);
    return result;
}

// FUNCTION: SpinTires.exe 0x00974500 _FUN_00974500 size=18
extern "C" float FUN_00974500(float value) {
    float result = sqrtf(value);
    return result;
}

// FUNCTION: SpinTires.exe 0x00975500 _FUN_00975500 size=18
extern "C" float FUN_00975500(float value) {
    float result = sqrtf(value);
    return result;
}

// FUNCTION: SpinTires.exe 0x0097bde0 _FUN_0097bde0 size=18
extern "C" float FUN_0097bde0(float value) {
    float result = sqrtf(value);
    return result;
}

// FUNCTION: SpinTires.exe 0x0097efc0 _FUN_0097efc0 size=18
extern "C" float FUN_0097efc0(float value) {
    float result = sqrtf(value);
    return result;
}

// FUNCTION: SpinTires.exe 0x00963c20 _FUN_00963c20 size=30
extern "C" float FUN_00963c20(float value) {
    float root = sqrtf(value);
    float result = 1.0f / root;
    return result;
}

// FUNCTION: SpinTires.exe 0x00967200 _FUN_00967200 size=30
extern "C" float FUN_00967200(float value) {
    float root = sqrtf(value);
    float result = 1.0f / root;
    return result;
}

// FUNCTION: SpinTires.exe 0x00970e90 _FUN_00970e90 size=30
extern "C" float FUN_00970e90(float value) {
    float root = sqrtf(value);
    float result = 1.0f / root;
    return result;
}

// FUNCTION: SpinTires.exe 0x00975520 _FUN_00975520 size=30
extern "C" float FUN_00975520(float value) {
    float root = sqrtf(value);
    float result = 1.0f / root;
    return result;
}

// FUNCTION: SpinTires.exe 0x0097efe0 _FUN_0097efe0 size=30
extern "C" float FUN_0097efe0(float value) {
    float root = sqrtf(value);
    float result = 1.0f / root;
    return result;
}


// ---------------------------------------------------------------------------
// Second leaf sweep: stdcall zero returns, field arithmetic, chained getters,
// pair returns and vtable installers.
// ---------------------------------------------------------------------------

extern u32 g_exe_00bece58;
extern u32 g_exe_00c1f674;
extern u32 g_exe_00c1f72c;

// FUNCTION: SpinTires.exe 0x00966a30 _FUN_00966a30@4 size=5
extern "C" int __stdcall FUN_00966a30(int unused) {
    return 0;
}

// FUNCTION: SpinTires.exe 0x00966a90 _FUN_00966a90@4 size=5
extern "C" int __stdcall FUN_00966a90(int unused) {
    return 0;
}

// FUNCTION: SpinTires.exe 0x0096f7e0 @FUN_0096f7e0@4 size=5
extern "C" void __fastcall FUN_0096f7e0(void* self) {
    *(s32*)((u8*)self + 0x40) += -0x70;
}

// FUNCTION: SpinTires.exe 0x00970160 _FUN_00970160 size=5
extern "C" int FUN_00970160(int value) {
    return value;
}

// FUNCTION: SpinTires.exe 0x00967130 @FUN_00967130@4 size=6
extern "C" void* __fastcall FUN_00967130(void* self) {
    *(u8*)self = 0;
    return self;
}

struct WordPair {
    s32 m_a;             // +0x00
    s32 m_b;             // +0x04
};
DECOMP_OFFSET_ASSERT(WordPair, m_a, 0x00);
DECOMP_OFFSET_ASSERT(WordPair, m_b, 0x04);

// FUNCTION: SpinTires.exe 0x00972d60 @FUN_00972d60@4 size=6
extern "C" WordPair __fastcall FUN_00972d60(const WordPair* self) {
    return *self;
}

// FUNCTION: SpinTires.exe 0x009639e0 @FUN_009639e0@4 size=7
extern "C" float* __fastcall FUN_009639e0(float* self) {
    *self = 1.0f;
    return self;
}

// FUNCTION: SpinTires.exe 0x0096bb10 @FUN_0096bb10@4 size=7
extern "C" int __fastcall FUN_0096bb10(const void* self) {
    return *(const s32*)((const u8*)self + 0x1c) + *(const s32*)((const u8*)self + 0x14);
}

// FUNCTION: SpinTires.exe 0x00973a00 @FUN_00973a00@4 size=7
extern "C" float __fastcall FUN_00973a00(const void* self) {
    return *(const float*)(*(const u8* const*)((const u8*)self + 0x10) + 0x10);
}

// FUNCTION: SpinTires.exe 0x00974550 @FUN_00974550@4 size=7
extern "C" float __fastcall FUN_00974550(const void* self) {
    return *(const float*)(*(const u8* const*)((const u8*)self + 0x0c) + 0x04);
}

// FUNCTION: SpinTires.exe 0x00974900 @FUN_00974900@4 size=7
extern "C" int __fastcall FUN_00974900(const void* self) {
    return *(const s32*)(*(const u8* const*)((const u8*)self + 0x08) + 0x04);
}

// FUNCTION: SpinTires.exe 0x00966a00 @FUN_00966a00@4 size=7
// RELOC: 0x2 DIR32 _g_exe_00bece58
extern "C" void __fastcall FUN_00966a00(void** self) {
    *self = &g_exe_00bece58;
}

// FUNCTION: SpinTires.exe 0x00966a60 @FUN_00966a60@4 size=7
// RELOC: 0x2 DIR32 _g_exe_00bece58
extern "C" __declspec(noinline) void __fastcall FUN_00966a60(void** self) {
    *self = &g_exe_00bece58;
}

// FUNCTION: SpinTires.exe 0x00967120 @FUN_00967120@4 size=7
// RELOC: 0x2 DIR32 _g_exe_00bece58
extern "C" void __fastcall FUN_00967120(void** self) {
    *self = &g_exe_00bece58;
}

// FUNCTION: SpinTires.exe 0x0096b0c0 @FUN_0096b0c0@4 size=7
// RELOC: 0x2 DIR32 _g_exe_00bece58
extern "C" void __fastcall FUN_0096b0c0(void** self) {
    *self = &g_exe_00bece58;
}

// FUNCTION: SpinTires.exe 0x0096b6d0 @FUN_0096b6d0@4 size=7
// RELOC: 0x2 DIR32 _g_exe_00bece58
extern "C" __declspec(noinline) void __fastcall FUN_0096b6d0(void** self) {
    *self = &g_exe_00bece58;
}

// FUNCTION: SpinTires.exe 0x0096c8c0 @FUN_0096c8c0@4 size=7
// RELOC: 0x2 DIR32 _g_exe_00bece58
extern "C" void __fastcall FUN_0096c8c0(void** self) {
    *self = &g_exe_00bece58;
}

// FUNCTION: SpinTires.exe 0x009739b0 @FUN_009739b0@4 size=7
// RELOC: 0x2 DIR32 _g_exe_00c1f674
extern "C" void __fastcall FUN_009739b0(void** self) {
    *self = &g_exe_00c1f674;
}

// FUNCTION: SpinTires.exe 0x009743f0 @FUN_009743f0@4 size=7
// RELOC: 0x2 DIR32 _g_exe_00c1f674
extern "C" void __fastcall FUN_009743f0(void** self) {
    *self = &g_exe_00c1f674;
}

// FUNCTION: SpinTires.exe 0x0097ef40 @FUN_0097ef40@4 size=7
// RELOC: 0x2 DIR32 _g_exe_00c1f72c
extern "C" void __fastcall FUN_0097ef40(void** self) {
    *self = &g_exe_00c1f72c;
}

// FUNCTION: SpinTires.exe 0x009742f0 @FUN_009742f0@4 size=9
// RELOC: 0x4 DIR32 _g_exe_00c1f674
extern "C" void* __fastcall FUN_009742f0(void** self) {
    *self = &g_exe_00c1f674;
    return self;
}

// ---------------------------------------------------------------------------
// Third sweep: stdcall field writers and thiscall span/index accessors.
// The owning types are anonymous in the binary, so each recovered layout is
// declared here with its verified field offsets.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00966a70 _FUN_00966a70@8 size=10
extern "C" void __stdcall FUN_00966a70(u8* p, int unused) {
    *p = 1;
}

// FUNCTION: SpinTires.exe 0x0096b030 _FUN_0096b030@4 size=13
extern "C" float __stdcall FUN_0096b030(const void* p) {
    return *(const float*)(*(const u8* const*)((const u8*)p + 0x24) + 0x10);
}

// Word span, element stride 1.
struct SpanWord1 {
    s32* m_begin;        // +0x00
    s32* At(int index);
};
DECOMP_OFFSET_ASSERT(SpanWord1, m_begin, 0x00);

// FUNCTION: SpinTires.exe 0x00975060 ?At@SpanWord1@exe_ar@@QAEPAHH@Z size=12
s32* SpanWord1::At(int index) {
    return m_begin + index;
}

// Word span, element stride 1 (second instance).
struct SpanWord1B {
    s32* m_begin;        // +0x00
    s32* At(int index);
};
DECOMP_OFFSET_ASSERT(SpanWord1B, m_begin, 0x00);

// FUNCTION: SpinTires.exe 0x0097e460 ?At@SpanWord1B@exe_ar@@QAEPAHH@Z size=12
s32* SpanWord1B::At(int index) {
    return m_begin + index;
}

// Word span, element stride 2.
struct SpanWord2 {
    s32* m_begin;        // +0x00
    s32* At(int index);
};
DECOMP_OFFSET_ASSERT(SpanWord2, m_begin, 0x00);

// FUNCTION: SpinTires.exe 0x0097e440 ?At@SpanWord2@exe_ar@@QAEPAHH@Z size=12
s32* SpanWord2::At(int index) {
    return m_begin + index * 2;
}

// Word span, element stride 2 (second instance).
struct SpanWord2B {
    s32* m_begin;        // +0x00
    s32* At(int index);
};
DECOMP_OFFSET_ASSERT(SpanWord2B, m_begin, 0x00);

// FUNCTION: SpinTires.exe 0x0097e4c0 ?At@SpanWord2B@exe_ar@@QAEPAHH@Z size=12
s32* SpanWord2B::At(int index) {
    return m_begin + index * 2;
}

// 16-byte record.
struct Record16 {
    s32 m_v[4];
};

// Span over 16-byte records, five records per index step.
struct SpanRecords16 {
    Record16* m_begin;   // +0x00
    Record16* At(int index);
};
DECOMP_OFFSET_ASSERT(SpanRecords16, m_begin, 0x00);

// FUNCTION: SpinTires.exe 0x0097a530 ?At@SpanRecords16@exe_ar@@QAEPAURecord16@2@H@Z size=15
Record16* SpanRecords16::At(int index) {
    return m_begin + index * 5;
}

// Word span, five elements per index step.
struct SpanStep5 {
    s32* m_begin;        // +0x00
    s32* At(int index);
};
DECOMP_OFFSET_ASSERT(SpanStep5, m_begin, 0x00);

// FUNCTION: SpinTires.exe 0x0097a580 ?At@SpanStep5@exe_ar@@QAEPAHH@Z size=15
s32* SpanStep5::At(int index) {
    return m_begin + index * 5;
}

// Word span, nine elements per index step.
struct SpanStep9 {
    s32* m_begin;        // +0x00
    s32* At(int index);
};
DECOMP_OFFSET_ASSERT(SpanStep9, m_begin, 0x00);

// FUNCTION: SpinTires.exe 0x0097a610 ?At@SpanStep9@exe_ar@@QAEPAHH@Z size=15
s32* SpanStep9::At(int index) {
    return m_begin + index * 9;
}

// Word span, three elements per index step.
struct SpanStep3 {
    s32* m_begin;        // +0x00
    s32* At(int index);
};
DECOMP_OFFSET_ASSERT(SpanStep3, m_begin, 0x00);

// FUNCTION: SpinTires.exe 0x0097e4b0 ?At@SpanStep3@exe_ar@@QAEPAHH@Z size=15
s32* SpanStep3::At(int index) {
    return m_begin + index * 3;
}

// Two-level table: a pointer to the real element array sits at +0x08.
struct TableIndex {
    u8 m_pad00[0x08];    // +0x00..+0x07
    s32** m_table;       // +0x08
    s32 At(int index);
};
DECOMP_OFFSET_ASSERT(TableIndex, m_table, 0x08);

// FUNCTION: SpinTires.exe 0x00974910 ?At@TableIndex@exe_ar@@QAEHH@Z size=15
s32 TableIndex::At(int index) {
    return (*m_table)[index];
}

// Bounded word array: count at +0x00, data at +0x08.
struct BoundedArray {
    s32 m_count;         // +0x00
    u8 m_pad04[0x04];    // +0x04
    s32* m_data;         // +0x08
    s32 At(int index);
};
DECOMP_OFFSET_ASSERT(BoundedArray, m_count, 0x00);
DECOMP_OFFSET_ASSERT(BoundedArray, m_data, 0x08);

// FUNCTION: SpinTires.exe 0x0096b210 ?At@BoundedArray@exe_ar@@QAEHH@Z size=22
s32 BoundedArray::At(int index) {
    if (index <= m_count) {
        return m_data[index];
    }
    return 0;
}

// 48-byte blob with element-wise copy assignment.
struct Blob48 {
    s32 m_v[12];
    void Assign(const Blob48& other);
};

// FUNCTION: SpinTires.exe 0x009639c0 ?Assign@Blob48@exe_ar@@QAEXABU12@@Z size=20
void Blob48::Assign(const Blob48& other) {
    *this = other;
}

// ---------------------------------------------------------------------------
// Fourth sweep: vtable installers and virtual-call dispatchers.
// ---------------------------------------------------------------------------

extern u32 g_exe_00c1f44c;
extern u32 g_exe_00c1f46c;
extern u32 g_exe_00c1f4b4;
extern u32 g_exe_00c1f524;
extern u32 g_exe_00c1f550;
extern u32 g_exe_00c1f6a8;
extern u32 g_exe_00c1f684;
extern u32 g_exe_00bfdb80;

// Two-word header with a vtable pointer and a 16-bit tag at +0x06.
struct Word6Vt {
    void* m_vt;          // +0x00
    u16 m_w4;            // +0x04
    u16 m_w6;            // +0x06
    Word6Vt* InitA();
    Word6Vt* InitB();
    Word6Vt* InitC();
    Word6Vt* InitD();
    Word6Vt* InitE();
};
DECOMP_OFFSET_ASSERT(Word6Vt, m_vt, 0x00);
DECOMP_OFFSET_ASSERT(Word6Vt, m_w6, 0x06);

// FUNCTION: SpinTires.exe 0x00966a10 ?InitA@Word6Vt@exe_ar@@QAEPAU12@XZ size=18
// RELOC: 0xd DIR32 _g_exe_00c1f44c
Word6Vt* Word6Vt::InitA() {
    m_w6 = 1;
    m_vt = &g_exe_00c1f44c;
    return this;
}

// FUNCTION: SpinTires.exe 0x00967100 ?InitB@Word6Vt@exe_ar@@QAEPAU12@XZ size=18
// RELOC: 0xd DIR32 _g_exe_00c1f4b4
Word6Vt* Word6Vt::InitB() {
    m_w6 = 1;
    m_vt = &g_exe_00c1f4b4;
    return this;
}

// FUNCTION: SpinTires.exe 0x0096b0a0 ?InitC@Word6Vt@exe_ar@@QAEPAU12@XZ size=18
// RELOC: 0xd DIR32 _g_exe_00c1f524
Word6Vt* Word6Vt::InitC() {
    m_w6 = 1;
    m_vt = &g_exe_00c1f524;
    return this;
}

// FUNCTION: SpinTires.exe 0x0096c870 ?InitD@Word6Vt@exe_ar@@QAEPAU12@XZ size=18
// RELOC: 0xd DIR32 _g_exe_00c1f550
Word6Vt* Word6Vt::InitD() {
    m_w6 = 1;
    m_vt = &g_exe_00c1f550;
    return this;
}

// FUNCTION: SpinTires.exe 0x00975040 ?InitE@Word6Vt@exe_ar@@QAEPAU12@XZ size=18
// RELOC: 0xd DIR32 _g_exe_00c1f6a8
Word6Vt* Word6Vt::InitE() {
    m_w6 = 1;
    m_vt = &g_exe_00c1f6a8;
    return this;
}

// Same header plus a word at +0x0C.
struct Word6VtEx {
    void* m_vt;          // +0x00
    u16 m_w4;            // +0x04
    u16 m_w6;            // +0x06
    u8 m_pad08[0x04];    // +0x08
    u32 m_x0C;           // +0x0C
    Word6VtEx* Init();
};
DECOMP_OFFSET_ASSERT(Word6VtEx, m_vt, 0x00);
DECOMP_OFFSET_ASSERT(Word6VtEx, m_w6, 0x06);
DECOMP_OFFSET_ASSERT(Word6VtEx, m_x0C, 0x0C);

// FUNCTION: SpinTires.exe 0x00966aa0 ?Init@Word6VtEx@exe_ar@@QAEPAU12@XZ size=25
// RELOC: 0xd DIR32 _g_exe_00c1f46c
Word6VtEx* Word6VtEx::Init() {
    m_w6 = 1;
    m_vt = &g_exe_00c1f46c;
    m_x0C = 0x20000;
    return this;
}

// Vtable plus four zeroed words.
struct VtZero4 {
    void* m_vt;          // +0x00
    s32 m_x04;           // +0x04
    s32 m_x08;           // +0x08
    s32 m_x0C;           // +0x0C
    s32 m_x10;           // +0x10
    VtZero4* Init();
};
DECOMP_OFFSET_ASSERT(VtZero4, m_vt, 0x00);
DECOMP_OFFSET_ASSERT(VtZero4, m_x04, 0x04);
DECOMP_OFFSET_ASSERT(VtZero4, m_x08, 0x08);
DECOMP_OFFSET_ASSERT(VtZero4, m_x0C, 0x0C);
DECOMP_OFFSET_ASSERT(VtZero4, m_x10, 0x10);

// FUNCTION: SpinTires.exe 0x00973a10 ?Init@VtZero4@exe_ar@@QAEPAU12@XZ size=23
// RELOC: 0x6 DIR32 _g_exe_00c1f684
VtZero4* VtZero4::Init() {
    m_vt = &g_exe_00c1f684;
    m_x04 = 0;
    m_x08 = 0;
    m_x0C = 0;
    m_x10 = 0;
    return this;
}

// FUNCTION: SpinTires.exe 0x00972e50 @FUN_00972e50@4 size=21
// RELOC: 0x6 DIR32 _g_exe_00bfdb80
// RELOC: 0x10 DIR32 _g_exe_00bece58
extern "C" void __fastcall FUN_00972e50(void* self) {
    *(void**)((u8*)self + 0x108) = &g_exe_00bfdb80;
    *(void**)((u8*)self + 0x100) = &g_exe_00bece58;
}

// FUNCTION: SpinTires.exe 0x009732a0 @FUN_009732a0@4 size=14
// RELOC: 0x3 DIR32 _g_exe_00bfdb80
// RELOC: 0x9 DIR32 _g_exe_00bece58
extern "C" void __fastcall FUN_009732a0(void* self) {
    *(void**)((u8*)self + 0x08) = &g_exe_00bfdb80;
    *(void**)((u8*)self) = &g_exe_00bece58;
}

// ---------------------------------------------------------------------------
// Fifth sweep: virtual-call dispatchers. Each forwards a scaled index to the
// interface method in vtable slot 4 and tail-jumps to it.
// ---------------------------------------------------------------------------

struct Dispatcher {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Visit(int first, int second);
    void Dispatch8(int first, int index);
    void Dispatch8B(int first, int index);
    void Dispatch8C(int first, int index);
    void Dispatch32(int first, int index);
    void Dispatch80(int first, int index);
    void Dispatch20(int first, int index);
    void Dispatch36(int first, int index);
    void Dispatch4(int first, int index);
    void Dispatch12(int first, int index);
};

// FUNCTION: SpinTires.exe 0x00966f00 ?Dispatch8@Dispatcher@exe_ar@@QAEXHH@Z size=21
void Dispatcher::Dispatch8(int first, int index) {
    Visit(first, index * 8);
}

// FUNCTION: SpinTires.exe 0x0097e5e0 ?Dispatch8B@Dispatcher@exe_ar@@QAEXHH@Z size=21
void Dispatcher::Dispatch8B(int first, int index) {
    Visit(first, index * 8);
}

// FUNCTION: SpinTires.exe 0x0097e690 ?Dispatch8C@Dispatcher@exe_ar@@QAEXHH@Z size=21
void Dispatcher::Dispatch8C(int first, int index) {
    Visit(first, index * 8);
}

// FUNCTION: SpinTires.exe 0x0096a6c0 ?Dispatch32@Dispatcher@exe_ar@@QAEXHH@Z size=18
void Dispatcher::Dispatch32(int first, int index) {
    Visit(first, index * 32);
}

// FUNCTION: SpinTires.exe 0x0097a860 ?Dispatch80@Dispatcher@exe_ar@@QAEXHH@Z size=21
void Dispatcher::Dispatch80(int first, int index) {
    Visit(first, index * 80);
}

// FUNCTION: SpinTires.exe 0x0097a8c0 ?Dispatch20@Dispatcher@exe_ar@@QAEXHH@Z size=22
void Dispatcher::Dispatch20(int first, int index) {
    Visit(first, index * 20);
}

// FUNCTION: SpinTires.exe 0x0097a8f0 ?Dispatch36@Dispatcher@exe_ar@@QAEXHH@Z size=22
void Dispatcher::Dispatch36(int first, int index) {
    Visit(first, index * 36);
}

// FUNCTION: SpinTires.exe 0x0097e620 ?Dispatch4@Dispatcher@exe_ar@@QAEXHH@Z size=19
void Dispatcher::Dispatch4(int first, int index) {
    Visit(first, index * 4);
}

// FUNCTION: SpinTires.exe 0x0097e660 ?Dispatch12@Dispatcher@exe_ar@@QAEXHH@Z size=22
void Dispatcher::Dispatch12(int first, int index) {
    Visit(first, index * 12);
}

// ---------------------------------------------------------------------------
// Sixth sweep: growable-vector release. The header is (begin, count, flags):
// the low 30 bits of flags are the element count, bit 31 marks the inline
// storage. Released storage goes back to the global allocator through its
// virtual free slot.
// ---------------------------------------------------------------------------

struct Allocator {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* block, u32 bytes);
};

extern "C" u32 g_exe_00c9d034;

template <class T>
struct DynArray {
    T* m_begin;          // +0x00
    s32 m_count;         // +0x04
    u32 m_flags;         // +0x08
    void Release();
};

template <class T>
void DynArray<T>::Release() {
    m_count = 0;
    if ((m_flags & 0x80000000u) == 0) {
        ((Allocator*)&g_exe_00c9d034)->Free(m_begin, (m_flags & 0x3fffffffu) * sizeof(T));
    }
    m_begin = 0;
    m_flags = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x00966fe0 ?Release@?$DynArray@UElem8@exe_ar@@@exe_ar@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x2a DIR32 _g_exe_00c9d034
template struct DynArray<Elem8>;

// Additional release instantiations (one per reconstructed element type).
struct Elem8B { s32 m_v[2]; };
struct Elem32 { s32 m_v[8]; };
struct Elem80 { s32 m_v[20]; };
struct Elem12 { s32 m_v[3]; };

// FUNCTION: SpinTires.exe 0x00967020 ?Release@?$DynArray@UElem8B@exe_ar@@@exe_ar@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x2a DIR32 _g_exe_00c9d034
template struct DynArray<Elem8B>;

// FUNCTION: SpinTires.exe 0x0097ea60 ?Release@?$DynArray@H@exe_ar@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
template struct DynArray<s32>;

// FUNCTION: SpinTires.exe 0x0096aeb0 ?Release@?$DynArray@UElem32@exe_ar@@@exe_ar@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x27 DIR32 _g_exe_00c9d034
template struct DynArray<Elem32>;

// FUNCTION: SpinTires.exe 0x0097b4e0 ?Release@?$DynArray@UElem80@exe_ar@@@exe_ar@@QAEXXZ size=63
// RELOC: 0x15 DIR32 _g_exe_00c9d034
// RELOC: 0x2a DIR32 _g_exe_00c9d034
template struct DynArray<Elem80>;

// FUNCTION: SpinTires.exe 0x0097b2e0 ?Release@?$DynArray@UElem20@exe_ar@@@exe_ar@@QAEXXZ size=64
// RELOC: 0x15 DIR32 _g_exe_00c9d034
// RELOC: 0x2b DIR32 _g_exe_00c9d034
template struct DynArray<Elem20>;

// FUNCTION: SpinTires.exe 0x0097b520 ?Release@?$DynArray@UElem36@exe_ar@@@exe_ar@@QAEXXZ size=64
// RELOC: 0x15 DIR32 _g_exe_00c9d034
// RELOC: 0x2b DIR32 _g_exe_00c9d034
template struct DynArray<Elem36>;


extern "C" u32 g_exe_00c9d02c;

struct Elem12B {
    s32 m_v[3];
};

struct DynArray12 {
    Elem12B* m_begin;    // +0x00
    s32 m_count;         // +0x04
    u32 m_flags;         // +0x08
    void Release();
};

// FUNCTION: SpinTires.exe 0x0097eaa0 ?Release@DynArray12@exe_ar@@QAEXXZ size=64
// RELOC: 0x15 DIR32 _g_exe_00c9d02c
// RELOC: 0x2b DIR32 _g_exe_00c9d02c
void DynArray12::Release() {
    m_count = 0;
    if ((m_flags & 0x80000000u) == 0) {
        ((Allocator*)&g_exe_00c9d02c)->Free(m_begin, (m_flags & 0x3fffffffu) * sizeof(Elem12B));
    }
    m_begin = 0;
    m_flags = 0x80000000u;
}

// Further release instantiations over distinct element types.
struct Float2 { float m_x, m_y; };
struct Word2 { s32 m_a, m_b; };
struct Pair16 { s16 m_a, m_b, m_c, m_d; };
struct Byte8 { s32 m_a, m_b; };
struct Handle2 { void* m_a; void* m_b; };
typedef void* voidp;
struct Record80 { s32 m_v[20]; };
struct Vec5i { s32 m_v[5]; };
struct Mat3x3f { float m_v[9]; };
struct Record32B { s32 m_v[8]; };

// FUNCTION: SpinTires.exe 0x0097ed10 ?Release@?$DynArray@UFloat2@exe_ar@@@exe_ar@@QAEXXZ
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x2a DIR32 _g_exe_00c9d034
template struct DynArray<Float2>;

// FUNCTION: SpinTires.exe 0x0097ed70 ?Release@?$DynArray@UWord2@exe_ar@@@exe_ar@@QAEXXZ
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x2a DIR32 _g_exe_00c9d034
template struct DynArray<Word2>;

// FUNCTION: SpinTires.exe 0x0097ee30 ?Release@?$DynArray@UPair16@exe_ar@@@exe_ar@@QAEXXZ
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x2a DIR32 _g_exe_00c9d034
template struct DynArray<Pair16>;

// FUNCTION: SpinTires.exe 0x0097ee70 ?Release@?$DynArray@UByte8@exe_ar@@@exe_ar@@QAEXXZ
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x2a DIR32 _g_exe_00c9d034
template struct DynArray<Byte8>;

// FUNCTION: SpinTires.exe 0x0097eeb0 ?Release@?$DynArray@UHandle2@exe_ar@@@exe_ar@@QAEXXZ
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x2a DIR32 _g_exe_00c9d034
template struct DynArray<Handle2>;

// FUNCTION: SpinTires.exe 0x0097ec50 ?Release@?$DynArray@M@exe_ar@@QAEXXZ
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
template struct DynArray<float>;

// FUNCTION: SpinTires.exe 0x0097edb0 ?Release@?$DynArray@I@exe_ar@@QAEXXZ
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
template struct DynArray<u32>;

// FUNCTION: SpinTires.exe 0x0097edf0 ?Release@?$DynArray@PAX@exe_ar@@QAEXXZ
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
template struct DynArray<voidp>;

// FUNCTION: SpinTires.exe 0x0097b9d0 ?Release@?$DynArray@URecord80@exe_ar@@@exe_ar@@QAEXXZ
// RELOC: 0x15 DIR32 _g_exe_00c9d034
// RELOC: 0x2a DIR32 _g_exe_00c9d034
template struct DynArray<Record80>;

// FUNCTION: SpinTires.exe 0x0097b4a0 ?Release@?$DynArray@UVec5i@exe_ar@@@exe_ar@@QAEXXZ
// RELOC: 0x15 DIR32 _g_exe_00c9d034
// RELOC: 0x2b DIR32 _g_exe_00c9d034
template struct DynArray<Vec5i>;

// FUNCTION: SpinTires.exe 0x0097ba10 ?Release@?$DynArray@UMat3x3f@exe_ar@@@exe_ar@@QAEXXZ
// RELOC: 0x15 DIR32 _g_exe_00c9d034
// RELOC: 0x2b DIR32 _g_exe_00c9d034
template struct DynArray<Mat3x3f>;

// FUNCTION: SpinTires.exe 0x0097ecd0 ?Release@?$DynArray@UElem12@exe_ar@@@exe_ar@@QAEXXZ
template struct DynArray<Elem12>;

// FUNCTION: SpinTires.exe 0x0096aef0 ?Release@?$DynArray@URecord32B@exe_ar@@@exe_ar@@QAEXXZ
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x27 DIR32 _g_exe_00c9d034
template struct DynArray<Record32B>;


// Release variant that receives the allocator instead of using the global one.
template <class T>
struct DynArrayFree {
    T* m_begin;          // +0x00
    s32 m_count;         // +0x04
    u32 m_flags;         // +0x08
    void Release(Allocator* alloc);
};

template <class T>
void DynArrayFree<T>::Release(Allocator* alloc) {
    m_count = 0;
    if ((m_flags & 0x80000000u) == 0) {
        alloc->Free(m_begin, (m_flags & 0x3fffffffu) * sizeof(T));
    }
    m_begin = 0;
    m_flags = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x00966fa0 ?Release@?$DynArrayFree@UElem8@exe_ar@@@exe_ar@@QAEXPAUAllocator@2@@Z size=60
template struct DynArrayFree<Elem8>;

// FUNCTION: SpinTires.exe 0x0097e8b0 ?Release@?$DynArrayFree@UFloat2@exe_ar@@@exe_ar@@QAEXPAUAllocator@2@@Z size=60
template struct DynArrayFree<Float2>;

// FUNCTION: SpinTires.exe 0x0097eb20 ?Release@?$DynArrayFree@UWord2@exe_ar@@@exe_ar@@QAEXPAUAllocator@2@@Z size=60
template struct DynArrayFree<Word2>;

// Reserve one element and return its address, growing through the array
// helper when the element count has reached the capacity in the low flag bits.
extern "C" void FUN_00597460(void* context, void* array, int size);

template <class T>
struct DynArrayAdd {
    T* m_begin;          // +0x00
    s32 m_count;         // +0x04
    u32 m_flags;         // +0x08
    T* Add(void* context);
};

template <class T>
T* DynArrayAdd<T>::Add(void* context) {
    if (m_count == (s32)(m_flags & 0x3fffffffu)) {
        FUN_00597460(context, this, sizeof(T));
    }
    return &m_begin[m_count++];
}

// FUNCTION: SpinTires.exe 0x0096abe0 ?Add@?$DynArrayAdd@UElem8@exe_ar@@@exe_ar@@QAEPAUElem8@2@PAX@Z size=48
template struct DynArrayAdd<Elem8>;

// Further reserve-one-element instantiations.
// FUNCTION: SpinTires.exe 0x0096ac10 ?Add@?$DynArrayAdd@UFloat2@exe_ar@@@exe_ar@@QAEPAUFloat2@2@PAX@Z size=48
template struct DynArrayAdd<Float2>;

// FUNCTION: SpinTires.exe 0x0096acc0 ?Add@?$DynArrayAdd@UWord2@exe_ar@@@exe_ar@@QAEPAUWord2@2@PAX@Z size=48
template struct DynArrayAdd<Word2>;

template <class T>
struct DynArrayAddG {
    T* m_begin;          // +0x00
    s32 m_count;         // +0x04
    u32 m_flags;         // +0x08
    T* Add();
};

template <class T>
T* DynArrayAddG<T>::Add() {
    if (m_count == (s32)(m_flags & 0x3fffffffu)) {
        FUN_00597460(&g_exe_00c9d034, this, sizeof(T));
    }
    return &m_begin[m_count++];
}

// FUNCTION: SpinTires.exe 0x0096ada0 ?Add@?$DynArrayAddG@UElem8@exe_ar@@@exe_ar@@QAEPAUElem8@2@XZ size=46
// RELOC: 0x14 DIR32 _g_exe_00c9d034
template struct DynArrayAddG<Elem8>;

// FUNCTION: SpinTires.exe 0x0096add0 ?Add@?$DynArrayAddG@UFloat2@exe_ar@@@exe_ar@@QAEPAUFloat2@2@XZ size=46
// RELOC: 0x14 DIR32 _g_exe_00c9d034
template struct DynArrayAddG<Float2>;

// FUNCTION: SpinTires.exe 0x0096ae00 ?Add@?$DynArrayAddG@UWord2@exe_ar@@@exe_ar@@QAEPAUWord2@2@XZ size=46
// RELOC: 0x14 DIR32 _g_exe_00c9d034
template struct DynArrayAddG<Word2>;


// FUNCTION: SpinTires.exe 0x0096c4b0 @FUN_0096c4b0@4 size=31
extern "C" void __fastcall FUN_0096c4b0(void* self) {
    u8* p = (u8*)self;
    u8 zero = 0;
    p[0] = zero;
    p[1] = zero;
    p[2] = zero;
    p[3] = zero;
    p[4] = zero;
    p[5] = zero;
    *(s32*)(p + 0x08) = -1;
    *(s32*)(p + 0x24) = -1;
}

// FUNCTION: SpinTires.exe 0x0096c4d0 @FUN_0096c4d0@4 size=32
extern "C" void __fastcall FUN_0096c4d0(void* self) {
    u8* p = (u8*)self;
    u8 zero = 0;
    p[0x38] = zero;
    p[0x39] = zero;
    p[0x3a] = zero;
    p[0x3b] = zero;
    p[0x3c] = zero;
    p[0x3d] = zero;
    *(s32*)(p + 0x40) = -1;
    *(s32*)(p + 0x5c) = -1;
}
} // namespace exe_ar



// ---------------------------------------------------------------------------
// Wave 30: TLS-backed dispatch/ctor twins and global-allocator helpers.
// ---------------------------------------------------------------------------

extern "C" unsigned long _g_TlsIdx_00CBA834;  // SpinTires.exe 0x00cba834
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern "C" u32 _g_exe_00bece58;  // SpinTires.exe 0x00bece58
extern "C" u32 _g_exe_00c9d034;  // SpinTires.exe 0x00c9d034
extern "C" u32 _g_exe_00c9d02c;  // SpinTires.exe 0x00c9d02c

extern "C" void __fastcall FUN_00966e50(void*);
extern "C" void __fastcall FUN_0096a120(void*);
extern "C" void __cdecl FUN_0096cb50(void*, int, int, void*);
extern "C" void __cdecl FUN_00973600(void*, int, int, void*);
extern "C" void __stdcall FUN_0097ab90(void*, unsigned int, unsigned int);
extern "C" void __stdcall FUN_0097ac90(void*, unsigned int, unsigned int);
extern "C" void __cdecl FUN_00595090(void*, void*);
extern "C" void* __cdecl FUN_005973d0(void*, void*, u32, u32);
extern "C" void __cdecl FUN_00597460(int*, void*, u32);
extern "C" void __stdcall FUN_005bfc20(int, int);
extern "C" double __cdecl FUN_00a0107a(double);

namespace exe_ar {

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

inline void NotifyTls28(void* p) {
    TlsContext28* ctx = (TlsContext28*)TlsGetValue(_g_TlsIdx_00CBA834);
    TlsObj28* obj = ctx->m_obj;
    (obj->*obj->m_vt->m_notify)(p, *(u16*)((char*)p + 4));
}
inline void FreeTlsFlag28(void* self) {
    TlsContext28* tb = (TlsContext28*)TlsGetValue(_g_TlsIdx_00CBA834);
    TlsObj28* obj = tb->m_obj;
    (obj->*obj->m_vt->m_notify)(self, *(u16*)((char*)self + 4));
}

struct TlsVtbl4 {
    void* m_pad0;
    u8* (__stdcall *slot1)(u32 p);
};
DECOMP_OFFSET_ASSERT(TlsVtbl4, slot1, 4);
struct TlsHolder4 { TlsVtbl4* m_vt; };
struct TlsBlock4 { u8 m_pad00[0x2c]; TlsHolder4* m_holder; };
DECOMP_OFFSET_ASSERT(TlsBlock4, m_holder, 0x2c);
inline void SetTls28(u32 p) {
    TlsBlock4* b = (TlsBlock4*)TlsGetValue(_g_TlsIdx_00CBA834);
    u8* r = b->m_holder->m_vt->slot1(p);
    *(u16*)(r + 4) = (u16)p;
}

struct TlsAllocVtbl {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Free(void* p, unsigned int size);   // slot +0x08
};
struct TlsBlockHeader {
    u8 m_pad00[0x2C];
    TlsAllocVtbl* m_heap;   // +0x2C
};
DECOMP_OFFSET_ASSERT(TlsBlockHeader, m_heap, 0x2C);

template <int Tag, int Bytes> void __cdecl TlsFreeConst(void* p) {
    if (!p) {
        return;
    }
    TlsBlockHeader* tb = (TlsBlockHeader*)TlsGetValue(_g_TlsIdx_00CBA834);
    tb->m_heap->Free(p, Bytes);
}

struct VtFlagCtorBase {
    void* m_vt; // +0x00
    u16 m_size; // +0x04
};
DECOMP_OFFSET_ASSERT(VtFlagCtorBase, m_size, 0x04);

struct GlobalAlloc28 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* p, u32 size);
};
float FloorCallAr(float x);
struct BufVec4Ar { u8* m_data; int m_size; u32 m_cap; void ReleaseWithAlloc(void*); };

#define DEFINE_VT_CTOR_AR(Cls)                                                        \
    namespace exe_ar {                                                                 \
    struct Cls {                                                                       \
        void* m_vt; /* +0x00 */                                                        \
        u16 m_size; /* +0x04 */                                                        \
        void* ConstructVt(bool freeBlock);                                             \
    };                                                                                 \
    DECOMP_OFFSET_ASSERT(Cls, m_size, 0x04);                                           \
    void* Cls::ConstructVt(bool freeBlock) {                                           \
        bool doFree = (freeBlock & 1) != 0;                                            \
        m_vt = &_g_exe_00bece58;                                                       \
        if (doFree) {                                                                  \
            FreeTlsFlag28(this);                                                       \
        }                                                                              \
        return this;                                                                   \
    }                                                                                  \
    }

#define DEFINE_FLAG_CTOR_AR(Cls, InitFn)                                              \
    namespace exe_ar {                                                                 \
    struct Cls {                                                                       \
        u8 m_pad00[4];                                                                 \
        u16 m_size; /* +0x04 */                                                        \
        void* Construct(bool freeBlock);                                               \
    };                                                                                 \
    DECOMP_OFFSET_ASSERT(Cls, m_size, 0x04);                                           \
    void* Cls::Construct(bool freeBlock) {                                             \
        InitFn((void**)this);                                                          \
        if (freeBlock & 1) {                                                           \
            FreeTlsFlag28(this);                                                       \
        }                                                                              \
        return this;                                                                   \
    }                                                                                  \
    }

struct DeallocVtbl28 {
    u8 m_pad00[0x10];
    void (__thiscall *m_dealloc)(void*, void*, u32);
};
DECOMP_OFFSET_ASSERT(DeallocVtbl28, m_dealloc, 0x10);

} // namespace exe_ar

// FUNCTION: SpinTires.exe 0x00966b90 _FUN_00966b90 size=35
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00966b90(void* p) { exe_ar::NotifyTls28(p); }

// FUNCTION: SpinTires.exe 0x00966c10 _FUN_00966c10 size=35
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00966c10(void* p) { exe_ar::NotifyTls28(p); }

// FUNCTION: SpinTires.exe 0x00967060 _FUN_00967060 size=35
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00967060(void* p) { exe_ar::NotifyTls28(p); }

// FUNCTION: SpinTires.exe 0x0096a700 _FUN_0096a700 size=35
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_0096a700(void* p) { exe_ar::NotifyTls28(p); }

// FUNCTION: SpinTires.exe 0x0096af50 _FUN_0096af50 size=35
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_0096af50(void* p) { exe_ar::NotifyTls28(p); }

// FUNCTION: SpinTires.exe 0x0096c840 _FUN_0096c840 size=35
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_0096c840(void* p) { exe_ar::NotifyTls28(p); }

// FUNCTION: SpinTires.exe 0x0096c890 _FUN_0096c890 size=35
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_0096c890(void* p) { exe_ar::NotifyTls28(p); }

// FUNCTION: SpinTires.exe 0x0096c950 _FUN_0096c950 size=35
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_0096c950(void* p) { exe_ar::NotifyTls28(p); }

// FUNCTION: SpinTires.exe 0x00973360 _FUN_00973360 size=35
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00973360(void* p) { exe_ar::NotifyTls28(p); }

// FUNCTION: SpinTires.exe 0x00975270 _FUN_00975270 size=35
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00975270(void* p) { exe_ar::NotifyTls28(p); }

// FUNCTION: SpinTires.exe 0x009752e0 _FUN_009752e0 size=35
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_009752e0(void* p) { exe_ar::NotifyTls28(p); }

// FUNCTION: SpinTires.exe 0x00966bc0 ?ConstructVt@VtCtor_00966bc0@exe_ar@@QAEPAX_N@Z size=50
// RELOC: 0xa DIR32 _g_exe_00bece58
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
DEFINE_VT_CTOR_AR(VtCtor_00966bc0)

// FUNCTION: SpinTires.exe 0x0096a730 ?ConstructVt@VtCtor_0096a730@exe_ar@@QAEPAX_N@Z size=50
// RELOC: 0xa DIR32 _g_exe_00bece58
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
DEFINE_VT_CTOR_AR(VtCtor_0096a730)

// FUNCTION: SpinTires.exe 0x0096c8d0 ?ConstructVt@VtCtor_0096c8d0@exe_ar@@QAEPAX_N@Z size=50
// RELOC: 0xa DIR32 _g_exe_00bece58
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
DEFINE_VT_CTOR_AR(VtCtor_0096c8d0)

// FUNCTION: SpinTires.exe 0x0096c910 ?ConstructVt@VtCtor_0096c910@exe_ar@@QAEPAX_N@Z size=50
// RELOC: 0xa DIR32 _g_exe_00bece58
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
DEFINE_VT_CTOR_AR(VtCtor_0096c910)

// FUNCTION: SpinTires.exe 0x009752a0 ?ConstructVt@VtCtor_009752a0@exe_ar@@QAEPAX_N@Z size=50
// RELOC: 0xa DIR32 _g_exe_00bece58
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
DEFINE_VT_CTOR_AR(VtCtor_009752a0)

// FUNCTION: SpinTires.exe 0x00975310 ?ConstructVt@VtCtor_00975310@exe_ar@@QAEPAX_N@Z size=50
// RELOC: 0xa DIR32 _g_exe_00bece58
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
DEFINE_VT_CTOR_AR(VtCtor_00975310)

// FUNCTION: SpinTires.exe 0x00966c40 ?Construct@FlagCtor_00966c40@exe_ar@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_00966a60@4
// RELOC: 0x10 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
DEFINE_FLAG_CTOR_AR(FlagCtor_00966c40, FUN_00966a60)

// FUNCTION: SpinTires.exe 0x0096af90 ?Construct@FlagCtor_0096af90@exe_ar@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_0096a120@4
// RELOC: 0x10 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
DEFINE_FLAG_CTOR_AR(FlagCtor_0096af90, FUN_0096a120)

// FUNCTION: SpinTires.exe 0x0096cce0 ?Construct@FlagCtor_0096cce0@exe_ar@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_0096b6d0@4
// RELOC: 0x10 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
DEFINE_FLAG_CTOR_AR(FlagCtor_0096cce0, FUN_0096b6d0)

// FUNCTION: SpinTires.exe 0x00967090 ?Construct@FlagCtor_00967090@exe_ar@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_00966e50@4
// RELOC: 0x10 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
DEFINE_FLAG_CTOR_AR(FlagCtor_00967090, FUN_00966e50)

// FUNCTION: SpinTires.exe 0x0096ab80 _FUN_0096ab80 size=34
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_0096ab80(u32 p) { exe_ar::SetTls28(p); }

// FUNCTION: SpinTires.exe 0x0097a940 _FUN_0097a940 size=34
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_0097a940(u32 p) { exe_ar::SetTls28(p); }

// FUNCTION: SpinTires.exe 0x0096cf40 _FUN_0096cf40 size=32
// RELOC: 0x18 REL32 _FUN_0096cb50
extern "C" void __cdecl FUN_0096cf40(void* a, int n, void* c) {
    if (n > 1) FUN_0096cb50(a, 0, n - 1, c);
}

// FUNCTION: SpinTires.exe 0x009737a0 _FUN_009737a0 size=32
// RELOC: 0x18 REL32 _FUN_00973600
extern "C" void __cdecl FUN_009737a0(void* a, int n, void* c) {
    if (n > 1) FUN_00973600(a, 0, n - 1, c);
}

// FUNCTION: SpinTires.exe 0x00974400 _FUN_00974400 size=36
// RELOC: 0xa DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00974400(void* p) { exe_ar::TlsFreeConst<100, 20>(p); }

// FUNCTION: SpinTires.exe 0x0097a990 _FUN_0097a990 size=36
// RELOC: 0xa DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_0097a990(void* p) { exe_ar::TlsFreeConst<100, 20>(p); }

// FUNCTION: SpinTires.exe 0x00967220 ?FloorCallAr@exe_ar@@YAMM@Z size=27
// RELOC: 0xb REL32 _FUN_00a0107a
float exe_ar::FloorCallAr(float x) {
    x = (float)FUN_00a0107a((double)x);
    return x;
}

// FUNCTION: SpinTires.exe 0x0096cb30 _FUN_0096cb30 size=30
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
// RELOC: 0x16 REL32 _FUN_00595090
extern "C" void __cdecl FUN_0096cb30(void* arg) {
    char* heap = static_cast<char*>(TlsGetValue(_g_TlsIdx_00CBA834));
    FUN_00595090(*reinterpret_cast<void**>(heap + 0x2c), arg);
}

// FUNCTION: SpinTires.exe 0x0097a970 _FUN_0097a970 size=28
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_0097a970(int arg) {
    exe_ar::TlsContext28* obj = (exe_ar::TlsContext28*)TlsGetValue(_g_TlsIdx_00CBA834);
    (obj->m_obj->*obj->m_obj->m_vt->m_set)(arg);
}

// FUNCTION: SpinTires.exe 0x0097e7b0 ?ReleaseWithAlloc@BufVec4Ar@exe_ar@@QAEXPAX@Z size=58
void exe_ar::BufVec4Ar::ReleaseWithAlloc(void* alloc) {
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
// Wave 30 stage 2: vector release / grow / reserve / swap / remove helpers.
// ---------------------------------------------------------------------------


extern "C" void __cdecl FUN_00597460(int*, void*, u32);
extern "C" void __stdcall FUN_005bfc20(int, int);

namespace exe_ar {

struct VecAllocPoolAr {
    virtual void Slot0();
    virtual void Slot1(void* p);
    virtual void Slot2(void* p, int size);
    virtual void Slot3(void* p, int size);
    virtual void Free(void* p, int size);
};

#define DEFINE_VEC_RELEASE_AR(Cls, ElemSize)                                       \
    struct Cls {                                                                    \
        void* m_data; s32 m_count; u32 m_cap;                                       \
        void Release(void* pool);                                                   \
    };                                                                              \
    void Cls::Release(void* pool) {                                                 \
        u32 cap = m_cap; m_count = 0;                                               \
        if (cap & 0x80000000u) { m_data = 0; m_cap = 0x80000000u; return; }         \
        ((VecAllocPoolAr*)pool)->Free(m_data, (cap & 0x3fffffffu) * (ElemSize));    \
        m_data = 0; m_cap = 0x80000000u;                                            \
    }

#define DEFINE_GROW_AR(Cls, ElemSize)                                              \
    struct Cls { u8 m_pad00[8]; u32 m_cap; int Grow(void* alloc, int desired); };   \
    int Cls::Grow(void* alloc, int desired) {                                       \
        int cap = (int)(m_cap & 0x3fffffffu);                                       \
        if (cap < desired) {                                                        \
            int next = cap + cap;                                                   \
            if (desired >= next) next = desired;                                    \
            return (int)FUN_005973d0(alloc, this, next, ElemSize);                  \
        }                                                                           \
        return 0;                                                                   \
    }

template <int Tag> struct S_Swap3Ar {
    u32 m_a, m_b, m_c;
    void Swap(S_Swap3Ar* other);
};
template <int Tag> void S_Swap3Ar<Tag>::Swap(S_Swap3Ar* other) {
    u32 t = m_a; m_a = other->m_a; other->m_a = t;
    t = m_b; m_b = other->m_b; other->m_b = t;
    t = m_c; m_c = other->m_c; other->m_c = t;
}

struct AllocObjAr;
struct AllocVtblAr {
    u8 m_pad00[0x10];
    void (__thiscall *m_free)(AllocObjAr*, void*, u32);
};
DECOMP_OFFSET_ASSERT(AllocVtblAr, m_free, 0x10);
struct AllocObjAr { AllocVtblAr* m_vtbl; };

#define DEF_ARRAY_RELEASE_AR(Cls, Stride)                                          \
    struct Cls { void* m_data; int m_count; u32 m_capacity; void Release(AllocObjAr*); }; \
    void Cls::Release(AllocObjAr* alloc) {                                          \
        u32 cap = m_capacity; m_count = 0;                                          \
        if (!(cap & 0x80000000u)) {                                                 \
            void (AllocObjAr::*fn)(void*, u32) = *(void (AllocObjAr::**)(void*, u32))((char*)*(void**)alloc + 0x10); \
            u32 bytes = (cap & 0x3fffffffu) * (Stride);                             \
            (alloc->*fn)(m_data, bytes);                                            \
        }                                                                           \
        m_data = 0; m_capacity = 0x80000000u;                                       \
    }

struct S652990Ar {
    int* m_first;
    int m_count;
    void RemoveAt(int index);
};
void S652990Ar::RemoveAt(int index) {
    --m_count;
    if (m_count != index) {
        int* q = m_first + m_count * 2;
        int* p = m_first + index * 2;
        for (int i = 0; i != 2; ++i) p[i] = q[i];
    }
}

struct S_BufReleaseAAr {
    void* m_data; int m_count; u32 m_cap;
    void Release(void* alloc);
};
void S_BufReleaseAAr::Release(void* alloc) {
    u32 cap = m_cap; m_count = 0;
    if (!(cap & 0x80000000u)) {
        ((VecAllocPoolAr*)alloc)->Free(m_data, (cap & 0x3fffffffu) * 12);
    }
    m_data = 0; m_cap = 0x80000000u;
}

} // namespace exe_ar

// FUNCTION: SpinTires.exe 0x0096ae50 ?Release@VecRelAr_0096ae50@exe_ar@@QAEXPAX@Z size=57
namespace exe_ar { struct VecRelAr_0096ae50 { void* m_data; s32 m_count; u32 m_cap; void Release(void*); };
void VecRelAr_0096ae50::Release(void* pool) {
    u32 cap = m_cap; m_count = 0;
    if (cap & 0x80000000u) { m_data = 0; m_cap = 0x80000000u; return; }
    ((VecAllocPoolAr*)pool)->Free(m_data, (cap & 0x3fffffffu) * 32);
    m_data = 0; m_cap = 0x80000000u;
} }

// FUNCTION: SpinTires.exe 0x0097ad50 ?Release@VecRelAr_0097ad50@exe_ar@@QAEXPAX@Z size=61
namespace exe_ar { struct VecRelAr_0097ad50 { void* m_data; s32 m_count; u32 m_cap; void Release(void*); };
void VecRelAr_0097ad50::Release(void* pool) {
    u32 cap = m_cap; m_count = 0;
    if (cap & 0x80000000u) { m_data = 0; m_cap = 0x80000000u; return; }
    ((VecAllocPoolAr*)pool)->Free(m_data, (cap & 0x3fffffffu) * 20);
    m_data = 0; m_cap = 0x80000000u;
} }

// FUNCTION: SpinTires.exe 0x00973700 ?Grow@GrowAr_00973700@exe_ar@@QAEHPAXH@Z size=49
// RELOC: 0x22 REL32 FUN_005973d0
namespace exe_ar { DEFINE_GROW_AR(GrowAr_00973700, 8) }

// FUNCTION: SpinTires.exe 0x0097a6a0 ?Grow@GrowAr_0097a6a0@exe_ar@@QAEHPAXH@Z size=49
// RELOC: 0x22 REL32 FUN_005973d0
namespace exe_ar { DEFINE_GROW_AR(GrowAr_0097a6a0, 16) }

// FUNCTION: SpinTires.exe 0x0097e7f0 ?Grow@GrowAr_0097e7f0@exe_ar@@QAEHPAXH@Z size=49
// RELOC: 0x22 REL32 FUN_005973d0
namespace exe_ar { DEFINE_GROW_AR(GrowAr_0097e7f0, 4) }

// FUNCTION: SpinTires.exe 0x00973740 _CopyPairsA_00973740 size=41
struct PairAr { u32 a, b; };
extern "C" void __cdecl CopyPairsA_00973740(PairAr* dst, const PairAr* src, int n) {
    for (int i = 0; i < n; i++) dst[i] = src[i];
}

// FUNCTION: SpinTires.exe 0x0097a5b0 ?Swap@?$S_Swap3Ar@$00@exe_ar@@QAEXPAU12@@Z size=41
namespace exe_ar { template <> void S_Swap3Ar<1>::Swap(S_Swap3Ar* other) {
    u32 t = m_a; m_a = other->m_a; other->m_a = t;
    t = m_b; m_b = other->m_b; other->m_b = t;
    t = m_c; m_c = other->m_c; other->m_c = t;
} }

// FUNCTION: SpinTires.exe 0x0097b320 ?Release@ArrayReleaseAr_0097b320@exe_ar@@QAEXPAUAllocObjAr@2@@Z size=60
namespace exe_ar { DEF_ARRAY_RELEASE_AR(ArrayReleaseAr_0097b320, 80) }

// FUNCTION: SpinTires.exe 0x0097e710 _FUN_0097e710@4 size=18
// RELOC: 0xb REL32 _FUN_005bfc20@8
// RELOC: 0x6 DIR32 _g_exe_00c9d034
extern "C" void __stdcall FUN_0097e710(int n) { FUN_005bfc20((int)&_g_exe_00c9d034, n); }

// FUNCTION: SpinTires.exe 0x0097e730 ?RemoveAt@S652990Ar@exe_ar@@QAEXH@Z size=49


// FUNCTION: SpinTires.exe 0x0097e830 ?Release@S_BufReleaseAAr@exe_ar@@QAEXPAX@Z size=61



// ---------------------------------------------------------------------------
// Wave 30 stage 3: grow / reserve / push helpers.
// ---------------------------------------------------------------------------

namespace exe_ar {

struct Elem8Ar { u32 a, b; };
struct PushCopy8Ar {
    Elem8Ar* m_data; u32 m_count; u32 m_capacity;
    void Push(const Elem8Ar* src);
};
void PushCopy8Ar::Push(const Elem8Ar* src) {
    if (m_count == (m_capacity & 0x3fffffffu)) {
        FUN_00597460(&_g_exe_00c9d034, &m_data, 8);
    }
    Elem8Ar* slot = &m_data[m_count];
    if (slot) {
        *slot = *src;
    }
    ++m_count;
}

struct Grow49Ar {
    u8 m_pad00[8];
    u32 m_cap;
    s32* Grow(int n);
};
s32* Grow49Ar::Grow(int n) {
    int cap = (int)(m_cap & 0x3fffffffu);
    if (cap < n) {
        int next = cap + cap;
        if (n >= next) next = n;
        return (s32*)FUN_005973d0((void*)&_g_exe_00c9d02c, this, next, 16);
    }
    return 0;
}

struct ReserveAllocAr {
    u8 m_pad00[4];
    int m_count;
    int m_capacity;
    void Reserve(void* alloc, int count);
};
void ReserveAllocAr::Reserve(void* alloc, int count) {
    unsigned cap = (unsigned)m_capacity & 0x3fffffffu;
    if ((int)cap < count) {
        int n = (int)(cap * 2);
        if (count >= n) n = count;
        FUN_005973d0(alloc, this, n, 12);
    }
    m_count = count;
}

struct Pair20Ar { u32 a[5]; };
struct PushPair20Ar {
    Pair20Ar* m_data; int m_size; u32 m_capacity;
    Pair20Ar& Push(int* p, const Pair20Ar* value);
};
Pair20Ar& PushPair20Ar::Push(int* p, const Pair20Ar* value) {
    if (m_size == (int)(m_capacity & 0x3fffffff)) {
        FUN_00597460(p, this, 0x14);
    }
    Pair20Ar* slot = m_data + m_size;
    if (slot) *slot = *value;
    ++m_size;
    return *slot;
}
struct PushPair20GlobalAr {
    Pair20Ar* m_data; int m_size; u32 m_capacity;
    Pair20Ar& Push(const Pair20Ar* value);
};
Pair20Ar& PushPair20GlobalAr::Push(const Pair20Ar* value) {
    if (m_size == (int)(m_capacity & 0x3fffffff)) {
        FUN_00597460((int*)&_g_exe_00c9d034, this, 0x14);
    }
    Pair20Ar* slot = m_data + m_size;
    if (slot) *slot = *value;
    ++m_size;
    return *slot;
}

} // namespace exe_ar

// FUNCTION: SpinTires.exe 0x0097e870 ?Grow@Grow12Ar_0097e870@exe_ar@@QAEHPAXH@Z size=49
// RELOC: 0x22 REL32 FUN_005973d0
namespace exe_ar { DEFINE_GROW_AR(Grow12Ar_0097e870, 12) }

// FUNCTION: SpinTires.exe 0x0097e930 ?Grow@Grow49Ar@exe_ar@@QAEPAHH@Z size=49
// RELOC: 0x22 REL32 FUN_005973d0
// RELOC: 0x1d DIR32 _g_exe_00c9d02c


// FUNCTION: SpinTires.exe 0x0097e9d0 ?Reserve@ReserveAllocAr@exe_ar@@QAEXPAXH@Z size=53
// RELOC: 0x26 REL32 FUN_005973d0


// FUNCTION: SpinTires.exe 0x0097ec00 ?Push@PushCopy8Ar@exe_ar@@QAEXPBUElem8Ar@2@@Z size=65
// RELOC: 0x14 DIR32 _g_exe_00c9d034
// RELOC: 0x19 REL32 _FUN_00597460


// FUNCTION: SpinTires.exe 0x0097b160 ?Push@PushPair20Ar@exe_ar@@QAEAAUPair20Ar@2@PAHPBU32@@Z size=86
// RELOC: 0x19 REL32 _FUN_00597460


// FUNCTION: SpinTires.exe 0x0097b3f0 ?Push@PushPair20GlobalAr@exe_ar@@QAEAAUPair20Ar@2@PBU32@@Z size=86
// RELOC: 0x19 REL32 _FUN_00597460
// RELOC: 0x14 DIR32 _g_exe_00c9d034

// Wave 30 skipped candidates (11): 0x00963bf0 is a 5 B `jmp` thunk
// (thunk_FUN_0085bc40). 0x0097b060 and 0x0097b0f0 (23 B, 98.6%) hit a
// register/schedule wall: first differing instruction `mov edx, [esp+4]`
// (target) vs `mov ecx, [esp+4]` (compiled) before forwarding to
// _FUN_0097ab90@12 / _FUN_0097ac90@12. Not attempted in this wave:
// 0x0096f7a0, 0x009733d0, 0x00973410, 0x0097b110, 0x0097e970, 0x0097ea10,
// 0x0097eae0, 0x0097eb60.

// --- Wave 38: cdecl float tolerance test (shape twin 0x0079f060) ---
// FUNCTION: SpinTires.exe 0x0097f010 _FUN_0097f010 size=48
extern "C" int __cdecl FUN_0097f010(float a, float b, float eps) {
    float delta = fabsf(a - b);
    return delta < eps ? 1 : 0;
}

// --- Wave 38: guarded pair-copy loop (shape twin 0x00a0e650) ---
// FUNCTION: SpinTires.exe 0x00973770 _FUN_00973770 size=45
extern "C" void __cdecl FUN_00973770(int* dst, int count, const int* src) {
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

// --- Wave 39: TLS bump-arena shrink twin (shape twin 0x00a0e9e0) ---
namespace w39_ar {
struct Block {
    u8 m_pad00[8];
    int m_limit;
    unsigned m_cursor;
    unsigned m_end;
    void ShrinkHook(void* p, int aligned);
};
DECOMP_OFFSET_ASSERT(Block, m_limit, 0x08);
DECOMP_OFFSET_ASSERT(Block, m_cursor, 0x0c);
DECOMP_OFFSET_ASSERT(Block, m_end, 0x10);
void Shrink3000(void* p, int n) {
    Block* tb = (Block*)TlsGetValue(_g_TlsIdx_00CBA834);
    int size = (n * 0x3000 + 0x7f) & 0xffffff80;
    int aligned = (size + 0xf) & 0xfffffff0;
    if (size > tb->m_limit || (u8*)p + aligned != (u8*)tb->m_cursor
        || *(unsigned*)((u8*)tb + 0x14) == (unsigned)p) {
        tb->ShrinkHook(p, aligned);
        return;
    }
    tb->m_cursor = (unsigned)p;
}
}
// --- Wave 39: 30 B float equality leaf ---
// FUNCTION: SpinTires.exe 0x00966200 _FUN_00966200 size=30
extern "C" int __cdecl FUN_00966200(const float* a, const float* b) {
    return *a >= *b;
}

// --- Wave 39: 38 B vtable-installing ctor (tpl 0x005e42e0) ---
namespace w39_ar {
struct BigCtor {
    u32 m_vt;
    u16 m_pad4;
    u16 m_06;
    u32 m_08;
    u32 m_0c;
    u32 m_10;
    u32 m_14;
    u32 m_18;
    u32 m_1c;
    BigCtor();
};
DECOMP_OFFSET_ASSERT(BigCtor, m_06, 0x06);
DECOMP_OFFSET_ASSERT(BigCtor, m_1c, 0x1c);
}
// FUNCTION: SpinTires.exe 0x0096b6a0 ??0BigCtor@w39_ar@@QAE@XZ size=38
w39_ar::BigCtor::BigCtor() {
    m_06 = 1;
    m_vt = 0x00c1f568;
    m_10 = 0;
    m_14 = 0;
    m_18 = 0;
    m_1c = 0;
    m_08 = 0;
    m_0c = 0;
}

// --- Wave 39: 61 B release-with-alloc (tpl 0x00408de0) ---
extern "C" void* g_Ar_alloc_c9d034; // 0x00c9d034
struct W39_ArAllocVt { void* m_pad[4]; void (__thiscall* m_free)(void*, void*, int); };
DECOMP_OFFSET_ASSERT(W39_ArAllocVt, m_free, 0x10);
struct W39_ArVec {
    void* m_data;
    u32 m_size;
    u32 m_cap;
    void Release(W39_ArAllocVt** alloc);
};
DECOMP_OFFSET_ASSERT(W39_ArVec, m_size, 0x04);
DECOMP_OFFSET_ASSERT(W39_ArVec, m_cap, 0x08);
// FUNCTION: SpinTires.exe 0x0097b360 ?Release@W39_ArVec@@QAEXPAPAUW39_ArAllocVt@@@Z size=61
void W39_ArVec::Release(W39_ArAllocVt** alloc) {
    u32 c = m_cap;
    m_size = 0;
    if ((c & 0x80000000u) == 0) {
        W39_ArAllocVt* vt = *alloc;
        vt->m_free(alloc, m_data, (c & 0x3fffffffu) * 0x24);
    }
    u32* capPtr = &m_cap;
    *capPtr = 0x80000000u;
    m_data = 0;
}

// --- Wave 39: 37 B bool-slot forwarders (shape twin 0x00703160) ---
struct W39_Byte1 { char b; };
extern "C" void __cdecl W39_Fun96cb50(void*, int, int, W39_Byte1);
// FUNCTION: SpinTires.exe 0x0096cf60 _FUN_0096cf60 size=37
// RELOC: 0x1c REL32 _FUN_0096cb50
extern "C" void __cdecl FUN_0096cf60(void* a, int n) {
    W39_Byte1 s;
    s.b = 0;
    if (n > 1)
        W39_Fun96cb50(a, 0, n - 1, s);
}

// FUNCTION: SpinTires.exe 0x00966290 ?Shrink3000@w39_ar@@YAXPAXH@Z size=72
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
// RELOC: 0x43 REL32 ?ShrinkHook@Block@w39_ar@@QAEXPAXH@Z
void w39_ar::Shrink3000(void*, int);

// ---------------------------------------------------------------------------
// Big-body twins (>128 B) and raw-scan standalone functions in exe_ar.
// ---------------------------------------------------------------------------
namespace exe_ar_big {
extern "C" unsigned long g_TlsIdx_00CBA834;   // SpinTires.exe 0x00cba834
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern "C" void __cdecl FUN_00595090(void*, void*);
extern "C" u32 g_exe_00c9d034;                 // SpinTires.exe 0x00c9d034

struct AllocVtblAR {
    u8 m_pad[0x10];                                   // +0x00..+0x0F
    void (__thiscall *m_free)(void*, void*, u32);     // +0x10
};
struct AllocAR { AllocVtblAR* m_vtbl; };
DECOMP_OFFSET_ASSERT(AllocVtblAR, m_free, 0x10);

// FUNCTION: SpinTires.exe 0x00966f70 _FUN_00966f70 size=30
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
// RELOC: 0x16 REL32 _FUN_00595090
extern "C" void __cdecl FUN_00966f70(void* arg) {
    char* heap = static_cast<char*>(TlsGetValue(g_TlsIdx_00CBA834));
    FUN_00595090(*reinterpret_cast<void**>(heap + 0x2c), arg);
}

struct SpanF7a0 {
    u8 m_pad[0x34];   // +0x00..+0x33
    void* m_ptr;      // +0x34
    s32 m_count;      // +0x38
    u32 m_cap;        // +0x3c
    void Release();
};
DECOMP_OFFSET_ASSERT(SpanF7a0, m_cap, 0x3c);
// FUNCTION: SpinTires.exe 0x0096f7a0 ?Release@SpanF7a0@exe_ar_big@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x29 DIR32 _g_exe_00c9d034
void SpanF7a0::Release() {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000u)) {
        ((AllocAR*)&g_exe_00c9d034)->m_vtbl->m_free(&g_exe_00c9d034, m_ptr, (cap & 0x3fffffffu) * 4);
    }
    m_ptr = 0;
    m_cap = 0x80000000u;
}

struct __declspec(align(16)) Vec3AlignAR {
    float m_x;  // +0x00
    float m_y;  // +0x04
    float m_z;  // +0x08
};
DECOMP_OFFSET_ASSERT(Vec3AlignAR, m_z, 0x08);
// FUNCTION: SpinTires.exe 0x0097a410 _FUN_0097a410 size=152
extern "C" void __cdecl FUN_0097a410(float* out, const Vec3AlignAR* a,
                                     const Vec3AlignAR* b, const Vec3AlignAR* c) {
    Vec3AlignAR u;
    u.m_x = b->m_x - a->m_x;
    u.m_y = b->m_y - a->m_y;
    u.m_z = b->m_z - a->m_z;
    Vec3AlignAR v;
    v.m_x = c->m_x - a->m_x;
    v.m_y = c->m_y - a->m_y;
    v.m_z = c->m_z - a->m_z;
    out[0] = u.m_y * v.m_z - u.m_z * v.m_y;
    out[1] = u.m_z * v.m_x - u.m_x * v.m_z;
    out[2] = u.m_x * v.m_y - u.m_y * v.m_x;
    out[3] = 0.0f;
}

struct RelVecAlloc4AR {
    virtual void P0() {} virtual void P1() {}
    virtual void P2() {} virtual void P3() {}
    virtual void Deallocate(void* ptr, u32 bytes) = 0;
};
struct RelVecEAE0 {
    void* m_first;  // +0x00
    int m_count;    // +0x04
    u32 m_cap;      // +0x08
    void Release();
};
DECOMP_OFFSET_ASSERT(RelVecEAE0, m_cap, 0x08);
// FUNCTION: SpinTires.exe 0x0097eae0 ?Release@RelVecEAE0@exe_ar_big@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x2a DIR32 _g_exe_00c9d034
void RelVecEAE0::Release() {
    m_count = 0;
    u32 cap = m_cap;
    if ((cap & 0x80000000u) == 0) {
        ((RelVecAlloc4AR*)&g_exe_00c9d034)->Deallocate(m_first, (cap & 0x3fffffffu) * 8);
    }
    m_first = 0;
    m_cap = 0x80000000u;
}
} // namespace exe_ar_big
