#include "exe/exe_t.h"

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
    do {
        if (dst) {
            dst[0] = src[0];
            dst[1] = src[1];
        }
        dst += 2;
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
    Elem32Def* e = owner->m_elems + m_index;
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
// FUNCTION: SpinTires.exe 0x006688f0 ?Fill@CacheOwner@exe_t@@QBEXGPAUCacheOut@2@H@Z size=77
void CacheOwner::Fill(u16 index, CacheOut* out, int) const {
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
}

// Residue: target `mov eax, [esp+0x4]` vs base `mov edx, [esp+0x4]` (register/schedule).
// FUNCTION: SpinTires.exe 0x0066e270 ?Fill@Cache18@exe_t@@QBEXPAUCacheOut@2@@Z size=77
void Cache18::Fill(CacheOut* out) const {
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

// Residue: target `test ah, 0x41` vs base `test ah, 0x5` (referent).
// FUNCTION: SpinTires.exe 0x00661d80 ?IsPositive@exe_t@@YAHPBM@Z size=24
int IsPositive(const float* p) {
    return *p > 0.0f;
}

// Residue: target `fld st, dword ptr [eax]` vs base `fld st, dword ptr [0xbeceac]` (referent).
// FUNCTION: SpinTires.exe 0x00661da0 ?LessEps@exe_t@@YAHPBM0@Z size=42
int LessEps(const float* a, const float* b) {
    float d = *a - *b;
    return *(float*)0x00beceac > d;
}

// FUNCTION: SpinTires.exe 0x00661dd0 ?LessEqual@exe_t@@YAHPBM0@Z size=30
int LessEqual(const float* a, const float* b) {
    return *a <= *b;
}

// Residue: target `fld st, dword ptr [eax]` vs base `fld st, dword ptr [0xbeceac]` (referent).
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
    out->m_u0.w = *(u32*)0x00bed140;
    out->m_u4.w = *(u32*)0x00bed144;
    out->m_u8.w = *(u32*)0x00bed148;
    out->m_uC.w = *(u32*)0x00bed14c;
    out->m_u10.f = -out->m_u0.f;
    out->m_u14.f = -out->m_u4.f;
    out->m_u18.f = -out->m_u8.f;
    out->m_u1C.f = -out->m_uC.f;
}

// Residue: target `sub esp, 0x30` vs base `sub esp, 0x20` (FP/frame/EH).
// FUNCTION: SpinTires.exe 0x006653e0 ?MulAdd2@exe_t@@YAXPAMPBM1PBH@Z size=239
void MulAdd2(float* out, const float* t, const float* v, const int* m) {
    __declspec(align(16)) float f[8];
    f[0] = (float)m[0];
    f[1] = (float)m[1];
    f[2] = (float)m[2];
    f[3] = (float)m[3];
    f[4] = (float)m[4];
    f[5] = (float)m[5];
    f[6] = (float)m[6];
    f[7] = (float)m[7];
    out[0] = v[0] * f[0] + t[0];
    out[1] = v[1] * f[1] + t[1];
    out[2] = v[2] * f[2] + t[2];
    out[3] = v[3] * f[3] + t[3];
    out[4] = v[0] * f[4] + t[0];
    out[5] = v[1] * f[5] + t[1];
    out[6] = v[2] * f[6] + t[2];
    out[7] = v[3] * f[7] + t[3];
}

// ---------------------------------------------------------------------------
// Blocked: 0x00661730 (255 B, __cdecl, aligned frame). Its body selects the
// per-component minimum with FUCOMI + FCMOVNB (`fucomi st(1),st; fcmovnb
// st(1),st`), which MSVC 9.0 SP1 never emits from C++ source (see PROJECT.md
// §5.8) - the retail exe was built with the /LTCG backend. Not claimed.

} // namespace exe_t
