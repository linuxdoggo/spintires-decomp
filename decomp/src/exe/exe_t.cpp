#include "exe/exe_t.h"
#include "exe/hk_aabb_query.h"
#include "exe/hk_aabb_ext.h"

#include <windows.h>

namespace exe_t {

// ---------------------------------------------------------------------------
// "Store zero into the word at +0x04" (five /OPT:ICF-folded symbols).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x006600f0 ?Clear@Zero4A@exe_t@@QAEXXZ size=8
void Zero4A::Clear() {
    m_x4 = 0;
}

// FUNCTION: SpinTires.exe 0x00660330 ?Clear@Zero4B@exe_t@@QAEXXZ size=8
void Zero4B::Clear() {
    m_x4 = 0;
}

// FUNCTION: SpinTires.exe 0x00662310 ?Clear@Zero4C@exe_t@@QAEXXZ size=8
void Zero4C::Clear() {
    m_x4 = 0;
}

// FUNCTION: SpinTires.exe 0x00662fc0 ?Clear@Zero4D@exe_t@@QAEXXZ size=8
void Zero4D::Clear() {
    m_x4 = 0;
}

// FUNCTION: SpinTires.exe 0x00662820 ?Clear@Zero4E@exe_t@@QAEXXZ size=8
void Zero4E::Clear() {
    m_x4 = 0;
}

// ---------------------------------------------------------------------------
// "Load the word at +0x40 of the pointed-to record".
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00664010 ?Peek40A@exe_t@@YAIPBI@Z size=8
u32 Peek40A(const u32* record) {
    return record[0x10];
}

// FUNCTION: SpinTires.exe 0x006688a0 ?Peek40B@exe_t@@YAIPBI@Z size=8
u32 Peek40B(const u32* record) {
    return record[0x10];
}

// ---------------------------------------------------------------------------
// Masked flag words.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00660360 ?Masked@FlagWord8@exe_t@@QBEIXZ size=9
u32 FlagWord8::Masked() const {
    return m_flags & 0x3FFFFFFFu;
}

// FUNCTION: SpinTires.exe 0x00661e80 ?Masked@FlagWordEC@exe_t@@QBEIXZ size=12
u32 FlagWordEC::Masked() const {
    return m_flags & 0xC0FFFFFFu;
}

// FUNCTION: SpinTires.exe 0x00661e90 ?Or@FlagWordEC@exe_t@@QAEXI@Z size=18
void FlagWordEC::Or(u32 bits) {
    m_flags = bits | 0x3F000000u;
}

// ---------------------------------------------------------------------------
// Counter at +0x00.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00663020 ?Add@CounterA@exe_t@@QAEXH@Z size=9
void CounterA::Add(s32 n) {
    m_value += n;
}

// FUNCTION: SpinTires.exe 0x00663030 ?Sub@CounterA@exe_t@@QAEXH@Z size=9
void CounterA::Sub(s32 n) {
    m_value -= n;
}

// FUNCTION: SpinTires.exe 0x00665fd0 ?PostInc@CounterB@exe_t@@QAEHH@Z size=10
s32 CounterB::PostInc(int) {
    return m_value++;
}

// ---------------------------------------------------------------------------
// Word at +0x04 adjusted by a stack argument.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00662880 ?Sub@Sub4A@exe_t@@QAEXI@Z size=10
void Sub4A::Sub(u32 n) {
    m_x4 -= n;
}

// FUNCTION: SpinTires.exe 0x00662200 ?Sub@Sub4B@exe_t@@QAEXI@Z size=10
void Sub4B::Sub(u32 n) {
    m_x4 -= n;
}

// ---------------------------------------------------------------------------
// Constructor zeroing the first word.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00661fa0 ??0SlotInit0@exe_t@@QAE@XZ size=9
SlotInit0::SlotInit0() {
    m_x0 = 0;
}

// ---------------------------------------------------------------------------
// 16-bit field at +0x18.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00660220 ?IsZero@U16Field@exe_t@@QBEHXZ size=10
int U16Field::IsZero() const {
    return m_x18 == 0;
}

// ---------------------------------------------------------------------------
// Free integer addition.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00660120 ?AddInts@exe_t@@YAHHH@Z size=11
int AddInts(int a, int b) {
    return a + b;
}

// ---------------------------------------------------------------------------
// One-argument constructors.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x006602f0 ??0Ctor1A@exe_t@@QAE@I@Z size=11
Ctor1A::Ctor1A(u32 v)
    : m_x0(v) {
}

// FUNCTION: SpinTires.exe 0x00662730 ??0Ctor1B@exe_t@@QAE@I@Z size=11
Ctor1B::Ctor1B(u32 v)
    : m_x0(v) {
}

// FUNCTION: SpinTires.exe 0x00662760 ??0Ctor1C@exe_t@@QAE@I@Z size=11
Ctor1C::Ctor1C(u32 v)
    : m_x0(v) {
}

// FUNCTION: SpinTires.exe 0x00662770 ??0Ctor1D@exe_t@@QAE@I@Z size=11
Ctor1D::Ctor1D(u32 v)
    : m_x0(v) {
}

// FUNCTION: SpinTires.exe 0x006627a0 ??0Ctor1E@exe_t@@QAE@I@Z size=11
Ctor1E::Ctor1E(u32 v)
    : m_x0(v) {
}

// FUNCTION: SpinTires.exe 0x00665970 ??0Ctor1F@exe_t@@QAE@I@Z size=11
Ctor1F::Ctor1F(u32 v)
    : m_x0(v) {
}

// ---------------------------------------------------------------------------
// Float at +0x0C.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x006619e0 ?Get@FloatField@exe_t@@QBEXPAM@Z size=12
void FloatField::Get(float* out) const {
    *out = m_value;
}

// FUNCTION: SpinTires.exe 0x006619f0 ?Set@FloatField@exe_t@@QAEXPBM@Z size=12
void FloatField::Set(const float* in) {
    m_value = *in;
}

// ---------------------------------------------------------------------------
// 16-bit array at +0x1C.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00661a70 ?At@U16Arr@exe_t@@QBEGH@Z size=12
u16 U16Arr::At(int i) const {
    return m_arr[i];
}

// FUNCTION: SpinTires.exe 0x00661ab0 ?SetScalar@U16Arr@exe_t@@QAEXG@Z size=12
void U16Arr::SetScalar(u16 v) {
    m_x1e = v;
}

// ---------------------------------------------------------------------------
// Pointer-adjust helpers.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00661ed0 ?Adjust10@exe_t@@YAHPBC@Z size=11
int Adjust10(const s8* p) {
    return (int)p + p[0x10];
}

// FUNCTION: SpinTires.exe 0x00661f60 ?Adjust05@exe_t@@YAHPBC@Z size=11
int Adjust05(const s8* p) {
    return (int)p + p[0x05];
}

// ---------------------------------------------------------------------------
// Float setters.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00661e30 ?SetE0@Floats@exe_t@@QAEXM@Z size=13
void Floats::SetE0(float v) {
    m_fE0 = v;
}

// FUNCTION: SpinTires.exe 0x00661e50 ?SetE8@Floats@exe_t@@QAEXM@Z size=13
void Floats::SetE8(float v) {
    m_fE8 = v;
}

// FUNCTION: SpinTires.exe 0x00661e70 ?SetE4@Floats@exe_t@@QAEXM@Z size=13
void Floats::SetE4(float v) {
    m_fE4 = v;
}

// ---------------------------------------------------------------------------
// 32-byte pool accessor.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x006654d0 ?At@Pool32@exe_t@@QBEPAEG@Z size=13
u8* Pool32::At(u16 index) const {
    return m_base + (index << 5);
}

// ---------------------------------------------------------------------------
// Two-word copy.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x006600b0 ?CopyU16@exe_t@@YAXPAGPBG@Z size=15
void CopyU16(u16* dst, const u16* src) {
    *dst = *src;
}

// ---------------------------------------------------------------------------
// { data, size, capacityAndFlags } default constructors (eight folded copies).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00662050 ??0Head3A@exe_t@@QAE@XZ size=23
Head3A::Head3A()
    : m_data(0)
    , m_size(0)
    , m_capFlags(0x80000000u) {
}

// FUNCTION: SpinTires.exe 0x00662070 ??0Head3B@exe_t@@QAE@XZ size=23
Head3B::Head3B()
    : m_data(0)
    , m_size(0)
    , m_capFlags(0x80000000u) {
}

// FUNCTION: SpinTires.exe 0x00662090 ??0Head3C@exe_t@@QAE@XZ size=23
Head3C::Head3C()
    : m_data(0)
    , m_size(0)
    , m_capFlags(0x80000000u) {
}

// FUNCTION: SpinTires.exe 0x00662140 ??0Head3D@exe_t@@QAE@XZ size=23
Head3D::Head3D()
    : m_data(0)
    , m_size(0)
    , m_capFlags(0x80000000u) {
}

// FUNCTION: SpinTires.exe 0x00662660 ??0Head3E@exe_t@@QAE@XZ size=23
Head3E::Head3E()
    : m_data(0)
    , m_size(0)
    , m_capFlags(0x80000000u) {
}

// FUNCTION: SpinTires.exe 0x006626d0 ??0Head3F@exe_t@@QAE@XZ size=23
Head3F::Head3F()
    : m_data(0)
    , m_size(0)
    , m_capFlags(0x80000000u) {
}

// FUNCTION: SpinTires.exe 0x00662780 ??0Head3G@exe_t@@QAE@XZ size=23
Head3G::Head3G()
    : m_data(0)
    , m_size(0)
    , m_capFlags(0x80000000u) {
}

// FUNCTION: SpinTires.exe 0x0066e180 ??0Head3H@exe_t@@QAE@XZ size=23
Head3H::Head3H()
    : m_data(0)
    , m_size(0)
    , m_capFlags(0x80000000u) {
}

// ---------------------------------------------------------------------------
// { begin, count } pairs.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x006626f0 ??0RangeA@exe_t@@QAE@I@Z size=18
RangeA::RangeA(u32 begin)
    : m_begin(begin)
    , m_count(1) {
}

// FUNCTION: SpinTires.exe 0x00662710 ??0RangeB@exe_t@@QAE@I@Z size=18
RangeB::RangeB(u32 begin)
    : m_begin(begin)
    , m_count(1) {
}

// FUNCTION: SpinTires.exe 0x00662740 ??0RangeC@exe_t@@QAE@I@Z size=18
RangeC::RangeC(u32 begin)
    : m_begin(begin)
    , m_count(1) {
}

// ---------------------------------------------------------------------------
// Owner-pointer records.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00663000 ??0Node40@exe_t@@QAE@I@Z size=18
Node40::Node40(u32 owner)
    : m_owner(owner)
    , m_x40(-1) {
}

// FUNCTION: SpinTires.exe 0x00662b30 ??0Node200@exe_t@@QAE@H@Z size=15
Node200::Node200(int)
    : m_x200(0) {
}

// FUNCTION: SpinTires.exe 0x00662b40 ??0Node200B@exe_t@@QAE@H@Z size=15
Node200B::Node200B(int)
    : m_x200(0) {
}

// FUNCTION: SpinTires.exe 0x00662b50 ??0Node80@exe_t@@QAE@H@Z size=15
Node80::Node80(int)
    : m_x80(0) {
}

// FUNCTION: SpinTires.exe 0x00662b60 ??0Node150@exe_t@@QAE@I@Z size=21
Node150::Node150(u32 owner)
    : m_owner(owner)
    , m_x150(0) {
}

// ---------------------------------------------------------------------------
// { head, tag, value } record.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x006760f0 ??0Record16@exe_t@@QAE@GI@Z size=41
Record16::Record16(u16 tag, u32 value)
    : m_data(0)
    , m_size(0)
    , m_capFlags(0x80000000u)
    , m_tag(tag)
    , m_value(value) {
}

// ---------------------------------------------------------------------------
// Index / count arithmetic.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00662640 ?IndexOf@Index32@exe_t@@QBEHPBI@Z size=12
int Index32::IndexOf(const u32* elem) const {
    return ((int)elem - (int)m_base) >> 5;
}

// FUNCTION: SpinTires.exe 0x00662b10 ?Count@Count48@exe_t@@QBEHPBX@Z size=26
int Count48::Count(const void* end) const {
    return ((int)end - (int)this) / 48;
}

// FUNCTION: SpinTires.exe 0x00660a70 ?At@Table48A@exe_t@@QAEPAUElem48@2@HH@Z size=15
Elem48* Table48A::At(int i, int) {
    return &m_elems[i];
}

// FUNCTION: SpinTires.exe 0x00662650 ?At@Table48B@exe_t@@QAEPAUElem48@2@H@Z size=15
Elem48* Table48B::At(int i) {
    return &m_elems[i];
}

// FUNCTION: SpinTires.exe 0x00663040 ?EqualAt@Table48C@exe_t@@QBEHHI@Z size=28
int Table48C::EqualAt(int i, u32 v) const {
    return m_elems[i].m_x28 == v;
}

// ---------------------------------------------------------------------------
// 16-bit element storage.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00665a60 ?EqualAt@U16Store@exe_t@@QBEHGG@Z size=30
int U16Store::EqualAt(u16 index, u16 v) const {
    return m_data[index].m_x1e == v;
}

// FUNCTION: SpinTires.exe 0x00662930 ?Erase@U16Store@exe_t@@QAEXH@Z size=27
void U16Store::Erase(int index) {
    --m_count;
    if (m_count == index)
        return;
    u16* data = (u16*)m_data;
    data[index] = data[m_count];
}

// ---------------------------------------------------------------------------
// Word at +0x318.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00660230 ?IsZero@Field318@exe_t@@QBEHXZ size=12
int Field318::IsZero() const {
    return m_x318 == 0;
}

// ---------------------------------------------------------------------------
// Two-pointer constructors.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00660270 ??0PairInit32@exe_t@@QAE@PBI0@Z size=22
PairInit32::PairInit32(const u32* a, const u32* b)
    : m_x0(*a)
    , m_x4(*b) {
}

// FUNCTION: SpinTires.exe 0x006602a0 ??0PairInit16@exe_t@@QAE@PBIPBG@Z size=24
PairInit16::PairInit16(const u32* a, const u16* b)
    : m_x0(*a)
    , m_x4(*b) {
}

// ---------------------------------------------------------------------------
// Byte buffer with count at +0x80.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00661520 ?Push@ByteQueue@exe_t@@QAEXD@Z size=39
void ByteQueue::Push(char c) {
    if (m_count < 0x80) {
        m_buf[m_count] = c;
        ++m_count;
        return;
    }
    ++m_count;
}

// FUNCTION: SpinTires.exe 0x00661550 ?Pop@ByteQueue@exe_t@@QAEDD@Z size=35
char ByteQueue::Pop(char def) {
    int n = m_count;
    --m_count;
    if (n <= 0x80)
        return m_buf[m_count];
    return def;
}

// FUNCTION: SpinTires.exe 0x006602c0 ?Room@Counter80@exe_t@@QBEHH@Z size=23
int Counter80::Room(int n) const {
    return m_count + n < 0x40;
}

// ---------------------------------------------------------------------------
// Tag readers.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00660310 ?GetTag16@exe_t@@YGXPBUTag16At34@1@PAG@Z size=18
void __stdcall GetTag16(const Tag16At34* src, u16* out) {
    *out = src->m_tag;
}

// FUNCTION: SpinTires.exe 0x006603a0 ?GetTag32@exe_t@@YGXPBUTag32At34@1@PAI@Z size=16
void __stdcall GetTag32(const Tag32At34* src, u32* out) {
    *out = src->m_tag;
}

// ---------------------------------------------------------------------------
// Two-bit field extraction.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x006614f0 ?Extract2@exe_t@@YAHE@Z size=15
int Extract2(u8 shift) {
    return (0x484C4840 >> shift) & 3;
}

// ---------------------------------------------------------------------------
// 16-bit array store.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00661a80 ?SetAt@U16Arr@exe_t@@QAEXHG@Z size=17
void U16Arr::SetAt(int i, u16 v) {
    m_arr[i] = v;
}

// ---------------------------------------------------------------------------
// Bitwise OR into the float word at +0x0C.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00661ad0 ?OrBits@FloatField@exe_t@@QAEXG@Z size=16
void FloatField::OrBits(u16 bits) {
    m_bits = bits | 0x3F000000u;
}

// ---------------------------------------------------------------------------
// Handle resolution.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00661eb0 ?Resolve@HandleTable@exe_t@@QBEPAEPAI@Z size=32
u8* HandleTable::Resolve(u32* handle) const {
    u32 v = *handle;
    return m_slots[(v >> 31) + 16].m_base + (v & 0x7FFFFFFFu) * 8;
}

// ---------------------------------------------------------------------------
// Record initialisation.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00661f10 ?Init@RecordInit@exe_t@@QAEXII@Z size=26
void RecordInit::Init(u32 a, u32 b) {
    m_x8 = a;
    m_f4 = *(float*)0x00becfa0;
    m_xC = b;
}

// ---------------------------------------------------------------------------
// Float array read.
// ---------------------------------------------------------------------------

// Residue: target `mov eax, [esp+0x4]` vs base `mov ecx, [esp+0x4]` (register/schedule).
// FUNCTION: SpinTires.exe 0x00662000 ?Get@FloatArr@exe_t@@QBEXAAMH@Z size=16
void FloatArr::Get(float& out, int i) const {
    out = m_arr[i];
}

// ---------------------------------------------------------------------------
// 32-byte pool accessor with an ignored second argument.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00665770 ?At2@Pool32@exe_t@@QBEPAEGH@Z size=13
u8* Pool32::At2(u16 index, int) const {
    return m_base + (index << 5);
}

// ---------------------------------------------------------------------------
// 4-float records.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00661fb0 ?Set@Vec4@exe_t@@QAEXPBM0@Z size=32
void Vec4::Set(const float* a, const float* b) {
    m_x0 = a[0];
    m_x4 = a[1];
    m_x8 = a[2];
    m_xC = b[0];
}

// FUNCTION: SpinTires.exe 0x00661fd0 ?SetNeg@Vec4@exe_t@@QAEXPBM@Z size=35
void Vec4::SetNeg(const float* a) {
    m_x0 = -a[0];
    m_x4 = -a[1];
    m_x8 = -a[2];
    m_xC = a[3];
}

// FUNCTION: SpinTires.exe 0x00662010 ?SetInverse@Vec4@exe_t@@QAEXPBM@Z size=50
void Vec4::SetInverse(const float* a) {
    m_x0 = 1.0f / a[0];
    m_x4 = 1.0f / a[1];
    m_x8 = 1.0f / a[2];
    m_xC = 1.0f / a[3];
    m_xC = *(float*)0x00becfa0;
}

// ---------------------------------------------------------------------------
// Transform record copies.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00661a00 ?CopyTo@Transform@exe_t@@QBEXPAU12@@Z size=52
void Transform::CopyTo(Transform* dst) const {
    dst->m_f10 = m_f10;
    dst->m_f14 = m_f14;
    dst->m_f18 = m_f18;
    dst->m_f1C = 0.0f;
    dst->m_x0 = m_x0;
    dst->m_x4 = m_x4;
    dst->m_x8 = m_x8;
    dst->m_xC = m_xC;
}



// FUNCTION: SpinTires.exe 0x00661a40 ?CopyFrom@FloatRec@exe_t@@QAEXPBU12@@Z size=41
void FloatRec::CopyFrom(const FloatRec* src) {
    m_f0 = src->m_f0;
    m_f4 = src->m_f4;
    m_f8 = src->m_f8;
    m_f10 = src->m_f10;
    m_f14 = src->m_f14;
    m_f18 = src->m_f18;
}

// ---------------------------------------------------------------------------
// Free-list walk over 32-byte elements.
// ---------------------------------------------------------------------------

// Residue: target `push edi` vs base `nop` (register/schedule).
// FUNCTION: SpinTires.exe 0x006659e0 ?Next@Chain32@exe_t@@QBEGGH@Z size=55
u16 Chain32::Next(u16 v, int n) const {
    while (n--) {
        u16 next = m_elems[v].m_next;
        if (next == 0)
            break;
        v = next;
    }
    return v;
}

// ---------------------------------------------------------------------------
// 8-byte element stacks.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0066e1e0 ?Push@Stack8A@exe_t@@QAEPAUElem8@2@XZ size=19
Elem8* Stack8A::Push() {
    int i = m_count;
    m_count = i + 1;
    return &m_arr[i];
}

// FUNCTION: SpinTires.exe 0x0066e200 ?Pop@Stack8A@exe_t@@QAEPAUElem8@2@XZ size=16
Elem8* Stack8A::Pop() {
    return &m_arr[--m_count];
}

// FUNCTION: SpinTires.exe 0x0066e210 ?Push@Stack8B@exe_t@@QAEPAUElem8@2@XZ size=19
Elem8* Stack8B::Push() {
    int i = m_count;
    m_count = i + 1;
    return &m_arr[i];
}

// FUNCTION: SpinTires.exe 0x0066e230 ?Pop@Stack8B@exe_t@@QAEPAUElem8@2@XZ size=16
Elem8* Stack8B::Pop() {
    return &m_arr[--m_count];
}

// FUNCTION: SpinTires.exe 0x0066e260 ?Pop@Stack2@exe_t@@QAEPAGXZ size=16
u16* Stack2::Pop() {
    return &m_arr[--m_count];
}

// ---------------------------------------------------------------------------
// Array of 0x40-byte records.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00676990 ?InitBigArray@exe_t@@YAXPAUBig64@1@H@Z size=46
void InitBigArray(Big64* p, int count) {
    if (count <= 0)
        return;
    do {
        if (p) {
            p->m_x0 = 0;
            p->m_x4 = 0;
            p->m_x8 = 0x80000000u;
        }
        ++p;
    } while (--count);
}

// ---------------------------------------------------------------------------
// Element-wise fills and copies.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00660050 ?Fill4@exe_t@@YAXPAHHPBH@Z size=33
void Fill4(int* dst, int count, const int* value) {
    for (int i = 0; i < count; ++i)
        dst[i] = *value;
}

// FUNCTION: SpinTires.exe 0x00660080 ?Copy4@exe_t@@YAXPAHHPBH@Z size=34
void Copy4(int* dst, int count, const int* src) {
    for (int i = 0; i < count; ++i)
        dst[i] = src[i];
}

// FUNCTION: SpinTires.exe 0x006600c0 ?Copy2@exe_t@@YAXPAGHPBG@Z size=36
void Copy2(u16* dst, int count, const u16* src) {
    for (int i = 0; i < count; ++i)
        dst[i] = src[i];
}

// Residue: target `mov eax, [esp+0x4]` vs base `mov edx, [esp+0xc]` (register/schedule).
// FUNCTION: SpinTires.exe 0x00662a00 ?CopyPairs@exe_t@@YAXPAIHPBI@Z size=41
void CopyPairs(u32* dst, int count, const u32* src) {
    if (count <= 0)
        return;
    u32* d = dst;
    const u32* s = src;
    do {
        if (d) {
            d[0] = s[0];
            d[1] = s[1];
        }
        d += 2;
    } while (--count);
}

// ---------------------------------------------------------------------------
// Field-by-field record copies.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00660180 ??4Copy38A@exe_t@@QAEAAU01@ABU01@@Z size=73
Copy38A& Copy38A::operator=(const Copy38A& o) {
    m_x0 = o.m_x0;
    m_x10 = o.m_x10;
    m_x14 = o.m_x14;
    m_x18 = o.m_x18;
    m_x1C = o.m_x1C;
    m_x20 = o.m_x20;
    m_x24 = o.m_x24;
    m_x28 = o.m_x28;
    m_x2C = o.m_x2C;
    m_x30 = o.m_x30;
    m_x34 = o.m_x34;
    return *this;
}

// FUNCTION: SpinTires.exe 0x006601d0 ??4Copy36B@exe_t@@QAEAAU01@ABU01@@Z size=75
Copy36B& Copy36B::operator=(const Copy36B& o) {
    m_x0 = o.m_x0;
    m_x10 = o.m_x10;
    m_x14 = o.m_x14;
    m_x18 = o.m_x18;
    m_x1C = o.m_x1C;
    m_x20 = o.m_x20;
    m_x24 = o.m_x24;
    m_x28 = o.m_x28;
    m_x2C = o.m_x2C;
    m_x30 = o.m_x30;
    m_x34 = o.m_x34;
    return *this;
}

// ---------------------------------------------------------------------------
// Cache-one-element shapes.
// ---------------------------------------------------------------------------

// Residue: target `mov edx, [edx]` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x00665ff0 ?Update@CacheOut@exe_t@@QAEXXZ size=63
void CacheOut::Update() {
    CacheOwner* owner = (CacheOwner*)m_owner;
    Elem32Def* e = owner->m_elems;
    e += m_index;
    m_cur = e;
    m_f20 = e->m_f10;
    m_f24 = e->m_f14;
    m_f28 = e->m_f18;
    m_f2C = 0.0f;
    m_x10 = e->m_x0;
    m_x14 = e->m_x4;
    m_x18 = e->m_x8;
    m_x1C = e->m_xC;
}

// Residue: target `mov eax, [esp+0x4]` vs base `mov edx, [esp+0x4]` (register/schedule).
// FUNCTION: SpinTires.exe 0x00666090 ?Update@Cache48@exe_t@@QAEXPAUCacheOut@2@H@Z size=87
void Cache48::Update(CacheOut* out, int) {
    out->m_owner = (void*)this;
    out->m_index32 = m_index;
    Elem48* e = &m_elems[m_index];
    out->m_cur = e;
    out->m_x10 = e->m_x0;
    out->m_x14 = e->m_x4;
    out->m_x18 = e->m_x8;
    out->m_x1C = e->m_xC;
    out->m_w20 = e->m_w10;
    out->m_w24 = e->m_w14;
    out->m_w28 = e->m_w18;
    out->m_w2C = e->m_w1C;
}

// Residue: target `mov eax, [esp+0x8]` vs base `mov edx, [esp+0x8]` (register/schedule).
// FUNCTION: SpinTires.exe 0x006688f0 ?Fill@CacheOwner@exe_t@@QBEPAUCacheOut@2@GPAU32@H@Z size=77
CacheOut* CacheOwner::Fill(u16 index, CacheOut* out, int) const {
    out->m_index = index;
    out->m_owner = (void*)this;
    Elem32Def* e = m_elems + index;
    out->m_cur = e;
    out->m_f20 = e->m_f10;
    out->m_f24 = e->m_f14;
    out->m_f28 = e->m_f18;
    out->m_f2C = 0.0f;
    out->m_x10 = e->m_x0;
    out->m_x14 = e->m_x4;
    out->m_x18 = e->m_x8;
    out->m_x1C = e->m_xC;
    return out;
}

// Residue: target `mov eax, [esp+0x4]` vs base `mov edx, [esp+0x4]` (register/schedule).
// FUNCTION: SpinTires.exe 0x0066e270 ?Fill@Cache18@exe_t@@QBEPAUCacheOut@2@PAU32@H@Z size=77
CacheOut* Cache18::Fill(CacheOut* out, int) const {
    out->m_owner = (void*)this;
    out->m_index = m_index;
    Elem32Def* e = m_elems + m_index;
    out->m_cur = e;
    out->m_f20 = e->m_f10;
    out->m_f24 = e->m_f14;
    out->m_f28 = e->m_f18;
    out->m_f2C = 0.0f;
    out->m_x10 = e->m_x0;
    out->m_x14 = e->m_x4;
    out->m_x18 = e->m_x8;
    out->m_x1C = e->m_xC;
    return out;
}

// ---------------------------------------------------------------------------
// One more one-argument constructor.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00665980 ??0Ctor1G@exe_t@@QAE@I@Z size=11
Ctor1G::Ctor1G(u32 v)
    : m_x0(v) {
}

// ---------------------------------------------------------------------------
// Free-list pool initialisation.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x006620c0 ?Init@SlotPool@exe_t@@QAEXXZ size=56
void SlotPool::Init() {
    for (int i = 1; i < 15; ++i)
        m_slots[i].m_next = i + 1;
    m_x300 = 1;
    m_slots[15].m_next = 0;
    m_x318 = 0;
    m_x310 = 0;
    m_x314 = 0;
}

// ---------------------------------------------------------------------------
// 12-word record copy.
// ---------------------------------------------------------------------------

// Residue: target `add ecx, 0x20` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x00662b80 ??4Words12@exe_t@@QAEAAU01@ABU01@@Z size=81
Words12& Words12::operator=(const Words12& o) {
    m_w[0] = o.m_w[0];
    m_w[1] = o.m_w[1];
    m_w[2] = o.m_w[2];
    m_w[3] = o.m_w[3];
    m_w[4] = o.m_w[4];
    m_w[5] = o.m_w[5];
    m_w[6] = o.m_w[6];
    m_w[7] = o.m_w[7];
    m_w[8] = o.m_w[8];
    m_w[9] = o.m_w[9];
    m_w[10] = o.m_w[10];
    m_w[11] = o.m_w[11];
    return *this;
}

// ---------------------------------------------------------------------------
// Float predicates.
// ---------------------------------------------------------------------------

// Target compares zero against the pointee (`fldz; fcomp [p]`, `test ah,0x41;
// jne`), i.e. the literal is the left operand and the test is strict `>`.
// FUNCTION: SpinTires.exe 0x00661d80 ?IsPositive@exe_t@@YAHPBM@Z size=24
int IsPositive(const float* p) {
    return *p < 0.0f;
}

// Residue (register/schedule): target `fcomp st, dword ptr [0xbeceac]` vs base
// `fld st, dword ptr [0xbeceac]; fcompp` - same comparison, one fewer x87 load
// in the target.
// FUNCTION: SpinTires.exe 0x00661da0 ?LessEps@exe_t@@YAHPBM0@Z size=42
int LessEps(const float* a, const float* b) {
    float d = *a - *b;
    return *(float*)0x00beceac > d;
}

// FUNCTION: SpinTires.exe 0x00661dd0 ?LessEqual@exe_t@@YAHPBM0@Z size=30
int LessEqual(const float* a, const float* b) {
    return *a <= *b;
}

// Residue (register/schedule): same as LessEps - target folds the epsilon into
// `fcomp`, base loads it first and uses `fcompp`.
// FUNCTION: SpinTires.exe 0x006653b0 ?LessEpsStdcall@exe_t@@YGHPBM0@Z size=46
int __stdcall LessEpsStdcall(const float* a, const float* b) {
    float d = *a - *b;
    return *(float*)0x00beceac > d;
}

// ---------------------------------------------------------------------------
// Element cache with a mirrored-global fallback.
// ---------------------------------------------------------------------------

// Residue: target `mov edx, [0xbed144]` vs base `fld st, dword ptr [eax]` (FP/frame/EH).
// FUNCTION: SpinTires.exe 0x0066c5b0 ?Get@Node18@exe_t@@QBEXPAUCacheOut2@2@@Z size=142
void Node18::Get(CacheOut2* out) const {
    if (m_index) {
        Elem32Def* e = m_elems + m_index;
        out->m_u10.f = e->m_f10;
        out->m_u14.f = e->m_f14;
        out->m_u18.f = e->m_f18;
        out->m_u1C.f = 0.0f;
        out->m_u0.w = e->m_x0;
        out->m_u4.w = e->m_x4;
        out->m_u8.w = e->m_x8;
        out->m_uC.w = e->m_xC;
        return;
    }
    WordFloat* d = &out->m_u0;
    const u32* src = (const u32*)0x00bed140;
    for (int i = 0; i < 4; ++i)
        d[i].w = src[i];
    for (int i = 0; i < 4; ++i)
        d[4 + i].f = -d[i].f;
}

// The target reads its arguments as [ebp+8]=t, [ebp+0xc]=v, [ebp+0x10]=m and
// [ebp+0x14]=out, so the parameter order is (t, v, m, out).
// FUNCTION: SpinTires.exe 0x006653e0 ?MulAdd2@exe_t@@YAXPBM0PBHPAM@Z size=239
void MulAdd2(const float* t, const float* v, const int* m, float* out) {
    __declspec(align(16)) float f0[4];
    __declspec(align(16)) float f1[4];
    int mi0[4], mi1[4];
    for (int i = 0; i < 4; ++i) mi0[i] = m[i];
    for (int i = 0; i < 4; ++i) mi1[i] = m[4 + i];
    for (int i = 0; i < 4; ++i) f0[i] = (float)mi0[i];
    for (int i = 0; i < 4; ++i) f1[i] = (float)mi1[i];
    out[0] = v[0] * f0[0] + t[0];
    out[1] = v[1] * f0[1] + t[1];
    out[2] = v[2] * f0[2] + t[2];
    out[3] = v[3] * f0[3] + t[3];
    out[4] = v[0] * f1[0] + t[0];
    out[5] = v[1] * f1[1] + t[1];
    out[6] = v[2] * f1[2] + t[2];
    out[7] = v[3] * f1[3] + t[3];
}

// ---------------------------------------------------------------------------
// Indirect evaluation family: index from the table's Elem32Def at +0x30,
// argument word from the context's base array at index*8, second argument
// from ctx->m_arg, dispatch through ctx->m_desc->m_table->m_eval.
// ---------------------------------------------------------------------------

static inline float EvalCall(CallCtx* ctx, const CallTable* t) {
    u16 idx = t->m_elem->m_x1e;
    u8* p = ctx->m_base;
    p += idx * 8;
    u32 a = *(u32*)p;
    return ctx->m_desc->m_table->m_eval(a, ctx->m_arg);
}

// FUNCTION: SpinTires.exe 0x00661f30 ?Eval@CallCtx@exe_t@@QAEXPBUCallTable@2@@Z size=45
void CallCtx::Eval(const CallTable* t) {
    m_f4 = EvalCall(this, t);
}

// FUNCTION: SpinTires.exe 0x006661a0 ?Eval@CallOut@exe_t@@QAEXPBUCallTable@2@@Z size=60
void CallOut::Eval(const CallTable* t) {
    CallCtx* ctx = m_ctx;
    float r = EvalCall(ctx, t);
    ctx->m_f4 = r;
    m_f1c = r;
}

// FUNCTION: SpinTires.exe 0x00663f40 ?EvalOut@CallCtx@exe_t@@QAEXPBUCallTable@2@PAUOutAtC@2@@Z size=60
void CallCtx::EvalOut(const CallTable* t, OutAtC* out) {
    float r = EvalCall(this, t);
    m_f4 = r;
    out->m_fc = r;
}

// FUNCTION: SpinTires.exe 0x00664020 ?EvalOut2@CallCtx2@exe_t@@QAEXPBUCallTable@2@PAUOutAtC@2@@Z size=60
void CallCtx2::EvalOut2(const CallTable* t, OutAtC* out) {
    float r = EvalCall(this, t);
    m_f4 = r;
    out->m_fc = r;
}

// FUNCTION: SpinTires.exe 0x006688b0 ?Eval2@CallOut2@exe_t@@QAEXPBUCallTable@2@@Z size=60
void CallOut2::Eval2(const CallTable* t) {
    CallCtx* ctx = m_ctx;
    float r = EvalCall(ctx, t);
    ctx->m_f4 = r;
    m_f1c = r;
}

static inline float EvalCallArg(CallCtx* ctx, const CallTable* t, u32 arg) {
    u16 idx = t->m_elem->m_x1e;
    u8* p = ctx->m_base;
    p += idx * 8;
    u32 a = *(u32*)p;
    return ctx->m_desc->m_table->m_eval(a, arg);
}

static inline void EvalCallOutBody(CallOut* out, const CallTable* t) {
    CallCtx* ctx = out->m_ctx;
    u32 arg = ctx->m_arg;
    float r = EvalCallArg(ctx, t, arg);
    ctx->m_f4 = r;
    out->m_f1c = r;
}

// FUNCTION: SpinTires.exe 0x00666da0 ?EvalCallOut@exe_t@@YGXPAUCallOut@1@PBUCallTable@1@@Z size=62
void __stdcall EvalCallOut(CallOut* out, const CallTable* t) {
    EvalCallOutBody(out, t);
}

// FUNCTION: SpinTires.exe 0x0066ae40 ?EvalCallOut2@exe_t@@YGXPAUCallOut2@1@PBUCallTable@1@@Z size=62
void __stdcall EvalCallOut2(CallOut2* out, const CallTable* t) {
    EvalCallOutBody(out, t);
}

// FUNCTION: SpinTires.exe 0x0066ebc0 ?EvalCallOut4@exe_t@@YAXIIPAUCallOut@1@PBUCallTable@1@@Z size=60
void __cdecl EvalCallOut4(unsigned, unsigned, CallOut* out, const CallTable* t) {
    EvalCallOutBody(out, t);
}

// FUNCTION: SpinTires.exe 0x00674880 ?EvalCallOut4_2@exe_t@@YAXIIPAUCallOut2@1@PBUCallTable@1@@Z size=60
void __cdecl EvalCallOut4_2(unsigned, unsigned, CallOut2* out, const CallTable* t) {
    EvalCallOutBody(out, t);
}

// ---------------------------------------------------------------------------
// Growable-vector push family sharing the process allocator at 0x00c9d034
// and its growth routine FUN_00597460.
// ---------------------------------------------------------------------------

extern "C" u32 g_ExeT_Alloc[];  // SpinTires.exe 0x00c9d034
extern "C" void __cdecl FUN_00597460(void* alloc, void* vec, unsigned elemSize);

struct GVecBase {
    u32 m_data;      // +0x00
    u32 m_size;      // +0x04
    u32 m_capFlags;  // +0x08
};
DECOMP_SIZE_ASSERT(GVecBase, 0x0C);
DECOMP_OFFSET_ASSERT(GVecBase, m_capFlags, 0x08);

template <u32 ElemSize>
static inline void GVecGrow(GVecBase* v, void* alloc) {
    if (v->m_size == (v->m_capFlags & 0x3FFFFFFFu))
        FUN_00597460(alloc, v, ElemSize);
}

template <u32 ElemSize, bool Zero, u32 Tag>
struct RoomWithAlloc : GVecBase {
    u32* Room(u32* alloc) {
        GVecGrow<ElemSize>(this, alloc);
        u32* dst = (u32*)((u8*)m_data + m_size * ElemSize);
        if (Zero && dst) {
            dst[0] = 0;
            dst[1] = 0;
        }
        return (u32*)((u8*)m_data + m_size++ * ElemSize);
    }
};

template <u32 ElemSize, bool Zero, u32 Tag>
struct RoomDefault : GVecBase {
    u32* Room() {
        GVecGrow<ElemSize>(this, g_ExeT_Alloc);
        u32* dst = (u32*)((u8*)m_data + m_size * ElemSize);
        if (Zero && dst) {
            dst[0] = 0;
            dst[1] = 0;
        }
        return (u32*)((u8*)m_data + m_size++ * ElemSize);
    }
};

template <u32 ElemSize, bool Pair, u32 Tag>
struct PushWithAlloc : GVecBase {
    void Push(u32* alloc, const u32* src) {
        GVecGrow<ElemSize>(this, alloc);
        u32* dst = (u32*)((u8*)m_data + m_size * ElemSize);
        if (Pair) {
            if (dst) {
                dst[0] = src[0];
                dst[1] = src[1];
            }
        } else {
            u32* slot = dst;
            u32* const* slotView = &slot;
            **slotView = *src;
        }
        ++m_size;
    }
};

template <u32 ElemSize, u32 Tag>
struct PushDefault : GVecBase {
    void Push(const u32* src) {
        GVecGrow<ElemSize>(this, g_ExeT_Alloc);
        u32* slot = (u32*)((u8*)m_data + m_size * ElemSize);
        u32* const* slotView = &slot;
        **slotView = *src;
        ++m_size;
    }
};

// FUNCTION: SpinTires.exe 0x00662250 ?Room@?$RoomWithAlloc@$07$00$00@exe_t@@QAEPAIPAI@Z size=73
// RELOC: 0x19 REL32 _FUN_00597460
template struct RoomWithAlloc<8, true, 1>;
// FUNCTION: SpinTires.exe 0x006622e0 ?Room@?$RoomWithAlloc@$07$0A@$01@exe_t@@QAEPAIPAI@Z size=48
// RELOC: 0x19 REL32 _FUN_00597460
template struct RoomWithAlloc<8, false, 2>;
// FUNCTION: SpinTires.exe 0x00662320 ?Push@?$PushWithAlloc@$03$0A@$02@exe_t@@QAEXPAIPBI@Z size=55
// RELOC: 0x19 REL32 _FUN_00597460
template struct PushWithAlloc<4, false, 3>;
// FUNCTION: SpinTires.exe 0x00662890 ?Push@?$PushWithAlloc@$03$0A@$03@exe_t@@QAEXPAIPBI@Z size=55
// RELOC: 0x19 REL32 _FUN_00597460
template struct PushWithAlloc<4, false, 4>;
// FUNCTION: SpinTires.exe 0x00665580 ?Room@?$RoomDefault@$07$00$04@exe_t@@QAEPAIXZ size=71
// RELOC: 0x14 DIR32 _g_ExeT_Alloc
// RELOC: 0x19 REL32 _FUN_00597460
template struct RoomDefault<8, true, 5>;
// FUNCTION: SpinTires.exe 0x00665680 ?Room@?$RoomDefault@$07$0A@$05@exe_t@@QAEPAIXZ size=46
// RELOC: 0x14 DIR32 _g_ExeT_Alloc
// RELOC: 0x19 REL32 _FUN_00597460
template struct RoomDefault<8, false, 6>;
// FUNCTION: SpinTires.exe 0x006656b0 ?Push@?$PushDefault@$03$06@exe_t@@QAEXPBI@Z size=55
// RELOC: 0x14 DIR32 _g_ExeT_Alloc
// RELOC: 0x19 REL32 _FUN_00597460
template struct PushDefault<4, 7>;
// FUNCTION: SpinTires.exe 0x00665780 ?Push@?$PushWithAlloc@$07$00$07@exe_t@@QAEXPAIPBI@Z size=65
// RELOC: 0x19 REL32 _FUN_00597460
template struct PushWithAlloc<8, true, 8>;
// FUNCTION: SpinTires.exe 0x006658f0 ?Push@?$PushDefault@$03$08@exe_t@@QAEXPBI@Z size=55
// RELOC: 0x14 DIR32 _g_ExeT_Alloc
// RELOC: 0x19 REL32 _FUN_00597460
template struct PushDefault<4, 9>;

// FUNCTION: SpinTires.exe 0x0066c640 ?Push8@GrowHead@exe_t@@QAEXPBI@Z size=65
// RELOC: 0x14 DIR32 _g_ExeT_Alloc
// RELOC: 0x19 REL32 _FUN_00597460
void GrowHead::Push8(const u32* src) {
    if (m_size == (m_capFlags & 0x3fffffffu))
        FUN_00597460(g_ExeT_Alloc, this, 8);
    u32* dst = (u32*)((u8*)m_data + m_size * 8);
    if (dst) {
        dst[0] = src[0];
        dst[1] = src[1];
    }
    ++m_size;
}

// ---------------------------------------------------------------------------
// Capacity reservation family: doubling the masked capacity until it covers
// the requested element count, then calling FUN_005973d0 to grow the buffer.
// ---------------------------------------------------------------------------

extern "C" u32 g_ExeT_Alloc[];  // SpinTires.exe 0x00c9d034
extern "C" int __cdecl FUN_005973d0(void* alloc, void* vec, u32 newCap, u32 elemSize);

struct ReserveBase {
    u32 m_data;      // +0x00
    u32 m_size;      // +0x04
    u32 m_capFlags;  // +0x08
};
DECOMP_SIZE_ASSERT(ReserveBase, 0x0C);
DECOMP_OFFSET_ASSERT(ReserveBase, m_capFlags, 0x08);

template <u32 ElemSize, u32 Tag>
struct ReserveAlloc : ReserveBase {
    int Ensure(u32* alloc, u32 need);
};

template <u32 ElemSize, u32 Tag>
int ReserveAlloc<ElemSize, Tag>::Ensure(u32* alloc, u32 need) {
    int cap = (int)(m_capFlags & 0x3FFFFFFFu);
    if (cap >= (int)need)
        return 0;
    int newCap = cap + cap;
    if ((int)need < newCap) {
        // doubling already covers the request
    } else {
        newCap = (int)need;
    }
    return FUN_005973d0(alloc, this, (u32)newCap, ElemSize);
}

template <u32 ElemSize, u32 Tag>
struct ReserveGlobal : ReserveBase {
    int Ensure(u32 need);
};

template <u32 ElemSize, u32 Tag>
int ReserveGlobal<ElemSize, Tag>::Ensure(u32 need) {
    int cap = (int)(m_capFlags & 0x3FFFFFFFu);
    if (cap >= (int)need)
        return 0;
    int newCap = cap + cap;
    if ((int)need < newCap) {
        // doubling already covers the request
    } else {
        newCap = (int)need;
    }
    return FUN_005973d0(g_ExeT_Alloc, this, (u32)newCap, ElemSize);
}

// FUNCTION: SpinTires.exe 0x00660000 ?Ensure@?$ReserveAlloc@$03$00@exe_t@@QAEHPAII@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
template struct ReserveAlloc<4, 1>;
// FUNCTION: SpinTires.exe 0x00662210 ?Ensure@?$ReserveAlloc@$07$01@exe_t@@QAEHPAII@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
template struct ReserveAlloc<8, 2>;
// FUNCTION: SpinTires.exe 0x006622a0 ?Ensure@?$ReserveAlloc@$07$02@exe_t@@QAEHPAII@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
template struct ReserveAlloc<8, 3>;
// FUNCTION: SpinTires.exe 0x00662ef0 ?Ensure@?$ReserveAlloc@$0EA@$03@exe_t@@QAEHPAII@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
template struct ReserveAlloc<64, 4>;
template <u32 ElemSize, u32 Tag>
struct ReserveExact : ReserveBase {
    int Ensure(u32 need);
};
template <u32 ElemSize, u32 Tag>
int ReserveExact<ElemSize, Tag>::Ensure(u32 need) {
    int cap = (int)(m_capFlags & 0x3FFFFFFFu);
    if (cap >= (int)need)
        return 0;
    return FUN_005973d0(g_ExeT_Alloc, this, need, ElemSize);
}

// FUNCTION: SpinTires.exe 0x006627f0 ?Ensure@?$ReserveExact@$0CA@$05@exe_t@@QAEHI@Z size=42
// RELOC: 0x16 DIR32 _g_ExeT_Alloc
// RELOC: 0x1b REL32 _FUN_005973d0
template struct ReserveExact<32, 6>;
// FUNCTION: SpinTires.exe 0x00665540 ?Ensure@?$ReserveGlobal@$07$06@exe_t@@QAEHI@Z size=49
// RELOC: 0x1d DIR32 _g_ExeT_Alloc
// RELOC: 0x22 REL32 _FUN_005973d0
template struct ReserveGlobal<8, 7>;
// FUNCTION: SpinTires.exe 0x00665640 ?Ensure@?$ReserveGlobal@$07$07@exe_t@@QAEHI@Z size=49
// RELOC: 0x1d DIR32 _g_ExeT_Alloc
// RELOC: 0x22 REL32 _FUN_005973d0
template struct ReserveGlobal<8, 8>;
// FUNCTION: SpinTires.exe 0x006656f0 ?Ensure@?$ReserveGlobal@$03$08@exe_t@@QAEHI@Z size=45
// RELOC: 0x21 DIR32 _g_ExeT_Alloc
// RELOC: 0x26 REL32 _FUN_005973d0
template struct ReserveGlobal<4, 9>;

// ---------------------------------------------------------------------------
// Forwarding thunk: double the pointed-to word and tail-call the 0x0066ca40
// handler with the same argument.
// ---------------------------------------------------------------------------

extern "C" void __cdecl FUN_0066ca40(u32 p);

// FUNCTION: SpinTires.exe 0x00676050 _FUN_00676050 size=16
// RELOC: 0xc REL32 _FUN_0066ca40
extern "C" void __cdecl FUN_00676050(u32 p) {
    FUN_0066ca40(p + p);
}

// ---------------------------------------------------------------------------
// 48-byte element cache fills.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00663060 ?CopyWords@Elem48Table@exe_t@@QAEXPAUIndexHolder@2@PAUOut48@2@H@Z size=85
void Elem48Table::CopyWords(IndexHolder* idx, Out48* out, int) {
    out->m_owner = (u32)this;
    u32 index = idx->m_index;
    out->m_index = index;
    Elem48Words* e = &m_elems[index];
    out->m_cur = (u32)e;
    for (int i = 0; i < 4; ++i)
        out->m_w10[i] = e->m_w0[i];
    for (int i = 0; i < 4; ++i)
        out->m_w20[i].w = e->m_w10[i];
}

// FUNCTION: SpinTires.exe 0x00666030 ?CacheFromIndex@BasePtr@exe_t@@QAEXPAGPAUOut48@2@H@Z size=81
void BasePtr::CacheFromIndex(u16* index, Out48* out, int) {
    u16 idx = *index;
    out->m_owner = (u32)this;
    out->m_index = idx;
    u8* e = m_base + idx * 32;
    out->m_cur = (u32)e;
    out->m_w20[0].f = *(float*)(e + 0x10);
    out->m_w20[1].f = *(float*)(e + 0x14);
    out->m_w20[2].f = *(float*)(e + 0x18);
    out->m_w20[3].f = 0.0f;
    for (int i = 0; i < 4; ++i)
        out->m_w10[i] = *(u32*)(e + i * 4);
}

// ---------------------------------------------------------------------------
// Global-allocator buffer release family: 15 /OPT:ICF-folded instantiations
// differing only in the element size multiplier. The allocator object sits at
// 0x00c9d034 with its __thiscall deallocation slot at +0x10.
// ---------------------------------------------------------------------------

typedef void (__thiscall* DeallocFn)(void* self, void* p, u32 bytes);
struct DeallocVt {
    u8 m_pad00[0x10];
    DeallocFn m_dealloc;  // +0x10
};
DECOMP_OFFSET_ASSERT(DeallocVt, m_dealloc, 0x10);
struct DeallocObj { DeallocVt* m_vt; };

extern "C" DeallocObj g_ExeT_AllocObj;  // SpinTires.exe 0x00c9d034

template <u32 ElemSize, u32 Tag>
struct GlobalFreeBuf {
    u32 m_data;      // +0x00
    u32 m_size;      // +0x04
    u32 m_capFlags;  // +0x08
    void Release();
};
typedef GlobalFreeBuf<1, 0> GlobalFreeBufCheck;
DECOMP_SIZE_ASSERT(GlobalFreeBufCheck, 0x0C);
DECOMP_OFFSET_ASSERT(GlobalFreeBufCheck, m_capFlags, 0x08);

template <u32 ElemSize, u32 Tag>
void GlobalFreeBuf<ElemSize, Tag>::Release() {
    u32 cap = m_capFlags;
    m_size = 0;
    if (cap & 0x80000000u) {
        // sentinel: buffer was never allocated
    } else {
        u32 bytes = (cap & 0x3FFFFFFFu) * ElemSize;
        g_ExeT_AllocObj.m_vt->m_dealloc(&g_ExeT_AllocObj, (void*)m_data, bytes);
    }
    m_data = 0;
    m_capFlags = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x00665870 ?Release@?$GlobalFreeBuf@$07$00@exe_t@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_ExeT_AllocObj
// RELOC: 0x2a DIR32 _g_ExeT_AllocObj
template struct GlobalFreeBuf<8, 1>;
// FUNCTION: SpinTires.exe 0x006658b0 ?Release@?$GlobalFreeBuf@$03$01@exe_t@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_ExeT_AllocObj
// RELOC: 0x28 DIR32 _g_ExeT_AllocObj
template struct GlobalFreeBuf<4, 2>;
// FUNCTION: SpinTires.exe 0x00665bf0 ?Release@?$GlobalFreeBuf@$03$02@exe_t@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_ExeT_AllocObj
// RELOC: 0x28 DIR32 _g_ExeT_AllocObj
template struct GlobalFreeBuf<4, 3>;
// FUNCTION: SpinTires.exe 0x0066c710 ?Release@?$GlobalFreeBuf@$07$03@exe_t@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_ExeT_AllocObj
// RELOC: 0x2a DIR32 _g_ExeT_AllocObj
template struct GlobalFreeBuf<8, 4>;
// FUNCTION: SpinTires.exe 0x0066c750 ?Release@?$GlobalFreeBuf@$03$04@exe_t@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_ExeT_AllocObj
// RELOC: 0x28 DIR32 _g_ExeT_AllocObj
template struct GlobalFreeBuf<4, 5>;
// FUNCTION: SpinTires.exe 0x0066c690 ?Release@?$GlobalFreeBuf@$0CA@$05@exe_t@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_ExeT_AllocObj
// RELOC: 0x27 DIR32 _g_ExeT_AllocObj
template struct GlobalFreeBuf<32, 6>;
// FUNCTION: SpinTires.exe 0x0066c6d0 ?Release@?$GlobalFreeBuf@$0CA@$06@exe_t@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_ExeT_AllocObj
// RELOC: 0x27 DIR32 _g_ExeT_AllocObj
template struct GlobalFreeBuf<32, 7>;
// FUNCTION: SpinTires.exe 0x0066ca00 ?Release@?$GlobalFreeBuf@$07$07@exe_t@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_ExeT_AllocObj
// RELOC: 0x2a DIR32 _g_ExeT_AllocObj
template struct GlobalFreeBuf<8, 8>;
// FUNCTION: SpinTires.exe 0x0066cfc0 ?Release@?$GlobalFreeBuf@$03$08@exe_t@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_ExeT_AllocObj
// RELOC: 0x28 DIR32 _g_ExeT_AllocObj
template struct GlobalFreeBuf<4, 9>;
// FUNCTION: SpinTires.exe 0x0066e1a0 ?Release@?$GlobalFreeBuf@$01$09@exe_t@@QAEXXZ size=59
// RELOC: 0x13 DIR32 _g_ExeT_AllocObj
// RELOC: 0x26 DIR32 _g_ExeT_AllocObj
template struct GlobalFreeBuf<2, 10>;
// FUNCTION: SpinTires.exe 0x00675c90 ?Release@?$GlobalFreeBuf@$0CA@$0L@@exe_t@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_ExeT_AllocObj
// RELOC: 0x27 DIR32 _g_ExeT_AllocObj
template struct GlobalFreeBuf<32, 11>;
// FUNCTION: SpinTires.exe 0x00675da0 ?Release@?$GlobalFreeBuf@$07$0M@@exe_t@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_ExeT_AllocObj
// RELOC: 0x2a DIR32 _g_ExeT_AllocObj
template struct GlobalFreeBuf<8, 12>;
// FUNCTION: SpinTires.exe 0x00676010 ?Release@?$GlobalFreeBuf@$01$0N@@exe_t@@QAEXXZ size=59
// RELOC: 0x13 DIR32 _g_ExeT_AllocObj
// RELOC: 0x26 DIR32 _g_ExeT_AllocObj
template struct GlobalFreeBuf<2, 13>;

// ---------------------------------------------------------------------------
// Push a pair of 32-bit words into a growable 8-byte vector and mark the
// owning record as updated. Two ICF-folded template instantiations per shape.
// ---------------------------------------------------------------------------

template <u32 Tag>
void PairPushA<Tag>::Push(const Word28Holder* a, const Word28Holder* b) {
    GrowHead* h = *(GrowHead**)m_holder;
    GVecGrow<8>((GVecBase*)h, g_ExeT_Alloc);
    u32* dst = (u32*)((u8*)h->m_data + h->m_size * 8);
    ++h->m_size;
    u32 w1 = b->m_ptr->m_w;
    u32 w0 = a->m_ptr->m_w;
    dst[0] = w0;
    dst[1] = w1;
    m_flag = 1;
}

// FUNCTION: SpinTires.exe 0x0066f120 ?Push@?$PairPushA@$00@exe_t@@QAEXPBUWord28Holder@2@0@Z size=87
// RELOC: 0x1a DIR32 _g_ExeT_Alloc
// RELOC: 0x1f REL32 _FUN_00597460
template struct PairPushA<1>;

// FUNCTION: SpinTires.exe 0x006797b0 ?Push@?$PairPushA@$01@exe_t@@QAEXPBUWord28Holder@2@0@Z size=87
// RELOC: 0x1c DIR32 _g_ExeT_Alloc
// RELOC: 0x21 REL32 _FUN_00597460
template struct PairPushA<2>;

template <u32 Tag>
void __stdcall PushPair3T(PairFlag* w, const CallTable* t) {
    PairHolder3* h3 = (PairHolder3*)w->m_holder;
    GrowHead* h = (GrowHead*)h3->m_head;
    GVecGrow<8>((GVecBase*)h, g_ExeT_Alloc);
    u32* dst = (u32*)((u8*)h->m_data + h->m_size * 8);
    ++h->m_size;
    u32 w0 = h3->m_word;
    u16 idx = t->m_elem->m_x1e;
    u32 w1 = ((u32*)(h3->m_base + idx * 8))[0];
    dst[0] = w0;
    dst[1] = w1;
    w->m_flag = 1;
}

template <u32 Tag>
void PairPushB<Tag>::Push(const Word28Table* a, const CallTable* b) {
    PairHolder2* ph = (PairHolder2*)m_holder;
    GrowHead* h = (GrowHead*)ph->m_head;
    GVecGrow<8>((GVecBase*)h, g_ExeT_Alloc);
    u32* dst = (u32*)((u8*)h->m_data + h->m_size * 8);
    ++h->m_size;
    u32 w0 = a->m_ptr->m_w;
    u16 idx = b->m_elem->m_x1e;
    u32 w1 = ((u32*)(ph->m_base + idx * 8))[0];
    dst[0] = w0;
    dst[1] = w1;
    m_flag = 1;
}

// FUNCTION: SpinTires.exe 0x0066f180 ?Push@?$PairPushB@$00@exe_t@@QAEXPBUWord28Table@2@PBUCallTable@2@@Z size=95
// RELOC: 0x1a DIR32 _g_ExeT_Alloc
// RELOC: 0x1f REL32 _FUN_00597460
template struct PairPushB<1>;

// FUNCTION: SpinTires.exe 0x00679810 ?PushPairB4@exe_t@@YAXIIPAUPairFlagW@1@PBUWord28Table@1@PBUCallTable@1@@Z size=95
// RELOC: 0x1c DIR32 _g_ExeT_Alloc
// RELOC: 0x21 REL32 _FUN_00597460
void __cdecl PushPairB4(unsigned, unsigned, PairFlagW* w, const Word28Table* a, const CallTable* b) {
    PairHolder2* ph = w->m_holder;
    GrowHead* h = (GrowHead*)ph->m_head;
    GVecGrow<8>((GVecBase*)h, g_ExeT_Alloc);
    u32* dst = (u32*)((u8*)h->m_data + h->m_size * 8);
    ++h->m_size;
    u32 w0 = a->m_ptr->m_w;
    u16 idx = b->m_elem->m_x1e;
    u32 w1 = ((u32*)(ph->m_base + idx * 8))[0];
    dst[0] = w0;
    dst[1] = w1;
    w->m_flag = 1;
}

// FUNCTION: SpinTires.exe 0x0066f1e0 ??$PushPair3T@$00@exe_t@@YGXPAUPairFlag@0@PBUCallTable@0@@Z size=90
// RELOC: 0x1d DIR32 _g_ExeT_Alloc
// RELOC: 0x22 REL32 _FUN_00597460
template void __stdcall PushPair3T<1>(PairFlag*, const CallTable*);

// FUNCTION: SpinTires.exe 0x00679870 ??$PushPair3T@$01@exe_t@@YGXPAUPairFlag@0@PBUCallTable@0@@Z size=90
// RELOC: 0x1d DIR32 _g_ExeT_Alloc
// RELOC: 0x22 REL32 _FUN_00597460
template void __stdcall PushPair3T<2>(PairFlag*, const CallTable*);

// ---------------------------------------------------------------------------
// Push one 32-bit word from an indexed 8-byte element into a growable 4-byte
// vector. The caller holds { base of 8-byte elements, growable head }.
// ---------------------------------------------------------------------------

static inline void PushWordFromBody(IndexedSrc* ctx, const CallTable* t) {
    u16 idx = t->m_elem->m_x1e;
    u32* src = (u32*)(ctx->m_base + idx * 8);
    GrowHead* h = (GrowHead*)ctx->m_head;
    GVecGrow<4>((GVecBase*)h, g_ExeT_Alloc);
    u32 data = h->m_data;
    u32 size = h->m_size;
    u32* dst = (u32*)(data + size * 4);
    u32 v = *src;
    *dst = v;
    ++h->m_size;
}

// FUNCTION: SpinTires.exe 0x0066c2c0 ?Push@IdxSrcA@exe_t@@QAEXPBUCallTable@2@@Z size=70
// RELOC: 0x26 DIR32 _g_ExeT_Alloc
// RELOC: 0x2b REL32 _FUN_00597460
void IdxSrcA::Push(const CallTable* t) {
    PushWordFromBody(this, t);
}

// FUNCTION: SpinTires.exe 0x0066ef20 ?Push@IdxSrcB@exe_t@@QAEXPBUCallTable@2@@Z size=72
// RELOC: 0x28 DIR32 _g_ExeT_Alloc
// RELOC: 0x2d REL32 _FUN_00597460
void IdxSrcB::Push(const CallTable* t) {
    PushWordFromBody(this, t);
}

// FUNCTION: SpinTires.exe 0x00671c90 ?PushWordFrom@exe_t@@YGXPAUIndexedSrc@1@PBUCallTable@1@@Z size=76
// RELOC: 0x2c DIR32 _g_ExeT_Alloc
// RELOC: 0x31 REL32 _FUN_00597460
void __stdcall PushWordFrom(IndexedSrc* ctx, const CallTable* t) {
    PushWordFromBody(ctx, t);
}

// FUNCTION: SpinTires.exe 0x0067af10 ?PushWordFrom4@exe_t@@YAXIIPAUIndexedSrc@1@PBUCallTable@1@@Z size=74
// RELOC: 0x2c DIR32 _g_ExeT_Alloc
// RELOC: 0x31 REL32 _FUN_00597460
void __cdecl PushWordFrom4(unsigned, unsigned, IndexedSrc* ctx, const CallTable* t) {
    PushWordFromBody(ctx, t);
}

// ---------------------------------------------------------------------------
// Free-list initialisation variants, two-word erase and 16-bit head push.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00662100 ?Init@SlotPoolB@exe_t@@QAEXXZ size=49
void SlotPoolB::Init() {
    SlotPoolB* self = this;
    int i = 1;
    s32* slot = &m_slots[1].m_next;
    for (;;) {
        ++i;
        *slot = i;
        slot += 0x0C;
        if (i >= 15)
            break;
    }
    self->m_x300 = 1;
    self->m_slots[15].m_next = 0;
}

// FUNCTION: SpinTires.exe 0x006621c0 ?Erase@TwoWordPool@exe_t@@QAEXI@Z size=49
void TwoWordPool::Erase(u32 index) {
    u32 n = (u32)--m_count;
    if (n == index)
        return;
    u32 base = (u32)m_base;
    u32* dst = (u32*)(base + index * 8);
    int diff = (int)(base + n * 8) - (int)dst;
    int count = 2;
    do {
        u32 w = *(u32*)((char*)dst + diff);
        *dst = w;
        ++dst;
    } while (--count);
}

// FUNCTION: SpinTires.exe 0x00662620 ?Push@Head16Pool@exe_t@@QAEXG@Z size=32
void Head16Pool::Push(u16 index) {
    u16 old = m_head;
    ((u16*)m_base)[index * 16] = old;
    m_head = index;
}

// ---------------------------------------------------------------------------
// Capacity-buffer release family: one verified template shape, five /OPT:ICF
// variants over three element sizes (4, 8, 32 bytes).  The allocator itself is
// passed as the hidden ECX `this` of an int-returning __thiscall free slot,
// so the slot pointer materialises into EDX (`mov edx,[edx+0x10]; call edx`).
// ---------------------------------------------------------------------------

template <u32 ElemSize, u32 Tag>
void BufHead<ElemSize, Tag>::Release(FreeAllocator* alloc) {
    u32 cap = m_capFlags;
    m_size = 0;
    if (!(cap & 0x80000000u)) {
        u32 bytes = (cap & 0x3FFFFFFFu) * ElemSize;
        alloc->m_vt->m_free(alloc, (void*)m_data, bytes);
    }
    m_data = 0;
    m_capFlags = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x006629c0 ?Release@?$BufHead@$07$00@exe_t@@QAEXPAUFreeAllocator@2@@Z size=60
template struct BufHead<8, 1>;
// FUNCTION: SpinTires.exe 0x00662a30 ?Release@?$BufHead@$03$01@exe_t@@QAEXPAUFreeAllocator@2@@Z size=58
template struct BufHead<4, 2>;
// FUNCTION: SpinTires.exe 0x00662eb0 ?Release@?$BufHead@$03$02@exe_t@@QAEXPAUFreeAllocator@2@@Z size=58
template struct BufHead<4, 3>;
// FUNCTION: SpinTires.exe 0x00665730 ?Release@?$BufHead@$0CA@$03@exe_t@@QAEXPAUFreeAllocator@2@@Z size=57
template struct BufHead<32, 4>;
// FUNCTION: SpinTires.exe 0x00665a80 ?Release@?$BufHead@$07$04@exe_t@@QAEXPAUFreeAllocator@2@@Z size=60
template struct BufHead<8, 5>;

// ---------------------------------------------------------------------------
// Byte-slot queue cursor pop and equality-selected indexed writes.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00663fd0 ?PopSlot@ByteSlotQueue@exe_t@@QAEXH@Z size=56
void ByteSlotQueue::PopSlot(int) {
    int n = m_count;
    u8 fallback = m_x159;
    --m_count;
    m_x158 = (n <= 0x80) ? m_buf[m_count] : fallback;
}

static inline void PopSlotBody(ByteSlotQueue* q) {
    int n = q->m_count;
    u8 fallback = q->m_x159;
    --q->m_count;
    q->m_x158 = (n <= 0x80) ? q->m_buf[q->m_count] : fallback;
}

// FUNCTION: SpinTires.exe 0x00668000 ?PopSlot@exe_t@@YAXPAUByteSlotQueue@1@@Z size=57
void __cdecl PopSlot(ByteSlotQueue* q) {
    PopSlotBody(q);
}

// FUNCTION: SpinTires.exe 0x00670ab0 ?PopSlot2@exe_t@@YAXPAUByteSlotQueue@1@@Z size=57
void __cdecl PopSlot2(ByteSlotQueue* q) {
    PopSlotBody(q);
}

// FUNCTION: SpinTires.exe 0x00665cd0 ?Set@Indexed32Base@exe_t@@QAEXGGG@Z size=47
void Indexed32Base::Set(u16 index, u16 tag, u16 value) {
    u32 base = (u32)m_base;
    u16 eq = (*(u16*)(base + (index << 5) + 0x1e) == tag) ? 1 : 0;
    *(u16*)(base + ((index << 4) + eq) * 2 + 0x1c) = value;
}

// FUNCTION: SpinTires.exe 0x00665fa0 ?Set@Indexed48@exe_t@@QAEXIII@Z size=42
void Indexed48::Set(u32 index, u32 tag, u32 value) {
    u32 eq = (*(u32*)((u8*)this + index * 48 + 0x28) == tag) ? 1 : 0;
    *(u32*)((u8*)this + index * 48 + 0x24 + eq * 4) = value;
}

// ---------------------------------------------------------------------------
// Thread-local pool dispatch via TlsGetValue(0x00cba834) -> +0x2c holder ->
// vtable slots +0x04 (acquire) and +0x08 (release).
// ---------------------------------------------------------------------------

extern "C" unsigned long g_ExeT_TlsIndex;  // SpinTires.exe 0x00cba834
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct TlsVtable;
struct TlsObj { TlsVtable* m_vt; };
struct TlsVtable {
    u8 m_pad00[4];
    void* (__thiscall TlsObj::*m_acquire)(u32 size);
    void (__thiscall TlsObj::*m_release)(void* p, u32 size);
};
DECOMP_OFFSET_ASSERT(TlsVtable, m_acquire, 0x04);
DECOMP_OFFSET_ASSERT(TlsVtable, m_release, 0x08);
struct TlsContext {
    u8 m_pad00[0x2C];
    TlsObj* m_obj;  // +0x2C
};
DECOMP_OFFSET_ASSERT(TlsContext, m_obj, 0x2C);

// 0x00661df0: acquire a block and stamp a 16-bit size at +0x04.
static inline void* TlsAcquireStamp(u32 sz) {
    TlsContext* ctx = (TlsContext*)TlsGetValue(g_ExeT_TlsIndex);
    TlsObj* obj = ctx->m_obj;
    void* p = (obj->*obj->m_vt->m_acquire)(sz);
    *(u16*)((char*)p + 4) = (u16)sz;
    return p;
}

template <u32 SIZE>
static inline void TlsReleaseSized(void* p) {
    if (p) {
        TlsContext* ctx = (TlsContext*)TlsGetValue(g_ExeT_TlsIndex);
        TlsObj* obj = ctx->m_obj;
        (obj->*obj->m_vt->m_release)(p, SIZE);
    }
}

// FUNCTION: SpinTires.exe 0x00661df0 _FUN_00661df0 size=34
// RELOC: 0x1 DIR32 _g_ExeT_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00661df0(u32 sz) {
    exe_t::TlsAcquireStamp(sz);
}

// FUNCTION: SpinTires.exe 0x00662680 _FUN_00662680 size=28
// RELOC: 0x1 DIR32 _g_ExeT_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00662680(u32 sz) {
    exe_t::TlsContext* ctx = (exe_t::TlsContext*)TlsGetValue(g_ExeT_TlsIndex);
    exe_t::TlsObj* obj = ctx->m_obj;
    (obj->*obj->m_vt->m_acquire)(sz);
}

// FUNCTION: SpinTires.exe 0x00661ee0 _FUN_00661ee0 size=36
// RELOC: 0xa DIR32 _g_ExeT_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00661ee0(void* p) {
    exe_t::TlsReleaseSized<0x20>(p);
}

