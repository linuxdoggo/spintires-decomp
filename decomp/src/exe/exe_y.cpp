#include "exe/exe_y.h"
#include "exe/wave38_shrink.h"
#include "exe/wave38_tls2.h"
#include "exe/hk_symmetric_agent.h"
#include "exe/hk_ray_w38.h"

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
extern "C" u32 g_exe_y_vtbl_bf65d4;
extern "C" u32 g_exe_y_vtbl_bf661c;
extern "C" u32 g_exe_y_vtbl_bfad7c;
extern "C" u32 g_exe_y_vtbl_bfadb4;
extern "C" u32 g_exe_y_vtbl_bfadec;
extern "C" u32 g_exe_y_vtbl_bfae24;
extern "C" u32 g_exe_y_vtbl_bfae5c;
extern "C" u32 g_exe_y_vtbl_bf661c;
extern "C" u32 g_exe_y_vtbl_bfac5c;
extern "C" u32 g_exe_y_vtbl_bfac94;
extern "C" u32 g_exe_y_vtbl_bfaccc;
extern "C" u32 g_exe_y_vtbl_bfad04;
extern "C" u32 g_exe_y_vtbl_bfafc4;
extern "C" u32 g_exe_y_vtbl_bfb038;
extern "C" u32 g_exe_y_vtbl_bfb0b8;
extern "C" u32 g_exe_y_vtbl_bfb0f0;
extern "C" u32 g_exe_y_vtbl_bf664c;
extern "C" u32 g_exe_y_vtbl_bf662c;
extern "C" u32 g_exe_y_vtbl_bfa1bc;
extern "C" u32 g_exe_y_vtbl_bfa19c;
extern "C" u32 g_exe_y_vtbl_bfaf34;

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

struct __declspec(novtable) VtblSet2Base0 {
    virtual void f0();
    s16 m_w4;
    s16 m_w6;
    VtblSet2Base0() : m_w6(1) {}
};
struct VtblSet2Base1 {
    virtual void f1();
    VtblSet2Base1() {}
};
struct VtblSet2MI : VtblSet2Base0, VtblSet2Base1 {
    int m_0C;
    int m_10;
    unsigned int m_14;
    int m_18;
    VtblSet2MI();
    virtual void f0();
    virtual void f1();
};
DECOMP_SIZE_ASSERT(VtblSet2MI, 0x1c);
DECOMP_OFFSET_ASSERT(VtblSet2MI, m_w6, 0x06);
DECOMP_OFFSET_ASSERT(VtblSet2MI, m_0C, 0x0c);
DECOMP_OFFSET_ASSERT(VtblSet2MI, m_10, 0x10);
DECOMP_OFFSET_ASSERT(VtblSet2MI, m_14, 0x14);
DECOMP_OFFSET_ASSERT(VtblSet2MI, m_18, 0x18);

// FUNCTION: SpinTires.exe 0x007054f0 ??0VtblSet2MI@exe_y@@QAE@XZ size=50
// RELOC: 0x0e DIR32 ??_7VtblSet2Base1@exe_y@@6B@
// RELOC: 0x16 DIR32 ??_7VtblSet2MI@exe_y@@6BVtblSet2Base0@1@@
// RELOC: 0x1d DIR32 ??_7VtblSet2MI@exe_y@@6BVtblSet2Base1@1@@
VtblSet2MI::VtblSet2MI() : m_0C(0), m_10(0), m_14(0x80000000u), m_18(0) {}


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


// FUNCTION: SpinTires.exe 0x007021a0 @Y007021a0@4 size=3
extern "C" int* __fastcall Y007021a0(void* self) { return *(int**)self; }

// FUNCTION: SpinTires.exe 0x007021b0 @Y007021b0@4 size=3
extern "C" int* __fastcall Y007021b0(void* self) { return *(int**)self; }

// FUNCTION: SpinTires.exe 0x007021c0 @Y007021c0@4 size=3
extern "C" void* __fastcall Y007021c0(void* self) { return self; }

// FUNCTION: SpinTires.exe 0x007021d0 @Y007021d0@4 size=3
extern "C" int* __fastcall Y007021d0(void* self) { return *(int**)self; }

// FUNCTION: SpinTires.exe 0x007022e0 @Y007022e0@4 size=3
extern "C" void* __fastcall Y007022e0(void* self) { return self; }

// FUNCTION: SpinTires.exe 0x00703210 @Y00703210@4 size=4
extern "C" int* __fastcall Y00703210(void* self) { return *(int**)((char*)self + 0x10); }

// FUNCTION: SpinTires.exe 0x00703220 @Y00703220@4 size=4
extern "C" int* __fastcall Y00703220(void* self) { return *(int**)((char*)self + 0x18); }

// FUNCTION: SpinTires.exe 0x00703230 @Y00703230@4 size=4
extern "C" void* __fastcall Y00703230(void* self) { return (char*)self + 0x14; }

// FUNCTION: SpinTires.exe 0x00703440 @Y00703440@4 size=4
extern "C" int* __fastcall Y00703440(void* self) { return *(int**)((char*)self + 0x14); }

// FUNCTION: SpinTires.exe 0x00703450 @Y00703450@4 size=4
extern "C" void* __fastcall Y00703450(void* self) { return (char*)self + 0x10; }

// FUNCTION: SpinTires.exe 0x00703b40 @Y00703b40@4 size=4
extern "C" int* __fastcall Y00703b40(void* self) { return *(int**)((char*)self + 0x10); }

// FUNCTION: SpinTires.exe 0x00703bb0 @Y00703bb0@4 size=4
extern "C" int* __fastcall Y00703bb0(void* self) { return *(int**)((char*)self + 0x10); }

// FUNCTION: SpinTires.exe 0x00704760 @Y00704760@4 size=4
extern "C" void* __fastcall Y00704760(void* self) { return (char*)self + 0x30; }

// FUNCTION: SpinTires.exe 0x00704c10 @Y00704c10@4 size=4
extern "C" int* __fastcall Y00704c10(void* self) { return *(int**)((char*)self + 0x4); }

// FUNCTION: SpinTires.exe 0x00704ee0 _Y00704ee0 size=5
extern "C" char Y00704ee0(char c) { return c; }

// FUNCTION: SpinTires.exe 0x00705920 @Y00705920@4 size=4
extern "C" unsigned char __fastcall Y00705920(void* self) { return *((unsigned char*)self + 0x40); }

// FUNCTION: SpinTires.exe 0x00705930 @Y00705930@4 size=3
extern "C" int __fastcall Y00705930(void*) { return 0; }

// FUNCTION: SpinTires.exe 0x00705940 _Y00705940@4 size=5
extern "C" int __stdcall Y00705940(int) { return 0; }

// FUNCTION: SpinTires.exe 0x00705dd0 @Y00705dd0@4 size=4
extern "C" int* __fastcall Y00705dd0(void* self) { return *(int**)((char*)self + 0x34); }

// FUNCTION: SpinTires.exe 0x007066b0 @Y007066b0@4 size=4
extern "C" int* __fastcall Y007066b0(void* self) { return *(int**)((char*)self + 0x4); }

// FUNCTION: SpinTires.exe 0x007066c0 @Y007066c0@4 size=1
extern "C" void __fastcall Y007066c0(void*) {}

// FUNCTION: SpinTires.exe 0x007066d0 @Y007066d0@4 size=5
extern "C" int __fastcall Y007066d0(void* self) { return *(unsigned short*)((char*)self + 0xc); }

// FUNCTION: SpinTires.exe 0x00706840 _Y00706840@12 size=3
extern "C" void __stdcall Y00706840(int, int, int) {}

// FUNCTION: SpinTires.exe 0x00706850 _Y00706850@12 size=10
extern "C" char* __stdcall Y00706850(char* p, int, int) { *p = 0; return p; }

// FUNCTION: SpinTires.exe 0x00707060 @Y00707060@4 size=4
extern "C" int* __fastcall Y00707060(void* self) { return *(int**)((char*)self + 0x4); }

// FUNCTION: SpinTires.exe 0x00707090 @Y00707090@4 size=1
extern "C" void __fastcall Y00707090(void*) {}

// FUNCTION: SpinTires.exe 0x00707300 _Y00707300@8 size=8
extern "C" int __stdcall Y00707300(int, int) { return 0xe0; }

// FUNCTION: SpinTires.exe 0x007090c0 @Y007090c0@4 size=3
extern "C" void* __fastcall Y007090c0(void* self) { return self; }

// FUNCTION: SpinTires.exe 0x007090d0 @Y007090d0@4 size=4
extern "C" int __fastcall Y007090d0(void* self) { return *(unsigned char*)self; }

// FUNCTION: SpinTires.exe 0x007090e0 @Y007090e0@12 size=5
extern "C" void* __fastcall Y007090e0(void* self, int, int) { return self; }

// FUNCTION: SpinTires.exe 0x007090f0 @Y007090f0@12 size=5
extern "C" void* __fastcall Y007090f0(void* self, int, int) { return self; }

// FUNCTION: SpinTires.exe 0x00709100 @Y00709100@12 size=5
extern "C" void* __fastcall Y00709100(void* self, int, int) { return self; }

// FUNCTION: SpinTires.exe 0x00709110 @Y00709110@12 size=5
extern "C" void* __fastcall Y00709110(void* self, int, int) { return self; }

// FUNCTION: SpinTires.exe 0x00709120 @Y00709120@12 size=5
extern "C" void* __fastcall Y00709120(void* self, int, int) { return self; }

// FUNCTION: SpinTires.exe 0x00709140 @Y00709140@4 size=3
extern "C" int* __fastcall Y00709140(void* self) { return *(int**)self; }

// FUNCTION: SpinTires.exe 0x00709170 @Y00709170@4 size=1
extern "C" void __fastcall Y00709170(void*) {}

// FUNCTION: SpinTires.exe 0x007091a0 @Y007091a0@4 size=4
extern "C" int* __fastcall Y007091a0(void* self) { return *(int**)((char*)self + 0x4); }

// FUNCTION: SpinTires.exe 0x007091b0 @Y007091b0@4 size=3
extern "C" int* __fastcall Y007091b0(void* self) { return *(int**)self; }

// FUNCTION: SpinTires.exe 0x007091e0 @Y007091e0@4 size=1
extern "C" void __fastcall Y007091e0(void*) {}

// FUNCTION: SpinTires.exe 0x00709210 @Y00709210@4 size=4
extern "C" int* __fastcall Y00709210(void* self) { return *(int**)((char*)self + 0x4); }

// FUNCTION: SpinTires.exe 0x00709220 @Y00709220@4 size=3
extern "C" int* __fastcall Y00709220(void* self) { return *(int**)self; }

// FUNCTION: SpinTires.exe 0x00709250 @Y00709250@4 size=1
extern "C" void __fastcall Y00709250(void*) {}

// FUNCTION: SpinTires.exe 0x00709280 @Y00709280@4 size=4
extern "C" int* __fastcall Y00709280(void* self) { return *(int**)((char*)self + 0x4); }

// FUNCTION: SpinTires.exe 0x007092b0 @Y007092b0@4 size=1
extern "C" void __fastcall Y007092b0(void*) {}

// FUNCTION: SpinTires.exe 0x007092c0 @Y007092c0@4 size=4
extern "C" int* __fastcall Y007092c0(void* self) { return *(int**)((char*)self + 0x4); }

// FUNCTION: SpinTires.exe 0x007092d0 @Y007092d0@4 size=3
extern "C" int* __fastcall Y007092d0(void* self) { return *(int**)self; }

// FUNCTION: SpinTires.exe 0x007093b0 @Y007093b0@4 size=1
extern "C" void __fastcall Y007093b0(void*) {}

// FUNCTION: SpinTires.exe 0x00709500 @Y00709500@12 size=5
extern "C" void* __fastcall Y00709500(void* self, int, int) { return self; }

// FUNCTION: SpinTires.exe 0x00709530 @Y00709530@12 size=5
extern "C" void* __fastcall Y00709530(void* self, int, int) { return self; }

// FUNCTION: SpinTires.exe 0x00709560 @Y00709560@12 size=5
extern "C" void* __fastcall Y00709560(void* self, int, int) { return self; }

// FUNCTION: SpinTires.exe 0x00709590 @Y00709590@12 size=5
extern "C" void* __fastcall Y00709590(void* self, int, int) { return self; }

// FUNCTION: SpinTires.exe 0x007095c0 @Y007095c0@12 size=5
extern "C" void* __fastcall Y007095c0(void* self, int, int) { return self; }

// FUNCTION: SpinTires.exe 0x00709fe0 @Y00709fe0@4 size=3
extern "C" int __fastcall Y00709fe0(void*) { return 0; }

// FUNCTION: SpinTires.exe 0x0070a520 _Y0070a520 size=5
extern "C" int Y0070a520(int, int b) { return b; }

// FUNCTION: SpinTires.exe 0x0070bb60 _Y0070bb60 size=5
extern "C" int Y0070bb60(int, int b) { return b; }

// FUNCTION: SpinTires.exe 0x0070bb90 @Y0070bb90@4 size=3
extern "C" void* __fastcall Y0070bb90(void* self) { return self; }

// FUNCTION: SpinTires.exe 0x0070bbc0 @Y0070bbc0@12 size=5
extern "C" void* __fastcall Y0070bbc0(void* self, int, int) { return self; }

// FUNCTION: SpinTires.exe 0x0070bbd0 @Y0070bbd0@12 size=5
extern "C" void* __fastcall Y0070bbd0(void* self, int, int) { return self; }

// FUNCTION: SpinTires.exe 0x0070bbe0 @Y0070bbe0@12 size=5
extern "C" void* __fastcall Y0070bbe0(void* self, int, int) { return self; }

// FUNCTION: SpinTires.exe 0x0070bc30 @Y0070bc30@4 size=1
extern "C" void __fastcall Y0070bc30(void*) {}

// FUNCTION: SpinTires.exe 0x0070bc40 @Y0070bc40@4 size=3
extern "C" int* __fastcall Y0070bc40(void* self) { return *(int**)self; }

// FUNCTION: SpinTires.exe 0x0070bc70 @Y0070bc70@4 size=1
extern "C" void __fastcall Y0070bc70(void*) {}

// FUNCTION: SpinTires.exe 0x0070bca0 @Y0070bca0@4 size=4
extern "C" int* __fastcall Y0070bca0(void* self) { return *(int**)((char*)self + 0x4); }

// FUNCTION: SpinTires.exe 0x0070bcd0 @Y0070bcd0@4 size=1
extern "C" void __fastcall Y0070bcd0(void*) {}

// FUNCTION: SpinTires.exe 0x0070bd00 @Y0070bd00@4 size=4
extern "C" int* __fastcall Y0070bd00(void* self) { return *(int**)((char*)self + 0x4); }

// FUNCTION: SpinTires.exe 0x0070bd20 @Y0070bd20@4 size=1
extern "C" void __fastcall Y0070bd20(void*) {}

// FUNCTION: SpinTires.exe 0x0070be60 @Y0070be60@4 size=1
extern "C" void __fastcall Y0070be60(void*) {}

// FUNCTION: SpinTires.exe 0x0070be70 @Y0070be70@4 size=1
extern "C" void __fastcall Y0070be70(void*) {}

// FUNCTION: SpinTires.exe 0x0070be80 @Y0070be80@4 size=1
extern "C" void __fastcall Y0070be80(void*) {}

// FUNCTION: SpinTires.exe 0x0070bf20 @Y0070bf20@12 size=5
extern "C" void* __fastcall Y0070bf20(void* self, int, int) { return self; }

// FUNCTION: SpinTires.exe 0x0070bf50 @Y0070bf50@12 size=5
extern "C" void* __fastcall Y0070bf50(void* self, int, int) { return self; }

// FUNCTION: SpinTires.exe 0x0070bf80 @Y0070bf80@12 size=5
extern "C" void* __fastcall Y0070bf80(void* self, int, int) { return self; }

// FUNCTION: SpinTires.exe 0x0070f1d0 @Y0070f1d0@4 size=4
extern "C" int* __fastcall Y0070f1d0(void* self) { return *(int**)((char*)self + 0x4); }

// FUNCTION: SpinTires.exe 0x0070fbe0 _Y0070fbe0@4 size=3
extern "C" void __stdcall Y0070fbe0(int) {}

// FUNCTION: SpinTires.exe 0x00710370 @Y00710370@4 size=3
extern "C" void* __fastcall Y00710370(void* self) { return self; }

// FUNCTION: SpinTires.exe 0x007103a0 @Y007103a0@4 size=3
extern "C" void* __fastcall Y007103a0(void* self) { return self; }

// FUNCTION: SpinTires.exe 0x007103e0 @Y007103e0@12 size=5
extern "C" void* __fastcall Y007103e0(void* self, int, int) { return self; }

// FUNCTION: SpinTires.exe 0x00710530 @Y00710530@12 size=5
extern "C" void* __fastcall Y00710530(void* self, int, int) { return self; }

// FUNCTION: SpinTires.exe 0x00710700 @Y00710700@4 size=4
extern "C" int* __fastcall Y00710700(void* self) { return *(int**)((char*)self + 0x30); }

// FUNCTION: SpinTires.exe 0x00710710 @Y00710710@4 size=4
extern "C" float __fastcall Y00710710(void* self) { return *(float*)((char*)self + 0x50); }

// FUNCTION: SpinTires.exe 0x00710ee0 @Y00710ee0@12 size=5
extern "C" void* __fastcall Y00710ee0(void* self, int, int) { return self; }

// FUNCTION: SpinTires.exe 0x00710f10 @Y00710f10@4 size=1
extern "C" void __fastcall Y00710f10(void*) {}

// FUNCTION: SpinTires.exe 0x00710f40 @Y00710f40@4 size=4
extern "C" int* __fastcall Y00710f40(void* self) { return *(int**)((char*)self + 0x4); }

// FUNCTION: SpinTires.exe 0x00710fb0 @Y00710fb0@4 size=1
extern "C" void __fastcall Y00710fb0(void*) {}

// FUNCTION: SpinTires.exe 0x00711010 @Y00711010@12 size=5
extern "C" void* __fastcall Y00711010(void* self, int, int) { return self; }

// FUNCTION: SpinTires.exe 0x00711ab0 @Y00711ab0@4 size=4
extern "C" int* __fastcall Y00711ab0(void* self) { return *(int**)((char*)self + 0x4); }

// FUNCTION: SpinTires.exe 0x007146a0 @Y007146a0@4 size=3
extern "C" int* __fastcall Y007146a0(void* self) { return *(int**)self; }

// FUNCTION: SpinTires.exe 0x007146b0 @Y007146b0@4 size=1
extern "C" void __fastcall Y007146b0(void*) {}

// FUNCTION: SpinTires.exe 0x007146f0 @Y007146f0@4 size=1
extern "C" void __fastcall Y007146f0(void*) {}

// FUNCTION: SpinTires.exe 0x00716130 @Y00716130@4 size=3
extern "C" void* __fastcall Y00716130(void* self) { return self; }

// FUNCTION: SpinTires.exe 0x00716140 @Y00716140@4 size=1
extern "C" void __fastcall Y00716140(void*) {}

// FUNCTION: SpinTires.exe 0x00716150 @Y00716150@4 size=1
extern "C" void __fastcall Y00716150(void*) {}

// FUNCTION: SpinTires.exe 0x00716190 @Y00716190@4 size=1
extern "C" void __fastcall Y00716190(void*) {}

// FUNCTION: SpinTires.exe 0x00716ba0 @Y00716ba0@4 size=3
extern "C" void* __fastcall Y00716ba0(void* self) { return self; }

// FUNCTION: SpinTires.exe 0x00718f40 @Y00718f40@4 size=3
extern "C" int* __fastcall Y00718f40(void* self) { return *(int**)self; }

// FUNCTION: SpinTires.exe 0x00718f80 @Y00718f80@4 size=4
extern "C" int* __fastcall Y00718f80(void* self) { return *(int**)((char*)self + 0x4); }

// FUNCTION: SpinTires.exe 0x00718f90 @Y00718f90@4 size=3
extern "C" int* __fastcall Y00718f90(void* self) { return *(int**)self; }

// FUNCTION: SpinTires.exe 0x00719060 @Y00719060@4 size=1
extern "C" void __fastcall Y00719060(void*) {}

// FUNCTION: SpinTires.exe 0x0071bd00 @Y0071bd00@4 size=7
extern "C" void __fastcall Y0071bd00(void** self) { *self = 0; }

// FUNCTION: SpinTires.exe 0x0071bd10 _Y0071bd10 size=5
extern "C" int Y0071bd10(int, int b) { return b; }

// FUNCTION: SpinTires.exe 0x0071bd40 _Y0071bd40 size=5
extern "C" int Y0071bd40(int, int b) { return b; }

// FUNCTION: SpinTires.exe 0x0071bd50 @Y0071bd50@4 size=3
extern "C" void* __fastcall Y0071bd50(void* self) { return self; }

// FUNCTION: SpinTires.exe 0x0071bd70 @Y0071bd70@4 size=3
extern "C" void* __fastcall Y0071bd70(void* self) { return self; }

// FUNCTION: SpinTires.exe 0x0071bda0 @Y0071bda0@4 size=4
extern "C" float __fastcall Y0071bda0(void* self) { return *(float*)((char*)self + 0x4c); }

// FUNCTION: SpinTires.exe 0x0071bdf0 @Y0071bdf0@4 size=1
extern "C" void __fastcall Y0071bdf0(void*) {}

// FUNCTION: SpinTires.exe 0x0071be00 @Y0071be00@4 size=7
// RELOC: 0x2 DIR32 _g_exe_y_vtbl_bece58
extern "C" void __fastcall Y0071be00(void** self) { *self = &g_exe_y_vtbl_bece58; }

