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

} // namespace exe_ar