// FUNCTION: SpinTires.exe 0x006626a0 _FUN_006626a0 size=36
// RELOC: 0xa DIR32 _g_ExeT_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_006626a0(void* p) {
    exe_t::TlsReleaseSized<0x14>(p);
}

// FUNCTION: SpinTires.exe 0x00662fd0 _FUN_00662fd0 size=36
// RELOC: 0xa DIR32 _g_ExeT_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00662fd0(void* p) {
    exe_t::TlsReleaseSized<0x40>(p);
}

// ---------------------------------------------------------------------------
// Coverage-pass residue notes (register/schedule, all first differing
// instructions recorded against single-TU cl.exe /O2 /fp:precise):
//   - 13 GlobalFreeBuf releases (90.5..94.3%): target stores [esi+8] before
//     [esi] after the deallocation call; single-TU MSVC stores [esi] first.
//   - 5 BufHead releases (90.0..91.0%) and 3 GVecPush word pushes
//     (85.5..86.4%): `call edx` vs `call ecx`, `test; js` vs `test; jl`, and
//     `lea dst` + delayed source load vs folded `mov [base+idx*4]`.
//   - 10 CallCtx/CallOut indirect-eval instantiations (64.5..82.0%):
//     target keeps `lea eax,[eax+edx*8]` + separate `mov eax,[eax]` and uses
//     callee-saved ebx/edi for the second call argument.
//   - 8 ReserveAlloc/ReserveGlobal instantiations (58.3..75.8%):
//     target emits `cmp eax,edx; jge` with the zero return at the tail;
//     single-TU MSVC inverts to `jl` with the zero return at the head.
//   - 0x00662100 SlotPoolB::Init (60.0%): target uses `push esi` and a
//     `jmp` over an alignment nop into the loop body.
//
// Blocked: 0x00661730 (255 B, __cdecl, aligned frame). Its body selects the
// per-component minimum with FUCOMI + FCMOVNB (`fucomi st(1),st; fcmovnb
// st(1),st`), which MSVC 9.0 SP1 never emits from C++ source (see PROJECT.md
// §5.8) - the retail exe was built with the /LTCG backend. Not claimed.

} // namespace exe_t