// FUNCTION: SpinTires.exe 0x0071be60 @Y0071be60@4 size=3
extern "C" void* __fastcall Y0071be60(void* self) { return self; }

// FUNCTION: SpinTires.exe 0x0071bf20 _Y0071bf20 size=5
extern "C" int Y0071bf20(int, int b) { return b; }

// FUNCTION: SpinTires.exe 0x0071c000 @Y0071c000@4 size=7
// RELOC: 0x2 DIR32 _g_exe_y_vtbl_bece58
extern "C" void __fastcall Y0071c000(void** self) { *self = &g_exe_y_vtbl_bece58; }

// FUNCTION: SpinTires.exe 0x0071c050 @Y0071c050@4 size=3
extern "C" void* __fastcall Y0071c050(void* self) { return self; }

// FUNCTION: SpinTires.exe 0x0071d700 @Y0071d700@4 size=4
extern "C" void* __fastcall Y0071d700(void* self) { return (char*)self + 0x10; }

// FUNCTION: SpinTires.exe 0x0071d710 @Y0071d710@4 size=4
extern "C" void* __fastcall Y0071d710(void* self) { return (char*)self + 0x30; }

// FUNCTION: SpinTires.exe 0x0071d730 @Y0071d730@4 size=4
extern "C" float __fastcall Y0071d730(void* self) { return *(float*)((char*)self + 0x1c); }

// FUNCTION: SpinTires.exe 0x0071d7d0 @Y0071d7d0@4 size=7
// RELOC: 0x2 DIR32 _g_exe_y_vtbl_bf65d4
extern "C" void __fastcall Y0071d7d0(void** self) { *self = &g_exe_y_vtbl_bf65d4; }

// FUNCTION: SpinTires.exe 0x0071d7e0 @Y0071d7e0@4 size=7
// RELOC: 0x2 DIR32 _g_exe_y_vtbl_bece58
extern "C" void __fastcall Y0071d7e0(void** self) { *self = &g_exe_y_vtbl_bece58; }

// FUNCTION: SpinTires.exe 0x0071d7f0 @Y0071d7f0@4 size=7
// RELOC: 0x2 DIR32 _g_exe_y_vtbl_bece58
extern "C" void __fastcall Y0071d7f0(void** self) { *self = &g_exe_y_vtbl_bece58; }

// FUNCTION: SpinTires.exe 0x0071d800 @Y0071d800@4 size=7
// RELOC: 0x2 DIR32 _g_exe_y_vtbl_bece58
extern "C" void __fastcall Y0071d800(void** self) { *self = &g_exe_y_vtbl_bece58; }

// FUNCTION: SpinTires.exe 0x0071d8a0 @Y0071d8a0@4 size=7
// RELOC: 0x2 DIR32 _g_exe_y_vtbl_bece58
extern "C" void __fastcall Y0071d8a0(void** self) { *self = &g_exe_y_vtbl_bece58; }

// FUNCTION: SpinTires.exe 0x0071d8e0 @Y0071d8e0@4 size=7
// RELOC: 0x2 DIR32 _g_exe_y_vtbl_bece58
extern "C" void __fastcall Y0071d8e0(void** self) { *self = &g_exe_y_vtbl_bece58; }

// FUNCTION: SpinTires.exe 0x0071d930 @Y0071d930@4 size=7
// RELOC: 0x2 DIR32 _g_exe_y_vtbl_bf661c
extern "C" void __fastcall Y0071d930(void** self) { *self = &g_exe_y_vtbl_bf661c; }

// FUNCTION: SpinTires.exe 0x0071d9c0 @Y0071d9c0@4 size=7
// RELOC: 0x2 DIR32 _g_exe_y_vtbl_bf65d4
extern "C" void __fastcall Y0071d9c0(void** self) { *self = &g_exe_y_vtbl_bf65d4; }

// FUNCTION: SpinTires.exe 0x0071dbc0 @Y0071dbc0@4 size=7
// RELOC: 0x2 DIR32 _g_exe_y_vtbl_bece58
extern "C" void __fastcall Y0071dbc0(void** self) { *self = &g_exe_y_vtbl_bece58; }

// FUNCTION: SpinTires.exe 0x0071dfb0 @Y0071dfb0@4 size=7
// RELOC: 0x2 DIR32 _g_exe_y_vtbl_bece58
extern "C" void __fastcall Y0071dfb0(void** self) { *self = &g_exe_y_vtbl_bece58; }

// FUNCTION: SpinTires.exe 0x0071f4d0 @Y0071f4d0@4 size=4
extern "C" void* __fastcall Y0071f4d0(void* self) { return (char*)self + 0x10; }

// FUNCTION: SpinTires.exe 0x0071f4e0 @Y0071f4e0@4 size=4
extern "C" float __fastcall Y0071f4e0(void* self) { return *(float*)((char*)self + 0x1c); }

// FUNCTION: SpinTires.exe 0x0071f4f0 @Y0071f4f0@4 size=3
extern "C" int* __fastcall Y0071f4f0(void* self) { return *(int**)self; }

// FUNCTION: SpinTires.exe 0x0071f510 @Y0071f510@4 size=4
extern "C" int* __fastcall Y0071f510(void* self) { return *(int**)((char*)self + 0x4); }

// FUNCTION: SpinTires.exe 0x0071f540 @Y0071f540@4 size=1
extern "C" void __fastcall Y0071f540(void*) {}

// FUNCTION: SpinTires.exe 0x0071f550 @Y0071f550@4 size=1
extern "C" void __fastcall Y0071f550(void*) {}

// FUNCTION: SpinTires.exe 0x0071f560 @Y0071f560@4 size=1
extern "C" void __fastcall Y0071f560(void*) {}


// ---------------------------------------------------------------------------
// Coverage batch: small mutators, conditional accessors and tail forwarders.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00705620 @Y00705620@4 size=9
extern "C" void __fastcall Y00705620(void* self) {
    int zero = 0;
    *(int*)((char*)self + 0x0C) = zero;
    *(int*)((char*)self + 0x18) = zero;
}

// FUNCTION: SpinTires.exe 0x00705950 @Y00705950@4 size=11
extern "C" void* __fastcall Y00705950(void* self) {
    if (self)
        return (char*)self + 0x14;
    return 0;
}

// FUNCTION: SpinTires.exe 0x00705de0 @Y00705de0@12 size=16
extern "C" int __fastcall Y00705de0(void* self, int, int index) {
    ++index;
    if (index < *(int*)((char*)self + 0x34))
        return index;
    return -1;
}

// FUNCTION: SpinTires.exe 0x00705df0 @Y00705df0@16 size=13
extern "C" int __fastcall Y00705df0(void* self, int, int index, int) {
    int* data = *(int**)((char*)self + 0x30);
    return data[index];
}

// FUNCTION: SpinTires.exe 0x00711650 @Y00711650@12 size=10
extern "C" void __fastcall Y00711650(void* self, int, int value) {
    *((unsigned char*)self + 0x40) = (unsigned char)value;
}

// Tail forwarders: the target is a single `jmp <callee>`.
extern "C" void FUN_005bf0f0();
extern "C" void FUN_00705320();
extern "C" void FUN_00716680();
extern "C" void FUN_007317d0();

// FUNCTION: SpinTires.exe 0x00705570 _Y00705570 size=5
// RELOC: 0x1 REL32 _FUN_00705320
extern "C" void Y00705570() { FUN_00705320(); }

// FUNCTION: SpinTires.exe 0x007055c0 _Y007055c0 size=5
// RELOC: 0x1 REL32 _FUN_005bf0f0
extern "C" void Y007055c0() { FUN_005bf0f0(); }

// FUNCTION: SpinTires.exe 0x00716770 _Y00716770 size=5
// RELOC: 0x1 REL32 _FUN_00716680
extern "C" void Y00716770() { FUN_00716680(); }

// FUNCTION: SpinTires.exe 0x00716780 _Y00716780 size=5
// RELOC: 0x1 REL32 _FUN_00716680
extern "C" void Y00716780() { FUN_00716680(); }

// FUNCTION: SpinTires.exe 0x00716b50 _Y00716b50 size=5
// RELOC: 0x1 REL32 _FUN_00716680
extern "C" void Y00716b50() { FUN_00716680(); }

// FUNCTION: SpinTires.exe 0x00719920 _Y00719920 size=5
// RELOC: 0x1 REL32 _FUN_00716680
extern "C" void Y00719920() { FUN_00716680(); }

// FUNCTION: SpinTires.exe 0x00719e20 _Y00719e20 size=5
// RELOC: 0x1 REL32 _FUN_00716680
extern "C" void Y00719e20() { FUN_00716680(); }

// FUNCTION: SpinTires.exe 0x0071b6b0 _Y0071b6b0 size=5
// RELOC: 0x1 REL32 _FUN_007317d0
extern "C" void Y0071b6b0() { FUN_007317d0(); }

// FUNCTION: SpinTires.exe 0x0071ea30 _Y0071ea30 size=5
// RELOC: 0x1 REL32 _FUN_0071da80
extern "C" void Y0071ea30() { FUN_0071da80(); }

// FUNCTION: SpinTires.exe 0x0071ea60 _Y0071ea60 size=5
// RELOC: 0x1 REL32 _FUN_0071da40
extern "C" void Y0071ea60() { FUN_0071da40(); }

// FUNCTION: SpinTires.exe 0x0071ecd0 _Y0071ecd0 size=5
// RELOC: 0x1 REL32 _FUN_0071dac0
extern "C" void Y0071ecd0() { FUN_0071dac0(); }


// ---------------------------------------------------------------------------
// Coverage batch: x87 square-root wrappers, saturating index clamps, and
// argument-scaling virtual tail thunks.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00703b90 _Y00703b90 size=18
extern "C" float Y00703b90(float v) { return sqrtf(v); }

// FUNCTION: SpinTires.exe 0x00706800 _Y00706800 size=18
extern "C" float Y00706800(float v) { return sqrtf(v); }

// FUNCTION: SpinTires.exe 0x0070d9b0 _Y0070d9b0 size=18
extern "C" float Y0070d9b0(float v) { return sqrtf(v); }

// FUNCTION: SpinTires.exe 0x0070e940 _Y0070e940 size=18
extern "C" float Y0070e940(float v) { return sqrtf(v); }

// FUNCTION: SpinTires.exe 0x00706820 _Y00706820 size=30
extern "C" float Y00706820(float v) { return 1.0f / sqrtf(v); }

// FUNCTION: SpinTires.exe 0x0070d9d0 _Y0070d9d0 size=30
extern "C" float Y0070d9d0(float v) { return 1.0f / sqrtf(v); }

// FUNCTION: SpinTires.exe 0x0070e960 _Y0070e960 size=30
extern "C" float Y0070e960(float v) { return 1.0f / sqrtf(v); }

// FUNCTION: SpinTires.exe 0x0070d8d0 _Y0070d8d0@8 size=27
extern "C" int __stdcall Y0070d8d0(int, int v) { return 0xA0 <= v ? 0xA0 : -1; }

// FUNCTION: SpinTires.exe 0x0070e8a0 _Y0070e8a0@8 size=27
extern "C" int __stdcall Y0070e8a0(int, int v) { return v >= 0x90 ? 0x90 : -1; }

// FUNCTION: SpinTires.exe 0x00711630 @Y00711630@16 size=23
extern "C" void __fastcall Y00711630(void* self, int, int index, int value) {
    short* data = (short*)((char*)*(int**)((char*)self + 0x24) + 0x0C);
    data[index * 8] = (short)value;
}

// FUNCTION: SpinTires.exe 0x00702260 @Y00702260@12 size=38
extern "C" int __fastcall Y00702260(void* self, int, const void* other) {
    unsigned a = *(unsigned*)self;
    unsigned b = *(unsigned*)((char*)self + 4);
    const unsigned* o = (const unsigned*)other;
    if (a < o[0])
        return 1;
    if (a != o[0])
        return 0;
    if (b < o[1])
        return 1;
    return 0;
}

// FUNCTION: SpinTires.exe 0x0070a0c0 @Y0070a0c0@12 size=24
extern "C" int __fastcall Y0070a0c0(void* self, int, int i) {
    int* p = *(int**)((char*)self + 0x08);
    int limit = p[9] + p[6];
    ++i;
    if (i >= limit)
        i = -1;
    return i;
}

// Virtual tail thunks: forward to vtable slot +0x10 after scaling the second
// stack argument.
struct Obj10 {
    virtual void m_00();
    virtual void m_04();
    virtual void m_08();
    virtual void m_0c();
    virtual void m_10(int a, int b);
    virtual void m_14();
    virtual void m_18();
    virtual void m_1c();
    virtual void m_20();
    virtual void m_24();
    virtual void m_28();
    virtual void m_2c();
};

// FUNCTION: SpinTires.exe 0x00709300 @Y00709300@16 size=18
extern "C" void __fastcall Y00709300(void* self, int, int a, int b) {
    ((Obj10*)self)->m_10(a, b * 16);
}

// FUNCTION: SpinTires.exe 0x00709330 @Y00709330@16 size=21
extern "C" void __fastcall Y00709330(void* self, int, int a, int b) {
    ((Obj10*)self)->m_10(a, b * 80);
}

// FUNCTION: SpinTires.exe 0x00709360 @Y00709360@16 size=18
extern "C" void __fastcall Y00709360(void* self, int, int a, int b) {
    ((Obj10*)self)->m_10(a, b * 32);
}

// FUNCTION: SpinTires.exe 0x00709390 @Y00709390@16 size=21
extern "C" void __fastcall Y00709390(void* self, int, int a, int b) {
    ((Obj10*)self)->m_10(a, b * 8);
}

// FUNCTION: SpinTires.exe 0x0070be00 @Y0070be00@16 size=22
extern "C" void __fastcall Y0070be00(void* self, int, int a, int b) {
    ((Obj10*)self)->m_10(a, b * 12);
}

// FUNCTION: SpinTires.exe 0x0070be20 @Y0070be20@16 size=19
extern "C" void __fastcall Y0070be20(void* self, int, int a, int b) {
    ((Obj10*)self)->m_10(a, b * 4);
}

// FUNCTION: SpinTires.exe 0x0070be40 @Y0070be40@16 size=19
extern "C" void __fastcall Y0070be40(void* self, int, int a, int b) {
    ((Obj10*)self)->m_10(a, b * 4);
}

// FUNCTION: SpinTires.exe 0x00710f90 @Y00710f90@16 size=19
extern "C" void __fastcall Y00710f90(void* self, int, int a, int b) {
    ((Obj10*)self)->m_10(a, b * 4);
}

// FUNCTION: SpinTires.exe 0x00711ae0 @Y00711ae0@4 size=7
extern "C" int __fastcall Y00711ae0(void* self) {
    typedef int (__thiscall *Fn)(Obj10*);
    void** const vt = *reinterpret_cast<void***>(self);
    return ((Fn)vt[0x2c / 4])((Obj10*)self);
}


// ---------------------------------------------------------------------------
// Coverage batch: TLS-indexed virtual dispatcher.
// ---------------------------------------------------------------------------

struct TlsArg {
    u8 m_pad00[0x04];
    unsigned short m_w4; // +0x04
};

struct TlsObj {
    virtual void m_00();
    virtual void m_04();
    virtual void m_08(TlsArg* arg, unsigned value);
};

struct TlsBlock {
    u8 m_pad00[0x2C];
    TlsObj* m_obj;       // +0x2C
};

extern "C" unsigned g_exe_y_tls;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned index);

// FUNCTION: SpinTires.exe 0x00705540 _Y00705540 size=35
// RELOC: 0x1 DIR32 _g_exe_y_tls
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void Y00705540(TlsArg* arg) {
    TlsBlock* blk = (TlsBlock*)TlsGetValue(g_exe_y_tls);
    blk->m_obj->m_08(arg, arg->m_w4);
}

// FUNCTION: SpinTires.exe 0x00709cb0 _Y00709cb0 size=35
// RELOC: 0x1 DIR32 _g_exe_y_tls
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void Y00709cb0(TlsArg* arg) {
    TlsBlock* blk = (TlsBlock*)TlsGetValue(g_exe_y_tls);
    blk->m_obj->m_08(arg, arg->m_w4);
}

// FUNCTION: SpinTires.exe 0x0070c740 _Y0070c740 size=35
// RELOC: 0x1 DIR32 _g_exe_y_tls
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void Y0070c740(TlsArg* arg) {
    TlsBlock* blk = (TlsBlock*)TlsGetValue(g_exe_y_tls);
    blk->m_obj->m_08(arg, arg->m_w4);
}

// FUNCTION: SpinTires.exe 0x0070c870 _Y0070c870 size=35
// RELOC: 0x1 DIR32 _g_exe_y_tls
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void Y0070c870(TlsArg* arg) {
    TlsBlock* blk = (TlsBlock*)TlsGetValue(g_exe_y_tls);
    blk->m_obj->m_08(arg, arg->m_w4);
}

// FUNCTION: SpinTires.exe 0x0070c950 _Y0070c950 size=35
// RELOC: 0x1 DIR32 _g_exe_y_tls
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void Y0070c950(TlsArg* arg) {
    TlsBlock* blk = (TlsBlock*)TlsGetValue(g_exe_y_tls);
    blk->m_obj->m_08(arg, arg->m_w4);
}

// FUNCTION: SpinTires.exe 0x00710690 _Y00710690 size=35
// RELOC: 0x1 DIR32 _g_exe_y_tls
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void Y00710690(TlsArg* arg) {
    TlsBlock* blk = (TlsBlock*)TlsGetValue(g_exe_y_tls);
    blk->m_obj->m_08(arg, arg->m_w4);
}

// FUNCTION: SpinTires.exe 0x00711260 _Y00711260 size=35
// RELOC: 0x1 DIR32 _g_exe_y_tls
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void Y00711260(TlsArg* arg) {
    TlsBlock* blk = (TlsBlock*)TlsGetValue(g_exe_y_tls);
    blk->m_obj->m_08(arg, arg->m_w4);
}

// FUNCTION: SpinTires.exe 0x00711410 _Y00711410 size=35
// RELOC: 0x1 DIR32 _g_exe_y_tls
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void Y00711410(TlsArg* arg) {
    TlsBlock* blk = (TlsBlock*)TlsGetValue(g_exe_y_tls);
    blk->m_obj->m_08(arg, arg->m_w4);
}

// FUNCTION: SpinTires.exe 0x00715620 _Y00715620 size=35
// RELOC: 0x1 DIR32 _g_exe_y_tls
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void Y00715620(TlsArg* arg) {
    TlsBlock* blk = (TlsBlock*)TlsGetValue(g_exe_y_tls);
    blk->m_obj->m_08(arg, arg->m_w4);
}

// FUNCTION: SpinTires.exe 0x00715a00 _Y00715a00 size=35
// RELOC: 0x1 DIR32 _g_exe_y_tls
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void Y00715a00(TlsArg* arg) {
    TlsBlock* blk = (TlsBlock*)TlsGetValue(g_exe_y_tls);
    blk->m_obj->m_08(arg, arg->m_w4);
}

// FUNCTION: SpinTires.exe 0x007166d0 _Y007166d0 size=35
// RELOC: 0x1 DIR32 _g_exe_y_tls
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void Y007166d0(TlsArg* arg) {
    TlsBlock* blk = (TlsBlock*)TlsGetValue(g_exe_y_tls);
    blk->m_obj->m_08(arg, arg->m_w4);
}

// FUNCTION: SpinTires.exe 0x00716740 _Y00716740 size=35
// RELOC: 0x1 DIR32 _g_exe_y_tls
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void Y00716740(TlsArg* arg) {
    TlsBlock* blk = (TlsBlock*)TlsGetValue(g_exe_y_tls);
    blk->m_obj->m_08(arg, arg->m_w4);
}

// FUNCTION: SpinTires.exe 0x0071bf90 _Y0071bf90 size=35
// RELOC: 0x1 DIR32 _g_exe_y_tls
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void Y0071bf90(TlsArg* arg) {
    TlsBlock* blk = (TlsBlock*)TlsGetValue(g_exe_y_tls);
    blk->m_obj->m_08(arg, arg->m_w4);
}

// FUNCTION: SpinTires.exe 0x0071c060 _Y0071c060 size=35
// RELOC: 0x1 DIR32 _g_exe_y_tls
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void Y0071c060(TlsArg* arg) {
    TlsBlock* blk = (TlsBlock*)TlsGetValue(g_exe_y_tls);
    blk->m_obj->m_08(arg, arg->m_w4);
}

// FUNCTION: SpinTires.exe 0x0071d870 _Y0071d870 size=35
// RELOC: 0x1 DIR32 _g_exe_y_tls
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void Y0071d870(TlsArg* arg) {
    TlsBlock* blk = (TlsBlock*)TlsGetValue(g_exe_y_tls);
    blk->m_obj->m_08(arg, arg->m_w4);
}

// FUNCTION: SpinTires.exe 0x0071d9d0 _Y0071d9d0 size=35
// RELOC: 0x1 DIR32 _g_exe_y_tls
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void Y0071d9d0(TlsArg* arg) {
    TlsBlock* blk = (TlsBlock*)TlsGetValue(g_exe_y_tls);
    blk->m_obj->m_08(arg, arg->m_w4);
}

// FUNCTION: SpinTires.exe 0x0071efa0 _Y0071efa0 size=35
// RELOC: 0x1 DIR32 _g_exe_y_tls
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void Y0071efa0(TlsArg* arg) {
    TlsBlock* blk = (TlsBlock*)TlsGetValue(g_exe_y_tls);
    blk->m_obj->m_08(arg, arg->m_w4);
}

