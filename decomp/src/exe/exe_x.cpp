#include "exe/exe_x.h"

#include <math.h>

// ---------------------------------------------------------------------------
// External code called from this range (pinned through // RELOC: lines).
// ---------------------------------------------------------------------------
extern "C" int __cdecl FUN_005973d0(void* alloc, void* vec, int cap, int elemSize);

namespace exe_x {

// FUNCTION: SpinTires.exe 0x006e26e0 ?SetF10@BitSpan@exe_x@@QAEXM@Z size=10
void BitSpan::SetF10(float v) {
    m_f10 = v;
}

// FUNCTION: SpinTires.exe 0x006e26f0 ?SetBits@BitSpan@exe_x@@QAEXI@Z size=15
void BitSpan::SetBits(u32 v) {
    m_flags3C = v | 0x3f000000;
}

// FUNCTION: SpinTires.exe 0x006e2700 ?GetBits@BitSpan@exe_x@@QBEIXZ size=9
u32 BitSpan::GetBits() const {
    return m_flags3C & 0xc0ffffff;
}

// FUNCTION: SpinTires.exe 0x006e2710 ?Ptr30@BitSpan@exe_x@@QAEPAEXZ size=4
u8* BitSpan::Ptr30() {
    return (u8*)this + 0x30;
}

// FUNCTION: SpinTires.exe 0x006e2730 ?ShiftIn@BitSpan@exe_x@@QBEII@Z size=27
u32 BitSpan::ShiftIn(u32 v) const {
    return (v & 0x7fffffff) >> (32 - m_bitsB4);
}

// FUNCTION: SpinTires.exe 0x006e2750 ?SignBit@BitSpan@exe_x@@QBEII@Z size=10
u32 BitSpan::SignBit(u32 v) const {
    return v >> 31;
}

// FUNCTION: SpinTires.exe 0x006e2760 ?MaskIn@BitSpan@exe_x@@QBEII@Z size=18
u32 BitSpan::MaskIn(u32 v) const {
    return v & (0xffffffffu >> m_bitsB4);
}

// FUNCTION: SpinTires.exe 0x006e2910 ?Eq@ByteEq@exe_x@@QBEPA_NPA_NE@Z size=18
bool* ByteEq::Eq(bool* out, u8 value) const {
    *out = m_value == value;
    return out;
}

template <int ElemSize, int Tag>
u8* VecT<ElemSize, Tag>::At(int index) {
    return m_first + index * ElemSize;
}

template <int ElemSize, int Tag>
VecT<ElemSize, Tag>* VecT<ElemSize, Tag>::Init() {
    m_first = 0;
    m_count = 0;
    m_cap = 0x80000000;
    return this;
}

template <int ElemSize, int Tag>
int VecT<ElemSize, Tag>::Count() const {
    return m_count;
}

template <int ElemSize, int Tag>
u8* VecT<ElemSize, Tag>::Begin() {
    return m_first;
}

template <int ElemSize, int Tag>
u32 VecT<ElemSize, Tag>::CapMasked() const {
    return m_cap & 0x3fffffff;
}

template <int ElemSize, int Tag>
int VecT<ElemSize, Tag>::Reserve(void* alloc, int count) {
    int cap = m_cap & 0x3fffffff;
    if (cap < count) {
        cap += cap;
        if (count >= cap) {
            cap = count;
        }
        return FUN_005973d0(alloc, this, cap, ElemSize);
    }
    return 0;
}

template <int ElemSize, int Tag>
u32 VecT<ElemSize, Tag>::Get(int index) const {
    return ((u32*)m_first)[index];
}

template <int Tag>
SelfT<Tag>* SelfT<Tag>::Self() {
    return this;
}

template <int Tag>
SelfRetT<Tag>* SelfRetT<Tag>::SelfRet(int unused) {
    return this;
}

template <int ElemSize, int Tag>
VecT<ElemSize, Tag>* VecT<ElemSize, Tag>::Clear() {
    m_first = 0;
    return this;
}

template <int ElemSize, int Tag>
void VecT<ElemSize, Tag>::Assign(u8* first, int count, u32 cap) {
    m_first = first;
    m_count = count;
    m_cap = cap;
}

// FUNCTION: SpinTires.exe 0x006e2e80 ?Set3@Field0C@exe_x@@QAEXXZ size=8
void Field0C::Set3() {
    m_value = 3;
}

// FUNCTION: SpinTires.exe 0x006e2e90 ?GetLast@Wide56@exe_x@@QAEPAEXZ size=4
u8* Wide56::GetLast() {
    return m_last;
}

// FUNCTION: SpinTires.exe 0x006e2ea0 ?At@Wide56@exe_x@@QAEPAEH@Z size=22
u8* Wide56::At(int index) {
    return m_first + index * 56;
}

template <int ElemSize, int Tag>
void VecT<ElemSize, Tag>::ClearCount() {
    m_count = 0;
}

template <int ElemSize, int Tag>
void VecT<ElemSize, Tag>::AssignEx(u8* first, int count, u32 cap, int unused) {
    m_first = first;
    m_count = count;
    m_cap = cap;
}

template <int ElemSize, int Tag>
void VecT<ElemSize, Tag>::AssignKeepCap(u8* first, int count, u32 cap) {
    m_first = first;
    m_count = count;
    m_cap = cap | 0x80000000;
}

// FUNCTION: SpinTires.exe 0x006e2c10 ?Call112@VDispatch@exe_x@@QAEXHH@Z size=18
void VDispatch::Call112(int a, int index) {
    Dispatch(a, index * 112);
}

// FUNCTION: SpinTires.exe 0x006e2c90 ?Call4@VDispatch@exe_x@@QAEXHH@Z size=19
void VDispatch::Call4(int a, int index) {
    Dispatch(a, index * 4);
}

// FUNCTION: SpinTires.exe 0x006e2cf0 ?Call64@VDispatch@exe_x@@QAEXHH@Z size=18
void VDispatch::Call64(int a, int index) {
    Dispatch(a, index * 64);
}

// FUNCTION: SpinTires.exe 0x006e2c50 ?CopyWords@exe_x@@YAXPAGPBGH@Z size=36
void __cdecl CopyWords(u16* dst, const u16* src, int n) {
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
}

// FUNCTION: SpinTires.exe 0x006e30b0 ?ClearWords@exe_x@@YAXPAIH@Z size=35
void __cdecl ClearWords(u32* p, int n) {
    if (n <= 0) {
        return;
    }
    do {
        if (p != 0) {
            *p = 0;
        }
        ++p;
    } while (--n);
}

// Residue: target `<nop>` vs base `mov eax, [esp+0x4]` (register/schedule).
// FUNCTION: SpinTires.exe 0x006e4b80 ?CopyPairs32@exe_x@@YAXPAUPair8@1@HPBU21@@Z size=45
void __cdecl CopyPairs32(Pair8* dst, int n, const Pair8* src) {
    Pair8* d = dst;
    for (int i = 0; i < n; ++i, ++d) {
        if (d != 0) {
            *d = src[i];
        }
    }
}

// FUNCTION: SpinTires.exe 0x006e2b00 ?AddMul0@exe_x@@YAHHHH@Z size=14
int __cdecl AddMul0(int base, int a, int b) {
    return base + a * b;
}

// FUNCTION: SpinTires.exe 0x006e2b10 ?AddMul1@exe_x@@YAHHHH@Z size=14
int __cdecl AddMul1(int base, int a, int b) {
    return base + a * b;
}

// FUNCTION: SpinTires.exe 0x006e2b20 ?AddMul2@exe_x@@YAHHHH@Z size=14
int __cdecl AddMul2(int base, int a, int b) {
    return base + a * b;
}

// FUNCTION: SpinTires.exe 0x006e2b30 ?AddMul3@exe_x@@YAHHHH@Z size=14
int __cdecl AddMul3(int base, int a, int b) {
    return base + a * b;
}

// FUNCTION: SpinTires.exe 0x006e2b80 ?AddMul4@exe_x@@YAHHHH@Z size=14
int __cdecl AddMul4(int base, int a, int b) {
    return base + a * b;
}

// FUNCTION: SpinTires.exe 0x006e2b90 ?AddMul5@exe_x@@YAHHHH@Z size=14
int __cdecl AddMul5(int base, int a, int b) {
    return base + a * b;
}

// FUNCTION: SpinTires.exe 0x006e2ba0 ?AddMul6@exe_x@@YAHHHH@Z size=14
int __cdecl AddMul6(int base, int a, int b) {
    return base + a * b;
}

// FUNCTION: SpinTires.exe 0x006e2bb0 ?AddMul7@exe_x@@YAHHHH@Z size=14
int __cdecl AddMul7(int base, int a, int b) {
    return base + a * b;
}

// Residue: target `<nop>` vs base `xor edx, edx` (register/schedule).
// FUNCTION: SpinTires.exe 0x006e3af0 ?Init@WideRec@exe_x@@QAEPAU12@XZ size=52
WideRec* WideRec::Init() {
    m_b0 = 1;
    m_b1 = 1;
    m_w2 = 0;
    m_d4 = 0;
    m_w8 = 0;
    m_wA = 1;
    m_dC = 0;
    m_d14 = 0;
    m_d18 = 0;
    m_d1C = 0x80000000;
    return this;
}

// Residue: target `push esi` vs base `push edi` (register/schedule).
// FUNCTION: SpinTires.exe 0x006e3b30 ?InitArray@exe_x@@YAXPAUWideRec@1@H@Z size=81
void __cdecl InitArray(WideRec* p, int n) {
    if (n <= 0) {
        return;
    }
    do {
        if (p != 0) {
            p->m_b0 = 1;
            p->m_b1 = 1;
            p->m_w2 = 0;
            p->m_d4 = 0;
            p->m_w8 = 0;
            p->m_wA = 1;
            p->m_dC = 0;
            p->m_d14 = 0;
            p->m_d18 = 0;
            p->m_d1C = 0x80000000;
        }
        ++p;
    } while (--n);
}

// FUNCTION: SpinTires.exe 0x006e3ee0 ?Clear@Tri3@exe_x@@QAEPAU12@XZ size=14
Tri3* Tri3::Clear() {
    m_d40 = 0;
    m_d44 = 0;
    m_d48 = 0;
    return this;
}

// FUNCTION: SpinTires.exe 0x006e4800 ?Eq2@ByteEq@exe_x@@QBEPA_NPA_NE@Z size=18
bool* ByteEq::Eq2(bool* out, u8 value) const {
    *out = m_value == value;
    return out;
}

// FUNCTION: SpinTires.exe 0x006e4820 ?Ne@ByteEq@exe_x@@QBEPA_NPA_NE@Z size=18
bool* ByteEq::Ne(bool* out, u8 value) const {
    *out = m_value != value;
    return out;
}

template <int ElemSize, int Tag>
VecT<ElemSize, Tag>* VecT<ElemSize, Tag>::AssignKeepCapRet(u8* first, int count, u32 cap) {
    m_first = first;
    m_count = count;
    m_cap = cap | 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x006e4880 ?CopyFrom@Quad16Src@exe_x@@QAEPAU12@PAU12@@Z size=31
Quad16Src* Quad16Src::CopyFrom(Quad16Src* src) {
    m_value = src->m_value;
    return this;
}

template <int ElemSize, int Tag>
void VecT<ElemSize, Tag>::Assign2(u8* first, int count, u32 cap) {
    m_first = first;
    m_count = count;
    m_cap = cap;
}

// Residue: target `mov eax, [esp+0x4]` vs base `mov edx, [ecx]` (register/schedule).
// FUNCTION: SpinTires.exe 0x006e4990 ?GetFormatID@CPropertySection@exe_x@@QBEPAUQuad16@2@PAU32@@Z size=29
Quad16* CPropertySection::GetFormatID(Quad16* out) const {
    out->m_d0 = m_formatID.m_d0;
    out->m_d4 = m_formatID.m_d4;
    out->m_d8 = m_formatID.m_d8;
    out->m_dC = m_formatID.m_dC;
    return out;
}

// FUNCTION: SpinTires.exe 0x006e4970 ?SetF18@BitSpan@exe_x@@QAEXM@Z size=10
void BitSpan::SetF18(float v) {
    m_f18 = v;
}

// FUNCTION: SpinTires.exe 0x006e4980 ?GetF18@BitSpan@exe_x@@QBEMXZ size=4
float BitSpan::GetF18() const {
    return m_f18;
}

// FUNCTION: SpinTires.exe 0x006e49b0 ?SetF10b@BitSpan@exe_x@@QAEXM@Z size=10
void BitSpan::SetF10b(float v) {
    m_f10 = v;
}

// FUNCTION: SpinTires.exe 0x006e49c0 ?GetF10@BitSpan@exe_x@@QBEMXZ size=4
float BitSpan::GetF10() const {
    return m_f10;
}

// FUNCTION: SpinTires.exe 0x006e49d0 ?SetF14@BitSpan@exe_x@@QAEXM@Z size=10
void BitSpan::SetF14(float v) {
    m_f14 = v;
}

// FUNCTION: SpinTires.exe 0x006e49e0 ?GetF14@BitSpan@exe_x@@QBEMXZ size=4
float BitSpan::GetF14() const {
    return m_f14;
}

// FUNCTION: SpinTires.exe 0x006e4a40 ?CopyFrom2@Quad16Src@exe_x@@QAEXPAU12@@Z size=29
void Quad16Src::CopyFrom2(Quad16Src* src) {
    m_value = src->m_value;
}

// Residue: target `mov [eax+0x4], ecx` vs base `mov edx, 0x80000000` (register/schedule).
// FUNCTION: SpinTires.exe 0x006e4f50 ?Init@PairBlock@exe_x@@QAEPAU12@I@Z size=46
PairBlock* PairBlock::Init(u32 first) {
    m_first = first;
    m_countA = 0;
    m_capA = 0;
    m_capA2 = 0x80000000;
    m_countB = 0;
    m_capB = 0;
    m_capB2 = 0x80000000;
    m_countC = 0;
    m_size20 = 0x14;
    return this;
}

// FUNCTION: SpinTires.exe 0x006e8c80 ?AndNot@MaskOp@exe_x@@QAEXPBI0@Z size=19
void MaskOp::AndNot(const u32* a, const u32* b) {
    m_value = *a & ~*b;
}

// FUNCTION: SpinTires.exe 0x006e8cd0 ?IsNotEqual@Pair0C@exe_x@@QBEPA_NPA_N@Z size=17
bool* Pair0C::IsNotEqual(bool* out) const {
    *out = m_dC != m_d0;
    return out;
}

// FUNCTION: SpinTires.exe 0x006e8d10 ?Add@exe_x@@YAHHH@Z size=11
int __cdecl Add(int a, int b) {
    return a + b;
}

// FUNCTION: SpinTires.exe 0x006e8d50 ?CopyQuads@exe_x@@YAXPAUQuad16@1@PBU21@H@Z size=55
void __cdecl CopyQuads(Quad16* dst, const Quad16* src, int n) {
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
}

// FUNCTION: SpinTires.exe 0x006ea2b0 ?SetFirst@FirstSetter@exe_x@@QAEPAU12@I@Z size=11
FirstSetter* FirstSetter::SetFirst(u32 v) {
    m_first = v;
    return this;
}

// FUNCTION: SpinTires.exe 0x006eb340 ?At@Stride16@exe_x@@QAEPAEH@Z size=15
u8* Stride16::At(int index) {
    return (u8*)this + (index + 2) * 16;
}

// FUNCTION: SpinTires.exe 0x006eb900 ?SetAt@Stride16Base@exe_x@@QAEXHI@Z size=21
void Stride16Base::SetAt(int index, u32 value) {
    *(u32*)(m_base + (index << 4) + 4) = value;
}

// FUNCTION: SpinTires.exe 0x006e9010 ?Set@FloatField@exe_x@@QAEXPBM@Z size=12
void FloatField::Set(const float* v) {
    m_f0C = *v;
}

// ---------------------------------------------------------------------------
// One-field view instantiations (offset accessors).
// ---------------------------------------------------------------------------
template <int Tag>
void EmptyT<Tag>::Nothing() {
}
template <int Offset, int Tag>
u32 U32Field<Offset, Tag>::Get() const {
    return m_value;
}

template <int Tag>
u32 U32Field0<Tag>::Get() const {
    return m_value;
}

template <int Tag>
void U32Field0<Tag>::Set(u32 v) {
    m_value = v;
}

template <int Offset, int Tag>
u8* PtrField<Offset, Tag>::Get() {
    return (u8*)&m_value;
}

template <int Tag>
int S8At0<Tag>::Get() const {
    return m_value;
}

template <int Field, int Tag>
u32 DerefField<Field, Tag>::Get() const {
    return *(u32*)((u8*)m_ptr + Field);
}

template <int Offset, int Tag>
void Quad16Out<Offset, Tag>::CopyTo(Quad16* out) const {
    *out = m_value;
}

// Residue: target `mov eax, [esp+0x4]` vs base `mov edx, [ecx]` (register/schedule).
// FUNCTION: SpinTires.exe 0x006f59c0 ?CopyTo@Quad16At0@exe_x@@QBEXPAUQuad16@2@@Z size=29
void Quad16At0::CopyTo(Quad16* out) const {
    *out = m_value;
}

// FUNCTION: SpinTires.exe 0x006f5c30 ?CopyPair16From@exe_x@@YAXPAUQuad16@1@PBUPair16@1@@Z size=32
void __cdecl CopyPair16From(Quad16* dst, const Pair16* src) {
    *dst = src->m_d10;
}

// FUNCTION: SpinTires.exe 0x006f5c50 ?CopyPair16To@exe_x@@YAXPAUPair16@1@PBUQuad16@1@@Z size=32
void __cdecl CopyPair16To(Pair16* dst, const Quad16* src) {
    dst->m_d10 = *src;
}


// ---------------------------------------------------------------------------
// Explicit instantiations: one per target function of the VecT family.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x006e2970 ?At@?$VecT@$0DI@$0A@@exe_x@@QAEPAEH@Z size=21
template u8* VecT<56, 0>::At(int);
// FUNCTION: SpinTires.exe 0x006e29a0 ?Init@?$VecT@$0DI@$0A@@exe_x@@QAEPAU12@XZ size=23
template VecT<56, 0>* VecT<56, 0>::Init();
// FUNCTION: SpinTires.exe 0x006e29d0 ?At@?$VecT@$03$0A@@exe_x@@QAEPAEH@Z size=12
template u8* VecT<4, 0>::At(int);
// FUNCTION: SpinTires.exe 0x006e29e0 ?Count@?$VecT@$03$0A@@exe_x@@QBEHXZ size=4
template int VecT<4, 0>::Count() const;
// FUNCTION: SpinTires.exe 0x006e2a00 ?Init@?$VecT@$0EA@$0A@@exe_x@@QAEPAU12@XZ size=23
template VecT<64, 0>* VecT<64, 0>::Init();
// FUNCTION: SpinTires.exe 0x006e2a30 ?At@?$VecT@$0HA@$0A@@exe_x@@QAEPAEH@Z size=12
template u8* VecT<112, 0>::At(int);
// FUNCTION: SpinTires.exe 0x006e2a40 ?Begin@?$VecT@$0EA@$0A@@exe_x@@QAEPAEXZ size=3
template u8* VecT<64, 0>::Begin();
// FUNCTION: SpinTires.exe 0x006e2a60 ?Init@?$VecT@$03$00@exe_x@@QAEPAU12@XZ size=23
template VecT<4, 1>* VecT<4, 1>::Init();
// FUNCTION: SpinTires.exe 0x006e2a90 ?At@?$VecT@$0EA@$0A@@exe_x@@QAEPAEH@Z size=12
template u8* VecT<64, 0>::At(int);
// FUNCTION: SpinTires.exe 0x006e2aa0 ?At@?$VecT@$0EA@$00@exe_x@@QAEPAEH@Z size=12
template u8* VecT<64, 1>::At(int);
// FUNCTION: SpinTires.exe 0x006e2ab0 ?Count@?$VecT@$0EA@$0A@@exe_x@@QBEHXZ size=4
template int VecT<64, 0>::Count() const;
// FUNCTION: SpinTires.exe 0x006e2bc0 ?CapMasked@?$VecT@$07$0A@@exe_x@@QBEIXZ size=9
template u32 VecT<8, 0>::CapMasked() const;
// FUNCTION: SpinTires.exe 0x006e2bd0 ?Reserve@?$VecT@$0HA@$0A@@exe_x@@QAEHPAXH@Z size=49
template int VecT<112, 0>::Reserve(void*, int);
// FUNCTION: SpinTires.exe 0x006e2c80 ?CapMasked@?$VecT@$07$00@exe_x@@QBEIXZ size=9
template u32 VecT<8, 1>::CapMasked() const;
// FUNCTION: SpinTires.exe 0x006e2cb0 ?Clear@?$VecT@$07$01@exe_x@@QAEPAU12@XZ size=9
template VecT<8, 2>* VecT<8, 2>::Clear();
// FUNCTION: SpinTires.exe 0x006e2cc0 ?Assign@?$VecT@$07$02@exe_x@@QAEXPAEHI@Z size=23
template void VecT<8, 3>::Assign(u8*, int, u32);
// FUNCTION: SpinTires.exe 0x006e2ce0 ?CapMasked@?$VecT@$07$03@exe_x@@QBEIXZ size=9
template u32 VecT<8, 4>::CapMasked() const;
// FUNCTION: SpinTires.exe 0x006e2ed0 ?Init@?$VecT@$03$01@exe_x@@QAEPAU12@XZ size=23
template VecT<4, 2>* VecT<4, 2>::Init();
// FUNCTION: SpinTires.exe 0x006e2f00 ?Init@?$VecT@$0EA@$01@exe_x@@QAEPAU12@XZ size=23
template VecT<64, 2>* VecT<64, 2>::Init();
// FUNCTION: SpinTires.exe 0x006e2f30 ?Init@?$VecT@$07$04@exe_x@@QAEPAU12@XZ size=23
template VecT<8, 5>* VecT<8, 5>::Init();
// FUNCTION: SpinTires.exe 0x006e30e0 ?ClearCount@?$VecT@$07$05@exe_x@@QAEXXZ size=8
template void VecT<8, 6>::ClearCount();
// FUNCTION: SpinTires.exe 0x006e30f0 ?AssignEx@?$VecT@$07$06@exe_x@@QAEXPAEHIH@Z size=23
template void VecT<8, 7>::AssignEx(u8*, int, u32, int);
// FUNCTION: SpinTires.exe 0x006e3430 ?AssignKeepCap@?$VecT@$07$07@exe_x@@QAEXPAEHI@Z size=28
template void VecT<8, 8>::AssignKeepCap(u8*, int, u32);
// FUNCTION: SpinTires.exe 0x006e4860 ?AssignKeepCapRet@?$VecT@$07$08@exe_x@@QAEPAU12@PAEHI@Z size=31
template VecT<8, 9>* VecT<8, 9>::AssignKeepCapRet(u8*, int, u32);
// FUNCTION: SpinTires.exe 0x006e48d0 ?AssignKeepCapRet@?$VecT@$07$0BC@@exe_x@@QAEPAU12@PAEHI@Z size=31
template VecT<8, 18>* VecT<8, 18>::AssignKeepCapRet(u8*, int, u32);
// FUNCTION: SpinTires.exe 0x006e48f0 ?AssignEx@?$VecT@$07$0L@@exe_x@@QAEXPAEHIH@Z size=23
template void VecT<8, 11>::AssignEx(u8*, int, u32, int);
// FUNCTION: SpinTires.exe 0x006e4910 ?Assign@?$VecT@$07$09@exe_x@@QAEXPAEHI@Z size=23
template void VecT<8, 10>::Assign(u8*, int, u32);
// FUNCTION: SpinTires.exe 0x006e4a60 ?Init@?$VecT@$07$0P@@exe_x@@QAEPAU12@XZ size=23
template VecT<8, 15>* VecT<8, 15>::Init();
// FUNCTION: SpinTires.exe 0x006e4ab0 ?Init@?$VecT@$07$0BA@@exe_x@@QAEPAU12@XZ size=23
template VecT<8, 16>* VecT<8, 16>::Init();
// FUNCTION: SpinTires.exe 0x006e4b00 ?CapMasked@?$VecT@$07$0N@@exe_x@@QBEIXZ size=9
template u32 VecT<8, 13>::CapMasked() const;
// FUNCTION: SpinTires.exe 0x006e4bb0 ?CapMasked@?$VecT@$07$0O@@exe_x@@QBEIXZ size=9
template u32 VecT<8, 14>::CapMasked() const;
// FUNCTION: SpinTires.exe 0x006e4c30 ?Init@?$VecT@$07$0BB@@exe_x@@QAEPAU12@XZ size=23
template VecT<8, 17>* VecT<8, 17>::Init();
// FUNCTION: SpinTires.exe 0x006e4c50 ?Init@?$VecT@$07$0BD@@exe_x@@QAEPAU12@XZ size=23
template VecT<8, 19>* VecT<8, 19>::Init();
// FUNCTION: SpinTires.exe 0x006e8d20 ?AssignKeepCapRet@?$VecT@$07$0BE@@exe_x@@QAEPAU12@PAEHI@Z size=31
template VecT<8, 20>* VecT<8, 20>::AssignKeepCapRet(u8*, int, u32);
// FUNCTION: SpinTires.exe 0x006e9130 ?AssignKeepCapRet@?$VecT@$07$0BF@@exe_x@@QAEPAU12@PAEHI@Z size=31
template VecT<8, 21>* VecT<8, 21>::AssignKeepCapRet(u8*, int, u32);
// FUNCTION: SpinTires.exe 0x006e9160 ?Init@?$VecT@$07$0BG@@exe_x@@QAEPAU12@XZ size=23
template VecT<8, 22>* VecT<8, 22>::Init();
// FUNCTION: SpinTires.exe 0x006ec3d0 ?At@?$VecT@$03$03@exe_x@@QAEPAEH@Z size=12
template u8* VecT<4, 4>::At(int);
// FUNCTION: SpinTires.exe 0x006ec3e0 ?Init@?$VecT@$07$0BH@@exe_x@@QAEPAU12@XZ size=23
template VecT<8, 23>* VecT<8, 23>::Init();
// FUNCTION: SpinTires.exe 0x006ec410 ?At@?$VecT@$0BA@$0A@@exe_x@@QAEPAEH@Z size=12
template u8* VecT<16, 0>::At(int);
// FUNCTION: SpinTires.exe 0x006ec420 ?Count@?$VecT@$0BA@$0A@@exe_x@@QBEHXZ size=4
template int VecT<16, 0>::Count() const;
// FUNCTION: SpinTires.exe 0x006ec440 ?CapMasked@?$VecT@$0BA@$0A@@exe_x@@QBEIXZ size=9
template u32 VecT<16, 0>::CapMasked() const;

// FUNCTION: SpinTires.exe 0x006e2940 ?SelfRet@?$SelfRetT@$0MI@@exe_x@@QAEPAU12@H@Z size=5
template SelfRetT<200>* SelfRetT<200>::SelfRet(int unused);
// FUNCTION: SpinTires.exe 0x006e2950 ?SelfRet@?$SelfRetT@$0MJ@@exe_x@@QAEPAU12@H@Z size=5
template SelfRetT<201>* SelfRetT<201>::SelfRet(int unused);
// FUNCTION: SpinTires.exe 0x006e2960 ?SelfRet@?$SelfRetT@$0MK@@exe_x@@QAEPAU12@H@Z size=5
template SelfRetT<202>* SelfRetT<202>::SelfRet(int unused);
// FUNCTION: SpinTires.exe 0x006e2990 ?Count@?$VecT@$07$0ML@@exe_x@@QBEHXZ size=4
template int VecT<8, 203>::Count() const;
// FUNCTION: SpinTires.exe 0x006e29f0 ?Begin@?$VecT@$07$0MM@@exe_x@@QAEPAEXZ size=3
template u8* VecT<8, 204>::Begin();
// FUNCTION: SpinTires.exe 0x006e2a50 ?Begin@?$VecT@$07$0MN@@exe_x@@QAEPAEXZ size=3
template u8* VecT<8, 205>::Begin();
// FUNCTION: SpinTires.exe 0x006e2ac0 ?Begin@?$VecT@$07$0MO@@exe_x@@QAEPAEXZ size=3
template u8* VecT<8, 206>::Begin();
// FUNCTION: SpinTires.exe 0x006e2b70 ?Begin@?$VecT@$07$0MP@@exe_x@@QAEPAEXZ size=3
template u8* VecT<8, 207>::Begin();
// FUNCTION: SpinTires.exe 0x006e2ef0 ?SelfRet@?$SelfRetT@$0NA@@exe_x@@QAEPAU12@H@Z size=5
template SelfRetT<208>* SelfRetT<208>::SelfRet(int unused);
// FUNCTION: SpinTires.exe 0x006e2f20 ?SelfRet@?$SelfRetT@$0NB@@exe_x@@QAEPAU12@H@Z size=5
template SelfRetT<209>* SelfRetT<209>::SelfRet(int unused);
// FUNCTION: SpinTires.exe 0x006e2f50 ?SelfRet@?$SelfRetT@$0NC@@exe_x@@QAEPAU12@H@Z size=5
template SelfRetT<210>* SelfRetT<210>::SelfRet(int unused);
// FUNCTION: SpinTires.exe 0x006e3070 ?Reserve@?$VecT@$03$0ND@@exe_x@@QAEHPAXH@Z size=49
template int VecT<4, 211>::Reserve(void*, int);
// FUNCTION: SpinTires.exe 0x006e3110 ?Reserve@?$VecT@$0EA@$0NE@@exe_x@@QAEHPAXH@Z size=49
template int VecT<64, 212>::Reserve(void*, int);
// FUNCTION: SpinTires.exe 0x006e3ec0 ?Self@?$SelfT@$0NF@@exe_x@@QAEPAU12@XZ size=3
template SelfT<213>* SelfT<213>::Self();
// FUNCTION: SpinTires.exe 0x006e3f10 ?Self@?$SelfT@$0NG@@exe_x@@QAEPAU12@XZ size=3
template SelfT<214>* SelfT<214>::Self();
// FUNCTION: SpinTires.exe 0x006e4840 ?Self@?$SelfT@$0NH@@exe_x@@QAEPAU12@XZ size=3
template SelfT<215>* SelfT<215>::Self();
// FUNCTION: SpinTires.exe 0x006e4850 ?Count@?$VecT@$07$0NI@@exe_x@@QBEHXZ size=4
template int VecT<8, 216>::Count() const;
// FUNCTION: SpinTires.exe 0x006e48c0 ?Self@?$SelfT@$0NJ@@exe_x@@QAEPAU12@XZ size=3
template SelfT<217>* SelfT<217>::Self();
// FUNCTION: SpinTires.exe 0x006e4a90 ?Count@?$VecT@$07$0NK@@exe_x@@QBEHXZ size=4
template int VecT<8, 218>::Count() const;
// FUNCTION: SpinTires.exe 0x006e4aa0 ?Begin@?$VecT@$07$0NL@@exe_x@@QAEPAEXZ size=3
template u8* VecT<8, 219>::Begin();
// FUNCTION: SpinTires.exe 0x006e4b10 ?Reserve@?$VecT@$07$0NM@@exe_x@@QAEHPAXH@Z size=49
template int VecT<8, 220>::Reserve(void*, int);
// FUNCTION: SpinTires.exe 0x006e4d70 ?ClearCount@?$VecT@$07$0NN@@exe_x@@QAEXXZ size=8
template void VecT<8, 221>::ClearCount();
// FUNCTION: SpinTires.exe 0x006e4d80 ?ClearCount@?$VecT@$07$0NO@@exe_x@@QAEXXZ size=8
template void VecT<8, 222>::ClearCount();
// FUNCTION: SpinTires.exe 0x006e8ca0 ?Self@?$SelfT@$0NP@@exe_x@@QAEPAU12@XZ size=3
template SelfT<223>* SelfT<223>::Self();
// FUNCTION: SpinTires.exe 0x006e8cc0 ?SelfRet@?$SelfRetT@$0OA@@exe_x@@QAEPAU12@H@Z size=5
template SelfRetT<224>* SelfRetT<224>::SelfRet(int unused);
// FUNCTION: SpinTires.exe 0x006e9150 ?SelfRet@?$SelfRetT@$0OB@@exe_x@@QAEPAU12@H@Z size=5
template SelfRetT<225>* SelfRetT<225>::SelfRet(int unused);
// FUNCTION: SpinTires.exe 0x006eb350 ?Self@?$SelfT@$0OC@@exe_x@@QAEPAU12@XZ size=3
template SelfT<226>* SelfT<226>::Self();
// FUNCTION: SpinTires.exe 0x006ec3c0 ?SelfRet@?$SelfRetT@$0OD@@exe_x@@QAEPAU12@H@Z size=5
template SelfRetT<227>* SelfRetT<227>::SelfRet(int unused);
// FUNCTION: SpinTires.exe 0x006ec470 ?ClearCount@?$VecT@$07$0OE@@exe_x@@QAEXXZ size=8
template void VecT<8, 228>::ClearCount();
// FUNCTION: SpinTires.exe 0x006ec530 ?Count@?$VecT@$07$0OF@@exe_x@@QBEHXZ size=4
template int VecT<8, 229>::Count() const;
// FUNCTION: SpinTires.exe 0x006ec540 ?Get@?$VecT@$03$0OG@@exe_x@@QBEIH@Z size=12
template u32 VecT<4, 230>::Get(int) const;
// FUNCTION: SpinTires.exe 0x006ec550 ?Begin@?$VecT@$07$0OH@@exe_x@@QAEPAEXZ size=3
template u8* VecT<8, 231>::Begin();
// FUNCTION: SpinTires.exe 0x006ec560 ?Init@?$VecT@$07$0OI@@exe_x@@QAEPAU12@XZ size=23
template VecT<8, 232>* VecT<8, 232>::Init();
// FUNCTION: SpinTires.exe 0x006ec580 ?SelfRet@?$SelfRetT@$0OJ@@exe_x@@QAEPAU12@H@Z size=5
template SelfRetT<233>* SelfRetT<233>::SelfRet(int unused);
// FUNCTION: SpinTires.exe 0x006ec590 ?Reserve@?$VecT@$0BA@$0OK@@exe_x@@QAEHPAXH@Z size=49
template int VecT<16, 234>::Reserve(void*, int);
// FUNCTION: SpinTires.exe 0x006eceb0 ?Init@?$VecT@$07$0OL@@exe_x@@QAEPAU12@XZ size=23
template VecT<8, 235>* VecT<8, 235>::Init();
// FUNCTION: SpinTires.exe 0x006f59b0 ?Self@?$SelfT@$0OM@@exe_x@@QAEPAU12@XZ size=3
template SelfT<236>* SelfT<236>::Self();
// FUNCTION: SpinTires.exe 0x006f7470 ?Self@?$SelfT@$0ON@@exe_x@@QAEPAU12@XZ size=3
template SelfT<237>* SelfT<237>::Self();
// FUNCTION: SpinTires.exe 0x006f7490 ?Self@?$SelfT@$0OO@@exe_x@@QAEPAU12@XZ size=3
template SelfT<238>* SelfT<238>::Self();
// FUNCTION: SpinTires.exe 0x006f8d50 ?Init@?$VecT@$07$0OP@@exe_x@@QAEPAU12@XZ size=23
template VecT<8, 239>* VecT<8, 239>::Init();
// FUNCTION: SpinTires.exe 0x006f8d90 ?Count@?$VecT@$07$0PA@@exe_x@@QBEHXZ size=4
template int VecT<8, 240>::Count() const;
// FUNCTION: SpinTires.exe 0x006f8da0 ?CapMasked@?$VecT@$07$0PB@@exe_x@@QBEIXZ size=9
template u32 VecT<8, 241>::CapMasked() const;
// FUNCTION: SpinTires.exe 0x006f8de0 ?ClearCount@?$VecT@$07$0PC@@exe_x@@QAEXXZ size=8
template void VecT<8, 242>::ClearCount();
// FUNCTION: SpinTires.exe 0x006f8e10 ?Self@?$SelfT@$0PD@@exe_x@@QAEPAU12@XZ size=3
template SelfT<243>* SelfT<243>::Self();
// FUNCTION: SpinTires.exe 0x006f8e20 ?Self@?$SelfT@$0PE@@exe_x@@QAEPAU12@XZ size=3
template SelfT<244>* SelfT<244>::Self();
// FUNCTION: SpinTires.exe 0x006f8e30 ?Self@?$SelfT@$0PF@@exe_x@@QAEPAU12@XZ size=3
template SelfT<245>* SelfT<245>::Self();
// FUNCTION: SpinTires.exe 0x006f8eb0 ?Init@?$VecT@$07$0PG@@exe_x@@QAEPAU12@XZ size=23
template VecT<8, 246>* VecT<8, 246>::Init();
// FUNCTION: SpinTires.exe 0x006f90f0 ?Self@?$SelfT@$0PH@@exe_x@@QAEPAU12@XZ size=3
template SelfT<247>* SelfT<247>::Self();
// FUNCTION: SpinTires.exe 0x006fbe20 ?Clear@?$VecT@$07$0PI@@exe_x@@QAEPAU12@XZ size=9
template VecT<8, 248>* VecT<8, 248>::Clear();
// FUNCTION: SpinTires.exe 0x006fbe40 ?Self@?$SelfT@$0PJ@@exe_x@@QAEPAU12@XZ size=3
template SelfT<249>* SelfT<249>::Self();
// FUNCTION: SpinTires.exe 0x006fbe60 ?Self@?$SelfT@$0PK@@exe_x@@QAEPAU12@XZ size=3
template SelfT<250>* SelfT<250>::Self();
// FUNCTION: SpinTires.exe 0x006fbe70 ?Self@?$SelfT@$0PL@@exe_x@@QAEPAU12@XZ size=3
template SelfT<251>* SelfT<251>::Self();
// FUNCTION: SpinTires.exe 0x006fc060 ?Self@?$SelfT@$0PM@@exe_x@@QAEPAU12@XZ size=3
template SelfT<252>* SelfT<252>::Self();
// FUNCTION: SpinTires.exe 0x006fc080 ?Begin@?$VecT@$07$0PN@@exe_x@@QAEPAEXZ size=3
template u8* VecT<8, 253>::Begin();
// FUNCTION: SpinTires.exe 0x006fc090 ?Begin@?$VecT@$07$0PO@@exe_x@@QAEPAEXZ size=3
template u8* VecT<8, 254>::Begin();
// FUNCTION: SpinTires.exe 0x006fc0a0 ?Begin@?$VecT@$07$0PP@@exe_x@@QAEPAEXZ size=3
template u8* VecT<8, 255>::Begin();
// FUNCTION: SpinTires.exe 0x006fc0b0 ?Begin@?$VecT@$07$0BAA@@exe_x@@QAEPAEXZ size=3
template u8* VecT<8, 256>::Begin();
// FUNCTION: SpinTires.exe 0x006fc0c0 ?Begin@?$VecT@$07$0BAB@@exe_x@@QAEPAEXZ size=3
template u8* VecT<8, 257>::Begin();
// FUNCTION: SpinTires.exe 0x006fc0f0 ?At@?$VecT@$03$0BAC@@exe_x@@QAEPAEH@Z size=12
template u8* VecT<4, 258>::At(int);
// FUNCTION: SpinTires.exe 0x006fc100 ?Count@?$VecT@$07$0BAD@@exe_x@@QBEHXZ size=4
template int VecT<8, 259>::Count() const;
// FUNCTION: SpinTires.exe 0x006fc110 ?Begin@?$VecT@$07$0BAE@@exe_x@@QAEPAEXZ size=3
template u8* VecT<8, 260>::Begin();
// FUNCTION: SpinTires.exe 0x006fc130 ?CapMasked@?$VecT@$07$0BAF@@exe_x@@QBEIXZ size=9
template u32 VecT<8, 261>::CapMasked() const;
// FUNCTION: SpinTires.exe 0x006fc140 ?Reserve@?$VecT@$03$0BAG@@exe_x@@QAEHPAXH@Z size=49
template int VecT<4, 262>::Reserve(void*, int);
// FUNCTION: SpinTires.exe 0x006fc1a0 ?Self@?$SelfT@$0BAH@@exe_x@@QAEPAU12@XZ size=3
template SelfT<263>* SelfT<263>::Self();
// FUNCTION: SpinTires.exe 0x006fc3a0 ?Self@?$SelfT@$0BAI@@exe_x@@QAEPAU12@XZ size=3
template SelfT<264>* SelfT<264>::Self();
// FUNCTION: SpinTires.exe 0x006fcf10 ?Init@?$VecT@$07$0BAJ@@exe_x@@QAEPAU12@XZ size=23
template VecT<8, 265>* VecT<8, 265>::Init();
// FUNCTION: SpinTires.exe 0x006fcf50 ?Begin@?$VecT@$07$0BAK@@exe_x@@QAEPAEXZ size=3
template u8* VecT<8, 266>::Begin();
// FUNCTION: SpinTires.exe 0x006fcf60 ?Begin@?$VecT@$07$0BAL@@exe_x@@QAEPAEXZ size=3
template u8* VecT<8, 267>::Begin();
// FUNCTION: SpinTires.exe 0x006fcf70 ?Self@?$SelfT@$0BAM@@exe_x@@QAEPAU12@XZ size=3
template SelfT<268>* SelfT<268>::Self();
// FUNCTION: SpinTires.exe 0x006fcfb0 ?Init@?$VecT@$07$0BAN@@exe_x@@QAEPAU12@XZ size=23
template VecT<8, 269>* VecT<8, 269>::Init();
// FUNCTION: SpinTires.exe 0x006fcfd0 ?At@?$VecT@$03$0BAO@@exe_x@@QAEPAEH@Z size=12
template u8* VecT<4, 270>::At(int);
// FUNCTION: SpinTires.exe 0x006fcfe0 ?Begin@?$VecT@$07$0BAP@@exe_x@@QAEPAEXZ size=3
template u8* VecT<8, 271>::Begin();
// FUNCTION: SpinTires.exe 0x006fd040 ?Self@?$SelfT@$0BBA@@exe_x@@QAEPAU12@XZ size=3
template SelfT<272>* SelfT<272>::Self();
// FUNCTION: SpinTires.exe 0x006fd050 ?ClearCount@?$VecT@$07$0BBB@@exe_x@@QAEXXZ size=8
template void VecT<8, 273>::ClearCount();
// FUNCTION: SpinTires.exe 0x006fd180 ?Init@?$VecT@$07$0BBC@@exe_x@@QAEPAU12@XZ size=23
template VecT<8, 274>* VecT<8, 274>::Init();// VA 0x006e2720
template u8* PtrField<0x20, 300>::Get();
// FUNCTION: SpinTires.exe 0x006eb330 ?Get@?$PtrField@$0CA@$0BCN@@exe_x@@QAEPAEXZ size=4
template u8* PtrField<0x20, 301>::Get();
// FUNCTION: SpinTires.exe 0x006f7480 ?Get@?$PtrField@$0BA@$0BCO@@exe_x@@QAEPAEXZ size=4
template u8* PtrField<0x10, 302>::Get();
// FUNCTION: SpinTires.exe 0x006fbde0 ?Get@?$PtrField@$0BA@$0BCP@@exe_x@@QAEPAEXZ size=4
template u8* PtrField<0x10, 303>::Get();
// FUNCTION: SpinTires.exe 0x006fd1a0 ?Get@?$PtrField@$0M@$0BDA@@exe_x@@QAEPAEXZ size=4
template u8* PtrField<0x0c, 304>::Get();
// FUNCTION: SpinTires.exe 0x006e53d0 ?Get@?$PtrField@$0FE@$0BDB@@exe_x@@QAEPAEXZ size=4
template u8* PtrField<0x54, 305>::Get();
// FUNCTION: SpinTires.exe 0x006e28e0 ?Get@?$S8At0@$0BDC@@exe_x@@QBEHXZ size=4
template int S8At0<306>::Get() const;
// FUNCTION: SpinTires.exe 0x006e28f0 ?Get@?$S8At0@$0BDD@@exe_x@@QBEHXZ size=4
template int S8At0<307>::Get() const;
// FUNCTION: SpinTires.exe 0x006e2900 ?Get@?$S8At0@$0BDE@@exe_x@@QBEHXZ size=4
template int S8At0<308>::Get() const;
// FUNCTION: SpinTires.exe 0x006e2930 ?Get@?$S8At0@$0BDF@@exe_x@@QBEHXZ size=4
template int S8At0<309>::Get() const;
// FUNCTION: SpinTires.exe 0x006e2ec0 ?Get@?$U32Field@$0MI@$0BDG@@exe_x@@QBEIXZ size=7
template u32 U32Field<0xc8, 310>::Get() const;
// FUNCTION: SpinTires.exe 0x006e53a0 ?Get@?$U32Field@$0EM@$0BDH@@exe_x@@QBEIXZ size=4
template u32 U32Field<0x4c, 311>::Get() const;
// FUNCTION: SpinTires.exe 0x006eb7d0 ?Get@?$U32Field@$0M@$0BDI@@exe_x@@QBEIXZ size=4
template u32 U32Field<0x0c, 312>::Get() const;
// FUNCTION: SpinTires.exe 0x006fbf00 ?Get@?$U32Field@$0CAI@$0BDJ@@exe_x@@QBEIXZ size=7
template u32 U32Field<0x208, 313>::Get() const;
// FUNCTION: SpinTires.exe 0x006fc0e0 ?Get@U8At0@exe_x@@QBEEXZ size=3
u8 U8At0::Get() const {
    return m_value;
}
// FUNCTION: SpinTires.exe 0x006e48b0 ?Get@?$DerefField@$03$0BDK@@exe_x@@QBEIXZ size=6
template u32 DerefField<4, 314>::Get() const;
// Residue: target `mov eax, [eax+0x8]` vs base `mov edx, [eax+0x8]` (register/schedule).
// FUNCTION: SpinTires.exe 0x006f8db0 ?Jump2@VObj@exe_x@@QAEXXZ size=7
void VObj::Jump2() {
    Slot2();
}
// Residue: target `mov eax, [eax+0x4]` vs base `mov edx, [eax+0x4]` (register/schedule).
// FUNCTION: SpinTires.exe 0x006e4ae0 ?Call1@VObj@exe_x@@QAEXXZ size=7
void VObj::Call1() {
    Slot1();
}
// Residue: target `mov eax, [eax+0x8]` vs base `mov edx, [eax+0x8]` (register/schedule).
// FUNCTION: SpinTires.exe 0x006e4af0 ?Call2@VObj@exe_x@@QAEXXZ size=7
void VObj::Call2() {
    Slot2();
}
// FUNCTION: SpinTires.exe 0x006e53b0 ?CopyTo@?$Quad16Out@$0DA@$0BDM@@exe_x@@QBEXPAUQuad16@2@@Z size=30
template void Quad16Out<0x30, 316>::CopyTo(Quad16*) const;
// FUNCTION: SpinTires.exe 0x006ea340 ?CopyTo@?$Quad16Out@$0DA@$0BDN@@exe_x@@QBEXPAUQuad16@2@@Z size=30
template void Quad16Out<0x30, 317>::CopyTo(Quad16*) const;
// FUNCTION: SpinTires.exe 0x006eedf0 ?CopyTo@?$Quad16Out@$0CA@$0BDO@@exe_x@@QBEXPAUQuad16@2@@Z size=30
template void Quad16Out<0x20, 318>::CopyTo(Quad16*) const;
// Residue: target `mov eax, [esp+0x4]` vs base `mov edx, [ecx+0x10]` (register/schedule).
// FUNCTION: SpinTires.exe 0x006f59e0 ?CopyTo@?$Quad16Out@$0BA@$0BDP@@exe_x@@QBEXPAUQuad16@2@@Z size=30
template void Quad16Out<0x10, 319>::CopyTo(Quad16*) const;
// FUNCTION: SpinTires.exe 0x006f8d20 ?Set@?$U32Field0@$0BDP@@exe_x@@QAEXI@Z size=9
template void U32Field0<319>::Set(u32);
// FUNCTION: SpinTires.exe 0x006f8d30 ?Set@?$U32Field0@$0BEA@@exe_x@@QAEXI@Z size=9
template void U32Field0<320>::Set(u32);
// FUNCTION: SpinTires.exe 0x006f8d40 ?Set@?$U32Field0@$0BEB@@exe_x@@QAEXI@Z size=9
template void U32Field0<321>::Set(u32);
// FUNCTION: SpinTires.exe 0x006fcf40 ?Set@?$U32Field0@$0BEC@@exe_x@@QAEXI@Z size=9
template void U32Field0<322>::Set(u32);
// FUNCTION: SpinTires.exe 0x006fc070 ?Set@?$U32Field0@$0BED@@exe_x@@QAEXI@Z size=9
template void U32Field0<323>::Set(u32);
// FUNCTION: SpinTires.exe 0x006fbe80 ?Set@?$U32Field0@$0BEE@@exe_x@@QAEXI@Z size=9
template void U32Field0<324>::Set(u32);

// FUNCTION: SpinTires.exe 0x006e29c0 ?Nothing@?$EmptyT@$0BFO@@exe_x@@QAEXXZ size=1
template void EmptyT<350>::Nothing();
// FUNCTION: SpinTires.exe 0x006e2a20 ?Nothing@?$EmptyT@$0BFP@@exe_x@@QAEXXZ size=1
template void EmptyT<351>::Nothing();
// FUNCTION: SpinTires.exe 0x006e2a80 ?Nothing@?$EmptyT@$0BGA@@exe_x@@QAEXXZ size=1
template void EmptyT<352>::Nothing();
// FUNCTION: SpinTires.exe 0x006e2c30 ?Nothing@?$EmptyT@$0BGB@@exe_x@@QAEXXZ size=1
template void EmptyT<353>::Nothing();
// FUNCTION: SpinTires.exe 0x006e2c40 ?Nothing@?$EmptyT@$0BGC@@exe_x@@QAEXXZ size=1
template void EmptyT<354>::Nothing();
// FUNCTION: SpinTires.exe 0x006e3ed0 ?Nothing@?$EmptyT@$0BGD@@exe_x@@QAEXXZ size=1
template void EmptyT<355>::Nothing();
// FUNCTION: SpinTires.exe 0x006e3ef0 ?Nothing@?$EmptyT@$0BGE@@exe_x@@QAEXXZ size=1
template void EmptyT<356>::Nothing();
// FUNCTION: SpinTires.exe 0x006e3f00 ?Nothing@?$EmptyT@$0BGF@@exe_x@@QAEXXZ size=1
template void EmptyT<357>::Nothing();
// FUNCTION: SpinTires.exe 0x006e3f20 ?Nothing@?$EmptyT@$0BGG@@exe_x@@QAEXXZ size=1
template void EmptyT<358>::Nothing();
// FUNCTION: SpinTires.exe 0x006e4a80 ?Nothing@?$EmptyT@$0BGH@@exe_x@@QAEXXZ size=1
template void EmptyT<359>::Nothing();
// FUNCTION: SpinTires.exe 0x006e4ad0 ?Nothing@?$EmptyT@$0BGI@@exe_x@@QAEXXZ size=1
template void EmptyT<360>::Nothing();
// FUNCTION: SpinTires.exe 0x006e4b70 ?Nothing@?$EmptyT@$0BGJ@@exe_x@@QAEXXZ size=1
template void EmptyT<361>::Nothing();
// FUNCTION: SpinTires.exe 0x006e4be0 ?Nothing@?$EmptyT@$0BGK@@exe_x@@QAEXXZ size=1
template void EmptyT<362>::Nothing();
// FUNCTION: SpinTires.exe 0x006ec400 ?Nothing@?$EmptyT@$0BGL@@exe_x@@QAEXXZ size=1
template void EmptyT<363>::Nothing();
// FUNCTION: SpinTires.exe 0x006ec450 ?Nothing@?$EmptyT@$0BGM@@exe_x@@QAEXXZ size=1
template void EmptyT<364>::Nothing();
// FUNCTION: SpinTires.exe 0x006ec460 ?Nothing@?$EmptyT@$0BGN@@exe_x@@QAEXXZ size=1
template void EmptyT<365>::Nothing();
// FUNCTION: SpinTires.exe 0x006ecf00 ?Nothing@?$EmptyT@$0BGO@@exe_x@@QAEXXZ size=1
template void EmptyT<366>::Nothing();
// FUNCTION: SpinTires.exe 0x006ecf10 ?Nothing@?$EmptyT@$0BGP@@exe_x@@QAEXXZ size=1
template void EmptyT<367>::Nothing();
// FUNCTION: SpinTires.exe 0x006ecf20 ?Nothing@?$EmptyT@$0BHA@@exe_x@@QAEXXZ size=1
template void EmptyT<368>::Nothing();
// FUNCTION: SpinTires.exe 0x006f7680 ?Nothing@?$EmptyT@$0BHB@@exe_x@@QAEXXZ size=1
template void EmptyT<369>::Nothing();
// FUNCTION: SpinTires.exe 0x006f8d70 ?Nothing@?$EmptyT@$0BHC@@exe_x@@QAEXXZ size=1
template void EmptyT<370>::Nothing();
// FUNCTION: SpinTires.exe 0x006f8dc0 ?Nothing@?$EmptyT@$0BHD@@exe_x@@QAEXXZ size=1
template void EmptyT<371>::Nothing();
// FUNCTION: SpinTires.exe 0x006f8dd0 ?Nothing@?$EmptyT@$0BHE@@exe_x@@QAEXXZ size=1
template void EmptyT<372>::Nothing();
// FUNCTION: SpinTires.exe 0x006f9120 ?Nothing@?$EmptyT@$0BHF@@exe_x@@QAEXXZ size=1
template void EmptyT<373>::Nothing();
// FUNCTION: SpinTires.exe 0x006f9170 ?Nothing@?$EmptyT@$0BHG@@exe_x@@QAEXXZ size=1
template void EmptyT<374>::Nothing();
// FUNCTION: SpinTires.exe 0x006fc180 ?Nothing@?$EmptyT@$0BHH@@exe_x@@QAEXXZ size=1
template void EmptyT<375>::Nothing();
// FUNCTION: SpinTires.exe 0x006fc190 ?Nothing@?$EmptyT@$0BHI@@exe_x@@QAEXXZ size=1
template void EmptyT<376>::Nothing();
// FUNCTION: SpinTires.exe 0x006fcf30 ?Nothing@?$EmptyT@$0BHJ@@exe_x@@QAEXXZ size=1
template void EmptyT<377>::Nothing();
// FUNCTION: SpinTires.exe 0x006eedd0 ?AbsRound@exe_x@@YAMM@Z size=15
float __cdecl AbsRound(float x) {
    x = fabsf(x);
    return x;
}


// ---------------------------------------------------------------------------
// Not reconstructed (documented residue).
//
// This unit covers 263 of the 709 functions in 0x006e0000..0x006fffff
// (245 MATCH). The rest of the range is either large non-leaf code or one of
// the following walled families:
//
// x87 min/max selects (FUCOMI + FCMOV, never emitted by MSVC 9.0 SP1 from
// C++ - see PROJECT.md 5.8): 0x006e3f30, 0x006e3f50, 0x006ea2c0, 0x006ea2e0,
//   0x006eb7e0, 0x006eb800, 0x006ed0c0, 0x006ed0e0, 0x006eed50, 0x006eed70,
//   0x006f4280, 0x006f42a0, 0x006fd1c0, 0x006fd1e0. Body:
//     push ecx; flds [esp+8]; flds [esp+0xc]; fucomi st,st(1);
//     fcmovnb st,st(1); fstps [esp]; fstp st(0); flds [esp]; pop ecx; ret
//
// x87-convention CRT wrappers (the float argument/result travels in st(0),
// not on the stack, so the call site pushes nothing: `flds [esp+4];
// call _CIsqrt; fstps [esp+4]; flds [esp+4]; ret`). No standard C++ ABI can
// express this in single-TU .obj mode: 0x006eed90, 0x006eedb0.
//
// LTCG custom-register input (reads edx before any write): 0x006eee10
//   (`mov al,[esp+4]; mov cl,5; imul cl; movzwl dx,edx; mov ecx,eax; shr edx,cl;
//     and edx,0x1f; mov eax,edx; ret`).
//
// Near misses kept for reference (differ only in register assignment or
// instruction scheduling, never in structure):
//   0x006e4b80  CopyPairs32       70.5%  target folds src/dst into a single
//                                        base + delta induction variable;
//                                        this build keeps both pointers.
//   0x006e3af0  WideRec::Init     71.0%  store order (target: w8,wA,b0,b1,w2,
//                                        dC,d4,d14,d18,d1C).
//   0x006e3b30  InitArray         71.2%  same field-store scheduling inside
//                                        the loop.
//   0x006e4990  GetFormatID       82.8%  target loads the out pointer before
//                                        this->m_formatID (eax vs edx order).
//   0x006f59c0  Quad16At0::CopyTo 82.8%  same out-pointer hoist.
//   0x006f59e0  Quad16Out<0x10>   92.6%  same out-pointer hoist.
//   0x006e4f50  PairBlock::Init   91.4%  target materialises 0x80000000 after
//                                        the first two zero stores.
//   0x006e4ae0  VObj::Call1       96.7%  target tail-jumps through eax
//   0x006e4af0  VObj::Call2       96.7%  (`mov eax,[eax+4]; jmp eax`); this
//   0x006f8db0  VObj::Jump2      96.7%  build colours it edx.
// ---------------------------------------------------------------------------

} // namespace exe_x