// === WAVE 30 TWIN HARVEST START ===
// Wave 30 systematic twin harvest.
// Shared forward declarations for harvested callees and globals.
// Shared types and helpers for the Wave 30 twin families.
namespace w30 {

extern "C" unsigned long g_TlsIdx_00CBA834;
extern "C" char g_exe_00bece58[];
extern "C" char g_exe_00c9d034[];
extern "C" char g_W_c9d02c[];
extern "C" char g_S_Allocator_c9d034[];
extern "C" unsigned long g_EM_TlsIndex;
extern "C" unsigned long g_EJ_00CBA834;
extern "C" char g_exe_r_alloc[];
extern "C" char g_AN_Allocc9d034[];
extern "C" char g_AN_Allocc9d02c[];
extern "C" char g_AM_00C9D02C[];
extern "C" char g_Alloc[];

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

struct TlsVtbl4 { void* m_pad0; u8* (__stdcall *slot1)(u32 p); };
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
inline void FreeTlsFlag28(void* self) {
    TlsContext28* tb = (TlsContext28*)TlsGetValue(g_TlsIdx_00CBA834);
    TlsObj28* obj = tb->m_obj;
    (obj->*obj->m_vt->m_notify)(self, *(u16*)((char*)self + 4));
}
inline void ReleaseGlob4(GlobVec28* v) {
    v->m_count = 0;
    if ((v->m_cap & 0x80000000u) == 0) {
        GlobalAlloc28* alloc = (GlobalAlloc28*)&g_exe_00c9d034;
        alloc->Free(v->m_first, (v->m_cap & 0x3fffffffu) * 4);
    }
    v->m_first = 0;
    v->m_cap = 0x80000000u;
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

struct VtFlagCtor28 {
    void* m_vt; // +0x00
    void* ConstructVt(bool freeBlock);
};
struct FlagCtor28 {
    void* Construct(bool freeBlock);
};
struct FlagGuard {
    u8 m_pad[4];
    u32 m_flags; // +0x04
};

struct DispatchInner28B;
struct Dispatch28 {
    DispatchInner28B* m_p;
    void* m_pad[2];
    void Dispatch(int a, int b);
};
DECOMP_SIZE_ASSERT(Dispatch28, 0x0c);
struct DispatchInner28B {
    void* m_pad[4];
    void (__thiscall* m_fn)(Dispatch28*, int, int);
};
DECOMP_OFFSET_ASSERT(DispatchInner28B, m_fn, 0x10);

struct DeallocVtbl28 {
    u8 m_pad00[0x10];
    void (__thiscall *m_dealloc)(void*, void*, u32);
};
DECOMP_OFFSET_ASSERT(DeallocVtbl28, m_dealloc, 0x10);
template <int SCALE>
struct BufVec28 {
    void* m_data; // +0x00
    u32 m_size;   // +0x04
    u32 m_cap;    // +0x08
    void ReleaseWithAlloc(void* alloc);
};

struct WAlloc2 {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4(void* p, int bytes);
};
struct WCont {
    void* m_data;    // +0x00
    int m_count;    // +0x04
    int m_flags;    // +0x08
};
DECOMP_OFFSET_ASSERT(WCont, m_count, 0x04);
DECOMP_OFFSET_ASSERT(WCont, m_flags, 0x08);

struct S_BufAlloc {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void Free(void* p, u32 bytes);
};
template<int Tag, int Scale> struct S_BufReleaseG {
    void* m_ptr;
    int m_unused;
    u32 m_size;
    void Release();
};
template<int Tag, int Scale> struct S_BufReleaseA {
    void* m_ptr;
    int m_unused;
    u32 m_size;
    void Release(S_BufAlloc* alloc);
};

struct DispatchVtbl {
    virtual void slot0();
    virtual void slot1(int arg);
};
struct TlsDispatch {
    u8 m_pad[0x2c];
    DispatchVtbl* m_dispatch; // +0x2c
};
DECOMP_OFFSET_ASSERT(TlsDispatch, m_dispatch, 0x2c);

struct ExeJAllocVtbl {
    u8 m_pad[4];
    void* (__stdcall* m_alloc)(u32 size);
    void (__stdcall* m_free)(void* p, u32 size);
};
DECOMP_OFFSET_ASSERT(ExeJAllocVtbl, m_alloc, 0x04);
DECOMP_OFFSET_ASSERT(ExeJAllocVtbl, m_free, 0x08);
struct ExeJAllocCtx { ExeJAllocVtbl* m_vtbl; };
struct ExeJTls { u8 m_pad[0x2C]; ExeJAllocCtx* m_alloc; };
DECOMP_OFFSET_ASSERT(ExeJTls, m_alloc, 0x2C);
inline ExeJAllocVtbl* ExeJAlloc() {
    ExeJTls* tls = (ExeJTls*)TlsGetValue(g_EJ_00CBA834);
    return tls->m_alloc->m_vtbl;
}
template <int N> static inline void ExeJFreeIf(void* p) {
    if (p) ExeJAlloc()->m_free(p, N);
}

struct PushView28 {
    s32* m_data;
    int m_size;
    u32 m_cap;
    s32* Push4(s32* item);
};
DECOMP_OFFSET_ASSERT(PushView28, m_size, 0x04);
DECOMP_OFFSET_ASSERT(PushView28, m_cap, 0x08);
struct PushAllocView28 {
    s32* m_data;
    int m_size;
    u32 m_cap;
    s32* Push(void* alloc, s32* item);
};
DECOMP_OFFSET_ASSERT(PushAllocView28, m_size, 0x04);
DECOMP_OFFSET_ASSERT(PushAllocView28, m_cap, 0x08);

} // namespace w30

extern "C" int __cdecl FUN_005973d0(void*, void*, u32, u32);
extern "C" void __cdecl FUN_00665ac0(void*, int, int, void*);
extern "C" void __cdecl FUN_0066d8e0(void*, int, int, void*);
extern "C" void __cdecl FUN_0066dd70(void*, int, int, void*, void*);
extern "C" void __fastcall FUN_005bf2e0(void* self);
extern "C" void __stdcall FUN_005bfc20(void* a, int n);
namespace w30 { extern "C" unsigned long g_ExeQ_CBA834; }
namespace w30 { struct AdjBaseA_4 { virtual void Method(); };
struct AdjBaseB_4 { virtual void Method(); }; }
namespace w30 { struct DispatchVtbl2 { virtual void slot0(); virtual void* slot1(int); virtual void slot2(void*, int); };
struct TlsDispatch2 { u8 m_pad[0x2c]; DispatchVtbl2* m_dispatch; }; }
namespace w30 { struct Grow_006628d0 { void Grow(void*, u32, u32); }; }
namespace w30 { struct Grow_00662950 { void Grow(void*, u32, u32); }; }
namespace w30 { struct Rec8 { int m_key; int m_pad; }; }
namespace w30 { struct TlsB2 { u32 m_pad[2]; u32 m_limit; u32 m_cur; u32 m_pad10; u32 m_guard; };
struct Shrink005a27d0 { void Alloc(void* p, u32 bytes); }; }

// FUNCTION: SpinTires.exe 0x00660040 _FUN_00660040 size=1
extern "C" void FUN_00660040(void) {}

// FUNCTION: SpinTires.exe 0x00660100 ?Go@TailSlot_00660100@w30@@QAEXPAXI@Z size=21
namespace w30 { struct TailSlotVt_00660100 {
    void* m_pad[4];
    void (__thiscall* m_dealloc)(void*, void*, u32);
};
struct TailSlot_00660100 {
    TailSlotVt_00660100* m_vt;
    void Go(void* p, u32 count);
}; }
void w30::TailSlot_00660100::Go(void* p, u32 count) {
    void (__thiscall* dealloc)(void*, void*, u32) = m_vt->m_dealloc;
    dealloc(this, p, count * 8);
}

// FUNCTION: SpinTires.exe 0x00660130 ?Go@TailSlot_00660130@w30@@QAEXPAXI@Z size=21
namespace w30 { struct TailSlotVt_00660130 {
    void* m_pad[4];
    void (__thiscall* m_dealloc)(void*, void*, u32);
};
struct TailSlot_00660130 {
    TailSlotVt_00660130* m_vt;
    void Go(void* p, u32 count);
}; }
void w30::TailSlot_00660130::Go(void* p, u32 count) {
    void (__thiscall* dealloc)(void*, void*, u32) = m_vt->m_dealloc;
    dealloc(this, p, count * 8);
}

// FUNCTION: SpinTires.exe 0x00660150 ?Dispatch@Disp00660150@w30@@QAEXHH@Z size=19
namespace w30 { struct Disp00660150;
struct DispInner00660150 {
    void* m_pad[4];
    void (__thiscall* m_fn)(Disp00660150*, int, int);
};
struct Disp00660150 {
    DispInner00660150* m_p;
    void* m_pad[2];
    void Dispatch(int a, int b);
}; }
void w30::Disp00660150::Dispatch(int a, int b) {
    void (__thiscall* fn)(Disp00660150*, int, int) = m_p->m_fn;
    fn(this, a, b * 4);
}

// FUNCTION: SpinTires.exe 0x00660240 @FUN_00660240@4 size=3
extern "C" void* __fastcall FUN_00660240(void* self) { return self; }

// FUNCTION: SpinTires.exe 0x00660250 @FUN_00660250@4 size=3
extern "C" void* __fastcall FUN_00660250(void* self) { return self; }

// FUNCTION: SpinTires.exe 0x006602e0 @FUN_006602e0@4 size=7
extern "C" int __fastcall FUN_006602e0(void* self) { return *(int*)((char*)self + 0x80); }

// FUNCTION: SpinTires.exe 0x00660300 @FUN_00660300@4 size=3
extern "C" void* __fastcall FUN_00660300(void* self) { return *(void**)self; }

// FUNCTION: SpinTires.exe 0x00660340 ?Dispatch@Disp00660340@w30@@QAEXHH@Z size=19
namespace w30 { struct Disp00660340;
struct DispInner00660340 {
    void* m_pad[4];
    void (__thiscall* m_fn)(Disp00660340*, int, int);
};
struct Disp00660340 {
    DispInner00660340* m_p;
    void* m_pad[2];
    void Dispatch(int a, int b);
}; }
void w30::Disp00660340::Dispatch(int a, int b) {
    void (__thiscall* fn)(Disp00660340*, int, int) = m_p->m_fn;
    fn(this, a, b * 4);
}

// FUNCTION: SpinTires.exe 0x00660370 ?Forward@Scale_00660370@w30@@QAEXHH@Z size=18
namespace w30 { struct ScaleVt_00660370 { void* m_pad[4];
    void (__thiscall* m_fn)(void*, int, int); };
struct Scale_00660370 { ScaleVt_00660370* m_vt; void Forward(int a, int b); }; }
void w30::Scale_00660370::Forward(int a, int b) { m_vt->m_fn(this, a, b * 64); }

// FUNCTION: SpinTires.exe 0x00660390 _FUN_00660390 size=1
extern "C" void FUN_00660390(void) {}

// FUNCTION: SpinTires.exe 0x00660c80 _FUN_00660c80 size=3
extern "C" s32 __cdecl FUN_00660c80(void) { return 0; }

// FUNCTION: SpinTires.exe 0x00660c90 _FUN_00660c90 size=1
extern "C" void FUN_00660c90(void) {}

// FUNCTION: SpinTires.exe 0x00660e80 _FUN_00660e80 size=3
extern "C" s32 __cdecl FUN_00660e80(void) { return 0; }

// FUNCTION: SpinTires.exe 0x00660e90 _FUN_00660e90 size=1
extern "C" void FUN_00660e90(void) {}

// FUNCTION: SpinTires.exe 0x00661250 _FUN_00661250 size=3
extern "C" s32 __cdecl FUN_00661250(void) { return 0; }

// FUNCTION: SpinTires.exe 0x00661260 _FUN_00661260 size=1
extern "C" void FUN_00661260(void) {}

// FUNCTION: SpinTires.exe 0x00661270 _FUN_00661270 size=3
extern "C" s32 __cdecl FUN_00661270(void) { return 0; }

// FUNCTION: SpinTires.exe 0x00661280 _FUN_00661280 size=1
extern "C" void FUN_00661280(void) {}

// FUNCTION: SpinTires.exe 0x00661490 _FUN_00661490 size=3
extern "C" s32 __cdecl FUN_00661490(void) { return 0; }

// FUNCTION: SpinTires.exe 0x006614a0 _FUN_006614a0 size=1
extern "C" void FUN_006614a0(void) {}

// FUNCTION: SpinTires.exe 0x006614b0 _FUN_006614b0 size=3
extern "C" s32 __cdecl FUN_006614b0(void) { return 0; }

// FUNCTION: SpinTires.exe 0x006614c0 _FUN_006614c0 size=1
extern "C" void FUN_006614c0(void) {}

// FUNCTION: SpinTires.exe 0x006614d0 _FUN_006614d0 size=3
extern "C" s32 __cdecl FUN_006614d0(void) { return 0; }

// FUNCTION: SpinTires.exe 0x006614e0 _FUN_006614e0 size=1
extern "C" void FUN_006614e0(void) {}

// FUNCTION: SpinTires.exe 0x00661500 _FUN_00661500 size=3
extern "C" s32 __cdecl FUN_00661500(void) { return 0; }

// FUNCTION: SpinTires.exe 0x00661510 _FUN_00661510 size=1
extern "C" void FUN_00661510(void) {}

// FUNCTION: SpinTires.exe 0x00661580 ?Get_2aa0@Get40_00661580@w30@@QAEII@Z size=6
namespace w30 { struct Get40_00661580 { u8 m_pad[0x40]; u32 m40; u32 Get_2aa0(u32 x); }; }
u32 w30::Get40_00661580::Get_2aa0(u32 x) { (void)x; return m40; }

// FUNCTION: SpinTires.exe 0x006620b0 @FUN_006620b0@4 size=3
extern "C" void* __fastcall FUN_006620b0(void* self) { return *(void**)self; }

// FUNCTION: SpinTires.exe 0x00662360 ?ResizeWith@ResizeV00662360@w30@@QAEXPAXH@Z size=53
// RELOC: 0x26 REL32 _FUN_005973d0
namespace w30 { struct ResizeV00662360 {
    void* m_pad; int m_size; u32 m_cap;
    void ResizeWith(void* alloc, int newSize);
}; }
void w30::ResizeV00662360::ResizeWith(void* alloc, int newSize) {
    int cap = (int)(m_cap & 0x3fffffffu);
    if (cap < newSize) {
        int next = cap * 2;
        if (newSize >= next) next = newSize;
        FUN_005973d0(alloc, this, next, 4);
    }
    m_size = newSize;
}

// FUNCTION: SpinTires.exe 0x006624f0 _FUN_006624f0 size=70
// RELOC: 0x1 DIR32 _g_ExeQ_CBA834
// RELOC: 0x41 REL32 ?Alloc@Shrink005a27d0@w30@@QAEXPAXI@Z
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_006624f0(void* p, int count) {
    w30::TlsB2* b = (w30::TlsB2*)TlsGetValue(w30::g_ExeQ_CBA834);
    u32 n = (count * 4 + 0x7f) & ~0x7fu;
    u32 a = (n + 0xf) & ~0xfu;
    if ((int)n > (int)b->m_limit || (u32)((char*)p + a) != b->m_cur || b->m_guard == (u32)p) {
        ((w30::Shrink005a27d0*)b)->Alloc(p, a);
        return;
    }
    b->m_cur = (u32)p;
}

// FUNCTION: SpinTires.exe 0x00662590 _FUN_00662590 size=70
// RELOC: 0x1 DIR32 _g_ExeQ_CBA834
// RELOC: 0x41 REL32 ?Alloc@Shrink005a27d0@w30@@QAEXPAXI@Z
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00662590(void* p, int count) {
    w30::TlsB2* b = (w30::TlsB2*)TlsGetValue(w30::g_ExeQ_CBA834);
    u32 n = (count * 4 + 0x7f) & ~0x7fu;
    u32 a = (n + 0xf) & ~0xfu;
    if ((int)n > (int)b->m_limit || (u32)((char*)p + a) != b->m_cur || b->m_guard == (u32)p) {
        ((w30::Shrink005a27d0*)b)->Alloc(p, a);
        return;
    }
    b->m_cur = (u32)p;
}

// FUNCTION: SpinTires.exe 0x006625e0 @FUN_006625e0@4 size=3
extern "C" void* __fastcall FUN_006625e0(void* self) { return *(void**)self; }

// FUNCTION: SpinTires.exe 0x00662b00 _FUN_00662b00 size=1
extern "C" void FUN_00662b00(void) {}

// FUNCTION: SpinTires.exe 0x006632c0 _FUN_006632c0 size=3
extern "C" s32 __cdecl FUN_006632c0(void) { return 0; }

// FUNCTION: SpinTires.exe 0x006632d0 _FUN_006632d0 size=1
extern "C" void FUN_006632d0(void) {}

// FUNCTION: SpinTires.exe 0x006634c0 _FUN_006634c0 size=3
extern "C" s32 __cdecl FUN_006634c0(void) { return 0; }

// FUNCTION: SpinTires.exe 0x006634d0 _FUN_006634d0 size=1
extern "C" void FUN_006634d0(void) {}

// FUNCTION: SpinTires.exe 0x00663890 _FUN_00663890 size=3
extern "C" s32 __cdecl FUN_00663890(void) { return 0; }

// FUNCTION: SpinTires.exe 0x006638a0 _FUN_006638a0 size=1
extern "C" void FUN_006638a0(void) {}

// FUNCTION: SpinTires.exe 0x006638b0 _FUN_006638b0 size=3
extern "C" s32 __cdecl FUN_006638b0(void) { return 0; }

// FUNCTION: SpinTires.exe 0x006638c0 _FUN_006638c0 size=1
extern "C" void FUN_006638c0(void) {}

// FUNCTION: SpinTires.exe 0x00663ad0 _FUN_00663ad0 size=3
extern "C" s32 __cdecl FUN_00663ad0(void) { return 0; }

// FUNCTION: SpinTires.exe 0x00663ae0 _FUN_00663ae0 size=1
extern "C" void FUN_00663ae0(void) {}

// FUNCTION: SpinTires.exe 0x00663af0 _FUN_00663af0 size=3
extern "C" s32 __cdecl FUN_00663af0(void) { return 0; }

// FUNCTION: SpinTires.exe 0x00663b00 _FUN_00663b00 size=1
extern "C" void FUN_00663b00(void) {}

// FUNCTION: SpinTires.exe 0x00663b10 _FUN_00663b10 size=3
extern "C" s32 __cdecl FUN_00663b10(void) { return 0; }

// FUNCTION: SpinTires.exe 0x00663b20 _FUN_00663b20 size=1
extern "C" void FUN_00663b20(void) {}

// FUNCTION: SpinTires.exe 0x00663f30 _FUN_00663f30 size=3
extern "C" s32 __cdecl FUN_00663f30(void) { return 0; }

// FUNCTION: SpinTires.exe 0x00663f80 _FUN_00663f80 size=1
extern "C" void FUN_00663f80(void) {}

// FUNCTION: SpinTires.exe 0x00665930 ?Call@WrapA00665930@w30@@QAEXII@Z size=23
// RELOC: 0x10 REL32 ?Grow@Grow_006628d0@w30@@QAEXPAXII@Z
// RELOC: 0xb DIR32 _g_exe_r_alloc
namespace w30 { struct WrapA00665930 { void Call(u32 a, u32 b); }; }
void w30::WrapA00665930::Call(u32 a, u32 b) {
    ((Grow_006628d0*)this)->Grow(&g_exe_r_alloc, a, b);
}

// FUNCTION: SpinTires.exe 0x00665950 ?Call@WrapA00665950@w30@@QAEXII@Z size=23
// RELOC: 0x10 REL32 ?Grow@Grow_00662950@w30@@QAEXPAXII@Z
// RELOC: 0xb DIR32 _g_exe_r_alloc
namespace w30 { struct WrapA00665950 { void Call(u32 a, u32 b); }; }
void w30::WrapA00665950::Call(u32 a, u32 b) {
    ((Grow_00662950*)this)->Grow(&g_exe_r_alloc, a, b);
}

// FUNCTION: SpinTires.exe 0x0066c9e0 _FUN_0066c9e0 size=32
// RELOC: 0x18 REL32 _FUN_00665ac0
extern "C" void __cdecl FUN_0066c9e0(void* a, int n, void* c) {
    if (n > 1) FUN_00665ac0(a, 0, n - 1, c);
}

// FUNCTION: SpinTires.exe 0x00676940 _FUN_00676940 size=32
// RELOC: 0x18 REL32 _FUN_0066d8e0
extern "C" void __cdecl FUN_00676940(void* a, int n, void* c) {
    if (n > 1) FUN_0066d8e0(a, 0, n - 1, c);
}

// FUNCTION: SpinTires.exe 0x00676960 _FUN_00676960 size=37
// RELOC: 0x1d REL32 _FUN_0066dd70
extern "C" void __cdecl FUN_00676960(void* a, int n, void* c, void* d) {
    if (n > 1) FUN_0066dd70(a, 0, n - 1, c, d);
}

// === WAVE 30 TWIN HARVEST END ===
// === WAVE 30 SKIPPED CANDIDATES ===
// Wave 30 skipped twin candidates (wall class, first differing instruction vs template).
// 0x00662540 (69B, template 0x008657a0) -- inline/call-set (macro/template twin: normalized instruction stream identical; REL32 displacement to sibling callee differs); first diff: 0x26: jg 0x66257b
// 0x00662830 (68B, template 0x00a0f000) -- inline/call-set (macro/template twin: normalized instruction stream identical; REL32 displacement to sibling callee differs); first diff: 0x19: jge 0x662864
// 0x00662f70 (67B, template 0x00a00a00) -- inline/call-set (macro/template twin: normalized instruction stream identical; REL32 displacement to sibling callee differs); first diff: 0x24: jg 0x662fa9
// 0x00665990 (68B, template 0x00a0f3d0) -- inline/call-set (macro/template twin: normalized instruction stream identical; REL32 displacement to sibling callee differs); first diff: 0x19: jge 0x6659c4


// === WAVE 31 EXACT-TWIN HARVEST (exe_t) ===
extern "C" char g_exe_r_alloc[];
extern "C" void __cdecl FUN_00597460(void* alloc, void* vec, unsigned elemSize);

struct Src28_0066c1b0 { u8 m_pad00[0x30]; u32* m_field30; };
DECOMP_OFFSET_ASSERT(Src28_0066c1b0, m_field30, 0x30);
struct PairFromFieldsVec_0066c1b0 { u32* m_first; u32 m_count; u32 m_cap; };
DECOMP_OFFSET_ASSERT(PairFromFieldsVec_0066c1b0, m_count, 0x04);
DECOMP_OFFSET_ASSERT(PairFromFieldsVec_0066c1b0, m_cap, 0x08);
struct PairFromFields_0066c1b0 {
    PairFromFieldsVec_0066c1b0* m_vec;
    u32 __thiscall Push(const Src28_0066c1b0* a, const Src28_0066c1b0* b);
};

// FUNCTION: SpinTires.exe 0x0066c1b0 ?Push@PairFromFields_0066c1b0@@QAEIPBUSrc28_0066c1b0@@0@Z size=78
// RELOC: 0x14 DIR32 _g_exe_r_alloc
// RELOC: 0x19 REL32 _FUN_00597460
u32 __thiscall PairFromFields_0066c1b0::Push(const Src28_0066c1b0* a, const Src28_0066c1b0* b) {
    PairFromFieldsVec_0066c1b0* v = m_vec;
    if (v->m_count == (v->m_cap & 0x3fffffffu)) {
        FUN_00597460(g_exe_r_alloc, v, 8);
    }
    u32* dst = v->m_first + v->m_count * 2;
    u32 n = v->m_count;
    ++v->m_count;
    dst[0] = ((u32*)a->m_field30)[0x28 / 4];
    dst[1] = ((u32*)b->m_field30)[0x28 / 4];
    return 1;
}

// ===========================================================================
// Wave 37: Havok hkAabb::overlaps tree query templates (8 functions, 3,052 B)
// ===========================================================================
// FUNCTION: SpinTires.exe 0x00660a80 ??$queryAabbPair10@$00@hk_aabb@@YAHPBUHkAabbQuery@0@PBUHkAabbPair10@0@@Z size=511
template int __cdecl hk_aabb::queryAabbPair10<1>(const hk_aabb::HkAabbQuery*, const hk_aabb::HkAabbPair10*);
// FUNCTION: SpinTires.exe 0x00661290 ??$queryAabbPair10@$01@hk_aabb@@YAHPBUHkAabbQuery@0@PBUHkAabbPair10@0@@Z size=511
template int __cdecl hk_aabb::queryAabbPair10<2>(const hk_aabb::HkAabbQuery*, const hk_aabb::HkAabbPair10*);
// FUNCTION: SpinTires.exe 0x006630c0 ??$queryAabbPair10@$02@hk_aabb@@YAHPBUHkAabbQuery@0@PBUHkAabbPair10@0@@Z size=511
template int __cdecl hk_aabb::queryAabbPair10<3>(const hk_aabb::HkAabbQuery*, const hk_aabb::HkAabbPair10*);
// FUNCTION: SpinTires.exe 0x006638d0 ??$queryAabbPair10@$03@hk_aabb@@YAHPBUHkAabbQuery@0@PBUHkAabbPair10@0@@Z size=511
template int __cdecl hk_aabb::queryAabbPair10<4>(const hk_aabb::HkAabbQuery*, const hk_aabb::HkAabbPair10*);

// FUNCTION: SpinTires.exe 0x006603b0 ?overlapsTwo@?$HkAabbTester@$00@hk_aabb@@QBEHPBUHkAabbQuery@2@0@Z size=254
template int hk_aabb::HkAabbTester<1>::overlapsTwo(const hk_aabb::HkAabbQuery*, const hk_aabb::HkAabbQuery*) const;
// FUNCTION: SpinTires.exe 0x006604b0 ?overlapsTwo@?$HkAabbTester@$01@hk_aabb@@QBEHPBUHkAabbQuery@2@0@Z size=254
template int hk_aabb::HkAabbTester<2>::overlapsTwo(const hk_aabb::HkAabbQuery*, const hk_aabb::HkAabbQuery*) const;

// FUNCTION: SpinTires.exe 0x006605b0 ?overlapsOne@?$HkAabbTester@$00@hk_aabb@@QBEHPBUHkAabbQuery@2@@Z size=250
template int hk_aabb::HkAabbTester<1>::overlapsOne(const hk_aabb::HkAabbQuery*) const;
// FUNCTION: SpinTires.exe 0x00660970 ?overlapsOne@?$HkAabbTester@$01@hk_aabb@@QBEHPBUHkAabbQuery@2@@Z size=250
template int hk_aabb::HkAabbTester<2>::overlapsOne(const hk_aabb::HkAabbQuery*) const;

// ===========================================================================
// Wave 38: Havok hkAabb::overlaps pair & broadphase update diff callbacks
// ===========================================================================
// FUNCTION: SpinTires.exe 0x006606b0 ?overlaps@HkAabbQuery50@hk_aabb@@QBEHPBUHkAabbQuery@2@@Z size=235
int __thiscall hk_aabb::HkAabbQuery50::overlaps(const hk_aabb::HkAabbQuery* other) const {
    return (hkOverlapsMask(m_aabb, other->m_aabb) & 7) == 7;
}

// FUNCTION: SpinTires.exe 0x006607a0 ?overlapsEither@HkAabbDiffQuery@hk_aabb@@QBEHPBUHkAabbTreeNode@2@@Z size=462
int __thiscall hk_aabb::HkAabbDiffQuery::overlapsEither(const hk_aabb::HkAabbTreeNode* node) const {
    int oldMask = hkOverlapsMask(m_oldAabb, node->m_aabb);
    int newMask = hkOverlapsMask(m_newAabb, node->m_aabb);
    return (((oldMask & 7) == 7) ? 1 : 0) | (((newMask & 7) == 7) ? 1 : 0);
}

// FUNCTION: SpinTires.exe 0x00660ea0 ??$queryAabbDiffPair10@$00@hk_aabb@@YAHPBUHkAabbDiffQuery@0@PBUHkAabbPair10@0@@Z size=937
template int __cdecl hk_aabb::queryAabbDiffPair10<1>(const hk_aabb::HkAabbDiffQuery*, const hk_aabb::HkAabbPair10*);
// FUNCTION: SpinTires.exe 0x006634e0 ??$queryAabbDiffPair10@$01@hk_aabb@@YAHPBUHkAabbDiffQuery@0@PBUHkAabbPair10@0@@Z size=937
template int __cdecl hk_aabb::queryAabbDiffPair10<2>(const hk_aabb::HkAabbDiffQuery*, const hk_aabb::HkAabbPair10*);

// FUNCTION: SpinTires.exe 0x00660ca0 ??$queryAabbPair50@$00@hk_aabb@@YAHPBUHkAabbQuery50@0@PBUHkAabbPair10@0@@Z size=468
template int __cdecl hk_aabb::queryAabbPair50<1>(const hk_aabb::HkAabbQuery50*, const hk_aabb::HkAabbPair10*);
// FUNCTION: SpinTires.exe 0x006632e0 ??$queryAabbPair50@$01@hk_aabb@@YAHPBUHkAabbQuery50@0@PBUHkAabbPair10@0@@Z size=468
template int __cdecl hk_aabb::queryAabbPair50<2>(const hk_aabb::HkAabbQuery50*, const hk_aabb::HkAabbPair10*);

// FUNCTION: SpinTires.exe 0x0066ec60 ?processNode@HkAabbDiffQuery@hk_aabb@@QBEXPBUHkAabbTreeNode@2@@Z size=587
// RELOC: 0x221 DIR32 _g_exe_r_alloc
// RELOC: 0x226 REL32 _FUN_00597460
void __thiscall hk_aabb::HkAabbDiffQuery::processNode(const hk_aabb::HkAabbTreeNode* node) const {
    processAabbDiffBody(this, node);
}

// FUNCTION: SpinTires.exe 0x0066f240 ??$processAabbDiffStd@$00@hk_aabb@@YGXPBUHkAabbDiffQuery@0@PBUHkAabbTreeNode@0@@Z size=587
// RELOC: 0x223 DIR32 _g_exe_r_alloc
// RELOC: 0x228 REL32 _FUN_00597460
template void __stdcall hk_aabb::processAabbDiffStd<1>(const hk_aabb::HkAabbDiffQuery*, const hk_aabb::HkAabbTreeNode*);
// FUNCTION: SpinTires.exe 0x0066f490 ??$processAabbDiffStd@$01@hk_aabb@@YGXPBUHkAabbDiffQuery@0@PBUHkAabbTreeNode@0@@Z size=587
// RELOC: 0x223 DIR32 _g_exe_r_alloc
// RELOC: 0x228 REL32 _FUN_00597460
template void __stdcall hk_aabb::processAabbDiffStd<2>(const hk_aabb::HkAabbDiffQuery*, const hk_aabb::HkAabbTreeNode*);

// FUNCTION: SpinTires.exe 0x006798d0 ??$processAabbDiffCb@$00@hk_aabb@@YAXHHPBUHkAabbDiffQuery@0@PBUHkAabbTreeNode@0@@Z size=585
// RELOC: 0x223 DIR32 _g_exe_r_alloc
// RELOC: 0x228 REL32 _FUN_00597460
template void __cdecl hk_aabb::processAabbDiffCb<1>(int, int, const hk_aabb::HkAabbDiffQuery*, const hk_aabb::HkAabbTreeNode*);
// FUNCTION: SpinTires.exe 0x00679b20 ??$processAabbDiffCb@$01@hk_aabb@@YAXHHPBUHkAabbDiffQuery@0@PBUHkAabbTreeNode@0@@Z size=585
// RELOC: 0x223 DIR32 _g_exe_r_alloc
// RELOC: 0x228 REL32 _FUN_00597460
template void __cdecl hk_aabb::processAabbDiffCb<2>(int, int, const hk_aabb::HkAabbDiffQuery*, const hk_aabb::HkAabbTreeNode*);

// FUNCTION: SpinTires.exe 0x0066ec00 ?collectAlways@HkAabbPairCollector@hk_aabb@@QAEXPBUHkAabbTreeNode@2@@Z size=88
// RELOC: 0x1b DIR32 _g_exe_r_alloc
// RELOC: 0x20 REL32 _FUN_00597460
void __thiscall hk_aabb::HkAabbPairCollector::collectAlways(const hk_aabb::HkAabbTreeNode* node) {
    HkAabbPairCollectorCtx* ctx = m_ctx;
    HkBroadPhasePair& dst = ctx->m_pairs->expandOne();
    dst.m_a = ctx->m_selfHandle;
    dst.m_b = ctx->m_handles[node->m_entry->m_index].m_handle;
    m_hitFlag = 1;
}

// FUNCTION: SpinTires.exe 0x0066eeb0 ?collectIfDifferent@HkAabbPairCollector@hk_aabb@@QAEXPBUHkAabbTreeNode@2@@Z size=102
// RELOC: 0x35 DIR32 _g_exe_r_alloc
// RELOC: 0x3a REL32 _FUN_00597460
void __thiscall hk_aabb::HkAabbPairCollector::collectIfDifferent(const hk_aabb::HkAabbTreeNode* node) {
    collectAabbPairIfDiffBody(this, node);
}

// FUNCTION: SpinTires.exe 0x00671c20 ??$collectAabbPairStd@$00@hk_aabb@@YGXPAUHkAabbPairCollector@0@PBUHkAabbTreeNode@0@@Z size=104
// RELOC: 0x38 DIR32 _g_exe_r_alloc
// RELOC: 0x3d REL32 _FUN_00597460
template void __stdcall hk_aabb::collectAabbPairStd<1>(hk_aabb::HkAabbPairCollector*, const hk_aabb::HkAabbTreeNode*);

// FUNCTION: SpinTires.exe 0x0067aea0 ??$collectAabbPairCb@$00@hk_aabb@@YAXHHPAUHkAabbPairCollector@0@PBUHkAabbTreeNode@0@@Z size=102
// RELOC: 0x38 DIR32 _g_exe_r_alloc
// RELOC: 0x3d REL32 _FUN_00597460
template void __cdecl hk_aabb::collectAabbPairCb<1>(int, int, hk_aabb::HkAabbPairCollector*, const hk_aabb::HkAabbTreeNode*);

// FUNCTION: SpinTires.exe 0x0066c200 ?writePair@HkAabbNodePairWriter@hk_aabb@@QAEHPBUHkAabbTreeNode@2@0@Z size=89
// RELOC: 0x17 DIR32 _g_exe_r_alloc
// RELOC: 0x1c REL32 _FUN_00597460
int __thiscall hk_aabb::HkAabbNodePairWriter::writePair(const hk_aabb::HkAabbTreeNode* a, const hk_aabb::HkAabbTreeNode* b) {
    HkBroadPhasePair& dst = m_pairs->expandOne();
    dst.m_a = a->m_entry->m_handle28;
    dst.m_b = m_handles[b->m_entry->m_index].m_handle;
    return 1;
}

// Wave 39: 36-byte element Room with fastcall constructor (71 B).
extern "C" void __fastcall FUN_005ad240(void*);
struct Room36 : exe_t::GVecBase {
    u32* Room(u32* alloc);
};
// FUNCTION: SpinTires.exe 0x005b38b0 ?Room@Room36@@QAEPAIPAI@Z size=71
// RELOC: 0x19 REL32 _FUN_00597460
// RELOC: 0x30 REL32 @FUN_005ad240@4
u32* Room36::Room(u32* alloc) {
    exe_t::GVecGrow<36>(this, alloc);
    u32* dst = (u32*)((u8*)m_data + m_size * 36);
    if (dst) {
        FUN_005ad240(dst);
    }
    return (u32*)((u8*)m_data + m_size++ * 36);
}