// FUNCTION: SpinTires.exe 0x0071f5d0 _Y0071f5d0 size=35
// RELOC: 0x1 DIR32 _g_exe_y_tls
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void Y0071f5d0(TlsArg* arg) {
    TlsBlock* blk = (TlsBlock*)TlsGetValue(g_exe_y_tls);
    blk->m_obj->m_08(arg, arg->m_w4);
}


struct TlsObj11 {
    virtual void* m_00();
    virtual void* m_04(int value);
};

// FUNCTION: SpinTires.exe 0x0070bea0 _Y0070bea0 size=34
// RELOC: 0x1 DIR32 _g_exe_y_tls
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void Y0070bea0(int value) {
    TlsBlock* blk = (TlsBlock*)TlsGetValue(g_exe_y_tls);
    void* r = ((TlsObj11*)blk->m_obj)->m_04(value);
    *(unsigned short*)((char*)r + 4) = (unsigned short)value;
}
// FUNCTION: SpinTires.exe 0x0070bed0 _Y0070bed0 size=34
// RELOC: 0x1 DIR32 _g_exe_y_tls
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void Y0070bed0(int value) {
    TlsBlock* blk = (TlsBlock*)TlsGetValue(g_exe_y_tls);
    void* r = ((TlsObj11*)blk->m_obj)->m_04(value);
    *(unsigned short*)((char*)r + 4) = (unsigned short)value;
}

// FUNCTION: SpinTires.exe 0x00710fc0 _Y00710fc0 size=34
// RELOC: 0x1 DIR32 _g_exe_y_tls
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void Y00710fc0(int value) {
    TlsBlock* blk = (TlsBlock*)TlsGetValue(g_exe_y_tls);
    void* r = ((TlsObj11*)blk->m_obj)->m_04(value);
    *(unsigned short*)((char*)r + 4) = (unsigned short)value;
}

// FUNCTION: SpinTires.exe 0x00714700 _Y00714700 size=34
// RELOC: 0x1 DIR32 _g_exe_y_tls
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void Y00714700(int value) {
    TlsBlock* blk = (TlsBlock*)TlsGetValue(g_exe_y_tls);
    void* r = ((TlsObj11*)blk->m_obj)->m_04(value);
    *(unsigned short*)((char*)r + 4) = (unsigned short)value;
}

// FUNCTION: SpinTires.exe 0x00714730 _Y00714730 size=34
// RELOC: 0x1 DIR32 _g_exe_y_tls
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void Y00714730(int value) {
    TlsBlock* blk = (TlsBlock*)TlsGetValue(g_exe_y_tls);
    void* r = ((TlsObj11*)blk->m_obj)->m_04(value);
    *(unsigned short*)((char*)r + 4) = (unsigned short)value;
}

// FUNCTION: SpinTires.exe 0x007161a0 _Y007161a0 size=34
// RELOC: 0x1 DIR32 _g_exe_y_tls
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void Y007161a0(int value) {
    TlsBlock* blk = (TlsBlock*)TlsGetValue(g_exe_y_tls);
    void* r = ((TlsObj11*)blk->m_obj)->m_04(value);
    *(unsigned short*)((char*)r + 4) = (unsigned short)value;
}

// FUNCTION: SpinTires.exe 0x007190e0 _Y007190e0 size=34
// RELOC: 0x1 DIR32 _g_exe_y_tls
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void Y007190e0(int value) {
    TlsBlock* blk = (TlsBlock*)TlsGetValue(g_exe_y_tls);
    void* r = ((TlsObj11*)blk->m_obj)->m_04(value);
    *(unsigned short*)((char*)r + 4) = (unsigned short)value;
}

// FUNCTION: SpinTires.exe 0x0071d810 _Y0071d810 size=34
// RELOC: 0x1 DIR32 _g_exe_y_tls
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void Y0071d810(int value) {
    TlsBlock* blk = (TlsBlock*)TlsGetValue(g_exe_y_tls);
    void* r = ((TlsObj11*)blk->m_obj)->m_04(value);
    *(unsigned short*)((char*)r + 4) = (unsigned short)value;
}

// FUNCTION: SpinTires.exe 0x0071d8b0 _Y0071d8b0 size=34
// RELOC: 0x1 DIR32 _g_exe_y_tls
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void Y0071d8b0(int value) {
    TlsBlock* blk = (TlsBlock*)TlsGetValue(g_exe_y_tls);
    void* r = ((TlsObj11*)blk->m_obj)->m_04(value);
    *(unsigned short*)((char*)r + 4) = (unsigned short)value;
}

// FUNCTION: SpinTires.exe 0x0071eed0 _Y0071eed0 size=34
// RELOC: 0x1 DIR32 _g_exe_y_tls
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void Y0071eed0(int value) {
    TlsBlock* blk = (TlsBlock*)TlsGetValue(g_exe_y_tls);
    void* r = ((TlsObj11*)blk->m_obj)->m_04(value);
    *(unsigned short*)((char*)r + 4) = (unsigned short)value;
}

// FUNCTION: SpinTires.exe 0x0071f640 _Y0071f640 size=34
// RELOC: 0x1 DIR32 _g_exe_y_tls
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void Y0071f640(int value) {
    TlsBlock* blk = (TlsBlock*)TlsGetValue(g_exe_y_tls);
    void* r = ((TlsObj11*)blk->m_obj)->m_04(value);
    *(unsigned short*)((char*)r + 4) = (unsigned short)value;
}


struct TlsObj12 {
    virtual void m_00();
    virtual void m_04();
    virtual void m_08(void* value, int constant);
};

// FUNCTION: SpinTires.exe 0x0071d7a0 _Y0071d7a0 size=36
// RELOC: 0xa DIR32 _g_exe_y_tls
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
extern "C" void Y0071d7a0(int value) {
    if (value) {
        TlsBlock* blk = (TlsBlock*)TlsGetValue(g_exe_y_tls);
        ((TlsObj12*)blk->m_obj)->m_08((void*)value, 0x50);
    }
}
// FUNCTION: SpinTires.exe 0x0071d900 _Y0071d900 size=36
// RELOC: 0xa DIR32 _g_exe_y_tls
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
extern "C" void Y0071d900(int value) {
    if (value) {
        TlsBlock* blk = (TlsBlock*)TlsGetValue(g_exe_y_tls);
        ((TlsObj12*)blk->m_obj)->m_08((void*)value, 0x08);
    }
}
// FUNCTION: SpinTires.exe 0x0071d990 _Y0071d990 size=36
// RELOC: 0xa DIR32 _g_exe_y_tls
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
extern "C" void Y0071d990(int value) {
    if (value) {
        TlsBlock* blk = (TlsBlock*)TlsGetValue(g_exe_y_tls);
        ((TlsObj12*)blk->m_obj)->m_08((void*)value, 0x30);
    }
}

// FUNCTION: SpinTires.exe 0x007146d0 @Y007146d0@16 size=21
extern "C" void __fastcall Y007146d0(void* self, int, int a, int b) {
    ((Obj10*)self)->m_10(a, b * 8);
}

// FUNCTION: SpinTires.exe 0x00716170 @Y00716170@16 size=22
extern "C" void __fastcall Y00716170(void* self, int, int a, int b) {
    ((Obj10*)self)->m_10(a, b * 12);
}

// Four-argument forwarders that swap their first two arguments.
extern "C" int __stdcall FUN_00713290(int, int, int, int);
extern "C" int __stdcall FUN_00734c50(int, int, int, int);
extern "C" int __stdcall FUN_00716f50(int, int, int, int);

// FUNCTION: SpinTires.exe 0x00715820 _Y00715820@16 size=28
// RELOC: 0x15 REL32 _FUN_00713290@16
extern "C" int __stdcall Y00715820(int a, int b, int c, int d) {
    return FUN_00713290(b, a, c, d);
}

// FUNCTION: SpinTires.exe 0x007159e0 _Y007159e0@16 size=28
// RELOC: 0x15 REL32 _FUN_00734c50@16
extern "C" int __stdcall Y007159e0(int a, int b, int c, int d) {
    return FUN_00734c50(b, a, c, d);
}

// FUNCTION: SpinTires.exe 0x007167b0 _Y007167b0@16 size=28
// RELOC: 0x15 REL32 _FUN_00716f50@16
extern "C" int __stdcall Y007167b0(int a, int b, int c, int d) {
    return FUN_00716f50(b, a, c, d);
}

struct BaseInit {
    void Init(int value);
};

// FUNCTION: SpinTires.exe 0x00716450 @Y00716450@12 size=25
// RELOC: 0x9 REL32 ?Init@BaseInit@@QAEXH@Z
// RELOC: 0xf DIR32 _g_exe_y_vtbl_bfad7c
extern "C" void* __fastcall Y00716450(void* self, int, int value) {
    ((BaseInit*)self)->Init(value);
    *(void**)self = &g_exe_y_vtbl_bfad7c;
    return self;
}

// FUNCTION: SpinTires.exe 0x00716790 @Y00716790@12 size=25
// RELOC: 0x9 REL32 ?Init@BaseInit@@QAEXH@Z
// RELOC: 0xf DIR32 _g_exe_y_vtbl_bfadb4
extern "C" void* __fastcall Y00716790(void* self, int, int value) {
    ((BaseInit*)self)->Init(value);
    *(void**)self = &g_exe_y_vtbl_bfadb4;
    return self;
}

// FUNCTION: SpinTires.exe 0x00716a40 @Y00716a40@12 size=25
// RELOC: 0x9 REL32 ?Init@BaseInit@@QAEXH@Z
// RELOC: 0xf DIR32 _g_exe_y_vtbl_bfadec
extern "C" void* __fastcall Y00716a40(void* self, int, int value) {
    ((BaseInit*)self)->Init(value);
    *(void**)self = &g_exe_y_vtbl_bfadec;
    return self;
}

extern "C" void FUN_0073bfe0(void* self, int arg);

// FUNCTION: SpinTires.exe 0x00713240 @Y00713240@12 size=20
// RELOC: 0xa REL32 _FUN_0073bfe0
extern "C" void __fastcall Y00713240(void* self, int, int arg) {
    FUN_0073bfe0((char*)self + 0x30, arg);
}

// FUNCTION: SpinTires.exe 0x0071e980 @Y0071e980@12 size=20
// RELOC: 0xa REL32 _FUN_0073bfe0
extern "C" void __fastcall Y0071e980(void* self, int, int arg) {
    FUN_0073bfe0((char*)self + 0x10, arg);
}

extern "C" void FUN_0073c0b0(void* self, float a, float b, int c);

// FUNCTION: SpinTires.exe 0x00713260 @Y00713260@20 size=38
// RELOC: 0x1c REL32 _FUN_0073c0b0
extern "C" void __fastcall Y00713260(void* self, int, float a, float b, int c) {
    FUN_0073c0b0((char*)self + 0x30, a, b, c);
}

// FUNCTION: SpinTires.exe 0x0071e9a0 @Y0071e9a0@20 size=38
// RELOC: 0x1c REL32 _FUN_0073c0b0
extern "C" void __fastcall Y0071e9a0(void* self, int, float a, float b, int c) {
    FUN_0073c0b0((char*)self + 0x10, a, b, c);
}

extern "C" void FUN_00718a40(int, int, int, int);
extern "C" void FUN_00718c20(int, int, int, int);
extern "C" void FUN_00718860(int, int, int, int, int);

// FUNCTION: SpinTires.exe 0x007131a0 _Y007131a0@16 size=31
// RELOC: 0x15 REL32 _FUN_00718c20
extern "C" void __stdcall Y007131a0(int a, int b, int c, int d) { FUN_00718c20(a, b, c, d); }

// FUNCTION: SpinTires.exe 0x00718f20 _Y00718f20@16 size=31
// RELOC: 0x15 REL32 _FUN_00718c20
extern "C" void __stdcall Y00718f20(int a, int b, int c, int d) { FUN_00718c20(a, b, c, d); }

// FUNCTION: SpinTires.exe 0x007131c0 _Y007131c0@16 size=31
// RELOC: 0x15 REL32 _FUN_00718a40
extern "C" void __stdcall Y007131c0(int a, int b, int c, int d) { FUN_00718a40(a, b, c, d); }

// FUNCTION: SpinTires.exe 0x00718f00 _Y00718f00@16 size=31
// RELOC: 0x15 REL32 _FUN_00718a40
extern "C" void __stdcall Y00718f00(int a, int b, int c, int d) { FUN_00718a40(a, b, c, d); }

// FUNCTION: SpinTires.exe 0x007131e0 _Y007131e0@20 size=36
// RELOC: 0x1a REL32 _FUN_00718860
extern "C" void __stdcall Y007131e0(int a, int b, int c, int d, int e) { FUN_00718860(a, b, c, d, e); }

// FUNCTION: SpinTires.exe 0x00718ed0 _Y00718ed0@20 size=36
// RELOC: 0x1a REL32 _FUN_00718860
extern "C" void __stdcall Y00718ed0(int a, int b, int c, int d, int e) { FUN_00718860(a, b, c, d, e); }

extern "C" void FUN_00731720(int, void*);
extern "C" void FUN_00731760(int, void*);

// FUNCTION: SpinTires.exe 0x0071b6c0 _Y0071b6c0 size=20
// RELOC: 0xf REL32 _FUN_00731720
extern "C" void Y0071b6c0(int a, void* b) {
    if (((unsigned char*)b)[0x0B] & 0x20)
        FUN_00731720(a, b);
}

// FUNCTION: SpinTires.exe 0x0071b6e0 _Y0071b6e0 size=20
// RELOC: 0xf REL32 _FUN_00731760
extern "C" void Y0071b6e0(int a, void* b) {
    if (((unsigned char*)b)[0x0B] & 0x20)
        FUN_00731760(a, b);
}


// FUNCTION: SpinTires.exe 0x0071b600 _Y0071b600 size=28
// RELOC: 0x14 REL32 _FUN_0073bfe0
extern "C" void Y0071b600(int, void* b, int c) {
    if (!(((unsigned char*)b)[0x0B] & 0x20))
        FUN_0073bfe0((char*)b + 0x10, c);
}

extern "C" void FUN_00731840(int, int, void*);

// FUNCTION: SpinTires.exe 0x0071b650 _Y0071b650 size=38
// RELOC: 0x11 REL32 _FUN_00731840
extern "C" void Y0071b650(int a, int b, unsigned char* c) {
    FUN_00731840(a, b, c);
    c[0x0B] = (c[0x0B] & 0xBF) | 0x20;
}

extern "C" void FUN_0071c7b0(int, int, int, int);
extern "C" void FUN_0071c9c0(int, int, int, int);
extern "C" void FUN_0071cad0(int, int, int, int, int);

// FUNCTION: SpinTires.exe 0x0071c9a0 _Y0071c9a0@16 size=31
// RELOC: 0x15 REL32 _FUN_0071c7b0
extern "C" void __stdcall Y0071c9a0(int a, int b, int c, int d) { FUN_0071c7b0(a, b, c, d); }

// FUNCTION: SpinTires.exe 0x0071cab0 _Y0071cab0@16 size=31
// RELOC: 0x15 REL32 _FUN_0071c9c0
extern "C" void __stdcall Y0071cab0(int a, int b, int c, int d) { FUN_0071c9c0(a, b, c, d); }

// FUNCTION: SpinTires.exe 0x0071cbd0 _Y0071cbd0@20 size=36
// RELOC: 0x1a REL32 _FUN_0071cad0
extern "C" void __stdcall Y0071cbd0(int a, int b, int c, int d, int e) { FUN_0071cad0(a, b, c, d, e); }

struct CountList {
    Record8* m_data;      // +0x00
    int m_pad04;          // +0x04
    int m_count;          // +0x08
    int Count() const;
};

// FUNCTION: SpinTires.exe 0x00705860 ?Count@CountList@exe_y@@QBEHXZ size=30
int CountList::Count() const {
    int n = 0;
    if (m_count >= 0) {
        Record8* p = m_data;
        do {
            if (p->m_key != -1)
                break;
            ++n;
            ++p;
        } while (n <= m_count);
    }
    return n;
}
// ---------------------------------------------------------------------------
// Second-pass coverage: scalar deleting-destructor family. Each object calls
// its base destructor, then (when the flag bit 0 is set) frees itself through
// the TLS allocator's virtual deallocate slot with its 16-bit size/tag.
// ---------------------------------------------------------------------------

struct TlsObjDealloc {
    virtual void m_00();
    virtual void m_04();
    virtual void m_08(void* ptr, unsigned short tag);
};

template <int Id>
struct BaseDtor {
    void Destroy();
};

template <int Id>
struct DelDtor : BaseDtor<Id> {
    void* Delete(unsigned flags);
};

