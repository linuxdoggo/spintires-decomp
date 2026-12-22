#include "exe/exe_y.h"

#include <math.h>
#include <string.h>

// 0x00700000..0x0071ffff leaf helpers. See exe_y.h for the container shapes.
// Data references are pinned with explicit // RELOC: lines (the exe has no
// .reloc section).

// Addresses referenced by the table initializers below. Each name carries the
// address it stands for; the matching // RELOC: line pins it in the target.
extern "C" u32 g_exe_y_vtbl_bf63d4;
extern "C" u32 g_exe_y_vtbl_bf64d4;
extern "C" u32 g_exe_y_vtbl_bf64e0;
extern "C" u32 g_exe_y_vtbl_bf64ec;
extern "C" u32 g_exe_y_vtbl_bf6500;
extern "C" u32 g_exe_y_vtbl_bf7f18;
extern "C" u32 g_exe_y_vtbl_bf8190;
extern "C" u32 g_exe_y_vtbl_bf81a0;
extern "C" u32 g_exe_y_vtbl_bf9cfc;
extern "C" u32 g_exe_y_vtbl_bfaaac;
extern "C" u32 g_exe_y_vtbl_bfab14;
extern "C" u32 g_exe_y_vtbl_bfab84;
extern "C" u32 g_exe_y_vtbl_bfaeb0;
extern "C" u32 g_exe_y_vtbl_bfaed8;
extern "C" u32 g_exe_y_vtbl_bfb128;
extern "C" u32 g_exe_y_vtbl_bece58;

extern "C" void FUN_006fc8c0();
extern "C" void FUN_006fce30();
extern "C" void FUN_006fd220();
extern "C" void FUN_006fd240();
extern "C" void FUN_006fd290();
extern "C" void FUN_006fe690();
extern "C" void FUN_00701950();
extern "C" void FUN_00701cd0();
extern "C" void FUN_00711b40();
extern "C" void FUN_00711ba0();
extern "C" void FUN_00711bc0();
extern "C" void FUN_00711c20();
extern "C" void FUN_00712890();
extern "C" void FUN_00712a20();
extern "C" void FUN_0071b600();
extern "C" void FUN_0071b620();
extern "C" void FUN_0071b650();
extern "C" void FUN_0071b680();
extern "C" void FUN_0071b6b0();
extern "C" void FUN_0071b6c0();
extern "C" void FUN_0071b6e0();
extern "C" void FUN_0071b700();
extern "C" void FUN_0071b720();
extern "C" void FUN_0071b780();
extern "C" void FUN_0071b7c0();
extern "C" void FUN_0071da40();
extern "C" void FUN_0071da80();
extern "C" void FUN_0071dac0();
extern "C" void FUN_0071ed80();
extern "C" void FUN_0071edf0();
extern "C" void FUN_007346a0();
extern "C" void FUN_007348d0();
extern "C" void FUN_00734b00();

