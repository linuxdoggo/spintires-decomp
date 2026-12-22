#include "exe/exe_q.h"

// ---------------------------------------------------------------------------
// Referenced globals (SpinTires.exe base 0x00400000; addresses pinned by the
// // RELOC: annotations below). SpinTires.exe has no PE .reloc section, so a
// data reference is a raw immediate and must be named explicitly.
//   0x00C575E4 / 0x00BF4C28  float constants
//   0x00BF4C30 / 0x00BF4C44  .rdata vtable-like tables
// ---------------------------------------------------------------------------

extern "C" float g_ExeQ_C575E4;  // SpinTires.exe 0x00C575E4
extern "C" float g_ExeQ_BF4C28;  // SpinTires.exe 0x00BF4C28
extern "C" int g_ExeQ_BF4C30;    // SpinTires.exe 0x00BF4C30
extern "C" int g_ExeQ_BF4C44;    // SpinTires.exe 0x00BF4C44
extern "C" int g_ExeQ_BF4C54;    // SpinTires.exe 0x00BF4C54
extern "C" int g_ExeQ_BF4C60;    // SpinTires.exe 0x00BF4C60
extern "C" int g_ExeQ_BF4CE4;    // SpinTires.exe 0x00BF4CE4
extern "C" int g_ExeQ_BF4CF8;    // SpinTires.exe 0x00BF4CF8
extern "C" int g_ExeQ_BF4D0C;    // SpinTires.exe 0x00BF4D0C
extern "C" int g_ExeQ_BF4D1C;    // SpinTires.exe 0x00BF4D1C
extern "C" float g_ExeQ_BF4D24;  // SpinTires.exe 0x00BF4D24
extern "C" float g_ExeQ_BED140;  // SpinTires.exe 0x00BED140
extern "C" int g_ExeQ_BF4D2C;    // SpinTires.exe 0x00BF4D2C
extern "C" s32 g_ExeQ_CC1AE8;    // SpinTires.exe 0x00CC1AE8
extern "C" s32 g_ExeQ_CC1AEC;    // SpinTires.exe 0x00CC1AEC
extern "C" s32 g_ExeQ_CC1AF0;    // SpinTires.exe 0x00CC1AF0
extern "C" s32 g_ExeQ_CC1AF4;    // SpinTires.exe 0x00CC1AF4
extern "C" s32 g_ExeQ_CC1AF8;    // SpinTires.exe 0x00CC1AF8
extern "C" s32 g_ExeQ_CC1AFC;    // SpinTires.exe 0x00CC1AFC
extern "C" int g_ExeQ_BF4D58;    // SpinTires.exe 0x00BF4D58