template <int Id>
void* DelDtor<Id>::Delete(unsigned flags) {
    ((BaseDtor<Id>*)this)->Destroy();
    if (flags & 1) {
        TlsBlock* blk = (TlsBlock*)TlsGetValue(g_exe_y_tls);
        ((TlsObjDealloc*)blk->m_obj)->m_08(this, ((TlsArg*)this)->m_w4);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00705580 ?Delete@?$DelDtor@$0A@@exe_y@@QAEPAXI@Z size=49
// RELOC: 0x4 REL32 ?Destroy@?$BaseDtor@$0A@@exe_y@@QAEXXZ
// RELOC: 0x10 DIR32 _g_exe_y_tls
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
template void* DelDtor<0>::Delete(unsigned);

// The remaining scalar deleting destructors of this family share the exact
// template body; only the base destructor callee changes per class.
// FUNCTION: SpinTires.exe 0x00709f60 ?Delete@?$DelDtor@$00@exe_y@@QAEPAXI@Z size=49
// RELOC: 0x4 REL32 ?Destroy@?$BaseDtor@$00@exe_y@@QAEXXZ
// RELOC: 0x10 DIR32 _g_exe_y_tls
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
template void* DelDtor<1>::Delete(unsigned);

// FUNCTION: SpinTires.exe 0x0070c820 ?Delete@?$DelDtor@$01@exe_y@@QAEPAXI@Z size=49
// RELOC: 0x4 REL32 ?Destroy@?$BaseDtor@$01@exe_y@@QAEXXZ
// RELOC: 0x10 DIR32 _g_exe_y_tls
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
template void* DelDtor<2>::Delete(unsigned);

// FUNCTION: SpinTires.exe 0x0070c8a0 ?Delete@?$DelDtor@$02@exe_y@@QAEPAXI@Z size=49
// RELOC: 0x4 REL32 ?Destroy@?$BaseDtor@$02@exe_y@@QAEXXZ
// RELOC: 0x10 DIR32 _g_exe_y_tls
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
template void* DelDtor<3>::Delete(unsigned);

// FUNCTION: SpinTires.exe 0x0070cb30 ?Delete@?$DelDtor@$03@exe_y@@QAEPAXI@Z size=49
// RELOC: 0x4 REL32 ?Destroy@?$BaseDtor@$03@exe_y@@QAEXXZ
// RELOC: 0x10 DIR32 _g_exe_y_tls
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
template void* DelDtor<4>::Delete(unsigned);

// FUNCTION: SpinTires.exe 0x007106c0 ?Delete@?$DelDtor@$04@exe_y@@QAEPAXI@Z size=49
// RELOC: 0x4 REL32 ?Destroy@?$BaseDtor@$04@exe_y@@QAEXXZ
// RELOC: 0x10 DIR32 _g_exe_y_tls
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
template void* DelDtor<5>::Delete(unsigned);

// FUNCTION: SpinTires.exe 0x007113c0 ?Delete@?$DelDtor@$05@exe_y@@QAEPAXI@Z size=49
// RELOC: 0x4 REL32 ?Destroy@?$BaseDtor@$05@exe_y@@QAEXXZ
// RELOC: 0x10 DIR32 _g_exe_y_tls
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
template void* DelDtor<6>::Delete(unsigned);

// FUNCTION: SpinTires.exe 0x00711440 ?Delete@?$DelDtor@$06@exe_y@@QAEPAXI@Z size=49
// RELOC: 0x4 REL32 ?Destroy@?$BaseDtor@$06@exe_y@@QAEXXZ
// RELOC: 0x10 DIR32 _g_exe_y_tls
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
template void* DelDtor<7>::Delete(unsigned);

// FUNCTION: SpinTires.exe 0x00716700 ?Delete@?$DelDtor@$07@exe_y@@QAEPAXI@Z size=49
// RELOC: 0x4 REL32 ?Destroy@?$BaseDtor@$07@exe_y@@QAEXXZ
// RELOC: 0x10 DIR32 _g_exe_y_tls
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
template void* DelDtor<8>::Delete(unsigned);

// FUNCTION: SpinTires.exe 0x007169c0 ?Delete@?$DelDtor@$08@exe_y@@QAEPAXI@Z size=49
// RELOC: 0x4 REL32 ?Destroy@?$BaseDtor@$08@exe_y@@QAEXXZ
// RELOC: 0x10 DIR32 _g_exe_y_tls
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
template void* DelDtor<9>::Delete(unsigned);

// FUNCTION: SpinTires.exe 0x00716a00 ?Delete@?$DelDtor@$09@exe_y@@QAEPAXI@Z size=49
// RELOC: 0x4 REL32 ?Destroy@?$BaseDtor@$09@exe_y@@QAEXXZ
// RELOC: 0x10 DIR32 _g_exe_y_tls
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
template void* DelDtor<10>::Delete(unsigned);

// FUNCTION: SpinTires.exe 0x00716b60 ?Delete@?$DelDtor@$0L@@exe_y@@QAEPAXI@Z size=49
// RELOC: 0x4 REL32 ?Destroy@?$BaseDtor@$0L@@exe_y@@QAEXXZ
// RELOC: 0x10 DIR32 _g_exe_y_tls
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
template void* DelDtor<11>::Delete(unsigned);

// FUNCTION: SpinTires.exe 0x00719970 ?Delete@?$DelDtor@$0M@@exe_y@@QAEPAXI@Z size=49
// RELOC: 0x4 REL32 ?Destroy@?$BaseDtor@$0M@@exe_y@@QAEXXZ
// RELOC: 0x10 DIR32 _g_exe_y_tls
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
template void* DelDtor<12>::Delete(unsigned);

// FUNCTION: SpinTires.exe 0x00719e30 ?Delete@?$DelDtor@$0N@@exe_y@@QAEPAXI@Z size=49
// RELOC: 0x4 REL32 ?Destroy@?$BaseDtor@$0N@@exe_y@@QAEXXZ
// RELOC: 0x10 DIR32 _g_exe_y_tls
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
template void* DelDtor<13>::Delete(unsigned);

// Vtable-resetting deleting destructors: restore the vtable, then free through
// the TLS allocator when flag bit 0 is set.
extern "C" u32 g_exe_y_vtbl_bece58;

template <int Id>
struct VtblDelDtor {
    void* m_vtbl;
    void* Delete(unsigned flags);
};

template <int Id>
void* VtblDelDtor<Id>::Delete(unsigned flags) {
    bool doFree = (flags & 1) != 0;
    m_vtbl = &g_exe_y_vtbl_bece58;
    if (doFree) {
        TlsBlock* blk = (TlsBlock*)TlsGetValue(g_exe_y_tls);
        ((TlsObjDealloc*)blk->m_obj)->m_08(this, ((TlsArg*)this)->m_w4);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x0071c090 ?Delete@?$VtblDelDtor@$0A@@exe_y@@QAEPAXI@Z size=50
// RELOC: 0xa DIR32 _g_exe_y_vtbl_bece58
// RELOC: 0x11 DIR32 _g_exe_y_tls
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
template void* VtblDelDtor<0>::Delete(unsigned);

// FUNCTION: SpinTires.exe 0x0071c3c0 ?Delete@?$VtblDelDtor@$00@exe_y@@QAEPAXI@Z size=50
// RELOC: 0xa DIR32 _g_exe_y_vtbl_bece58
// RELOC: 0x11 DIR32 _g_exe_y_tls
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
template void* VtblDelDtor<1>::Delete(unsigned);

// FUNCTION: SpinTires.exe 0x0071da00 ?Delete@?$VtblDelDtor@$01@exe_y@@QAEPAXI@Z size=50
// RELOC: 0xa DIR32 _g_exe_y_vtbl_bece58
// RELOC: 0x11 DIR32 _g_exe_y_tls
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
template void* VtblDelDtor<2>::Delete(unsigned);

// FUNCTION: SpinTires.exe 0x0071dc20 ?Delete@?$VtblDelDtor@$02@exe_y@@QAEPAXI@Z size=50
// RELOC: 0xa DIR32 _g_exe_y_vtbl_bece58
// RELOC: 0x11 DIR32 _g_exe_y_tls
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
template void* VtblDelDtor<3>::Delete(unsigned);

// FUNCTION: SpinTires.exe 0x0071dce0 ?Delete@?$VtblDelDtor@$03@exe_y@@QAEPAXI@Z size=50
// RELOC: 0xa DIR32 _g_exe_y_vtbl_bece58
// RELOC: 0x11 DIR32 _g_exe_y_tls
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
template void* VtblDelDtor<4>::Delete(unsigned);

// FUNCTION: SpinTires.exe 0x0071e0b0 ?Delete@?$VtblDelDtor@$04@exe_y@@QAEPAXI@Z size=50
// RELOC: 0xa DIR32 _g_exe_y_vtbl_bece58
// RELOC: 0x11 DIR32 _g_exe_y_tls
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
template void* VtblDelDtor<5>::Delete(unsigned);

// FUNCTION: SpinTires.exe 0x0071f600 ?Delete@?$VtblDelDtor@$05@exe_y@@QAEPAXI@Z size=50
// RELOC: 0xa DIR32 _g_exe_y_vtbl_bece58
// RELOC: 0x11 DIR32 _g_exe_y_tls
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
template void* VtblDelDtor<6>::Delete(unsigned);

// Fixed-size (0x50) deleting destructors with vtable reset.
struct TlsObjConst {
    virtual void m_00();
    virtual void m_04();
    virtual void m_08(void* ptr, int size);
};

template <int Id>
struct ConstDelDtor {
    void* m_vtbl;
    void* Delete(unsigned flags);
};

template <int Id>
void* ConstDelDtor<Id>::Delete(unsigned flags) {
    bool doFree = (flags & 1) != 0;
    m_vtbl = &g_exe_y_vtbl_bf65d4;
    if (doFree) {
        TlsBlock* blk = (TlsBlock*)TlsGetValue(g_exe_y_tls);
        ((TlsObjConst*)blk->m_obj)->m_08(this, 0x50);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x0071dcb0 ?Delete@?$ConstDelDtor@$0A@@exe_y@@QAEPAXI@Z size=47
// RELOC: 0xa DIR32 _g_exe_y_vtbl_bf65d4
// RELOC: 0x11 DIR32 _g_exe_y_tls
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
template void* ConstDelDtor<0>::Delete(unsigned);

// FUNCTION: SpinTires.exe 0x0071dd20 ?Delete@?$ConstDelDtor@$00@exe_y@@QAEPAXI@Z size=47
// RELOC: 0xa DIR32 _g_exe_y_vtbl_bf661c
// RELOC: 0x11 DIR32 _g_exe_y_tls
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
template <>
void* ConstDelDtor<1>::Delete(unsigned flags) {
    bool doFree = (flags & 1) != 0;
    m_vtbl = &g_exe_y_vtbl_bf661c;
    if (doFree) {
        TlsBlock* blk = (TlsBlock*)TlsGetValue(g_exe_y_tls);
        ((TlsObjConst*)blk->m_obj)->m_08(this, 0x08);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x0071dd50 ?Delete@?$ConstDelDtor@$01@exe_y@@QAEPAXI@Z size=47
// RELOC: 0xa DIR32 _g_exe_y_vtbl_bf65d4
// RELOC: 0x11 DIR32 _g_exe_y_tls
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
template <>
void* ConstDelDtor<2>::Delete(unsigned flags) {
    bool doFree = (flags & 1) != 0;
    m_vtbl = &g_exe_y_vtbl_bf65d4;
    if (doFree) {
        TlsBlock* blk = (TlsBlock*)TlsGetValue(g_exe_y_tls);
        ((TlsObjConst*)blk->m_obj)->m_08(this, 0x30);
    }
    return this;
}


// ---------------------------------------------------------------------------
// Second-pass coverage: three-word array release through the global allocator.
// ---------------------------------------------------------------------------

struct AllocGlobal {
    void* m_vtbl;         // +0x00 (vtable pointer of the global allocator)
};
extern "C" AllocGlobal g_exe_y_alloc;   // at 0x00c9d034

typedef void (__thiscall *DeallocFn)(AllocGlobal*, void*, unsigned);

template <int Id>
struct ArrayRelease {
    void* m_data;         // +0x00
    int m_count;          // +0x04
    int m_capacity;       // +0x08 (0x80000000 = no storage)
    void Release();
};

template <int Id>
void ArrayRelease<Id>::Release() {
    m_count = 0;
    if (!(m_capacity & 0x80000000)) {
        DeallocFn fn = ((DeallocFn*)g_exe_y_alloc.m_vtbl)[4];
        fn(&g_exe_y_alloc, m_data, ((unsigned)m_capacity & 0x3fffffffu) * 4);
    }
    int* pcap = &m_capacity;
    void** pdata = &m_data;
    *pcap = 0x80000000;
    *pdata = 0;
}

// FUNCTION: SpinTires.exe 0x0070c5c0 ?Release@?$ArrayRelease@$0A@@exe_y@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_exe_y_alloc
// RELOC: 0x28 DIR32 _g_exe_y_alloc
template void ArrayRelease<0>::Release();

// FUNCTION: SpinTires.exe 0x0070c600 ?Release@?$ArrayRelease@$00@exe_y@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_exe_y_alloc
// RELOC: 0x28 DIR32 _g_exe_y_alloc
template void ArrayRelease<1>::Release();

// FUNCTION: SpinTires.exe 0x0070c680 ?Release@?$ArrayRelease@$01@exe_y@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_exe_y_alloc
// RELOC: 0x28 DIR32 _g_exe_y_alloc
template void ArrayRelease<2>::Release();

// FUNCTION: SpinTires.exe 0x0070c6c0 ?Release@?$ArrayRelease@$02@exe_y@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_exe_y_alloc
// RELOC: 0x28 DIR32 _g_exe_y_alloc
template void ArrayRelease<3>::Release();

// FUNCTION: SpinTires.exe 0x00711190 ?Release@?$ArrayRelease@$03@exe_y@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_exe_y_alloc
// RELOC: 0x28 DIR32 _g_exe_y_alloc
template void ArrayRelease<4>::Release();

// FUNCTION: SpinTires.exe 0x007111d0 ?Release@?$ArrayRelease@$04@exe_y@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_exe_y_alloc
// RELOC: 0x28 DIR32 _g_exe_y_alloc
template void ArrayRelease<5>::Release();

// FUNCTION: SpinTires.exe 0x00715510 ?Release@?$ArrayRelease@$05@exe_y@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_exe_y_alloc
// RELOC: 0x28 DIR32 _g_exe_y_alloc
template void ArrayRelease<6>::Release();

// FUNCTION: SpinTires.exe 0x00715550 ?Release@?$ArrayRelease@$06@exe_y@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_exe_y_alloc
// RELOC: 0x28 DIR32 _g_exe_y_alloc
template void ArrayRelease<7>::Release();


// ---------------------------------------------------------------------------
// Second-pass coverage: four-argument init-and-install-vtable family.
// ---------------------------------------------------------------------------

struct InitBase0 {
    void Apply(int, int, int, int);
};

template <int Id>
struct InitAndVtbl {
    void* m_vtbl;
    InitAndVtbl* Init(int p1, int p2, int p3, int p4);
};

template <int Id>
InitAndVtbl<Id>* InitAndVtbl<Id>::Init(int p1, int p2, int p3, int p4) {
    ((InitBase0*)this)->Apply(p2, p1, p3, p4);
    m_vtbl = &g_exe_y_vtbl_bfac5c;
    return this;
}

// FUNCTION: SpinTires.exe 0x00715770 ?Init@?$InitAndVtbl@$0A@@exe_y@@QAEPAU12@HHHH@Z size=42
// RELOC: 0x1a REL32 ?Apply@InitBase0@exe_y@@QAEXHHHH@Z
// RELOC: 0x20 DIR32 _g_exe_y_vtbl_bfac5c
template InitAndVtbl<0>* InitAndVtbl<0>::Init(int, int, int, int);

// FUNCTION: SpinTires.exe 0x007159b0 ?Init@?$InitAndVtbl@$00@exe_y@@QAEPAU12@HHHH@Z size=42
// RELOC: 0x1a REL32 ?Apply@InitBase0@exe_y@@QAEXHHHH@Z
// RELOC: 0x20 DIR32 _g_exe_y_vtbl_bfac94
template InitAndVtbl<1>* InitAndVtbl<1>::Init(int, int, int, int);

// FUNCTION: SpinTires.exe 0x00715ca0 ?Init@?$InitAndVtbl@$01@exe_y@@QAEPAU12@HHHH@Z size=42
// RELOC: 0x1a REL32 ?Apply@InitBase0@exe_y@@QAEXHHHH@Z
// RELOC: 0x20 DIR32 _g_exe_y_vtbl_bfaccc
template InitAndVtbl<2>* InitAndVtbl<2>::Init(int, int, int, int);

// FUNCTION: SpinTires.exe 0x00715f50 ?Init@?$InitAndVtbl@$02@exe_y@@QAEPAU12@HHHH@Z size=42
// RELOC: 0x1a REL32 ?Apply@InitBase0@exe_y@@QAEXHHHH@Z
// RELOC: 0x20 DIR32 _g_exe_y_vtbl_bfad04
template InitAndVtbl<3>* InitAndVtbl<3>::Init(int, int, int, int);

// FUNCTION: SpinTires.exe 0x0071dbd0 ?Init@?$InitAndVtbl@$03@exe_y@@QAEPAU12@HHHH@Z size=42
// RELOC: 0x1a REL32 ?Apply@InitBase0@exe_y@@QAEXHHHH@Z
// RELOC: 0x20 DIR32 _g_exe_y_vtbl_bfafc4
template InitAndVtbl<4>* InitAndVtbl<4>::Init(int, int, int, int);

// FUNCTION: SpinTires.exe 0x0071df80 ?Init@?$InitAndVtbl@$04@exe_y@@QAEPAU12@HHHH@Z size=42
// RELOC: 0x1a REL32 ?Apply@InitBase0@exe_y@@QAEXHHHH@Z
// RELOC: 0x20 DIR32 _g_exe_y_vtbl_bfb038
template InitAndVtbl<5>* InitAndVtbl<5>::Init(int, int, int, int);

// FUNCTION: SpinTires.exe 0x0071f040 ?Init@?$InitAndVtbl@$05@exe_y@@QAEPAU12@HHHH@Z size=42
// RELOC: 0x1a REL32 ?Apply@InitBase0@exe_y@@QAEXHHHH@Z
// RELOC: 0x20 DIR32 _g_exe_y_vtbl_bfb0b8
template InitAndVtbl<6>* InitAndVtbl<6>::Init(int, int, int, int);

// FUNCTION: SpinTires.exe 0x0071f2f0 ?Init@?$InitAndVtbl@$06@exe_y@@QAEPAU12@HHHH@Z size=42
// RELOC: 0x1a REL32 ?Apply@InitBase0@exe_y@@QAEXHHHH@Z
// RELOC: 0x20 DIR32 _g_exe_y_vtbl_bfb0f0
template InitAndVtbl<7>* InitAndVtbl<7>::Init(int, int, int, int);


// ---------------------------------------------------------------------------
// Second-pass coverage: guarded recursive dispatchers.
// ---------------------------------------------------------------------------

extern "C" void Fun00702e60(int, int, int, int);
extern "C" void Fun00702f40(int, int, int, int);
extern "C" void Fun00712e30(int, int, int, int);

// FUNCTION: SpinTires.exe 0x007030e0 _Y007030e0 size=32
// RELOC: 0x18 REL32 _Fun00702e60
extern "C" void Y007030e0(int a, int n, int c) {
    if (n > 1)
        Fun00702e60(a, 0, n - 1, c);
}

// FUNCTION: SpinTires.exe 0x00703100 _Y00703100 size=32
// RELOC: 0x18 REL32 _Fun00702f40
extern "C" void Y00703100(int a, int n, int c) {
    if (n > 1)
        Fun00702f40(a, 0, n - 1, c);
}

// FUNCTION: SpinTires.exe 0x00712eb0 _Y00712eb0 size=32
// RELOC: 0x18 REL32 _Fun00712e30
extern "C" void Y00712eb0(int a, int n, int c) {
    if (n > 1)
        Fun00712e30(a, 0, n - 1, c);
}

// FUNCTION: SpinTires.exe 0x00703160 _Y00703160 size=37
// RELOC: 0x1c REL32 _Fun00702e60
extern "C" void Y00703160(int a, int n) {
    bool b = false;
    if (n > 1)
        Fun00702e60(a, 0, n - 1, b);
}

// FUNCTION: SpinTires.exe 0x00703190 _Y00703190 size=37
// RELOC: 0x1c REL32 _Fun00702f40
extern "C" void Y00703190(int a, int n) {
    bool b = false;
    if (n > 1)
        Fun00702f40(a, 0, n - 1, b);
}

// FUNCTION: SpinTires.exe 0x00712ed0 _Y00712ed0 size=37
// RELOC: 0x1c REL32 _Fun00712e30
extern "C" void Y00712ed0(int a, int n) {
    bool b = false;
    if (n > 1)
        Fun00712e30(a, 0, n - 1, b);
}


// ---------------------------------------------------------------------------
// Second-pass coverage: capacity growth through the global allocator.
// ---------------------------------------------------------------------------

extern "C" int __cdecl Fun005973d0(void*, void*, int, int);

template <int Id, int Elem>
struct CapacityCheck {
    u8 m_pad00[0x08];
    int m_capacity;     // +0x08 (mask 0x3fffffff)
    int Ensure(int a, int needed);
};
typedef CapacityCheck<0, 4> CapacityCheck0;
DECOMP_OFFSET_ASSERT(CapacityCheck0, m_capacity, 0x08);

template <int Id, int Elem>
int CapacityCheck<Id, Elem>::Ensure(int a, int needed) {
    unsigned cap = (unsigned)m_capacity & 0x3fffffffu;
    if ((int)cap < needed) {
        int n = (int)(cap * 2);
        if (needed >= n)
            n = needed;
        return Fun005973d0((void*)a, this, n, Elem);
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x00706700 ?Ensure@?$CapacityCheck@$0A@$03@exe_y@@QAEHHH@Z size=49
// RELOC: 0x22 REL32 _Fun005973d0
template int CapacityCheck<0, 4>::Ensure(int, int);

// FUNCTION: SpinTires.exe 0x007070e0 ?Ensure@?$CapacityCheck@$00$0CA@@exe_y@@QAEHHH@Z size=49
// RELOC: 0x22 REL32 _Fun005973d0
template int CapacityCheck<1, 0x20>::Ensure(int, int);

// FUNCTION: SpinTires.exe 0x0070c100 ?Ensure@?$CapacityCheck@$01$0M@@exe_y@@QAEHHH@Z size=49
// RELOC: 0x22 REL32 _Fun005973d0
template int CapacityCheck<2, 0x0c>::Ensure(int, int);

// FUNCTION: SpinTires.exe 0x0070c140 ?Ensure@?$CapacityCheck@$02$07@exe_y@@QAEHHH@Z size=49
// RELOC: 0x22 REL32 _Fun005973d0
template int CapacityCheck<3, 0x08>::Ensure(int, int);

// FUNCTION: SpinTires.exe 0x00719020 ?Ensure@?$CapacityCheck@$03$0M@@exe_y@@QAEHHH@Z size=49
// RELOC: 0x22 REL32 _Fun005973d0
template int CapacityCheck<4, 0x0c>::Ensure(int, int);


// ---------------------------------------------------------------------------
// Second-pass coverage: array PushBack with capacity check.
// ---------------------------------------------------------------------------

extern "C" void __cdecl Fun00597460(void* alloc, void* array, int elemSize);

template <int Id>
struct PushAlloc {
    int* m_data;         // +0x00
    int m_count;         // +0x04
    int m_capacity;      // +0x08
    void Push(void* alloc, const int* value);
};

template <int Id>
void PushAlloc<Id>::Push(void* alloc, const int* value) {
    if (m_count == ((unsigned)m_capacity & 0x3fffffff))
        Fun00597460(alloc, this, 4);
    int* slot = &m_data[m_count];
    int* const* slotView = &slot;
    **slotView = *value;
    ++m_count;
}

// FUNCTION: SpinTires.exe 0x00704d40 ?Push@?$PushAlloc@$0A@@exe_y@@QAEXPAXPBH@Z size=55
// RELOC: 0x19 REL32 _Fun00597460
template void PushAlloc<0>::Push(void*, const int*);

// FUNCTION: SpinTires.exe 0x0070c080 ?Push@?$PushAlloc@$00@exe_y@@QAEXPAXPBH@Z size=55
// RELOC: 0x19 REL32 _Fun00597460
template void PushAlloc<1>::Push(void*, const int*);

// FUNCTION: SpinTires.exe 0x0070c0c0 ?Push@?$PushAlloc@$01@exe_y@@QAEXPAXPBH@Z size=55
// RELOC: 0x19 REL32 _Fun00597460
template void PushAlloc<2>::Push(void*, const int*);

// FUNCTION: SpinTires.exe 0x00711020 ?Push@?$PushAlloc@$02@exe_y@@QAEXPAXPBH@Z size=55
// RELOC: 0x19 REL32 _Fun00597460
template void PushAlloc<3>::Push(void*, const int*);

template <int Id>
struct PushGlobal {
    int* m_data;         // +0x00
    int m_count;         // +0x04
    int m_capacity;      // +0x08
    void Push(const int* value);
};

template <int Id>
void PushGlobal<Id>::Push(const int* value) {
    if (m_count == ((unsigned)m_capacity & 0x3fffffff))
        Fun00597460(&g_exe_y_alloc, this, 4);
    int* slot = &m_data[m_count];
    int* const* slotView = &slot;
    **slotView = *value;
    ++m_count;
}

// FUNCTION: SpinTires.exe 0x00704e10 ?Push@?$PushGlobal@$0A@@exe_y@@QAEXPBH@Z size=55
// RELOC: 0x14 DIR32 _g_exe_y_alloc
// RELOC: 0x19 REL32 _Fun00597460
template void PushGlobal<0>::Push(const int*);

// FUNCTION: SpinTires.exe 0x0070c2a0 ?Push@?$PushGlobal@$00@exe_y@@QAEXPBH@Z size=55
// RELOC: 0x14 DIR32 _g_exe_y_alloc
// RELOC: 0x19 REL32 _Fun00597460
template void PushGlobal<1>::Push(const int*);

// FUNCTION: SpinTires.exe 0x0070c2e0 ?Push@?$PushGlobal@$01@exe_y@@QAEXPBH@Z size=55
// RELOC: 0x14 DIR32 _g_exe_y_alloc
// RELOC: 0x19 REL32 _Fun00597460
template void PushGlobal<2>::Push(const int*);

// FUNCTION: SpinTires.exe 0x00711070 ?Push@?$PushGlobal@$02@exe_y@@QAEXPBH@Z size=55
// RELOC: 0x14 DIR32 _g_exe_y_alloc
// RELOC: 0x19 REL32 _Fun00597460
template void PushGlobal<3>::Push(const int*);


// ---------------------------------------------------------------------------
// Second-pass coverage: reserve capacity, then store the new count.
// ---------------------------------------------------------------------------

template <int Id, int Elem>
struct ReserveAlloc {
    u8 m_pad00[0x04];
    int m_count;          // +0x04
    int m_capacity;       // +0x08
    void Reserve(void* alloc, int count);
};

template <int Id, int Elem>
void ReserveAlloc<Id, Elem>::Reserve(void* alloc, int count) {
    unsigned cap = (unsigned)m_capacity & 0x3fffffffu;
    if ((int)cap < count) {
        int n = (int)(cap * 2);
        if (count >= n)
            n = count;
        Fun005973d0(alloc, this, n, Elem);
    }
    m_count = count;
}

// FUNCTION: SpinTires.exe 0x00706740 ?Reserve@?$ReserveAlloc@$0A@$03@exe_y@@QAEXPAXH@Z size=53
// RELOC: 0x26 REL32 _Fun005973d0
template void ReserveAlloc<0, 4>::Reserve(void*, int);

// FUNCTION: SpinTires.exe 0x00707120 ?Reserve@?$ReserveAlloc@$00$0CA@@exe_y@@QAEXPAXH@Z size=53
// RELOC: 0x26 REL32 _Fun005973d0
template void ReserveAlloc<1, 0x20>::Reserve(void*, int);

// FUNCTION: SpinTires.exe 0x00719230 ?Reserve@?$ReserveAlloc@$01$0M@@exe_y@@QAEXPAXH@Z size=53
// RELOC: 0x26 REL32 _Fun005973d0
template void ReserveAlloc<2, 0x0c>::Reserve(void*, int);

template <int Id, int Elem>
struct ReserveGlobal {
    u8 m_pad00[0x04];
    int m_count;          // +0x04
    int m_capacity;       // +0x08
    void Reserve(int count);
};

template <int Id, int Elem>
void ReserveGlobal<Id, Elem>::Reserve(int count) {
    unsigned cap = (unsigned)m_capacity & 0x3fffffffu;
    if ((int)cap < count) {
        int n = (int)(cap * 2);
        if (count >= n)
            n = count;
        Fun005973d0(&g_exe_y_alloc, this, n, Elem);
    }
    m_count = count;
}

// FUNCTION: SpinTires.exe 0x00706780 ?Reserve@?$ReserveGlobal@$0A@$03@exe_y@@QAEXH@Z size=53
// RELOC: 0x21 DIR32 _g_exe_y_alloc
// RELOC: 0x26 REL32 _Fun005973d0
template void ReserveGlobal<0, 4>::Reserve(int);

// FUNCTION: SpinTires.exe 0x007071b0 ?Reserve@?$ReserveGlobal@$00$0CA@@exe_y@@QAEXH@Z size=53
// RELOC: 0x21 DIR32 _g_exe_y_alloc
// RELOC: 0x26 REL32 _Fun005973d0
template void ReserveGlobal<1, 0x20>::Reserve(int);

// FUNCTION: SpinTires.exe 0x00719430 ?Reserve@?$ReserveGlobal@$01$0M@@exe_y@@QAEXH@Z size=53
// RELOC: 0x21 DIR32 _g_exe_y_alloc
// RELOC: 0x26 REL32 _Fun005973d0
template void ReserveGlobal<2, 0x0c>::Reserve(int);


// ---------------------------------------------------------------------------
// Second-pass coverage: allocator byte-count update and vtable dispatch.
// ---------------------------------------------------------------------------

template <int Id>
struct Div4Obj {
    virtual void m_00();
    virtual void m_04();
    virtual void m_08();
    virtual void* m_0c(int* bytes);
    void* Update(int* out);
};

template <int Id>
void* Div4Obj<Id>::Update(int* out) {
    int bytes = (*out) * 4;
    void* r = m_0c(&bytes);
    *out = bytes / 4;
    return r;
}

// FUNCTION: SpinTires.exe 0x00704cc0 ?Update@?$Div4Obj@$0A@@exe_y@@QAEPAXPAH@Z size=50
template void* Div4Obj<0>::Update(int*);

// FUNCTION: SpinTires.exe 0x0070f260 ?Update@?$Div4Obj@$00@exe_y@@QAEPAXPAH@Z size=50
template void* Div4Obj<1>::Update(int*);

extern "C" void __cdecl Fun0073cc50(void*, int*, int*, int);

template <int Id, int Offset>
struct CallAndVtbl {
    void* m_vtbl;      // +0x00
    u8 m_pad04[0x04];
    int* m_08;         // +0x08
    int* m_0c;         // +0x0C
    u8 m_pad10[0x20];
    void Call(int arg);
};
typedef CallAndVtbl<0, 0x30> CallAndVtbl0;
DECOMP_OFFSET_ASSERT(CallAndVtbl0, m_0c, 0x0C);

template <int Id, int Offset>
void CallAndVtbl<Id, Offset>::Call(int arg) {
    Fun0073cc50((char*)this + Offset, m_0c, m_08, arg);
    typedef void (__thiscall *Fn)(void*, int);
    Fn fn = *(Fn*)*(void**)this;
    fn(this, 1);
}

// FUNCTION: SpinTires.exe 0x00713210 ?Call@?$CallAndVtbl@$0A@$0DA@@exe_y@@QAEXH@Z size=42
// RELOC: 0x15 REL32 _Fun0073cc50
template void CallAndVtbl<0, 0x30>::Call(int);

// FUNCTION: SpinTires.exe 0x0071e950 ?Call@?$CallAndVtbl@$00$0BA@@exe_y@@QAEXH@Z size=42
// RELOC: 0x15 REL32 _Fun0073cc50
template void CallAndVtbl<1, 0x10>::Call(int);


// ---------------------------------------------------------------------------
// Second-pass coverage: stack payload wrappers dispatching with reordered
// arguments (byte payload and float payload variants).
// ---------------------------------------------------------------------------

struct PayloadByte {
    void* m_vtbl;    // +0x00
    u8 m_flag;       // +0x04
    int m_value;     // +0x08
};
DECOMP_OFFSET_ASSERT(PayloadByte, m_flag, 0x04);
DECOMP_OFFSET_ASSERT(PayloadByte, m_value, 0x08);

struct PayloadFloat {
    void* m_vtbl;    // +0x00
    float m_value;   // +0x04
    int m_extra;     // +0x08
};
DECOMP_OFFSET_ASSERT(PayloadFloat, m_value, 0x04);

extern "C" void __stdcall Callee54(int, int, int, PayloadByte*);

// FUNCTION: SpinTires.exe 0x007157a0 _Y007157a0@16 size=54
// RELOC: 0x27 DIR32 _g_exe_y_vtbl_bf664c
// RELOC: 0x2c REL32 _Callee54@16
extern "C" void __stdcall Y007157a0(int a, int b, int c, int d) {
    PayloadByte loc;
    loc.m_flag = 0;
    loc.m_value = d;
    loc.m_vtbl = &g_exe_y_vtbl_bf664c;
    Callee54(b, a, c, &loc);
}

extern "C" void __stdcall Callee59(int, int, int, PayloadFloat*);

// FUNCTION: SpinTires.exe 0x007157e0 _Y007157e0@16 size=59
// RELOC: 0x9 DIR32 ?g_exe_y_f_c56dc8@exe_y@@3MA
// RELOC: 0x2c DIR32 _g_exe_y_vtbl_bf662c
// RELOC: 0x31 REL32 _Callee59@16
extern "C" void __stdcall Y007157e0(int a, int b, int c, int d) {
    PayloadFloat loc = { &g_exe_y_vtbl_bf662c, g_exe_y_f_c56dc8, d };
    Callee59(b, a, c, &loc);
}

extern "C" void __cdecl Callee52(int, int, int, PayloadByte*);

// FUNCTION: SpinTires.exe 0x00712f00 _Y00712f00 size=52
// RELOC: 0x27 DIR32 _g_exe_y_vtbl_bf664c
// RELOC: 0x2c REL32 _Callee52
extern "C" void Y00712f00(int a, int b, int c, int d) {
    PayloadByte loc;
    loc.m_flag = 0;
    loc.m_value = d;
    loc.m_vtbl = &g_exe_y_vtbl_bf664c;
    Callee52(b, a, c, &loc);
}

extern "C" void __cdecl Callee57(int, int, int, PayloadFloat*);

// FUNCTION: SpinTires.exe 0x00712f40 _Y00712f40 size=57
// RELOC: 0x9 DIR32 ?g_exe_y_f_c56dc8@exe_y@@3MA
// RELOC: 0x2c DIR32 _g_exe_y_vtbl_bf662c
// RELOC: 0x31 REL32 _Callee57
extern "C" void Y00712f40(int a, int b, int c, int d) {
    PayloadFloat loc = { &g_exe_y_vtbl_bf662c, g_exe_y_f_c56dc8, d };
    Callee57(b, a, c, &loc);
}

extern "C" void __stdcall Callee54_1(int, int, int, PayloadByte*);

// FUNCTION: SpinTires.exe 0x00715a30 _Y00715a30@16 size=54
// RELOC: 0x27 DIR32 _g_exe_y_vtbl_bf664c
// RELOC: 0x2c REL32 _Callee54_1@16
extern "C" void __stdcall Y00715a30(int a, int b, int c, int d) {
    PayloadByte loc;
    loc.m_flag = 0;
    loc.m_value = d;
    loc.m_vtbl = &g_exe_y_vtbl_bf664c;
    Callee54_1(b, a, c, &loc);
}

extern "C" void __stdcall Callee54_2(int, int, int, PayloadByte*);

// FUNCTION: SpinTires.exe 0x007167d0 _Y007167d0@16 size=54
// RELOC: 0x27 DIR32 _g_exe_y_vtbl_bf664c
// RELOC: 0x2c REL32 _Callee54_2@16
extern "C" void __stdcall Y007167d0(int a, int b, int c, int d) {
    PayloadByte loc;
    loc.m_flag = 0;
    loc.m_value = d;
    loc.m_vtbl = &g_exe_y_vtbl_bf664c;
    Callee54_2(b, a, c, &loc);
}

extern "C" void __stdcall Callee54_3(int, int, int, PayloadByte*);

// FUNCTION: SpinTires.exe 0x0071b450 _Y0071b450@16 size=54
// RELOC: 0x27 DIR32 _g_exe_y_vtbl_bf664c
// RELOC: 0x2c REL32 _Callee54_3@16
extern "C" void __stdcall Y0071b450(int a, int b, int c, int d) {
    PayloadByte loc;
    loc.m_flag = 0;
    loc.m_value = d;
    loc.m_vtbl = &g_exe_y_vtbl_bf664c;
    Callee54_3(b, a, c, &loc);
}

extern "C" void __stdcall Callee54_4(int, int, int, PayloadByte*);

// FUNCTION: SpinTires.exe 0x0071dd80 _Y0071dd80@16 size=54
// RELOC: 0x27 DIR32 _g_exe_y_vtbl_bf664c
// RELOC: 0x2c REL32 _Callee54_4@16
extern "C" void __stdcall Y0071dd80(int a, int b, int c, int d) {
    PayloadByte loc;
    loc.m_flag = 0;
    loc.m_value = d;
    loc.m_vtbl = &g_exe_y_vtbl_bf664c;
    Callee54_4(b, a, c, &loc);
}

extern "C" void __stdcall Callee54_5(int, int, int, PayloadByte*);

// FUNCTION: SpinTires.exe 0x0071f0d0 _Y0071f0d0@16 size=54
// RELOC: 0x27 DIR32 _g_exe_y_vtbl_bf664c
// RELOC: 0x2c REL32 _Callee54_5@16
extern "C" void __stdcall Y0071f0d0(int a, int b, int c, int d) {
    PayloadByte loc;
    loc.m_flag = 0;
    loc.m_value = d;
    loc.m_vtbl = &g_exe_y_vtbl_bf664c;
    Callee54_5(b, a, c, &loc);
}

extern "C" void __stdcall Callee59_1(int, int, int, PayloadFloat*);

// FUNCTION: SpinTires.exe 0x00715a70 _Y00715a70@16 size=59
// RELOC: 0x9 DIR32 ?g_exe_y_f_c56dc8@exe_y@@3MA
// RELOC: 0x2c DIR32 _g_exe_y_vtbl_bf662c
// RELOC: 0x31 REL32 _Callee59_1@16
extern "C" void __stdcall Y00715a70(int a, int b, int c, int d) {
    PayloadFloat loc = { &g_exe_y_vtbl_bf662c, g_exe_y_f_c56dc8, d };
    Callee59_1(b, a, c, &loc);
}

extern "C" void __stdcall Callee59_2(int, int, int, PayloadFloat*);

// FUNCTION: SpinTires.exe 0x00716810 _Y00716810@16 size=59
// RELOC: 0x9 DIR32 ?g_exe_y_f_c56dc8@exe_y@@3MA
// RELOC: 0x2c DIR32 _g_exe_y_vtbl_bf662c
// RELOC: 0x31 REL32 _Callee59_2@16
extern "C" void __stdcall Y00716810(int a, int b, int c, int d) {
    PayloadFloat loc = { &g_exe_y_vtbl_bf662c, g_exe_y_f_c56dc8, d };
    Callee59_2(b, a, c, &loc);
}

extern "C" void __stdcall Callee59_3(int, int, int, PayloadFloat*);

// FUNCTION: SpinTires.exe 0x0071b490 _Y0071b490@16 size=59
// RELOC: 0x9 DIR32 ?g_exe_y_f_c56dc8@exe_y@@3MA
// RELOC: 0x2c DIR32 _g_exe_y_vtbl_bf662c
// RELOC: 0x31 REL32 _Callee59_3@16
extern "C" void __stdcall Y0071b490(int a, int b, int c, int d) {
    PayloadFloat loc = { &g_exe_y_vtbl_bf662c, g_exe_y_f_c56dc8, d };
    Callee59_3(b, a, c, &loc);
}

extern "C" void __stdcall Callee59_4(int, int, int, PayloadFloat*);

// FUNCTION: SpinTires.exe 0x0071de00 _Y0071de00@16 size=59
// RELOC: 0x9 DIR32 ?g_exe_y_f_c56dc8@exe_y@@3MA
// RELOC: 0x2c DIR32 _g_exe_y_vtbl_bf662c
// RELOC: 0x31 REL32 _Callee59_4@16
extern "C" void __stdcall Y0071de00(int a, int b, int c, int d) {
    PayloadFloat loc = { &g_exe_y_vtbl_bf662c, g_exe_y_f_c56dc8, d };
    Callee59_4(b, a, c, &loc);
}

extern "C" void __stdcall Callee59_5(int, int, int, PayloadFloat*);

// FUNCTION: SpinTires.exe 0x0071f090 _Y0071f090@16 size=59
// RELOC: 0x9 DIR32 ?g_exe_y_f_c56dc8@exe_y@@3MA
// RELOC: 0x2c DIR32 _g_exe_y_vtbl_bf662c
// RELOC: 0x31 REL32 _Callee59_5@16
extern "C" void __stdcall Y0071f090(int a, int b, int c, int d) {
    PayloadFloat loc = { &g_exe_y_vtbl_bf662c, g_exe_y_f_c56dc8, d };
    Callee59_5(b, a, c, &loc);
}

extern "C" void __cdecl Callee52_1(int, int, int, PayloadByte*);

// FUNCTION: SpinTires.exe 0x007152a0 _Y007152a0 size=52
// RELOC: 0x27 DIR32 _g_exe_y_vtbl_bf664c
// RELOC: 0x2c REL32 _Callee52_1
extern "C" void Y007152a0(int a, int b, int c, int d) {
    PayloadByte loc;
    loc.m_flag = 0;
    loc.m_value = d;
    loc.m_vtbl = &g_exe_y_vtbl_bf664c;
    Callee52_1(b, a, c, &loc);
}

extern "C" void __cdecl Callee52_2(int, int, int, PayloadByte*);

// FUNCTION: SpinTires.exe 0x0071da40 _Y0071da40 size=52
// RELOC: 0x27 DIR32 _g_exe_y_vtbl_bf664c
// RELOC: 0x2c REL32 _Callee52_2
extern "C" void Y0071da40(int a, int b, int c, int d) {
    PayloadByte loc;
    loc.m_flag = 0;
    loc.m_value = d;
    loc.m_vtbl = &g_exe_y_vtbl_bf664c;
    Callee52_2(b, a, c, &loc);
}

extern "C" void __cdecl Callee52_3(int, int, int, PayloadByte*);

// FUNCTION: SpinTires.exe 0x0071ddc0 _Y0071ddc0 size=52
// RELOC: 0x27 DIR32 _g_exe_y_vtbl_bf664c
// RELOC: 0x2c REL32 _Callee52_3
extern "C" void Y0071ddc0(int a, int b, int c, int d) {
    PayloadByte loc;
    loc.m_flag = 0;
    loc.m_value = d;
    loc.m_vtbl = &g_exe_y_vtbl_bf664c;
    Callee52_3(b, a, c, &loc);
}

extern "C" void __cdecl Callee57_1(int, int, int, PayloadFloat*);

// FUNCTION: SpinTires.exe 0x007152e0 _Y007152e0 size=57
// RELOC: 0x9 DIR32 ?g_exe_y_f_c56dc8@exe_y@@3MA
// RELOC: 0x2c DIR32 _g_exe_y_vtbl_bf662c
// RELOC: 0x31 REL32 _Callee57_1
extern "C" void Y007152e0(int a, int b, int c, int d) {
    PayloadFloat loc = { &g_exe_y_vtbl_bf662c, g_exe_y_f_c56dc8, d };
    Callee57_1(b, a, c, &loc);
}

extern "C" void __cdecl Callee57_2(int, int, int, PayloadFloat*);

// FUNCTION: SpinTires.exe 0x0071da80 _Y0071da80 size=57
// RELOC: 0x9 DIR32 ?g_exe_y_f_c56dc8@exe_y@@3MA
// RELOC: 0x2c DIR32 _g_exe_y_vtbl_bf662c
// RELOC: 0x31 REL32 _Callee57_2
extern "C" void Y0071da80(int a, int b, int c, int d) {
    PayloadFloat loc = { &g_exe_y_vtbl_bf662c, g_exe_y_f_c56dc8, d };
    Callee57_2(b, a, c, &loc);
}

extern "C" void __cdecl Callee57_3(int, int, int, PayloadFloat*);

// FUNCTION: SpinTires.exe 0x0071de40 _Y0071de40 size=57
// RELOC: 0x9 DIR32 ?g_exe_y_f_c56dc8@exe_y@@3MA
// RELOC: 0x2c DIR32 _g_exe_y_vtbl_bf662c
// RELOC: 0x31 REL32 _Callee57_3
extern "C" void Y0071de40(int a, int b, int c, int d) {
    PayloadFloat loc = { &g_exe_y_vtbl_bf662c, g_exe_y_f_c56dc8, d };
    Callee57_3(b, a, c, &loc);
}


// ---------------------------------------------------------------------------
// Second-pass coverage: compact accessors, wrappers and small constructors.
// ---------------------------------------------------------------------------

extern "C" void __cdecl FUN_00702320(void*, void*);

struct Forward02320 {
    void Call(void* a);
};

// FUNCTION: SpinTires.exe 0x00702430 ?Call@Forward02320@exe_y@@QAEXPAX@Z size=17
// RELOC: 0x7 REL32 _FUN_00702320
void Forward02320::Call(void* a) {
    FUN_00702320(this, a);
}

// FUNCTION: SpinTires.exe 0x007031c0 _Y007031c0@12 size=31
extern "C" unsigned __stdcall Y007031c0(int, const int* const* a, const unsigned char* const* b) {
    const int* x = *a;
    const unsigned char* table = *b;
    unsigned v = *(const unsigned*)(table + 0x110 + x[3] * 4);
    return (v >> 8) & 1;
}

struct BitTest38 {
    u8 m_pad00[0x14];
    int** m_words;      // +0x14
    void Get(u8* out, int, int bit);
};
DECOMP_OFFSET_ASSERT(BitTest38, m_words, 0x14);

// FUNCTION: SpinTires.exe 0x00705010 ?Get@BitTest38@exe_y@@QAEXPAEHH@Z size=38
void BitTest38::Get(u8* out, int bit, int) {
    unsigned w = (unsigned)(*m_words)[bit >> 5];
    unsigned v = w >> (bit & 31);
    *out = (u8)(~v & 1u);
}

extern "C" void __stdcall FUN_005bf2e0(AllocGlobal*);
extern "C" void __fastcall FUN_005bed80(void*);

struct Tail5820 {
    void Run();
};

// FUNCTION: SpinTires.exe 0x00705820 ?Run@Tail5820@exe_y@@QAEXXZ size=21
// RELOC: 0x2 DIR32 _g_exe_y_alloc
// RELOC: 0x9 REL32 _FUN_005bf2e0@4
// RELOC: 0x11 REL32 @FUN_005bed80@4
void Tail5820::Run() {
    FUN_005bf2e0(&g_exe_y_alloc);
    FUN_005bed80(this);
}

// FUNCTION: SpinTires.exe 0x00705ab0 @Y00705ab0@4 size=12
struct Chain30 {
    virtual void m_00(); virtual void m_04(); virtual void m_08();
    virtual void m_0c(); virtual void m_10(); virtual void m_14();
    virtual void m_18(); virtual void m_1c(); virtual void m_20();
    virtual void m_24(); virtual void m_28(); virtual void m_2c();
    virtual void m_30();
};
struct ChainMid { Chain30* m_ptr; };
struct ChainTop { u8 m_pad00[0x44]; ChainMid* m_44; };
DECOMP_OFFSET_ASSERT(ChainTop, m_44, 0x44);
extern "C" void __fastcall Y00705ab0(void* self) {
    ((ChainTop*)self)->m_44->m_ptr->m_30();
}

struct Fun595a60 {
    void Apply(void*);
};
extern "C" void* g_exe_y_vtbl_bfaaa0;

// FUNCTION: SpinTires.exe 0x0070bb40 @Y0070bb40@4 size=26
// RELOC: 0x4 DIR32 _g_exe_y_vtbl_bfaaa0
// RELOC: 0xc REL32 ?Apply@Fun595a60@exe_y@@QAEXPAX@Z
extern "C" void* __fastcall Y0070bb40(void* self) {
    ((Fun595a60*)((char*)self + 4))->Apply(&g_exe_y_vtbl_bfaaa0);
    *(void**)self = 0;
    return self;
}

struct Fun595b00 {
    void Apply(void*);
};

struct Copy70bb70 {
    void* Copy(const int* src);
};

// FUNCTION: SpinTires.exe 0x0070bb70 ?Copy@Copy70bb70@exe_y@@QAEPAXPBH@Z size=29
// RELOC: 0x13 REL32 ?Apply@Fun595b00@exe_y@@QAEXPAX@Z
void* Copy70bb70::Copy(const int* src) {
    *(int*)this = *src;
    ((Fun595b00*)((char*)this + 4))->Apply((void*)((const char*)src + 4));
    return this;
}

// FUNCTION: SpinTires.exe 0x0071bf10 @Y0071bf10@4 size=10
struct Chain20 {
    virtual void m_00(); virtual void m_04(); virtual void m_08();
    virtual void m_0c(); virtual void m_10(); virtual void m_14();
    virtual void m_18(); virtual void m_1c(); virtual void m_20();
};
struct ChainTop0C { u8 m_pad00[0x0C]; Chain20* m_ptr; };
DECOMP_OFFSET_ASSERT(ChainTop0C, m_ptr, 0x0C);
extern "C" void __fastcall Y0071bf10(void* self) {
    ((ChainTop0C*)self)->m_ptr->m_20();
}


// ---------------------------------------------------------------------------
// Second-pass coverage: compact constructors and dispatchers (third batch).
// ---------------------------------------------------------------------------

struct Base44e790 { void Apply(int); };
extern "C" void __stdcall Fun597800(void*);

struct Obj7034b0 {
    u8 m_pad00[0x20];
    u8 m_pad20[0x10];
    Base44e790 m_30;    // +0x30
    void Init(int a);
};

// FUNCTION: SpinTires.exe 0x007034b0 ?Init@Obj7034b0@exe_y@@QAEXH@Z size=33
// RELOC: 0xf REL32 ?Apply@Base44e790@exe_y@@QAEXH@Z
// RELOC: 0x18 REL32 _Fun597800@4
void Obj7034b0::Init(int a) {
    m_30.Apply(a);
    Fun597800((char*)this + 0x20);
}

struct Base707910 {
    void* Get(int a);
};

struct Obj707a30 {
    void* Get(int a);
};

// FUNCTION: SpinTires.exe 0x00707a30 ?Get@Obj707a30@exe_y@@QAEPAXH@Z size=36
// RELOC: 0xc REL32 ?Get@Base707910@exe_y@@QAEPAXH@Z
void* Obj707a30::Get(int a) {
    void* r = ((Base707910*)((char*)this - 0x10))->Get(a);
    if (r)
        return *(void**)r;
    return *(void**)((char*)this + 0xC0);
}

struct Base595ad0 { void Apply(); };

// FUNCTION: SpinTires.exe 0x00709640 _Y00709640 size=37
// RELOC: 0x16 REL32 ?Apply@Base595ad0@exe_y@@QAEXXZ
extern "C" void Y00709640(void* base, int count) {
    for (int i = count - 1; i >= 0; --i)
        ((Base595ad0*)((char*)base + 4 + i * 8))->Apply();
}

extern "C" void __fastcall Fun6ddd50(void*);

// FUNCTION: SpinTires.exe 0x007097f0 _Y007097f0 size=39
// RELOC: 0x18 REL32 _Fun6ddd50
extern "C" void Y007097f0(void* base, int count) {
    for (int i = count - 1; i >= 0; --i)
        Fun6ddd50((char*)base + (i * 5 * 16));
}

struct Base710280 {
    void Apply(float f, int c);
};

struct Obj7115c0 : Base710280 {
    void* m_00;
    u8 m_pad04[0x0c];
    void* m_10;
    void* Init(float f, int c);
};
DECOMP_OFFSET_ASSERT(Obj7115c0, m_10, 0x10);

// FUNCTION: SpinTires.exe 0x007115c0 ?Init@Obj7115c0@exe_y@@QAEPAXMH@Z size=40
// RELOC: 0x11 REL32 ?Apply@Base710280@exe_y@@QAEXMH@Z
// RELOC: 0x17 DIR32 _g_exe_y_vtbl_bfa1bc
// RELOC: 0x1e DIR32 _g_exe_y_vtbl_bfa19c
void* Obj7115c0::Init(float f, int c) {
    Base710280::Apply(f, c);
    m_00 = &g_exe_y_vtbl_bfa1bc;
    m_10 = &g_exe_y_vtbl_bfa19c;
    return this;
}

extern "C" void* FUN_005a04e0();

struct Vtbl20 {
    virtual void m_00(); virtual void m_04(); virtual void m_08();
    virtual void m_0c(); virtual void m_10(); virtual void m_14();
    virtual void m_18(); virtual void m_1c(); virtual void m_20(int);
};
struct Holder20 { Vtbl20* m_vtbl; };

// FUNCTION: SpinTires.exe 0x00713140 _Y00713140 size=20
// RELOC: 0x1 REL32 _FUN_005a04e0
extern "C" void Y00713140(int a) {
    Holder20* h = (Holder20*)FUN_005a04e0();
    h->m_vtbl->m_20(a);
}



extern "C" u32 g_exe_y_vtbl_bfaf34;

struct Fun0073f6a0Obj {
    void Apply(int, int, int);
};

struct Obj71d840 {
    void* m_vtbl;
    void* Init(int a, int b, int c, int d);
};

// FUNCTION: SpinTires.exe 0x0071d840 ?Init@Obj71d840@exe_y@@QAEPAXHHHH@Z size=37
// RELOC: 0x15 REL32 ?Apply@Fun0073f6a0Obj@exe_y@@QAEXHHH@Z
// RELOC: 0x1b DIR32 _g_exe_y_vtbl_bfaf34
void* Obj71d840::Init(int a, int b, int c, int d) {
    ((Fun0073f6a0Obj*)this)->Apply(a, b, d);
    m_vtbl = &g_exe_y_vtbl_bfaf34;
    return this;
}

extern "C" void __cdecl Fun006fce60(void*);
extern "C" void FUN_0071e730();
extern "C" void FUN_0071e3f0();
extern "C" void FUN_0071e590();

// FUNCTION: SpinTires.exe 0x0071e8d0 _Y0071e8d0 size=37
// RELOC: 0x7 REL32 _Fun006fce60
// RELOC: 0x11 DIR32 _FUN_0071e730
// RELOC: 0x18 DIR32 _FUN_0071e3f0
// RELOC: 0x1f DIR32 _FUN_0071e590
extern "C" void Y0071e8d0(void* p) {
    Fun006fce60(p);
    *(void**)((char*)p + 0x28) = (void*)&FUN_0071e730;
    *(void**)((char*)p + 0x2C) = (void*)&FUN_0071e3f0;
    *(void**)((char*)p + 0x30) = (void*)&FUN_0071e590;
}


extern "C" void __cdecl Fun0073c0b0V(void*, float, float, int);

// FUNCTION: SpinTires.exe 0x00711bc0 _Y00711bc0 size=40
// RELOC: 0x20 REL32 _Fun0073c0b0V
extern "C" void Y00711bc0(int, void* b, float c, float d, int e, float) {
    Fun0073c0b0V((char*)b + 4, c, d, e);
}

// ---------------------------------------------------------------------------
// Second-pass coverage: shared-shape template extensions, virtual tail
// dispatchers, this-adjustor thunks and tail forwarders.
// ---------------------------------------------------------------------------

// Four-argument stdcall forwarders swapping their first two arguments.
extern "C" void __stdcall Fun00716f50(int, int, int, int);
extern "C" void __stdcall FUN_0071c750(int, int, int, int);
extern "C" void __stdcall FUN_0071e9d0(int, int, int, int);

// FUNCTION: SpinTires.exe 0x00719950 _Y00719950@16 size=28
// RELOC: 0x15 REL32 _Fun00716f50@16
extern "C" void __stdcall Y00719950(int a, int b, int c, int d) { Fun00716f50(b, a, c, d); }

// FUNCTION: SpinTires.exe 0x0071dc00 _Y0071dc00@16 size=28
// RELOC: 0x15 REL32 _FUN_0071c750@16
extern "C" void __stdcall Y0071dc00(int a, int b, int c, int d) { FUN_0071c750(b, a, c, d); }

// FUNCTION: SpinTires.exe 0x0071f070 _Y0071f070@16 size=28
// RELOC: 0x15 REL32 _FUN_0071e9d0@16
extern "C" void __stdcall Y0071f070(int a, int b, int c, int d) { FUN_0071e9d0(b, a, c, d); }

// Four-argument stdcall forwarders to cdecl callees: the callee cleans its
// pushed arguments, then the wrapper pops its own via `ret 0x10`.
extern "C" void Cdecl0071ea30(int, int, int, int);
extern "C" void Cdecl0071ea60(int, int, int, int);

// FUNCTION: SpinTires.exe 0x0071ea40 _Y0071ea40@16 size=31
// RELOC: 0x15 REL32 _Cdecl0071ea30
extern "C" void __stdcall Y0071ea40(int a, int b, int c, int d) { Cdecl0071ea30(a, b, c, d); }

// FUNCTION: SpinTires.exe 0x0071ed10 _Y0071ed10@16 size=31
// RELOC: 0x15 REL32 _Cdecl0071ea60
extern "C" void __stdcall Y0071ed10(int a, int b, int c, int d) { Cdecl0071ea60(a, b, c, d); }

extern "C" void Cdecl0071ecd0(int, int, int, int, int);

// FUNCTION: SpinTires.exe 0x0071ece0 _Y0071ece0@20 size=36
// RELOC: 0x1a REL32 _Cdecl0071ecd0
extern "C" void __stdcall Y0071ece0(int a, int b, int c, int d, int e) {
    Cdecl0071ecd0(a, b, c, d, e);
}

// Vtable-installing constructors sharing BaseInit::Init.
// FUNCTION: SpinTires.exe 0x00719930 @Y00719930@12 size=25
// RELOC: 0x9 REL32 ?Init@BaseInit@@QAEXH@Z
// RELOC: 0xf DIR32 _g_exe_y_vtbl_bfae24
extern "C" void* __fastcall Y00719930(void* self, int, int value) {
    ((BaseInit*)self)->Init(value);
    *(void**)self = &g_exe_y_vtbl_bfae24;
    return self;
}

// FUNCTION: SpinTires.exe 0x00719e00 @Y00719e00@12 size=25
// RELOC: 0x9 REL32 ?Init@BaseInit@@QAEXH@Z
// RELOC: 0xf DIR32 _g_exe_y_vtbl_bfae5c
extern "C" void* __fastcall Y00719e00(void* self, int, int value) {
    ((BaseInit*)self)->Init(value);
    *(void**)self = &g_exe_y_vtbl_bfae5c;
    return self;
}

// FUNCTION: SpinTires.exe 0x0071c530 _Y0071c530 size=18
extern "C" float Y0071c530(float v) { return sqrtf(v); }

// Additional virtual tail dispatchers through Obj10's vtable.
// FUNCTION: SpinTires.exe 0x0071be10 @Y0071be10@4 size=7
extern "C" int __fastcall Y0071be10(void* self) {
    typedef int (__thiscall *Fn)(Obj10*);
    void** const vt = *reinterpret_cast<void***>(self);
    return ((Fn)vt[0x1c / 4])((Obj10*)self);
}

// FUNCTION: SpinTires.exe 0x0071bf30 @Y0071bf30@4 size=7
extern "C" int __fastcall Y0071bf30(void* self) {
    typedef int (__thiscall *Fn)(Obj10*);
    void** const vt = *reinterpret_cast<void***>(self);
    return ((Fn)vt[0x0c / 4])((Obj10*)self);
}

// FUNCTION: SpinTires.exe 0x0071bf40 @Y0071bf40@4 size=7
extern "C" int __fastcall Y0071bf40(void* self) {
    typedef int (__thiscall *Fn)(Obj10*);
    void** const vt = *reinterpret_cast<void***>(self);
    return ((Fn)vt[0x14 / 4])((Obj10*)self);
}

// Double-indirection virtual tail dispatchers: the +0x0C field points to an
// object whose vtable slot is called directly.
struct InnerDispatch {
    virtual int m_00();
    virtual int m_04();
    virtual int m_08();
    virtual int m_0c();
    virtual int m_10();
    virtual int m_14();
    virtual int m_18();
    virtual int m_1c();
};
struct OuterDispatch {
    u8 m_pad00[0x0C];
    InnerDispatch* m_inner;   // +0x0C
};
DECOMP_OFFSET_ASSERT(OuterDispatch, m_inner, 0x0C);

// FUNCTION: SpinTires.exe 0x0071bfc0 @Y0071bfc0@4 size=10
extern "C" int __fastcall Y0071bfc0(void* self) {
    InnerDispatch* inner = ((OuterDispatch*)self)->m_inner;
    typedef int (__thiscall *Fn)(InnerDispatch*);
    void** const vt = *reinterpret_cast<void***>(inner);
    return ((Fn)vt[0x0c / 4])(inner);
}

// FUNCTION: SpinTires.exe 0x0071bfd0 @Y0071bfd0@4 size=10
extern "C" int __fastcall Y0071bfd0(void* self) {
    InnerDispatch* inner = ((OuterDispatch*)self)->m_inner;
    typedef int (__thiscall *Fn)(InnerDispatch*);
    void** const vt = *reinterpret_cast<void***>(inner);
    return ((Fn)vt[0x10 / 4])(inner);
}

// FUNCTION: SpinTires.exe 0x0071bfe0 @Y0071bfe0@4 size=10
extern "C" int __fastcall Y0071bfe0(void* self) {
    InnerDispatch* inner = ((OuterDispatch*)self)->m_inner;
    typedef int (__thiscall *Fn)(InnerDispatch*);
    void** const vt = *reinterpret_cast<void***>(inner);
    return ((Fn)vt[0x14 / 4])(inner);
}

// FUNCTION: SpinTires.exe 0x0071bff0 @Y0071bff0@4 size=10
extern "C" int __fastcall Y0071bff0(void* self) {
    InnerDispatch* inner = ((OuterDispatch*)self)->m_inner;
    typedef int (__thiscall *Fn)(InnerDispatch*);
    void** const vt = *reinterpret_cast<void***>(inner);
    return ((Fn)vt[0x1c / 4])(inner);
}

// Single `jmp <callee>` tail forwarders.
extern "C" void Y00705580();
extern "C" void Y00709f60();
extern "C" void Y0070c8a0();
extern "C" void Y007106c0();
extern "C" void Y00711440();

// FUNCTION: SpinTires.exe 0x00705530 _Y00705530 size=8
// RELOC: 0x4 REL32 _Y00705580
extern "C" void Y00705530() { Y00705580(); }

// FUNCTION: SpinTires.exe 0x00709ca0 _Y00709ca0 size=8
// RELOC: 0x4 REL32 _Y00709f60
extern "C" void Y00709ca0() { Y00709f60(); }

// FUNCTION: SpinTires.exe 0x0070c860 _Y0070c860 size=8
// RELOC: 0x4 REL32 _Y0070c8a0
extern "C" void Y0070c860() { Y0070c8a0(); }

// FUNCTION: SpinTires.exe 0x00710680 _Y00710680 size=8
// RELOC: 0x4 REL32 _Y007106c0
extern "C" void Y00710680() { Y007106c0(); }

// FUNCTION: SpinTires.exe 0x00711400 _Y00711400 size=8
// RELOC: 0x4 REL32 _Y00711440
extern "C" void Y00711400() { Y00711440(); }

// ---------------------------------------------------------------------------
// Second-pass blocker notes (coverage-only; no forced matches).
//
// * 0x705530 / 0x709ca0 / 0x70c860 / 0x710680 / 0x711400 (8 B, 50%):
//   `sub ecx, 8|0x10; jmp <Delete>` are this-adjustor thunks generated for a
//   secondary vtable whose target is a compiler-generated scalar deleting
//   destructor (??_G). The reconstructed 49 B targets are hand-written
//   `Delete(unsigned)` methods, so single-TU MSVC9 emits no ??_E thunk.
// * 0x703b50 + 27 siblings (23 B): `fucomi`+`fcmovnb`/`fcmovb` selects —
//   unwallable x87 idiom (PROJECT.md §5.8).
// * 0x703160 / 0x703190 / 0x712ed0 (37 B, 61.5%): first differing instruction
//   `push ecx; mov byte ptr [esp], 0` (1-byte stack slot) vs compiled
//   `push 0` (constant folded); stack-slot convention wall.
// * 0x704d40-family PushBack (55 B, 85.5–86.4%): target `lea eax,[...];
//   mov edx,[ecx]; mov [eax],edx` vs compiled `mov [eax+edx*4],ecx`
//   (register/schedule wall).
// * 0x7157a0/0x7157e0-family payload wrappers (54/59 B, 70.1–71.9%):
//   target hoists `mov [esp+8],eax` before argument pushes; single-TU O2
//   schedules the store after `lea ecx,[esp]; push ecx` (LTCG schedule wall).
// * 0x71be10 / 0x71bf30 / 0x71bf40 (7 B, 96.7%) and 0x71bfc0..0x71bff0
//   (10 B, 97.5%): target `mov eax,[eax+slot]; jmp eax` vs MSVC9
//   `mov edx,[eax+slot]; jmp edx` (register-coloring wall).
// * 0x71d760 / 0x71d950 (20/17 B): `flds g_exe_y_f_c56dc8; fst ...; fstp ...`
//   reuses ST(0); `/fp:precise` reloads the global for each store.
// ---------------------------------------------------------------------------

}  // namespace exe_y

// ===========================================================================
// Wave 31 exact-twin harvest (29 functions, 1710 B): residual byte-identical
// copies of already-matched templates from earlier exe units.  Every data
// reference is pinned with an explicit RELOC derived from the target bytes.
// ===========================================================================

// Externals for wave31 exact-twin families.  SpinTires.exe has no PE .reloc
// section, so every data reference is pinned with an explicit RELOC line.
extern "C" unsigned long g_exe_r_alloc;        // 0x00c9d034
extern "C" unsigned long g_exe_00c9d034;       // 0x00c9d034
extern "C" unsigned long g_EP_00C9D034;        // 0x00c9d034
extern "C" unsigned long g_S_Allocator_c9d034; // 0x00c9d034
extern "C" unsigned long g_EJ_Alloc_c9d034;    // 0x00c9d034
extern "C" unsigned long g_TlsIdx_00CBA834;    // 0x00CBA834
extern "C" unsigned long g_EM_TlsIndex;        // 0x00CBA834
extern "C" unsigned long g_O_TlsIndex;         // 0x00CBA834
extern "C" unsigned long g_ExeQ_CBA834;        // 0x00CBA834
extern "C" unsigned long g_ExeAB_TlsIndex;     // 0x00CBA834
extern "C" unsigned long g_ExeAB_00CBA834;     // 0x00CBA834
extern "C" unsigned long g_ExeT_TlsIndex;      // 0x00CBA834
extern "C" unsigned long g_Exe_V_CBA834;       // 0x00CBA834
extern "C" unsigned long g_AcTlsIndex;         // 0x00CBA834
extern "C" unsigned long g_exe_00cba834;       // 0x00CBA834
extern "C" unsigned long g_AS_TlsIndex;        // 0x00CBA834
extern "C" unsigned long g_AH_Alloc;           // 0x00c9d034
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern "C" void __cdecl FUN_00597460(void*, void*, int);
extern "C" int __cdecl FUN_005973d0(void*, void*, int, int);

namespace w31 {
// 0x00c9d034 allocator object: Deallocate lives at vtable slot 4 (+0x10).
struct Alloc2 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(void* p, u32 size);
    virtual void Slot3();
    virtual void Deallocate(void* p, u32 size);
};
struct DeallocVtblThis {
    void* m_slot0; void* m_slot1; void* m_slot2; void* m_slot3;
    void (__thiscall* m_dealloc)(void* self, void* p, u32 bytes);
};
DECOMP_OFFSET_ASSERT(DeallocVtblThis, m_dealloc, 0x10);

struct W31_GlobCont12 {
    void* m_data; int m_count; u32 m_flags;
};
DECOMP_OFFSET_ASSERT(W31_GlobCont12, m_flags, 0x08);

struct W31_Alloc12 {
    virtual void m0(); virtual void m1(); virtual void m2();
    virtual void m3(); virtual void Free(void* p, u32 bytes);
};

template<class T>
__forceinline T* PushBackPtr(T** data, u32* count, u32* cap, void* alloc, int elem_size) {
    if (*count == (*cap & 0x3fffffffu)) {
        FUN_00597460(alloc, data, elem_size);
    }
    return *data + (*count)++;
}
} // namespace w31

// Family: push-back pointer with stride 4 (2 sites, 48/46 B).
// FUNCTION: SpinTires.exe 0x00705490 ?Push@W31_PushBack4_705490@w31@@QAEPAHPAX@Z size=48
// RELOC: 0x19 REL32 _FUN_00597460
namespace w31 { struct W31_PushBack4_705490 {
    s32* m_data; u32 m_count; u32 m_capacity;
    s32* Push(void* alloc);
};
DECOMP_OFFSET_ASSERT(W31_PushBack4_705490, m_count, 0x04);
DECOMP_OFFSET_ASSERT(W31_PushBack4_705490, m_capacity, 0x08);
s32* W31_PushBack4_705490::Push(void* alloc) { return PushBackPtr(&m_data, &m_count, &m_capacity, alloc, 4); } }


// FUNCTION: SpinTires.exe 0x007054c0 ?Push@W31_PushBack4_7054c0@w31@@QAEPAHXZ size=46
// RELOC: 0x14 DIR32 _g_EP_00C9D034
// RELOC: 0x19 REL32 _FUN_00597460
namespace w31 { struct W31_PushBack4_7054c0 {
    s32* m_data; u32 m_count; u32 m_capacity;
    s32* Push();
};
DECOMP_OFFSET_ASSERT(W31_PushBack4_7054c0, m_count, 0x04);
DECOMP_OFFSET_ASSERT(W31_PushBack4_7054c0, m_capacity, 0x08);
s32* W31_PushBack4_7054c0::Push() { return PushBackPtr(&m_data, &m_count, &m_capacity, &g_EP_00C9D034, 4); } }


// Family: grow-forwarding wrapper (1 site, 23 B).
// FUNCTION: SpinTires.exe 0x00705840 ?Call@W31_WrapA_705840@w31@@QAEXII@Z size=23
// RELOC: 0xb DIR32 _g_exe_r_alloc
// RELOC: 0x10 REL32 ?Grow@W31_GrowTarget@w31@@QAEXPAXII@Z
namespace w31 { struct W31_GrowTarget { void Grow(void* alloc, u32 a, u32 b); };
struct W31_WrapA_705840 { void Call(u32 a, u32 b); };
void W31_WrapA_705840::Call(u32 a, u32 b) {
    ((W31_GrowTarget*)this)->Grow(&g_exe_r_alloc, a, b);
} }


// Family: 32-byte growing array (2 sites, 68 B).
// FUNCTION: SpinTires.exe 0x00707160 ?Grow@?$W31_Grow32Ctx@$0CA@@w31@@QAEPAEPAHH@Z size=68
// RELOC: 0x2d REL32 _FUN_005973d0
namespace w31 { template<int ElemSize> struct W31_Grow32Ctx {
    u8* m_data; int m_size; int m_capacity;
    u8* Grow(int* ctx, int n);
};
template<int ElemSize> u8* W31_Grow32Ctx<ElemSize>::Grow(int* ctx, int n) {
    int old = m_size;
    int want = old + n;
    if ((m_capacity & 0x3fffffff) < want) {
        int cap = (m_capacity & 0x3fffffff) * 2;
        if (want >= cap) cap = want;
        FUN_005973d0(ctx, this, cap, ElemSize);
    }
    u8* base = m_data;
    m_size += n;
    return base + old * ElemSize;
}
template struct W31_Grow32Ctx<32>;
typedef W31_Grow32Ctx<32> W31_Grow32_707160; }


// FUNCTION: SpinTires.exe 0x007071f0 ?Grow@?$W31_Grow32Glob@$0CA@@w31@@QAEPAEH@Z size=68
// RELOC: 0x2d REL32 _FUN_005973d0
namespace w31 { template<int ElemSize> struct W31_Grow32Glob {
    u8* m_data; int m_size; int m_capacity;
    u8* Grow(int n);
};
template<int ElemSize> u8* W31_Grow32Glob<ElemSize>::Grow(int n) {
    int old = m_size;
    int want = old + n;
    if ((m_capacity & 0x3fffffff) < want) {
        int cap = (m_capacity & 0x3fffffff) * 2;
        if (want >= cap) cap = want;
        FUN_005973d0((int*)0x00c9d034, this, cap, ElemSize);
    }
    u8* base = m_data;
    m_size += n;
    return base + old * ElemSize;
}
template struct W31_Grow32Glob<32>;
typedef W31_Grow32Glob<32> W31_Grow32_7071f0; }


// Family: global-allocator vector release (stride 8/16/32, 60/63 B).
// FUNCTION: SpinTires.exe 0x00707260 ?Release@W31_RelVec32_707260@w31@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_exe_r_alloc
// RELOC: 0x27 DIR32 _g_exe_r_alloc
namespace w31 { struct W31_RelVec32_707260 {
    u32* m_first; u32 m_count; u32 m_cap;
    void Release();
};
DECOMP_OFFSET_ASSERT(W31_RelVec32_707260, m_cap, 0x08);
void W31_RelVec32_707260::Release() {
    m_count = 0;
    u32 cap = m_cap;
    if ((cap & 0x80000000u) == 0)
        ((Alloc2*)&g_exe_r_alloc)->Deallocate(m_first, (cap & 0x3fffffffu) * 32);
    m_first = 0; m_cap = 0x80000000u;
} }


// FUNCTION: SpinTires.exe 0x00715470 ?Release@W31_RelVec8_715470@w31@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_exe_r_alloc
// RELOC: 0x2a DIR32 _g_exe_r_alloc
namespace w31 { struct W31_RelVec8_715470 {
    u32* m_first; u32 m_count; u32 m_cap;
    void Release();
};
DECOMP_OFFSET_ASSERT(W31_RelVec8_715470, m_cap, 0x08);
void W31_RelVec8_715470::Release() {
    m_count = 0;
    u32 cap = m_cap;
    if ((cap & 0x80000000u) == 0)
        ((Alloc2*)&g_exe_r_alloc)->Deallocate(m_first, (cap & 0x3fffffffu) * 8);
    m_first = 0; m_cap = 0x80000000u;
} }


// FUNCTION: SpinTires.exe 0x007154d0 ?Release@W31_RelVec8_7154d0@w31@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_exe_r_alloc
// RELOC: 0x2a DIR32 _g_exe_r_alloc
namespace w31 { struct W31_RelVec8_7154d0 {
    u32* m_first; u32 m_count; u32 m_cap;
    void Release();
};
DECOMP_OFFSET_ASSERT(W31_RelVec8_7154d0, m_cap, 0x08);
void W31_RelVec8_7154d0::Release() {
    m_count = 0;
    u32 cap = m_cap;
    if ((cap & 0x80000000u) == 0)
        ((Alloc2*)&g_exe_r_alloc)->Deallocate(m_first, (cap & 0x3fffffffu) * 8);
    m_first = 0; m_cap = 0x80000000u;
} }


// FUNCTION: SpinTires.exe 0x00715590 ?Release@W31_RelVec8_715590@w31@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_exe_r_alloc
// RELOC: 0x2a DIR32 _g_exe_r_alloc
namespace w31 { struct W31_RelVec8_715590 {
    u32* m_first; u32 m_count; u32 m_cap;
    void Release();
};
DECOMP_OFFSET_ASSERT(W31_RelVec8_715590, m_cap, 0x08);
void W31_RelVec8_715590::Release() {
    m_count = 0;
    u32 cap = m_cap;
    if ((cap & 0x80000000u) == 0)
        ((Alloc2*)&g_exe_r_alloc)->Deallocate(m_first, (cap & 0x3fffffffu) * 8);
    m_first = 0; m_cap = 0x80000000u;
} }



// FUNCTION: SpinTires.exe 0x00709670 ?Release@W31_RelVec16_709670@w31@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_EJ_Alloc_c9d034
// RELOC: 0x27 DIR32 _g_EJ_Alloc_c9d034
namespace w31 { struct W31_RelVec16_709670 {
    u32* m_first; u32 m_count; u32 m_cap;
    void Release();
};
DECOMP_OFFSET_ASSERT(W31_RelVec16_709670, m_cap, 0x08);
void W31_RelVec16_709670::Release() {
    m_count = 0;
    u32 cap = m_cap;
    if ((cap & 0x80000000u) == 0)
        ((Alloc2*)&g_EJ_Alloc_c9d034)->Deallocate(m_first, (cap & 0x3fffffffu) * 16);
    m_first = 0; m_cap = 0x80000000u;
} }


// FUNCTION: SpinTires.exe 0x007096e0 ?Release@W31_RelVec16_7096e0@w31@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_EJ_Alloc_c9d034
// RELOC: 0x27 DIR32 _g_EJ_Alloc_c9d034
namespace w31 { struct W31_RelVec16_7096e0 {
    u32* m_first; u32 m_count; u32 m_cap;
    void Release();
};
DECOMP_OFFSET_ASSERT(W31_RelVec16_7096e0, m_cap, 0x08);
void W31_RelVec16_7096e0::Release() {
    m_count = 0;
    u32 cap = m_cap;
    if ((cap & 0x80000000u) == 0)
        ((Alloc2*)&g_EJ_Alloc_c9d034)->Deallocate(m_first, (cap & 0x3fffffffu) * 16);
    m_first = 0; m_cap = 0x80000000u;
} }


// Family: tagged-buffer release with caller-supplied allocator (57/60 B).
// FUNCTION: SpinTires.exe 0x00709600 ?ReleaseWithAlloc@W31_TaggedBuf16_709600@w31@@QAEXPAX@Z size=57
namespace w31 { struct W31_TaggedBuf16_709600 {
    u8* m_data; u32 m_size; u32 m_cap;
    void ReleaseWithAlloc(void* alloc);
};
DECOMP_OFFSET_ASSERT(W31_TaggedBuf16_709600, m_cap, 0x08);
void W31_TaggedBuf16_709600::ReleaseWithAlloc(void* alloc) {
    u32 cap = m_cap;
    m_size = 0;
    if ((cap & 0x80000000u) == 0) {
        DeallocVtblThis* vt = *(DeallocVtblThis**)alloc;
        vt->m_dealloc(alloc, m_data, (cap & 0x3fffffffu) * 16);
    }
    m_data = 0;
    m_cap = 0x80000000u;
} }


// FUNCTION: SpinTires.exe 0x00715430 ?ReleaseWithAlloc@W31_TaggedBuf8_715430@w31@@QAEXPAX@Z size=60
namespace w31 { struct W31_TaggedBuf8_715430 {
    u8* m_data; u32 m_size; u32 m_cap;
    void ReleaseWithAlloc(void* alloc);
};
DECOMP_OFFSET_ASSERT(W31_TaggedBuf8_715430, m_cap, 0x08);
void W31_TaggedBuf8_715430::ReleaseWithAlloc(void* alloc) {
    u32 cap = m_cap;
    m_size = 0;
    if ((cap & 0x80000000u) == 0) {
        DeallocVtblThis* vt = *(DeallocVtblThis**)alloc;
        vt->m_dealloc(alloc, m_data, (cap & 0x3fffffffu) * 8);
    }
    m_data = 0;
    m_cap = 0x80000000u;
} }



// Family: append-uninitialised array (66 B).
// FUNCTION: SpinTires.exe 0x0070bfe0 ?Append@W31_AppendU_70bfe0@w31@@QAEPAIPAXH@Z size=66
// RELOC: 0x2d REL32 _FUN_005973d0
namespace w31 { struct W31_AppendU_70bfe0 {
    u32* m_first; u32 m_count; u32 m_cap;
    u32* Append(void* alloc, int n);
};
DECOMP_OFFSET_ASSERT(W31_AppendU_70bfe0, m_cap, 0x08);
u32* W31_AppendU_70bfe0::Append(void* alloc, int n) {
    int old = m_count;
    int need = old + n;
    int cap = m_cap & 0x3fffffff;
    if (cap < need) {
        cap += cap;
        if (need >= cap) cap = need;
        FUN_005973d0(alloc, this, cap, 4);
    }
    m_count += n;
    return m_first + old;
} }


// FUNCTION: SpinTires.exe 0x007110b0 ?Append@W31_AppendU_7110b0@w31@@QAEPAIPAXH@Z size=66
// RELOC: 0x2d REL32 _FUN_005973d0
namespace w31 { struct W31_AppendU_7110b0 {
    u32* m_first; u32 m_count; u32 m_cap;
    u32* Append(void* alloc, int n);
};
DECOMP_OFFSET_ASSERT(W31_AppendU_7110b0, m_cap, 0x08);
u32* W31_AppendU_7110b0::Append(void* alloc, int n) {
    int old = m_count;
    int need = old + n;
    int cap = m_cap & 0x3fffffff;
    if (cap < need) {
        cap += cap;
        if (need >= cap) cap = need;
        FUN_005973d0(alloc, this, cap, 4);
    }
    m_count += n;
    return m_first + old;
} }


// FUNCTION: SpinTires.exe 0x0070c200 ?Append@W31_AppendUG_70c200@w31@@QAEPAIH@Z size=66
// RELOC: 0x28 DIR32 _g_exe_r_alloc
// RELOC: 0x2d REL32 _FUN_005973d0
namespace w31 { struct W31_AppendUG_70c200 {
    u32* m_first; u32 m_count; u32 m_cap;
    u32* Append(int n);
};
DECOMP_OFFSET_ASSERT(W31_AppendUG_70c200, m_cap, 0x08);
u32* W31_AppendUG_70c200::Append(int n) {
    int old = m_count;
    int need = old + n;
    int cap = m_cap & 0x3fffffff;
    if (cap < need) {
        cap += cap;
        if (need >= cap) cap = need;
        FUN_005973d0(&g_exe_r_alloc, this, cap, 4);
    }
    m_count += n;
    return m_first + old;
} }


// FUNCTION: SpinTires.exe 0x00711140 ?Append@W31_AppendUG_711140@w31@@QAEPAIH@Z size=66
// RELOC: 0x28 DIR32 _g_exe_r_alloc
// RELOC: 0x2d REL32 _FUN_005973d0
namespace w31 { struct W31_AppendUG_711140 {
    u32* m_first; u32 m_count; u32 m_cap;
    u32* Append(int n);
};
DECOMP_OFFSET_ASSERT(W31_AppendUG_711140, m_cap, 0x08);
u32* W31_AppendUG_711140::Append(int n) {
    int old = m_count;
    int need = old + n;
    int cap = m_cap & 0x3fffffff;
    if (cap < need) {
        cap += cap;
        if (need >= cap) cap = need;
        FUN_005973d0(&g_exe_r_alloc, this, cap, 4);
    }
    m_count += n;
    return m_first + old;
} }


// Family: byte-array append with 12-byte stride (69 B).
// FUNCTION: SpinTires.exe 0x0070c320 ?Append@W31_Append12_70c320@w31@@QAEPAEPAXH@Z size=69
// RELOC: 0x2d REL32 _FUN_005973d0
namespace w31 { struct W31_Append12_70c320 {
    u8* m_first; int m_count; u32 m_cap;
    u8* Append(void* alloc, int n);
};
DECOMP_OFFSET_ASSERT(W31_Append12_70c320, m_cap, 0x08);
u8* W31_Append12_70c320::Append(void* alloc, int n) {
    int old = m_count;
    int need = old + n;
    int cap = m_cap & 0x3fffffff;
    if (cap < need) {
        cap += cap;
        if (need >= cap) cap = need;
        FUN_005973d0(alloc, this, cap, 12);
    }
    m_count += n;
    return m_first + old * 12;
} }


// FUNCTION: SpinTires.exe 0x0070c4b0 ?AppendGlobal@W31_Append12G_70c4b0@w31@@QAEPAEH@Z size=69
// RELOC: 0x2d REL32 _FUN_005973d0
namespace w31 { struct W31_Append12G_70c4b0 {
    u8* m_first; int m_count; u32 m_cap;
    u8* AppendGlobal(int n);
};
DECOMP_OFFSET_ASSERT(W31_Append12G_70c4b0, m_cap, 0x08);
u8* W31_Append12G_70c4b0::AppendGlobal(int n) {
    int old = m_count;
    int need = old + n;
    int cap = m_cap & 0x3fffffff;
    if (cap < need) {
        cap += cap;
        if (need >= cap) cap = need;
        FUN_005973d0((void*)0x00c9d034, this, cap, 12);
    }
    m_count += n;
    return m_first + old * 12;
} }


// Family: buffer release with explicit allocator (61 B).
// FUNCTION: SpinTires.exe 0x0070c3f0 ?Release@W31_BufRelA_70c3f0@w31@@QAEXPAUW31_Alloc12@2@@Z size=61
namespace w31 { struct W31_BufRelA_70c3f0 {
    void* m_ptr; int m_count; u32 m_size;
    void Release(W31_Alloc12* a);
};
DECOMP_OFFSET_ASSERT(W31_BufRelA_70c3f0, m_size, 0x08);
void W31_BufRelA_70c3f0::Release(W31_Alloc12* a) {
    m_count = 0;
    if (!(m_size & 0x80000000u)) a->Free(m_ptr, (m_size & 0x3fffffffu) * 12);
    m_ptr = 0; m_size = 0x80000000u;
} }


// FUNCTION: SpinTires.exe 0x007165c0 ?Release@W31_BufRelA_7165c0@w31@@QAEXPAUW31_Alloc12@2@@Z size=61
namespace w31 { struct W31_BufRelA_7165c0 {
    void* m_ptr; int m_count; u32 m_size;
    void Release(W31_Alloc12* a);
};
DECOMP_OFFSET_ASSERT(W31_BufRelA_7165c0, m_size, 0x08);
void W31_BufRelA_7165c0::Release(W31_Alloc12* a) {
    m_count = 0;
    if (!(m_size & 0x80000000u)) a->Free(m_ptr, (m_size & 0x3fffffffu) * 12);
    m_ptr = 0; m_size = 0x80000000u;
} }



// Family: tagged-buffer release through vtable (58 B).
// FUNCTION: SpinTires.exe 0x0070c430 ?ReleaseWithAlloc@W31_BufVec28_70c430@w31@@QAEXPAX@Z size=58
namespace w31 { struct W31_BufVec28_70c430 {
    void* m_data; int m_size; u32 m_cap;
    void ReleaseWithAlloc(void* alloc);
};
DECOMP_OFFSET_ASSERT(W31_BufVec28_70c430, m_cap, 0x08);
void W31_BufVec28_70c430::ReleaseWithAlloc(void* alloc) {
    u32 cap = m_cap;
    m_size = 0;
    if ((cap & 0x80000000u) == 0) {
        DeallocVtblThis* vt = *(DeallocVtblThis**)alloc;
        vt->m_dealloc(alloc, m_data, (cap & 0x3fffffffu) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000u;
} }


// FUNCTION: SpinTires.exe 0x0070c470 ?ReleaseWithAlloc@W31_BufVec28_70c470@w31@@QAEXPAX@Z size=58
namespace w31 { struct W31_BufVec28_70c470 {
    void* m_data; int m_size; u32 m_cap;
    void ReleaseWithAlloc(void* alloc);
};
DECOMP_OFFSET_ASSERT(W31_BufVec28_70c470, m_cap, 0x08);
void W31_BufVec28_70c470::ReleaseWithAlloc(void* alloc) {
    u32 cap = m_cap;
    m_size = 0;
    if ((cap & 0x80000000u) == 0) {
        DeallocVtblThis* vt = *(DeallocVtblThis**)alloc;
        vt->m_dealloc(alloc, m_data, (cap & 0x3fffffffu) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000u;
} }


// FUNCTION: SpinTires.exe 0x00711100 ?ReleaseWithAlloc@W31_BufVec28_711100@w31@@QAEXPAX@Z size=58
namespace w31 { struct W31_BufVec28_711100 {
    void* m_data; int m_size; u32 m_cap;
    void ReleaseWithAlloc(void* alloc);
};
DECOMP_OFFSET_ASSERT(W31_BufVec28_711100, m_cap, 0x08);
void W31_BufVec28_711100::ReleaseWithAlloc(void* alloc) {
    u32 cap = m_cap;
    m_size = 0;
    if ((cap & 0x80000000u) == 0) {
        DeallocVtblThis* vt = *(DeallocVtblThis**)alloc;
        vt->m_dealloc(alloc, m_data, (cap & 0x3fffffffu) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000u;
} }


// Family: fastcall global release with 12-byte stride (64 B).
// FUNCTION: SpinTires.exe 0x0070c580 @FUN_0070c580@4 size=64
// RELOC: 0x15 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x2b DIR32 _g_S_Allocator_c9d034
extern "C" void __fastcall FUN_0070c580(w31::W31_GlobCont12* self);
extern "C" void __fastcall FUN_0070c580(w31::W31_GlobCont12* self) {
    self->m_count = 0;
    if (!(self->m_flags & 0x80000000)) {
        ((w31::Alloc2*)&g_S_Allocator_c9d034)->Deallocate(self->m_data, (self->m_flags & 0x3fffffff) * 12);
    }
    self->m_data = 0; self->m_flags = 0x80000000;
}


// FUNCTION: SpinTires.exe 0x0070c640 @FUN_0070c640@4 size=64
// RELOC: 0x15 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x2b DIR32 _g_S_Allocator_c9d034
extern "C" void __fastcall FUN_0070c640(w31::W31_GlobCont12* self);
extern "C" void __fastcall FUN_0070c640(w31::W31_GlobCont12* self) {
    self->m_count = 0;
    if (!(self->m_flags & 0x80000000)) {
        ((w31::Alloc2*)&g_S_Allocator_c9d034)->Deallocate(self->m_data, (self->m_flags & 0x3fffffff) * 12);
    }
    self->m_data = 0; self->m_flags = 0x80000000;
}


// FUNCTION: SpinTires.exe 0x00716600 @FUN_00716600@4 size=64
// RELOC: 0x15 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x2b DIR32 _g_S_Allocator_c9d034
extern "C" void __fastcall FUN_00716600(w31::W31_GlobCont12* self);
extern "C" void __fastcall FUN_00716600(w31::W31_GlobCont12* self) {
    self->m_count = 0;
    if (!(self->m_flags & 0x80000000)) {
        ((w31::Alloc2*)&g_S_Allocator_c9d034)->Deallocate(self->m_data, (self->m_flags & 0x3fffffff) * 12);
    }
    self->m_data = 0; self->m_flags = 0x80000000;
}


// FUNCTION: SpinTires.exe 0x00716640 @FUN_00716640@4 size=64
// RELOC: 0x15 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x2b DIR32 _g_S_Allocator_c9d034
extern "C" void __fastcall FUN_00716640(w31::W31_GlobCont12* self);
extern "C" void __fastcall FUN_00716640(w31::W31_GlobCont12* self) {
    self->m_count = 0;
    if (!(self->m_flags & 0x80000000)) {
        ((w31::Alloc2*)&g_S_Allocator_c9d034)->Deallocate(self->m_data, (self->m_flags & 0x3fffffff) * 12);
    }
    self->m_data = 0; self->m_flags = 0x80000000;
}


// Family: virtual slot-4 tail forward with doubled index (1 site, 17 B).
// FUNCTION: SpinTires.exe 0x0071f590 ?F@W31_Fwd17_71f590@w31@@QAEXHH@Z size=17
namespace w31 { struct W31_IfaceV {
    virtual void m00(); virtual void m04(); virtual void m08(); virtual void m0C();
    virtual void m10(int a, int b);
};
struct W31_Fwd17_71f590 : W31_IfaceV { void F(int a, int b); };
void W31_Fwd17_71f590::F(int a, int b) { m10(a, b * 2); }
}


// ---------------------------------------------------------------------------
// Wave 31 harvest notes: claimed 29/29 candidates at 100.0% MATCH (1710 B
// exact); 0 skips.  Every DIR32/REL32 is pinned from the target byte stream.
// ---------------------------------------------------------------------------

// ===========================================================================
// Wave 37: Havok hkpSymmetricAgentLinearCast / hkpSymmetricAgent templates
//   - staticLinearCast (252 B x 4 = 1,008 B)
//   - linearCast       (225 B x 6 = 1,350 B)
//   - processCollision (357 B x 6 = 2,142 B)
//   Total: 16 functions, 4,500 B
// ===========================================================================
namespace exe_y_hk {

#define Y_DECL_SLC(name) struct name { static void __cdecl innerStaticLinearCast(const void*, const void*, const hk_sym::HkLinearCastInput*, hk_sym::HkFlipCastCollector*, hk_sym::HkFlipCastCollector*); }
#define Y_DECL_LC(name)  struct name { void __thiscall innerLinearCast(const void*, const void*, const hk_sym::HkLinearCastInput*, hk_sym::HkFlipCastCollector*, hk_sym::HkFlipCastCollector*); }
#define Y_DECL_PC(name)  struct name { void __thiscall innerProcessCollision(const void*, const void*, const void*, hk_sym::HkProcessOutput*); }

Y_DECL_SLC(SLC_712f80);
Y_DECL_SLC(SLC_715320);
Y_DECL_SLC(SLC_71dac0);
Y_DECL_SLC(SLC_71de80);

Y_DECL_LC(LC_715cd0);
Y_DECL_LC(LC_715f80);
Y_DECL_LC(LC_716a60);
Y_DECL_LC(LC_71b4d0);
Y_DECL_LC(LC_71dfc0);
Y_DECL_LC(LC_71f320);

Y_DECL_PC(PC_715840);
Y_DECL_PC(PC_715ab0);
Y_DECL_PC(PC_716850);
Y_DECL_PC(PC_71b2e0);
Y_DECL_PC(PC_71e0f0);
Y_DECL_PC(PC_71f110);

#undef Y_DECL_SLC
#undef Y_DECL_LC
#undef Y_DECL_PC

} // namespace exe_y_hk

// staticLinearCast (252 B x 4 = 1,008 B)
// FUNCTION: SpinTires.exe 0x00712f80 ?staticLinearCast@?$HkSymmetricAgent@USLC_712f80@exe_y_hk@@@hk_sym@@SAXPBX0PBUHkLinearCastInput@2@PAX2@Z size=252
// RELOC: 0x50 DIR32 _g_HkRealMax_c56dc8
// RELOC: 0x7f DIR32 _g_HkFlipCastCollectorVtbl_bf663c
// RELOC: 0xcb REL32 ?innerStaticLinearCast@SLC_712f80@exe_y_hk@@SAXPBX0PBUHkLinearCastInput@hk_sym@@PAUHkFlipCastCollector@4@2@Z
// RELOC: 0xef REL32 ?innerStaticLinearCast@SLC_712f80@exe_y_hk@@SAXPBX0PBUHkLinearCastInput@hk_sym@@PAUHkFlipCastCollector@4@2@Z
template void hk_sym::HkSymmetricAgent<exe_y_hk::SLC_712f80>::staticLinearCast(const void*, const void*, const hk_sym::HkLinearCastInput*, void*, void*);

// FUNCTION: SpinTires.exe 0x00715320 ?staticLinearCast@?$HkSymmetricAgent@USLC_715320@exe_y_hk@@@hk_sym@@SAXPBX0PBUHkLinearCastInput@2@PAX2@Z size=252
// RELOC: 0x50 DIR32 _g_HkRealMax_c56dc8
// RELOC: 0x7f DIR32 _g_HkFlipCastCollectorVtbl_bf663c
// RELOC: 0xcb REL32 ?innerStaticLinearCast@SLC_715320@exe_y_hk@@SAXPBX0PBUHkLinearCastInput@hk_sym@@PAUHkFlipCastCollector@4@2@Z
// RELOC: 0xef REL32 ?innerStaticLinearCast@SLC_715320@exe_y_hk@@SAXPBX0PBUHkLinearCastInput@hk_sym@@PAUHkFlipCastCollector@4@2@Z
template void hk_sym::HkSymmetricAgent<exe_y_hk::SLC_715320>::staticLinearCast(const void*, const void*, const hk_sym::HkLinearCastInput*, void*, void*);

// FUNCTION: SpinTires.exe 0x0071dac0 ?staticLinearCast@?$HkSymmetricAgent@USLC_71dac0@exe_y_hk@@@hk_sym@@SAXPBX0PBUHkLinearCastInput@2@PAX2@Z size=252
// RELOC: 0x50 DIR32 _g_HkRealMax_c56dc8
// RELOC: 0x7f DIR32 _g_HkFlipCastCollectorVtbl_bf663c
// RELOC: 0xcb REL32 ?innerStaticLinearCast@SLC_71dac0@exe_y_hk@@SAXPBX0PBUHkLinearCastInput@hk_sym@@PAUHkFlipCastCollector@4@2@Z
// RELOC: 0xef REL32 ?innerStaticLinearCast@SLC_71dac0@exe_y_hk@@SAXPBX0PBUHkLinearCastInput@hk_sym@@PAUHkFlipCastCollector@4@2@Z
template void hk_sym::HkSymmetricAgent<exe_y_hk::SLC_71dac0>::staticLinearCast(const void*, const void*, const hk_sym::HkLinearCastInput*, void*, void*);

// FUNCTION: SpinTires.exe 0x0071de80 ?staticLinearCast@?$HkSymmetricAgent@USLC_71de80@exe_y_hk@@@hk_sym@@SAXPBX0PBUHkLinearCastInput@2@PAX2@Z size=252
// RELOC: 0x50 DIR32 _g_HkRealMax_c56dc8
// RELOC: 0x7f DIR32 _g_HkFlipCastCollectorVtbl_bf663c
// RELOC: 0xcb REL32 ?innerStaticLinearCast@SLC_71de80@exe_y_hk@@SAXPBX0PBUHkLinearCastInput@hk_sym@@PAUHkFlipCastCollector@4@2@Z
// RELOC: 0xef REL32 ?innerStaticLinearCast@SLC_71de80@exe_y_hk@@SAXPBX0PBUHkLinearCastInput@hk_sym@@PAUHkFlipCastCollector@4@2@Z
template void hk_sym::HkSymmetricAgent<exe_y_hk::SLC_71de80>::staticLinearCast(const void*, const void*, const hk_sym::HkLinearCastInput*, void*, void*);

// linearCast (225 B x 6 = 1,350 B)
// FUNCTION: SpinTires.exe 0x00715cd0 ?linearCast@?$HkSymmetricAgent@ULC_715cd0@exe_y_hk@@@hk_sym@@QAEXPBX0PBUHkLinearCastInput@2@PAX2@Z size=225
// RELOC: 0x52 DIR32 _g_HkRealMax_c56dc8
// RELOC: 0x81 DIR32 _g_HkFlipCastCollectorVtbl_bf663c
// RELOC: 0xd5 REL32 ?innerLinearCast@LC_715cd0@exe_y_hk@@QAEXPBX0PBUHkLinearCastInput@hk_sym@@PAUHkFlipCastCollector@4@2@Z
template void hk_sym::HkSymmetricAgent<exe_y_hk::LC_715cd0>::linearCast(const void*, const void*, const hk_sym::HkLinearCastInput*, void*, void*);

// FUNCTION: SpinTires.exe 0x00715f80 ?linearCast@?$HkSymmetricAgent@ULC_715f80@exe_y_hk@@@hk_sym@@QAEXPBX0PBUHkLinearCastInput@2@PAX2@Z size=225
// RELOC: 0x52 DIR32 _g_HkRealMax_c56dc8
// RELOC: 0x81 DIR32 _g_HkFlipCastCollectorVtbl_bf663c
// RELOC: 0xd5 REL32 ?innerLinearCast@LC_715f80@exe_y_hk@@QAEXPBX0PBUHkLinearCastInput@hk_sym@@PAUHkFlipCastCollector@4@2@Z
template void hk_sym::HkSymmetricAgent<exe_y_hk::LC_715f80>::linearCast(const void*, const void*, const hk_sym::HkLinearCastInput*, void*, void*);

// FUNCTION: SpinTires.exe 0x00716a60 ?linearCast@?$HkSymmetricAgent@ULC_716a60@exe_y_hk@@@hk_sym@@QAEXPBX0PBUHkLinearCastInput@2@PAX2@Z size=225
// RELOC: 0x52 DIR32 _g_HkRealMax_c56dc8
// RELOC: 0x81 DIR32 _g_HkFlipCastCollectorVtbl_bf663c
// RELOC: 0xd5 REL32 ?innerLinearCast@LC_716a60@exe_y_hk@@QAEXPBX0PBUHkLinearCastInput@hk_sym@@PAUHkFlipCastCollector@4@2@Z
template void hk_sym::HkSymmetricAgent<exe_y_hk::LC_716a60>::linearCast(const void*, const void*, const hk_sym::HkLinearCastInput*, void*, void*);

// FUNCTION: SpinTires.exe 0x0071b4d0 ?linearCast@?$HkSymmetricAgent@ULC_71b4d0@exe_y_hk@@@hk_sym@@QAEXPBX0PBUHkLinearCastInput@2@PAX2@Z size=225
// RELOC: 0x52 DIR32 _g_HkRealMax_c56dc8
// RELOC: 0x81 DIR32 _g_HkFlipCastCollectorVtbl_bf663c
// RELOC: 0xd5 REL32 ?innerLinearCast@LC_71b4d0@exe_y_hk@@QAEXPBX0PBUHkLinearCastInput@hk_sym@@PAUHkFlipCastCollector@4@2@Z
template void hk_sym::HkSymmetricAgent<exe_y_hk::LC_71b4d0>::linearCast(const void*, const void*, const hk_sym::HkLinearCastInput*, void*, void*);

// FUNCTION: SpinTires.exe 0x0071dfc0 ?linearCast@?$HkSymmetricAgent@ULC_71dfc0@exe_y_hk@@@hk_sym@@QAEXPBX0PBUHkLinearCastInput@2@PAX2@Z size=225
// RELOC: 0x52 DIR32 _g_HkRealMax_c56dc8
// RELOC: 0x81 DIR32 _g_HkFlipCastCollectorVtbl_bf663c
// RELOC: 0xd5 REL32 ?innerLinearCast@LC_71dfc0@exe_y_hk@@QAEXPBX0PBUHkLinearCastInput@hk_sym@@PAUHkFlipCastCollector@4@2@Z
template void hk_sym::HkSymmetricAgent<exe_y_hk::LC_71dfc0>::linearCast(const void*, const void*, const hk_sym::HkLinearCastInput*, void*, void*);

// FUNCTION: SpinTires.exe 0x0071f320 ?linearCast@?$HkSymmetricAgent@ULC_71f320@exe_y_hk@@@hk_sym@@QAEXPBX0PBUHkLinearCastInput@2@PAX2@Z size=225
// RELOC: 0x52 DIR32 _g_HkRealMax_c56dc8
// RELOC: 0x81 DIR32 _g_HkFlipCastCollectorVtbl_bf663c
// RELOC: 0xd5 REL32 ?innerLinearCast@LC_71f320@exe_y_hk@@QAEXPBX0PBUHkLinearCastInput@hk_sym@@PAUHkFlipCastCollector@4@2@Z
template void hk_sym::HkSymmetricAgent<exe_y_hk::LC_71f320>::linearCast(const void*, const void*, const hk_sym::HkLinearCastInput*, void*, void*);

// processCollision (357 B x 6 = 2,142 B)
// FUNCTION: SpinTires.exe 0x00715840 ?processCollision@?$HkSymmetricAgent@UPC_715840@exe_y_hk@@@hk_sym@@QAEXPBX00PAUHkProcessOutput@2@@Z size=357
// RELOC: 0x28 REL32 ?innerProcessCollision@PC_715840@exe_y_hk@@QAEXPBX00PAUHkProcessOutput@hk_sym@@@Z
template void hk_sym::HkSymmetricAgent<exe_y_hk::PC_715840>::processCollision(const void*, const void*, const void*, hk_sym::HkProcessOutput*);

// FUNCTION: SpinTires.exe 0x00715ab0 ?processCollision@?$HkSymmetricAgent@UPC_715ab0@exe_y_hk@@@hk_sym@@QAEXPBX00PAUHkProcessOutput@2@@Z size=357
// RELOC: 0x28 REL32 ?innerProcessCollision@PC_715ab0@exe_y_hk@@QAEXPBX00PAUHkProcessOutput@hk_sym@@@Z
template void hk_sym::HkSymmetricAgent<exe_y_hk::PC_715ab0>::processCollision(const void*, const void*, const void*, hk_sym::HkProcessOutput*);

// FUNCTION: SpinTires.exe 0x00716850 ?processCollision@?$HkSymmetricAgent@UPC_716850@exe_y_hk@@@hk_sym@@QAEXPBX00PAUHkProcessOutput@2@@Z size=357
// RELOC: 0x28 REL32 ?innerProcessCollision@PC_716850@exe_y_hk@@QAEXPBX00PAUHkProcessOutput@hk_sym@@@Z
template void hk_sym::HkSymmetricAgent<exe_y_hk::PC_716850>::processCollision(const void*, const void*, const void*, hk_sym::HkProcessOutput*);

// FUNCTION: SpinTires.exe 0x0071b2e0 ?processCollision@?$HkSymmetricAgent@UPC_71b2e0@exe_y_hk@@@hk_sym@@QAEXPBX00PAUHkProcessOutput@2@@Z size=357
// RELOC: 0x28 REL32 ?innerProcessCollision@PC_71b2e0@exe_y_hk@@QAEXPBX00PAUHkProcessOutput@hk_sym@@@Z
template void hk_sym::HkSymmetricAgent<exe_y_hk::PC_71b2e0>::processCollision(const void*, const void*, const void*, hk_sym::HkProcessOutput*);

// FUNCTION: SpinTires.exe 0x0071e0f0 ?processCollision@?$HkSymmetricAgent@UPC_71e0f0@exe_y_hk@@@hk_sym@@QAEXPBX00PAUHkProcessOutput@2@@Z size=357
// RELOC: 0x28 REL32 ?innerProcessCollision@PC_71e0f0@exe_y_hk@@QAEXPBX00PAUHkProcessOutput@hk_sym@@@Z
template void hk_sym::HkSymmetricAgent<exe_y_hk::PC_71e0f0>::processCollision(const void*, const void*, const void*, hk_sym::HkProcessOutput*);

// FUNCTION: SpinTires.exe 0x0071f110 ?processCollision@?$HkSymmetricAgent@UPC_71f110@exe_y_hk@@@hk_sym@@QAEXPBX00PAUHkProcessOutput@2@@Z size=357
// RELOC: 0x28 REL32 ?innerProcessCollision@PC_71f110@exe_y_hk@@QAEXPBX00PAUHkProcessOutput@hk_sym@@@Z
template void hk_sym::HkSymmetricAgent<exe_y_hk::PC_71f110>::processCollision(const void*, const void*, const void*, hk_sym::HkProcessOutput*);

namespace exe_y_hf {
struct CompressedHF {};
struct StorageHF {};
} // namespace exe_y_hf

// FUNCTION: SpinTires.exe 0x0070dae0 ?collideSpheres@?$HkHeightFieldCollideSpheres@UCompressedHF@exe_y_hf@@USqrtInlinePolicy@hk_hf@@@hk_hf@@QBEXABUHkCollideSpheresInput@2@PAUHkVec4@2@@Z size=1429
// RELOC: 0x37 DIR32 __real@7f7fffee
// RELOC: 0x345 DIR32 __real@3ff0000000000000
// RELOC: 0x395 DIR32 __real@3ff0000000000000
// RELOC: 0x431 DIR32 __real@0000000000000000
// RELOC: 0x466 DIR32 _g_HkZero_becf90
// RELOC: 0x46d REL32 __CIsqrt
// RELOC: 0x538 DIR32 __real@0000000000000000
template void hk_hf::HkHeightFieldCollideSpheres<exe_y_hf::CompressedHF, hk_hf::SqrtInlinePolicy>::collideSpheres(const hk_hf::HkCollideSpheresInput&, hk_hf::HkVec4*) const;

// FUNCTION: SpinTires.exe 0x0070e2d0 ?collideSpheresImpl@?$HkHeightFieldCollideSpheres@UCompressedHF@exe_y_hf@@USqrtInlinePolicy@hk_hf@@@hk_hf@@SAXPBUHkSampledHeightFieldBase@2@ABUHkCollideSpheresInput@2@PAUHkVec4@2@@Z size=1428
// RELOC: 0x39 DIR32 __real@7f7fffee
// RELOC: 0x346 DIR32 __real@3ff0000000000000
// RELOC: 0x396 DIR32 __real@3ff0000000000000
// RELOC: 0x432 DIR32 __real@0000000000000000
// RELOC: 0x467 DIR32 _g_HkZero_becf90
// RELOC: 0x46e REL32 __CIsqrt
// RELOC: 0x539 DIR32 __real@0000000000000000
template void hk_hf::HkHeightFieldCollideSpheres<exe_y_hf::CompressedHF, hk_hf::SqrtInlinePolicy>::collideSpheresImpl(const hk_hf::HkSampledHeightFieldBase*, const hk_hf::HkCollideSpheresInput&, hk_hf::HkVec4*);

// Wave 40 skip: 0x0070f470 (1428 B, REL32-masked twin of 0x0070e2d0 [94.9%]).
// LTCG-ABI wall: first differing instruction at +0x0e: target `movl 0xc(%ebp),%eax`
// vs single-TU base `movl 0x8(%ebp),%eax`, followed by a different x87 load order
// (`fldz; fsts 0x94(%esp)` vs `fldz; fsts 0x74(%esp)`); base emits 1335 B.

// Fastcall vtable slot-3 thunk (10 B).
// FUNCTION: SpinTires.exe 0x007072f0 @FUN_007072f0@4 size=10
extern "C" void __fastcall FUN_007072f0(void* self) {
    void** const vt = *(void***)self;
    ((void (__thiscall *)(void*, int))vt[3])(self, -1);
}

// TLS heap shrink (69 B).
// FUNCTION: SpinTires.exe 0x007023b0 _W_7023b0 size=69
// RELOC: 0x01 DIR32 _g_W31_TlsIdx_cba834
// RELOC: 0x08 DIR32 __imp__TlsGetValue@4
// RELOC: 0x40 REL32 ?Shrink@W38_TlsHeap@@QAEXPAXI@Z
extern "C" void __cdecl W_7023b0(void* p, int count) { W38_TlsShrink<5>(p, count); }

// Fixed-count 8-byte record copy (38 B).
// FUNCTION: SpinTires.exe 0x007022b0 _FUN_007022b0 size=38
extern "C" void __cdecl FUN_007022b0(W38_Q2* dst, const W38_Q2* src) { W38_COPY_Q2(4); }

// Wave 39: 12-byte-stride destructor loop (39 B) and tagged vtable init (43 B).
extern "C" void __fastcall FUN_00595ad0(void* p);
// FUNCTION: SpinTires.exe 0x0064a7d0 _FUN_0064a7d0 size=39
// RELOC: 0x18 REL32 @FUN_00595ad0@4
extern "C" void __cdecl FUN_0064a7d0(void* base, int count) {
    for (int i = count - 1; i >= 0; --i)
        FUN_00595ad0((char*)base + i * 12);
}

// Wave 39 skip: 0x006eced0 (43 B, tpl 0x0070e870) -- register/schedule wall;
// first differing instruction at +0x0b: target `movl $0xbf81ac, (%eax)` vs
// base `xorl %ecx,%ecx; movl $0x80000000,%edx` hoisted ahead of the vtable store.

// Wave 39: 14-element 8-byte structure copy loop (38 B, twin of 0x0040b800).
struct YPair8 { u32 m_a; u32 m_b; };
// FUNCTION: SpinTires.exe 0x006e2ad0 _FUN_006e2ad0 size=38
extern "C" void __cdecl FUN_006e2ad0(YPair8* dst, const YPair8* src) {
    for (int i = 0; i != 14; ++i) {
        dst[i] = src[i];
    }
}
