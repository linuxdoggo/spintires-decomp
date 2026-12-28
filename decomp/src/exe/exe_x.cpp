#include "exe/exe_x.h"

#include <math.h>

// ---------------------------------------------------------------------------
// External code called from this range (pinned through // RELOC: lines).
// ---------------------------------------------------------------------------
extern "C" int __cdecl FUN_005973d0(void* alloc, void* vec, int cap, int elemSize);
extern "C" void __fastcall FUN_00595340(void* p);
extern "C" void __fastcall FUN_005953e0(void* p);

namespace exe_x {

extern "C" Alloc g_x_c9d034;   // SpinTires.exe 0x00c9d034
extern "C" Alloc g_x_c9d02c;   // SpinTires.exe 0x00c9d02c
extern "C" unsigned long g_x_cba834; // SpinTires.exe 0x00cba834 (TLS slot)
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

template <int HolderOff>
static inline TlsHolder* TlsAt() {
    TlsCtx* ctx = (TlsCtx*)TlsGetValue(g_x_cba834);
    return *(TlsHolder**)((u8*)ctx + HolderOff);
}

template <int HolderOff, int Tag>
void __cdecl TlsCall1(u32 a) {
    TlsHolder* h = TlsAt<HolderOff>();
    h->m_vt->slot4(h, a);
}

template <int HolderOff, int Tag>
void __cdecl TlsCall2(u32 a, u32 b) {
    TlsHolder* h = TlsAt<HolderOff>();
    h->m_vt->slot8(h, a, b);
}

template <int HolderOff, int Imm, int Tag>
void __cdecl TlsCallImm(u32 a) {
    if (a) {
        TlsHolder* h = TlsAt<HolderOff>();
        h->m_vt->slot8(h, a, Imm);
    }
}

template <int HolderOff, int Tag>
void __cdecl TlsCallWord(const u16* p) {
    TlsHolder* h = TlsAt<HolderOff>();
    void (__thiscall *fn)(void*, u32, u32) = h->m_vt->slot8;
    u16 w = p[2];
    fn(h, (u32)p, w);
}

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
// Explicit __thiscall slot dispatch (vtable slot 2 at +0x08).
// FUNCTION: SpinTires.exe 0x006f8db0 ?Jump2@VObj@exe_x@@QAEHXZ size=7
int VObj::Jump2() {
    typedef int (__thiscall *Fn)(VObj*);
    void** const vt = *reinterpret_cast<void***>(this);
    Fn fn = (Fn)vt[2];
    return fn(this);
}
// Explicit __thiscall slot dispatch (vtable slot 1 at +0x04).
// FUNCTION: SpinTires.exe 0x006e4ae0 ?Call1@VObj@exe_x@@QAEHXZ size=7
int VObj::Call1() {
    typedef int (__thiscall *Fn)(VObj*);
    void** const vt = *reinterpret_cast<void***>(this);
    Fn fn = (Fn)vt[1];
    return fn(this);
}
// Explicit __thiscall slot dispatch (vtable slot 2 at +0x08).
// FUNCTION: SpinTires.exe 0x006e4af0 ?Call2@VObj@exe_x@@QAEHXZ size=7
int VObj::Call2() {
    typedef int (__thiscall *Fn)(VObj*);
    void** const vt = *reinterpret_cast<void***>(this);
    Fn fn = (Fn)vt[2];
    return fn(this);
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
// Small accessors.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x006e2720 ?Ptr20@BitSpan@exe_x@@QAEPAEXZ size=4
u8* BitSpan::Ptr20() {
    return (u8*)this + 0x20;
}

// FUNCTION: SpinTires.exe 0x006f2020 ?SetVal@FloatField@exe_x@@QAEXM@Z size=10
void FloatField::SetVal(float v) {
    m_f0C = v;
}

// FUNCTION: SpinTires.exe 0x006e48a0 ?Get@FloatField@exe_x@@QBEMXZ size=4
float FloatField::Get() const {
    return m_f0C;
}

// FUNCTION: SpinTires.exe 0x006e8cb0 ?Get@Table4@exe_x@@QBEIH@Z size=10
u32 Table4::Get(int index) const {
    return m_table[index];
}

// ---------------------------------------------------------------------------
// Constant-address getters.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x006e8cf0 ?GetBecf80@exe_x@@YAPAIXZ size=6
u32* __cdecl GetBecf80() {
    return (u32*)0x00becf80;
}

// FUNCTION: SpinTires.exe 0x006e8d00 ?GetC14f30@exe_x@@YAPAIXZ size=6
u32* __cdecl GetC14f30() {
    return (u32*)0x00c14f30;
}

// ---------------------------------------------------------------------------
// Trivial returns and empty bodies.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x006ea070 ?Const70@exe_x@@YGHHH@Z size=8
int __stdcall Const70(int a, int b) {
    return 0x70;
}

// FUNCTION: SpinTires.exe 0x006ea240 ?LastArg7@exe_x@@YGHHHHHHHH@Z size=7
int __stdcall LastArg7(int a, int b, int c, int d, int e, int f, int g) {
    return g;
}

// FUNCTION: SpinTires.exe 0x006ea360 ?Const2@exe_x@@YGHXZ size=6
int __stdcall Const2() {
    return 2;
}

// FUNCTION: SpinTires.exe 0x006ed110 ?Empty8@exe_x@@YGXHH@Z size=3
void __stdcall Empty8(int a, int b) {
}

// FUNCTION: SpinTires.exe 0x006f7420 ?Empty4@exe_x@@YGXH@Z size=3
void __stdcall Empty4(int a) {
}

// FUNCTION: SpinTires.exe 0x006f7440 ?Empty4b@exe_x@@YGXH@Z size=3
void __stdcall Empty4b(int a) {
}

// FUNCTION: SpinTires.exe 0x006f7450 ?Empty4c@exe_x@@YGXH@Z size=3
void __stdcall Empty4c(int a) {
}

// FUNCTION: SpinTires.exe 0x006f7460 ?Empty4d@exe_x@@YGXH@Z size=3
void __stdcall Empty4d(int a) {
}

// FUNCTION: SpinTires.exe 0x006ed840 ?Const1@exe_x@@YGHXZ size=6
int __stdcall Const1() {
    return 1;
}

// FUNCTION: SpinTires.exe 0x006f7430 ?EmptyC@exe_x@@YGXHHH@Z size=3
void __stdcall EmptyC(int a, int b, int c) {
}

// FUNCTION: SpinTires.exe 0x006f7690 ?Third@exe_x@@YAHHHH@Z size=5
int __cdecl Third(int a, int b, int c) {
    return c;
}

// FUNCTION: SpinTires.exe 0x006f7810 ?AbsF@exe_x@@YAMM@Z size=15
float __cdecl AbsF(float x) {
    x = fabsf(x);
    return x;
}

// FUNCTION: SpinTires.exe 0x006fbe90 ?Identity@exe_x@@YAHH@Z size=5
int __cdecl Identity(int x) {
    return x;
}

// FUNCTION: SpinTires.exe 0x006fbea0 ?Plus10@exe_x@@YAHH@Z size=8
int __cdecl Plus10(int x) {
    return x + 0x10;
}

// FUNCTION: SpinTires.exe 0x006fbe10 ?Const1F0@exe_x@@YAHXZ size=6
int __cdecl Const1F0() {
    return 0x1F0;
}

// ---------------------------------------------------------------------------
// Single-field record accessors.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x006f7800 ?SetByte@BigRecord@exe_x@@QAEXE@Z size=13
void BigRecord::SetByte(u8 v) {
    m_b1EC3 = v;
}

// FUNCTION: SpinTires.exe 0x006ef2a0 ?ScaledCount@StrideRec@exe_x@@QBEHXZ size=9
int StrideRec::ScaledCount() const {
    return (m_n17 + 1) * 3;
}

// FUNCTION: SpinTires.exe 0x006f8d80 ?At8@At8Base@exe_x@@QAEPAEH@Z size=12
u8* At8Base::At8(int index) {
    return m_base + index * 8;
}

// FUNCTION: SpinTires.exe 0x006fbe30 ?Init@PairPtr@exe_x@@QAEPAIXZ size=15
u32* PairPtr::Init() {
    m_a = (u32*)((u8*)this + 0x408);
    m_b = (u32*)((u8*)this + 8);
    return m_a;
}

// FUNCTION: SpinTires.exe 0x006fbe50 ?SetFirst@PairPtr@exe_x@@QAEPAU12@I@Z size=11
PairPtr* PairPtr::SetFirst(u32 v) {
    m_a = (u32*)v;
    return this;
}

// FUNCTION: SpinTires.exe 0x006fbeb0 ?SetMinusOne@PairPtr@exe_x@@QAEPAU12@XZ size=16
PairPtr* PairPtr::SetMinusOne() {
    m_a = (u32*)-1;
    m_b = (u32*)-1;
    return this;
}

// FUNCTION: SpinTires.exe 0x006fbef0 ?Sync@Ex204@exe_x@@QAEXXZ size=15
void Ex204::Sync() {
    m_d208 = *m_d204;
}

// FUNCTION: SpinTires.exe 0x006fbf40 ?Advance@Ex204@exe_x@@QAEXXZ size=8
void Ex204::Advance() {
    m_d204 += 1;
}

// ---------------------------------------------------------------------------
// 0x50-byte element array accessors.
// ---------------------------------------------------------------------------
template <int Field, int Tag>
u32 Big50<Field, Tag>::At(int index) const {
    return *(const u32*)((const u8*)this + Field + index * 0x50);
}

// FUNCTION: SpinTires.exe 0x006fbdf0 ?At@OffsetAt@exe_x@@QAEPAEXZ size=7
u8* OffsetAt::At() {
    return (u8*)this + m_off + 0x10;
}

// FUNCTION: SpinTires.exe 0x006fbe00 ?Ptr@Ptr200@exe_x@@QAEPAEXZ size=7
u8* Ptr200::Ptr() {
    return (u8*)this + 0x200;
}

// ---------------------------------------------------------------------------
// Out-pointer field reads.
// ---------------------------------------------------------------------------
template <int Field, int Tag>
u32* OutField<Field, Tag>::Get(u32* out) const {
    *out = m_value;
    return out;
}

template <int Tag>
u32* OutField<0, Tag>::Get(u32* out) const {
    *out = m_value;
    return out;
}

// ---------------------------------------------------------------------------
// Four-float vector helpers.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x006f5a30 ?CopyQuad@exe_x@@YAXPAUQuad16@1@PBU21@@Z size=31
void __cdecl CopyQuad(Quad16* dst, const Quad16* src) {
    *dst = *src;
}

// FUNCTION: SpinTires.exe 0x006f5a70 ?Zero4@exe_x@@YAXPAM@Z size=18
void __cdecl Zero4(float* p) {
    p[0] = 0.0f;
    p[1] = 0.0f;
    p[2] = 0.0f;
    p[3] = 0.0f;
}

// FUNCTION: SpinTires.exe 0x006f5a90 ?Vec4Sub@exe_x@@YAXPAMPBM1@Z size=46
void __cdecl Vec4Sub(float* dst, const float* a, const float* b) {
    dst[0] = a[0] - b[0];
    dst[1] = a[1] - b[1];
    dst[2] = a[2] - b[2];
    dst[3] = a[3] - b[3];
}

// FUNCTION: SpinTires.exe 0x006f5b10 ?Vec4AddTo@exe_x@@YAXPAMPBM@Z size=42
void __cdecl Vec4AddTo(float* dst, const float* src) {
    dst[0] += src[0];
    dst[1] += src[1];
    dst[2] += src[2];
    dst[3] += src[3];
}

// FUNCTION: SpinTires.exe 0x006f5b40 ?Vec4Mul@exe_x@@YAXPAMPBM1@Z size=46
void __cdecl Vec4Mul(float* dst, const float* a, const float* b) {
    dst[0] = a[0] * b[0];
    dst[1] = a[1] * b[1];
    dst[2] = a[2] * b[2];
    dst[3] = a[3] * b[3];
}

// ---------------------------------------------------------------------------
// Float setters through a pointer argument.
// ---------------------------------------------------------------------------
template <int Field, int Tag>
void FloatIn<Field, Tag>::Set(const float* v) {
    m_f = *v;
}

template <int Tag>
void FloatIn<0, Tag>::Set(const float* v) {
    m_f = *v;
}

// FUNCTION: SpinTires.exe 0x006fbcc0 ?At@?$Big50@$0BGLA@$0BCM@@exe_x@@QBEIH@Z size=20
template u32 Big50<0x16b0, 300>::At(int) const;
// FUNCTION: SpinTires.exe 0x006fbce0 ?At@?$Big50@$0BGLE@$0BCN@@exe_x@@QBEIH@Z size=20
template u32 Big50<0x16b4, 301>::At(int) const;
// FUNCTION: SpinTires.exe 0x006fbd00 ?At@?$Big50@$0BGLI@$0BCO@@exe_x@@QBEIH@Z size=20
template u32 Big50<0x16b8, 302>::At(int) const;
// FUNCTION: SpinTires.exe 0x006fbd20 ?At@?$Big50@$0BGNI@$0BCP@@exe_x@@QBEIH@Z size=20
template u32 Big50<0x16d8, 303>::At(int) const;
// FUNCTION: SpinTires.exe 0x006fbd40 ?At@?$Big50@$0BGNE@$0BDA@@exe_x@@QBEIH@Z size=20
template u32 Big50<0x16d4, 304>::At(int) const;
// FUNCTION: SpinTires.exe 0x006fbd60 ?At@?$Big50@$0BGPA@$0BDB@@exe_x@@QBEIH@Z size=20
template u32 Big50<0x16f0, 305>::At(int) const;
// FUNCTION: SpinTires.exe 0x006fbdc0 ?At@?$Big50@$0BGMI@$0BDC@@exe_x@@QBEIH@Z size=20
template u32 Big50<0x16c8, 306>::At(int) const;
// FUNCTION: SpinTires.exe 0x006f5a00 ?Get@?$OutField@$0A@$0BDG@@exe_x@@QBEPAIPAI@Z size=11
template u32* OutField<0x00, 310>::Get(u32*) const;
// FUNCTION: SpinTires.exe 0x006f5a10 ?Get@?$OutField@$03$0BDH@@exe_x@@QBEPAIPAI@Z size=12
template u32* OutField<0x04, 311>::Get(u32*) const;
// FUNCTION: SpinTires.exe 0x006f5a20 ?Get@?$OutField@$07$0BDI@@exe_x@@QBEPAIPAI@Z size=12
template u32* OutField<0x08, 312>::Get(u32*) const;
// FUNCTION: SpinTires.exe 0x006f5ca0 ?Set@?$FloatIn@$0A@$0BEA@@exe_x@@QAEXPBM@Z size=11
template void FloatIn<0x00, 320>::Set(const float*);
// FUNCTION: SpinTires.exe 0x006f5cb0 ?Set@?$FloatIn@$03$0BEB@@exe_x@@QAEXPBM@Z size=12
template void FloatIn<0x04, 321>::Set(const float*);
// FUNCTION: SpinTires.exe 0x006f5cc0 ?Set@?$FloatIn@$07$0BEC@@exe_x@@QAEXPBM@Z size=12
template void FloatIn<0x08, 322>::Set(const float*);

// ---------------------------------------------------------------------------
// Counting record, global readers and small setters.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x006ec760 ?Remaining@Count16@exe_x@@QBEHXZ size=10
int Count16::Remaining() const {
    return m_countC - m_w16;
}

// FUNCTION: SpinTires.exe 0x006fc050 ?Add8@Addr408@exe_x@@QAEXXZ size=8
void Addr408::Add8() {
    m_d408 += 8;
}

// FUNCTION: SpinTires.exe 0x006f9100 ?GetGlobalInt@exe_x@@YAHXZ size=6
int __cdecl GetGlobalInt() {
    return *(int*)0x00cc0ccc;
}

// FUNCTION: SpinTires.exe 0x006f9110 ?IsGlobalOne@exe_x@@YAEXZ size=11
u8 __cdecl IsGlobalOne() {
    return *(int*)0x00cc0ccc == 1;
}

// FUNCTION: SpinTires.exe 0x006fc120 ?Add2@exe_x@@YAHHH@Z size=11
int __cdecl Add2(int a, int b) {
    return b + a;
}

// FUNCTION: SpinTires.exe 0x006fc7f0 ?Set@SetIntC@exe_x@@QAEXH@Z size=10
void SetIntC::Set(int v) {
    m_dC = v;
}

// FUNCTION: SpinTires.exe 0x006fc0d0 ?Set@SetByte0@exe_x@@QAEPAU12@E@Z size=11
SetByte0* SetByte0::Set(u8 v) {
    m_b0 = v;
    return this;
}

// FUNCTION: SpinTires.exe 0x006ed100 ?Ptr@Ptr16@exe_x@@QAEPAEXZ size=11
u8* Ptr16::Ptr() {
    return this ? (u8*)this + 0x10 : 0;
}

// FUNCTION: SpinTires.exe 0x006ecf80 ?Lock@LockObj@exe_x@@QAEXXZ size=11
void LockObj::Lock() {
    EnterCriticalSection(m_cs);
}

// FUNCTION: SpinTires.exe 0x006ecf90 ?Unlock@LockObj@exe_x@@QAEXXZ size=11
void LockObj::Unlock() {
    LeaveCriticalSection(m_cs);
}

template <int Field, int Tag>
void FloatValIn<Field, Tag>::SetVal(float v) {
    m_f = v;
}

template <int Field, int Tag>
ClearAt<Field, Tag>* ClearAt<Field, Tag>::Clear() {
    m_d = 0;
    return this;
}

// FUNCTION: SpinTires.exe 0x006f8fb0 ?SetVal@?$FloatValIn@$0M@$0BEK@@exe_x@@QAEXM@Z size=10
template void FloatValIn<0x0C, 330>::SetVal(float);
// FUNCTION: SpinTires.exe 0x006f8fc0 ?Clear@?$ClearAt@$07$0BEL@@exe_x@@QAEPAU12@XZ size=10
template ClearAt<0x08, 331>* ClearAt<0x08, 331>::Clear();
// FUNCTION: SpinTires.exe 0x006fc1b0 ?Clear@?$ClearAt@$07$0BEM@@exe_x@@QAEPAU12@XZ size=10
template ClearAt<0x08, 332>* ClearAt<0x08, 332>::Clear();
// FUNCTION: SpinTires.exe 0x006fc390 ?Clear@?$ClearAt@$07$0BEN@@exe_x@@QAEPAU12@XZ size=10
template ClearAt<0x08, 333>* ClearAt<0x08, 333>::Clear();

// ---------------------------------------------------------------------------
// More small accessors, array helpers and math wrappers.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x006f7620 ?Get@FloatOut1C@exe_x@@QBEXPAM@Z size=12
void FloatOut1C::Get(float* out) const {
    *out = m_f1C;
}

// FUNCTION: SpinTires.exe 0x006f7630 ?Init1@VtableInit@exe_x@@QAEPAU12@XZ size=18
VtableInit* VtableInit::Init1() {
    m_w6 = 1;
    m_p0 = 0x00bf7ef8;
    return this;
}

// FUNCTION: SpinTires.exe 0x006f7650 ?Init2@VtableInit@exe_x@@QAEPAU12@XZ size=18
VtableInit* VtableInit::Init2() {
    m_w6 = 1;
    m_p0 = 0x00bf7f08;
    return this;
}

// FUNCTION: SpinTires.exe 0x006f7670 ?SetZeroRet@exe_x@@YAHHPAEH@Z size=12
int __cdecl SetZeroRet(int a, u8* p, int c) {
    *p = 0;
    return c;
}

// FUNCTION: SpinTires.exe 0x006fc240 ?AssignFrom@PairAssign@exe_x@@QAEXPBUPair8@2@@Z size=12
void PairAssign::AssignFrom(const Pair8* src) {
    m_value.m_a = src->m_b;
}

// FUNCTION: SpinTires.exe 0x006fc2e0 ?CopyTo@PairAssign@exe_x@@QBEXPAUPair8@2@@Z size=17
void PairAssign::CopyTo(Pair8* out) const {
    out->m_b = m_value.m_b;
    out->m_a = m_value.m_a;
}

// FUNCTION: SpinTires.exe 0x006eb8d0 ?Get@Base16@exe_x@@QBEIHH@Z size=16
u32 Base16::Get(int index, int unused) const {
    return *(const u32*)(m_base + index * 16);
}

// FUNCTION: SpinTires.exe 0x006eb8e0 ?Get4@Base16@exe_x@@QBEIH@Z size=17
u32 Base16::Get4(int index) const {
    return *(const u32*)(m_base + index * 16 + 4);
}

// FUNCTION: SpinTires.exe 0x006e8d40 ?IsZero@ZeroAt4@exe_x@@QBEPA_NPA_N@Z size=16
bool* ZeroAt4::IsZero(bool* out) const {
    *out = m_d4 == 0;
    return out;
}

// FUNCTION: SpinTires.exe 0x006fc210 ?Equals@CmpAt0@exe_x@@QBE_NPBU12@@Z size=19
bool CmpAt0::Equals(const CmpAt0* o) const {
    return m_d0 == o->m_d4;
}

// FUNCTION: SpinTires.exe 0x006fc230 ?Greater@CmpAt0@exe_x@@QBEHPBU12@@Z size=16
int CmpAt0::Greater(const CmpAt0* o) const {
    return m_d0 > o->m_d4;
}

// FUNCTION: SpinTires.exe 0x006fd1b0 ?Less@CmpAt4@exe_x@@QBEHPBU12@@Z size=15
int CmpAt4::Less(const CmpAt4* o) const {
    return m_d0 < o->m_d0;
}

// FUNCTION: SpinTires.exe 0x006fc250 ?Fill@FillD0@exe_x@@QBEXPAUPair8@2@@Z size=18
void FillD0::Fill(Pair8* out) const {
    out->m_a = (u32)-1;
    out->m_b = m_d0;
}

// FUNCTION: SpinTires.exe 0x006ed7b0 ?Zero4Out8@exe_x@@YGXPAM0@Z size=20
void __stdcall Zero4Out8(float* unused, float* p) {
    p[0] = 0.0f;
    p[1] = 0.0f;
    p[2] = 0.0f;
    p[3] = 0.0f;
}

// FUNCTION: SpinTires.exe 0x006ed800 ?Zero4Out4@exe_x@@YGXPAM@Z size=20
void __stdcall Zero4Out4(float* p) {
    p[0] = 0.0f;
    p[1] = 0.0f;
    p[2] = 0.0f;
    p[3] = 0.0f;
}

// FUNCTION: SpinTires.exe 0x006ed820 ?Zero4Out4b@exe_x@@YGXPAM@Z size=20
void __stdcall Zero4Out4b(float* p) {
    p[0] = 0.0f;
    p[1] = 0.0f;
    p[2] = 0.0f;
    p[3] = 0.0f;
}

// FUNCTION: SpinTires.exe 0x006ece60 ?Swap32@exe_x@@YAXPAI0@Z size=19
void __cdecl Swap32(u32* a, u32* b) {
    u32 t = *a;
    *a = *b;
    *b = t;
}

// FUNCTION: SpinTires.exe 0x006fcfa0 ?Second2@exe_x@@YAHHH@Z size=5
int __cdecl Second2(int a, int b) {
    return b;
}

// FUNCTION: SpinTires.exe 0x006e5390 ?AbsF2@exe_x@@YAMM@Z size=15
float __cdecl AbsF2(float x) {
    x = fabsf(x);
    return x;
}

// FUNCTION: SpinTires.exe 0x006f4300 ?AbsF3@exe_x@@YAMM@Z size=15
float __cdecl AbsF3(float x) {
    x = fabsf(x);
    return x;
}

// FUNCTION: SpinTires.exe 0x006f4310 ?SinF@exe_x@@YAMM@Z size=18
float __cdecl SinF(float x) {
    x = sinf(x);
    return x;
}

// FUNCTION: SpinTires.exe 0x006f4330 ?CosF@exe_x@@YAMM@Z size=18
float __cdecl CosF(float x) {
    x = cosf(x);
    return x;
}

// FUNCTION: SpinTires.exe 0x006e5350 ?SqrtF@exe_x@@YAMM@Z size=18
float __cdecl SqrtF(float x) {
    x = sqrtf(x);
    return x;
}

// FUNCTION: SpinTires.exe 0x006ea300 ?SqrtF2@exe_x@@YAMM@Z size=18
float __cdecl SqrtF2(float x) {
    x = sqrtf(x);
    return x;
}

// FUNCTION: SpinTires.exe 0x006ed790 ?SqrtF3@exe_x@@YAMM@Z size=18
float __cdecl SqrtF3(float x) {
    x = sqrtf(x);
    return x;
}


// FUNCTION: SpinTires.exe 0x006f42c0 ?SqrtF4@exe_x@@YAMM@Z size=18
float __cdecl SqrtF4(float x) {
    x = sqrtf(x);
    return x;
}

// FUNCTION: SpinTires.exe 0x006fd200 ?SqrtF5@exe_x@@YAMM@Z size=18
float __cdecl SqrtF5(float x) {
    x = sqrtf(x);
    return x;
}

// FUNCTION: SpinTires.exe 0x006f1fb0 ?At@At16@exe_x@@QAEPAEH@Z size=15
u8* At16::At(int index) {
    return (u8*)this + (index + 2) * 16;
}

// FUNCTION: SpinTires.exe 0x006ec480 ?Call16@VDispatch@exe_x@@QAEXHH@Z size=18
void VDispatch::Call16(int a, int index) {
    Dispatch(a, index * 16);
}

// FUNCTION: SpinTires.exe 0x006e4b50 ?Call8@VDispatch@exe_x@@QAEXHH@Z size=21
void VDispatch::Call8(int a, int index) {
    Dispatch(a, index * 8);
}

// FUNCTION: SpinTires.exe 0x006e4bc0 ?Call8b@VDispatch@exe_x@@QAEXHH@Z size=21
void VDispatch::Call8b(int a, int index) {
    Dispatch(a, index * 8);
}

// FUNCTION: SpinTires.exe 0x006f8df0 ?Call8c@VDispatch@exe_x@@QAEXHH@Z size=21
void VDispatch::Call8c(int a, int index) {
    Dispatch(a, index * 8);
}

// FUNCTION: SpinTires.exe 0x006fcf80 ?Call4b@VDispatch@exe_x@@QAEXHH@Z size=19
void VDispatch::Call4b(int a, int index) {
    Dispatch(a, index * 4);
}

// ---------------------------------------------------------------------------
// 16-byte block moves and eight-float vector helpers.
// ---------------------------------------------------------------------------





// FUNCTION: SpinTires.exe 0x006f5c00 ?QuadIndex@exe_x@@YAXPAUQuad16@1@PBU21@H@Z size=38
void __cdecl QuadIndex(Quad16* dst, const Quad16* src, int index) {
    *dst = src[index];
}

// FUNCTION: SpinTires.exe 0x006f5d50 ?QuadDup2@exe_x@@YAXPAUQuad16@1@PBU21@@Z size=54
void __cdecl QuadDup2(Quad16* dst, const Quad16* src) {
    dst[0] = src[0];
    dst[1] = src[0];
}

// FUNCTION: SpinTires.exe 0x006f5d90 ?QuadPair@exe_x@@YAXPAUQuad16@1@PBU21@@Z size=60
void __cdecl QuadPair(Quad16* dst, const Quad16* src) {
    dst[0] = src[0];
    dst[1] = src[1];
}

// FUNCTION: SpinTires.exe 0x006f5cd0 ?QuadShiftDown@exe_x@@YAXPAUQuad16@1@PBU21@@Z size=61
void __cdecl QuadShiftDown(Quad16* dst, const Quad16* src) {
    dst[0] = src[1];
    dst[1] = src[2];
}

// FUNCTION: SpinTires.exe 0x006f5d10 ?QuadShiftUp@exe_x@@YAXPAUQuad16@1@PBU21@@Z size=61
void __cdecl QuadShiftUp(Quad16* dst, const Quad16* src) {
    dst[1] = src[0];
    dst[2] = src[1];
}

// FUNCTION: SpinTires.exe 0x006f5dd0 ?Zero8@exe_x@@YAXPAM@Z size=30
void __cdecl Zero8(float* p) {
    p[0] = 0.0f;
    p[1] = 0.0f;
    p[2] = 0.0f;
    p[3] = 0.0f;
    p[4] = 0.0f;
    p[5] = 0.0f;
    p[6] = 0.0f;
    p[7] = 0.0f;
}

// FUNCTION: SpinTires.exe 0x006f5df0 ?Vec8AddTo@exe_x@@YAXPAMPBM@Z size=77
void __cdecl Vec8AddTo(float* dst, const float* src) {
    dst[0] += src[0];
    dst[1] += src[1];
    dst[2] += src[2];
    dst[3] += src[3];
    dst[4] += src[0];
    dst[5] += src[1];
    dst[6] += src[2];
    dst[7] += src[3];
}

// FUNCTION: SpinTires.exe 0x006f5e40 ?Vec8Sub@exe_x@@YAXPAMPBM1@Z size=82
void __cdecl Vec8Sub(float* dst, const float* a, const float* b) {
    dst[0] = a[0] - b[0];
    dst[1] = a[1] - b[1];
    dst[2] = a[2] - b[2];
    dst[3] = a[3] - b[3];
    dst[4] = a[4] - b[4];
    dst[5] = a[5] - b[5];
    dst[6] = a[6] - b[6];
    dst[7] = a[7] - b[7];
}

// FUNCTION: SpinTires.exe 0x006f5ea0 ?Vec8Mul@exe_x@@YAXPAMPBM1@Z size=81
void __cdecl Vec8Mul(float* dst, const float* a, const float* b) {
    dst[0] = a[0] * b[0];
    dst[1] = a[1] * b[1];
    dst[2] = a[2] * b[2];
    dst[3] = a[3] * b[3];
    dst[4] = a[4] * b[0];
    dst[5] = a[5] * b[1];
    dst[6] = a[6] * b[2];
    dst[7] = a[7] * b[3];
}
template <int DstOff, int SrcOff, int Tag>
void __cdecl QuadMove(Quad16* dst, const Quad16* src) {
    *dst = *src;
}
// FUNCTION: SpinTires.exe 0x006f5a50 ??$QuadMove@$0A@$0A@$0BFF@@exe_x@@YAXPAUQuad16@0@PBU10@@Z size=31
template void __cdecl QuadMove<0x00, 0x00, 341>(Quad16*, const Quad16*);

// ---------------------------------------------------------------------------
// Reference-counted pointer assignment / clear helpers.
// ---------------------------------------------------------------------------
template <int Tag>
void RefPtrT<Tag>::Clear() {
    void* p = m_ptr;
    if (p) {
        FUN_005953e0(p);
    }
    m_ptr = 0;
}

template <int Tag>
RefPtrT<Tag>* RefPtrT<Tag>::Assign(RefPtrT<Tag>* src) {
    if (src->m_ptr) {
        FUN_00595340(src->m_ptr);
    }
    m_ptr = src->m_ptr;
    return this;
}

template <int Tag>
void RefPtrT<Tag>::Set(void* p) {
    if (p) {
        FUN_00595340(p);
    }
    if (m_ptr) {
        FUN_005953e0(m_ptr);
    }
    m_ptr = p;
}

template <int Tag>
void RefPtrT<Tag>::SetBranch(RefPtrT<Tag>* src) {
    if (src->m_ptr) {
        FUN_00595340(src->m_ptr);
    }
    if (m_ptr) {
        FUN_005953e0(m_ptr);
        m_ptr = src->m_ptr;
    } else {
        m_ptr = src->m_ptr;
    }
}

// FUNCTION: SpinTires.exe 0x006e2d30 ?Clear@?$RefPtrT@$0A@@exe_x@@QAEXXZ size=22
// RELOC: 0xa REL32 @FUN_005953e0@4
template void RefPtrT<0>::Clear();
// FUNCTION: SpinTires.exe 0x006e2d10 ?Assign@?$RefPtrT@$00@exe_x@@QAEPAU12@PAU12@@Z size=30
// RELOC: 0xf REL32 @FUN_00595340@4
template RefPtrT<1>* RefPtrT<1>::Assign(RefPtrT<1>*);
// FUNCTION: SpinTires.exe 0x006e2b40 ?Set@?$RefPtrT@$01@exe_x@@QAEXPAX@Z size=37
// RELOC: 0xf REL32 @FUN_00595340@4
// RELOC: 0x1a REL32 @FUN_005953e0@4
template void RefPtrT<2>::Set(void*);
// FUNCTION: SpinTires.exe 0x006e2d50 ?SetBranch@?$RefPtrT@$0ML@@exe_x@@QAEXPAU12@@Z size=48
// RELOC: 0xf REL32 @FUN_00595340@4
// RELOC: 0x1a REL32 @FUN_005953e0@4
template void RefPtrT<203>::SetBranch(RefPtrT<203>*);

// ---------------------------------------------------------------------------
// Reference-counted pointer array clear loops.
// ---------------------------------------------------------------------------
template <int Tag>
void RefVecT<Tag>::Clear() {
    void** base = m_first;
    int i = m_count - 1;
    if (i >= 0) {
        do {
            void* p = base[i];
            if (p) {
                FUN_005953e0(p);
            }
            base[i] = 0;
        } while (--i >= 0);
    }
    m_count = 0;
}

// FUNCTION: SpinTires.exe 0x006e36d0 ?Clear@?$RefVecT@$0NC@@exe_x@@QAEXXZ size=52
// RELOC: 0x18 REL32 @FUN_005953e0@4
template void RefVecT<210>::Clear();

template <int Tag>
void RefVecT<Tag>::ClearAndRelease(Alloc* alloc) {
    void** base = m_first;
    int i = m_count - 1;
    if (i >= 0) {
        do {
            void* p = base[i];
            if (p) {
                FUN_005953e0(p);
            }
            base[i] = 0;
        } while (--i >= 0);
    }
    m_count = 0;
    u32 cap = m_cap;
    if ((cap & 0x80000000u) == 0) {
        alloc->Free(m_first, (cap & 0x3fffffff) * 4);
    }
    m_cap = 0x80000000;
    m_first = 0;
}

template <int Tag>
void RefVecT<Tag>::ClearAndReleaseGlobal() {
    void** base = m_first;
    int i = m_count - 1;
    if (i >= 0) {
        do {
            void* p = base[i];
            if (p) {
                FUN_005953e0(p);
            }
            base[i] = 0;
        } while (--i >= 0);
    }
    m_count = 0;
    u32 cap = m_cap;
    if ((cap & 0x80000000u) == 0) {
        Alloc* alloc = &g_x_c9d034;
        alloc->Free(m_first, (cap & 0x3fffffff) * 4);
    }
    m_cap = 0x80000000;
    m_first = 0;
}
// FUNCTION: SpinTires.exe 0x006e3830 ?ClearAndRelease@?$RefVecT@$0ND@@exe_x@@QAEXPAUAlloc@2@@Z size=99
// RELOC: 0x18 REL32 @FUN_005953e0@4
template void RefVecT<211>::ClearAndRelease(Alloc*);
// FUNCTION: SpinTires.exe 0x006ed120 ?EmptyStdcall4@exe_x@@YGXH@Z size=3
void __stdcall EmptyStdcall4(int a) {
}

// FUNCTION: SpinTires.exe 0x006e3580 ?ReleaseRefArray@exe_x@@YAXPAPAXH@Z size=44
// RELOC: 0x18 REL32 @FUN_005953e0@4
void __cdecl ReleaseRefArray(void** p, int n) {
    int i = n - 1;
    if (i >= 0) {
        do {
            void* q = p[i];
            if (q) {
                FUN_005953e0(q);
            }
            p[i] = 0;
        } while (--i >= 0);
    }
}


// FUNCTION: SpinTires.exe 0x006e3150 ?AssignRefArray@exe_x@@YAXPAPAX0H@Z size=63
// RELOC: 0x1f REL32 @FUN_00595340@4
// RELOC: 0x2a REL32 @FUN_005953e0@4
void __cdecl AssignRefArray(void** dst, void** src, int n) {
    for (int i = 0; i < n; ++i) {
        void* q = src[i];
        if (q) {
            FUN_00595340(q);
        }
        if (dst[i]) {
            FUN_005953e0(dst[i]);
        }
        dst[i] = src[i];
    }
}

// FUNCTION: SpinTires.exe 0x006e3a10 ?ClearAndReleaseGlobal@?$RefVecT@$0NE@@exe_x@@QAEXXZ size=102
// RELOC: 0x18 REL32 @FUN_005953e0@4
// RELOC: 0x3e DIR32 _g_x_c9d034
// RELOC: 0x53 DIR32 _g_x_c9d034
template void RefVecT<212>::ClearAndReleaseGlobal();
// FUNCTION: SpinTires.exe 0x006e3a80 ?ClearAndReleaseGlobal@?$RefVecT@$0NF@@exe_x@@QAEXXZ size=102
// RELOC: 0x18 REL32 @FUN_005953e0@4
// RELOC: 0x3e DIR32 _g_x_c9d034
// RELOC: 0x53 DIR32 _g_x_c9d034
template void RefVecT<213>::ClearAndReleaseGlobal();

// FUNCTION: SpinTires.exe 0x006e1bd0 ?ClearAndReleaseGlobal@RefVec14@exe_x@@QAEXXZ size=104
// RELOC: 0x18 REL32 @FUN_005953e0@4
// RELOC: 0x3e DIR32 _g_x_c9d034
// RELOC: 0x54 DIR32 _g_x_c9d034
void RefVec14::ClearAndReleaseGlobal() {
    void** base = m_first;
    int i = m_count - 1;
    if (i >= 0) {
        do {
            void* p = base[i];
            if (p) {
                FUN_005953e0(p);
            }
            base[i] = 0;
        } while (--i >= 0);
    }
    m_count = 0;
    u32 cap = m_cap;
    if ((cap & 0x80000000u) == 0) {
        Alloc* alloc = &g_x_c9d034;
        u32 n = cap & 0x3fffffff;
        n += n;
        n += n;
        alloc->Free(m_first, n);
    }
    m_cap = 0x80000000;
    m_first = 0;
}

// ---------------------------------------------------------------------------
// Vector release / capacity helpers.
// ---------------------------------------------------------------------------
template <int ElemSize, int Tag>
void VecT<ElemSize, Tag>::Release(Alloc* alloc) {
    m_count = 0;
    u32 cap = m_cap;
    if ((cap & 0x80000000u) == 0) {
        alloc->Free(m_first, (cap & 0x3fffffff) * ElemSize);
    }
    u32* capView = &m_cap;
    u8** firstView = &m_first;
    *capView = 0x80000000;
    *firstView = 0;
}

template <int ElemSize, int Tag>
void VecT<ElemSize, Tag>::ReleaseGlobal() {
    Release(&g_x_c9d034);
}

template <int ElemSize, int Tag>
void VecT<ElemSize, Tag>::ReleaseGlobal2() {
    Release(&g_x_c9d02c);
}


// FUNCTION: SpinTires.exe 0x006e33f0 ?Release@?$VecT@$0HA@$0BJA@@exe_x@@QAEXPAUAlloc@2@@Z size=57
template void VecT<112, 400>::Release(Alloc*);
// FUNCTION: SpinTires.exe 0x006e3500 ?ReleaseGlobal@?$VecT@$0HA@$0BJB@@exe_x@@QAEXXZ size=60
template void VecT<112, 401>::ReleaseGlobal();
// RELOC: 0x13 DIR32 _g_x_c9d034
// RELOC: 0x27 DIR32 _g_x_c9d034
// FUNCTION: SpinTires.exe 0x006e3540 ?ReleaseGlobal@?$VecT@$0HA@$0BJC@@exe_x@@QAEXXZ size=60
template void VecT<112, 402>::ReleaseGlobal();
// RELOC: 0x13 DIR32 _g_x_c9d034
// RELOC: 0x27 DIR32 _g_x_c9d034
// FUNCTION: SpinTires.exe 0x006e4db0 ?Release@?$VecT@$07$0BJD@@exe_x@@QAEXPAUAlloc@2@@Z size=60
template void VecT<8, 403>::Release(Alloc*);
// FUNCTION: SpinTires.exe 0x006e4df0 ?Release@?$VecT@$07$0BJE@@exe_x@@QAEXPAUAlloc@2@@Z size=60
template void VecT<8, 404>::Release(Alloc*);
// FUNCTION: SpinTires.exe 0x006e4e50 ?ReleaseGlobal@?$VecT@$07$0BJF@@exe_x@@QAEXXZ size=63
template void VecT<8, 405>::ReleaseGlobal();
// RELOC: 0x13 DIR32 _g_x_c9d034
// RELOC: 0x2a DIR32 _g_x_c9d034
// FUNCTION: SpinTires.exe 0x006e4e90 ?ReleaseGlobal@?$VecT@$07$0BJG@@exe_x@@QAEXXZ size=63
template void VecT<8, 406>::ReleaseGlobal();
// RELOC: 0x13 DIR32 _g_x_c9d034
// RELOC: 0x2a DIR32 _g_x_c9d034
// FUNCTION: SpinTires.exe 0x006e4ed0 ?ReleaseGlobal@?$VecT@$07$0BJH@@exe_x@@QAEXXZ size=63
template void VecT<8, 407>::ReleaseGlobal();
// RELOC: 0x13 DIR32 _g_x_c9d034
// RELOC: 0x2a DIR32 _g_x_c9d034
// FUNCTION: SpinTires.exe 0x006e4f10 ?ReleaseGlobal@?$VecT@$07$0BJI@@exe_x@@QAEXXZ size=63
template void VecT<8, 408>::ReleaseGlobal();
// RELOC: 0x13 DIR32 _g_x_c9d034
// RELOC: 0x2a DIR32 _g_x_c9d034
// FUNCTION: SpinTires.exe 0x006e9f00 ?ReleaseGlobal2@?$VecT@$0BA@$0BJJ@@exe_x@@QAEXXZ size=60
template void VecT<16, 409>::ReleaseGlobal2();
// RELOC: 0x13 DIR32 _g_x_c9d02c
// RELOC: 0x27 DIR32 _g_x_c9d02c
// FUNCTION: SpinTires.exe 0x006ea030 ?ReleaseGlobal2@?$VecT@$0BA@$0BJK@@exe_x@@QAEXXZ size=60
template void VecT<16, 410>::ReleaseGlobal2();
// RELOC: 0x13 DIR32 _g_x_c9d02c
// RELOC: 0x27 DIR32 _g_x_c9d02c
// FUNCTION: SpinTires.exe 0x006ec610 ?Release@?$VecT@$0BA@$0BJL@@exe_x@@QAEXPAUAlloc@2@@Z size=57
template void VecT<16, 411>::Release(Alloc*);
// FUNCTION: SpinTires.exe 0x006ec6d0 ?ReleaseGlobal@?$VecT@$0BA@$0BJM@@exe_x@@QAEXXZ size=60
template void VecT<16, 412>::ReleaseGlobal();
// RELOC: 0x13 DIR32 _g_x_c9d034
// RELOC: 0x27 DIR32 _g_x_c9d034
// FUNCTION: SpinTires.exe 0x006ec710 ?ReleaseGlobal@?$VecT@$0BA@$0BJN@@exe_x@@QAEXXZ size=60
template void VecT<16, 413>::ReleaseGlobal();
// RELOC: 0x13 DIR32 _g_x_c9d034
// RELOC: 0x27 DIR32 _g_x_c9d034
// FUNCTION: SpinTires.exe 0x006f8f70 ?Release@?$VecT@$07$0BJO@@exe_x@@QAEXPAUAlloc@2@@Z size=60
template void VecT<8, 414>::Release(Alloc*);
// FUNCTION: SpinTires.exe 0x006f9000 ?ReleaseGlobal@?$VecT@$07$0BJP@@exe_x@@QAEXXZ size=63
template void VecT<8, 415>::ReleaseGlobal();
// RELOC: 0x13 DIR32 _g_x_c9d034
// RELOC: 0x2a DIR32 _g_x_c9d034
// FUNCTION: SpinTires.exe 0x006f9040 ?ReleaseGlobal@?$VecT@$07$0BKA@@exe_x@@QAEXXZ size=63
template void VecT<8, 416>::ReleaseGlobal();
// RELOC: 0x13 DIR32 _g_x_c9d034
// RELOC: 0x2a DIR32 _g_x_c9d034
// FUNCTION: SpinTires.exe 0x006fd0c0 ?Release@?$VecT@$03$0BKB@@exe_x@@QAEXPAUAlloc@2@@Z size=58
template void VecT<4, 417>::Release(Alloc*);
// FUNCTION: SpinTires.exe 0x006fd100 ?ReleaseGlobal@?$VecT@$03$0BKC@@exe_x@@QAEXXZ size=61
template void VecT<4, 418>::ReleaseGlobal();
// RELOC: 0x13 DIR32 _g_x_c9d034
// RELOC: 0x28 DIR32 _g_x_c9d034
// FUNCTION: SpinTires.exe 0x006fd140 ?ReleaseGlobal@?$VecT@$03$0BKD@@exe_x@@QAEXXZ size=61
template void VecT<4, 419>::ReleaseGlobal();
// RELOC: 0x13 DIR32 _g_x_c9d034
// RELOC: 0x28 DIR32 _g_x_c9d034

// FUNCTION: SpinTires.exe 0x006e4c70 ??$TlsCall1@$0CI@$0BJA@@exe_x@@YAXI@Z size=28
// RELOC: 0x1 DIR32 _g_x_cba834
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
template void __cdecl TlsCall1<0x28, 400>(u32);
// FUNCTION: SpinTires.exe 0x006e4c90 ??$TlsCall2@$0CI@$0BJB@@exe_x@@YAXII@Z size=33
// RELOC: 0x1 DIR32 _g_x_cba834
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
template void __cdecl TlsCall2<0x28, 401>(u32, u32);
// FUNCTION: SpinTires.exe 0x006e31d0 ??$TlsCallImm@$0CM@$03$0BJC@@exe_x@@YAXI@Z size=36
// RELOC: 0xa DIR32 _g_x_cba834
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
template void __cdecl TlsCallImm<0x2c, 4, 402>(u32);
// FUNCTION: SpinTires.exe 0x006ed050 ??$TlsCallWord@$0CM@$0BJD@@exe_x@@YAXPBG@Z size=35
// RELOC: 0x1 DIR32 _g_x_cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void __cdecl TlsCallWord<0x2c, 403>(const u16*);
// FUNCTION: SpinTires.exe 0x006fc1c0 ??$TlsCall1@$0CM@$0BJE@@exe_x@@YAXI@Z size=28
// RELOC: 0x1 DIR32 _g_x_cba834
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
template void __cdecl TlsCall1<0x2c, 404>(u32);
// FUNCTION: SpinTires.exe 0x006f8ed0 ??$TlsCall2@$0DA@$0BJF@@exe_x@@YAXII@Z size=33
// RELOC: 0x1 DIR32 _g_x_cba834
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
template void __cdecl TlsCall2<0x30, 405>(u32, u32);
// FUNCTION: SpinTires.exe 0x006fc1e0 ??$TlsCallImm@$0CM@$0CAA@$0BJG@@exe_x@@YAXI@Z size=39
// RELOC: 0xa DIR32 _g_x_cba834
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
template void __cdecl TlsCallImm<0x2c, 0x200, 406>(u32);
// FUNCTION: SpinTires.exe 0x006f9080 ??$TlsCallWord@$0CM@$0BJH@@exe_x@@YAXPBG@Z size=35
// RELOC: 0x1 DIR32 _g_x_cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void __cdecl TlsCallWord<0x2c, 407>(const u16*);


// ---------------------------------------------------------------------------
// Three-dword swap family.
// ---------------------------------------------------------------------------
// Three-dword swap family.
// ---------------------------------------------------------------------------

template <int Tag>
void Triple12T<Tag>::Swap(Triple12T* o) {
    u32 a = m_a;
    m_a = o->m_a;
    o->m_a = a;
    u32 b = m_b;
    m_b = o->m_b;
    o->m_b = b;
    u32 c = m_c;
    m_c = o->m_c;
    o->m_c = c;
}


// FUNCTION: SpinTires.exe 0x006ecda0 ?Swap@?$Triple12T@$0BKE@@exe_x@@QAEXPAU12@@Z size=41
template void Triple12T<420>::Swap(Triple12T*);
// FUNCTION: SpinTires.exe 0x006ecdd0 ?Swap@?$Triple12T@$0BKF@@exe_x@@QAEXPAU12@@Z size=41
template void Triple12T<421>::Swap(Triple12T*);
// FUNCTION: SpinTires.exe 0x006ece00 ?Swap@?$Triple12T@$0BKG@@exe_x@@QAEXPAU12@@Z size=41
template void Triple12T<422>::Swap(Triple12T*);
// FUNCTION: SpinTires.exe 0x006ece30 ?Swap@?$Triple12T@$0BKH@@exe_x@@QAEXPAU12@@Z size=41
template void Triple12T<423>::Swap(Triple12T*);


// FUNCTION: SpinTires.exe 0x006f6190 ?CopyRec48@exe_x@@YAXPAURec48@1@PBU21@@Z size=77
void __cdecl CopyRec48(Rec48* dst, const Rec48* src) {
    Quad16* q = (Quad16*)dst;
    const Quad16* s = (const Quad16*)src;
    q[0] = s[0];
    q[1] = s[0];
    q[2] = s[0];
}

// ---------------------------------------------------------------------------
// Vector capacity growth / append families.
// ---------------------------------------------------------------------------
template <int ElemSize, int Tag>
void VecT<ElemSize, Tag>::GrowCount(Alloc* alloc, int count) {
    int cap = m_cap & 0x3fffffff;
    if (cap < count) {
        cap += cap;
        if (count >= cap) {
            cap = count;
        }
        FUN_005973d0(alloc, this, cap, ElemSize);
    }
    m_count = count;
}

template <int ElemSize, int Tag>
void VecT<ElemSize, Tag>::GrowCountGlobal(int count) {
    GrowCount(&g_x_c9d034, count);
}

template <int ElemSize, int Tag>
int VecT<ElemSize, Tag>::ReserveRetGlobal(int count) {
    int cap = m_cap & 0x3fffffff;
    if (cap < count) {
        cap += cap;
        if (count >= cap) {
            cap = count;
        }
        return FUN_005973d0(&g_x_c9d034, this, cap, ElemSize);
    }
    return 0;
}

template <int ElemSize, int Tag>
u8* VecT<ElemSize, Tag>::Append(Alloc* alloc, int n) {
    int old = m_count;
    int want = old + n;
    int cap = m_cap & 0x3fffffff;
    if (cap < want) {
        cap += cap;
        if (want >= cap) {
            cap = want;
        }
        FUN_005973d0(alloc, this, cap, ElemSize);
    }
    m_count += n;
    return m_first + old * ElemSize;
}

template <int ElemSize, int Tag>
u8* VecT<ElemSize, Tag>::AppendGlobal(int n) {
    return Append(&g_x_c9d034, n);
}

template <int ElemSize, int Tag>
u8* VecT<ElemSize, Tag>::AppendZero(Alloc* alloc, int n) {
    int old = m_count;
    int want = old + n;
    int cap = m_cap & 0x3fffffff;
    if (cap < want) {
        cap += cap;
        if (want >= cap) {
            cap = want;
        }
        FUN_005973d0(alloc, this, cap, ElemSize);
    }
    u32* p = (u32*)m_first + old;
    if (n > 0) {
        int i = n;
        do {
            if (p) {
                *p = 0;
            }
            ++p;
        } while (--i != 0);
    }
    m_count += n;
    return (u8*)((u32*)m_first + old);
}

template <int ElemSize, int Tag>
u8* VecT<ElemSize, Tag>::AppendZeroGlobal(int n) {
    int old = m_count;
    int want = old + n;
    int cap = m_cap & 0x3fffffff;
    if (cap < want) {
        cap += cap;
        if (want >= cap) {
            cap = want;
        }
        FUN_005973d0(&g_x_c9d034, this, cap, ElemSize);
    }
    u32* p = (u32*)m_first + old;
    if (n > 0) {
        int i = n;
        do {
            if (p) {
                *p = 0;
            }
            ++p;
        } while (--i != 0);
    }
    m_count += n;
    return (u8*)((u32*)m_first + old);
}


// FUNCTION: SpinTires.exe 0x006e2f60 ?GrowCount@?$VecT@$0HA@$0BKO@@exe_x@@QAEXPAUAlloc@2@H@Z size=53
// RELOC: 0x26 REL32 FUN_005973d0
template void VecT<112, 430>::GrowCount(Alloc*, int);
// FUNCTION: SpinTires.exe 0x006e3260 ?GrowCountGlobal@?$VecT@$0HA@$0BKP@@exe_x@@QAEXH@Z size=53
// RELOC: 0x26 REL32 FUN_005973d0
template void VecT<112, 431>::GrowCountGlobal(int);
// FUNCTION: SpinTires.exe 0x006ec650 ?ReserveRetGlobal@?$VecT@$0BA@$0BLA@@exe_x@@QAEHH@Z size=49
// RELOC: 0x22 REL32 FUN_005973d0
template int VecT<16, 432>::ReserveRetGlobal(int);
// FUNCTION: SpinTires.exe 0x006e2fa0 ?Append@?$VecT@$0HA@$0BLB@@exe_x@@QAEPAEPAUAlloc@2@H@Z size=68
// RELOC: 0x2d REL32 FUN_005973d0
template u8* VecT<112, 433>::Append(Alloc*, int);
// FUNCTION: SpinTires.exe 0x006e3380 ?AppendZero@?$VecT@$03$0BLC@@exe_x@@QAEPAEPAUAlloc@2@H@Z size=98
// RELOC: 0x2d REL32 FUN_005973d0
template u8* VecT<4, 434>::AppendZero(Alloc*, int);
// FUNCTION: SpinTires.exe 0x006ec5d0 ?GrowCount@?$VecT@$0BA@$0BLD@@exe_x@@QAEXPAUAlloc@2@H@Z size=53
// RELOC: 0x26 REL32 FUN_005973d0
template void VecT<16, 435>::GrowCount(Alloc*, int);
// FUNCTION: SpinTires.exe 0x006ec690 ?GrowCountGlobal@?$VecT@$0BA@$0BLE@@exe_x@@QAEXH@Z size=53
// RELOC: 0x26 REL32 FUN_005973d0
template void VecT<16, 436>::GrowCountGlobal(int);
// FUNCTION: SpinTires.exe 0x006fc3b0 ?GrowCount@?$VecT@$03$0BLF@@exe_x@@QAEXPAUAlloc@2@H@Z size=53
// RELOC: 0x26 REL32 FUN_005973d0
template void VecT<4, 437>::GrowCount(Alloc*, int);
// FUNCTION: SpinTires.exe 0x006fc590 ?GrowCountGlobal@?$VecT@$03$0BLG@@exe_x@@QAEXH@Z size=53
// RELOC: 0x26 REL32 FUN_005973d0
template void VecT<4, 438>::GrowCountGlobal(int);
// FUNCTION: SpinTires.exe 0x006e32a0 ?AppendGlobal@?$VecT@$0HA@$0BLH@@exe_x@@QAEPAEH@Z size=68
// RELOC: 0x2d REL32 FUN_005973d0
template u8* VecT<112, 439>::AppendGlobal(int);
// FUNCTION: SpinTires.exe 0x006e3490 ?AppendZeroGlobal@?$VecT@$03$0BLI@@exe_x@@QAEPAEH@Z size=98
// RELOC: 0x2d REL32 FUN_005973d0
template u8* VecT<4, 440>::AppendZeroGlobal(int);



// ---------------------------------------------------------------------------
// Bit-set helpers (word counter at +0x26, bits at +0x50).
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x006eb820 ?Clear@BitSet@exe_x@@QAEXI@Z size=48
void BitSet::Clear(u32 index) {
    u32 old = m_bits50[index >> 5];
    u32 next = old & ~(1u << (index & 0x1f));
    if (next != old) {
        m_bits50[index >> 5] = next;
        ++m_count26;
        m_bits50[index >> 5] = next;
        m_count26 = (u16)(m_count26 + 0xffff);
    }
}

// FUNCTION: SpinTires.exe 0x006eb850 ?Set@BitSet@exe_x@@QAEXI@Z size=51
void BitSet::Set(u32 index) {
    u32 mask = 1u << (index & 0x1f);
    u32& word = m_bits50[index >> 5];
    u32 old = word;
    u32 next = old | mask;
    if (next != old) {
        m_bits50[index >> 5] = next;
        m_count26 = (u16)(m_count26 + 0xffff);
    }
}

// FUNCTION: SpinTires.exe 0x006ec390 ?Test@BitSet@exe_x@@QBEII@Z size=38
u32 BitSet::Test(u32 index) const {
    u32 result = 1;
    if (index < 0x100) {
        result = (1u << (index & 0x1f)) & m_bits50[index >> 5];
    }
    return result;
    return result;
}

// ---------------------------------------------------------------------------
// Array-of-RefVec14 clear helpers.
// ---------------------------------------------------------------------------
void __cdecl ClearRefVecArray(RefVec14* p, int n) {
    int i = n - 1;
    if (i >= 0) {
        do {
            p[i].ClearAndReleaseGlobal();
        } while (--i >= 0);
    }
}

template <int Tag>
void RefVecArrayT<Tag>::Clear() {
    ClearRefVecArray(m_first, m_count);
    m_count = 0;
}

template <int ElemSize, int Tag>
void VecT<ElemSize, Tag>::ClearElementsAndRelease(Alloc* alloc) {
    RefVec14* p = (RefVec14*)m_first;
    int i = m_count - 1;
    if (i >= 0) {
        do {
            p[i].ClearAndReleaseGlobal();
        } while (--i >= 0);
    }
    Release(alloc);
}

template <int ElemSize, int Tag>
void VecT<ElemSize, Tag>::ClearElementsAndReleaseGlobal() {
    RefVec14* p = (RefVec14*)m_first;
    int i = m_count - 1;
    if (i >= 0) {
        do {
            p[i].ClearAndReleaseGlobal();
        } while (--i >= 0);
    }
    ReleaseGlobal();
}


// FUNCTION: SpinTires.exe 0x006e3c30 ?ClearRefVecArray@exe_x@@YAXPAURefVec14@1@H@Z size=38
// RELOC: 0x17 REL32 FUN_006e1bd0
void __cdecl ClearRefVecArray(RefVec14*, int);
// FUNCTION: SpinTires.exe 0x006e3d00 ?Clear@?$RefVecArrayT@$0BLJ@@exe_x@@QAEXXZ size=48
// RELOC: 0x19 REL32 FUN_006e1bd0
template void RefVecArrayT<441>::Clear();
// FUNCTION: SpinTires.exe 0x006e3d30 ?ClearElementsAndRelease@?$VecT@$0EA@$0BLK@@exe_x@@QAEXPAUAlloc@2@@Z size=94
// RELOC: 0x19 REL32 FUN_006e1bd0
template void VecT<64, 442>::ClearElementsAndRelease(Alloc*);
// FUNCTION: SpinTires.exe 0x006e3d90 ?ClearElementsAndReleaseGlobal@?$VecT@$0EA@$0BLL@@exe_x@@QAEXXZ size=97
// RELOC: 0x19 REL32 FUN_006e1bd0
template void VecT<64, 443>::ClearElementsAndReleaseGlobal();
// FUNCTION: SpinTires.exe 0x006e3e00 ?ClearElementsAndReleaseGlobal@?$VecT@$0EA@$0BLM@@exe_x@@QAEXXZ size=97
// RELOC: 0x19 REL32 FUN_006e1bd0
template void VecT<64, 444>::ClearElementsAndReleaseGlobal();



void __fastcall FUN_006e2450(void* p);
void __fastcall FUN_006e8120(void* p);
void __fastcall FUN_006ebf70(void* p);
void __fastcall FUN_006ed000(void* p);
void __fastcall FUN_006f8910(void* p);

template <int Tag, void (__fastcall *Init)(void*)>
TlsDestroyT<Tag, Init>* TlsDestroyT<Tag, Init>::Destroy(u8 flag) {
    Init(this);
    if (flag & 1) {
        TlsHolder* h = TlsAt<0x2c>();
        h->m_vt->slot8(h, (u32)this, *(u16*)((u8*)this + 4));
    }
    return this;
}


// FUNCTION: SpinTires.exe 0x006e3e80 ?Destroy@?$TlsDestroyT@$0BMC@$1?FUN_006e2450@exe_x@@YIXPAX@Z@exe_x@@QAEPAU12@E@Z size=49
// RELOC: 0x4 REL32 ?FUN_006e2450@exe_x@@YIXPAX@Z
// RELOC: 0x10 DIR32 _g_x_cba834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
template TlsDestroyT<450, FUN_006e2450>* TlsDestroyT<450, FUN_006e2450>::Destroy(u8);


// FUNCTION: SpinTires.exe 0x006ea180 ?Destroy@?$TlsDestroyT@$0BMD@$1?FUN_006e8120@exe_x@@YIXPAX@Z@exe_x@@QAEPAU12@E@Z size=49
// RELOC: 0x4 REL32 ?FUN_006e8120@exe_x@@YIXPAX@Z
// RELOC: 0x10 DIR32 _g_x_cba834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
template TlsDestroyT<451, FUN_006e8120>* TlsDestroyT<451, FUN_006e8120>::Destroy(u8);

// FUNCTION: SpinTires.exe 0x006ec7c0 ?Destroy@?$TlsDestroyT@$0BME@$1?FUN_006ebf70@exe_x@@YIXPAX@Z@exe_x@@QAEPAU12@E@Z size=49
// RELOC: 0x4 REL32 ?FUN_006ebf70@exe_x@@YIXPAX@Z
// RELOC: 0x10 DIR32 _g_x_cba834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
template TlsDestroyT<452, FUN_006ebf70>* TlsDestroyT<452, FUN_006ebf70>::Destroy(u8);

// FUNCTION: SpinTires.exe 0x006ed080 ?Destroy@?$TlsDestroyT@$0BMF@$1?FUN_006ed000@exe_x@@YIXPAX@Z@exe_x@@QAEPAU12@E@Z size=49
// RELOC: 0x4 REL32 ?FUN_006ed000@exe_x@@YIXPAX@Z
// RELOC: 0x10 DIR32 _g_x_cba834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
template TlsDestroyT<453, FUN_006ed000>* TlsDestroyT<453, FUN_006ed000>::Destroy(u8);

// FUNCTION: SpinTires.exe 0x006f90b0 ?Destroy@?$TlsDestroyT@$0BMG@$1?FUN_006f8910@exe_x@@YIXPAX@Z@exe_x@@QAEPAU12@E@Z size=49
// RELOC: 0x4 REL32 ?FUN_006f8910@exe_x@@YIXPAX@Z
// RELOC: 0x10 DIR32 _g_x_cba834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
template TlsDestroyT<454, FUN_006f8910>* TlsDestroyT<454, FUN_006f8910>::Destroy(u8);

// ---------------------------------------------------------------------------
// Small record helpers (pairs, quads, field clears, quad zero loops).
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x006fc2c0 ?CopyFrom@Pair8Ops@exe_x@@QAEXPAUPair8@2@@Z size=17
void Pair8Ops::CopyFrom(Pair8* src) {
    m_value.m_a = src->m_a;
    m_value.m_b = src->m_b;
}

// FUNCTION: SpinTires.exe 0x006f5c80 ?CopyFrom@Quad16Ops@exe_x@@QAEXPAUQuad16@2@@Z size=31
void Quad16Ops::CopyFrom(Quad16* src) {
    m_value.m_d0 = src->m_d0;
    m_value.m_d4 = src->m_d4;
    m_value.m_d8 = src->m_d8;
    m_value.m_dC = src->m_dC;
}

// FUNCTION: SpinTires.exe 0x006fc270 ?Equals@Pair8Ops@exe_x@@QBE_NPAUPair8@2@@Z size=31
bool Pair8Ops::Equals(Pair8* o) const {
    return m_value.m_b == o->m_b && m_value.m_a == o->m_a;
}

// FUNCTION: SpinTires.exe 0x006fc290 ?Greater@Pair8Ops@exe_x@@QBE_NPAUPair8@2@@Z size=38
bool Pair8Ops::Greater(Pair8* o) const {
    return o->m_b < m_value.m_b || (m_value.m_b == o->m_b && m_value.m_a > o->m_a);
}

// FUNCTION: SpinTires.exe 0x006f8e80 ?ClearFields34@exe_x@@YIXPAX@Z size=32
void __fastcall ClearFields34(void* self) {
    u32 zero = 0;
    u8* p = (u8*)self;
    p[0x34] = 0;
    p[0x35] = 0;
    p[0x36] = 0;
    *(u32*)(p + 0x18) = 0;
    *(u32*)(p + 0x1c) = 0;
    *(u32*)(p + 0x20) = 0;
    *(u32*)(p + 0x24) = 0;
    *(u32*)(p + 0x2c) = 0;
    *(u32*)(p + 0x30) = 0;
}
// FUNCTION: SpinTires.exe 0x006ed8c0 ?Clear3Copy1@Float16@exe_x@@QBEXPAM@Z size=26
void Float16::Clear3Copy1(float* out) const {
    out[0] = 0.0f;
    out[1] = 0.0f;
    out[2] = 0.0f;
    out[3] = 0.0f;
    out[3] = m_f10;
}

// FUNCTION: SpinTires.exe 0x006ed7d0 ?ZeroFloat4Array@exe_x@@YGXHHPAM@Z size=39
void __stdcall ZeroFloat4Array(int unused, int n, float* p) {
    int i = n - 1;
    if (i >= 0) {
        do {
            p[0] = 0.0f;
            p[1] = 0.0f;
            p[2] = 0.0f;
            p[3] = 0.0f;
            p += 4;
        } while (--i >= 0);
    }
}

// FUNCTION: SpinTires.exe 0x006f6240 ?Zero12Floats@exe_x@@YAXPAM@Z size=42
void __cdecl Zero12Floats(float* p) {
    p[0] = 0.0f; p[1] = 0.0f; p[2] = 0.0f; p[3] = 0.0f;
    p[4] = 0.0f; p[5] = 0.0f; p[6] = 0.0f; p[7] = 0.0f;
    p[8] = 0.0f; p[9] = 0.0f; p[10] = 0.0f; p[11] = 0.0f;
}

// FUNCTION: SpinTires.exe 0x006f6840 ?Zero12FloatsSelf@exe_x@@YIXPAX@Z size=38
void __fastcall Zero12FloatsSelf(void* self) {
    float* p = (float*)self;
    p[0] = 0.0f; p[1] = 0.0f; p[2] = 0.0f; p[3] = 0.0f;
    p[4] = 0.0f; p[5] = 0.0f; p[6] = 0.0f; p[7] = 0.0f;
    p[8] = 0.0f; p[9] = 0.0f; p[10] = 0.0f; p[11] = 0.0f;
}

// FUNCTION: SpinTires.exe 0x006eea80 ?Recip4@Recip4Rec@exe_x@@QAEXPBM@Z size=41
void Recip4Rec::Recip4(const float* src) {
    for (int i = 0; i < 4; ++i) {
        m_f[i] = 1.0f / src[i];
    }
}

// FUNCTION: SpinTires.exe 0x006f1f80 ?CompareSet@FloatCmp@exe_x@@QAEXPAIPBM@Z size=38
void FloatCmp::CompareSet(u32* out, const float* other) {
    u32* p = out;
    if (m_value != *other) {
        *p = 0xfu;
    } else {
        *p = 0u;
    }
}

// FUNCTION: SpinTires.exe 0x006fc650 ?CopyDwordsDelta@exe_x@@YAXPAIPBIH@Z size=34
void __cdecl CopyDwordsDelta(u32* dst, const u32* src, int n) {
    if (n > 0) {
        ptrdiff_t delta = (const char*)dst - (const char*)src;
        const u32* q = src;
        do {
            u32 v = *q;
            *(u32*)((const char*)q + delta) = v;
            ++q;
        } while (--n != 0);
    }
}

// ---------------------------------------------------------------------------
// Wave 33/34 template families (twin-verified against other exe units).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x006e5370 ?W31_rsqrt_006e5370@exe_x@@YAMM@Z size=30
// RELOC: 0x05 REL32 _CIsqrt
float __cdecl W31_rsqrt_006e5370(float x) {
    return 1.0f / sqrtf(x);
}

// FUNCTION: SpinTires.exe 0x006ea320 ?W31_rsqrt_006ea320@exe_x@@YAMM@Z size=30
// RELOC: 0x05 REL32 _CIsqrt
float __cdecl W31_rsqrt_006ea320(float x) {
    return 1.0f / sqrtf(x);
}

// FUNCTION: SpinTires.exe 0x006eedb0 ?W31_rsqrt_006eedb0@exe_x@@YAMM@Z size=30
// RELOC: 0x05 REL32 _CIsqrt
float __cdecl W31_rsqrt_006eedb0(float x) {
    return 1.0f / sqrtf(x);
}

// FUNCTION: SpinTires.exe 0x006f42e0 ?W31_rsqrt_006f42e0@exe_x@@YAMM@Z size=30
// RELOC: 0x05 REL32 _CIsqrt
float __cdecl W31_rsqrt_006f42e0(float x) {
    return 1.0f / sqrtf(x);
}

// FUNCTION: SpinTires.exe 0x006eed90 ?W31_sqrt_006eed90@exe_x@@YAMM@Z size=18
float __cdecl W31_sqrt_006eed90(float x) {
    x = sqrtf(x);
    return x;
}

template <int Tag>
struct W31_Copy48 {
    Quad16 m_e[3];
    W31_Copy48* CopyFrom(const W31_Copy48* v);
};

template <int Tag>
W31_Copy48<Tag>* W31_Copy48<Tag>::CopyFrom(const W31_Copy48* v) {
    for (int i = 0; i < 3; ++i) {
        m_e[i] = v->m_e[i];
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x006e27b0 ?CopyFrom@?$W31_Copy48@$00@exe_x@@QAEPAU12@PBU12@@Z size=81
template W31_Copy48<1>* W31_Copy48<1>::CopyFrom(const W31_Copy48<1>*);

// FUNCTION: SpinTires.exe 0x006f1fc0 ?CopyFrom@?$W31_Copy48@$01@exe_x@@QAEPAU12@PBU12@@Z size=81
template W31_Copy48<2>* W31_Copy48<2>::CopyFrom(const W31_Copy48<2>*);

struct W31_CallBaseW {
    virtual void V0(); virtual void V1(); virtual void V2();
    virtual s32 V3(s32* p);
};

template <int Tag>
struct W31_WrapEC06W {
    void* m_vt;
    s32 Run(s32* io) {
        s32 v = *io * 16;
        s32 r = ((W31_CallBaseW*)this)->V3(&v);
        *io = v / 16;
        return r;
    }
};

// FUNCTION: SpinTires.exe 0x006e8d90 ?Run@?$W31_WrapEC06W@$00@exe_x@@QAEHPAH@Z size=49
template struct W31_WrapEC06W<1>;

struct W31_TlsSetVt {
    void* m_pad0;
    u16* (__thiscall *slot4)(void* holder, u32 p);
};
struct W31_TlsSetHolder { W31_TlsSetVt* m_vt; };
struct W31_TlsSetCtx {
    u8 m_pad00[0x28];
    W31_TlsSetHolder* m_h28;
    W31_TlsSetHolder* m_h2c;
};

// FUNCTION: SpinTires.exe 0x006ece80 _W31_SetTls28_006ece80 size=34
// RELOC: 0x1 DIR32 _g_x_cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl W31_SetTls28_006ece80(u32 p) {
    W31_TlsSetCtx* ctx = (W31_TlsSetCtx*)TlsGetValue(g_x_cba834);
    W31_TlsSetHolder* h = ctx->m_h2c;
    u16* r = h->m_vt->slot4(h, p);
    *(u16*)((u8*)r + 4) = (u16)p;
}

extern "C" void __stdcall FUN_006ec770(int);

// FUNCTION: SpinTires.exe 0x006ec7b0 _W31_FUN_006ec7b0 size=8
// RELOC: 0x3 REL32 FUN_006ec770
extern "C" void __cdecl W31_FUN_006ec7b0() { FUN_006ec770(-1); }

extern "C" void __stdcall FUN_006c60c0(void* self);

// FUNCTION: SpinTires.exe 0x006fc580 @W31_FUN_006fc580@4 size=7
extern "C" void __fastcall W31_FUN_006fc580(void* self) { FUN_006c60c0(self); }

extern "C" void __cdecl FUN_0073c0b0(char* p, float a, float b, int c);

// FUNCTION: SpinTires.exe 0x006fc900 _W31_Y00711bc0 size=40
// RELOC: 0x20 REL32 FUN_0073c0b0
extern "C" void __cdecl W31_Y00711bc0(int, void* b, float c, float d, int e, float) {
    FUN_0073c0b0((char*)b + 4, c, d, e);
}

struct W31_Span5Heap {
    u8 m_pad00[0x08];   // +0x00..+0x07
    s32 m_limit;        // +0x08
    u32 m_bump;         // +0x0C
    u32 m_end;          // +0x10
    u32 m_last;         // +0x14
    void* Allocate(u32 n);
    void Shrink(void* p, u32 size);
};
DECOMP_OFFSET_ASSERT(W31_Span5Heap, m_limit, 0x08);
DECOMP_OFFSET_ASSERT(W31_Span5Heap, m_bump, 0x0C);
DECOMP_OFFSET_ASSERT(W31_Span5Heap, m_end, 0x10);
DECOMP_OFFSET_ASSERT(W31_Span5Heap, m_last, 0x14);

struct W31_Span5 {
    u8* m_data;   // +0x00
    u32 m_04;     // +0x04
    u32 m_size;   // +0x08
    u8* m_0C;     // +0x0C
    u32 m_cap;    // +0x10
    W31_Span5* Init(u32 count);
    void Release();
};
DECOMP_OFFSET_ASSERT(W31_Span5, m_data, 0x00);
DECOMP_OFFSET_ASSERT(W31_Span5, m_size, 0x08);
DECOMP_OFFSET_ASSERT(W31_Span5, m_0C, 0x0C);
DECOMP_OFFSET_ASSERT(W31_Span5, m_cap, 0x10);

// FUNCTION: SpinTires.exe 0x006ea080 ?Init@W31_Span5@exe_x@@QAEPAU12@I@Z size=106
// RELOC: 0x1e DIR32 _g_x_cba834
// RELOC: 0x50 REL32 ?Allocate@W31_Span5Heap@exe_x@@QAEPAXI@Z
W31_Span5* W31_Span5::Init(u32 count) {
    m_data = 0;
    m_04 = 0;
    m_size = 0x80000000;
    m_cap = count;
    void* p = 0;
    if (count != 0) {
        W31_Span5Heap* h = (W31_Span5Heap*)TlsGetValue(g_x_cba834);
        u32 n = (count * 16 + 0x7f) & ~0x7f;
        u8* old = (u8*)h->m_bump;
        u8* end = old + n;
        if ((s32)n > h->m_limit || (u32)end > h->m_end) {
            p = h->Allocate(n);
        } else {
            h->m_bump = (u32)end;
            p = old;
        }
    }
    m_size = count | 0x80000000;
    m_data = (u8*)p;
    m_0C = (u8*)p;
    return this;
}

// FUNCTION: SpinTires.exe 0x006ea0f0 ?Release@W31_Span5@exe_x@@QAEXXZ size=141
// RELOC: 0x14 DIR32 _g_x_cba834
// RELOC: 0x4d REL32 ?Shrink@W31_Span5Heap@exe_x@@QAEXPAXI@Z
// RELOC: 0x66 DIR32 _g_x_c9d034
// RELOC: 0x7a DIR32 _g_x_c9d034
void W31_Span5::Release() {
    void* p = m_0C;
    if (m_0C == m_data) {
        m_04 = 0;
    }
    u32 cap = m_cap;
    W31_Span5Heap* h = (W31_Span5Heap*)TlsGetValue(g_x_cba834);
    u32 n = (cap * 16 + 0x7f) & ~0x7f;
    u32 a = (n + 0xf) & ~0xf;
    if ((s32)n > h->m_limit || (u32)p + a != h->m_bump || h->m_last == (u32)p) {
        h->Shrink(p, a);
    } else {
        h->m_bump = (u32)p;
    }
    m_04 = 0;
    if ((m_size & 0x80000000) == 0) {
        Alloc* alloc = &g_x_c9d034;
        alloc->Free(m_data, (m_size & 0x3fffffff) * 16);
    }
    m_size = 0x80000000;
    m_data = 0;
}

extern "C" void __fastcall FUN_005953e0(void* p);

template <int Tag>
struct W31_PtrHolderFlag {
    void* m_p;
    void* Release(bool freeBlock);
};

// FUNCTION: SpinTires.exe 0x006e3450 ?Release@?$W31_PtrHolderFlag@$00@exe_x@@QAEPAX_N@Z size=58
// RELOC: 0xa REL32 @FUN_005953e0@4
// RELOC: 0x1c DIR32 _g_x_cba834
// RELOC: 0x23 DIR32 __imp__TlsGetValue@4
template <int Tag>
void* W31_PtrHolderFlag<Tag>::Release(bool freeBlock) {
    void* p = m_p;
    if (p) {
        FUN_005953e0(p);
    }
    m_p = 0;
    if (freeBlock & 1) {
        TlsHolder* h = TlsAt<0x2c>();
        h->m_vt->slot8(h, (u32)this, 4);
    }
    return this;
}
template void* W31_PtrHolderFlag<1>::Release(bool);

extern "C" void __cdecl FUN_00597460(void* alloc, void* vec, int elemSize);

template <int ElemSize, int Tag>
struct W31_MakeRoomAlloc {
    u8* m_first;
    int m_count;
    u32 m_cap;
    u32* MakeRoom(void* alloc);
};

template <int ElemSize, int Tag>
u32* W31_MakeRoomAlloc<ElemSize, Tag>::MakeRoom(void* alloc) {
    if (m_count == (int)(m_cap & 0x3fffffffu)) {
        FUN_00597460(alloc, this, ElemSize);
    }
    u32* slot = (u32*)(m_first + m_count++ * ElemSize);
    return slot;
}

// FUNCTION: SpinTires.exe 0x006f8f40 ?MakeRoom@?$W31_MakeRoomAlloc@$07$00@exe_x@@QAEPAIPAX@Z size=48
// RELOC: 0x19 REL32 FUN_00597460
template u32* W31_MakeRoomAlloc<8, 1>::MakeRoom(void*);

template <int ElemSize, int Tag>
struct W31_MakeRoomGlobal {
    u8* m_first;
    int m_count;
    u32 m_cap;
    u32* MakeRoom();
};

template <int ElemSize, int Tag>
u32* W31_MakeRoomGlobal<ElemSize, Tag>::MakeRoom() {
    if (m_count == (int)(m_cap & 0x3fffffffu)) {
        FUN_00597460(&g_x_c9d034, this, ElemSize);
    }
    u32* slot = (u32*)(m_first + m_count++ * ElemSize);
    return slot;
}

// FUNCTION: SpinTires.exe 0x006f8fd0 ?MakeRoom@?$W31_MakeRoomGlobal@$07$00@exe_x@@QAEPAIXZ size=46
// RELOC: 0x19 REL32 FUN_00597460
template u32* W31_MakeRoomGlobal<8, 1>::MakeRoom();

} // namespace exe_x

// Wave 39: REL32 twin of 0x006fc900 (40 B).
extern "C" void __cdecl FUN_0073c0b0(char* p, float a, float b, int c);
// FUNCTION: SpinTires.exe 0x006fd240 _FUN_006fd240 size=40
// RELOC: 0x20 REL32 FUN_0073c0b0
extern "C" void __cdecl FUN_006fd240(int, void* b, float c, float d, int e, float) {
    FUN_0073c0b0((char*)b + 4, c, d, e);
}