namespace exe_q {

// ---------------------------------------------------------------------------
// One-word constructors.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0060fb20 ??0Ptr1a@exe_q@@QAE@PAX@Z size=11
Ptr1a::Ptr1a(void* p) : m_p(p) {}

// FUNCTION: SpinTires.exe 0x00610040 ??0Ptr1b@exe_q@@QAE@PAX@Z size=11
Ptr1b::Ptr1b(void* p) : m_p(p) {}

// FUNCTION: SpinTires.exe 0x006104b0 ??0Ptr1c@exe_q@@QAE@PAX@Z size=11
Ptr1c::Ptr1c(void* p) : m_p(p) {}

// ---------------------------------------------------------------------------
// Float pair initialiser from .rdata constants.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0060fb40 ??0Floats2@exe_q@@QAE@XZ size=20
// RELOC: 0x2 DIR32 _g_ExeQ_C575E4
// RELOC: 0xc DIR32 _g_ExeQ_BF4C28
Floats2::Floats2() {
    m_a = g_ExeQ_C575E4;
    m_b = g_ExeQ_BF4C28;
}

// ---------------------------------------------------------------------------
// Node initialiser: zeroed value/links, sentinel flags.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0060fb80 ??0Node18@exe_q@@QAE@XZ size=25
Node18::Node18() {
    m_val = 0.0f;
    m_0c = 0;
    m_04 = 0;
    m_08 = 0;
    m_10 = 0;
    m_11 = 1;
}

// ---------------------------------------------------------------------------
// Three-word constructor.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0060fba0 ??0Triple3a@exe_q@@QAE@HHH@Z size=25
Triple3a::Triple3a(s32 a, s32 b, s32 c) : m_a(a), m_b(b), m_c(c) {}

// ---------------------------------------------------------------------------
// Vtable-pointer initialisers.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0060fc30 ??0Vtbl30@exe_q@@QAE@XZ size=9
// RELOC: 0x4 DIR32 _g_ExeQ_BF4C30
Vtbl30::Vtbl30() {
    m_vt = &g_ExeQ_BF4C30;
}

// FUNCTION: SpinTires.exe 0x00610110 ??0Vtbl44@exe_q@@QAE@XZ size=9
// RELOC: 0x4 DIR32 _g_ExeQ_BF4C44
Vtbl44::Vtbl44() {
    m_vt = &g_ExeQ_BF4C44;
}

// ---------------------------------------------------------------------------
// Two-word constructors.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0060fea0 ??0Pair2a@exe_q@@QAE@HH@Z size=18
Pair2a::Pair2a(s32 a, s32 b) : m_a(a), m_b(b) {}

// FUNCTION: SpinTires.exe 0x00610250 ??0Pair2b@exe_q@@QAE@HH@Z size=18
Pair2b::Pair2b(s32 a, s32 b) : m_a(a), m_b(b) {}

// FUNCTION: SpinTires.exe 0x00610470 ??0Pair2c@exe_q@@QAE@HH@Z size=18
Pair2c::Pair2c(s32 a, s32 b) : m_a(a), m_b(b) {}

// ---------------------------------------------------------------------------
// Single-word zero constructors.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00610030 ??0Zero1a@exe_q@@QAE@XZ size=9
Zero1a::Zero1a() : m_x(0) {}

// FUNCTION: SpinTires.exe 0x00610450 ??0Zero1b@exe_q@@QAE@XZ size=9
Zero1b::Zero1b() : m_x(0) {}

// FUNCTION: SpinTires.exe 0x00610460 ??0Zero1c@exe_q@@QAE@XZ size=9
Zero1c::Zero1c() : m_x(0) {}

// ---------------------------------------------------------------------------
// Three pointer-referenced words stored at +0x08/+0x0C/+0x10.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x006101e0 ?Set@TriplePtr@exe_q@@QAEXPAH00@Z size=30
void TriplePtr::Set(s32* a, s32* b, s32* c) {
    m_a = *a;
    m_b = *b;
    m_c = *c;
}

// ---------------------------------------------------------------------------
// Inline-array accessors.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00610200 ?Get@Tab4Get@exe_q@@QBEHH@Z size=11
s32 Tab4Get::Get(int i) const {
    return m_items[i];
}

// FUNCTION: SpinTires.exe 0x00610210 ?At@Tab4AtA@exe_q@@QAEPAHH@Z size=11
s32* Tab4AtA::At(int i) {
    return &m_items[i];
}

// FUNCTION: SpinTires.exe 0x00610220 ?At@Tab4At14a@exe_q@@QAEPAHH@Z size=11
s32* Tab4At14a::At(int i) {
    return &m_items[i];
}

// FUNCTION: SpinTires.exe 0x006103f0 ?At@Tab4AtB@exe_q@@QAEPAHH@Z size=11
s32* Tab4AtB::At(int i) {
    return &m_items[i];
}

// FUNCTION: SpinTires.exe 0x006104d0 ?At@Tab4At14b@exe_q@@QAEPAHH@Z size=11
s32* Tab4At14b::At(int i) {
    return &m_items[i];
}

// ---------------------------------------------------------------------------
// end() of a (first, count) pair: first + count + 2 words.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00610290 ?End@End4@exe_q@@QAEPAHXZ size=10
s32* End4::End() {
    return m_first + m_count + 2;
}

// ---------------------------------------------------------------------------
// Null probes.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x006102a0 ?NotNull@NonNull8a@exe_q@@QBE_NXZ size=8
bool NonNull8a::NotNull() const {
    return m_p != 0;
}

// ---------------------------------------------------------------------------
// Sum comparison.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x006102b0 ?Ne@SumCmp@exe_q@@QAE_NPAU12@@Z size=26
bool SumCmp::Ne(SumCmp* rhs) {
    return m_a + m_b != rhs->m_a + rhs->m_b;
}

// ---------------------------------------------------------------------------
// Intrusive link advance.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00610350 ?Next@PtrAdvance@exe_q@@QAEAAU12@XZ size=13
PtrAdvance& PtrAdvance::Next() {
    if (m_p != 0) {
        m_p = (s32*)*m_p;
    }
    return *this;
}

// ---------------------------------------------------------------------------
// Null-conditional self.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00610370 ?Get@NonNullGetA@exe_q@@QAEPAXXZ size=9
void* NonNullGetA::Get() {
    return m_p ? this : 0;
}

// ---------------------------------------------------------------------------
// Copy the word pair to caller storage.
// ---------------------------------------------------------------------------

// Residue: target `mov eax, [esp+0x4]` vs base `mov ecx, [ecx+0x4]` (register/schedule).
// FUNCTION: SpinTires.exe 0x00610380 ?Get@PairOut@exe_q@@QBEPAHPAH@Z size=17
s32* PairOut::Get(s32* out) const {
    Word2 tmp = m_val;
    out[0] = tmp.m_a;
    out[1] = tmp.m_b;
    return out;
}

// ---------------------------------------------------------------------------
// Compare-and-report helpers.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x006103b0 ?IsEqual@CmpEqOut@exe_q@@QBEPA_NPA_NH@Z size=18
bool* CmpEqOut::IsEqual(bool* out, s32 v) const {
    *out = m_val == v;
    return out;
}

// FUNCTION: SpinTires.exe 0x006103d0 ?IsEqual@CmpNeOut@exe_q@@QBEPA_NPA_NH@Z size=18
bool* CmpNeOut::IsEqual(bool* out, s32 v) const {
    *out = m_val != v;
    return out;
}

// ---------------------------------------------------------------------------
// Range emptiness probe.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00610490 ?Empty@EmptyOutA@exe_q@@QBEPA_NPA_N@Z size=17
bool* EmptyOutA::Empty(bool* out) const {
    *out = m_end != m_begin;
    return out;
}

// ---------------------------------------------------------------------------
// Free helpers (__cdecl): two-bit selectors from a shift table.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x006104f0 _FUN_006104f0 size=17
extern "C" int __cdecl FUN_006104f0(int x) {
    return (9 >> (x * 2)) & 3;
}

// FUNCTION: SpinTires.exe 0x00610510 _FUN_00610510 size=17
extern "C" int __cdecl FUN_00610510(int x) {
    return (0x12 >> (x * 2)) & 3;
}

// FUNCTION: SpinTires.exe 0x006106e0 _FUN_006106e0 size=17
extern "C" int __cdecl FUN_006106e0(int x) {
    return (9 >> (x * 2)) & 3;
}

// ---------------------------------------------------------------------------
// Tagged triple initialisers { 0, 0, 0x80000000 }.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00610560 ??0Triple8000a@exe_q@@QAE@XZ size=23
Triple8000a::Triple8000a() : m_a(0), m_b(0), m_c(0x80000000) {}

// FUNCTION: SpinTires.exe 0x006105e0 ??0Triple8000b@exe_q@@QAE@XZ size=23
Triple8000b::Triple8000b() : m_a(0), m_b(0), m_c(0x80000000) {}

// ---------------------------------------------------------------------------
// 8-byte-element accessors.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00610590 ?At@Vec8AtA@exe_q@@QAEPAHH@Z size=12
s32* Vec8AtA::At(int i) {
    return m_data + i * 2;
}

// FUNCTION: SpinTires.exe 0x006105a0 ?At@Vec8AtB@exe_q@@QAEPAHH@Z size=12
s32* Vec8AtB::At(int i) {
    return m_data + i * 2;
}

// FUNCTION: SpinTires.exe 0x006105b0 ?Last@Vec8LastA@exe_q@@QAEPAHXZ size=10
s32* Vec8LastA::Last() {
    return m_data + m_count * 2 - 2;
}

// FUNCTION: SpinTires.exe 0x00610df0 ?Last@Vec8LastB@exe_q@@QAEPAHXZ size=10
s32* Vec8LastB::Last() {
    return m_data + m_count * 2 - 2;
}

// ---------------------------------------------------------------------------
// 4-byte-element accessor.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00610610 ?At@Vec4AtA@exe_q@@QAEPAHH@Z size=12
s32* Vec4AtA::At(int i) {
    return m_data + i;
}

// ---------------------------------------------------------------------------
// 16-byte-element accessor.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x006106d0 ?At@Vec16AtA@exe_q@@QAEPAHH@Z size=12
s32* Vec16AtA::At(int i) {
    return m_data + i * 4;
}

// ---------------------------------------------------------------------------
// Capacity with the two-bit tag masked off.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00610d10 ?Capacity@Cap30a@exe_q@@QBEIXZ size=9
u32 Cap30a::Capacity() const {
    return m_cap & 0x3fffffff;
}


// ---------------------------------------------------------------------------
// Further one-word constructors.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00610c20 ??0Ptr1d@exe_q@@QAE@PAX@Z size=11
Ptr1d::Ptr1d(void* p) : m_p(p) {}

// FUNCTION: SpinTires.exe 0x00610c30 ??0Ptr1e@exe_q@@QAE@PAX@Z size=11
Ptr1e::Ptr1e(void* p) : m_p(p) {}

// FUNCTION: SpinTires.exe 0x00610c40 ??0Ptr1f@exe_q@@QAE@PAX@Z size=11
Ptr1f::Ptr1f(void* p) : m_p(p) {}

// FUNCTION: SpinTires.exe 0x00610c50 ??0Ptr1g@exe_q@@QAE@PAX@Z size=11
Ptr1g::Ptr1g(void* p) : m_p(p) {}

// FUNCTION: SpinTires.exe 0x00610c60 ??0Ptr1h@exe_q@@QAE@PAX@Z size=11
Ptr1h::Ptr1h(void* p) : m_p(p) {}

// FUNCTION: SpinTires.exe 0x00611a10 ??0Ptr1i@exe_q@@QAE@PAX@Z size=11
Ptr1i::Ptr1i(void* p) : m_p(p) {}

// FUNCTION: SpinTires.exe 0x00611a20 ??0Ptr1j@exe_q@@QAE@PAX@Z size=11
Ptr1j::Ptr1j(void* p) : m_p(p) {}

// ---------------------------------------------------------------------------
// Tagged triple constructors.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00610cb0 ??0TaggedTripleA@exe_q@@QAE@PAXHI@Z size=31
TaggedTripleA::TaggedTripleA(void* p, s32 n, u32 cap) : m_p(p), m_n(n), m_cap(cap | 0x80000000) {}

// FUNCTION: SpinTires.exe 0x00610cd0 ??0TaggedTripleB@exe_q@@QAE@PAXHI@Z size=31
TaggedTripleB::TaggedTripleB(void* p, s32 n, u32 cap) : m_p(p), m_n(n), m_cap(cap | 0x80000000) {}

// FUNCTION: SpinTires.exe 0x00610cf0 ??0TaggedTripleC@exe_q@@QAE@PAXHI@Z size=31
TaggedTripleC::TaggedTripleC(void* p, s32 n, u32 cap) : m_p(p), m_n(n), m_cap(cap | 0x80000000) {}

// FUNCTION: SpinTires.exe 0x00611540 ??0TaggedTripleD@exe_q@@QAE@PAXHI@Z size=31
TaggedTripleD::TaggedTripleD(void* p, s32 n, u32 cap) : m_p(p), m_n(n), m_cap(cap | 0x80000000) {}

// ---------------------------------------------------------------------------
// Further tagged-capacity accessors.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00610d60 ?Capacity@Cap30b@exe_q@@QBEIXZ size=9
u32 Cap30b::Capacity() const { return m_cap & 0x3fffffff; }

// FUNCTION: SpinTires.exe 0x00610db0 ?Capacity@Cap30c@exe_q@@QBEIXZ size=9
u32 Cap30c::Capacity() const { return m_cap & 0x3fffffff; }

// FUNCTION: SpinTires.exe 0x00610e80 ?Capacity@Cap30d@exe_q@@QBEIXZ size=9
u32 Cap30d::Capacity() const { return m_cap & 0x3fffffff; }

// FUNCTION: SpinTires.exe 0x00610ea0 ?Capacity@Cap30e@exe_q@@QBEIXZ size=9
u32 Cap30e::Capacity() const { return m_cap & 0x3fffffff; }

// FUNCTION: SpinTires.exe 0x00610f10 ?Capacity@Cap30f@exe_q@@QBEIXZ size=9
u32 Cap30f::Capacity() const { return m_cap & 0x3fffffff; }

// FUNCTION: SpinTires.exe 0x00611140 ?Capacity@Cap30g@exe_q@@QBEIXZ size=9
u32 Cap30g::Capacity() const { return m_cap & 0x3fffffff; }

// FUNCTION: SpinTires.exe 0x00611180 ?Capacity@Cap30h@exe_q@@QBEIXZ size=9
u32 Cap30h::Capacity() const { return m_cap & 0x3fffffff; }

// FUNCTION: SpinTires.exe 0x006111b0 ?Capacity@Cap30i@exe_q@@QBEIXZ size=9
u32 Cap30i::Capacity() const { return m_cap & 0x3fffffff; }

// FUNCTION: SpinTires.exe 0x00611570 ?Capacity@Cap30j@exe_q@@QBEIXZ size=9
u32 Cap30j::Capacity() const { return m_cap & 0x3fffffff; }

// FUNCTION: SpinTires.exe 0x00611610 ?Capacity@Cap30k@exe_q@@QBEIXZ size=9
u32 Cap30k::Capacity() const { return m_cap & 0x3fffffff; }

// FUNCTION: SpinTires.exe 0x00611620 ?Capacity@Cap30l@exe_q@@QBEIXZ size=9
u32 Cap30l::Capacity() const { return m_cap & 0x3fffffff; }

// FUNCTION: SpinTires.exe 0x006116b0 ?Capacity@Cap30m@exe_q@@QBEIXZ size=9
u32 Cap30m::Capacity() const { return m_cap & 0x3fffffff; }

// FUNCTION: SpinTires.exe 0x00611720 ?Capacity@Cap30n@exe_q@@QBEIXZ size=9
u32 Cap30n::Capacity() const { return m_cap & 0x3fffffff; }

// FUNCTION: SpinTires.exe 0x00611740 ?Capacity@Cap30o@exe_q@@QBEIXZ size=9
u32 Cap30o::Capacity() const { return m_cap & 0x3fffffff; }

// FUNCTION: SpinTires.exe 0x006117b0 ?Capacity@Cap30p@exe_q@@QBEIXZ size=9
u32 Cap30p::Capacity() const { return m_cap & 0x3fffffff; }

// FUNCTION: SpinTires.exe 0x00611840 ?Capacity@Cap30q@exe_q@@QBEIXZ size=9
u32 Cap30q::Capacity() const { return m_cap & 0x3fffffff; }

// FUNCTION: SpinTires.exe 0x00612350 ?Capacity@Cap30r@exe_q@@QBEIXZ size=9
u32 Cap30r::Capacity() const { return m_cap & 0x3fffffff; }

// FUNCTION: SpinTires.exe 0x00612380 ?Capacity@Cap30s@exe_q@@QBEIXZ size=9
u32 Cap30s::Capacity() const { return m_cap & 0x3fffffff; }

// ---------------------------------------------------------------------------
// Further indexed accessors.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00610a00 ?At@Vec12AtA@exe_q@@QAEPAHH@Z size=15
s32* Vec12AtA::At(int i) { return m_data + i * 3; }

// FUNCTION: SpinTires.exe 0x00610fb0 ?At@Vec12AtB@exe_q@@QAEPAHH@Z size=15
s32* Vec12AtB::At(int i) { return m_data + i * 3; }

// FUNCTION: SpinTires.exe 0x00611040 ?At@Vec12AtC@exe_q@@QAEPAHH@Z size=15
s32* Vec12AtC::At(int i) { return m_data + i * 3; }

// FUNCTION: SpinTires.exe 0x00611590 ?At@Vec12AtD@exe_q@@QAEPAHH@Z size=15
s32* Vec12AtD::At(int i) { return m_data + i * 3; }

// FUNCTION: SpinTires.exe 0x00610fd0 ?At@Vec20At@exe_q@@QAEPAHH@Z size=15
s32* Vec20At::At(int i) { return m_data + i * 5; }

// FUNCTION: SpinTires.exe 0x00611060 ?At@Vec8AtC@exe_q@@QAEPAHH@Z size=12
s32* Vec8AtC::At(int i) { return m_data + i * 2; }

// FUNCTION: SpinTires.exe 0x00611d70 ?At@Vec8AtD@exe_q@@QAEPAHH@Z size=12
s32* Vec8AtD::At(int i) { return m_data + i * 2; }

// ---------------------------------------------------------------------------
// Count resets.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x006115d0 ?Reset@CountResetA@exe_q@@QAEXXZ size=8
void CountResetA::Reset() { m_count = 0; }

// FUNCTION: SpinTires.exe 0x00611630 ?Reset@CountResetB@exe_q@@QAEXXZ size=8
void CountResetB::Reset() { m_count = 0; }

// FUNCTION: SpinTires.exe 0x00611800 ?Reset@CountResetC@exe_q@@QAEXXZ size=8
void CountResetC::Reset() { m_count = 0; }

// FUNCTION: SpinTires.exe 0x00611870 ?Reset@CountResetD@exe_q@@QAEXXZ size=8
void CountResetD::Reset() { m_count = 0; }

// ---------------------------------------------------------------------------
// Two-word equality.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x006118a0 ?Eq@OpEqPairA@exe_q@@QBE_NHH@Z size=31
bool OpEqPairA::Eq(s32 a, s32 b) const {
    return m_a == a && m_b == b;
}

// FUNCTION: SpinTires.exe 0x00612240 ?Eq@OpEqPairB@exe_q@@QBE_NPAU12@@Z size=31
bool OpEqPairB::Eq(OpEqPairB* rhs) const {
    return m_a == rhs->m_a && m_b == rhs->m_b;
}

// ---------------------------------------------------------------------------
// Shift-and-add pair combination.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x006118c0 ?Value@Combine15@exe_q@@QBEHXZ size=10
s32 Combine15::Value() const {
    return (m_hi << 15) + m_lo;
}

// ---------------------------------------------------------------------------
// Modulo index into a 12-byte element array.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00611950 ?At@ModIndex12@exe_q@@QAEPAHI@Z size=20
s32* ModIndex12::At(u32 i) {
    return m_data + (i % m_count) * 3;
}

// ---------------------------------------------------------------------------
// Construct a word pair by dereferencing two pointers.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00611970 ??0PtrPairCtor@exe_q@@QAE@PAH0@Z size=22
PtrPairCtor::PtrPairCtor(s32* a, s32* b) : m_a(*a), m_b(*b) {}

// ---------------------------------------------------------------------------
// In-place two-bit state updates.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x006119d0 ?Update@StateUpdA@exe_q@@QAEXXZ size=21
void StateUpdA::Update() {
    m_state = (9 >> (m_state * 2)) & 3;
}

// FUNCTION: SpinTires.exe 0x006119f0 ?Update@StateUpdB@exe_q@@QAEXXZ size=21
void StateUpdB::Update() {
    m_state = (0x12 >> (m_state * 2)) & 3;
}

// ---------------------------------------------------------------------------
// Three pointer-referenced words stored at +0x08/+0x0C/+0x10 (second site).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00612220 ?Set@TriplePtrB@exe_q@@QAEXPAH00@Z size=30
void TriplePtrB::Set(s32* a, s32* b, s32* c) {
    m_a = *a;
    m_b = *b;
    m_c = *c;
}

// ---------------------------------------------------------------------------
// Further { 0, 0, 0x80000000 } initialisers.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00611660 ??0Triple8000c@exe_q@@QAE@XZ size=23
Triple8000c::Triple8000c() : m_a(0), m_b(0), m_c(0x80000000) {}

// FUNCTION: SpinTires.exe 0x00611ea0 ??0Triple8000d@exe_q@@QAE@XZ size=23
Triple8000d::Triple8000d() : m_a(0), m_b(0), m_c(0x80000000) {}

// FUNCTION: SpinTires.exe 0x00611ed0 ??0Triple8000e@exe_q@@QAE@XZ size=23
Triple8000e::Triple8000e() : m_a(0), m_b(0), m_c(0x80000000) {}


// ---------------------------------------------------------------------------
// Misc accessors.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x006103a0 ?Get@NonNullGetB@exe_q@@QAEPAXXZ size=9
void* NonNullGetB::Get() {
    return m_p ? this : 0;
}

// FUNCTION: SpinTires.exe 0x00610ac0 ??0Vtbl60@exe_q@@QAE@XZ size=18
// RELOC: 0xd DIR32 _g_ExeQ_BF4C60
Vtbl60::Vtbl60() {
    m_flags = 1;
    m_vt = &g_ExeQ_BF4C60;
}

// FUNCTION: SpinTires.exe 0x00610b40 ?NotNull@NonNull8b@exe_q@@QBE_NXZ size=8
bool NonNull8b::NotNull() const {
    return m_p != 0;
}

// FUNCTION: SpinTires.exe 0x00610b60 ?Set@SetByte@exe_q@@QAEX_N@Z size=9
void SetByte::Set(bool b) {
    m_b = b;
}

// FUNCTION: SpinTires.exe 0x00610b70 ?Flags@Flags31@exe_q@@QBEIXZ size=9
u32 Flags31::Flags() const {
    return m_f & 0x7fffffff;
}

// FUNCTION: SpinTires.exe 0x00610ba0 ??0Vtbl54@exe_q@@QAE@XZ size=9
// RELOC: 0x4 DIR32 _g_ExeQ_BF4C54
Vtbl54::Vtbl54() {
    m_vt = &g_ExeQ_BF4C54;
}

// FUNCTION: SpinTires.exe 0x00610be0 ??0Zero1d@exe_q@@QAE@XZ size=9
Zero1d::Zero1d() : m_x(0) {}

// FUNCTION: SpinTires.exe 0x00610bf0 ??0Zero1e@exe_q@@QAE@XZ size=9
Zero1e::Zero1e() : m_x(0) {}

// FUNCTION: SpinTires.exe 0x00610c00 ??0Zero1f@exe_q@@QAE@XZ size=9
Zero1f::Zero1f() : m_x(0) {}

// FUNCTION: SpinTires.exe 0x00611d40 ?At@Vec16AtB@exe_q@@QAEPAHH@Z size=12
s32* Vec16AtB::At(int i) {
    return m_data + i * 4;
}

// FUNCTION: SpinTires.exe 0x00611910 ?IsEqual@CmpNeOutB@exe_q@@QBEPA_NPA_NH@Z size=18
bool* CmpNeOutB::IsEqual(bool* out, s32 v) const {
    *out = m_val != v;
    return out;
}

// FUNCTION: SpinTires.exe 0x00611340 ?Empty@EmptyOutB@exe_q@@QBEPA_NPA_N@Z size=17
bool* EmptyOutB::Empty(bool* out) const {
    *out = m_end != m_begin;
    return out;
}

// ---------------------------------------------------------------------------
// Free helpers (__cdecl).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00610dd0 _FUN_00610dd0 size=17
extern "C" int __cdecl FUN_00610dd0(int x) {
    return (0x12 >> (x * 2)) & 3;
}

// FUNCTION: SpinTires.exe 0x00611270 _FUN_00611270 size=25
extern "C" void __cdecl FUN_00611270(u32 v, u32* addr, u32* tag) {
    *tag = v & 3;
    *addr = v & ~3u;
}

// FUNCTION: SpinTires.exe 0x00611290 _FUN_00611290 size=25
extern "C" void __cdecl FUN_00611290(u32 v, u32* addr, u32* tag) {
    *tag = v & 3;
    *addr = v & ~3u;
}

// FUNCTION: SpinTires.exe 0x00611440 _FUN_00611440 size=11
extern "C" int __cdecl FUN_00611440(int a, int b) {
    return b + a;
}

// FUNCTION: SpinTires.exe 0x006114f0 _FUN_006114f0 size=23
extern "C" int __cdecl FUN_006114f0(int v, int lo, int hi) {
    if (v < lo) {
        return lo;
    }
    if (v > hi) {
        return hi;
    }
    return v;
}

// FUNCTION: SpinTires.exe 0x00611600 _FUN_00611600 size=11
extern "C" int __cdecl FUN_00611600(int a, int b) {
    return b + a;
}

// FUNCTION: SpinTires.exe 0x00611830 _FUN_00611830 size=11
extern "C" int __cdecl FUN_00611830(int a, int b) {
    return b + a;
}

// FUNCTION: SpinTires.exe 0x00611bd0 _FUN_00611bd0 size=20
extern "C" int __cdecl FUN_00611bd0(int l, int h) {
    return ((h >> 11) * 16) + (l >> 11);
}

// FUNCTION: SpinTires.exe 0x00611d50 _FUN_00611d50 size=23
extern "C" int __cdecl FUN_00611d50(int a, int b) {
    return (b * 0x1958e9) ^ (a * 0x3442a5);
}

// FUNCTION: SpinTires.exe 0x00611cc0 _FUN_00611cc0 size=11
extern "C" int __cdecl FUN_00611cc0(int a, int b) {
    return b + a;
}

// FUNCTION: SpinTires.exe 0x610670 ??0Triple8000f@exe_q@@QAE@XZ size=23
Triple8000f::Triple8000f() : m_a(0), m_b(0), m_c(0x80000000) {}

// FUNCTION: SpinTires.exe 0x610700 ??0Triple8000g@exe_q@@QAE@XZ size=23
Triple8000g::Triple8000g() : m_a(0), m_b(0), m_c(0x80000000) {}

// FUNCTION: SpinTires.exe 0x610760 ??0Triple8000h@exe_q@@QAE@XZ size=23
Triple8000h::Triple8000h() : m_a(0), m_b(0), m_c(0x80000000) {}

// FUNCTION: SpinTires.exe 0x6107e0 ??0Triple8000i@exe_q@@QAE@XZ size=23
Triple8000i::Triple8000i() : m_a(0), m_b(0), m_c(0x80000000) {}

// FUNCTION: SpinTires.exe 0x610850 ??0Triple8000j@exe_q@@QAE@XZ size=23
Triple8000j::Triple8000j() : m_a(0), m_b(0), m_c(0x80000000) {}

// FUNCTION: SpinTires.exe 0x6108a0 ??0Triple8000k@exe_q@@QAE@XZ size=23
Triple8000k::Triple8000k() : m_a(0), m_b(0), m_c(0x80000000) {}

// FUNCTION: SpinTires.exe 0x6108d0 ??0Triple8000l@exe_q@@QAE@XZ size=23
Triple8000l::Triple8000l() : m_a(0), m_b(0), m_c(0x80000000) {}

// FUNCTION: SpinTires.exe 0x610920 ??0Triple8000m@exe_q@@QAE@XZ size=23
Triple8000m::Triple8000m() : m_a(0), m_b(0), m_c(0x80000000) {}

// FUNCTION: SpinTires.exe 0x610970 ??0Triple8000n@exe_q@@QAE@XZ size=23
Triple8000n::Triple8000n() : m_a(0), m_b(0), m_c(0x80000000) {}

// FUNCTION: SpinTires.exe 0x6109d0 ??0Triple8000o@exe_q@@QAE@XZ size=23
Triple8000o::Triple8000o() : m_a(0), m_b(0), m_c(0x80000000) {}

// FUNCTION: SpinTires.exe 0x610a20 ??0Triple8000p@exe_q@@QAE@XZ size=23
Triple8000p::Triple8000p() : m_a(0), m_b(0), m_c(0x80000000) {}

// FUNCTION: SpinTires.exe 0x6106a0 ?At@Vec8AtE@exe_q@@QAEPAHH@Z size=12
s32* Vec8AtE::At(int i) {
    return m_data + i * 2;
}

// FUNCTION: SpinTires.exe 0x610730 ?At@Vec64AtA@exe_q@@QAEPAHH@Z size=12
s32* Vec64AtA::At(int i) {
    return m_data + i * 16;
}

// FUNCTION: SpinTires.exe 0x610740 ?Last@Vec64LastA@exe_q@@QAEPAHXZ size=13
s32* Vec64LastA::Last() {
    return m_data + m_count * 16 - 16;
}

// FUNCTION: SpinTires.exe 0x610790 ?At@Vec112AtA@exe_q@@QAEPAHH@Z size=12
s32* Vec112AtA::At(int i) {
    return m_data + i * 28;
}

// FUNCTION: SpinTires.exe 0x6107a0 ?Last@Vec112LastA@exe_q@@QAEPAHXZ size=13
s32* Vec112LastA::Last() {
    return m_data + m_count * 28 - 28;
}

// FUNCTION: SpinTires.exe 0x610810 ?At@Vec4AtB@exe_q@@QAEPAHH@Z size=12
s32* Vec4AtB::At(int i) {
    return m_data + i;
}

// FUNCTION: SpinTires.exe 0x610820 ?At@Vec4AtC@exe_q@@QAEPAHH@Z size=12
s32* Vec4AtC::At(int i) {
    return m_data + i;
}

// FUNCTION: SpinTires.exe 0x610880 ?At@Vec4AtD@exe_q@@QAEPAHH@Z size=12
s32* Vec4AtD::At(int i) {
    return m_data + i;
}

// FUNCTION: SpinTires.exe 0x610950 ?At@Vec4AtE@exe_q@@QAEPAHH@Z size=12
s32* Vec4AtE::At(int i) {
    return m_data + i;
}

// FUNCTION: SpinTires.exe 0x6109a0 ?At@Vec32AtA@exe_q@@QAEPAHH@Z size=12
s32* Vec32AtA::At(int i) {
    return m_data + i * 8;
}

// FUNCTION: SpinTires.exe 0x6109b0 ?Last@Vec32LastA@exe_q@@QAEPAHXZ size=13
s32* Vec32LastA::Last() {
    return m_data + m_count * 8 - 8;
}

// FUNCTION: SpinTires.exe 0x610a50 ?At@Vec4AtF@exe_q@@QAEPAHH@Z size=12
s32* Vec4AtF::At(int i) {
    return m_data + i;
}


// ---------------------------------------------------------------------------
// Intrusive list walks over OwnerX / OwnerY.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00600400 ?Max@OwnerX@exe_q@@QBEHXZ size=35
int OwnerX::Max() const {
    s32 max = -1;
    for (NodeX* n = m_list; n != 0; n = n->m_next) {
        if (n->m_value > max) {
            max = n->m_value;
        }
    }
    return max + 1;
}

// FUNCTION: SpinTires.exe 0x006004a0 ?SetAll@OwnerY@exe_q@@QAEXHM@Z size=30
void OwnerY::SetAll(int index, float v) {
    NodeX* n = m_list;
    if (n != 0) {
        do {
            n->m_values[index] = v;
            n = n->m_next;
        } while (n != 0);
    }
}

// FUNCTION: SpinTires.exe 0x00600530 ?Sync@OwnerX@exe_q@@QAEXXZ size=29
void OwnerX::Sync() {
    if (m_flag == 0) {
        return;
    }
    for (NodeX* n = m_list; n != 0; n = n->m_next) {
        n->m_value = n->m_other;
    }
}

// FUNCTION: SpinTires.exe 0x006005b0 ?Replace@OwnerX@exe_q@@QAEXHH@Z size=36
void OwnerX::Replace(s32 oldv, s32 newv) {
    NodeX* n = m_list;
    while (n != 0) {
        NodeX* next = n->m_next;
        if (n->m_other == oldv) {
            n->m_other = newv;
        }
        n = next;
    }
}


// ---------------------------------------------------------------------------
// 0x00612a20: sentinel probe.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00612a20 ?IsSentinel@SentinelPair@exe_q@@QBE_NXZ size=37
bool SentinelPair::IsSentinel() const {
    return m_a == 0 || m_a == 0x7fff || m_b == 0 || m_b == 0x7fff;
}

// ---------------------------------------------------------------------------
// 0x00612ae0: linear search.
// ---------------------------------------------------------------------------

// Residue: target `<nop>` vs base `jl short 0x19` (control-flow).
// FUNCTION: SpinTires.exe 0x00612ae0 ?Find@FindVec@exe_q@@QAEHPAHHH@Z size=51
int FindVec::Find(s32* key, int start, int end) {
    if (end < 0) {
        end = m_count;
    }
    if (start >= end) {
        return -1;
    }
    s32 k = *key;
    for (int i = start; i < end; ++i) {
        if (m_data[i] == k) {
            return i;
        }
    }
    return -1;
}

// ---------------------------------------------------------------------------
// Further tagged triples/capacities.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00612b50 ??0Triple8000q@exe_q@@QAE@XZ size=23
Triple8000q::Triple8000q() : m_a(0), m_b(0), m_c(0x80000000) {}

// FUNCTION: SpinTires.exe 0x00612ba0 ?Capacity@Cap30t@exe_q@@QBEIXZ size=9
u32 Cap30t::Capacity() const { return m_cap & 0x3fffffff; }

// FUNCTION: SpinTires.exe 0x00612cb0 ??0Triple8000r@exe_q@@QAE@XZ size=23
Triple8000r::Triple8000r() : m_a(0), m_b(0), m_c(0x80000000) {}

// ---------------------------------------------------------------------------
// 0x00612bb0: word copy loop.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00612bb0 _FUN_00612bb0 size=34
extern "C" void __cdecl FUN_00612bb0(s32* dst, s32* src, int n) {
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
}

// ---------------------------------------------------------------------------
// 0x00612c20: clear three words.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00612c20 ??0Clear3@exe_q@@QAE@XZ size=13
Clear3::Clear3() {
    m_c = 0;
    m_b = 0;
    m_a = 0;
}

// ---------------------------------------------------------------------------
// 0x00612cd0 / 0x00612ce0: pointer-table element advanced by 0x20 bytes.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00612cd0 ?Get@ElemPlusA@exe_q@@QAEPAHH@Z size=14
s32* ElemPlusA::Get(int i) {
    return (s32*)((char*)m_items[i] + 0x20);
}

// FUNCTION: SpinTires.exe 0x00612ce0 ?Get@ElemPlusB@exe_q@@QAEPAHH@Z size=14
s32* ElemPlusB::Get(int i) {
    return (s32*)((char*)m_items[i] + 0x20);
}

// ---------------------------------------------------------------------------
// 0x00612d00: two-word constructor.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00612d00 ??0Pair2d@exe_q@@QAE@HH@Z size=18
Pair2d::Pair2d(s32 a, s32 b) : m_a(a), m_b(b) {}

// ---------------------------------------------------------------------------
// 0x00612d60 / 0x00612d80: five-word initialisers.
// ---------------------------------------------------------------------------

// Residue: target `mov [eax], ecx` vs base `mov [eax+0x10], ecx` (referent).
// FUNCTION: SpinTires.exe 0x00612d60 ??0FiveZero@exe_q@@QAE@XZ size=19
FiveZero::FiveZero() {
    m0 = m1 = m2 = m3 = m4 = 0;
}

// FUNCTION: SpinTires.exe 0x00612d80 ??0FiveMix@exe_q@@QAE@HH@Z size=29
FiveMix::FiveMix(s32 a, s32 b) {
    m0 = a;
    m1 = b;
    s32 z = 0;
    m2 = z;
    m3 = z;
    m4 = z;
}

// ---------------------------------------------------------------------------
// 0x00612e00 / 0x00612e50: vtable-plus-words constructors.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00612e00 ??0VtCtorA@exe_q@@QAE@H@Z size=18
// RELOC: 0x8 DIR32 _g_ExeQ_BF4CE4
VtCtorA::VtCtorA(s32 x) {
    m_vt = &g_ExeQ_BF4CE4;
    m_x = x;
}

// FUNCTION: SpinTires.exe 0x00612e50 ??0VtCtorB@exe_q@@QAE@HH@Z size=25
// RELOC: 0xc DIR32 _g_ExeQ_BF4CF8
VtCtorB::VtCtorB(s32 a, s32 b) {
    m_vt = &g_ExeQ_BF4CF8;
    m_a = a;
    m_b = b;
}

// ---------------------------------------------------------------------------
// 0x00613150: ordered hash pair modulo 0x54E9D7.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00613150 ?Hash@HashMod@exe_q@@QBEHXZ size=40
int HashMod::Hash() const {
    s32 a = m_a;
    s32 b = m_b;
    if (a > b) {
        s32 t = a;
        a = b;
        b = t;
    }
    return ((a * 0x2b743e5) ^ (b * 0x5b23451)) % 0x54e9d7;
}

// ---------------------------------------------------------------------------
// 0x00613820: stdcall pointer compare.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00613820 _FUN_00613820@8 size=22
extern "C" bool __stdcall FUN_00613820(CmpTarget* a, CmpTarget* b) {
    return a->m_v < b->m_v;
}

// ---------------------------------------------------------------------------
// 0x00613890: vtable-only constructor.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00613890 ??0Vtbl4d0c@exe_q@@QAE@XZ size=9
// RELOC: 0x4 DIR32 _g_ExeQ_BF4D0C
Vtbl4d0c::Vtbl4d0c() {
    m_vt = &g_ExeQ_BF4D0C;
}

// ---------------------------------------------------------------------------
// 0x00613910: 4-float constructor.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00613910 ?Set@Vec4@exe_q@@QAEXPAM0@Z size=33
void Vec4::Set(float* a, float* b) {
    x = a[0];
    y = a[1];
    z = a[2];
    w = b[3];
}

// ---------------------------------------------------------------------------
// 0x00613940: bitwise and with the member.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00613940 ?And@AndOp@exe_q@@QAEII@Z size=9
u32 AndOp::And(u32 x) {
    return m_f & x;
}

// ---------------------------------------------------------------------------
// Float compare masks and arithmetic.
// ---------------------------------------------------------------------------

// Residue: target `mov eax, [esp+0x4]` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x00613950 ?LessOut@CmpMask@exe_q@@QBEXPAHPAM@Z size=38
void CmpMask::LessOut(int* out, float* v) const {
    if (m_val < *v) {
        *out = 0xf;
    } else {
        *out = 0;
    }
}

// Residue: target `mov eax, [esp+0x4]` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x00613980 ?LessEqOut@CmpMask@exe_q@@QBEXPAHPAM@Z size=38
void CmpMask::LessEqOut(int* out, float* v) const {
    if (m_val <= *v) {
        *out = 0xf;
    } else {
        *out = 0;
    }
}

// Residue: target `<nop>` vs base `mov edx, [esp+0x4]` (register/schedule).
// FUNCTION: SpinTires.exe 0x006139b0 ?Max@FloatOps@exe_q@@QAEXPAM0@Z size=47
void FloatOps::Max(float* a, float* b) {
    m_val = *a > *b ? *a : *b;
}

// FUNCTION: SpinTires.exe 0x006139f0 ?Mul@FloatOps@exe_q@@QAEXPAM0@Z size=17
void FloatOps::Mul(float* a, float* b) {
    m_val = *a * *b;
}

// FUNCTION: SpinTires.exe 0x00613a10 ?MulEq@FloatOps@exe_q@@QAEXPAM@Z size=13
void FloatOps::MulEq(float* a) {
    m_val *= *a;
}


// ---------------------------------------------------------------------------
// 0x00610d30: 8-byte element copy loop with a per-element null check.
// ---------------------------------------------------------------------------

// Residue: target `mov eax, [esp+0x4]` vs base `mov ecx, [esp+0xc]` (register/schedule).
// FUNCTION: SpinTires.exe 0x00610d30 _FUN_00610d30 size=45
extern "C" void __cdecl FUN_00610d30(void* dst, int n, void* src) {
    if (n <= 0) {
        return;
    }
    do {
        if (dst != 0) {
            ((s32*)dst)[0] = ((s32*)src)[0];
            ((s32*)dst)[1] = ((s32*)src)[1];
        }
        dst = (char*)dst + 8;
        src = (char*)src + 8;
    } while (--n);
}

// ---------------------------------------------------------------------------
// 0x00610d80 / 0x00610f70 / 0x00611150 / 0x00611210: fill n words with the
// value pointed to by the third argument.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00610d80 _FUN_00610d80 size=33
extern "C" void __cdecl FUN_00610d80(s32* dst, int n, s32* val) {
    for (int i = 0; i < n; ++i) {
        dst[i] = *val;
    }
}

// FUNCTION: SpinTires.exe 0x00610f70 _FUN_00610f70 size=33
extern "C" void __cdecl FUN_00610f70(s32* dst, int n, s32* val) {
    for (int i = 0; i < n; ++i) {
        dst[i] = *val;
    }
}

// FUNCTION: SpinTires.exe 0x00611150 _FUN_00611150 size=33
extern "C" void __cdecl FUN_00611150(s32* dst, int n, s32* val) {
    for (int i = 0; i < n; ++i) {
        dst[i] = *val;
    }
}

// FUNCTION: SpinTires.exe 0x00611210 _FUN_00611210 size=33
extern "C" void __cdecl FUN_00611210(s32* dst, int n, s32* val) {
    for (int i = 0; i < n; ++i) {
        dst[i] = *val;
    }
}

// ---------------------------------------------------------------------------
// 0x00611240: 4-byte element copy loop.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00611240 _FUN_00611240 size=34
extern "C" void __cdecl FUN_00611240(s32* dst, int n, s32* src) {
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
}

// ---------------------------------------------------------------------------
// 0x00611300: state-selected element.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00611300 ?Get@TagIndex@exe_q@@QAEPAHXZ size=24
s32* TagIndex::Get() {
    return m_data + ((0x12 >> (m_state * 2)) & 3) + 2;
}

// ---------------------------------------------------------------------------
// 0x00611bf0: sentinel-aware comparison of two pairs (cdecl).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00611bf0 _FUN_00611bf0 size=55
extern "C" int __cdecl FUN_00611bf0(SentinelPair* a, SentinelPair* b) {
    if (a->m_a == b->m_a && (a->m_a == 0 || a->m_a == 0x7fff)) {
        return true;
    }
    if (a->m_b == b->m_b && (a->m_b == 0 || a->m_b == 0x7fff)) {
        return true;
    }
    return false;
}


// ---------------------------------------------------------------------------
// 0x00613a80: nibble pack.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00613a80 ?Set@NibblePack@exe_q@@QAEXEE@Z size=17
void NibblePack::Set(u8 hi, u8 lo) {
    m_b = (u8)((hi << 4) | lo);
}

// FUNCTION: SpinTires.exe 0x00613aa0 ?Init@Init11@exe_q@@QAEXXZ size=11
void Init11::Init() {
    m_x = 0;
    m_b = 0x11;
}

// Residue: target `mov ecx, [ecx]` vs base `mov eax, [ecx]` (register/schedule).
// FUNCTION: SpinTires.exe 0x00613ab0 ?Put@StoreOut@exe_q@@QBEXPAH@Z size=11
void StoreOut::Put(s32* out) const {
    *out = m_x;
}

// FUNCTION: SpinTires.exe 0x00613b20 ??0FourCopy@exe_q@@QAE@PAH@Z size=31
FourCopy::FourCopy(s32* src) : m0(src[0]), m1(src[1]), m2(src[2]), m3(src[3]) {}

// FUNCTION: SpinTires.exe 0x00613b80 ??0Vtbl4d1c@exe_q@@QAE@XZ size=9
// RELOC: 0x4 DIR32 _g_ExeQ_BF4D1C
Vtbl4d1c::Vtbl4d1c() {
    m_vt = &g_ExeQ_BF4D1C;
}

// FUNCTION: SpinTires.exe 0x00613b90 ?Set@Vec4Perm@exe_q@@QAEXPAM@Z size=57
void Vec4Perm::Set(float* p) {
    float a0 = p[0];
    float a1 = p[1];
    float a2 = p[2];
    float a3 = p[3];
    x = a1;
    y = a0;
    z = a2;
    w = a3;
}

// FUNCTION: SpinTires.exe 0x00613bd0 ??0Ptr1k@exe_q@@QAE@PAX@Z size=11
Ptr1k::Ptr1k(void* p) : m_p(p) {}

// FUNCTION: SpinTires.exe 0x00613be0 ?Set@WordSet@exe_q@@QAEXH@Z size=9
void WordSet::Set(s32 v) {
    m_x = v;
}

// FUNCTION: SpinTires.exe 0x00613bf0 ??0Float1@exe_q@@QAE@M@Z size=11
Float1::Float1(float f) : m_f(f) {}

// FUNCTION: SpinTires.exe 0x00613c20 ??0Ptr1l@exe_q@@QAE@PAX@Z size=11
Ptr1l::Ptr1l(void* p) : m_p(p) {}

// Residue: target `<nop>` vs base `fld st, dword ptr [eax]` (FP/frame/EH).
// FUNCTION: SpinTires.exe 0x00613c00 _FUN_00613c00 size=25
extern "C" void __cdecl FUN_00613c00(float* a, float* b) {
    float t = *a;
    *a = *b;
    *b = t;
}

// Residue: target `<nop>` vs base `fstp dword ptr [eax+0x48], st` (FP/frame/EH).
// FUNCTION: SpinTires.exe 0x00613c90 ??0Ctor48@exe_q@@QAE@XZ size=28
// RELOC: 0x2 DIR32 _g_ExeQ_BF4D24
// RELOC: 0x14 DIR32 _g_ExeQ_BED140
Ctor48::Ctor48() {
    m_c = g_ExeQ_BF4D24;
    m_a = 1;
    m_b = g_ExeQ_BED140;
}


// ---------------------------------------------------------------------------
// 0x00614a30: vtable-only constructor.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00614a30 ??0Vtbl4d2c@exe_q@@QAE@XZ size=9
// RELOC: 0x4 DIR32 _g_ExeQ_BF4D2C
Vtbl4d2c::Vtbl4d2c() {
    m_vt = &g_ExeQ_BF4D2C;
}

// ---------------------------------------------------------------------------
// 0x00614d40: one-time initialisation guard for a pair of globals; returns
// the address of the first.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00614d40 _FUN_00614d40 size=37
// RELOC: 0x7 DIR32 _g_ExeQ_CC1AF0
// RELOC: 0xf DIR32 _g_ExeQ_CC1AF0
// RELOC: 0x16 DIR32 _g_ExeQ_CC1AE8
// RELOC: 0x1b DIR32 _g_ExeQ_CC1AEC
// RELOC: 0x20 DIR32 _g_ExeQ_CC1AE8
extern "C" s32* __cdecl FUN_00614d40() {
    if ((g_ExeQ_CC1AF0 & 1) == 0) {
        g_ExeQ_CC1AF0 |= 1;
        g_ExeQ_CC1AE8 = 0;
        g_ExeQ_CC1AEC = 0;
    }
    return &g_ExeQ_CC1AE8;
}

// ---------------------------------------------------------------------------
// 0x00614d70 / 0x00614d90: copy a word and a two-bit state.
// ---------------------------------------------------------------------------

// Residue: target `mov ecx, [ecx+0x4]` vs base `mov [eax], edx` (register/schedule).
// FUNCTION: SpinTires.exe 0x00614d70 ?Get@GetPairA@exe_q@@QBEXPAH@Z size=29
void GetPairA::Get(s32* out) const {
    out[0] = m_a;
    out[1] = (9 >> (m_state * 2)) & 3;
}

// Residue: target `mov ecx, [ecx+0x4]` vs base `mov [eax], edx` (register/schedule).
// FUNCTION: SpinTires.exe 0x00614d90 ?Get@GetPairB@exe_q@@QBEXPAH@Z size=29
void GetPairB::Get(s32* out) const {
    out[0] = m_a;
    out[1] = (0x12 >> (m_state * 2)) & 3;
}

// ---------------------------------------------------------------------------
// 0x00614db0 / 0x00614dd0 / 0x00614ff0: state-selected element.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00614db0 ?Get@TagIndexB@exe_q@@QAEPAHXZ size=24
s32* TagIndexB::Get() {
    return m_data + ((9 >> (m_state * 2)) & 3) + 2;
}

// FUNCTION: SpinTires.exe 0x00614dd0 ?Get@TagIndexC@exe_q@@QAEPAHXZ size=24
s32* TagIndexC::Get() {
    return m_data + ((0x12 >> (m_state * 2)) & 3) + 2;
}

// FUNCTION: SpinTires.exe 0x00614ff0 ?Get@TagIndexD@exe_q@@QAEPAHXZ size=24
s32* TagIndexD::Get() {
    return m_data + ((9 >> (m_state * 2)) & 3) + 2;
}

// ---------------------------------------------------------------------------
// 0x00614ed0: store the word at +0x1C.
// ---------------------------------------------------------------------------

// Residue: target `mov ecx, [ecx+0x1c]` vs base `mov eax, [ecx+0x1c]` (register/schedule).
// FUNCTION: SpinTires.exe 0x00614ed0 ?Get@StoreOut1c@exe_q@@QBEXPAH@Z size=12
void StoreOut1c::Get(s32* out) const {
    *out = m_x;
}

// ---------------------------------------------------------------------------
// 0x00614fc0: two-word constructor.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00614fc0 ??0Pair2e@exe_q@@QAE@HH@Z size=18
Pair2e::Pair2e(s32 a, s32 b) : m_a(a), m_b(b) {}

// ---------------------------------------------------------------------------
// 0x00614fe0: end() of a (first, count) pair.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00614fe0 ?End@End4B@exe_q@@QAEPAHXZ size=10
s32* End4B::End() {
    return m_first + m_count + 2;
}

// ---------------------------------------------------------------------------
// 0x00614f90 / 0x00615100: top-bit-masked word at +0x04.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00614f90 ?Flags@Flags31B@exe_q@@QBEIXZ size=9
u32 Flags31B::Flags() const {
    return m_f & 0x7fffffff;
}

// FUNCTION: SpinTires.exe 0x00615100 ?Flags@Flags31C@exe_q@@QBEIXZ size=9
u32 Flags31C::Flags() const {
    return m_f & 0x7fffffff;
}

// ---------------------------------------------------------------------------
// 0x00615320 / 0x00615430: count resets.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00615320 ?Reset@CountResetE@exe_q@@QAEXXZ size=8
void CountResetE::Reset() { m_count = 0; }

// FUNCTION: SpinTires.exe 0x00615430 ?Reset@CountResetF@exe_q@@QAEXXZ size=8
void CountResetF::Reset() { m_count = 0; }

// ---------------------------------------------------------------------------
// 0x00615370: word subtract.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00615370 ?Sub@Sub4@exe_q@@QAEXH@Z size=10
void Sub4::Sub(s32 n) {
    m_n -= n;
}

// ---------------------------------------------------------------------------
// 0x00615480: push a pointed-to word.
// ---------------------------------------------------------------------------

// Residue: target `lea eax, [edx+eax*0x4]` vs base `push esi` (register/schedule).
// FUNCTION: SpinTires.exe 0x00615480 ?Push@PushVec@exe_q@@QAEXPAH@Z size=22
void PushVec::Push(s32* v) {
    m_data[m_count] = *v;
    m_count++;
}

// FUNCTION: SpinTires.exe 0x614ee0 ??0Triple8000s@exe_q@@QAE@XZ size=23
Triple8000s::Triple8000s() : m_a(0), m_b(0), m_c(0x80000000) {}

// FUNCTION: SpinTires.exe 0x614f50 ??0Triple8000t@exe_q@@QAE@XZ size=23
Triple8000t::Triple8000t() : m_a(0), m_b(0), m_c(0x80000000) {}

// FUNCTION: SpinTires.exe 0x614f70 ??0Triple8000u@exe_q@@QAE@XZ size=23
Triple8000u::Triple8000u() : m_a(0), m_b(0), m_c(0x80000000) {}

// FUNCTION: SpinTires.exe 0x615010 ??0Triple8000v@exe_q@@QAE@XZ size=23
Triple8000v::Triple8000v() : m_a(0), m_b(0), m_c(0x80000000) {}

// FUNCTION: SpinTires.exe 0x615030 ??0Triple8000w@exe_q@@QAE@XZ size=23
Triple8000w::Triple8000w() : m_a(0), m_b(0), m_c(0x80000000) {}

// FUNCTION: SpinTires.exe 0x615050 ??0Triple8000x@exe_q@@QAE@XZ size=23
Triple8000x::Triple8000x() : m_a(0), m_b(0), m_c(0x80000000) {}

// FUNCTION: SpinTires.exe 0x615130 ??0Triple8000y@exe_q@@QAE@XZ size=23
Triple8000y::Triple8000y() : m_a(0), m_b(0), m_c(0x80000000) {}

// FUNCTION: SpinTires.exe 0x615150 ??0Triple8000z@exe_q@@QAE@XZ size=23
Triple8000z::Triple8000z() : m_a(0), m_b(0), m_c(0x80000000) {}

// FUNCTION: SpinTires.exe 0x615170 ??0Triple8000aa@exe_q@@QAE@XZ size=23
Triple8000aa::Triple8000aa() : m_a(0), m_b(0), m_c(0x80000000) {}

// FUNCTION: SpinTires.exe 0x615190 ??0Triple8000ab@exe_q@@QAE@XZ size=23
Triple8000ab::Triple8000ab() : m_a(0), m_b(0), m_c(0x80000000) {}

// FUNCTION: SpinTires.exe 0x6151b0 ??0Triple8000ac@exe_q@@QAE@XZ size=23
Triple8000ac::Triple8000ac() : m_a(0), m_b(0), m_c(0x80000000) {}

// FUNCTION: SpinTires.exe 0x6151e0 ??0Triple8000ad@exe_q@@QAE@XZ size=23
Triple8000ad::Triple8000ad() : m_a(0), m_b(0), m_c(0x80000000) {}

// FUNCTION: SpinTires.exe 0x615200 ??0Triple8000ae@exe_q@@QAE@XZ size=23
Triple8000ae::Triple8000ae() : m_a(0), m_b(0), m_c(0x80000000) {}

// FUNCTION: SpinTires.exe 0x6160d0 ?Reset@CountResetG@exe_q@@QAEXXZ size=8
void CountResetG::Reset() { m_count = 0; }

// FUNCTION: SpinTires.exe 0x616150 ?Reset@CountResetH@exe_q@@QAEXXZ size=8
void CountResetH::Reset() { m_count = 0; }

// FUNCTION: SpinTires.exe 0x6169b0 ?Reset@CountResetI@exe_q@@QAEXXZ size=8
void CountResetI::Reset() { m_count = 0; }

// FUNCTION: SpinTires.exe 0x616c50 ?Reset@CountResetJ@exe_q@@QAEXXZ size=8
void CountResetJ::Reset() { m_count = 0; }

// FUNCTION: SpinTires.exe 0x616c60 ?Reset@CountResetK@exe_q@@QAEXXZ size=8
void CountResetK::Reset() { m_count = 0; }

// FUNCTION: SpinTires.exe 0x6173e0 ?Reset@CountResetL@exe_q@@QAEXXZ size=8
void CountResetL::Reset() { m_count = 0; }

// FUNCTION: SpinTires.exe 0x617650 ?Reset@CountResetM@exe_q@@QAEXXZ size=8
void CountResetM::Reset() { m_count = 0; }

// FUNCTION: SpinTires.exe 0x6176a0 ?Reset@CountResetN@exe_q@@QAEXXZ size=8
void CountResetN::Reset() { m_count = 0; }

// FUNCTION: SpinTires.exe 0x6176b0 ?Reset@CountResetO@exe_q@@QAEXXZ size=8
void CountResetO::Reset() { m_count = 0; }

// FUNCTION: SpinTires.exe 0x6160e0 ?Sub@Sub4B@exe_q@@QAEXH@Z size=10
void Sub4B::Sub(s32 n) { m_n -= n; }

// FUNCTION: SpinTires.exe 0x6162c0 ?Sub@Sub4C@exe_q@@QAEXH@Z size=10
void Sub4C::Sub(s32 n) { m_n -= n; }

// FUNCTION: SpinTires.exe 0x6169c0 ?Sub@Sub4D@exe_q@@QAEXH@Z size=10
void Sub4D::Sub(s32 n) { m_n -= n; }


// ---------------------------------------------------------------------------
// 0x00616130 / 0x00616310: erase at index by moving the last element down.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00616130 ?EraseAt@EraseVecA@exe_q@@QAEXH@Z size=25
void EraseVecA::EraseAt(int i) {
    --m_count;
    if (m_count != i) {
        m_data[i] = m_data[m_count];
    }
}

// FUNCTION: SpinTires.exe 0x00616310 ?EraseAt@EraseVecB@exe_q@@QAEXH@Z size=25
void EraseVecB::EraseAt(int i) {
    --m_count;
    if (m_count != i) {
        m_data[i] = m_data[m_count];
    }
}

// ---------------------------------------------------------------------------
// 0x006163d0 / 0x00616480: split a tagged value (cdecl).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x006163d0 _FUN_006163d0 size=25
extern "C" void __cdecl FUN_006163d0(u32 v, u32* addr, u32* tag) {
    *tag = v & 3;
    *addr = v & ~3u;
}

// FUNCTION: SpinTires.exe 0x00616480 _FUN_00616480 size=25
extern "C" void __cdecl FUN_00616480(u32 v, u32* addr, u32* tag) {
    *tag = v & 3;
    *addr = v & ~3u;
}

// ---------------------------------------------------------------------------
// 0x006164e0..: further tagged triples and pair getters.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00616500 ??0TaggedTripleE@exe_q@@QAE@PAXHI@Z size=31
TaggedTripleE::TaggedTripleE(void* p, s32 n, u32 cap) : m_p(p), m_n(n), m_cap(cap | 0x80000000) {}

// FUNCTION: SpinTires.exe 0x00616520 ??0TaggedTripleF@exe_q@@QAE@PAXHI@Z size=31
TaggedTripleF::TaggedTripleF(void* p, s32 n, u32 cap) : m_p(p), m_n(n), m_cap(cap | 0x80000000) {}

// FUNCTION: SpinTires.exe 0x00616580 ??0TaggedTripleG@exe_q@@QAE@PAXHI@Z size=31
TaggedTripleG::TaggedTripleG(void* p, s32 n, u32 cap) : m_p(p), m_n(n), m_cap(cap | 0x80000000) {}

// FUNCTION: SpinTires.exe 0x00617280 ??0TaggedTripleH@exe_q@@QAE@PAXHI@Z size=31
TaggedTripleH::TaggedTripleH(void* p, s32 n, u32 cap) : m_p(p), m_n(n), m_cap(cap | 0x80000000) {}

// Residue: target `mov ecx, [ecx+0x4]` vs base `mov [eax], edx` (register/schedule).
// FUNCTION: SpinTires.exe 0x00616540 ?Get@GetPairC@exe_q@@QBEXPAH@Z size=29
void GetPairC::Get(s32* out) const {
    out[0] = m_a;
    out[1] = (9 >> (m_state * 2)) & 3;
}

// Residue: target `mov ecx, [ecx+0x4]` vs base `mov [eax], edx` (register/schedule).
// FUNCTION: SpinTires.exe 0x00616560 ?Get@GetPairD@exe_q@@QBEXPAH@Z size=29
void GetPairD::Get(s32* out) const {
    out[0] = m_a;
    out[1] = (0x12 >> (m_state * 2)) & 3;
}

// FUNCTION: SpinTires.exe 0x006165a0 ?At@ModIndex12B@exe_q@@QAEPAHI@Z size=20
s32* ModIndex12B::At(u32 i) {
    return m_data + (i % m_count) * 3;
}

// FUNCTION: SpinTires.exe 0x006165c0 ?At@ModIndex12C@exe_q@@QAEPAHI@Z size=20
s32* ModIndex12C::At(u32 i) {
    return m_data + (i % m_count) * 3;
}

// FUNCTION: SpinTires.exe 0x006165e0 ??0TripleNeg1@exe_q@@QAE@XZ size=23
TripleNeg1::TripleNeg1() : m_a(0), m_b(0), m_c(-1) {}

// FUNCTION: SpinTires.exe 0x00616600 ??0Pair1A@exe_q@@QAE@PAX@Z size=18
Pair1A::Pair1A(void* p) : m_p(p), m_one(1) {}

// FUNCTION: SpinTires.exe 0x00616620 ??0Pair1B@exe_q@@QAE@PAX@Z size=18
Pair1B::Pair1B(void* p) : m_p(p), m_one(1) {}

// FUNCTION: SpinTires.exe 0x00616640 ??0Pair1C@exe_q@@QAE@PAX@Z size=18
Pair1C::Pair1C(void* p) : m_p(p), m_one(1) {}

// FUNCTION: SpinTires.exe 0x006166b0 ??0Pair1D@exe_q@@QAE@PAX@Z size=18
Pair1D::Pair1D(void* p) : m_p(p), m_one(1) {}

// FUNCTION: SpinTires.exe 0x006166d0 ??0Pair1E@exe_q@@QAE@PAX@Z size=18
Pair1E::Pair1E(void* p) : m_p(p), m_one(1) {}

// FUNCTION: SpinTires.exe 0x00616680 ??0VtCtorD@exe_q@@QAE@PAH@Z size=20
// RELOC: 0x8 DIR32 _g_ExeQ_BF4D58
VtCtorD::VtCtorD(s32* p) {
    m_vt = &g_ExeQ_BF4D58;
    m_x = *p;
}

// Residue: target `add ecx, 0x14` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x00616710 ??0Copy8Fields@exe_q@@QAE@PAU01@@Z size=47
Copy8Fields::Copy8Fields(Copy8Fields* src) {
    m_08 = src->m_08;
    m_0c = src->m_0c;
    m_10 = src->m_10;
    s32* p = &src->m_14;
    m_14 = p[0];
    m_18 = p[1];
    m_1c = p[2];
}

// ---------------------------------------------------------------------------
// 0x00616900 / 0x00617540: 8-byte element copy loop with a per-element null
// check (cdecl).
// ---------------------------------------------------------------------------

// Residue: target `mov eax, [esp+0x4]` vs base `mov edx, [esp+0xc]` (register/schedule).
// FUNCTION: SpinTires.exe 0x00616900 _FUN_00616900 size=41
extern "C" void __cdecl FUN_00616900(void* dst, int n, void* src) {
    if (n <= 0) {
        return;
    }
    do {
        if (dst != 0) {
            ((s32*)dst)[0] = ((s32*)src)[0];
            ((s32*)dst)[1] = ((s32*)src)[1];
        }
        dst = (char*)dst + 8;
    } while (--n);
}

// Residue: target `mov eax, [esp+0x4]` vs base `mov edx, [esp+0xc]` (register/schedule).
// FUNCTION: SpinTires.exe 0x00617540 _FUN_00617540 size=41
extern "C" void __cdecl FUN_00617540(void* dst, int n, void* src) {
    if (n <= 0) {
        return;
    }
    do {
        if (dst != 0) {
            ((s32*)dst)[0] = ((s32*)src)[0];
            ((s32*)dst)[1] = ((s32*)src)[1];
        }
        dst = (char*)dst + 8;
    } while (--n);
}

// ---------------------------------------------------------------------------
// 0x00616a90 / 0x00617190: copy one source element into n destinations.
// ---------------------------------------------------------------------------

// Residue: target `mov ecx, [esp+0x8]` vs base `mov edx, [esp+0x8]` (register/schedule).
// FUNCTION: SpinTires.exe 0x00616a90 _FUN_00616a90 size=48
extern "C" void __cdecl FUN_00616a90(E70* dst, int n, E70* src) {
    if (n > 0) {
        do {
            if (dst != 0) {
                *dst = *src;
            }
            ++dst;
        } while (--n);
    }
}

// Residue: target `mov ecx, [esp+0x8]` vs base `mov edx, [esp+0x8]` (register/schedule).
// FUNCTION: SpinTires.exe 0x00617190 _FUN_00617190 size=48
extern "C" void __cdecl FUN_00617190(E20x* dst, int n, E20x* src) {
    if (n > 0) {
        do {
            if (dst != 0) {
                *dst = *src;
            }
            ++dst;
        } while (--n);
    }
}

// ---------------------------------------------------------------------------
// 0x00617200 / 0x00617660: zero-fill element arrays (12 and 20 bytes).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00617200 _FUN_00617200 size=46
extern "C" void __cdecl FUN_00617200(E12b* p, int n) {
    if (n > 0) {
        do {
            if (p != 0) {
                p->w[0] = 0;
                p->w[1] = 0;
                p->w[2] = 0x80000000;
            }
            ++p;
        } while (--n);
    }
}

// Residue: target `add eax, 0x4` vs base `mov edi, edi` (control-flow).
// FUNCTION: SpinTires.exe 0x00617660 _FUN_00617660 size=49
extern "C" void __cdecl FUN_00617660(E20y* p, int n) {
    for (; n > 0; --n) {
        if (p != 0) {
            p->w[0] = 0;
            p->w[1] = 0;
            p->w[2] = 0;
            p->w[3] = 0;
            p->w[4] = 0;
        }
        ++p;
    }
}

// ---------------------------------------------------------------------------
// 0x006172e0: another tagged triple.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x006172e0 ??0Triple8000af@exe_q@@QAE@XZ size=23
Triple8000af::Triple8000af() : m_a(0), m_b(0), m_c(0x80000000) {}

// ---------------------------------------------------------------------------
// 0x006174d0: two-level table lookup with a default.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x006174d0 ?Get@Lookup@exe_q@@QBEHHH@Z size=36
s32 Lookup::Get(int l, int h) const {
    int idx = ((h >> 11) * 16) + (l >> 11);
    s32 v = m_table[idx];
    return v != 0 ? v : m_default;
}

// ---------------------------------------------------------------------------
// 0x00617750: one-time initialisation guard (same shape as 0x00614d40).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00617750 _FUN_00617750 size=37
// RELOC: 0x7 DIR32 _g_ExeQ_CC1AFC
// RELOC: 0xf DIR32 _g_ExeQ_CC1AFC
// RELOC: 0x16 DIR32 _g_ExeQ_CC1AF4
// RELOC: 0x1b DIR32 _g_ExeQ_CC1AF8
// RELOC: 0x20 DIR32 _g_ExeQ_CC1AF4
extern "C" s32* __cdecl FUN_00617750() {
    if ((g_ExeQ_CC1AFC & 1) == 0) {
        g_ExeQ_CC1AFC |= 1;
        g_ExeQ_CC1AF4 = 0;
        g_ExeQ_CC1AF8 = 0;
    }
    return &g_ExeQ_CC1AF4;
}

// ---------------------------------------------------------------------------
// 0x00617780 / 0x006177a0: three-word constructors from (word, pointer).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00617780 ??0PairCtor2A@exe_q@@QAE@HPAH@Z size=26
PairCtor2A::PairCtor2A(s32 v, s32* p) : m0(v), m1(p[0]), m2(p[1]) {}

// FUNCTION: SpinTires.exe 0x006177a0 ??0PairCtor2B@exe_q@@QAE@HPAH@Z size=26
PairCtor2B::PairCtor2B(s32 v, s32* p) : m0(v), m1(p[0]), m2(p[1]) {}

// ---------------------------------------------------------------------------
// 0x00617870: re-tag the pointer pair from the table entry.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00617870 ?Update@TaggedPtr@exe_q@@QAEXXZ size=23
void TaggedPtr::Update() {
    u32 v = ((u32*)m_ptr)[m_tag + 5];
    m_tag = v & 3;
    m_ptr = (s32*)(v & ~3u);
}


// ---------------------------------------------------------------------------
// 0x006177c0 / 0x00617810 / 0x00618880 / 0x00618af0: further tagged triples.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x006177c0 ??0Triple8000ag@exe_q@@QAE@XZ size=23
Triple8000ag::Triple8000ag() : m_a(0), m_b(0), m_c(0x80000000) {}

// FUNCTION: SpinTires.exe 0x00617810 ??0Triple8000ah@exe_q@@QAE@XZ size=23
Triple8000ah::Triple8000ah() : m_a(0), m_b(0), m_c(0x80000000) {}

// FUNCTION: SpinTires.exe 0x00618880 ??0Triple8000ai@exe_q@@QAE@XZ size=23
Triple8000ai::Triple8000ai() : m_a(0), m_b(0), m_c(0x80000000) {}

// FUNCTION: SpinTires.exe 0x00618af0 ??0Triple8000aj@exe_q@@QAE@XZ size=23
Triple8000aj::Triple8000aj() : m_a(0), m_b(0), m_c(0x80000000) {}

// FUNCTION: SpinTires.exe 0x00617ae0 ?Sub@Sub4E@exe_q@@QAEXH@Z size=10
void Sub4E::Sub(s32 n) { m_n -= n; }

// FUNCTION: SpinTires.exe 0x00618300 _FUN_00618300 size=8
extern "C" s32 __cdecl FUN_00618300(s32* p) {
    return p[9];
}

// FUNCTION: SpinTires.exe 0x00618cb0 ??0Ctor12@exe_q@@QAE@XZ size=12
Ctor12::Ctor12() {
    m_a = -1;
    m_b = -1;
}

// Residue: target `<nop>` vs base `mov edx, ecx` (register/schedule).
// FUNCTION: SpinTires.exe 0x00618a80 ?EraseAt@EraseVec16@exe_q@@QAEXH@Z size=53
void EraseVec16::EraseAt(int i) {
    --m_count;
    if (i != m_count) {
        m_data[i] = m_data[m_count];
    }
}

// FUNCTION: SpinTires.exe 0x00618ac0 _FUN_00618ac0 size=37
extern "C" void __cdecl FUN_00618ac0(E16z* p, int n) {
    if (n > 0) {
        do {
            if (p != 0) {
                p->m_c = 0;
                p->m_b = 0;
                p->m_a = 0;
            }
            ++p;
        } while (--n);
    }
}


// ---------------------------------------------------------------------------
// 0x0060fc90: 0x2C-byte record constructor.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0060fc90 ??0Vec7@exe_q@@QAE@PAXPAH@Z size=51
Vec7::Vec7(void* p, s32* v)
    : m_p(p), m_10(v[0]), m_14(v[1]), m_18(v[2]), m_1c(v[3]), m_20(1.0f), m_24(0.0f), m_28(0.0f) {}


// ---------------------------------------------------------------------------
// 0x0060fec0: bit-hash of three floats.
// ---------------------------------------------------------------------------

// Residue: target `<nop>` vs base `fld st, dword ptr [eax+0x4]` (FP/frame/EH).
// FUNCTION: SpinTires.exe 0x0060fec0 ?Hash@HashPtr@exe_q@@QBEHXZ size=61
int HashPtr::Hash() const {
    union {
        float f[3];
        int i[3];
    } u;
    u.f[0] = m_p[0];
    u.f[1] = m_p[1];
    u.f[2] = m_p[2];
    return (u.i[0] * 0x402e2f4b) ^ (u.i[1] * 0x4037bad5) ^ (u.i[2] * 0x728eebf3);
}

}  // namespace exe_q

