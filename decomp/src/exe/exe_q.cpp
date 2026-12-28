#include "exe/exe_q.h"
#include "exe/hk_aabb_query.h"

#include <new>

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
    s32* slot = m_data + m_count;
    s32* const* slotView = &slot;
    **slotView = *v;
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

// FUNCTION: SpinTires.exe 0x00616900 _FUN_00616900 size=41
extern "C" void __cdecl FUN_00616900(void* dst, int n, void* src) {
    if (n <= 0) return;
    s32* d = (s32*)dst;
    const s32* s = (const s32*)src;
    do {
        if (d) { d[0] = s[0]; d[1] = s[1]; }
        d += 2;
    } while (--n);
}

// FUNCTION: SpinTires.exe 0x00617540 _FUN_00617540 size=41
extern "C" void __cdecl FUN_00617540(void* dst, int n, void* src) {
    if (n <= 0) return;
    s32* d = (s32*)dst;
    const s32* s = (const s32*)src;
    do {
        if (d) { d[0] = s[0]; d[1] = s[1]; }
        d += 2;
    } while (--n);
}

// ---------------------------------------------------------------------------
// 0x00616a90 / 0x00617190: copy one source element into n destinations.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00616a90 _FUN_00616a90 size=48
extern "C" void __cdecl FUN_00616a90(E70* dst, int n, E70* src) {
    if (n <= 0) return;
    E70* d = dst;
    const E70* s = src;
    int c = n;
    do {
        if (d) *d = *s;
        ++d;
    } while (--c);
}
// FUNCTION: SpinTires.exe 0x00617190 _FUN_00617190 size=48
extern "C" void __cdecl FUN_00617190(E20x* dst, int n, E20x* src) {
    if (n <= 0) return;
    E20x* d = dst;
    const E20x* s = src;
    int c = n;
    do {
        if (d) *d = *s;
        ++d;
    } while (--c);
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

// ---------------------------------------------------------------------------
// Coverage wave: leaves surfaced from the 0x0060fa30..0x0061xxxx bed. One
// verified shape recurs across many VAs, so each shape gets one small layout
// type carrying several distinctly named members (precedent: SelfPtr in
// exe_aa); every definition keeps its own // FUNCTION: annotation.
// ---------------------------------------------------------------------------

// Empty bodies: `ret` only.
// FUNCTION: SpinTires.exe 0x00610580 _empty_610580
extern "C" void __cdecl empty_610580() {}
// FUNCTION: SpinTires.exe 0x00610600 _empty_610600
extern "C" void __cdecl empty_610600() {}
// FUNCTION: SpinTires.exe 0x00610690 _empty_610690
extern "C" void __cdecl empty_610690() {}
// FUNCTION: SpinTires.exe 0x00610720 _empty_610720
extern "C" void __cdecl empty_610720() {}
// FUNCTION: SpinTires.exe 0x00610780 _empty_610780
extern "C" void __cdecl empty_610780() {}
// FUNCTION: SpinTires.exe 0x00610800 _empty_610800
extern "C" void __cdecl empty_610800() {}
// FUNCTION: SpinTires.exe 0x00610870 _empty_610870
extern "C" void __cdecl empty_610870() {}
// FUNCTION: SpinTires.exe 0x006108c0 _empty_6108c0
extern "C" void __cdecl empty_6108c0() {}
// FUNCTION: SpinTires.exe 0x006108f0 _empty_6108f0
extern "C" void __cdecl empty_6108f0() {}
// FUNCTION: SpinTires.exe 0x00610940 _empty_610940
extern "C" void __cdecl empty_610940() {}
// FUNCTION: SpinTires.exe 0x00610990 _empty_610990
extern "C" void __cdecl empty_610990() {}
// FUNCTION: SpinTires.exe 0x006109f0 _empty_6109f0
extern "C" void __cdecl empty_6109f0() {}
// FUNCTION: SpinTires.exe 0x00610a40 _empty_610a40
extern "C" void __cdecl empty_610a40() {}
// FUNCTION: SpinTires.exe 0x00610d20 _empty_610d20
extern "C" void __cdecl empty_610d20() {}
// FUNCTION: SpinTires.exe 0x00610d70 _empty_610d70
extern "C" void __cdecl empty_610d70() {}
// FUNCTION: SpinTires.exe 0x00610dc0 _empty_610dc0
extern "C" void __cdecl empty_610dc0() {}
// FUNCTION: SpinTires.exe 0x00610e90 _empty_610e90
extern "C" void __cdecl empty_610e90() {}
// FUNCTION: SpinTires.exe 0x00610eb0 _empty_610eb0
extern "C" void __cdecl empty_610eb0() {}
// FUNCTION: SpinTires.exe 0x00610ec0 _empty_610ec0
extern "C" void __cdecl empty_610ec0() {}
// FUNCTION: SpinTires.exe 0x00610ed0 _empty_610ed0
extern "C" void __cdecl empty_610ed0() {}
// FUNCTION: SpinTires.exe 0x00610ee0 _empty_610ee0
extern "C" void __cdecl empty_610ee0() {}
// FUNCTION: SpinTires.exe 0x00610ef0 _empty_610ef0
extern "C" void __cdecl empty_610ef0() {}
// FUNCTION: SpinTires.exe 0x00610f00 _empty_610f00
extern "C" void __cdecl empty_610f00() {}
// FUNCTION: SpinTires.exe 0x00610f60 _empty_610f60
extern "C" void __cdecl empty_610f60() {}
// FUNCTION: SpinTires.exe 0x00610fa0 _empty_610fa0
extern "C" void __cdecl empty_610fa0() {}
// FUNCTION: SpinTires.exe 0x00611190 _empty_611190
extern "C" void __cdecl empty_611190() {}
// FUNCTION: SpinTires.exe 0x006111a0 _empty_6111a0
extern "C" void __cdecl empty_6111a0() {}
// FUNCTION: SpinTires.exe 0x00611200 _empty_611200
extern "C" void __cdecl empty_611200() {}
// FUNCTION: SpinTires.exe 0x00611560 _empty_611560
extern "C" void __cdecl empty_611560() {}
// FUNCTION: SpinTires.exe 0x00611580 _empty_611580
extern "C" void __cdecl empty_611580() {}
// FUNCTION: SpinTires.exe 0x00611680 _empty_611680
extern "C" void __cdecl empty_611680() {}
// FUNCTION: SpinTires.exe 0x00611730 _empty_611730
extern "C" void __cdecl empty_611730() {}
// FUNCTION: SpinTires.exe 0x006117c0 _empty_6117c0
extern "C" void __cdecl empty_6117c0() {}
// FUNCTION: SpinTires.exe 0x006117d0 _empty_6117d0
extern "C" void __cdecl empty_6117d0() {}
// FUNCTION: SpinTires.exe 0x00611990 _empty_611990
extern "C" void __cdecl empty_611990() {}
// FUNCTION: SpinTires.exe 0x006119a0 _empty_6119a0
extern "C" void __cdecl empty_6119a0() {}
// FUNCTION: SpinTires.exe 0x006119b0 _empty_6119b0
extern "C" void __cdecl empty_6119b0() {}
// FUNCTION: SpinTires.exe 0x006119c0 _empty_6119c0
extern "C" void __cdecl empty_6119c0() {}
// FUNCTION: SpinTires.exe 0x00611a30 _empty_611a30
extern "C" void __cdecl empty_611a30() {}
// FUNCTION: SpinTires.exe 0x00611d30 _empty_611d30
extern "C" void __cdecl empty_611d30() {}
// FUNCTION: SpinTires.exe 0x00611d90 _empty_611d90
extern "C" void __cdecl empty_611d90() {}
// FUNCTION: SpinTires.exe 0x00611ec0 _empty_611ec0
extern "C" void __cdecl empty_611ec0() {}
// FUNCTION: SpinTires.exe 0x00611ef0 _empty_611ef0
extern "C" void __cdecl empty_611ef0() {}
// FUNCTION: SpinTires.exe 0x00612000 _empty_612000
extern "C" void __cdecl empty_612000() {}
// FUNCTION: SpinTires.exe 0x00612210 _empty_612210
extern "C" void __cdecl empty_612210() {}
// FUNCTION: SpinTires.exe 0x006123b0 _empty_6123b0
extern "C" void __cdecl empty_6123b0() {}
// FUNCTION: SpinTires.exe 0x006125d0 _empty_6125d0
extern "C" void __cdecl empty_6125d0() {}
// FUNCTION: SpinTires.exe 0x006127f0 _empty_6127f0
extern "C" void __cdecl empty_6127f0() {}
// FUNCTION: SpinTires.exe 0x00612a10 _empty_612a10
extern "C" void __cdecl empty_612a10() {}
// FUNCTION: SpinTires.exe 0x00612b90 _empty_612b90
extern "C" void __cdecl empty_612b90() {}
// FUNCTION: SpinTires.exe 0x00617af0 _empty_617af0
extern "C" void __cdecl empty_617af0() {}
// FUNCTION: SpinTires.exe 0x00617d10 _empty_617d10
extern "C" void __cdecl empty_617d10() {}
// FUNCTION: SpinTires.exe 0x00617f30 _empty_617f30
extern "C" void __cdecl empty_617f30() {}
// FUNCTION: SpinTires.exe 0x00618150 _empty_618150
extern "C" void __cdecl empty_618150() {}
// FUNCTION: SpinTires.exe 0x006182f0 _empty_6182f0
extern "C" void __cdecl empty_6182f0() {}

// Integer zero: `xor eax, eax; ret`.
// FUNCTION: SpinTires.exe 0x0060fa40 _zero_60fa40
extern "C" int __cdecl zero_60fa40() { return 0; }
// FUNCTION: SpinTires.exe 0x006125c0 _zero_6125c0
extern "C" int __cdecl zero_6125c0() { return 0; }
// FUNCTION: SpinTires.exe 0x006127e0 _zero_6127e0
extern "C" int __cdecl zero_6127e0() { return 0; }
// FUNCTION: SpinTires.exe 0x00612a00 _zero_612a00
extern "C" int __cdecl zero_612a00() { return 0; }
// FUNCTION: SpinTires.exe 0x00617d00 _zero_617d00
extern "C" int __cdecl zero_617d00() { return 0; }
// FUNCTION: SpinTires.exe 0x00617f20 _zero_617f20
extern "C" int __cdecl zero_617f20() { return 0; }
// FUNCTION: SpinTires.exe 0x00618140 _zero_618140
extern "C" int __cdecl zero_618140() { return 0; }

// Boolean false: `xor al, al; ret`.
// FUNCTION: SpinTires.exe 0x006112b0 _false_6112b0
extern "C" bool __cdecl false_6112b0() { return false; }
// FUNCTION: SpinTires.exe 0x006112c0 _false_6112c0
extern "C" bool __cdecl false_6112c0() { return false; }
// FUNCTION: SpinTires.exe 0x006112d0 _false_6112d0
extern "C" bool __cdecl false_6112d0() { return false; }
// FUNCTION: SpinTires.exe 0x006112f0 _false_6112f0
extern "C" bool __cdecl false_6112f0() { return false; }

// Second cdecl argument: `mov eax, [esp+8]; ret`.
// FUNCTION: SpinTires.exe 0x0060fab0 _arg2_60fab0
extern "C" int __cdecl arg2_60fab0(int first, int second) { return second; }
// FUNCTION: SpinTires.exe 0x0060fb10 _arg2_60fb10
extern "C" int __cdecl arg2_60fb10(int first, int second) { return second; }
// FUNCTION: SpinTires.exe 0x00611930 _arg2_611930
extern "C" int __cdecl arg2_611930(int first, int second) { return second; }
// FUNCTION: SpinTires.exe 0x00611940 _arg2_611940
extern "C" int __cdecl arg2_611940(int first, int second) { return second; }
// FUNCTION: SpinTires.exe 0x00612260 _arg2_612260
extern "C" int __cdecl arg2_612260(int first, int second) { return second; }
// FUNCTION: SpinTires.exe 0x00612a60 _arg2_612a60
extern "C" int __cdecl arg2_612a60(int first, int second) { return second; }
// FUNCTION: SpinTires.exe 0x00612a70 _arg2_612a70
extern "C" int __cdecl arg2_612a70(int first, int second) { return second; }
// FUNCTION: SpinTires.exe 0x00612b20 _arg2_612b20
extern "C" int __cdecl arg2_612b20(int first, int second) { return second; }
// FUNCTION: SpinTires.exe 0x00612b30 _arg2_612b30
extern "C" int __cdecl arg2_612b30(int first, int second) { return second; }
// FUNCTION: SpinTires.exe 0x00612b70 _arg2_612b70
extern "C" int __cdecl arg2_612b70(int first, int second) { return second; }
// FUNCTION: SpinTires.exe 0x00612b80 _arg2_612b80
extern "C" int __cdecl arg2_612b80(int first, int second) { return second; }

// Boolean true, stdcall with two stack words: `mov al, 1; ret 8`.
// FUNCTION: SpinTires.exe 0x0060fb30 _true_std_60fb30@8
extern "C" bool __stdcall true_std_60fb30(int a, int b) { return true; }

// Empty stdcall bodies with stack words: `ret N`.
// FUNCTION: SpinTires.exe 0x00611c90 _empty_std_611c90@8
extern "C" void __stdcall empty_std_611c90(int a0, int a1) {}
// FUNCTION: SpinTires.exe 0x00611c70 _empty_std_611c70@12
extern "C" void __stdcall empty_std_611c70(int a0, int a1, int a2) {}
// FUNCTION: SpinTires.exe 0x00611c80 _empty_std_611c80@16
extern "C" void __stdcall empty_std_611c80(int a0, int a1, int a2, int a3) {}

// Returns this: `mov eax, ecx; ret`.
struct SelfLeaf {
    SelfLeaf* Self_60fe90();
    SelfLeaf* Self_60ff90();
    SelfLeaf* Self_6101c0();
    SelfLeaf* Self_6101d0();
    SelfLeaf* Self_610230();
    SelfLeaf* Self_610240();
    SelfLeaf* Self_610400();
    SelfLeaf* Self_6104c0();
    SelfLeaf* Self_6104e0();
    SelfLeaf* Self_610b50();
    SelfLeaf* Self_610bc0();
    SelfLeaf* Self_611320();
    SelfLeaf* Self_6118d0();
    SelfLeaf* Self_612a50();
    SelfLeaf* Self_612a80();
    SelfLeaf* Self_612cf0();
    SelfLeaf* Self_612d20();
    SelfLeaf* Self_614a70();
    SelfLeaf* Self_6151d0();
    SelfLeaf* Self_616700();
    SelfLeaf* Self_6172d0();
    SelfLeaf* Self_618390();
};
// FUNCTION: SpinTires.exe 0x0060fe90 ?Self_60fe90@SelfLeaf@exe_q@@QAEPAU12@XZ
SelfLeaf* SelfLeaf::Self_60fe90() { return this; }
// FUNCTION: SpinTires.exe 0x0060ff90 ?Self_60ff90@SelfLeaf@exe_q@@QAEPAU12@XZ
SelfLeaf* SelfLeaf::Self_60ff90() { return this; }
// FUNCTION: SpinTires.exe 0x006101c0 ?Self_6101c0@SelfLeaf@exe_q@@QAEPAU12@XZ
SelfLeaf* SelfLeaf::Self_6101c0() { return this; }
// FUNCTION: SpinTires.exe 0x006101d0 ?Self_6101d0@SelfLeaf@exe_q@@QAEPAU12@XZ
SelfLeaf* SelfLeaf::Self_6101d0() { return this; }
// FUNCTION: SpinTires.exe 0x00610230 ?Self_610230@SelfLeaf@exe_q@@QAEPAU12@XZ
SelfLeaf* SelfLeaf::Self_610230() { return this; }
// FUNCTION: SpinTires.exe 0x00610240 ?Self_610240@SelfLeaf@exe_q@@QAEPAU12@XZ
SelfLeaf* SelfLeaf::Self_610240() { return this; }
// FUNCTION: SpinTires.exe 0x00610400 ?Self_610400@SelfLeaf@exe_q@@QAEPAU12@XZ
SelfLeaf* SelfLeaf::Self_610400() { return this; }
// FUNCTION: SpinTires.exe 0x006104c0 ?Self_6104c0@SelfLeaf@exe_q@@QAEPAU12@XZ
SelfLeaf* SelfLeaf::Self_6104c0() { return this; }
// FUNCTION: SpinTires.exe 0x006104e0 ?Self_6104e0@SelfLeaf@exe_q@@QAEPAU12@XZ
SelfLeaf* SelfLeaf::Self_6104e0() { return this; }
// FUNCTION: SpinTires.exe 0x00610b50 ?Self_610b50@SelfLeaf@exe_q@@QAEPAU12@XZ
SelfLeaf* SelfLeaf::Self_610b50() { return this; }
// FUNCTION: SpinTires.exe 0x00610bc0 ?Self_610bc0@SelfLeaf@exe_q@@QAEPAU12@XZ
SelfLeaf* SelfLeaf::Self_610bc0() { return this; }
// FUNCTION: SpinTires.exe 0x00611320 ?Self_611320@SelfLeaf@exe_q@@QAEPAU12@XZ
SelfLeaf* SelfLeaf::Self_611320() { return this; }
// FUNCTION: SpinTires.exe 0x006118d0 ?Self_6118d0@SelfLeaf@exe_q@@QAEPAU12@XZ
SelfLeaf* SelfLeaf::Self_6118d0() { return this; }
// FUNCTION: SpinTires.exe 0x00612a50 ?Self_612a50@SelfLeaf@exe_q@@QAEPAU12@XZ
SelfLeaf* SelfLeaf::Self_612a50() { return this; }
// FUNCTION: SpinTires.exe 0x00612a80 ?Self_612a80@SelfLeaf@exe_q@@QAEPAU12@XZ
SelfLeaf* SelfLeaf::Self_612a80() { return this; }
// FUNCTION: SpinTires.exe 0x00612cf0 ?Self_612cf0@SelfLeaf@exe_q@@QAEPAU12@XZ
SelfLeaf* SelfLeaf::Self_612cf0() { return this; }
// FUNCTION: SpinTires.exe 0x00612d20 ?Self_612d20@SelfLeaf@exe_q@@QAEPAU12@XZ
SelfLeaf* SelfLeaf::Self_612d20() { return this; }
// FUNCTION: SpinTires.exe 0x00614a70 ?Self_614a70@SelfLeaf@exe_q@@QAEPAU12@XZ
SelfLeaf* SelfLeaf::Self_614a70() { return this; }
// FUNCTION: SpinTires.exe 0x006151d0 ?Self_6151d0@SelfLeaf@exe_q@@QAEPAU12@XZ
SelfLeaf* SelfLeaf::Self_6151d0() { return this; }
// FUNCTION: SpinTires.exe 0x00616700 ?Self_616700@SelfLeaf@exe_q@@QAEPAU12@XZ
SelfLeaf* SelfLeaf::Self_616700() { return this; }
// FUNCTION: SpinTires.exe 0x006172d0 ?Self_6172d0@SelfLeaf@exe_q@@QAEPAU12@XZ
SelfLeaf* SelfLeaf::Self_6172d0() { return this; }
// FUNCTION: SpinTires.exe 0x00618390 ?Self_618390@SelfLeaf@exe_q@@QAEPAU12@XZ
SelfLeaf* SelfLeaf::Self_618390() { return this; }

// Returns this, thiscall with one stack word: `mov eax, ecx; ret 4`.
struct SelfLeafArg {
    SelfLeafArg* Self_610bb0(int unused);
    SelfLeafArg* Self_610bd0(int unused);
    SelfLeafArg* Self_6112e0(int unused);
    SelfLeafArg* Self_6166f0(int unused);
    SelfLeafArg* Self_617270(int unused);
};
// FUNCTION: SpinTires.exe 0x00610bb0 ?Self_610bb0@SelfLeafArg@exe_q@@QAEPAU12@H@Z
SelfLeafArg* SelfLeafArg::Self_610bb0(int unused) { return this; }
// FUNCTION: SpinTires.exe 0x00610bd0 ?Self_610bd0@SelfLeafArg@exe_q@@QAEPAU12@H@Z
SelfLeafArg* SelfLeafArg::Self_610bd0(int unused) { return this; }
// FUNCTION: SpinTires.exe 0x006112e0 ?Self_6112e0@SelfLeafArg@exe_q@@QAEPAU12@H@Z
SelfLeafArg* SelfLeafArg::Self_6112e0(int unused) { return this; }
// FUNCTION: SpinTires.exe 0x006166f0 ?Self_6166f0@SelfLeafArg@exe_q@@QAEPAU12@H@Z
SelfLeafArg* SelfLeafArg::Self_6166f0(int unused) { return this; }
// FUNCTION: SpinTires.exe 0x00617270 ?Self_617270@SelfLeafArg@exe_q@@QAEPAU12@H@Z
SelfLeafArg* SelfLeafArg::Self_617270(int unused) { return this; }

// Word getter at +0x00: `mov eax, [ecx]; ret`.
struct Word0 {
    s32 m_x;  // +0x00
    s32 Get_610270() const;
    s32 Get_610320() const;
    s32 Get_610360() const;
    s32 Get_6105d0() const;
    s32 Get_610a70() const;
    s32 Get_611900() const;
    s32 Get_613c80() const;
};
DECOMP_OFFSET_ASSERT(Word0, m_x, 0x0);
// FUNCTION: SpinTires.exe 0x00610270 ?Get_610270@Word0@exe_q@@QBEHXZ
s32 Word0::Get_610270() const { return m_x; }
// FUNCTION: SpinTires.exe 0x00610320 ?Get_610320@Word0@exe_q@@QBEHXZ
s32 Word0::Get_610320() const { return m_x; }
// FUNCTION: SpinTires.exe 0x00610360 ?Get_610360@Word0@exe_q@@QBEHXZ
s32 Word0::Get_610360() const { return m_x; }
// FUNCTION: SpinTires.exe 0x006105d0 ?Get_6105d0@Word0@exe_q@@QBEHXZ
s32 Word0::Get_6105d0() const { return m_x; }
// FUNCTION: SpinTires.exe 0x00610a70 ?Get_610a70@Word0@exe_q@@QBEHXZ
s32 Word0::Get_610a70() const { return m_x; }
// FUNCTION: SpinTires.exe 0x00611900 ?Get_611900@Word0@exe_q@@QBEHXZ
s32 Word0::Get_611900() const { return m_x; }
// FUNCTION: SpinTires.exe 0x00613c80 ?Get_613c80@Word0@exe_q@@QBEHXZ
s32 Word0::Get_613c80() const { return m_x; }

// Word getter at +0x04: `mov eax, [ecx+4]; ret`.
struct Word4 {
    u8 m_pad00[0x4];
    s32 m_x;  // +0x04
    s32 Get_60fa50() const;
    s32 Get_6102d0() const;
    s32 Get_6102f0() const;
    s32 Get_610310() const;
    s32 Get_6105c0() const;
    s32 Get_610620() const;
    s32 Get_6106b0() const;
    s32 Get_610750() const;
    s32 Get_6107b0() const;
    s32 Get_6107d0() const;
    s32 Get_610890() const;
    s32 Get_610960() const;
    s32 Get_6109c0() const;
    s32 Get_610a10() const;
    s32 Get_610a60() const;
    s32 Get_610b10() const;
    s32 Get_610c10() const;
    s32 Get_610e00() const;
    s32 Get_610fc0() const;
    s32 Get_610fe0() const;
    s32 Get_611050() const;
    s32 Get_611070() const;
    s32 Get_6115a0() const;
    s32 Get_611d80() const;
    s32 Get_612b40() const;
    s32 Get_617860() const;
};
DECOMP_OFFSET_ASSERT(Word4, m_x, 0x4);
// FUNCTION: SpinTires.exe 0x0060fa50 ?Get_60fa50@Word4@exe_q@@QBEHXZ
s32 Word4::Get_60fa50() const { return m_x; }
// FUNCTION: SpinTires.exe 0x006102d0 ?Get_6102d0@Word4@exe_q@@QBEHXZ
s32 Word4::Get_6102d0() const { return m_x; }
// FUNCTION: SpinTires.exe 0x006102f0 ?Get_6102f0@Word4@exe_q@@QBEHXZ
s32 Word4::Get_6102f0() const { return m_x; }
// FUNCTION: SpinTires.exe 0x00610310 ?Get_610310@Word4@exe_q@@QBEHXZ
s32 Word4::Get_610310() const { return m_x; }
// FUNCTION: SpinTires.exe 0x006105c0 ?Get_6105c0@Word4@exe_q@@QBEHXZ
s32 Word4::Get_6105c0() const { return m_x; }
// FUNCTION: SpinTires.exe 0x00610620 ?Get_610620@Word4@exe_q@@QBEHXZ
s32 Word4::Get_610620() const { return m_x; }
// FUNCTION: SpinTires.exe 0x006106b0 ?Get_6106b0@Word4@exe_q@@QBEHXZ
s32 Word4::Get_6106b0() const { return m_x; }
// FUNCTION: SpinTires.exe 0x00610750 ?Get_610750@Word4@exe_q@@QBEHXZ
s32 Word4::Get_610750() const { return m_x; }
// FUNCTION: SpinTires.exe 0x006107b0 ?Get_6107b0@Word4@exe_q@@QBEHXZ
s32 Word4::Get_6107b0() const { return m_x; }
// FUNCTION: SpinTires.exe 0x006107d0 ?Get_6107d0@Word4@exe_q@@QBEHXZ
s32 Word4::Get_6107d0() const { return m_x; }
// FUNCTION: SpinTires.exe 0x00610890 ?Get_610890@Word4@exe_q@@QBEHXZ
s32 Word4::Get_610890() const { return m_x; }
// FUNCTION: SpinTires.exe 0x00610960 ?Get_610960@Word4@exe_q@@QBEHXZ
s32 Word4::Get_610960() const { return m_x; }
// FUNCTION: SpinTires.exe 0x006109c0 ?Get_6109c0@Word4@exe_q@@QBEHXZ
s32 Word4::Get_6109c0() const { return m_x; }
// FUNCTION: SpinTires.exe 0x00610a10 ?Get_610a10@Word4@exe_q@@QBEHXZ
s32 Word4::Get_610a10() const { return m_x; }
// FUNCTION: SpinTires.exe 0x00610a60 ?Get_610a60@Word4@exe_q@@QBEHXZ
s32 Word4::Get_610a60() const { return m_x; }
// FUNCTION: SpinTires.exe 0x00610b10 ?Get_610b10@Word4@exe_q@@QBEHXZ
s32 Word4::Get_610b10() const { return m_x; }
// FUNCTION: SpinTires.exe 0x00610c10 ?Get_610c10@Word4@exe_q@@QBEHXZ
s32 Word4::Get_610c10() const { return m_x; }
// FUNCTION: SpinTires.exe 0x00610e00 ?Get_610e00@Word4@exe_q@@QBEHXZ
s32 Word4::Get_610e00() const { return m_x; }
// FUNCTION: SpinTires.exe 0x00610fc0 ?Get_610fc0@Word4@exe_q@@QBEHXZ
s32 Word4::Get_610fc0() const { return m_x; }
// FUNCTION: SpinTires.exe 0x00610fe0 ?Get_610fe0@Word4@exe_q@@QBEHXZ
s32 Word4::Get_610fe0() const { return m_x; }
// FUNCTION: SpinTires.exe 0x00611050 ?Get_611050@Word4@exe_q@@QBEHXZ
s32 Word4::Get_611050() const { return m_x; }
// FUNCTION: SpinTires.exe 0x00611070 ?Get_611070@Word4@exe_q@@QBEHXZ
s32 Word4::Get_611070() const { return m_x; }
// FUNCTION: SpinTires.exe 0x006115a0 ?Get_6115a0@Word4@exe_q@@QBEHXZ
s32 Word4::Get_6115a0() const { return m_x; }
// FUNCTION: SpinTires.exe 0x00611d80 ?Get_611d80@Word4@exe_q@@QBEHXZ
s32 Word4::Get_611d80() const { return m_x; }
// FUNCTION: SpinTires.exe 0x00612b40 ?Get_612b40@Word4@exe_q@@QBEHXZ
s32 Word4::Get_612b40() const { return m_x; }
// FUNCTION: SpinTires.exe 0x00617860 ?Get_617860@Word4@exe_q@@QBEHXZ
s32 Word4::Get_617860() const { return m_x; }

// Word getter at +0x08: `mov eax, [ecx+8]; ret`.
struct Word8 {
    u8 m_pad00[0x8];
    s32 m_x;  // +0x08
    s32 Get_6102e0() const;
    s32 Get_610300() const;
    s32 Get_610b20() const;
    s32 Get_611330() const;
};
DECOMP_OFFSET_ASSERT(Word8, m_x, 0x8);
// FUNCTION: SpinTires.exe 0x006102e0 ?Get_6102e0@Word8@exe_q@@QBEHXZ
s32 Word8::Get_6102e0() const { return m_x; }
// FUNCTION: SpinTires.exe 0x00610300 ?Get_610300@Word8@exe_q@@QBEHXZ
s32 Word8::Get_610300() const { return m_x; }
// FUNCTION: SpinTires.exe 0x00610b20 ?Get_610b20@Word8@exe_q@@QBEHXZ
s32 Word8::Get_610b20() const { return m_x; }
// FUNCTION: SpinTires.exe 0x00611330 ?Get_611330@Word8@exe_q@@QBEHXZ
s32 Word8::Get_611330() const { return m_x; }

// Halfword getter at +0x0C: `movzx eax, word ptr [ecx+0xc]; ret`.
struct Half0c {
    u8 m_pad00[0xc];
    u16 m_x;  // +0x0c
    u32 Get_6139e0() const;
};
DECOMP_OFFSET_ASSERT(Half0c, m_x, 0xc);
// FUNCTION: SpinTires.exe 0x006139e0 ?Get_6139e0@Half0c@exe_q@@QBEIXZ
u32 Half0c::Get_6139e0() const { return m_x; }

// Word getter at +0x24, one stack word: `mov eax, [ecx+0x24]; ret 4`.
struct Word24Arg {
    u8 m_pad00[0x24];
    s32 m_x;  // +0x24
    s32 Get_612a90(int unused) const;
};
DECOMP_OFFSET_ASSERT(Word24Arg, m_x, 0x24);
// FUNCTION: SpinTires.exe 0x00612a90 ?Get_612a90@Word24Arg@exe_q@@QBEHH@Z
s32 Word24Arg::Get_612a90(int unused) const { return m_x; }

// Member address at +0x04: `lea eax, [ecx+4]; ret`.
struct Addr4 {
    u8 m_pad00[0x4];
    s32 m_x;  // +0x04
    s32* Get_610af0();
    s32* Get_610b00();
    s32* Get_6118e0();
    s32* Get_6118f0();
};
DECOMP_OFFSET_ASSERT(Addr4, m_x, 0x4);
// FUNCTION: SpinTires.exe 0x00610af0 ?Get_610af0@Addr4@exe_q@@QAEPAHXZ
s32* Addr4::Get_610af0() { return &m_x; }
// FUNCTION: SpinTires.exe 0x00610b00 ?Get_610b00@Addr4@exe_q@@QAEPAHXZ
s32* Addr4::Get_610b00() { return &m_x; }
// FUNCTION: SpinTires.exe 0x006118e0 ?Get_6118e0@Addr4@exe_q@@QAEPAHXZ
s32* Addr4::Get_6118e0() { return &m_x; }
// FUNCTION: SpinTires.exe 0x006118f0 ?Get_6118f0@Addr4@exe_q@@QAEPAHXZ
s32* Addr4::Get_6118f0() { return &m_x; }

// Member address at +0x28: `lea eax, [ecx+0x28]; ret`.
struct Addr28 {
    u8 m_pad00[0x28];
    s32 m_x;  // +0x28
    s32* Get_6106c0();
    s32* Get_6107c0();
};
DECOMP_OFFSET_ASSERT(Addr28, m_x, 0x28);
// FUNCTION: SpinTires.exe 0x006106c0 ?Get_6106c0@Addr28@exe_q@@QAEPAHXZ
s32* Addr28::Get_6106c0() { return &m_x; }
// FUNCTION: SpinTires.exe 0x006107c0 ?Get_6107c0@Addr28@exe_q@@QAEPAHXZ
s32* Addr28::Get_6107c0() { return &m_x; }

// Sum of the words at +0x00 and +0x04: `mov eax, [ecx+4]; add eax, [ecx]; ret`.
struct Sum04 {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    s32 Sum_610280() const;
    s32 Sum_610b30() const;
};
DECOMP_OFFSET_ASSERT(Sum04, m_a, 0x00);
DECOMP_OFFSET_ASSERT(Sum04, m_b, 0x04);
// FUNCTION: SpinTires.exe 0x00610280 ?Sum_610280@Sum04@exe_q@@QBEHXZ
s32 Sum04::Sum_610280() const { return m_b + m_a; }
// FUNCTION: SpinTires.exe 0x00610b30 ?Sum_610b30@Sum04@exe_q@@QBEHXZ
s32 Sum04::Sum_610b30() const { return m_b + m_a; }

extern "C" int g_ExeQ_BECE58;  // SpinTires.exe 0x00BECE58

// Vtable installers: `mov dword ptr [ecx], <table>; ret` (7 bytes, no ctor
// prologue, so these are ordinary methods rather than constructors).
struct VtStore {
    void* m_vt;  // +0x00
    void Init_60fb60();
    void Init_60fc40();
    void Init_60fc50();
    void Init_60fb70();
    void Init_610120();
    void Init_60fe60();
    void Init_6166a0();
    void Init_610ae0();
    void Init_613b10();
    void Init_613b70();
};
DECOMP_OFFSET_ASSERT(VtStore, m_vt, 0x00);
// FUNCTION: SpinTires.exe 0x0060fb60 ?Init_60fb60@VtStore@exe_q@@QAEXXZ
// RELOC: 0x2 DIR32 _g_ExeQ_BF4C30
void VtStore::Init_60fb60() { m_vt = &g_ExeQ_BF4C30; }
// FUNCTION: SpinTires.exe 0x0060fc40 ?Init_60fc40@VtStore@exe_q@@QAEXXZ
// RELOC: 0x2 DIR32 _g_ExeQ_BF4C30
void VtStore::Init_60fc40() { m_vt = &g_ExeQ_BF4C30; }
// FUNCTION: SpinTires.exe 0x0060fc50 ?Init_60fc50@VtStore@exe_q@@QAEXXZ
// RELOC: 0x2 DIR32 _g_ExeQ_BF4C30
void VtStore::Init_60fc50() { m_vt = &g_ExeQ_BF4C30; }
// FUNCTION: SpinTires.exe 0x0060fb70 ?Init_60fb70@VtStore@exe_q@@QAEXXZ
// RELOC: 0x2 DIR32 _g_ExeQ_BF4C44
void VtStore::Init_60fb70() { m_vt = &g_ExeQ_BF4C44; }
// FUNCTION: SpinTires.exe 0x00610120 ?Init_610120@VtStore@exe_q@@QAEXXZ
// RELOC: 0x2 DIR32 _g_ExeQ_BF4C44
void VtStore::Init_610120() { m_vt = &g_ExeQ_BF4C44; }
// FUNCTION: SpinTires.exe 0x0060fe60 ?Init_60fe60@VtStore@exe_q@@QAEXXZ
// RELOC: 0x2 DIR32 _g_ExeQ_BF4C54
void VtStore::Init_60fe60() { m_vt = &g_ExeQ_BF4C54; }
// FUNCTION: SpinTires.exe 0x006166a0 ?Init_6166a0@VtStore@exe_q@@QAEXXZ
// RELOC: 0x2 DIR32 _g_ExeQ_BF4C54
void VtStore::Init_6166a0() { m_vt = &g_ExeQ_BF4C54; }
// FUNCTION: SpinTires.exe 0x00610ae0 ?Init_610ae0@VtStore@exe_q@@QAEXXZ
// RELOC: 0x2 DIR32 _g_ExeQ_BECE58
void VtStore::Init_610ae0() { m_vt = &g_ExeQ_BECE58; }
// FUNCTION: SpinTires.exe 0x00613b10 ?Init_613b10@VtStore@exe_q@@QAEXXZ
// RELOC: 0x2 DIR32 _g_ExeQ_BF4D1C
void VtStore::Init_613b10() { m_vt = &g_ExeQ_BF4D1C; }
// FUNCTION: SpinTires.exe 0x00613b70 ?Init_613b70@VtStore@exe_q@@QAEXXZ
// RELOC: 0x2 DIR32 _g_ExeQ_BF4D1C
void VtStore::Init_613b70() { m_vt = &g_ExeQ_BF4D1C; }



// ---------------------------------------------------------------------------
// Tail-jump thunks.
// ---------------------------------------------------------------------------

extern "C" void FUN_005bf130();
extern "C" void FUN_0080d190();

// FUNCTION: SpinTires.exe 0x00610330 _FUN_00610330
extern "C" void __cdecl FUN_00610330() { FUN_005bf130(); }

// FUNCTION: SpinTires.exe 0x00610340 _FUN_00610340
extern "C" void __cdecl FUN_00610340() { FUN_005bf130(); }

// FUNCTION: SpinTires.exe 0x0060fa30 _FUN_0060fa30
extern "C" void __cdecl FUN_0060fa30() { FUN_0080d190(); }

// ---------------------------------------------------------------------------
// Coverage wave 2: pointer swaps, intrusive-list walks and index scalers.
// ---------------------------------------------------------------------------

// Swap two words through pointers (cdecl: the target ends with a plain ret).
// FUNCTION: SpinTires.exe 0x00610830 _swap_610830
extern "C" void __cdecl swap_610830(s32* a, s32* b) {
    s32 t = *a;
    *a = *b;
    *b = t;
}
// FUNCTION: SpinTires.exe 0x00610900 _swap_610900
extern "C" void __cdecl swap_610900(s32* a, s32* b) {
    s32 t = *a;
    *a = *b;
    *b = t;
}
// FUNCTION: SpinTires.exe 0x00610a80 _swap_610a80
extern "C" void __cdecl swap_610a80(s32* a, s32* b) {
    s32 t = *a;
    *a = *b;
    *b = t;
}
// FUNCTION: SpinTires.exe 0x00610e60 _swap_610e60
extern "C" void __cdecl swap_610e60(s32* a, s32* b) {
    s32 t = *a;
    *a = *b;
    *b = t;
}

// Store one word in every node of an intrusive list (node word at +0x30).
struct OwnerSet30 {
    u8 m_pad00[0x1C];  // +0x00..+0x1B
    NodeX* m_list;     // +0x1C
    void SetValue(s32 v);
};
// Residue: target ends with `ret` (caller-clean) while the source is a thiscall
// member with one stack argument (`ret 4`): LTCG-rewritten convention, blocked.
// FUNCTION: SpinTires.exe 0x00600480 ?SetValue@OwnerSet30@exe_q@@QAEXH@Z
void OwnerSet30::SetValue(s32 v) {
    for (NodeX* n = m_list; n != 0; n = n->m_next) {
        n->m_value = v;
    }
}

// Store one word in every node of an intrusive list (node word at +0x54).
struct Node54 {
    Node54* m_next;     // +0x00
    u8 m_pad04[0x50];   // +0x04..+0x53
    s32 m_value;        // +0x54
};
struct OwnerSet54 {
    u8 m_pad00[0x0C];  // +0x00..+0x0B
    Node54* m_list;    // +0x0C
    void SetValue(s32 v);
};
// Residue: same caller-clean `ret` wall as 0x00600480 (LTCG-ABI), blocked.
// FUNCTION: SpinTires.exe 0x006004c0 ?SetValue@OwnerSet54@exe_q@@QAEXH@Z
void OwnerSet54::SetValue(s32 v) {
    for (Node54* n = m_list; n != 0; n = n->m_next) {
        n->m_value = v;
    }
}



// ---------------------------------------------------------------------------
// TLS-backed pool dispatch: TlsGetValue(g_TlsIndex)->pool at +0x2C, then a
// virtual slot called with the forwarded argument.
// ---------------------------------------------------------------------------

extern "C" unsigned long g_ExeQ_CBA834;  // SpinTires.exe 0x00CBA834 (TLS index)
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct Pool2 {
    virtual void Slot0();
    virtual void Slot1(void* p);
    virtual void Slot2(void* p, int size);
};
struct TlsBlock2 {
    u8 m_pad00[0x2C];  // +0x00..+0x2B
    Pool2* m_pool;     // +0x2C
};
// FUNCTION: SpinTires.exe 0x00613730 _FUN_00613730
// RELOC: 0x1 DIR32 _g_ExeQ_CBA834
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00613730(void* p) {
    TlsBlock2* block = (TlsBlock2*)TlsGetValue(g_ExeQ_CBA834);
    Pool2* pool = block->m_pool;
    pool->Slot1(p);
}

// FUNCTION: SpinTires.exe 0x00613840 _FUN_00613840
// RELOC: 0x1 DIR32 _g_ExeQ_CBA834
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00613840(void* p) {
    TlsBlock2* block = (TlsBlock2*)TlsGetValue(g_ExeQ_CBA834);
    Pool2* pool = block->m_pool;
    pool->Slot1(p);
}

// FUNCTION: SpinTires.exe 0x00614f00 _FUN_00614f00
// RELOC: 0x1 DIR32 _g_ExeQ_CBA834
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00614f00(void* p) {
    TlsBlock2* block = (TlsBlock2*)TlsGetValue(g_ExeQ_CBA834);
    Pool2* pool = block->m_pool;
    pool->Slot1(p);
}

// FUNCTION: SpinTires.exe 0x00615070 _FUN_00615070
// RELOC: 0x1 DIR32 _g_ExeQ_CBA834
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00615070(void* p) {
    TlsBlock2* block = (TlsBlock2*)TlsGetValue(g_ExeQ_CBA834);
    Pool2* pool = block->m_pool;
    pool->Slot1(p);
}

// FUNCTION: SpinTires.exe 0x00612e20 _FUN_00612e20
// RELOC: 0xa DIR32 _g_ExeQ_CBA834
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00612e20(void* p) {
    if (p) {
        TlsBlock2* block = (TlsBlock2*)TlsGetValue(g_ExeQ_CBA834);
        Pool2* pool = block->m_pool;
        pool->Slot2(p, 8);
    }
}

// FUNCTION: SpinTires.exe 0x00612ea0 _FUN_00612ea0
// RELOC: 0xa DIR32 _g_ExeQ_CBA834
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00612ea0(void* p) {
    if (p) {
        TlsBlock2* block = (TlsBlock2*)TlsGetValue(g_ExeQ_CBA834);
        Pool2* pool = block->m_pool;
        pool->Slot2(p, 12);
    }
}

// FUNCTION: SpinTires.exe 0x00613750 _FUN_00613750
// RELOC: 0xa DIR32 _g_ExeQ_CBA834
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00613750(void* p) {
    if (p) {
        TlsBlock2* block = (TlsBlock2*)TlsGetValue(g_ExeQ_CBA834);
        Pool2* pool = block->m_pool;
        pool->Slot2(p, 12);
    }
}

// FUNCTION: SpinTires.exe 0x00613860 _FUN_00613860
// RELOC: 0xa DIR32 _g_ExeQ_CBA834
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00613860(void* p) {
    if (p) {
        TlsBlock2* block = (TlsBlock2*)TlsGetValue(g_ExeQ_CBA834);
        Pool2* pool = block->m_pool;
        pool->Slot2(p, 28);
    }
}

// FUNCTION: SpinTires.exe 0x00613cb0 _FUN_00613cb0
// RELOC: 0xa DIR32 _g_ExeQ_CBA834
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00613cb0(void* p) {
    if (p) {
        TlsBlock2* block = (TlsBlock2*)TlsGetValue(g_ExeQ_CBA834);
        Pool2* pool = block->m_pool;
        pool->Slot2(p, 4);
    }
}

// FUNCTION: SpinTires.exe 0x00614f20 _FUN_00614f20
// RELOC: 0xa DIR32 _g_ExeQ_CBA834
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00614f20(void* p) {
    if (p) {
        TlsBlock2* block = (TlsBlock2*)TlsGetValue(g_ExeQ_CBA834);
        Pool2* pool = block->m_pool;
        pool->Slot2(p, 12);
    }
}

// FUNCTION: SpinTires.exe 0x00615090 _FUN_00615090
// RELOC: 0xa DIR32 _g_ExeQ_CBA834
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00615090(void* p) {
    if (p) {
        TlsBlock2* block = (TlsBlock2*)TlsGetValue(g_ExeQ_CBA834);
        Pool2* pool = block->m_pool;
        pool->Slot2(p, 12);
    }
}

struct DtorTls {
    void* m_vt;  // +0x00
    DtorTls* Destroy_6130f0(u32 flags);
    DtorTls* Destroy_613120(u32 flags);
    DtorTls* Destroy_613ce0(u32 flags);
    DtorTls* Destroy_614a40(u32 flags);
};
struct DtorDel {
    void* m_vt;  // +0x00
    DtorDel* Destroy_614a10(u32 flags);
};

// FUNCTION: SpinTires.exe 0x006130f0 ?Destroy_6130f0@DtorTls@exe_q@@QAEPAU12@I@Z
// RELOC: 0x11 DIR32 _g_ExeQ_CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
// RELOC: 0xa DIR32 _g_ExeQ_BF4C30
DtorTls* DtorTls::Destroy_6130f0(u32 flags) {
    m_vt = &g_ExeQ_BF4C30;
    if (flags & 1) {
        TlsBlock2* block = (TlsBlock2*)TlsGetValue(g_ExeQ_CBA834);
        Pool2* pool = block->m_pool;
        pool->Slot2(this, 8);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00613120 ?Destroy_613120@DtorTls@exe_q@@QAEPAU12@I@Z
// RELOC: 0x11 DIR32 _g_ExeQ_CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
// RELOC: 0xa DIR32 _g_ExeQ_BF4C30
DtorTls* DtorTls::Destroy_613120(u32 flags) {
    m_vt = &g_ExeQ_BF4C30;
    if (flags & 1) {
        TlsBlock2* block = (TlsBlock2*)TlsGetValue(g_ExeQ_CBA834);
        Pool2* pool = block->m_pool;
        pool->Slot2(this, 12);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00613ce0 ?Destroy_613ce0@DtorTls@exe_q@@QAEPAU12@I@Z
// RELOC: 0x11 DIR32 _g_ExeQ_CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
// RELOC: 0xa DIR32 _g_ExeQ_BF4D1C
DtorTls* DtorTls::Destroy_613ce0(u32 flags) {
    m_vt = &g_ExeQ_BF4D1C;
    if (flags & 1) {
        TlsBlock2* block = (TlsBlock2*)TlsGetValue(g_ExeQ_CBA834);
        Pool2* pool = block->m_pool;
        pool->Slot2(this, 4);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00614a40 ?Destroy_614a40@DtorTls@exe_q@@QAEPAU12@I@Z
// RELOC: 0x11 DIR32 _g_ExeQ_CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
// RELOC: 0xa DIR32 _g_ExeQ_BF4D1C
DtorTls* DtorTls::Destroy_614a40(u32 flags) {
    m_vt = &g_ExeQ_BF4D1C;
    if (flags & 1) {
        TlsBlock2* block = (TlsBlock2*)TlsGetValue(g_ExeQ_CBA834);
        Pool2* pool = block->m_pool;
        pool->Slot2(this, 4);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00614a10 ?Destroy_614a10@DtorDel@exe_q@@QAEPAU12@I@Z
// RELOC: 0xa DIR32 _g_ExeQ_BF4C44
// RELOC: 0x12 REL32 ??3@YAXPAX@Z
DtorDel* DtorDel::Destroy_614a10(u32 flags) {
    m_vt = &g_ExeQ_BF4C44;
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}


// ---------------------------------------------------------------------------
// Capacity growth: reserve n elements, doubling the tagged capacity when it is
// smaller, and hand the buffer to the allocator. Element sizes 4 and 0xC.
// ---------------------------------------------------------------------------

extern "C" s32* __cdecl FUN_005973d0(void* dst, void* self, int count, int elemSize);

struct Grow4 {
    s32* m_data;  // +0x00
    s32 m_count;  // +0x04
    u32 m_cap;    // +0x08
    s32* Reserve(s32* dst, int n);
    s32* Reserve_6111c0(s32* dst, int n);
};
struct Grow12 {
    s32* m_data;  // +0x00
    s32 m_count;  // +0x04
    u32 m_cap;    // +0x08
    s32* Reserve_6116c0(s32* dst, int n);
    s32* Reserve_611750(s32* dst, int n);
    s32* Reserve_612c70(s32* dst, int n);
};
// FUNCTION: SpinTires.exe 0x00610f20 ?Reserve@Grow4@exe_q@@QAEPAHPAHH@Z
s32* Grow4::Reserve(s32* dst, int n) {
    u32 cap = m_cap & 0x3fffffff;
    if ((int)cap < n) {
        u32 newCap = cap + cap;
        if (n >= (int)newCap) {
            newCap = n;
        }
        return FUN_005973d0(dst, this, newCap, 4);
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x006111c0 ?Reserve_6111c0@Grow4@exe_q@@QAEPAHPAHH@Z
s32* Grow4::Reserve_6111c0(s32* dst, int n) {
    u32 cap = m_cap & 0x3fffffff;
    if ((int)cap < n) {
        u32 newCap = cap + cap;
        if (n >= (int)newCap) {
            newCap = n;
        }
        return FUN_005973d0(dst, this, newCap, 4);
    }
    return 0;
}
// FUNCTION: SpinTires.exe 0x006116c0 ?Reserve_6116c0@Grow12@exe_q@@QAEPAHPAHH@Z
s32* Grow12::Reserve_6116c0(s32* dst, int n) {
    u32 cap = m_cap & 0x3fffffff;
    if ((int)cap < n) {
        u32 newCap = cap + cap;
        if (n >= (int)newCap) {
            newCap = n;
        }
        return FUN_005973d0(dst, this, newCap, 12);
    }
    return 0;
}
// FUNCTION: SpinTires.exe 0x00611750 ?Reserve_611750@Grow12@exe_q@@QAEPAHPAHH@Z
s32* Grow12::Reserve_611750(s32* dst, int n) {
    u32 cap = m_cap & 0x3fffffff;
    if ((int)cap < n) {
        u32 newCap = cap + cap;
        if (n >= (int)newCap) {
            newCap = n;
        }
        return FUN_005973d0(dst, this, newCap, 12);
    }
    return 0;
}
// FUNCTION: SpinTires.exe 0x00612c70 ?Reserve_612c70@Grow12@exe_q@@QAEPAHPAHH@Z
s32* Grow12::Reserve_612c70(s32* dst, int n) {
    u32 cap = m_cap & 0x3fffffff;
    if ((int)cap < n) {
        u32 newCap = cap + cap;
        if (n >= (int)newCap) {
            newCap = n;
        }
        return FUN_005973d0(dst, this, newCap, 12);
    }
    return 0;
}



// Release a record through the TLS pool: the word at +0x04 is the size.
struct ObjW {
    u8 m_pad00[0x04];  // +0x00..+0x03
    u16 m_w;           // +0x04
};
// FUNCTION: SpinTires.exe 0x00613610 _FUN_00613610
// RELOC: 0x1 DIR32 _g_ExeQ_CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00613610(ObjW* o) {
    TlsBlock2* block = (TlsBlock2*)TlsGetValue(g_ExeQ_CBA834);
    Pool2* pool = block->m_pool;
    pool->Slot2(o, o->m_w);
}

// Forward three words of a record, each advanced by 0x20 bytes, and return the
// first argument.
struct Rec4 {
    u8 m_pad00[0x08];  // +0x00..+0x07
    void* m_08;        // +0x08
    void* m_0c;        // +0x0C
    void* m_10;        // +0x10
};
extern "C" void* __cdecl FUN_005f0dc0(void* a, void* b, void* c, void* d);
// FUNCTION: SpinTires.exe 0x006130c0 _FUN_006130c0
extern "C" void* __cdecl FUN_006130c0(void* first, Rec4* r) {
    FUN_005f0dc0(first, (char*)r->m_08 + 0x20, (char*)r->m_0c + 0x20, (char*)r->m_10 + 0x20);
    return first;
}

// ---------------------------------------------------------------------------
// Release a buffer through the TLS pool with a fixed element size.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00616740 _FUN_00616740
// RELOC: 0xa DIR32 _g_ExeQ_CBA834
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00616740(void* p) {
    if (p) {
        TlsBlock2* block = (TlsBlock2*)TlsGetValue(g_ExeQ_CBA834);
        Pool2* pool = block->m_pool;
        pool->Slot2(p, 8);
    }
}

// FUNCTION: SpinTires.exe 0x006172a0 _FUN_006172a0
// RELOC: 0xa DIR32 _g_ExeQ_CBA834
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_006172a0(void* p) {
    if (p) {
        TlsBlock2* block = (TlsBlock2*)TlsGetValue(g_ExeQ_CBA834);
        Pool2* pool = block->m_pool;
        pool->Slot2(p, 16);
    }
}

// FUNCTION: SpinTires.exe 0x006177e0 _FUN_006177e0
// RELOC: 0xa DIR32 _g_ExeQ_CBA834
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_006177e0(void* p) {
    if (p) {
        TlsBlock2* block = (TlsBlock2*)TlsGetValue(g_ExeQ_CBA834);
        Pool2* pool = block->m_pool;
        pool->Slot2(p, 12);
    }
}

// FUNCTION: SpinTires.exe 0x00617830 _FUN_00617830
// RELOC: 0xa DIR32 _g_ExeQ_CBA834
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00617830(void* p) {
    if (p) {
        TlsBlock2* block = (TlsBlock2*)TlsGetValue(g_ExeQ_CBA834);
        Pool2* pool = block->m_pool;
        pool->Slot2(p, 12);
    }
}

// FUNCTION: SpinTires.exe 0x00618850 _FUN_00618850
// RELOC: 0xa DIR32 _g_ExeQ_CBA834
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00618850(void* p) {
    if (p) {
        TlsBlock2* block = (TlsBlock2*)TlsGetValue(g_ExeQ_CBA834);
        Pool2* pool = block->m_pool;
        pool->Slot2(p, 12);
    }
}

// FUNCTION: SpinTires.exe 0x00618a10 _FUN_00618a10
// RELOC: 0xa DIR32 _g_ExeQ_CBA834
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00618a10(void* p) {
    if (p) {
        TlsBlock2* block = (TlsBlock2*)TlsGetValue(g_ExeQ_CBA834);
        Pool2* pool = block->m_pool;
        pool->Slot2(p, 20);
    }
}


// ---------------------------------------------------------------------------
// Virtual tail-forwarders: scale the second argument, then jump to the
// virtual slot at vtable +0x10. Each site is one VA.
// ---------------------------------------------------------------------------

#define EXEQ_SCALE_FWD_DEF(Name, Scale)                              \
    void Name::Forward(s32 a, s32 b) {                               \
        ((VtFwd*)this)->slot(a, b * Scale);                          \
    }

// FUNCTION: SpinTires.exe 0x00611420 ?Forward@Scale8a@exe_q@@QAEXHH@Z size=21
EXEQ_SCALE_FWD_DEF(Scale8a, 8)
// FUNCTION: SpinTires.exe 0x00611450 ?Forward@Scale4a@exe_q@@QAEXHH@Z size=19
EXEQ_SCALE_FWD_DEF(Scale4a, 4)
// FUNCTION: SpinTires.exe 0x00611470 ?Forward@Scale8b@exe_q@@QAEXHH@Z size=21
EXEQ_SCALE_FWD_DEF(Scale8b, 8)
// FUNCTION: SpinTires.exe 0x006115b0 ?Forward@Scale64a@exe_q@@QAEXHH@Z size=18
EXEQ_SCALE_FWD_DEF(Scale64a, 64)
// FUNCTION: SpinTires.exe 0x006115e0 ?Forward@Scale112a@exe_q@@QAEXHH@Z size=18
EXEQ_SCALE_FWD_DEF(Scale112a, 112)
// FUNCTION: SpinTires.exe 0x00611640 ?Forward@Scale4b@exe_q@@QAEXHH@Z size=19
EXEQ_SCALE_FWD_DEF(Scale4b, 4)
// FUNCTION: SpinTires.exe 0x00611690 ?Forward@Scale4c@exe_q@@QAEXHH@Z size=19
EXEQ_SCALE_FWD_DEF(Scale4c, 4)
// FUNCTION: SpinTires.exe 0x00611700 ?Forward@Scale12a@exe_q@@QAEXHH@Z size=22
EXEQ_SCALE_FWD_DEF(Scale12a, 12)
// FUNCTION: SpinTires.exe 0x00611790 ?Forward@Scale12b@exe_q@@QAEXHH@Z size=22
EXEQ_SCALE_FWD_DEF(Scale12b, 12)
// FUNCTION: SpinTires.exe 0x006117e0 ?Forward@Scale4d@exe_q@@QAEXHH@Z size=19
EXEQ_SCALE_FWD_DEF(Scale4d, 4)
// FUNCTION: SpinTires.exe 0x00611810 ?Forward@Scale32a@exe_q@@QAEXHH@Z size=18
EXEQ_SCALE_FWD_DEF(Scale32a, 32)
// FUNCTION: SpinTires.exe 0x00611850 ?Forward@Scale12c@exe_q@@QAEXHH@Z size=22
EXEQ_SCALE_FWD_DEF(Scale12c, 12)
// FUNCTION: SpinTires.exe 0x00611880 ?Forward@Scale4e@exe_q@@QAEXHH@Z size=19
EXEQ_SCALE_FWD_DEF(Scale4e, 4)
// FUNCTION: SpinTires.exe 0x00611ca0 ?Forward@Scale8c@exe_q@@QAEXHH@Z size=21
EXEQ_SCALE_FWD_DEF(Scale8c, 8)
// FUNCTION: SpinTires.exe 0x00612360 ?Forward@Scale12d@exe_q@@QAEXHH@Z size=22
EXEQ_SCALE_FWD_DEF(Scale12d, 12)
// FUNCTION: SpinTires.exe 0x00612390 ?Forward@Scale8e@exe_q@@QAEXHH@Z size=21
EXEQ_SCALE_FWD_DEF(Scale8e, 8)
// FUNCTION: SpinTires.exe 0x00612aa0 ?Forward@Scale20a@exe_q@@QAEXHH@Z size=22
EXEQ_SCALE_FWD_DEF(Scale20a, 20)
// FUNCTION: SpinTires.exe 0x00612ac0 ?Forward@Scale8f@exe_q@@QAEXHH@Z size=21
EXEQ_SCALE_FWD_DEF(Scale8f, 8)
// FUNCTION: SpinTires.exe 0x00612c30 ?Forward@Scale16a@exe_q@@QAEXHH@Z size=18
EXEQ_SCALE_FWD_DEF(Scale16a, 16)
#undef EXEQ_SCALE_FWD_DEF

// ---------------------------------------------------------------------------
// Coverage wave 3: vector release template family. A tagged vector (data,
// count, cap|0x80000000) hands its buffer to the TLS allocator through vtable
// slot +0x10, then resets to the sentinel empty state. Each instantiation has
// a different compile-time element size.
// ---------------------------------------------------------------------------

struct VecAllocPool {
    virtual void Slot0();
    virtual void Slot1(void* p);
    virtual void Slot2(void* p, int size);
    virtual void Slot3(void* p, int size);
    virtual void Free(void* p, int size);
};

#define EXEQ_VEC_RELEASE_DEF(Cls, ElemSize)                                   \
    struct Cls {                                                              \
        void* m_data;  /* +0x00 */                                            \
        s32 m_count;   /* +0x04 */                                            \
        u32 m_cap;     /* +0x08 */                                            \
        void Release(void* pool);                                             \
    };                                                                        \
    DECOMP_OFFSET_ASSERT(Cls, m_data, 0x00);                                  \
    DECOMP_OFFSET_ASSERT(Cls, m_count, 0x04);                                 \
    DECOMP_OFFSET_ASSERT(Cls, m_cap, 0x08);                                   \
    void Cls::Release(void* pool) {                                           \
        u32 cap = m_cap;                                                      \
        m_count = 0;                                                          \
        if (cap & 0x80000000u) {                                              \
            m_data = 0;                                                       \
            m_cap = 0x80000000u;                                              \
            return;                                                           \
        }                                                                     \
        ((VecAllocPool*)pool)->Free(m_data, (cap & 0x3fffffffu) * (ElemSize)); \
        m_data = 0;                                                           \
        m_cap = 0x80000000u;                                                  \
    }

// FUNCTION: SpinTires.exe 0x006168c0 ?Release@VecRel8a@exe_q@@QAEXPAX@Z size=60
EXEQ_VEC_RELEASE_DEF(VecRel8a, 8)
// FUNCTION: SpinTires.exe 0x00616930 ?Release@VecRel4a@exe_q@@QAEXPAX@Z size=58
EXEQ_VEC_RELEASE_DEF(VecRel4a, 4)
// FUNCTION: SpinTires.exe 0x00616a10 ?Release@VecRel64a@exe_q@@QAEXPAX@Z size=57
EXEQ_VEC_RELEASE_DEF(VecRel64a, 64)
// FUNCTION: SpinTires.exe 0x00616a50 ?Release@VecRel112a@exe_q@@QAEXPAX@Z size=57
EXEQ_VEC_RELEASE_DEF(VecRel112a, 112)
// FUNCTION: SpinTires.exe 0x00616b00 ?Release@VecRel4b@exe_q@@QAEXPAX@Z size=58
EXEQ_VEC_RELEASE_DEF(VecRel4b, 4)
// FUNCTION: SpinTires.exe 0x00616c10 ?Release@VecRel4c@exe_q@@QAEXPAX@Z size=58
EXEQ_VEC_RELEASE_DEF(VecRel4c, 4)
// FUNCTION: SpinTires.exe 0x00617150 ?Release@VecRel32a@exe_q@@QAEXPAX@Z size=57
EXEQ_VEC_RELEASE_DEF(VecRel32a, 32)
// FUNCTION: SpinTires.exe 0x00617230 ?Release@VecRel4d@exe_q@@QAEXPAX@Z size=58
EXEQ_VEC_RELEASE_DEF(VecRel4d, 4)
// FUNCTION: SpinTires.exe 0x00617500 ?Release@VecRel8b@exe_q@@QAEXPAX@Z size=60
EXEQ_VEC_RELEASE_DEF(VecRel8b, 8)
// FUNCTION: SpinTires.exe 0x00617aa0 ?Release@VecRel8c@exe_q@@QAEXPAX@Z size=60
EXEQ_VEC_RELEASE_DEF(VecRel8c, 8)
// FUNCTION: SpinTires.exe 0x00618310 ?Release@VecRel20a@exe_q@@QAEXPAX@Z size=61
EXEQ_VEC_RELEASE_DEF(VecRel20a, 20)
// FUNCTION: SpinTires.exe 0x00618350 ?Release@VecRel8d@exe_q@@QAEXPAX@Z size=60
EXEQ_VEC_RELEASE_DEF(VecRel8d, 8)
// FUNCTION: SpinTires.exe 0x00618a40 ?Release@VecRel16a@exe_q@@QAEXPAX@Z size=57
EXEQ_VEC_RELEASE_DEF(VecRel16a, 16)

#undef EXEQ_VEC_RELEASE_DEF

// Capacity growth: reserve n elements, doubling the tagged capacity when it
// is smaller, and ask the allocator for the new buffer.
#define EXEQ_RESERVE_DEF(Cls, ElemSize)                                      \
    struct Cls {                                                             \
        void* m_data;  /* +0x00 */                                           \
        s32 m_count;   /* +0x04 */                                           \
        u32 m_cap;     /* +0x08 */                                           \
        s32* Reserve(void* dst, int n);                                      \
    };                                                                       \
    DECOMP_OFFSET_ASSERT(Cls, m_data, 0x00);                                 \
    DECOMP_OFFSET_ASSERT(Cls, m_count, 0x04);                                \
    DECOMP_OFFSET_ASSERT(Cls, m_cap, 0x08);                                  \
    s32* Cls::Reserve(void* dst, int n) {                                    \
        u32 cap = m_cap & 0x3fffffff;                                        \
        if ((int)cap < n) {                                                  \
            u32 newCap = cap + cap;                                          \
            if (n >= (int)newCap) {                                          \
                newCap = n;                                                  \
            }                                                                \
            return FUN_005973d0(dst, this, newCap, (ElemSize));              \
        }                                                                    \
        return 0;                                                            \
    }

// FUNCTION: SpinTires.exe 0x00615380 ?Reserve@Res8a@exe_q@@QAEPAHPAXH@Z size=49
EXEQ_RESERVE_DEF(Res8a, 8)
// FUNCTION: SpinTires.exe 0x006169d0 ?Reserve@Res8b@exe_q@@QAEPAHPAXH@Z size=49
EXEQ_RESERVE_DEF(Res8b, 8)
// FUNCTION: SpinTires.exe 0x00616ac0 ?Reserve@Res4a@exe_q@@QAEPAHPAXH@Z size=49
EXEQ_RESERVE_DEF(Res4a, 4)
// FUNCTION: SpinTires.exe 0x00616b40 ?Reserve@Res4b@exe_q@@QAEPAHPAXH@Z size=49
EXEQ_RESERVE_DEF(Res4b, 4)
// FUNCTION: SpinTires.exe 0x006171c0 ?Reserve@Res12a@exe_q@@QAEPAHPAXH@Z size=49
EXEQ_RESERVE_DEF(Res12a, 12)

#undef EXEQ_RESERVE_DEF

struct AllocVt {
    void* s0;
    void* (__thiscall *s1)(void* self, int size);
    void (__thiscall *s2)(void* self, void* p, int size);
};
struct AllocObj {
    AllocVt* m_vt;  // +0x00
};
extern "C" AllocObj g_ExeQ_C9D034;  // SpinTires.exe 0x00C9D034 (allocator object)

// Unlink a node from an intrusive red-black tree, then release its storage
// through the global allocator. Off and Sz are the per-instantiation node
// layout (prev/right at +Off/+Off+4, node size Sz).
#define EXEQ_UNLINK_DEF(Cls, Off, Sz)                                        \
    struct Cls {                                                             \
        void* m_root;          /* +0x00 */                                  \
        u8 m_pad[Off - 4];     /* +0x04.. */                                 \
        Cls* m_left;           /* +Off */                                    \
        Cls* m_right;          /* +Off+4 */                                  \
        u8 m_tail[Sz - Off - 8];                                             \
        void Unlink(Cls* node);                                              \
    };                                                                       \
    DECOMP_OFFSET_ASSERT(Cls, m_root, 0x00);                                 \
    DECOMP_OFFSET_ASSERT(Cls, m_left, Off);                                  \
    DECOMP_OFFSET_ASSERT(Cls, m_right, Off + 4);                             \
    DECOMP_SIZE_ASSERT(Cls, Sz);                                             \
    void Cls::Unlink(Cls* node) {                                            \
        if (node->m_left != 0) {                                             \
            node->m_left->m_right = node->m_right;                           \
        } else {                                                             \
            m_root = node->m_right;                                          \
        }                                                                    \
        Cls* next = node->m_right;                                           \
        if (next != 0) {                                                     \
            next->m_left = node->m_left;                                     \
        }                                                                    \
        g_ExeQ_C9D034.m_vt->s2(&g_ExeQ_C9D034, node, Sz);                    \
    }

// FUNCTION: SpinTires.exe 0x00611360 ?Unlink@UnlinkE10@exe_q@@QAEXPAU12@@Z size=82
// RELOC: 0x41 DIR32 _g_ExeQ_C9D034
// RELOC: 0x49 DIR32 _g_ExeQ_C9D034
EXEQ_UNLINK_DEF(UnlinkE10, 0xe04, 0xe10)
// FUNCTION: SpinTires.exe 0x006113c0 ?Unlink@UnlinkC10@exe_q@@QAEXPAU12@@Z size=82
// RELOC: 0x41 DIR32 _g_ExeQ_C9D034
// RELOC: 0x49 DIR32 _g_ExeQ_C9D034
EXEQ_UNLINK_DEF(UnlinkC10, 0xc04, 0xc10)
// FUNCTION: SpinTires.exe 0x00611a40 ?Unlink@Unlink610a@exe_q@@QAEXPAU12@@Z size=82
// RELOC: 0x41 DIR32 _g_ExeQ_C9D034
// RELOC: 0x49 DIR32 _g_ExeQ_C9D034
EXEQ_UNLINK_DEF(Unlink610a, 0x604, 0x610)
// FUNCTION: SpinTires.exe 0x00611aa0 ?Unlink@Unlink810@exe_q@@QAEXPAU12@@Z size=82
// RELOC: 0x41 DIR32 _g_ExeQ_C9D034
// RELOC: 0x49 DIR32 _g_ExeQ_C9D034
EXEQ_UNLINK_DEF(Unlink810, 0x804, 0x810)
// FUNCTION: SpinTires.exe 0x00611cd0 ?Unlink@Unlink610b@exe_q@@QAEXPAU12@@Z size=82
// RELOC: 0x41 DIR32 _g_ExeQ_C9D034
// RELOC: 0x49 DIR32 _g_ExeQ_C9D034
EXEQ_UNLINK_DEF(Unlink610b, 0x604, 0x610)

#undef EXEQ_UNLINK_DEF

// Drain an intrusive red-black tree rooted at +0x00, releasing every node
// through the global allocator. Same node layout as EXEQ_UNLINK_DEF.
#define EXEQ_CLEAR_DEF(Cls, Off, Sz)                                         \
    struct Cls {                                                             \
        void* m_root;          /* +0x00 */                                  \
        u8 m_pad[Off - 4];     /* +0x04.. */                                 \
        Cls* m_left;           /* +Off */                                    \
        Cls* m_right;          /* +Off+4 */                                  \
        u8 m_tail[Sz - Off - 8];                                             \
        void Clear();                                                        \
    };                                                                       \
    DECOMP_OFFSET_ASSERT(Cls, m_root, 0x00);                                 \
    DECOMP_OFFSET_ASSERT(Cls, m_left, Off);                                  \
    DECOMP_OFFSET_ASSERT(Cls, m_right, Off + 4);                             \
    DECOMP_SIZE_ASSERT(Cls, Sz);                                             \
    void Cls::Clear() {                                                      \
        while (m_root != 0) {                                                \
            Cls* node = (Cls*)m_root;                                        \
            if (node->m_left != 0) {                                         \
                node->m_left->m_right = node->m_right;                       \
            } else {                                                         \
                m_root = node->m_right;                                      \
            }                                                                \
            Cls* next = node->m_right;                                       \
            if (next != 0) {                                                 \
                next->m_left = node->m_left;                                 \
            }                                                                \
            g_ExeQ_C9D034.m_vt->s2(&g_ExeQ_C9D034, node, Sz);                \
        }                                                                    \
    }

// FUNCTION: SpinTires.exe 0x006167c0 ?Clear@ClearE10@exe_q@@QAEXXZ size=100
// RELOC: 0x4f DIR32 _g_ExeQ_C9D034
// RELOC: 0x57 DIR32 _g_ExeQ_C9D034
EXEQ_CLEAR_DEF(ClearE10, 0xe04, 0xe10)
// FUNCTION: SpinTires.exe 0x00616850 ?Clear@ClearC10@exe_q@@QAEXXZ size=100
// RELOC: 0x4f DIR32 _g_ExeQ_C9D034
// RELOC: 0x57 DIR32 _g_ExeQ_C9D034
EXEQ_CLEAR_DEF(ClearC10, 0xc04, 0xc10)
// FUNCTION: SpinTires.exe 0x006173f0 ?Clear@Clear610a@exe_q@@QAEXXZ size=100
// RELOC: 0x4f DIR32 _g_ExeQ_C9D034
// RELOC: 0x57 DIR32 _g_ExeQ_C9D034
EXEQ_CLEAR_DEF(Clear610a, 0x604, 0x610)
// FUNCTION: SpinTires.exe 0x00617460 ?Clear@Clear810@exe_q@@QAEXXZ size=100
// RELOC: 0x4f DIR32 _g_ExeQ_C9D034
// RELOC: 0x57 DIR32 _g_ExeQ_C9D034
EXEQ_CLEAR_DEF(Clear810, 0x804, 0x810)
// FUNCTION: SpinTires.exe 0x00617570 ?Clear@Clear610b@exe_q@@QAEXXZ size=100
// RELOC: 0x4f DIR32 _g_ExeQ_C9D034
// RELOC: 0x57 DIR32 _g_ExeQ_C9D034
EXEQ_CLEAR_DEF(Clear610b, 0x604, 0x610)

#undef EXEQ_CLEAR_DEF

// Allocate a new intrusive-tree node block, build its intra-block free list
// in descending slot order, and insert the block at the head of the tree.
// Sz is the block size; Step is the slot stride.
#define EXEQ_TREE_ALLOC_DEF(Cls, Sz, Step)                                    \
    struct Cls {                                                             \
        void* m_root;               /* +0x00 */                              \
        u8 m_pad[Sz - 0x10 - 4];    /* +0x04.. */                             \
        void* m_free;               /* +(Sz-0x10) */                          \
        Cls* m_left;                /* +(Sz-0x0c) */                          \
        Cls* m_right;               /* +(Sz-0x08) */                          \
        u32 m_refs;                 /* +(Sz-0x04) */                          \
        void __fastcall Alloc();                                             \
    };                                                                       \
    DECOMP_OFFSET_ASSERT(Cls, m_root, 0x00);                                 \
    DECOMP_OFFSET_ASSERT(Cls, m_free, Sz - 0x10);                            \
    DECOMP_OFFSET_ASSERT(Cls, m_left, Sz - 0x0c);                            \
    DECOMP_OFFSET_ASSERT(Cls, m_right, Sz - 0x08);                           \
    DECOMP_OFFSET_ASSERT(Cls, m_refs, Sz - 0x04);                            \
    DECOMP_SIZE_ASSERT(Cls, Sz);                                             \
    void __fastcall Cls::Alloc() {                                           \
        Cls* self = this;                                                    \
        void* link = 0;                                                      \
        Cls* node = (Cls*)g_ExeQ_C9D034.m_vt->s1(&g_ExeQ_C9D034, Sz);        \
        if (node == 0) {                                                     \
            return;                                                          \
        }                                                                    \
        void** slot = (void**)((char*)node + Sz - 0x10 - (Step));             \
        int count = 31;                                                      \
        do {                                                                 \
            *slot = link;                                                    \
            link = slot;                                                     \
            slot = (void**)((char*)slot - (Step));                           \
        } while (--count >= 0);                                              \
        node->m_free = link;                                                 \
        node->m_refs = 0;                                                    \
        node->m_left = 0;                                                    \
        node->m_right = (Cls*)self->m_root;                                  \
        self->m_root = node;                                                 \
        Cls* next = node->m_right;                                           \
        if (next != 0) {                                                     \
            next->m_left = node;                                             \
        }                                                                    \
    }

// FUNCTION: SpinTires.exe 0x006183a0 ?Alloc@TreeAlloc610a@exe_q@@QAIXXZ size=110
// RELOC: 0x1 DIR32 _g_ExeQ_C9D034
// RELOC: 0x12 DIR32 _g_ExeQ_C9D034
EXEQ_TREE_ALLOC_DEF(TreeAlloc610a, 0x610, 0x30)

#undef EXEQ_TREE_ALLOC_DEF

// ---------------------------------------------------------------------------
// Thin wrappers around the global allocator helpers at 0x005bfxxx, all
// forwarding the allocator object at 0x00C9D034.
// ---------------------------------------------------------------------------

extern "C" void __stdcall FUN_005bf2e0(void* p);
extern "C" void __fastcall FUN_005bed80(void* self);
extern "C" void __stdcall FUN_005bf070(void* p, int a, int b);
extern "C" void __stdcall FUN_005bfc20(void* p, int a);

#define EXEQ_FWD1_DEF(Cls)                                                   \
    struct Cls {                                                             \
        void __fastcall Run();                                               \
    };                                                                       \
    void __fastcall Cls::Run() {                                             \
        FUN_005bf2e0(&g_ExeQ_C9D034);                                        \
        FUN_005bed80(this);                                                  \
    }

// FUNCTION: SpinTires.exe 0x00610aa0 ?Run@Fwd1A@exe_q@@QAIXXZ size=21
// RELOC: 0x2 DIR32 _g_ExeQ_C9D034
EXEQ_FWD1_DEF(Fwd1A)
// FUNCTION: SpinTires.exe 0x00614c80 ?Run@Fwd1B@exe_q@@QAIXXZ size=21
// RELOC: 0x2 DIR32 _g_ExeQ_C9D034
EXEQ_FWD1_DEF(Fwd1B)
// FUNCTION: SpinTires.exe 0x00614d20 ?Run@Fwd1C@exe_q@@QAIXXZ size=21
// RELOC: 0x2 DIR32 _g_ExeQ_C9D034
EXEQ_FWD1_DEF(Fwd1C)

#undef EXEQ_FWD1_DEF

#define EXEQ_FWD2_DEF(Name)                                                  \
    extern "C" void __stdcall Name(int a, int b) {                           \
        FUN_005bf070(&g_ExeQ_C9D034, a, b);                                  \
    }

// FUNCTION: SpinTires.exe 0x00610b80 _FUN_00610b80@8 size=23
// RELOC: 0xb DIR32 _g_ExeQ_C9D034
// RELOC: 0x10 REL32 _FUN_005bf070@12
EXEQ_FWD2_DEF(FUN_00610b80)
// FUNCTION: SpinTires.exe 0x006150c0 _FUN_006150c0@8 size=23
// RELOC: 0xb DIR32 _g_ExeQ_C9D034
// RELOC: 0x10 REL32 _FUN_005bf070@12
EXEQ_FWD2_DEF(FUN_006150c0)
// FUNCTION: SpinTires.exe 0x006150e0 _FUN_006150e0@8 size=23
// RELOC: 0xb DIR32 _g_ExeQ_C9D034
// RELOC: 0x10 REL32 _FUN_005bf070@12
EXEQ_FWD2_DEF(FUN_006150e0)

#undef EXEQ_FWD2_DEF

#define EXEQ_FWD3_DEF(Name)                                                  \
    extern "C" void __stdcall Name(int a) {                                  \
        FUN_005bfc20(&g_ExeQ_C9D034, a);                                     \
    }

// FUNCTION: SpinTires.exe 0x00614fa0 _FUN_00614fa0@4 size=18
// RELOC: 0x6 DIR32 _g_ExeQ_C9D034
EXEQ_FWD3_DEF(FUN_00614fa0)
// FUNCTION: SpinTires.exe 0x00615110 _FUN_00615110@4 size=18
// RELOC: 0x6 DIR32 _g_ExeQ_C9D034
EXEQ_FWD3_DEF(FUN_00615110)

#undef EXEQ_FWD3_DEF

// ---------------------------------------------------------------------------
// Deleting destructors: store the vtable, then free through operator delete
// when the destructor flag has bit 0 set.
// ---------------------------------------------------------------------------

#define EXEQ_DTOR_DEF(Cls, Table)                                            \
    struct Cls {                                                             \
        void* m_vt;  /* +0x00 */                                             \
        Cls* Destroy(u32 flags);                                             \
    };                                                                       \
    DECOMP_OFFSET_ASSERT(Cls, m_vt, 0x00);                                   \
    Cls* Cls::Destroy(u32 flags) {                                           \
        m_vt = &(Table);                                                     \
        if (flags & 1) {                                                     \
            operator delete(this);                                           \
        }                                                                    \
        return this;                                                         \
    }

// FUNCTION: SpinTires.exe 0x0060fbf0 ?Destroy@DtorBF4C30@exe_q@@QAEPAU12@I@Z size=31
// RELOC: 0xa DIR32 _g_ExeQ_BF4C30
// RELOC: 0x12 REL32 ??3@YAXPAX@Z
EXEQ_DTOR_DEF(DtorBF4C30, g_ExeQ_BF4C30)
// FUNCTION: SpinTires.exe 0x0060fc10 ?Destroy@DtorBF4C44@exe_q@@QAEPAU12@I@Z size=31
// RELOC: 0xa DIR32 _g_ExeQ_BF4C44
// RELOC: 0x12 REL32 ??3@YAXPAX@Z
EXEQ_DTOR_DEF(DtorBF4C44, g_ExeQ_BF4C44)
// FUNCTION: SpinTires.exe 0x0060fe70 ?Destroy@DtorBF4C54@exe_q@@QAEPAU12@I@Z size=31
// RELOC: 0xa DIR32 _g_ExeQ_BF4C54
// RELOC: 0x12 REL32 ??3@YAXPAX@Z
EXEQ_DTOR_DEF(DtorBF4C54, g_ExeQ_BF4C54)

#undef EXEQ_DTOR_DEF

// FUNCTION: SpinTires.exe 0x006164a0 ?Destroy@DtorTlsW@exe_q@@QAEPAU12@I@Z size=50
// RELOC: 0xa DIR32 _g_ExeQ_BECE58
// RELOC: 0x11 DIR32 _g_ExeQ_CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
struct DtorTlsW {
    void* m_vt;  // +0x00
    u16 m_w;     // +0x04
    DtorTlsW* Destroy(u32 flags);
};
DECOMP_OFFSET_ASSERT(DtorTlsW, m_vt, 0x00);
DECOMP_OFFSET_ASSERT(DtorTlsW, m_w, 0x04);
DtorTlsW* DtorTlsW::Destroy(u32 flags) {
    m_vt = &g_ExeQ_BECE58;
    if (flags & 1) {
        TlsBlock2* block = (TlsBlock2*)TlsGetValue(g_ExeQ_CBA834);
        Pool2* pool = block->m_pool;
        pool->Slot2(this, m_w);
    }
    return this;
}

extern "C" void __cdecl FUN_00597460(void* pool, void* self, int elemSize);

struct PushWord { s32 w; };

__forceinline void CopyWord(void* dst, const void* src) {
    *(s32*)dst = *(const s32*)src;
}

// Append one element, growing via the allocator when count reaches capacity.
#define EXEQ_VEC_PUSH_DEF(Cls, ElemT, ElemSize)                              \
    struct Cls {                                                             \
        ElemT* m_data;  /* +0x00 */                                          \
        s32 m_count;    /* +0x04 */                                          \
        u32 m_cap;      /* +0x08 */                                          \
        void Push(void* pool, ElemT* val);                                   \
    };                                                                       \
    DECOMP_OFFSET_ASSERT(Cls, m_data, 0x00);                                 \
    DECOMP_OFFSET_ASSERT(Cls, m_count, 0x04);                                \
    DECOMP_OFFSET_ASSERT(Cls, m_cap, 0x08);                                  \
    void Cls::Push(void* pool, ElemT* val) {                                 \
        u32 cap = m_cap & 0x3fffffff;                                        \
        if (m_count == (int)cap) {                                           \
            FUN_00597460(pool, this, (ElemSize));                            \
        }                                                                    \
        ElemT* slot = m_data + m_count;                                      \
        ElemT* const* slotView = &slot;                                      \
        **slotView = *val;                                                   \
        ++m_count;                                                           \
    }

// FUNCTION: SpinTires.exe 0x00615440 ?Push@PushIntA@exe_q@@QAEXPAXPAUPushWord@2@@Z size=55
EXEQ_VEC_PUSH_DEF(PushIntA, PushWord, 4)

#undef EXEQ_VEC_PUSH_DEF

// ---------------------------------------------------------------------------
// Handle refcount decrement with tail-jump into the matching intrusive-tree
// Unlink method. `this` (in ECX) is the tree root.
// ---------------------------------------------------------------------------

#define EXEQ_REFDEL_DEF(Cls, UnlinkCls, HandleOff, RefOff)                   \
    struct Cls {                                                             \
        u8 m_pad[0x4];                                                       \
        void Release(void* p);                                               \
    };                                                                       \
    void Cls::Release(void* p) {                                             \
        if (p == 0) {                                                        \
            return;                                                          \
        }                                                                    \
        struct Handle { u8 m_pad[HandleOff]; UnlinkCls* m_ptr; };            \
        UnlinkCls* node = ((Handle*)p)->m_ptr;                               \
        s32& refs = *(s32*)((char*)node + (RefOff));                         \
        refs += -1;                                                          \
        if (refs == 0) {                                                     \
            ((UnlinkCls*)this)->Unlink(node);                                \
        }                                                                    \
    }

// FUNCTION: SpinTires.exe 0x006167a0 ?Release@RefDelE10@exe_q@@QAEXPAX@Z size=32
// RELOC: 0x19 REL32 ?Unlink@UnlinkE10@exe_q@@QAEXPAU12@@Z
EXEQ_REFDEL_DEF(RefDelE10, UnlinkE10, 0x60, 0xe0c)
// FUNCTION: SpinTires.exe 0x00616830 ?Release@RefDelC10@exe_q@@QAEXPAX@Z size=32
// RELOC: 0x19 REL32 ?Unlink@UnlinkC10@exe_q@@QAEXPAU12@@Z
EXEQ_REFDEL_DEF(RefDelC10, UnlinkC10, 0x50, 0xc0c)
// FUNCTION: SpinTires.exe 0x00617890 ?Release@RefDel610a@exe_q@@QAEXPAX@Z size=32
// RELOC: 0x19 REL32 ?Unlink@Unlink610a@exe_q@@QAEXPAU12@@Z
EXEQ_REFDEL_DEF(RefDel610a, Unlink610a, 0x20, 0x60c)
// FUNCTION: SpinTires.exe 0x006178b0 ?Release@RefDel810@exe_q@@QAEXPAX@Z size=32
// RELOC: 0x19 REL32 ?Unlink@Unlink810@exe_q@@QAEXPAU12@@Z
EXEQ_REFDEL_DEF(RefDel810, Unlink810, 0x30, 0x80c)

#undef EXEQ_REFDEL_DEF

// ---------------------------------------------------------------------------
// Second-pass coverage: pair copy and static-guard constructor.
// ---------------------------------------------------------------------------

struct PairCopy17 {
    Word2 m_val;  // +0x00
    void Copy(s32* out);
};
DECOMP_SIZE_ASSERT(PairCopy17, 8);

// FUNCTION: SpinTires.exe 0x006164e0 ?Copy@PairCopy17@exe_q@@QAEXPAH@Z size=17
void PairCopy17::Copy(s32* out) {
    Word2 tmp = m_val;
    out[0] = tmp.m_a;
    out[1] = tmp.m_b;
}

struct GuardCtor56 {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    s32 m_c;  // +0x08
    GuardCtor56();
};
DECOMP_OFFSET_ASSERT(GuardCtor56, m_b, 0x04);
DECOMP_OFFSET_ASSERT(GuardCtor56, m_c, 0x08);
DECOMP_SIZE_ASSERT(GuardCtor56, 12);

// FUNCTION: SpinTires.exe 0x00618cc0 ??0GuardCtor56@exe_q@@QAE@XZ size=56
// RELOC: 0xd DIR32 _g_ExeQ_CC1AF0
// RELOC: 0x15 DIR32 _g_ExeQ_CC1AF0
// RELOC: 0x1b DIR32 _g_ExeQ_CC1AE8
// RELOC: 0x21 DIR32 _g_ExeQ_CC1AEC
// RELOC: 0x27 DIR32 _g_ExeQ_CC1AE8
// RELOC: 0x30 DIR32 _g_ExeQ_CC1AEC
GuardCtor56::GuardCtor56() {
    m_a = 0;
    if ((g_ExeQ_CC1AF0 & 1) == 0) {
        g_ExeQ_CC1AF0 |= 1;
        g_ExeQ_CC1AE8 = 0;
        g_ExeQ_CC1AEC = 0;
    }
    m_b = g_ExeQ_CC1AE8;
    m_c = g_ExeQ_CC1AEC;
}

// ---------------------------------------------------------------------------
// Second-pass coverage: vector append template families.
// ---------------------------------------------------------------------------

// Reserve capacity then hand back the address of the next element slot.
#define EXEQ_VEC_PUSHPTR_DEF(Cls, Stride)                                    \
    struct Cls {                                                             \
        void* m_data;  /* +0x00 */                                           \
        s32 m_count;   /* +0x04 */                                           \
        u32 m_cap;     /* +0x08 */                                           \
        void* Push(void* pool);                                              \
    };                                                                       \
    DECOMP_OFFSET_ASSERT(Cls, m_data, 0x00);                                 \
    DECOMP_OFFSET_ASSERT(Cls, m_count, 0x04);                                \
    DECOMP_OFFSET_ASSERT(Cls, m_cap, 0x08);                                  \
    void* Cls::Push(void* pool) {                                            \
        u32 cap = m_cap & 0x3fffffff;                                        \
        if (m_count == (int)cap) {                                           \
            FUN_00597460(pool, this, (Stride));                              \
        }                                                                    \
        char* slot = (char*)m_data + m_count * (Stride);                     \
        ++m_count;                                                           \
        return slot;                                                         \
    }

// FUNCTION: SpinTires.exe 0x006154d0 ?Push@PushPtr8@exe_q@@QAEPAXPAX@Z size=48
// RELOC: 0x19 REL32 _FUN_00597460
EXEQ_VEC_PUSHPTR_DEF(PushPtr8, 8)
// FUNCTION: SpinTires.exe 0x006160f0 ?Push@PushPtr70@exe_q@@QAEPAXPAX@Z size=50
EXEQ_VEC_PUSHPTR_DEF(PushPtr70, 0x70)
// FUNCTION: SpinTires.exe 0x00616c70 ?Push@PushPtr112@exe_q@@QAEPAXPAX@Z size=48
// RELOC: 0x19 REL32 _FUN_00597460
struct PushPtr112 {
    void* m_data;
    s32 m_count;
    u32 m_cap;
    void* Push(void* pool);
};
void* PushPtr112::Push(void* pool) {
    u32 cap = m_cap & 0x3fffffff;
    if (m_count == (int)cap) {
        FUN_00597460(pool, this, 8);
    }
    char* slot = (char*)m_data + m_count * 8;
    ++m_count;
    return slot;
}

#undef EXEQ_VEC_PUSHPTR_DEF

// Reserve capacity then copy one word from *val into the next element slot.
#define EXEQ_VEC_PUSHWORD_DEF(Cls, Stride)                                   \
    struct Cls {                                                             \
        s32* m_data;   /* +0x00 */                                           \
        s32 m_count;   /* +0x04 */                                           \
        u32 m_cap;     /* +0x08 */                                           \
        void Push(void* pool, s32* val);                                     \
    };                                                                       \
    DECOMP_OFFSET_ASSERT(Cls, m_data, 0x00);                                 \
    DECOMP_OFFSET_ASSERT(Cls, m_count, 0x04);                                \
    DECOMP_OFFSET_ASSERT(Cls, m_cap, 0x08);                                  \
    void Cls::Push(void* pool, s32* val) {                                   \
        u32 cap = m_cap & 0x3fffffff;                                        \
        if (m_count == (int)cap) {                                           \
            FUN_00597460(pool, this, (Stride));                              \
        }                                                                    \
        s32* slot = m_data + m_count * ((Stride) / 4);                      \
        s32* const* slotView = &slot;                                        \
        **slotView = *val;                                                   \
        ++m_count;                                                           \
    }

// FUNCTION: SpinTires.exe 0x00616160 ?Push@PushWord4a@exe_q@@QAEXPAXPAH@Z size=55
// RELOC: 0x19 REL32 _FUN_00597460
EXEQ_VEC_PUSHWORD_DEF(PushWord4a, 4)
// FUNCTION: SpinTires.exe 0x00616240 ?Push@PushWord4b@exe_q@@QAEXPAXPAH@Z size=55
// RELOC: 0x19 REL32 _FUN_00597460
struct PushWord4b {
    float* m_data;
    s32 m_count;
    u32 m_cap;
    void Push(void* pool, s32* val);
};
void PushWord4b::Push(void* pool, s32* val) {
    u32 cap = m_cap & 0x3fffffff;
    if (m_count == (int)cap) {
        FUN_00597460(pool, this, 4);
    }
    float* slot = m_data + m_count;
    float* const* slotView = &slot;
    **slotView = *(const float*)val;
    ++m_count;
}
// FUNCTION: SpinTires.exe 0x00616280 ?Push@PushWord4c@exe_q@@QAEXPAXPAH@Z size=55
EXEQ_VEC_PUSHWORD_DEF(PushWord4c, 4)
// FUNCTION: SpinTires.exe 0x00616330 ?Push@PushWord4d@exe_q@@QAEXPAXPAH@Z size=55
EXEQ_VEC_PUSHWORD_DEF(PushWord4d, 4)

#undef EXEQ_VEC_PUSHWORD_DEF

}  // namespace exe_q

// ---------------------------------------------------------------------------
// Second-pass coverage: compact integer/float arithmetic and swap leaves.
// ---------------------------------------------------------------------------

extern "C" int __cdecl FUN_006114c0(int p1, int p2, int p3, int p4, int p5, int p6);

// FUNCTION: SpinTires.exe 0x006114c0 _FUN_006114c0 size=43
extern "C" int __cdecl FUN_006114c0(int p1, int p2, int p3, int p4, int p5, int p6) {
    return (p3 - p1) * (p6 - p2) - (p5 - p1) * (p4 - p2);
}

struct __declspec(align(16)) Swap4 {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    s32 m_c;  // +0x08
    s32 m_d;  // +0x0C
};
DECOMP_OFFSET_ASSERT(Swap4, m_d, 0x0C);

extern "C" void __cdecl FUN_00610e10(Swap4* a, Swap4* b);
extern "C" void __cdecl FUN_00613c30(Swap4* a, Swap4* b);

// FUNCTION: SpinTires.exe 0x00610e10 _FUN_00610e10 size=77
extern "C" void __cdecl FUN_00610e10(Swap4* a, Swap4* b) {
    Swap4 t = *a;
    *a = *b;
    *b = t;
}

// FUNCTION: SpinTires.exe 0x00613c30 _FUN_00613c30 size=77
extern "C" void __cdecl FUN_00613c30(Swap4* a, Swap4* b) {
    Swap4 t = *a;
    *a = *b;
    *b = t;
}

struct World4F {
    float m_x;  // +0x00
    float m_y;  // +0x04
    float m_z;  // +0x08
    float m_w;  // +0x0C
    float m_u;  // +0x10
    float m_v;  // +0x14
    float m_s;  // +0x18
    float m_t;  // +0x1C
    void Shift(const float* p);
};
DECOMP_OFFSET_ASSERT(World4F, m_t, 0x1C);

struct __declspec(align(16)) World4FAlign {
    float m_v[4];
};

// FUNCTION: SpinTires.exe 0x006133a0 ?Shift@World4F@@QAEXPBM@Z size=92
void World4F::Shift(const float* p) {
    World4FAlign tmp;
    tmp.m_v[0] = *p;
    float d = tmp.m_v[0];
    m_u += d;
    m_v += d;
    m_s = d + m_s;
    m_t += d;
    m_x -= d;
    m_y -= d;
    m_z -= d;
    m_w -= d;
}

struct __declspec(align(16)) Vec3Align {
    float m_x;  // +0x00
    float m_y;  // +0x04
    float m_z;  // +0x08
};
DECOMP_OFFSET_ASSERT(Vec3Align, m_z, 0x08);

// FUNCTION: SpinTires.exe 0x0060fdc0 _FUN_0060fdc0 size=152
extern "C" void __cdecl FUN_0060fdc0(const Vec3Align* a, const Vec3Align* b, const Vec3Align* c, float* out) {
    Vec3Align u;
    u.m_x = b->m_x - a->m_x;
    u.m_y = b->m_y - a->m_y;
    u.m_z = b->m_z - a->m_z;
    Vec3Align v;
    v.m_x = c->m_x - a->m_x;
    v.m_y = c->m_y - a->m_y;
    v.m_z = c->m_z - a->m_z;
    out[0] = u.m_y * v.m_z - u.m_z * v.m_y;
    out[1] = u.m_z * v.m_x - u.m_x * v.m_z;
    out[2] = u.m_x * v.m_y - u.m_y * v.m_x;
    out[3] = 0.0f;
}

extern "C" double g_ExeQ_C56D58;  // SpinTires.exe 0x00C56D58 (0.0)

// FUNCTION: SpinTires.exe 0x00613640 _FUN_00613640 size=236
// RELOC: 0xa0 DIR32 _g_ExeQ_C56D58
extern "C" void __cdecl FUN_00613640(const Vec3Align* a, const Vec3Align* b, const Vec3Align* c, float* out) {
    Vec3Align u;
    u.m_x = b->m_x - a->m_x;
    u.m_y = b->m_y - a->m_y;
    u.m_z = b->m_z - a->m_z;
    Vec3Align v;
    v.m_x = c->m_x - a->m_x;
    v.m_y = c->m_y - a->m_y;
    v.m_z = c->m_z - a->m_z;
    Vec3Align n;
    n.m_x = u.m_y * v.m_z - u.m_z * v.m_y;
    n.m_y = u.m_z * v.m_x - u.m_x * v.m_z;
    n.m_z = u.m_x * v.m_y - u.m_y * v.m_x;
    float d = n.m_x * a->m_x + g_ExeQ_C56D58;
    d = d + n.m_y * a->m_y;
    d = d + n.m_z * a->m_z;
    out[0] = n.m_x;
    out[1] = n.m_y;
    out[2] = n.m_z;
    out[3] = -d;
}

// FUNCTION: SpinTires.exe 0x00614740 _FUN_00614740 size=216
extern "C" void __cdecl FUN_00614740(const Vec3Align* p0, const Vec3Align* p1,
                                     const Vec3Align* p2, const Vec3Align* p3,
                                     const Vec3Align* p4, const Vec3Align* p5,
                                     const Vec3Align* p6, const Vec3Align* p7,
                                     float* out) {
    float d[4];
    float acc;
    acc = 0.0 + p6->m_x * p7->m_x;
    acc = acc + p6->m_y * p7->m_y;
    d[3] = acc + p6->m_z * p7->m_z;
    acc = 0.0 + p4->m_x * p5->m_x;
    acc = acc + p4->m_y * p5->m_y;
    d[2] = acc + p4->m_z * p5->m_z;
    acc = 0.0 + p2->m_x * p3->m_x;
    acc = acc + p2->m_y * p3->m_y;
    d[1] = acc + p2->m_z * p3->m_z;
    acc = 0.0 + p0->m_x * p1->m_x;
    acc = acc + p0->m_y * p1->m_y;
    d[0] = acc + p0->m_z * p1->m_z;
    out[0] = d[0];
    out[1] = d[1];
    out[2] = d[2];
    out[3] = d[3];
}

struct Copy135 {
    s32 m_w[16];  // +0x00..+0x3F
    float m_f;    // +0x40
    u8 m_b;       // +0x44
    s32 m_48;     // +0x48
    s32 m_4c;     // +0x4C
    s32 m_50;     // +0x50
    Copy135* Copy(const Copy135& s);
};
DECOMP_OFFSET_ASSERT(Copy135, m_f, 0x40);
DECOMP_OFFSET_ASSERT(Copy135, m_b, 0x44);
DECOMP_OFFSET_ASSERT(Copy135, m_50, 0x50);

// FUNCTION: SpinTires.exe 0x00610130 ?Copy@Copy135@@QAEPAU1@ABU1@@Z size=135
Copy135* Copy135::Copy(const Copy135& s) {
    const s32* p = (const s32*)((const char*)&s + 0x48);
    m_w[0] = s.m_w[0];   m_w[1] = s.m_w[1];   m_w[2] = s.m_w[2];   m_w[3] = s.m_w[3];
    m_w[4] = s.m_w[4];   m_w[5] = s.m_w[5];   m_w[6] = s.m_w[6];   m_w[7] = s.m_w[7];
    m_w[8] = s.m_w[8];   m_w[9] = s.m_w[9];   m_w[10] = s.m_w[10]; m_w[11] = s.m_w[11];
    m_w[12] = s.m_w[12]; m_w[13] = s.m_w[13]; m_w[14] = s.m_w[14]; m_w[15] = s.m_w[15];
    m_f = s.m_f;
    m_b = s.m_b;
    m_48 = p[0];
    m_4c = p[1];
    m_50 = p[2];
    return this;
}

struct Copy190 {
    s32 m_w[24];  // +0x00..+0x5F
    float m_f0;   // +0x60
    float m_f1;   // +0x64
    u8 m_b0;      // +0x68
    u8 m_b1;      // +0x69
    u8 m_b2;      // +0x6A
    s32 m_6c;     // +0x6C
    Copy190* Copy(const Copy190& s);
};
DECOMP_OFFSET_ASSERT(Copy190, m_f0, 0x60);
DECOMP_OFFSET_ASSERT(Copy190, m_b2, 0x6A);
DECOMP_OFFSET_ASSERT(Copy190, m_6c, 0x6C);

// FUNCTION: SpinTires.exe 0x00610050 ?Copy@Copy190@@QAEPAU1@ABU1@@Z size=190
Copy190* Copy190::Copy(const Copy190& s) {
    m_w[0] = s.m_w[0];   m_w[1] = s.m_w[1];   m_w[2] = s.m_w[2];   m_w[3] = s.m_w[3];
    m_w[4] = s.m_w[4];   m_w[5] = s.m_w[5];   m_w[6] = s.m_w[6];   m_w[7] = s.m_w[7];
    m_w[8] = s.m_w[8];   m_w[9] = s.m_w[9];   m_w[10] = s.m_w[10]; m_w[11] = s.m_w[11];
    m_w[12] = s.m_w[12]; m_w[13] = s.m_w[13]; m_w[14] = s.m_w[14]; m_w[15] = s.m_w[15];
    m_w[16] = s.m_w[16]; m_w[17] = s.m_w[17]; m_w[18] = s.m_w[18]; m_w[19] = s.m_w[19];
    m_w[20] = s.m_w[20]; m_w[21] = s.m_w[21]; m_w[22] = s.m_w[22]; m_w[23] = s.m_w[23];
    m_f0 = s.m_f0;
    m_f1 = s.m_f1;
    m_b0 = s.m_b0;
    m_b1 = s.m_b1;
    m_b2 = s.m_b2;
    m_6c = s.m_6c;
    return this;
}

struct Ctor133 {
    s32 m_a[4];      // +0x00
    s32 m_b[4];      // +0x10
    s32 m_c[4];      // +0x20
    s32 m_d[4];      // +0x30
    u8 m_pad[0x20];  // +0x40
    float m_f0;      // +0x60
    float m_f1;      // +0x64
    u8 m_pad2[4];    // +0x68
    s32 m_i;         // +0x6C
    Ctor133(const s32* a, const s32* b, float f0, const s32* d, const s32* e, float f1, int i);
};
DECOMP_OFFSET_ASSERT(Ctor133, m_f0, 0x60);
DECOMP_OFFSET_ASSERT(Ctor133, m_i, 0x6C);

// FUNCTION: SpinTires.exe 0x0060ffa0 ??0Ctor133@@QAE@PBH0M00MH@Z size=133
Ctor133::Ctor133(const s32* a, const s32* b, float f0, const s32* d, const s32* e, float f1, int i) {
    m_a[0] = a[0]; m_a[1] = a[1]; m_a[2] = a[2]; m_a[3] = a[3];
    m_c[0] = b[0]; m_c[1] = b[1]; m_c[2] = b[2]; m_c[3] = b[3];
    m_f0 = f0;
    m_b[0] = d[0]; m_b[1] = d[1]; m_b[2] = d[2]; m_b[3] = d[3];
    m_d[0] = e[0]; m_d[1] = e[1]; m_d[2] = e[2]; m_d[3] = e[3];
    m_f1 = f1;
    m_i = i;
}

struct Copy124 {
    s32 m_w[16];  // +0x00..+0x3C
    void Copy(const Copy124& s);
};
DECOMP_SIZE_ASSERT(Copy124, 0x40);

extern "C" float g_ExeQ_BECFA0;  // SpinTires.exe 0x00BECFA0

// FUNCTION: SpinTires.exe 0x00614ca0 ?Copy@Copy124@@QAEXABU1@@Z size=124
// RELOC: 0x72 DIR32 _g_ExeQ_BECFA0
void Copy124::Copy(const Copy124& s) {
    m_w[0] = s.m_w[0];   m_w[1] = s.m_w[1];   m_w[2] = s.m_w[2];   m_w[3] = s.m_w[3];
    m_w[4] = s.m_w[4];   m_w[5] = s.m_w[5];   m_w[6] = s.m_w[6];   m_w[7] = s.m_w[7];
    m_w[8] = s.m_w[8];   m_w[9] = s.m_w[9];   m_w[10] = s.m_w[10]; m_w[11] = s.m_w[11];
    m_w[12] = s.m_w[12]; m_w[13] = s.m_w[13]; m_w[14] = s.m_w[14]; m_w[15] = s.m_w[15];
    *(float*)&m_w[3] = 0.0f;
    *(float*)&m_w[7] = 0.0f;
    *(float*)&m_w[11] = 0.0f;
    *(float*)&m_w[15] = g_ExeQ_BECFA0;
}

extern "C" s32 g_ExeQ_BECF90;  // SpinTires.exe 0x00BECF90
extern "C" s32 g_ExeQ_BECF94;  // SpinTires.exe 0x00BECF94
extern "C" s32 g_ExeQ_BECF98;  // SpinTires.exe 0x00BECF98
extern "C" s32 g_ExeQ_BECF9C;  // SpinTires.exe 0x00BECF9C
extern "C" float g_ExeQ_C56DC8;  // SpinTires.exe 0x00C56DC8

struct Ctor176 {
    s32 m_w[12];  // +0x00..+0x2C
    u8 m_pad[0x10];  // +0x30
    float m_f;    // +0x40
    u8 m_b;       // +0x44
    u8 m_pad2[3]; // +0x45
    s32 m_48;     // +0x48
    s32 m_4c;     // +0x4C
    s32 m_50;     // +0x50
    Ctor176();
};
DECOMP_OFFSET_ASSERT(Ctor176, m_f, 0x40);
DECOMP_OFFSET_ASSERT(Ctor176, m_b, 0x44);
DECOMP_OFFSET_ASSERT(Ctor176, m_50, 0x50);

// FUNCTION: SpinTires.exe 0x00618d00 ??0Ctor176@@QAE@XZ size=176
// RELOC: 0x4 DIR32 _g_ExeQ_C56DC8
// RELOC: 0xa DIR32 _g_ExeQ_BECF90
// RELOC: 0x12 DIR32 _g_ExeQ_BECF94
// RELOC: 0x1b DIR32 _g_ExeQ_BECF98
// RELOC: 0x24 DIR32 _g_ExeQ_BECF9C
// RELOC: 0x85 DIR32 _g_ExeQ_CC1AF0
// RELOC: 0x8d DIR32 _g_ExeQ_CC1AF0
// RELOC: 0x93 DIR32 _g_ExeQ_CC1AE8
// RELOC: 0x99 DIR32 _g_ExeQ_CC1AEC
// RELOC: 0x9f DIR32 _g_ExeQ_CC1AE8
// RELOC: 0xa8 DIR32 _g_ExeQ_CC1AEC
Ctor176::Ctor176() {
    float f = g_ExeQ_C56DC8;
    m_w[0] = g_ExeQ_BECF90;
    m_w[1] = g_ExeQ_BECF94;
    m_w[2] = g_ExeQ_BECF98;
    m_w[3] = g_ExeQ_BECF9C;
    m_w[4] = g_ExeQ_BECF90;
    m_w[5] = g_ExeQ_BECF94;
    m_w[6] = g_ExeQ_BECF98;
    m_w[7] = g_ExeQ_BECF9C;
    m_w[8] = g_ExeQ_BECF90;
    m_w[9] = g_ExeQ_BECF94;
    m_w[10] = g_ExeQ_BECF98;
    m_w[11] = g_ExeQ_BECF9C;
    m_f = f;
    m_b = 0;
    m_48 = 0;
    if ((g_ExeQ_CC1AF0 & 1) == 0) {
        g_ExeQ_CC1AF0 |= 1;
        g_ExeQ_CC1AE8 = 0;
        g_ExeQ_CC1AEC = 0;
    }
    m_4c = g_ExeQ_CC1AE8;
    m_50 = g_ExeQ_CC1AEC;
}

struct Pair8C {
    u8 m_pad[8];  // +0x00
    s32 m_b;      // +0x08
    s32 m_c;      // +0x0C
};
DECOMP_OFFSET_ASSERT(Pair8C, m_b, 0x08);
DECOMP_OFFSET_ASSERT(Pair8C, m_c, 0x0C);

// FUNCTION: SpinTires.exe 0x00611b40 _FUN_00611b40 size=45
extern "C" int __cdecl FUN_00611b40(const Pair8C* p1, int p2, int p3, int p4, int p5) {
    int c = p1->m_c;
    int b = p1->m_b;
    int t0 = p3 - c;
    int t1 = (p4 - b) * t0;
    int t2 = (p2 - b) * (p5 - c);
    return t2 - t1;
}

// FUNCTION: SpinTires.exe 0x00611b00 _FUN_00611b00 size=49
extern "C" int __cdecl FUN_00611b00(const Pair8C* p1, const Pair8C* p2, int p3, int p4) {
    return (p2->m_b - p1->m_b) * (p4 - p1->m_c) - (p2->m_c - p1->m_c) * (p3 - p1->m_b);
}

// FUNCTION: SpinTires.exe 0x00616970 _FUN_00616970 size=53
extern "C" int __cdecl FUN_00616970(const Pair8C* p1, const Pair8C* p2, const Pair8C* p3) {
    int c1 = p1->m_c, c2 = p2->m_c, c3 = p3->m_c;
    int b1 = p1->m_b, b2 = p2->m_b, b3 = p3->m_b;
    return (b2 - b1) * (c3 - c1) - (b3 - b1) * (c2 - c1);
}

// ---------------------------------------------------------------------------
// Second-pass coverage: compact predicate, compare, and vector helper leaves.
// ---------------------------------------------------------------------------

struct ReleaseTargetGlobal {
    void Call(void* p);
};

namespace exe_q {

struct Quad4 {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
    s32 m_c;  // +0x08
    s32 m_d;  // +0x0C
};

struct EqEitherOrder {
    Word2 m_v;  // +0x00
    bool Eq(const Word2* p) const;
};

// FUNCTION: SpinTires.exe 0x0060fc60 ?Eq@EqEitherOrder@exe_q@@QBE_NPBUWord2@2@@Z size=48
bool EqEitherOrder::Eq(const Word2* p) const {
    const s32 a = m_v.m_a;
    const s32 x = p->m_a;
    if (a == x && m_v.m_b == p->m_b) return true;
    return m_v.m_b == x && a == p->m_b;
}

struct CmpPair8C {
    u8 m_pad[8];  // +0x00
    s32 m_b;      // +0x08
    s32 m_c;      // +0x0C
    int Compare(const ::Pair8C* p) const;
};
DECOMP_OFFSET_ASSERT(CmpPair8C, m_b, 0x08);
DECOMP_OFFSET_ASSERT(CmpPair8C, m_c, 0x0C);

// FUNCTION: SpinTires.exe 0x00610c70 ?Compare@CmpPair8C@exe_q@@QBEHPBUPair8C@@@Z size=56
int CmpPair8C::Compare(const ::Pair8C* p) const {
    if (m_b < p->m_b) return -1;
    if (m_b > p->m_b) return 1;
    if (m_c < p->m_c) return -1;
    return (m_c > p->m_c) ? 1 : 0;
}

struct Vec16Helper {
    s32* m_data;  // +0x00
    s32 m_count;  // +0x04
    u32 m_cap;    // +0x08
    void Push(const Quad4* v);
    void SwapErase(s32 n);
};
DECOMP_OFFSET_ASSERT(Vec16Helper, m_count, 0x04);
DECOMP_OFFSET_ASSERT(Vec16Helper, m_cap, 0x08);

// FUNCTION: SpinTires.exe 0x00615220 ?Push@Vec16Helper@exe_q@@QAEXPBUQuad4@2@@Z size=42
void Vec16Helper::Push(const Quad4* v) {
    s32 n = m_count;
    s32* dst = (s32*)((char*)m_data + n * 16);
    dst[0] = v->m_a;
    dst[1] = v->m_b;
    dst[2] = v->m_c;
    dst[3] = v->m_d;
    ++m_count;
}

// FUNCTION: SpinTires.exe 0x00615330 ?SwapErase@Vec16Helper@exe_q@@QAEXH@Z size=49
void Vec16Helper::SwapErase(s32 n) {
    --m_count;
    s32 cnt = m_count;
    if (n == cnt) return;
    char* dst = (char*)m_data + n * 8;
    char* src = (char*)m_data + cnt * 8;
    s32 delta = src - dst;
    for (s32 k = 2; k != 0; --k) {
        *(s32*)dst = *(s32*)(dst + delta);
        dst += 4;
    }
}

struct StoreHandle {
    ReleaseTargetGlobal* m_0;  // +0x00
    s32 m_4;             // +0x04
    u8 m_flag;           // +0x08
    bool Store(void** h);
};

// FUNCTION: SpinTires.exe 0x00618db0 ?Store@StoreHandle@exe_q@@QAE_NPAPAX@Z size=41
// RELOC: 0x20 REL32 ?Call@ReleaseTargetGlobal@@QAEXPAX@Z
bool StoreHandle::Store(void** h) {
    s32* arr = (s32*)h[0];
    s32 idx = *(s32*)((char*)h + 4);
    arr[idx + 2] = m_4;
    if (m_flag) {
        m_0->Call(h[0]);
    }
    return true;
}

}  // namespace exe_q

struct PairIndex {
    s32 m_a;  // +0x00
    s32 m_b;  // +0x04
};

struct VecLink {
    s32* m_data;  // +0x00
    s32 m_count;  // +0x04
    void Link(const PairIndex* src);
};
DECOMP_OFFSET_ASSERT(VecLink, m_count, 0x04);

// FUNCTION: SpinTires.exe 0x00610530 ?Link@VecLink@@QAEXPBUPairIndex@@@Z size=43
void VecLink::Link(const PairIndex* src) {
    s32 sum = src->m_a + src->m_b;
    *(s32*)((char*)m_data + m_count * 4 + 0x14) = sum;
    if (src->m_a != 0) {
        *(s32*)((char*)src->m_a + src->m_b * 4 + 0x14) = (s32)((char*)m_data + m_count);
    }
}

struct VecLinkB {
    s32* m_data;  // +0x00
    s32 m_count;  // +0x04
    void Link(const PairIndex* src);
};
DECOMP_OFFSET_ASSERT(VecLinkB, m_count, 0x04);

// FUNCTION: SpinTires.exe 0x00611490 ?Link@VecLinkB@@QAEXPBUPairIndex@@@Z size=43
void VecLinkB::Link(const PairIndex* src) {
    s32 sum = src->m_a + src->m_b;
    *(s32*)((char*)m_data + m_count * 4 + 0x14) = sum;
    if (src->m_a != 0) {
        *(s32*)((char*)src->m_a + src->m_b * 4 + 0x14) = (s32)((char*)m_data + m_count);
    }
}

namespace exe_q {

struct TlsAlloc {
    u8 m_pad[8];  // +0x00
    u32 m_limit;  // +0x08
    u32 m_cur;    // +0x0C
    u32 m_end;    // +0x10
};
DECOMP_OFFSET_ASSERT(TlsAlloc, m_limit, 0x08);
DECOMP_OFFSET_ASSERT(TlsAlloc, m_cur, 0x0C);
DECOMP_OFFSET_ASSERT(TlsAlloc, m_end, 0x10);

extern "C" void __stdcall FUN_005a25a0(u32 size);

// FUNCTION: SpinTires.exe 0x006163f0 _FUN_006163f0 size=58
// RELOC: 0x1 DIR32 _g_ExeQ_CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
// RELOC: 0x34 REL32 _FUN_005a25a0@4
extern "C" void __cdecl FUN_006163f0(u32 n) {
    TlsAlloc* b = (TlsAlloc*)TlsGetValue(g_ExeQ_CBA834);
    u32 sz = (n * 4 + 0x7f) & 0xffffff80u;
    u32 cur = b->m_cur;
    u32 next = cur + sz;
    if ((int)sz > (int)b->m_limit || next > b->m_end) {
        FUN_005a25a0(sz);
        return;
    }
    b->m_cur = next;
}

// FUNCTION: SpinTires.exe 0x006176c0 _FUN_006176c0 size=58
// RELOC: 0x1 DIR32 _g_ExeQ_CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
// RELOC: 0x34 REL32 _FUN_005a25a0@4
extern "C" void __cdecl FUN_006176c0(u32 n) {
    TlsAlloc* b = (TlsAlloc*)TlsGetValue(g_ExeQ_CBA834);
    u32 sz = (n * 4 + 0x7f) & 0xffffff80u;
    u32 cur = b->m_cur;
    u32 next = cur + sz;
    if ((int)sz > (int)b->m_limit || next > b->m_end) {
        FUN_005a25a0(sz);
        return;
    }
    b->m_cur = next;
}

// FUNCTION: SpinTires.exe 0x00616660 _FUN_00616660 size=28
// RELOC: 0x1 DIR32 _g_ExeQ_CBA834
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00616660(void* p) {
    TlsBlock2* block = (TlsBlock2*)TlsGetValue(g_ExeQ_CBA834);
    Pool2* pool = block->m_pool;
    pool->Slot1(p);
}

}  // namespace exe_q

namespace exe_q {

struct TlsAlloc2 {
    u8 m_pad[8];  // +0x00
    u32 m_limit;  // +0x08
    u32 m_cur;    // +0x0C
    u8 m_pad2[4]; // +0x10..+0x13
    u32 m_14;     // +0x14
};
DECOMP_OFFSET_ASSERT(TlsAlloc2, m_limit, 0x08);
DECOMP_OFFSET_ASSERT(TlsAlloc2, m_cur, 0x0C);
DECOMP_OFFSET_ASSERT(TlsAlloc2, m_14, 0x14);

struct TlsAllocHelper {
    void Alloc(void* p, u32 alignedSz);
};

// FUNCTION: SpinTires.exe 0x00616430 _FUN_00616430 size=70
// RELOC: 0x1 DIR32 _g_ExeQ_CBA834
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
// RELOC: 0x41 REL32 ?Alloc@TlsAllocHelper@exe_q@@QAEXPAXI@Z
extern "C" void __cdecl FUN_00616430(void* p, u32 n) {
    TlsAlloc2* b = (TlsAlloc2*)TlsGetValue(g_ExeQ_CBA834);
    u32 sz = (n * 4 + 0x7f) & 0xffffff80u;
    u32 asz = (sz + 0xf) & 0xfffffff0u;
    if ((int)sz > (int)b->m_limit || (u32)((char*)p + asz) != b->m_cur || b->m_14 == (u32)p) {
        ((TlsAllocHelper*)b)->Alloc(p, asz);
        return;
    }
    b->m_cur = (u32)p;
}

// FUNCTION: SpinTires.exe 0x00617700 _FUN_00617700 size=70
// RELOC: 0x1 DIR32 _g_ExeQ_CBA834
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
// RELOC: 0x41 REL32 ?Alloc@TlsAllocHelper@exe_q@@QAEXPAXI@Z
extern "C" void __cdecl FUN_00617700(void* p, u32 n) {
    TlsAlloc2* b = (TlsAlloc2*)TlsGetValue(g_ExeQ_CBA834);
    u32 sz = (n * 8 + 0x7f) & 0xffffff80u;
    u32 asz = (sz + 0xf) & 0xfffffff0u;
    if ((int)sz > (int)b->m_limit || (u32)((char*)p + asz) != b->m_cur || b->m_14 == (u32)p) {
        ((TlsAllocHelper*)b)->Alloc(p, asz);
        return;
    }
    b->m_cur = (u32)p;
}

}  // namespace exe_q

struct VecCopy78 {
    char* m_data;   // +0x00
    s32 m_count;    // +0x04
    s32 m_stride;   // +0x08
    void Copy(s32 idx, float* out);
};
DECOMP_OFFSET_ASSERT(VecCopy78, m_stride, 0x08);

// FUNCTION: SpinTires.exe 0x0060fa60 ?Copy@VecCopy78@@QAEXHPAM@Z size=78
void VecCopy78::Copy(s32 idx, float* out) {
    float* p = (float*)(m_data + m_stride * idx * 4);
    float w3 = (m_stride >= 16) ? p[3] : 0.0f;
    float w1 = p[1];
    float w2 = p[2];
    float w0 = p[0];
    out[0] = w0;
    out[1] = w1;
    out[2] = w2;
    out[3] = w3;
}

struct SparseRec {
    u8 m_pad0[0x0c];  // +0x00
    u8 m_0c;          // +0x0C
    u8 m_pad1[0x0f];  // +0x0D
    u8 m_1c;          // +0x1C
    u8 m_pad2[0x0f];  // +0x1D
    u8 m_2c;          // +0x2C
};
DECOMP_OFFSET_ASSERT(SparseRec, m_0c, 0x0C);
DECOMP_OFFSET_ASSERT(SparseRec, m_1c, 0x1C);
DECOMP_OFFSET_ASSERT(SparseRec, m_2c, 0x2C);

struct SparseOut {
    u8 m_b[5];  // +0x00
    void Set(s32 n, u8 tag, const SparseRec* a, const SparseRec* b);
};
DECOMP_SIZE_ASSERT(SparseOut, 5);

// FUNCTION: SpinTires.exe 0x00613ac0 ?Set@SparseOut@@QAEXHEPBUSparseRec@@0@Z size=78
void SparseOut::Set(s32 n, u8 tag, const SparseRec* a, const SparseRec* b) {
    m_b[(n - 2) & 3] = b->m_2c;
    m_b[0] = a->m_0c;
    m_b[1] = a->m_1c;
    m_b[2] = a->m_2c;
    m_b[n] = b->m_0c;
    m_b[n + 1] = b->m_1c;
    m_b[4] = (u8)(n << 4) | tag;
}

// FUNCTION: SpinTires.exe 0x00611b70 _FUN_00611b70 size=84
extern "C" int __cdecl FUN_00611b70(int a, int b, int c, int d) {
    if (c == a) {
        if (c == 0) {
            if (d < b) return 0;
        } else if (c == 0x7fff) {
            if (b < d) return 0;
        }
    }
    if (d == b) {
        if (d == 0) {
            if (a < c) return 0;
        } else if (d == 0x7fff) {
            if (c < a) return 0;
        }
    }
    return 1;
}

struct Vec4Sign {
    float m_x;  // +0x00
    float m_y;  // +0x04
    float m_z;  // +0x08
    float m_w;  // +0x0C
    void Mask(u32* out);
};
DECOMP_OFFSET_ASSERT(Vec4Sign, m_w, 0x0C);

// FUNCTION: SpinTires.exe 0x006138a0 ?Mask@Vec4Sign@@QAEXPAI@Z size=111
void Vec4Sign::Mask(u32* out) {
    u32 a = (m_x < 0.0f) ? 1u : 0u;
    u32 b = (m_y < 0.0f) ? 2u : 0u;
    u32 c = (m_z < 0.0f) ? 4u : 0u;
    u32 d = (m_w < 0.0f) ? 8u : 0u;
    *out = d | c | b | a;
}

struct Vec4EqMask {
    float m_x;  // +0x00
    float m_y;  // +0x04
    float m_z;  // +0x08
    float m_w;  // +0x0C
    bool EqFirst3(const Vec4EqMask* other) const;
};
DECOMP_OFFSET_ASSERT(Vec4EqMask, m_w, 0x0C);

// FUNCTION: SpinTires.exe 0x0060ff00 ?EqFirst3@Vec4EqMask@@QBE_NPBU1@@Z size=129
bool Vec4EqMask::EqFirst3(const Vec4EqMask* other) const {
    u32 b0 = (m_x == other->m_x) ? 1u : 0u;
    u32 b1 = (m_y == other->m_y) ? 2u : 0u;
    u32 b2 = (m_z == other->m_z) ? 4u : 0u;
    u32 b3 = (m_w == other->m_w) ? 8u : 0u;
    return ((b3 | b2 | b1 | b0) & 7u) == 7u;
}

namespace exe_q {

// FUNCTION: SpinTires.exe 0x00612c50 _FUN_00612c50 size=31
extern "C" void __cdecl FUN_00612c50(char* dst, char* src) {
    char* p = dst;
    char* q = src;
    s32 delta = q - p;
    for (s32 k = 4; k != 0; --k) {
        *(s32*)p = *(s32*)(p + delta);
        p += 4;
    }
}

struct GrowVec42 {
    u8 m_pad[8];
    u32 m_cap;  // +0x08
    s32* Reserve(void* pool, int n);
};
DECOMP_OFFSET_ASSERT(GrowVec42, m_cap, 0x08);

extern "C" s32* __cdecl FUN_005973d0(void* pool, void* self, int n, int elemSize);

// FUNCTION: SpinTires.exe 0x006154a0 ?Reserve@GrowVec42@exe_q@@QAEPAHPAXH@Z size=42
// RELOC: 0x1b REL32 _FUN_005973d0
s32* GrowVec42::Reserve(void* pool, int n) {
    u32 cap = m_cap & 0x3fffffffu;
    if ((int)cap < n) {
        return FUN_005973d0(pool, this, n, 4);
    }
    return 0;
}

struct GrowVec53 {
    void* m_data;  // +0x00
    s32 m_count;   // +0x04
    u32 m_cap;     // +0x08
    void SetCount(void* pool, int n);
};
DECOMP_OFFSET_ASSERT(GrowVec53, m_count, 0x04);
DECOMP_OFFSET_ASSERT(GrowVec53, m_cap, 0x08);

// FUNCTION: SpinTires.exe 0x00616200 ?SetCount@GrowVec53@exe_q@@QAEXPAXH@Z size=53
// RELOC: 0x26 REL32 _FUN_005973d0
void GrowVec53::SetCount(void* pool, int n) {
    u32 cap = m_cap & 0x3fffffffu;
    if ((int)cap < n) {
        int newCap = cap * 2;
        if (n >= newCap) newCap = n;
        FUN_005973d0(pool, this, newCap, 4);
    }
    m_count = n;
}

struct TlsNode {
    u32 m_pad;  // +0x00
    u16 m_w;    // +0x04
};

struct Pool2A {
    virtual void s0();
    virtual TlsNode* Slot1(u32 x);  // vtable slot +0x04
};
struct TlsBlock2A {
    u8 m_pad[0x2C];  // +0x00
    Pool2A* m_pool;  // +0x2C
};

// FUNCTION: SpinTires.exe 0x00612d30 _FUN_00612d30 size=34
// RELOC: 0x1 DIR32 _g_ExeQ_CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00612d30(u32 x) {
    TlsBlock2A* block = (TlsBlock2A*)TlsGetValue(g_ExeQ_CBA834);
    Pool2A* pool = block->m_pool;
    TlsNode* p = pool->Slot1(x);
    p->m_w = (u16)x;
}

}  // namespace exe_q

extern "C" void __cdecl FUN_008bb3c0(void* a, void* b, void* c);

struct Wrapper39 {
    u8 m_pad[4];  // +0x00
    void* m_4;    // +0x04
    void* m_8;    // +0x08
    void* Forward(void* p);
};
DECOMP_OFFSET_ASSERT(Wrapper39, m_4, 0x04);
DECOMP_OFFSET_ASSERT(Wrapper39, m_8, 0x08);

// FUNCTION: SpinTires.exe 0x00612e70 ?Forward@Wrapper39@@QAEPAXPAX@Z size=39
void* Wrapper39::Forward(void* p) {
    FUN_008bb3c0(m_4, m_8, p);
    return p;
}

struct Pair8CLess {
    u8 m_pad[8];  // +0x00
    s32 m_b;      // +0x08
    s32 m_c;      // +0x0C
};
DECOMP_OFFSET_ASSERT(Pair8CLess, m_b, 0x08);
DECOMP_OFFSET_ASSERT(Pair8CLess, m_c, 0x0C);

// FUNCTION: SpinTires.exe 0x00616770 _FUN_00616770 size=41
extern "C" bool __cdecl FUN_00616770(const Pair8CLess* a, const Pair8CLess* b) {
    return a->m_b < b->m_b || (a->m_b == b->m_b && a->m_c <= b->m_c);
}

namespace exe_q {

struct PushPtr20 {
    void* m_data;  // +0x00
    s32 m_count;   // +0x04
    u32 m_cap;     // +0x08
    void* Push(void* pool);
};

// FUNCTION: SpinTires.exe 0x006162d0 ?Push@PushPtr20@exe_q@@QAEPAXPAX@Z size=50
// RELOC: 0x19 REL32 _FUN_00597460
void* PushPtr20::Push(void* pool) {
    u32 cap = m_cap & 0x3fffffff;
    if (m_count == (int)cap) {
        FUN_00597460(pool, this, 0x20);
    }
    char* slot = (char*)m_data + m_count * 0x20;
    ++m_count;
    return slot;
}

}  // namespace exe_q

namespace exe_q {

struct VecAppend16 {
    char* m_data;  // +0x00
    s32 m_count;   // +0x04
    u32 m_cap;     // +0x08
    void Append(void* pool, const s32* src, int n);
};
DECOMP_OFFSET_ASSERT(VecAppend16, m_count, 0x04);
DECOMP_OFFSET_ASSERT(VecAppend16, m_cap, 0x08);

// FUNCTION: SpinTires.exe 0x00615250 ?Append@VecAppend16@exe_q@@QAEXPAXPBHH@Z size=114
// RELOC: 0x2c REL32 _FUN_005973d0
void VecAppend16::Append(void* pool, const s32* src, int n) {
    s32 newCount = m_count + n;
    u32 cap = m_cap & 0x3fffffffu;
    if ((int)cap < newCount) {
        int nc = cap * 2;
        if (nc <= newCount) nc = newCount;
        FUN_005973d0(pool, this, nc, 16);
    }
    s32* p = (s32*)(m_data + m_count * 16);
    const s32* q = src;
    for (s32 k = n; k > 0; --k) {
        p[0] = q[0]; p[1] = q[1]; p[2] = q[2]; p[3] = q[3];
        p += 4;
        q += 4;
    }
    m_count = newCount;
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
// Second-pass residue (first differing instruction, register/schedule unless
// noted; all are standard-ABI and faithful C++):
//   93.3% ?Copy@PairCopy17    mov edx,[ecx] / mov eax,[esp+4] /
//                             mov ecx,[ecx+4] vs base lea/load order
//   85.5-91.5% ?Push@PushPtr* /  tail inc ecx; mov [esi+4],ecx vs
//   82.6% ?Push@PushPtr112       lea edx,[eax+1]; mov [esi+4],edx
//   83.8-86.4% ?Push@PushWord4*  target leas slot [eax+edx*4] before store
//   96.7% ?Shift@World4F      target fld st(0); fadd [ecx+0x18] vs
//                             flds [ecx+0x18]; fadd st,st(1)
//   87.2% _FUN_00614740       target spills dot temp to [esp] before
//                             faddp st(2); ours uses dead arg slot
//   96.5% ?Copy@Copy135 /     target add ecx,0x48 / add eax,0x30 strength
//   97.5% ?Copy@Copy124       reduction; ours folds displacement
//   81.8% ??0Ctor176          target flds g_C56DC8 kept on x87 stack; ours
//                             spills float local via push ecx
//   Resolved: _FUN_00611b40 (45 B) and _FUN_00616970 (53 B) now MATCH via
//   hoisted locals ordered by field (c-group before b-group / reversed b, c
//   declaration order).
//   79.4% ?Eq@EqEitherOrder   target push edi/pop edi around second-word
//                             compare and merges both success tails
//   91.0% ?SwapErase@Vec16Helper  target sub ecx,eax delta in [ecx+eax]
//                             loop; ours adds ecx,edx
//   65.5% _FUN_006163f0 /     target push esi; lea esi,[eax+edx] vs ours
//   65.4% _FUN_006176c0       add edx,ecx with no esi
//   86.2% ?Copy@VecCopy78     target imul/add [ecx] vs base lea [ecx+eax*4]
//   95.5% _FUN_00611b70       first arg load order (ecx,edx,eax vs eax,ecx,edx)
//   98.4% ?Mask@Vec4Sign      tail mov eax,[esp+0xc]/mov ecx,8 register swap
//   80.4% ?EqFirst3@Vec4EqMask  target uses 4 separate bit registers; ours
//                             accumulates into one
//   70.7% ?Reserve@GrowVec42  target cmp eax,edx vs base cmp edx,eax
//   66.4% ?Forward@Wrapper39  target aligned frame (and esp,-16; sub esp,0xc)
//   81.8% _FUN_00616770       target jl/jg then jl/jle shared tails
//   75.9% ?Append@VecAppend16 target sub ecx,eax delta vs base add ecx,8
//
// Still unclaimed clean leaves in 0x0060..0x0061:
//   0x0060fac0 75B / 0x00610410 61B  fcompp/fnstsw 4-float compare loops
//   0x0060fbc0 47B                    _CIsqrt * sign via fimull
//   0x00610630 51B                    duplicate of documented FindVec shape
//   0x00613a20 83B                    fucomi/fcmovb clamp (unwallable FP idiom,
//                                     PROJECT.md §5.8)
// ---------------------------------------------------------------------------

// === WAVE 31 EXACT-TWIN HARVEST (exe_q) ===
extern "C" s32* __cdecl FUN_005973d0(void* pool, void* self, int n, int elemSize);

struct ResizeFillAlloc_006161a0 {
    u32* m_first;
    u32 m_count;
    u32 m_cap;
    void Resize(void* alloc, int n, const u32* value);
};
DECOMP_OFFSET_ASSERT(ResizeFillAlloc_006161a0, m_count, 0x04);
DECOMP_OFFSET_ASSERT(ResizeFillAlloc_006161a0, m_cap, 0x08);

// FUNCTION: SpinTires.exe 0x006161a0 ?Resize@ResizeFillAlloc_006161a0@@QAEXPAXHPBI@Z size=89
// RELOC: 0x26 REL32 _FUN_005973d0
void ResizeFillAlloc_006161a0::Resize(void* alloc, int n, const u32* value) {
    int cap = m_cap & 0x3fffffff;
    if (cap < n) {
        cap += cap;
        if (n >= cap) cap = n;
        FUN_005973d0(alloc, this, cap, 4);
    }
    int old = m_count;
    int add = n - old;
    u32* dst = m_first + old;
    for (int i = 0; i < add; ++i) dst[i] = *value;
    m_count = n;
}

// ===========================================================================
// Wave 37: Havok hkAabb::overlaps tree query templates (7 functions, 3,320 B)
// ===========================================================================
// FUNCTION: SpinTires.exe 0x006123c0 ??$queryAabbPair10@$00@hk_aabb@@YAHPBUHkAabbQuery@0@PBUHkAabbPair10@0@@Z size=511
template int __cdecl hk_aabb::queryAabbPair10<1>(const hk_aabb::HkAabbQuery*, const hk_aabb::HkAabbPair10*);
// FUNCTION: SpinTires.exe 0x006125e0 ??$queryAabbPair10@$01@hk_aabb@@YAHPBUHkAabbQuery@0@PBUHkAabbPair10@0@@Z size=511
template int __cdecl hk_aabb::queryAabbPair10<2>(const hk_aabb::HkAabbQuery*, const hk_aabb::HkAabbPair10*);
// FUNCTION: SpinTires.exe 0x00612800 ??$queryAabbPair10@$02@hk_aabb@@YAHPBUHkAabbQuery@0@PBUHkAabbPair10@0@@Z size=511
template int __cdecl hk_aabb::queryAabbPair10<3>(const hk_aabb::HkAabbQuery*, const hk_aabb::HkAabbPair10*);
// FUNCTION: SpinTires.exe 0x00617b00 ??$queryAabbPair10@$03@hk_aabb@@YAHPBUHkAabbQuery@0@PBUHkAabbPair10@0@@Z size=511
template int __cdecl hk_aabb::queryAabbPair10<4>(const hk_aabb::HkAabbQuery*, const hk_aabb::HkAabbPair10*);
// FUNCTION: SpinTires.exe 0x00617d20 ??$queryAabbPair10@$04@hk_aabb@@YAHPBUHkAabbQuery@0@PBUHkAabbPair10@0@@Z size=511
template int __cdecl hk_aabb::queryAabbPair10<5>(const hk_aabb::HkAabbQuery*, const hk_aabb::HkAabbPair10*);
// FUNCTION: SpinTires.exe 0x00617f40 ??$queryAabbPair10@$05@hk_aabb@@YAHPBUHkAabbQuery@0@PBUHkAabbPair10@0@@Z size=511
template int __cdecl hk_aabb::queryAabbPair10<6>(const hk_aabb::HkAabbQuery*, const hk_aabb::HkAabbPair10*);

// FUNCTION: SpinTires.exe 0x00611da0 ?overlapsTwo@?$HkAabbTester@$00@hk_aabb@@QBEHPBUHkAabbQuery@2@0@Z size=254
template int hk_aabb::HkAabbTester<1>::overlapsTwo(const hk_aabb::HkAabbQuery*, const hk_aabb::HkAabbQuery*) const;