namespace exe_y {

// ---------------------------------------------------------------------------
// Growable array members.
// ---------------------------------------------------------------------------

template <class T>
TArray<T>* TArray<T>::Init() {
    m_data = 0;
    m_count = 0;
    m_capacity = 0x80000000u;
    return this;
}

template <class T>
void TSize<T>::Clear() {
    m_count = 0;
}

template <class T>
unsigned int TCaps<T>::Capacity() const {
    return m_capacity & 0x3fffffffu;
}

template <class T>
T* PtrArray<T>::GetAt(int index) {
    return m_data + index;
}

template <class T>
int IndexList<T>::Find(const int* value, int start, int limit) const {
    if (limit < 0)
        limit = m_count;
    for (int i = start; i < limit; ++i)
        if (m_data[i] == *value)
            return i;
    return -1;
}

// Same three-word shape with a -1 marker.
// FUNCTION: SpinTires.exe 0x007058b0 ?Init@SentinelArray@exe_y@@QAEPAU12@XZ size=23
SentinelArray* SentinelArray::Init() {
    m_data = 0;
    m_count = 0;
    m_capacity = -1;
    return this;
}

// ---------------------------------------------------------------------------
// 8-byte record array.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x007055d0 ?GetValue@RecordArray@exe_y@@QBEHH@Z size=13
int RecordArray::GetValue(int index) const {
    return m_data[index].m_value;
}

// FUNCTION: SpinTires.exe 0x007055e0 ?SetValue@RecordArray@exe_y@@QAEXHH@Z size=17
void RecordArray::SetValue(int index, int value) {
    m_data[index].m_value = value;
}

// ---------------------------------------------------------------------------
// Last-element / end accessors.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0070bbf0 ?Last@ByteList@exe_y@@QAEPAEXZ size=10
u8* ByteList::Last() {
    return m_data + m_count - 1;
}

// FUNCTION: SpinTires.exe 0x0070bc00 ?Last@ShortList@exe_y@@QAEPAFXZ size=10
s16* ShortList::Last() {
    return m_data + m_count - 1;
}

// FUNCTION: SpinTires.exe 0x0070bc90 ?Last@IntListA@exe_y@@QAEPAHXZ size=10
int* IntListA::Last() {
    return m_data + m_count - 1;
}

// FUNCTION: SpinTires.exe 0x0070bcf0 ?Last@IntListB@exe_y@@QAEPAHXZ size=10
int* IntListB::Last() {
    return m_data + m_count - 1;
}

// FUNCTION: SpinTires.exe 0x00710f30 ?Last@IntListC@exe_y@@QAEPAHXZ size=10
int* IntListC::Last() {
    return m_data + m_count - 1;
}

// FUNCTION: SpinTires.exe 0x00718fa0 ?End@Elem12List@exe_y@@QAEPAU?$Blob@$0M@$0A@@2@XZ size=12
Blob<12, 0>* Elem12List::End() {
    return m_data + m_count;
}

// FUNCTION: SpinTires.exe 0x00718fb0 ?End@IntListD@exe_y@@QAEPAHXZ size=9
int* IntListD::End() {
    return m_data + m_count;
}

// ---------------------------------------------------------------------------
// Byte flags at +0x0B.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0071bcd0 ?FlagsAnd@exe_y@@YAIPBUFlagByte@1@I@Z size=13
unsigned int FlagsAnd(const FlagByte* flags, unsigned int mask) {
    return flags->m_flags & mask;
}

// FUNCTION: SpinTires.exe 0x0071bce0 ?FlagsOr@exe_y@@YAXPAUFlagByte@1@E@Z size=12
void FlagsOr(FlagByte* flags, u8 bits) {
    flags->m_flags |= bits;
}

// FUNCTION: SpinTires.exe 0x0071bcf0 ?FlagsClear@exe_y@@YAXPAUFlagByte@1@E@Z size=14
void FlagsClear(FlagByte* flags, u8 bits) {
    flags->m_flags &= ~bits;
}

// FUNCTION: SpinTires.exe 0x0071bd20 ?FlagsTest20@exe_y@@YAIPBUFlagByte@1@@Z size=12
unsigned int FlagsTest20(const FlagByte* flags) {
    return flags->m_flags & 0x20;
}

// ---------------------------------------------------------------------------
// Character predicate functors.
// ---------------------------------------------------------------------------

template <class T>
bool* CharEq<T>::EqualTo(bool* out, char c) const {
    *out = (m_value == c);
    return out;
}

template <class T>
bool* CharNe<T>::NotEqualTo(bool* out, char c) const {
    *out = (m_value != c);
    return out;
}

// ---------------------------------------------------------------------------
// Program-wide byte flag.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00716c00 ?GetGlobalByte@exe_y@@YAXPAE@Z size=13
// RELOC: 0x6 DIR32 _g_exe_y_byte
void GetGlobalByte(u8* out) {
    *out = g_exe_y_byte;
}

// FUNCTION: SpinTires.exe 0x00716c10 ?SetGlobalByte@exe_y@@YAXE@Z size=10
// RELOC: 0x5 DIR32 _g_exe_y_byte
void SetGlobalByte(u8 value) {
    g_exe_y_byte = value;
}

// ---------------------------------------------------------------------------
// Miscellaneous tiny accessors.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00702290 ?SecondLessFirst@TwoWord@exe_y@@QBEHXZ size=9
int TwoWord::SecondLessFirst() const {
    return m_first <= m_second;
}

// FUNCTION: SpinTires.exe 0x007022a0 ?HasPtr@PtrAt24@exe_y@@QBE_NXZ size=9
bool PtrAt24::HasPtr() const {
    return m_ptr != 0;
}

// FUNCTION: SpinTires.exe 0x007092e0 ?AdvanceBytes@exe_y@@YAPADPADH@Z size=11
char* AdvanceBytes(char* p, int n) {
    return p + n;
}

// FUNCTION: SpinTires.exe 0x0070bd10 ?AdvanceS8@exe_y@@YAPACPACH@Z size=11
s8* AdvanceS8(s8* p, int n) {
    return p + n;
}

// FUNCTION: SpinTires.exe 0x0071bd90 ?AdvanceU8@exe_y@@YAPAEPAEH@Z size=11
u8* AdvanceU8(u8* p, int n) {
    return p + n;
}

// FUNCTION: SpinTires.exe 0x0071b5e0 ?Field16A@exe_y@@YAPAEHPAE@Z size=8
u8* Field16A(int unused, u8* p) {
    return p + 0x10;
}

// FUNCTION: SpinTires.exe 0x0071b5f0 ?Field16B@exe_y@@YAPAEHPAE@Z size=8
u8* Field16B(int unused, u8* p) {
    return p + 0x10;
}

// FUNCTION: SpinTires.exe 0x0071bd30 ?Field12@exe_y@@YAPAEHPAE@Z size=8
u8* Field12(int unused, u8* p) {
    return p + 0x0C;
}

// FUNCTION: SpinTires.exe 0x0071d6f0 ?Has@FlagAt30@exe_y@@QBEPA_NPA_N@Z size=16
bool* FlagAt30::Has(bool* out) const {
    *out = (m_flag != 0);
    return out;
}

// FUNCTION: SpinTires.exe 0x00719000 ?Differ@TwoPtrs@exe_y@@QBEPA_NPA_N@Z size=17
bool* TwoPtrs::Differ(bool* out) const {
    *out = (m_second != m_first);
    return out;
}

// FUNCTION: SpinTires.exe 0x0071d720 ?Get@ByteAt8@exe_y@@QBEPAEPAE@Z size=12
u8* ByteAt8::Get(u8* out) const {
    *out = m_value;
    return out;
}

// FUNCTION: SpinTires.exe 0x0071d940 ?Get@ByteAt4@exe_y@@QBEPAEPAE@Z size=12
u8* ByteAt4::Get(u8* out) const {
    *out = m_value;
    return out;
}

// FUNCTION: SpinTires.exe 0x0071e260 ?Set@PtrStoreAt8@exe_y@@QAEXPAX@Z size=10
void PtrStoreAt8::Set(void* p) {
    m_ptr = p;
}

// FUNCTION: SpinTires.exe 0x00714680 ?Set@PtrStoreA@exe_y@@QAEXPAX@Z size=9
void PtrStoreA::Set(void* p) {
    m_ptr = p;
}

// FUNCTION: SpinTires.exe 0x00714690 ?Set@PtrStoreB@exe_y@@QAEXPAX@Z size=9
void PtrStoreB::Set(void* p) {
    m_ptr = p;
}

// FUNCTION: SpinTires.exe 0x0071bd60 ?Set@PtrStoreC@exe_y@@QAEXPAX@Z size=9
void PtrStoreC::Set(void* p) {
    m_ptr = p;
}

// FUNCTION: SpinTires.exe 0x0071bd80 ?Set@PtrStoreD@exe_y@@QAEXPAX@Z size=9
void PtrStoreD::Set(void* p) {
    m_ptr = p;
}

// FUNCTION: SpinTires.exe 0x00716bb0 ?CopyFrom@PtrCopy@exe_y@@QAEXPBH@Z size=11
void PtrCopy::CopyFrom(const int* src) {
    m_value = *src;
}

// FUNCTION: SpinTires.exe 0x0070fbc0 ?Assign@QuadAt20@exe_y@@QAEXPBH@Z size=30
void QuadAt20::Assign(const int* src) {
    m_words[0] = src[0];
    m_words[1] = src[1];
    m_words[2] = src[2];
    m_words[3] = src[3];
}

// FUNCTION: SpinTires.exe 0x0071dc60 ?Assign@EightWords@exe_y@@QAEXPBH@Z size=77
void EightWords::Assign(const int* src) {
    for (int i = 0; i < 8; ++i)
        m_words[i] = src[i];
    for (int i = 0; i < 4; ++i)
        m_repeat[i] = src[4 + i];
}

// FUNCTION: SpinTires.exe 0x0071be20 ?Assign@Block8@exe_y@@QAEPAU12@PBUQuad4@2@@Z size=57
Block8* Block8::Assign(const Quad4* src) {
    m_lo = src[0];
    m_hi = src[1];
    return this;
}

// FUNCTION: SpinTires.exe 0x00706fe0 ?Assign@Block8B@exe_y@@QAEPAU12@PBUQuad4@2@@Z size=57
Block8B* Block8B::Assign(const Quad4* src) {
    m_lo = src[0];
    m_hi = src[1];
    return this;
}

// FUNCTION: SpinTires.exe 0x0071d740 ?Set@PairAt30@exe_y@@QAEPAU12@HH@Z size=19
PairAt30* PairAt30::Set(int a, int b) {
    m_a = a;
    m_b = b;
    return this;
}

// FUNCTION: SpinTires.exe 0x0071e290 ?Set@PairAt8@exe_y@@QAEPAU12@HH@Z size=19
PairAt8* PairAt8::Set(int b, int a) {
    m_b = b;
    m_a = a;
    return this;
}

// FUNCTION: SpinTires.exe 0x0071e270 ?Set@MixedAt0@exe_y@@QAEPAU12@HH@Z size=32
MixedAt0* MixedAt0::Set(int a, int c) {
    m_a = a;
    m_c = c;
    m_d = 0;
    m_b = -1;
    return this;
}

// FUNCTION: SpinTires.exe 0x00719110 ?Link@LinkAt10@exe_y@@QAEPAU12@PAH@Z size=18
LinkAt10* LinkAt10::Link(int* p) {
    m_ptr = p;
    m_linked = p[2];
    return this;
}

// FUNCTION: SpinTires.exe 0x00704720 ?SetAll@Vec3A@exe_y@@QAEXHPAM@Z size=30
void Vec3A::SetAll(int index, float* values) {
    float v = values[index];
    m_x = v;
    m_y = v;
    m_z = v;
}

// FUNCTION: SpinTires.exe 0x00704740 ?SetAll@Vec3B@exe_y@@QAEXPAMH@Z size=30
void Vec3B::SetAll(float* values, int index) {
    float v = values[index];
    m_x = v;
    m_y = v;
    m_z = v;
}

// FUNCTION: SpinTires.exe 0x00704d20 ?RemoveAt@IntVec@exe_y@@QAEXH@Z size=25
void IntVec::RemoveAt(int index) {
    --m_count;
    if (m_count != index)
        m_data[index] = m_data[m_count];
}

// FUNCTION: SpinTires.exe 0x00715280 ?Push@IntVecPush@exe_y@@QAEPAHPBH@Z size=22
int* IntVecPush::Push(const int* value) {
    int* slot = &m_data[m_count];
    *slot = *value;
    ++m_count;
    return slot;
}

// FUNCTION: SpinTires.exe 0x00705450 ?Test@BitSet@exe_y@@QBE_NH@Z size=27
bool BitSet::Test(int index) const {
    return (m_words[index >> 5] >> (index & 31)) & 1;
}

// FUNCTION: SpinTires.exe 0x00705600 ?Check@LimitCheck@exe_y@@QBEPA_NPA_NH@Z size=19
bool* LimitCheck::Check(bool* out, int value) const {
    *out = (value <= m_limit);
    return out;
}

// FUNCTION: SpinTires.exe 0x00705880 ?Next@KeyList@exe_y@@QBEHH@Z size=33
int KeyList::Next(int index) const {
    ++index;
    while (index <= m_limit && m_data[index].m_key == -1)
        ++index;
    return index;
}

// FUNCTION: SpinTires.exe 0x00704c90 ?CopyWords@exe_y@@YAXPAH0H@Z size=34
void CopyWords(int* dst, int* src, int count) {
    for (int i = 0; i < count; ++i)
        dst[i] = src[i];
}

// FUNCTION: SpinTires.exe 0x00719070 ?Copy12@exe_y@@YAXPAU?$Blob@$0M@$00@1@0H@Z size=48
void Copy12(Blob<12, 1>* dst, Blob<12, 1>* src, int count) {
    for (int i = 0; i < count; ++i)
        dst[i] = src[i];
}

// Residue: target `mov eax, [esp+0x4]` vs base `mov ecx, [esp+0xc]` (register/schedule).
// FUNCTION: SpinTires.exe 0x007190a0 ?Copy12If@exe_y@@YAXPAU?$Blob@$0M@$01@1@H0@Z size=52
// BLOCKED (register/schedule, 80.2%): the target hoists `sub ecx, eax` and
// indexes the source as [ecx+eax]; this source keeps two induction variables
// (`add ecx, 0xc` / `add eax, 0xc`).
void Copy12If(Blob<12, 2>* dst, int count, Blob<12, 2>* src) {
    for (int i = 0; i < count; ++i, ++dst) {
        if (dst)
            *dst = src[i];
    }
}

// ---------------------------------------------------------------------------
// Free helper definitions.
// ---------------------------------------------------------------------------

template <class T>
void FillArray(T* dst, int count, const T* src) {
    for (int i = 0; i < count; ++i)
        dst[i] = *src;
}

template <class T>
float AbsF(float v) {
    v = fabs(v);
    return v;
}

// ---------------------------------------------------------------------------
// Template instantiations.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00704bd0 ?Init@?$TArray@U?$Blob@$00$0A@@exe_y@@@exe_y@@QAEPAU12@XZ size=23
template struct TArray<Blob<1, 0> >;
// FUNCTION: SpinTires.exe 0x00704d00 ?Init@?$TArray@U?$Blob@$01$0A@@exe_y@@@exe_y@@QAEPAU12@XZ size=23
template struct TArray<Blob<2, 0> >;
// FUNCTION: SpinTires.exe 0x00705470 ?Init@?$TArray@U?$Blob@$02$0A@@exe_y@@@exe_y@@QAEPAU12@XZ size=23
template struct TArray<Blob<3, 0> >;
// FUNCTION: SpinTires.exe 0x00706670 ?Init@?$TArray@U?$Blob@$03$00@exe_y@@@exe_y@@QAEPAU12@XZ size=23
template struct TArray<Blob<4, 1> >;
// FUNCTION: SpinTires.exe 0x007066e0 ?Init@?$TArray@U?$Blob@$04$0A@@exe_y@@@exe_y@@QAEPAU12@XZ size=23
template struct TArray<Blob<5, 0> >;
// FUNCTION: SpinTires.exe 0x00707020 ?Init@?$TArray@U?$Blob@$05$0A@@exe_y@@@exe_y@@QAEPAU12@XZ size=23
template struct TArray<Blob<6, 0> >;
// FUNCTION: SpinTires.exe 0x007070a0 ?Init@?$TArray@U?$Blob@$06$0A@@exe_y@@@exe_y@@QAEPAU12@XZ size=23
template struct TArray<Blob<7, 0> >;
// FUNCTION: SpinTires.exe 0x00709150 ?Init@?$TArray@U?$Blob@$07$0A@@exe_y@@@exe_y@@QAEPAU12@XZ size=23
template struct TArray<Blob<8, 0> >;
// FUNCTION: SpinTires.exe 0x007091c0 ?Init@?$TArray@U?$Blob@$08$0A@@exe_y@@@exe_y@@QAEPAU12@XZ size=23
template struct TArray<Blob<9, 0> >;
// FUNCTION: SpinTires.exe 0x00709230 ?Init@?$TArray@U?$Blob@$09$0A@@exe_y@@@exe_y@@QAEPAU12@XZ size=23
template struct TArray<Blob<10, 0> >;
// FUNCTION: SpinTires.exe 0x00709290 ?Init@?$TArray@U?$Blob@$0L@$0A@@exe_y@@@exe_y@@QAEPAU12@XZ size=23
template struct TArray<Blob<11, 0> >;
// FUNCTION: SpinTires.exe 0x00709510 ?Init@?$TArray@U?$Blob@$0M@$0A@@exe_y@@@exe_y@@QAEPAU12@XZ size=23
template struct TArray<Blob<12, 0> >;
// FUNCTION: SpinTires.exe 0x00709540 ?Init@?$TArray@U?$Blob@$0N@$0A@@exe_y@@@exe_y@@QAEPAU12@XZ size=23
template struct TArray<Blob<13, 0> >;
// FUNCTION: SpinTires.exe 0x00709570 ?Init@?$TArray@U?$Blob@$0O@$0A@@exe_y@@@exe_y@@QAEPAU12@XZ size=23
template struct TArray<Blob<14, 0> >;
// FUNCTION: SpinTires.exe 0x007095a0 ?Init@?$TArray@U?$Blob@$0P@$0A@@exe_y@@@exe_y@@QAEPAU12@XZ size=23
template struct TArray<Blob<15, 0> >;
// FUNCTION: SpinTires.exe 0x0070bc10 ?Init@?$TArray@U?$Blob@$0BA@$0A@@exe_y@@@exe_y@@QAEPAU12@XZ size=23
template struct TArray<Blob<16, 0> >;
// FUNCTION: SpinTires.exe 0x0070bc50 ?Init@?$TArray@U?$Blob@$0BB@$0A@@exe_y@@@exe_y@@QAEPAU12@XZ size=23
template struct TArray<Blob<17, 0> >;
// FUNCTION: SpinTires.exe 0x0070bcb0 ?Init@?$TArray@U?$Blob@$0BC@$0A@@exe_y@@@exe_y@@QAEPAU12@XZ size=23
template struct TArray<Blob<18, 0> >;
// FUNCTION: SpinTires.exe 0x0070bf00 ?Init@?$TArray@U?$Blob@$0BD@$0A@@exe_y@@@exe_y@@QAEPAU12@XZ size=23
template struct TArray<Blob<19, 0> >;
// FUNCTION: SpinTires.exe 0x0070bf30 ?Init@?$TArray@U?$Blob@$0BE@$0A@@exe_y@@@exe_y@@QAEPAU12@XZ size=23
template struct TArray<Blob<20, 0> >;
// FUNCTION: SpinTires.exe 0x0070bf60 ?Init@?$TArray@U?$Blob@$0BF@$0A@@exe_y@@@exe_y@@QAEPAU12@XZ size=23
template struct TArray<Blob<21, 0> >;
// FUNCTION: SpinTires.exe 0x007103f0 ?Init@?$TArray@U?$Blob@$0BG@$0A@@exe_y@@@exe_y@@QAEPAU12@XZ size=23
template struct TArray<Blob<22, 0> >;
// FUNCTION: SpinTires.exe 0x00710510 ?Init@?$TArray@U?$Blob@$0BH@$0A@@exe_y@@@exe_y@@QAEPAU12@XZ size=23
template struct TArray<Blob<23, 0> >;
// FUNCTION: SpinTires.exe 0x00710ef0 ?Init@?$TArray@U?$Blob@$0BI@$0A@@exe_y@@@exe_y@@QAEPAU12@XZ size=23
template struct TArray<Blob<24, 0> >;
// FUNCTION: SpinTires.exe 0x00710ff0 ?Init@?$TArray@U?$Blob@$0BJ@$0A@@exe_y@@@exe_y@@QAEPAU12@XZ size=23
template struct TArray<Blob<25, 0> >;
// FUNCTION: SpinTires.exe 0x00711a70 ?Init@?$TArray@U?$Blob@$0BK@$0A@@exe_y@@@exe_y@@QAEPAU12@XZ size=23
template struct TArray<Blob<26, 0> >;
// FUNCTION: SpinTires.exe 0x00711ac0 ?Init@?$TArray@U?$Blob@$0BL@$0A@@exe_y@@@exe_y@@QAEPAU12@XZ size=23
template struct TArray<Blob<27, 0> >;
// FUNCTION: SpinTires.exe 0x00718f50 ?Init@?$TArray@U?$Blob@$0BM@$0A@@exe_y@@@exe_y@@QAEPAU12@XZ size=23
template struct TArray<Blob<28, 0> >;
// FUNCTION: SpinTires.exe 0x00719160 ?Init@?$TArray@U?$Blob@$0BN@$0A@@exe_y@@@exe_y@@QAEPAU12@XZ size=23
template struct TArray<Blob<29, 0> >;

// FUNCTION: SpinTires.exe 0x007095d0 ?Clear@?$TSize@U?$Blob@$00$0A@@exe_y@@@exe_y@@QAEXXZ size=8
template struct TSize<Blob<1, 0> >;
// FUNCTION: SpinTires.exe 0x0070c180 ?Clear@?$TSize@U?$Blob@$01$0A@@exe_y@@@exe_y@@QAEXXZ size=8
template struct TSize<Blob<2, 0> >;
// FUNCTION: SpinTires.exe 0x0070c190 ?Clear@?$TSize@U?$Blob@$02$0A@@exe_y@@@exe_y@@QAEXXZ size=8
template struct TSize<Blob<3, 0> >;
// FUNCTION: SpinTires.exe 0x0070c1a0 ?Clear@?$TSize@U?$Blob@$03$0A@@exe_y@@@exe_y@@QAEXXZ size=8
template struct TSize<Blob<4, 0> >;
// FUNCTION: SpinTires.exe 0x00711060 ?Clear@?$TSize@U?$Blob@$04$0A@@exe_y@@@exe_y@@QAEXXZ size=8
template struct TSize<Blob<5, 0> >;
// FUNCTION: SpinTires.exe 0x00715420 ?Clear@?$TSize@U?$Blob@$05$0A@@exe_y@@@exe_y@@QAEXXZ size=8
template struct TSize<Blob<6, 0> >;
// FUNCTION: SpinTires.exe 0x007161d0 ?Clear@?$TSize@U?$Blob@$06$0A@@exe_y@@@exe_y@@QAEXXZ size=8
template struct TSize<Blob<7, 0> >;
// FUNCTION: SpinTires.exe 0x0071f580 ?Clear@?$TSize@U?$Blob@$07$0A@@exe_y@@@exe_y@@QAEXXZ size=8
template struct TSize<Blob<8, 0> >;

// FUNCTION: SpinTires.exe 0x007092f0 ?Capacity@?$TCaps@U?$Blob@$00$0A@@exe_y@@@exe_y@@QBEIXZ size=9
template struct TCaps<Blob<1, 0> >;
// FUNCTION: SpinTires.exe 0x00709320 ?Capacity@?$TCaps@U?$Blob@$01$0A@@exe_y@@@exe_y@@QBEIXZ size=9
template struct TCaps<Blob<2, 0> >;
// FUNCTION: SpinTires.exe 0x00709350 ?Capacity@?$TCaps@U?$Blob@$02$0A@@exe_y@@@exe_y@@QBEIXZ size=9
template struct TCaps<Blob<3, 0> >;
// FUNCTION: SpinTires.exe 0x00709380 ?Capacity@?$TCaps@U?$Blob@$03$0A@@exe_y@@@exe_y@@QBEIXZ size=9
template struct TCaps<Blob<4, 0> >;
// FUNCTION: SpinTires.exe 0x0070bd70 ?Capacity@?$TCaps@U?$Blob@$04$0A@@exe_y@@@exe_y@@QBEIXZ size=9
template struct TCaps<Blob<5, 0> >;
// FUNCTION: SpinTires.exe 0x0070bdb0 ?Capacity@?$TCaps@U?$Blob@$05$0A@@exe_y@@@exe_y@@QBEIXZ size=9
template struct TCaps<Blob<6, 0> >;
// FUNCTION: SpinTires.exe 0x0070bdf0 ?Capacity@?$TCaps@U?$Blob@$06$0A@@exe_y@@@exe_y@@QBEIXZ size=9
template struct TCaps<Blob<7, 0> >;
// FUNCTION: SpinTires.exe 0x00710f50 ?Capacity@?$TCaps@U?$Blob@$07$0A@@exe_y@@@exe_y@@QBEIXZ size=9
template struct TCaps<Blob<8, 0> >;
// FUNCTION: SpinTires.exe 0x007146c0 ?Capacity@?$TCaps@U?$Blob@$08$0A@@exe_y@@@exe_y@@QBEIXZ size=9
template struct TCaps<Blob<9, 0> >;
// FUNCTION: SpinTires.exe 0x00716160 ?Capacity@?$TCaps@U?$Blob@$09$0A@@exe_y@@@exe_y@@QBEIXZ size=9
template struct TCaps<Blob<10, 0> >;
// FUNCTION: SpinTires.exe 0x0071f570 ?Capacity@?$TCaps@U?$Blob@$0L@$0A@@exe_y@@@exe_y@@QBEIXZ size=9
template struct TCaps<Blob<11, 0> >;

// FUNCTION: SpinTires.exe 0x00704bf0 ?GetAt@?$PtrArray@U?$Blob@$03$0A@@exe_y@@@exe_y@@QAEPAU?$Blob@$03$0A@@2@H@Z size=12
template struct PtrArray<Blob<4, 0> >;
// FUNCTION: SpinTires.exe 0x00704c00 ?GetAt@?$PtrArray@U?$Blob@$03$00@exe_y@@@exe_y@@QAEPAU?$Blob@$03$00@2@H@Z size=12
template struct PtrArray<Blob<4, 1> >;
// FUNCTION: SpinTires.exe 0x00706690 ?GetAt@?$PtrArray@U?$Blob@$03$01@exe_y@@@exe_y@@QAEPAU?$Blob@$03$01@2@H@Z size=12
template struct PtrArray<Blob<4, 2> >;
// FUNCTION: SpinTires.exe 0x007066a0 ?GetAt@?$PtrArray@U?$Blob@$03$02@exe_y@@@exe_y@@QAEPAU?$Blob@$03$02@2@H@Z size=12
template struct PtrArray<Blob<4, 3> >;
// FUNCTION: SpinTires.exe 0x0070bc80 ?GetAt@?$PtrArray@U?$Blob@$03$03@exe_y@@@exe_y@@QAEPAU?$Blob@$03$03@2@H@Z size=12
template struct PtrArray<Blob<4, 4> >;
// FUNCTION: SpinTires.exe 0x0070bce0 ?GetAt@?$PtrArray@U?$Blob@$03$04@exe_y@@@exe_y@@QAEPAU?$Blob@$03$04@2@H@Z size=12
template struct PtrArray<Blob<4, 5> >;
// FUNCTION: SpinTires.exe 0x00710f20 ?GetAt@?$PtrArray@U?$Blob@$03$05@exe_y@@@exe_y@@QAEPAU?$Blob@$03$05@2@H@Z size=12
template struct PtrArray<Blob<4, 6> >;
// FUNCTION: SpinTires.exe 0x00707040 ?GetAt@?$PtrArray@U?$Blob@$0CA@$0A@@exe_y@@@exe_y@@QAEPAU?$Blob@$0CA@$0A@@2@H@Z size=12
template struct PtrArray<Blob<32, 0> >;
// FUNCTION: SpinTires.exe 0x00707050 ?GetAt@?$PtrArray@U?$Blob@$0CA@$00@exe_y@@@exe_y@@QAEPAU?$Blob@$0CA@$00@2@H@Z size=12
template struct PtrArray<Blob<32, 1> >;
// FUNCTION: SpinTires.exe 0x00709260 ?GetAt@?$PtrArray@U?$Blob@$0CA@$01@exe_y@@@exe_y@@QAEPAU?$Blob@$0CA@$01@2@H@Z size=12
template struct PtrArray<Blob<32, 2> >;
// FUNCTION: SpinTires.exe 0x00709270 ?GetAt@?$PtrArray@U?$Blob@$0CA@$02@exe_y@@@exe_y@@QAEPAU?$Blob@$0CA@$02@2@H@Z size=12
template struct PtrArray<Blob<32, 3> >;
// FUNCTION: SpinTires.exe 0x00709180 ?GetAt@?$PtrArray@U?$Blob@$0BA@$0A@@exe_y@@@exe_y@@QAEPAU?$Blob@$0BA@$0A@@2@H@Z size=12
template struct PtrArray<Blob<16, 0> >;
// FUNCTION: SpinTires.exe 0x00709190 ?GetAt@?$PtrArray@U?$Blob@$0BA@$00@exe_y@@@exe_y@@QAEPAU?$Blob@$0BA@$00@2@H@Z size=12
template struct PtrArray<Blob<16, 1> >;
// FUNCTION: SpinTires.exe 0x00711a90 ?GetAt@?$PtrArray@U?$Blob@$0BA@$01@exe_y@@@exe_y@@QAEPAU?$Blob@$0BA@$01@2@H@Z size=12
template struct PtrArray<Blob<16, 2> >;
// FUNCTION: SpinTires.exe 0x00711aa0 ?GetAt@?$PtrArray@U?$Blob@$0BA@$02@exe_y@@@exe_y@@QAEPAU?$Blob@$0BA@$02@2@H@Z size=12
template struct PtrArray<Blob<16, 3> >;
// FUNCTION: SpinTires.exe 0x00709130 ?GetAt@?$PtrArray@U?$Blob@$0DA@$0A@@exe_y@@@exe_y@@QAEPAU?$Blob@$0DA@$0A@@2@H@Z size=15
template struct PtrArray<Blob<48, 0> >;
// FUNCTION: SpinTires.exe 0x007091f0 ?GetAt@?$PtrArray@U?$Blob@$0FA@$0A@@exe_y@@@exe_y@@QAEPAU?$Blob@$0FA@$0A@@2@H@Z size=15
template struct PtrArray<Blob<80, 0> >;
// FUNCTION: SpinTires.exe 0x00709200 ?GetAt@?$PtrArray@U?$Blob@$0FA@$00@exe_y@@@exe_y@@QAEPAU?$Blob@$0FA@$00@2@H@Z size=15
template struct PtrArray<Blob<80, 1> >;
// FUNCTION: SpinTires.exe 0x00710410 ?GetAt@?$PtrArray@U?$Blob@$0DI@$0A@@exe_y@@@exe_y@@QAEPAU?$Blob@$0DI@$0A@@2@H@Z size=21
template struct PtrArray<Blob<56, 0> >;
// FUNCTION: SpinTires.exe 0x00718f70 ?GetAt@?$PtrArray@U?$Blob@$0M@$0A@@exe_y@@@exe_y@@QAEPAU?$Blob@$0M@$0A@@2@H@Z size=15
template struct PtrArray<Blob<12, 0> >;
// FUNCTION: SpinTires.exe 0x0071f500 ?GetAt@?$PtrArray@U?$Blob@$01$0A@@exe_y@@@exe_y@@QAEPAU?$Blob@$01$0A@@2@H@Z size=12
template struct PtrArray<Blob<2, 0> >;

// FUNCTION: SpinTires.exe 0x00710380 ?EqualTo@?$CharEq@U?$Blob@$00$0A@@exe_y@@@exe_y@@QBEPA_NPA_ND@Z size=18
template struct CharEq<Blob<1, 0> >;
// FUNCTION: SpinTires.exe 0x007103c0 ?EqualTo@?$CharEq@U?$Blob@$00$00@exe_y@@@exe_y@@QBEPA_NPA_ND@Z size=18
template struct CharEq<Blob<1, 1> >;
// FUNCTION: SpinTires.exe 0x00712df0 ?EqualTo@?$CharEq@U?$Blob@$00$01@exe_y@@@exe_y@@QBEPA_NPA_ND@Z size=18
template struct CharEq<Blob<1, 2> >;
// FUNCTION: SpinTires.exe 0x0070bba0 ?EqualTo@?$CharEq@U?$Blob@$00$02@exe_y@@@exe_y@@QBEPA_NPA_ND@Z size=18
template struct CharEq<Blob<1, 3> >;

// FUNCTION: SpinTires.exe 0x007090a0 ?NotEqualTo@?$CharNe@U?$Blob@$00$0A@@exe_y@@@exe_y@@QBEPA_NPA_ND@Z size=18
template struct CharNe<Blob<1, 0> >;

// FUNCTION: SpinTires.exe 0x00704c20 ?Find@?$IndexList@U?$Blob@$00$0A@@exe_y@@@exe_y@@QBEHPBHHH@Z size=51
template struct IndexList<Blob<1, 0> >;
// FUNCTION: SpinTires.exe 0x00705410 ?Find@?$IndexList@U?$Blob@$01$0A@@exe_y@@@exe_y@@QBEHPBHHH@Z size=51
template struct IndexList<Blob<2, 0> >;

// FUNCTION: SpinTires.exe 0x00704c60 ??$FillArray@H@exe_y@@YAXPAHHPBH@Z size=33
template void FillArray<int>(int* dst, int count, const int* src);
// FUNCTION: SpinTires.exe 0x0070bd80 ??$FillArray@I@exe_y@@YAXPAIHPBI@Z size=33
template void FillArray<unsigned int>(unsigned int* dst, int count, const unsigned int* src);
// FUNCTION: SpinTires.exe 0x0070bdc0 ??$FillArray@J@exe_y@@YAXPAJHPBJ@Z size=33
template void FillArray<long>(long* dst, int count, const long* src);
// FUNCTION: SpinTires.exe 0x00710f60 ??$FillArray@PAX@exe_y@@YAXPAPAXHPBQAX@Z size=33
template void FillArray<void*>(void** dst, int count, void* const* src);

// FUNCTION: SpinTires.exe 0x00705910 ??$AbsF@H@exe_y@@YAMM@Z size=15
template float AbsF<int>(float v);
// FUNCTION: SpinTires.exe 0x007072e0 ??$AbsF@I@exe_y@@YAMM@Z size=15
template float AbsF<unsigned int>(float v);
// FUNCTION: SpinTires.exe 0x0070cb70 ??$AbsF@PAX@exe_y@@YAMM@Z size=15
template float AbsF<void*>(float v);


// ---------------------------------------------------------------------------
// Second batch.
// ---------------------------------------------------------------------------

template <class T>
TAssign<T>* TAssign<T>::Set(T* data, int count, unsigned capacity) {
    m_data = data;
    m_count = count;
    m_capacity = capacity | 0x80000000u;
    return this;
}

// FUNCTION: SpinTires.exe 0x00707240 ?Init@SsoInit16@exe_y@@QAEPAU12@H@Z size=24
SsoInit16* SsoInit16::Init(int count) {
    m_data = m_buf;
    m_count = count;
    m_capacity = 0x80000010u;
    return this;
}

// FUNCTION: SpinTires.exe 0x007154b0 ?Init@SsoInit80@exe_y@@QAEPAU12@H@Z size=24
SsoInit80* SsoInit80::Init(int count) {
    m_data = m_buf;
    m_count = count;
    m_capacity = 0x80000080u;
    return this;
}

// FUNCTION: SpinTires.exe 0x0071bdb0 ?Reset@Vec2A@exe_y@@QAEXXZ size=8
void Vec2A::Reset() {
    m_x = 0.0f;
    m_y = 0.0f;
}

// FUNCTION: SpinTires.exe 0x0071bdc0 ?Reset@Vec2B@exe_y@@QAEPAU12@XZ size=10
Vec2B* Vec2B::Reset() {
    m_x = 0.0f;
    m_y = 0.0f;
    return this;
}

// FUNCTION: SpinTires.exe 0x0071c0d0 ?Reset@Vec2C@exe_y@@QAEPAU12@XZ size=10
Vec2C* Vec2C::Reset() {
    m_x = 0.0f;
    m_y = 0.0f;
    return this;
}

// FUNCTION: SpinTires.exe 0x0071c400 ?Reset@Vec2D@exe_y@@QAEPAU12@XZ size=10
Vec2D* Vec2D::Reset() {
    m_x = 0.0f;
    m_y = 0.0f;
    return this;
}

// FUNCTION: SpinTires.exe 0x00707310 ?SetIndex@IndexState@exe_y@@QAEXH@Z size=49
void IndexState::SetIndex(int index) {
    if (index == m_next)
        return;
    m_next = index + 1;
    m_index = index;
    m_maskHi = (1 << (index + 1)) - 1;
    m_maskLo = (1 << index) - 1;
}

// FUNCTION: SpinTires.exe 0x0071c490 ?Init@TripleAt4@exe_y@@QAEPAU12@XZ size=18
TripleAt4* TripleAt4::Init() {
    m_a = 0;
    m_b = 0;
    m_c = 0x80000000u;
    return this;
}

// FUNCTION: SpinTires.exe 0x0071c410 ?Init@FloatInit@exe_y@@QAEPAU12@XZ size=20
FloatInit* FloatInit::Init() {
    m_20 = g_exe_y_f_c56dc8;
    m_40 = 0.0f;
    m_44 = 0.0f;
    return this;
}

// FUNCTION: SpinTires.exe 0x00711bf0 ?TaggedGet@exe_y@@YAPAHPAPAUTagged@1@@Z size=36
int* TaggedGet(Tagged** pp) {
    Tagged* o = *pp;
    switch (o->m_tag) {
    case 8:
        return o->m_flag == 1 ? o->m_p18 : 0;
    case 10:
        return o->m_p34;
    default:
        return 0;
    }
}

// FUNCTION: SpinTires.exe 0x007103b0 ?Set@ByteSet@exe_y@@QAEXE@Z size=9
void ByteSet::Set(u8 value) {
    m_value = value;
}

// FUNCTION: SpinTires.exe 0x00711480 ?GetAt@Slot16At20@exe_y@@QAEPAU?$Blob@$0BA@$0A@@2@H@Z size=15
Blob<16, 0>* Slot16At20::GetAt(int index) {
    return &m_items[index];
}

// FUNCTION: SpinTires.exe 0x0070be90 ?GetAt@Elem64Holder@exe_y@@QAEPAU?$Blob@$0EA@$0A@@2@H@Z size=16
Blob<64, 0>* Elem64Holder::GetAt(int index) {
    return m_data + index;
}

template <class T>
int __stdcall LessU(const T* a, const T* b) {
    return *a < *b;
}
// FUNCTION: SpinTires.exe 0x007021e0 ??$LessU@I@exe_y@@YGHPBI0@Z size=19
template int __stdcall LessU<unsigned int>(const unsigned int*, const unsigned int*);
// FUNCTION: SpinTires.exe 0x00712e10 ??$LessU@K@exe_y@@YGHPBK0@Z size=19
template int __stdcall LessU<unsigned long>(const unsigned long*, const unsigned long*);

// FUNCTION: SpinTires.exe 0x00707070 ?Set@?$TAssign@U?$Blob@$00$0A@@exe_y@@@exe_y@@QAEPAU12@PAU?$Blob@$00$0A@@2@HI@Z size=31
template struct TAssign<Blob<1, 0> >;
// FUNCTION: SpinTires.exe 0x007070c0 ?Set@?$TAssign@U?$Blob@$01$0A@@exe_y@@@exe_y@@QAEPAU12@PAU?$Blob@$01$0A@@2@HI@Z size=31
template struct TAssign<Blob<2, 0> >;
// FUNCTION: SpinTires.exe 0x0071f520 ?Set@?$TAssign@U?$Blob@$02$0A@@exe_y@@@exe_y@@QAEPAU12@PAU?$Blob@$02$0A@@2@HI@Z size=31
template struct TAssign<Blob<3, 0> >;


// ---------------------------------------------------------------------------
// Third batch.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x007104e0 ?Reset@ResetAt18@exe_y@@QAEPAU12@XZ size=38
ResetAt18* ResetAt18::Reset() {
    m_b11 = 1;
    m_24 = 0;
    m_2c = 0;
    m_30 = 1;
    m_28 = 0;
    m_20 = 0;
    m_34 = -1;
    m_18 = 0;
    return this;
}

// Residue: target `push ecx` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x0070d890 ?ToIndex@ScaleRange@exe_y@@QBEHM@Z size=52
// BLOCKED (FP convention, 37.1%): the target inlines the truncating
// `fnstcw / or 0xC00 / fldcw / fistp / fldcw` sequence; this source calls
// __ftol2_sse.
int ScaleRange::ToIndex(float v) const {
    float f = (v - m_min) / m_scale;
    return (int)f;
}

// FUNCTION: SpinTires.exe 0x0070d840 ?Set@Vec4Abs@exe_y@@QAEXPBM@Z size=69
void Vec4Abs::Set(const float* src) {
    m_x = fabs(src[0]);
    m_y = fabs(src[1]);
    m_z = fabs(src[2]);
    m_w = fabs(src[3]);
}

// FUNCTION: SpinTires.exe 0x00704fa0 ?Scatter@WordList@exe_y@@QBEXPAUByteTable@2@@Z size=48
void WordList::Scatter(ByteTable* table) const {
    for (int i = 0; i < m_count; ++i) {
        table->m_bytes[m_data[i] >> 8] = (u8)m_data[i];
    }
}

// FUNCTION: SpinTires.exe 0x00718fc0 ?Lookup@Grid@exe_y@@QBEHHHH@Z size=49
int Grid::Lookup(int row, int col, int which) const {
    const u8* base = which ? m_rows1 : m_rows0;
    int index = base[(row << 5) + col];
    return m_table[index * 5];
}

// Residue: target `<nop>` vs base `push esi` (register/schedule).
// FUNCTION: SpinTires.exe 0x007191e0 ?EraseAt@Elem12Vec@exe_y@@QAEXH@Z size=65
// BLOCKED (inline/call-set, 46.5%): the target inlines the dword copy loop
// (`dec eax; shr eax, 2; inc eax`); this source calls _memcpy because MSVC 9
// never inlines a variable-size memcpy.
void Elem12Vec::EraseAt(int index) {
    --m_count;
    int bytes = (m_count - index) * 12;
    memmove(&m_data[index], &m_data[index + 1], bytes);
}

// Residue: target `xor cl, cl` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x0071d8f0 ?Init@VtblObjA@exe_y@@QAEPAU12@XZ size=14
// BLOCKED (register, 68.0%): the target clears the byte with
// `xor cl, cl; mov [eax+4], cl`; this source emits `mov byte ptr [eax+4], 0`.
VtblObjA* VtblObjA::Init() {
    char flag = 0;
    m_vtbl = g_exe_y_vtbl_bfaf6c;
    m_flag = flag;
    return this;
}

// Residue: target `fld st, dword ptr [0xc56dc8]` vs base `<nop>` (FP/frame/EH).
// FUNCTION: SpinTires.exe 0x0071d780 ?Init@VtblObjB@exe_y@@QAEPAU12@XZ size=28
// BLOCKED (FP register, 48.6%): the target loads the constant once and keeps
// it on the x87 stack (`flds K ... fsts [eax+0x2c]; fstps [eax+4]`); this source
// reloads it for each store.
VtblObjB* VtblObjB::Init() {
    m_vtbl = g_exe_y_vtbl_bfaf24;
    m_30 = 0;
    m_04 = m_2c = g_exe_y_f_c56dc8;
    return this;
}

// Residue: target `fld st, dword ptr [0xc56dc8]` vs base `<nop>` (FP/frame/EH).
// FUNCTION: SpinTires.exe 0x0071d970 ?Init@VtblObjC@exe_y@@QAEPAU12@XZ size=25
// BLOCKED (FP register, 48.6%): same reload-vs-keep difference as VtblObjB.
VtblObjC* VtblObjC::Init() {
    m_vtbl = g_exe_y_vtbl_bfaf7c;
    m_08 = 0;
    m_04 = m_2c = g_exe_y_f_c56dc8;
    return this;
}


// ---------------------------------------------------------------------------
// Fourth batch: vtable stores (data addresses pinned by // RELOC: lines).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x007031e0 ?Set@VtblSet5@exe_y@@QAEXXZ size=35
// RELOC: 0x3 DIR32 _g_exe_y_vtbl_bf64e0
// RELOC: 0xa DIR32 _g_exe_y_vtbl_bf6500
// RELOC: 0x11 DIR32 _g_exe_y_vtbl_bf64ec
// RELOC: 0x18 DIR32 _g_exe_y_vtbl_bf64d4
// RELOC: 0x1e DIR32 _g_exe_y_vtbl_bece58
void VtblSet5::Set() {
    m_14 = &g_exe_y_vtbl_bf64e0;
    m_10 = &g_exe_y_vtbl_bf6500;
    m_0C = &g_exe_y_vtbl_bf64ec;
    m_08 = &g_exe_y_vtbl_bf64d4;
    m_00 = &g_exe_y_vtbl_bece58;
}

// FUNCTION: SpinTires.exe 0x0070a590 ?Set@VtblSet1A@exe_y@@QAEPAU12@H@Z size=11
// RELOC: 0x4 DIR32 _g_exe_y_vtbl_bfaaac
VtblSet1A* VtblSet1A::Set(int value) {
    m_vtbl = &g_exe_y_vtbl_bfaaac;
    return this;
}

// FUNCTION: SpinTires.exe 0x0070a720 ?Set@VtblSet1B@exe_y@@QAEPAU12@H@Z size=11
// RELOC: 0x4 DIR32 _g_exe_y_vtbl_bfab14
VtblSet1B* VtblSet1B::Set(int value) {
    m_vtbl = &g_exe_y_vtbl_bfab14;
    return this;
}

// FUNCTION: SpinTires.exe 0x00710740 ?Set@VtblSet1C@exe_y@@QAEPAU12@H@Z size=11
// RELOC: 0x4 DIR32 _g_exe_y_vtbl_bfab84
VtblSet1C* VtblSet1C::Set(int value) {
    m_vtbl = &g_exe_y_vtbl_bfab84;
    return this;
}


// FUNCTION: SpinTires.exe 0x0071bdd0 ?Init@VtblObjD@exe_y@@QAEPAU12@H@Z size=27
// RELOC: 0x11 DIR32 _g_exe_y_vtbl_bfaeb0
VtblObjD* VtblObjD::Init(int v) {
    short one = 1;
    m_w6 = one;
    m_vtbl = &g_exe_y_vtbl_bfaeb0;
    m_08 = v;
    return this;
}

// FUNCTION: SpinTires.exe 0x0071f5b0 ?Init@VtblObjE@exe_y@@QAEPAU12@H@Z size=27
// RELOC: 0x14 DIR32 _g_exe_y_vtbl_bfb128
VtblObjE* VtblObjE::Init(int v) {
    short one = 1;
    m_w6 = one;
    m_08 = v;
    m_vtbl = &g_exe_y_vtbl_bfb128;
    return this;
}

// FUNCTION: SpinTires.exe 0x0071bee0 ?Init@VtblObjF@exe_y@@QAEPAU12@H@Z size=38
// RELOC: 0x18 DIR32 _g_exe_y_vtbl_bfaed8
VtblObjF* VtblObjF::Init(int v) {
    short one = 1;
    m_w6 = one;
    m_08 = 2;
    m_vtbl = &g_exe_y_vtbl_bfaed8;
    m_0C = v;
    m_10 = 0;
    return this;
}

// FUNCTION: SpinTires.exe 0x0070e870 ?Init@VtblObjG@exe_y@@QAEPAU12@XZ size=43
// RELOC: 0x19 DIR32 _g_exe_y_vtbl_bf63d4
VtblObjG* VtblObjG::Init() {
    short one = 1;
    m_w6 = one;
    int zero = 0;
    m_08 = zero;
    m_0C = 0xD;
    m_vtbl = &g_exe_y_vtbl_bf63d4;
    m_10 = zero;
    m_14 = zero;
    m_18 = 0x80000000u;
    return this;
}


// FUNCTION: SpinTires.exe 0x007020a0 ?InitTableA@exe_y@@YAXPAUObjTableA@1@@Z size=81
// RELOC: 0x8 DIR32 _FUN_006fce30
// RELOC: 0xf DIR32 _FUN_00701950
// RELOC: 0x1c DIR32 _FUN_00701cd0
// RELOC: 0x23 DIR32 _FUN_006fe690
// RELOC: 0x33 DIR32 _FUN_006fd290
// RELOC: 0x3a DIR32 _FUN_006fd220
// RELOC: 0x41 DIR32 _FUN_006fd240
// RELOC: 0x48 DIR32 _FUN_006fc8c0
void InitTableA(ObjTableA* p) {
    p->m_00 = (void*)&FUN_006fce30;
    p->m_28 = (void*)&FUN_00701950;
    p->m_24 = 0;
    p->m_08 = 0;
    p->m_2C = (void*)&FUN_00701cd0;
    p->m_30 = (void*)&FUN_006fe690;
    p->m_0C = 0;
    p->m_10 = 0;
    p->m_14 = 0;
    p->m_18 = (void*)&FUN_006fd290;
    p->m_1C = (void*)&FUN_006fd220;
    p->m_20 = (void*)&FUN_006fd240;
    p->m_04 = (void*)&FUN_006fc8c0;
    p->m_34 = 1;
}

// FUNCTION: SpinTires.exe 0x00712c50 ?InitTableB@exe_y@@YAXPAUObjTableA@1@@Z size=81
// RELOC: 0x8 DIR32 _FUN_006fce30
// RELOC: 0xf DIR32 _FUN_00712890
// RELOC: 0x1c DIR32 _FUN_00712a20
// RELOC: 0x23 DIR32 _FUN_00711c20
// RELOC: 0x33 DIR32 _FUN_00711b40
// RELOC: 0x3a DIR32 _FUN_00711ba0
// RELOC: 0x41 DIR32 _FUN_00711bc0
// RELOC: 0x48 DIR32 _FUN_006fc8c0
void InitTableB(ObjTableA* p) {
    p->m_00 = (void*)&FUN_006fce30;
    p->m_28 = (void*)&FUN_00712890;
    p->m_24 = 0;
    p->m_08 = 0;
    p->m_2C = (void*)&FUN_00712a20;
    p->m_30 = (void*)&FUN_00711c20;
    p->m_0C = 0;
    p->m_10 = 0;
    p->m_14 = 0;
    p->m_18 = (void*)&FUN_00711b40;
    p->m_1C = (void*)&FUN_00711ba0;
    p->m_20 = (void*)&FUN_00711bc0;
    p->m_04 = (void*)&FUN_006fc8c0;
    p->m_34 = 1;
}

// FUNCTION: SpinTires.exe 0x0071edc0 ?InitTableC@exe_y@@YAXPAUObjTableB@1@@Z size=40
// RELOC: 0x6 DIR32 _FUN_0071ed80
// RELOC: 0xd DIR32 _FUN_0071da40
// RELOC: 0x14 DIR32 _FUN_0071da80
// RELOC: 0x1b DIR32 _FUN_0071dac0
void InitTableC(ObjTableB* p) {
    p->m_00 = (void*)&FUN_0071ed80;
    p->m_04 = (void*)&FUN_0071da40;
    p->m_08 = (void*)&FUN_0071da80;
    p->m_0C = (void*)&FUN_0071dac0;
    p->m_10 = 0;
    p->m_11 = 1;
}

// FUNCTION: SpinTires.exe 0x0071ee40 ?InitTableD@exe_y@@YAXPAUObjTableB@1@@Z size=40
// RELOC: 0x8 DIR32 _FUN_0071edf0
// RELOC: 0xf DIR32 _FUN_00734b00
// RELOC: 0x16 DIR32 _FUN_007346a0
// RELOC: 0x1d DIR32 _FUN_007348d0
void InitTableD(ObjTableB* p) {
    u8 one = 1;
    p->m_00 = (void*)&FUN_0071edf0;
    p->m_04 = (void*)&FUN_00734b00;
    p->m_08 = (void*)&FUN_007346a0;
    p->m_0C = (void*)&FUN_007348d0;
    p->m_10 = one;
    p->m_11 = one;
}


// FUNCTION: SpinTires.exe 0x0070c700 ?Init@VtblObjH@exe_y@@QAEPAU12@XZ size=52
// RELOC: 0x4 DIR32 _g_exe_y_vtbl_bfaaac
VtblObjH* VtblObjH::Init() {
    m_vtbl = &g_exe_y_vtbl_bfaaac;
    short one = 1;
    m_w6 = one;
    m_arr0.Init();
    m_arr1.Init();
    m_arr2.Init();
    return this;
}

// FUNCTION: SpinTires.exe 0x0070c8e0 ?Init@VtblObjI@exe_y@@QAEPAU12@XZ size=97
// RELOC: 0x4 DIR32 _g_exe_y_vtbl_bfab14
VtblObjI* VtblObjI::Init() {
    m_vtbl = &g_exe_y_vtbl_bfab14;
    short one = 1;
    m_w6 = one;
    m_arr0.Init();
    m_arr1.Init();
    m_arr2.Init();
    m_arr3.Init();
    m_arr4.Init();
    m_arr5.Init();
    m_arr6.Init();
    m_arr7.Init();
    return this;
}

// FUNCTION: SpinTires.exe 0x00711210 ?Init@VtblObjJ@exe_y@@QAEPAU12@XZ size=79
// RELOC: 0x4 DIR32 _g_exe_y_vtbl_bfab84
VtblObjJ* VtblObjJ::Init() {
    m_vtbl = &g_exe_y_vtbl_bfab84;
    short one = 1;
    m_w6 = one;
    m_arr0.Init();
    m_arr1.Init();
    m_arr2.Init();
    m_arr3.Init();
    m_arr4.Init();
    m_arr5.Init();
    return this;
}


// FUNCTION: SpinTires.exe 0x007095e0 ?Set@TripleSet@exe_y@@QAEXHHH@Z size=23
void TripleSet::Set(int a, int b, int c) {
    m_a = a;
    m_b = b;
    m_c = c;
}

// Residue: target `mov [eax], ax` vs base `mov [eax+0x6], cx` (referent).
// FUNCTION: SpinTires.exe 0x007054f0 ?Init@VtblSet2@exe_y@@QAEPAU12@XZ size=50
// BLOCKED (dead-store, 65.3%): the target keeps both vtable stores at +0x08
// (two inlined base initializers); this source's first `mov [eax+8], 0xbf7f18`
// is eliminated as dead.
// RELOC: 0x9 DIR32 _g_exe_y_vtbl_bf7f18
// RELOC: 0xf DIR32 _g_exe_y_vtbl_bf81a0
// RELOC: 0x15 DIR32 _g_exe_y_vtbl_bf8190
VtblSet2* VtblSet2::Init() {
    short one = 1;
    m_w6 = one;
    m_08 = &g_exe_y_vtbl_bf7f18;
    int zero = 0;
    m_00 = &g_exe_y_vtbl_bf81a0;
    m_08 = &g_exe_y_vtbl_bf8190;
    m_0C = zero;
    m_10 = zero;
    m_14 = 0x80000000u;
    m_18 = zero;
    return this;
}


// FUNCTION: SpinTires.exe 0x0071bc00 ?InitTableE@exe_y@@YAXPAUObjTableA@1@@Z size=85
// RELOC: 0x6 DIR32 _FUN_0071b650
// RELOC: 0xd DIR32 _FUN_0071b7c0
// RELOC: 0x14 DIR32 _FUN_0071b780
// RELOC: 0x1b DIR32 _FUN_0071b6b0
// RELOC: 0x22 DIR32 _FUN_0071b6c0
// RELOC: 0x29 DIR32 _FUN_0071b6e0
// RELOC: 0x30 DIR32 _FUN_0071b700
// RELOC: 0x37 DIR32 _FUN_0071b720
// RELOC: 0x3e DIR32 _FUN_0071b600
// RELOC: 0x45 DIR32 _FUN_0071b620
// RELOC: 0x4c DIR32 _FUN_0071b680
void InitTableE(ObjTableA* p) {
    p->m_00 = (void*)&FUN_0071b650;
    p->m_28 = (void*)&FUN_0071b7c0;
    p->m_24 = (void*)&FUN_0071b780;
    p->m_08 = (void*)&FUN_0071b6b0;
    p->m_0C = (void*)&FUN_0071b6c0;
    p->m_10 = (void*)&FUN_0071b6e0;
    p->m_14 = (void*)&FUN_0071b700;
    p->m_18 = (void*)&FUN_0071b720;
    p->m_1C = (void*)&FUN_0071b600;
    p->m_20 = (void*)&FUN_0071b620;
    p->m_04 = (void*)&FUN_0071b680;
    p->m_34 = 1;
}

}  // namespace exe_y