// ---------------------------------------------------------------------------
// Residue and unclaimed leaves (kept as documented near-matches, never forced)
//
// Near matches, with the first differing instruction:
//   96.7% ?Get@PairOut...        mov ecx,[ecx+4] scheduled after mov [eax],edx
//                                (target loads it before the first store)
//   85.6% ?Hash@HashPtr...        union stack-slot order differs after fstp
//   65.5% ?Find@FindVec...        target `jge` into a shared `or eax,-1`
//                                epilogue with `push esi` before the branch;
//                                ours duplicates the early `jl` return
//   84.8% ??0FiveZero...         zero-store order is descending; target
//                                ascending (0,4,8,C,10)
//   65.4% ?LessOut/?LessEqOut...  target hoists mov eax,[esp+4] before the
//                                branch and materialises 0xF/0 in ecx
//    6.9% ?Max@FloatOps...        target fucomi/fcmovb idiom; ours
//                                fcompp/fnstsw/fld-st
//   81.6% _FUN_00610d30          target indexes one pointer off the other
//                                ([ecx+eax]); ours increments both
//   95.0% ?Put@StoreOut /        register swap: target mov ecx,[ecx] then
//   95.0% ?Get@StoreOut1c        mov eax,[esp+4]; ours the reverse
//   64.4% _FUN_00613c00          target keeps the first temp as an integer
//                                (mov ecx,[eax]); ours uses fld/fstp
//   71.4% ??0Ctor48...           target hoists flds before mov eax,ecx
//   88.0% ?Get@GetPairA..D       target hoists mov ecx,[ecx+4] before the
//                                first store to the out pointer
//   89.9% ??0Copy8Fields...      add ecx,0x14 strength reduction scheduled
//                                differently
//   99.3% _FUN_00616900 /        dst/src argument load order swapped
//         _FUN_00617540
//   94.8% _FUN_00616a90 /        target sub edx,1; jne; ours dec/test/jg
//         _FUN_00617190
//   61.9% _FUN_00617660          target addresses stores off [eax-4]; ours
//                                off [eax]
//   17.1% ?EraseAt@EraseVec16    target keeps this in ecx; ours copies to edx
//   70.5% ?Push@PushVec          target lea's the slot first; ours stores
//                                through [edx+eax*4]
//
// Unclaimed clean leaves (no source claimed in this wave):
//   0x0060fdc0 152B cdecl x87      0x0060ffa0 133B thiscall(28) x87
//   0x00610050 190B thiscall(4)     0x00610130 135B thiscall(4) x87
//   0x00610630  51B duplicate of the Find shape above
//   0x006133a0  92B stdcall x87    0x00613640 236B cdecl x87
//   0x00614740 216B cdecl x87      0x00614ca0 124B thiscall(4) x87
//   0x006164e0  17B pair copy      0x00618cc0  56B static-guard ctor
//   0x00618d00 176B thiscall x87
// ---------------------------------------------------------------------------
