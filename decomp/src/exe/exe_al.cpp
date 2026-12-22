#include "exe/exe_al.h"
#include <math.h>

namespace exe_al {

// FUNCTION: SpinTires.exe 0x008a0ed0 ?Or100@FlagBits16@exe_al@@QAEXXZ size=10
void FlagBits16::Or100() {
    m_flags |= 0x100;
}

// FUNCTION: SpinTires.exe 0x008a0ee0 ?Get6@FlagBits16B@exe_al@@QBEIXZ size=11
unsigned FlagBits16B::Get6() const {
    return (m_flags >> 6) & 1;
}

// FUNCTION: SpinTires.exe 0x008a0ef0 ?IsTarget@FlagBits16C@exe_al@@QBEHXZ size=34
int FlagBits16C::IsTarget() const {
    return (m_flags & 0x40) != 0 && (m_flags & 0xff) != 0x46 && (m_flags & 0xff) != 0x47;
}

// FUNCTION: SpinTires.exe 0x008a0f30 ?Init@VtblA@exe_al@@QAEPAU12@XZ size=9
VtblA* VtblA::Init() {
    m_vtbl = &g_AL_vtbl_8a0f30;
    return this;
}

template <typename T>
SetOf<T>* SetOf<T>::SetA(s32 v) {
    m_a = v;
        return this;
}

// FUNCTION: SpinTires.exe 0x008a2630 ?SetA@?$SetOf@UTag00@exe_al@@@exe_al@@QAEPAU12@H@Z size=11
template struct SetOf<Tag00>;
// FUNCTION: SpinTires.exe 0x008a2660 ?SetA@?$SetOf@UTag01@exe_al@@@exe_al@@QAEPAU12@H@Z size=11
template struct SetOf<Tag01>;
// FUNCTION: SpinTires.exe 0x008a2940 ?SetA@?$SetOf@UTag02@exe_al@@@exe_al@@QAEPAU12@H@Z size=11
template struct SetOf<Tag02>;
// FUNCTION: SpinTires.exe 0x008a4e70 ?SetA@?$SetOf@UTag03@exe_al@@@exe_al@@QAEPAU12@H@Z size=11
template struct SetOf<Tag03>;
// FUNCTION: SpinTires.exe 0x008a4fc0 ?SetA@?$SetOf@UTag04@exe_al@@@exe_al@@QAEPAU12@H@Z size=11
template struct SetOf<Tag04>;
// FUNCTION: SpinTires.exe 0x008a91a0 ?SetA@?$SetOf@UTag05@exe_al@@@exe_al@@QAEPAU12@H@Z size=11
template struct SetOf<Tag05>;
// FUNCTION: SpinTires.exe 0x008a97b0 ?SetA@?$SetOf@UTag06@exe_al@@@exe_al@@QAEPAU12@H@Z size=11
template struct SetOf<Tag06>;
// FUNCTION: SpinTires.exe 0x008ab4d0 ?SetA@?$SetOf@UTag07@exe_al@@@exe_al@@QAEPAU12@H@Z size=11
template struct SetOf<Tag07>;
// FUNCTION: SpinTires.exe 0x008ab5e0 ?SetA@?$SetOf@UTag08@exe_al@@@exe_al@@QAEPAU12@H@Z size=11
template struct SetOf<Tag08>;
// FUNCTION: SpinTires.exe 0x008abb40 ?SetA@?$SetOf@UTag09@exe_al@@@exe_al@@QAEPAU12@H@Z size=11
template struct SetOf<Tag09>;
// FUNCTION: SpinTires.exe 0x008ae7b0 ?SetA@?$SetOf@UTag10@exe_al@@@exe_al@@QAEPAU12@H@Z size=11
template struct SetOf<Tag10>;
// FUNCTION: SpinTires.exe 0x008ae7c0 ?SetA@?$SetOf@UTag11@exe_al@@@exe_al@@QAEPAU12@H@Z size=11
template struct SetOf<Tag11>;
// FUNCTION: SpinTires.exe 0x008aef90 ?SetA@?$SetOf@UTag12@exe_al@@@exe_al@@QAEPAU12@H@Z size=11
template struct SetOf<Tag12>;
// FUNCTION: SpinTires.exe 0x008aefa0 ?SetA@?$SetOf@UTag13@exe_al@@@exe_al@@QAEPAU12@H@Z size=11
template struct SetOf<Tag13>;

template <typename T>
int At80Of<T>::At80(int i) {
    return m_a + i * 0x50;
}

// FUNCTION: SpinTires.exe 0x008a2640 ?At80@?$At80Of@UTag00@exe_al@@@exe_al@@QAEHH@Z size=15
template struct At80Of<Tag00>;
// FUNCTION: SpinTires.exe 0x008a9260 ?At80@?$At80Of@UTag01@exe_al@@@exe_al@@QAEHH@Z size=15
template struct At80Of<Tag01>;

template <typename T>
ClearThis<T>* ClearThis<T>::Clear() {
    m_a = 0;
        return this;
}

// FUNCTION: SpinTires.exe 0x008a2650 ?Clear@?$ClearThis@UTag00@exe_al@@@exe_al@@QAEPAU12@XZ size=9
template struct ClearThis<Tag00>;
// FUNCTION: SpinTires.exe 0x008ba240 ?Clear@?$ClearThis@UTag01@exe_al@@@exe_al@@QAEPAU12@XZ size=9
template struct ClearThis<Tag01>;

template <typename T>
TriReset<T>* TriReset<T>::Reset() {
    m_a = 0;
        m_b = 0;
        m_c = 0x80000000u;
        return this;
}

// FUNCTION: SpinTires.exe 0x008a26a0 ?Reset@?$TriReset@UTag00@exe_al@@@exe_al@@QAEPAU12@XZ size=23
template struct TriReset<Tag00>;
// FUNCTION: SpinTires.exe 0x008a2740 ?Reset@?$TriReset@UTag01@exe_al@@@exe_al@@QAEPAU12@XZ size=23
template struct TriReset<Tag01>;
// FUNCTION: SpinTires.exe 0x008a2920 ?Reset@?$TriReset@UTag02@exe_al@@@exe_al@@QAEPAU12@XZ size=23
template struct TriReset<Tag02>;
// FUNCTION: SpinTires.exe 0x008a2980 ?Reset@?$TriReset@UTag03@exe_al@@@exe_al@@QAEPAU12@XZ size=23
template struct TriReset<Tag03>;
// FUNCTION: SpinTires.exe 0x008a4ec0 ?Reset@?$TriReset@UTag04@exe_al@@@exe_al@@QAEPAU12@XZ size=23
template struct TriReset<Tag04>;
// FUNCTION: SpinTires.exe 0x008a4fe0 ?Reset@?$TriReset@UTag05@exe_al@@@exe_al@@QAEPAU12@XZ size=23
template struct TriReset<Tag05>;
// FUNCTION: SpinTires.exe 0x008a91b0 ?Reset@?$TriReset@UTag06@exe_al@@@exe_al@@QAEPAU12@XZ size=23
template struct TriReset<Tag06>;
// FUNCTION: SpinTires.exe 0x008a9230 ?Reset@?$TriReset@UTag07@exe_al@@@exe_al@@QAEPAU12@XZ size=23
template struct TriReset<Tag07>;
// FUNCTION: SpinTires.exe 0x008a9390 ?Reset@?$TriReset@UTag08@exe_al@@@exe_al@@QAEPAU12@XZ size=23
template struct TriReset<Tag08>;
// FUNCTION: SpinTires.exe 0x008a9640 ?Reset@?$TriReset@UTag09@exe_al@@@exe_al@@QAEPAU12@XZ size=23
template struct TriReset<Tag09>;
// FUNCTION: SpinTires.exe 0x008a9660 ?Reset@?$TriReset@UTag10@exe_al@@@exe_al@@QAEPAU12@XZ size=23
template struct TriReset<Tag10>;
// FUNCTION: SpinTires.exe 0x008a97d0 ?Reset@?$TriReset@UTag11@exe_al@@@exe_al@@QAEPAU12@XZ size=23
template struct TriReset<Tag11>;
// FUNCTION: SpinTires.exe 0x008ab520 ?Reset@?$TriReset@UTag12@exe_al@@@exe_al@@QAEPAU12@XZ size=23
template struct TriReset<Tag12>;
// FUNCTION: SpinTires.exe 0x008ab600 ?Reset@?$TriReset@UTag13@exe_al@@@exe_al@@QAEPAU12@XZ size=23
template struct TriReset<Tag13>;
// FUNCTION: SpinTires.exe 0x008abb50 ?Reset@?$TriReset@UTag14@exe_al@@@exe_al@@QAEPAU12@XZ size=23
template struct TriReset<Tag14>;
// FUNCTION: SpinTires.exe 0x008abc70 ?Reset@?$TriReset@UTag15@exe_al@@@exe_al@@QAEPAU12@XZ size=23
template struct TriReset<Tag15>;
// FUNCTION: SpinTires.exe 0x008ad1e0 ?Reset@?$TriReset@UTag16@exe_al@@@exe_al@@QAEPAU12@XZ size=23
template struct TriReset<Tag16>;
// FUNCTION: SpinTires.exe 0x008ad200 ?Reset@?$TriReset@UTag17@exe_al@@@exe_al@@QAEPAU12@XZ size=23
template struct TriReset<Tag17>;
// FUNCTION: SpinTires.exe 0x008ad320 ?Reset@?$TriReset@UTag18@exe_al@@@exe_al@@QAEPAU12@XZ size=23
template struct TriReset<Tag18>;
// FUNCTION: SpinTires.exe 0x008ae800 ?Reset@?$TriReset@UTag19@exe_al@@@exe_al@@QAEPAU12@XZ size=23
template struct TriReset<Tag19>;
// FUNCTION: SpinTires.exe 0x008aeb50 ?Reset@?$TriReset@UTag20@exe_al@@@exe_al@@QAEPAU12@XZ size=23
template struct TriReset<Tag20>;
// FUNCTION: SpinTires.exe 0x008aefe0 ?Reset@?$TriReset@UTag21@exe_al@@@exe_al@@QAEPAU12@XZ size=23
template struct TriReset<Tag21>;
// FUNCTION: SpinTires.exe 0x008af090 ?Reset@?$TriReset@UTag22@exe_al@@@exe_al@@QAEPAU12@XZ size=23
template struct TriReset<Tag22>;
// FUNCTION: SpinTires.exe 0x008b2070 ?Reset@?$TriReset@UTag23@exe_al@@@exe_al@@QAEPAU12@XZ size=23
template struct TriReset<Tag23>;
// FUNCTION: SpinTires.exe 0x008b2210 ?Reset@?$TriReset@UTag24@exe_al@@@exe_al@@QAEPAU12@XZ size=23
template struct TriReset<Tag24>;
// FUNCTION: SpinTires.exe 0x008b2460 ?Reset@?$TriReset@UTag25@exe_al@@@exe_al@@QAEPAU12@XZ size=23
template struct TriReset<Tag25>;
// FUNCTION: SpinTires.exe 0x008b6310 ?Reset@?$TriReset@UTag26@exe_al@@@exe_al@@QAEPAU12@XZ size=23
template struct TriReset<Tag26>;
// FUNCTION: SpinTires.exe 0x008b6360 ?Reset@?$TriReset@UTag27@exe_al@@@exe_al@@QAEPAU12@XZ size=23
template struct TriReset<Tag27>;
// FUNCTION: SpinTires.exe 0x008b63b0 ?Reset@?$TriReset@UTag28@exe_al@@@exe_al@@QAEPAU12@XZ size=23
template struct TriReset<Tag28>;
// FUNCTION: SpinTires.exe 0x008b64a0 ?Reset@?$TriReset@UTag29@exe_al@@@exe_al@@QAEPAU12@XZ size=23
template struct TriReset<Tag29>;
// FUNCTION: SpinTires.exe 0x008b67b0 ?Reset@?$TriReset@UTag30@exe_al@@@exe_al@@QAEPAU12@XZ size=23
template struct TriReset<Tag30>;
// FUNCTION: SpinTires.exe 0x008b67d0 ?Reset@?$TriReset@UTag31@exe_al@@@exe_al@@QAEPAU12@XZ size=23
template struct TriReset<Tag31>;
// FUNCTION: SpinTires.exe 0x008b67f0 ?Reset@?$TriReset@UTag32@exe_al@@@exe_al@@QAEPAU12@XZ size=23
template struct TriReset<Tag32>;

// FUNCTION: SpinTires.exe 0x008a26d0 ?At32@IntSlot@exe_al@@QAEHH@Z size=12
int IntSlot::At32(int i) {
    return m_v + (i << 5);
}

// FUNCTION: SpinTires.exe 0x008a2700 ?Take@IntSlotB@exe_al@@QAEHXZ size=9
int IntSlotB::Take() {
    int v = m_v;
    m_v = 0;
    return v;
}

template <typename T>
u8* At8Of<T>::At8(int i) {
    return m_p + i * 8;
}

// FUNCTION: SpinTires.exe 0x008a2770 ?At8@?$At8Of@UTag00@exe_al@@@exe_al@@QAEPAEH@Z size=12
template struct At8Of<Tag00>;
// FUNCTION: SpinTires.exe 0x008a4ef0 ?At8@?$At8Of@UTag01@exe_al@@@exe_al@@QAEPAEH@Z size=12
template struct At8Of<Tag01>;
// FUNCTION: SpinTires.exe 0x008a91e0 ?At8@?$At8Of@UTag02@exe_al@@@exe_al@@QAEPAEH@Z size=12
template struct At8Of<Tag02>;
// FUNCTION: SpinTires.exe 0x008a9280 ?At8@?$At8Of@UTag03@exe_al@@@exe_al@@QAEPAEH@Z size=12
template struct At8Of<Tag03>;
// FUNCTION: SpinTires.exe 0x008a93c0 ?At8@?$At8Of@UTag04@exe_al@@@exe_al@@QAEPAEH@Z size=12
template struct At8Of<Tag04>;
// FUNCTION: SpinTires.exe 0x008ab550 ?At8@?$At8Of@UTag05@exe_al@@@exe_al@@QAEPAEH@Z size=12
template struct At8Of<Tag05>;
// FUNCTION: SpinTires.exe 0x008abca0 ?At8@?$At8Of@UTag06@exe_al@@@exe_al@@QAEPAEH@Z size=12
template struct At8Of<Tag06>;
// FUNCTION: SpinTires.exe 0x008ae830 ?At8@?$At8Of@UTag07@exe_al@@@exe_al@@QAEPAEH@Z size=12
template struct At8Of<Tag07>;
// FUNCTION: SpinTires.exe 0x008af010 ?At8@?$At8Of@UTag08@exe_al@@@exe_al@@QAEPAEH@Z size=12
template struct At8Of<Tag08>;
// FUNCTION: SpinTires.exe 0x008b6390 ?At8@?$At8Of@UTag09@exe_al@@@exe_al@@QAEPAEH@Z size=12
template struct At8Of<Tag09>;
// FUNCTION: SpinTires.exe 0x008b63a0 ?At8@?$At8Of@UTag10@exe_al@@@exe_al@@QAEPAEH@Z size=12
template struct At8Of<Tag10>;
// FUNCTION: SpinTires.exe 0x008bafd0 ?At8@?$At8Of@UTag11@exe_al@@@exe_al@@QAEPAEH@Z size=12
template struct At8Of<Tag11>;
// FUNCTION: SpinTires.exe 0x008bafe0 ?At8@?$At8Of@UTag12@exe_al@@@exe_al@@QAEPAEH@Z size=12
template struct At8Of<Tag12>;
// FUNCTION: SpinTires.exe 0x008bb080 ?At8@?$At8Of@UTag13@exe_al@@@exe_al@@QAEPAEH@Z size=12
template struct At8Of<Tag13>;
// FUNCTION: SpinTires.exe 0x008bb0a0 ?At8@?$At8Of@UTag14@exe_al@@@exe_al@@QAEPAEH@Z size=12
template struct At8Of<Tag14>;

template <typename T>
u32 MaskOf<T>::Mask() const {
    return m_c & 0x3fffffffu;
}

// FUNCTION: SpinTires.exe 0x008a2790 ?Mask@?$MaskOf@UTag00@exe_al@@@exe_al@@QBEIXZ size=9
template struct MaskOf<Tag00>;
// FUNCTION: SpinTires.exe 0x008a27d0 ?Mask@?$MaskOf@UTag01@exe_al@@@exe_al@@QBEIXZ size=9
template struct MaskOf<Tag01>;
// FUNCTION: SpinTires.exe 0x008a4f10 ?Mask@?$MaskOf@UTag02@exe_al@@@exe_al@@QBEIXZ size=9
template struct MaskOf<Tag02>;
// FUNCTION: SpinTires.exe 0x008a92b0 ?Mask@?$MaskOf@UTag03@exe_al@@@exe_al@@QBEIXZ size=9
template struct MaskOf<Tag03>;
// FUNCTION: SpinTires.exe 0x008a94f0 ?Mask@?$MaskOf@UTag04@exe_al@@@exe_al@@QBEIXZ size=9
template struct MaskOf<Tag04>;
// FUNCTION: SpinTires.exe 0x008a9520 ?Mask@?$MaskOf@UTag05@exe_al@@@exe_al@@QBEIXZ size=9
template struct MaskOf<Tag05>;
// FUNCTION: SpinTires.exe 0x008a9530 ?Mask@?$MaskOf@UTag06@exe_al@@@exe_al@@QBEIXZ size=9
template struct MaskOf<Tag06>;
// FUNCTION: SpinTires.exe 0x008ab570 ?Mask@?$MaskOf@UTag07@exe_al@@@exe_al@@QBEIXZ size=9
template struct MaskOf<Tag07>;
// FUNCTION: SpinTires.exe 0x008abcc0 ?Mask@?$MaskOf@UTag08@exe_al@@@exe_al@@QBEIXZ size=9
template struct MaskOf<Tag08>;
// FUNCTION: SpinTires.exe 0x008ae850 ?Mask@?$MaskOf@UTag09@exe_al@@@exe_al@@QBEIXZ size=9
template struct MaskOf<Tag09>;
// FUNCTION: SpinTires.exe 0x008af030 ?Mask@?$MaskOf@UTag10@exe_al@@@exe_al@@QBEIXZ size=9
template struct MaskOf<Tag10>;
// FUNCTION: SpinTires.exe 0x008b20c0 ?Mask@?$MaskOf@UTag11@exe_al@@@exe_al@@QBEIXZ size=9
template struct MaskOf<Tag11>;
// FUNCTION: SpinTires.exe 0x008b6540 ?Mask@?$MaskOf@UTag12@exe_al@@@exe_al@@QBEIXZ size=9
template struct MaskOf<Tag12>;
// FUNCTION: SpinTires.exe 0x008b6580 ?Mask@?$MaskOf@UTag13@exe_al@@@exe_al@@QBEIXZ size=9
template struct MaskOf<Tag13>;
// FUNCTION: SpinTires.exe 0x008b65b0 ?Mask@?$MaskOf@UTag14@exe_al@@@exe_al@@QBEIXZ size=9
template struct MaskOf<Tag14>;
// FUNCTION: SpinTires.exe 0x008b65e0 ?Mask@?$MaskOf@UTag15@exe_al@@@exe_al@@QBEIXZ size=9
template struct MaskOf<Tag15>;

template <typename T>
void ClearOf<T>::ClearB() {
    m_b = 0;
}

// FUNCTION: SpinTires.exe 0x008a27a0 ?ClearB@?$ClearOf@UTag00@exe_al@@@exe_al@@QAEXXZ size=8
template struct ClearOf<Tag00>;
// FUNCTION: SpinTires.exe 0x008a2ac0 ?ClearB@?$ClearOf@UTag01@exe_al@@@exe_al@@QAEXXZ size=8
template struct ClearOf<Tag01>;
// FUNCTION: SpinTires.exe 0x008a5000 ?ClearB@?$ClearOf@UTag02@exe_al@@@exe_al@@QAEXXZ size=8
template struct ClearOf<Tag02>;
// FUNCTION: SpinTires.exe 0x008a96e0 ?ClearB@?$ClearOf@UTag03@exe_al@@@exe_al@@QAEXXZ size=8
template struct ClearOf<Tag03>;
// FUNCTION: SpinTires.exe 0x008a99f0 ?ClearB@?$ClearOf@UTag04@exe_al@@@exe_al@@QAEXXZ size=8
template struct ClearOf<Tag04>;
// FUNCTION: SpinTires.exe 0x008a9a00 ?ClearB@?$ClearOf@UTag05@exe_al@@@exe_al@@QAEXXZ size=8
template struct ClearOf<Tag05>;
// FUNCTION: SpinTires.exe 0x008ab620 ?ClearB@?$ClearOf@UTag06@exe_al@@@exe_al@@QAEXXZ size=8
template struct ClearOf<Tag06>;
// FUNCTION: SpinTires.exe 0x008ad340 ?ClearB@?$ClearOf@UTag07@exe_al@@@exe_al@@QAEXXZ size=8
template struct ClearOf<Tag07>;
// FUNCTION: SpinTires.exe 0x008aeb70 ?ClearB@?$ClearOf@UTag08@exe_al@@@exe_al@@QAEXXZ size=8
template struct ClearOf<Tag08>;
// FUNCTION: SpinTires.exe 0x008af0b0 ?ClearB@?$ClearOf@UTag09@exe_al@@@exe_al@@QAEXXZ size=8
template struct ClearOf<Tag09>;
// FUNCTION: SpinTires.exe 0x008b2270 ?ClearB@?$ClearOf@UTag10@exe_al@@@exe_al@@QAEXXZ size=8
template struct ClearOf<Tag10>;
// FUNCTION: SpinTires.exe 0x008b6550 ?ClearB@?$ClearOf@UTag11@exe_al@@@exe_al@@QAEXXZ size=8
template struct ClearOf<Tag11>;
// FUNCTION: SpinTires.exe 0x008b6ba0 ?ClearB@?$ClearOf@UTag12@exe_al@@@exe_al@@QAEXXZ size=8
template struct ClearOf<Tag12>;

template <typename T>
int AddT(int a, int b) {
    return a + b;
}

// FUNCTION: SpinTires.exe 0x008a2810 ??$AddT@UTag00@exe_al@@@exe_al@@YAHHH@Z size=11
template int AddT<Tag00>(int, int);
// FUNCTION: SpinTires.exe 0x008a4f50 ??$AddT@UTag01@exe_al@@@exe_al@@YAHHH@Z size=11
template int AddT<Tag01>(int, int);
// FUNCTION: SpinTires.exe 0x008a94e0 ??$AddT@UTag02@exe_al@@@exe_al@@YAHHH@Z size=11
template int AddT<Tag02>(int, int);
// FUNCTION: SpinTires.exe 0x008a9580 ??$AddT@UTag03@exe_al@@@exe_al@@YAHHH@Z size=11
template int AddT<Tag03>(int, int);
// FUNCTION: SpinTires.exe 0x008ab5b0 ??$AddT@UTag04@exe_al@@@exe_al@@YAHHH@Z size=11
template int AddT<Tag04>(int, int);
// FUNCTION: SpinTires.exe 0x008abd00 ??$AddT@UTag05@exe_al@@@exe_al@@YAHHH@Z size=11
template int AddT<Tag05>(int, int);
// FUNCTION: SpinTires.exe 0x008ae890 ??$AddT@UTag06@exe_al@@@exe_al@@YAHHH@Z size=11
template int AddT<Tag06>(int, int);
// FUNCTION: SpinTires.exe 0x008af070 ??$AddT@UTag07@exe_al@@@exe_al@@YAHHH@Z size=11
template int AddT<Tag07>(int, int);

// FUNCTION: SpinTires.exe 0x008a2820 ?Set@Triple@exe_al@@QAEPAU12@HH@Z size=23
Triple* Triple::Set(int v, int d) {
    m_a = v;
    m_b = v;
    m_c = v + d;
    return this;
}

// FUNCTION: SpinTires.exe 0x008a2900 ?Init@BufHead@exe_al@@QAEPAU12@XZ size=20
BufHead* BufHead::Init() {
    m_first = (char*)this + 0x10;
    m_last = m_first;
    m_end = m_first + 0x200;
    return this;
}

// FUNCTION: SpinTires.exe 0x008a2950 ?EraseAt@PtrCount@exe_al@@QAEXH@Z size=25
void PtrCount::EraseAt(int i) {
    if (--m_count != i) {
        m_data[i] = m_data[m_count];
    }
}

// FUNCTION: SpinTires.exe 0x008a2b00 ?Set@BitSet2@exe_al@@QAEXH@Z size=34
void BitSet2::Set(int i) {
    m_p->m_words[(m_p->m_size * i) >> 5] |= 1 << (i & 31);
}

template <typename T>
Init5Of<T>* Init5Of<T>::Init5(s32 v) {
    m_a = 0;
        m_b = 0;
        m_c = 0x80000000u;
        m_d = v;
        m_e = 0;
        return this;
}

// FUNCTION: SpinTires.exe 0x008a2e80 ?Init5@?$Init5Of@UTag00@exe_al@@@exe_al@@QAEPAU12@H@Z size=29
template struct Init5Of<Tag00>;
// FUNCTION: SpinTires.exe 0x008a5210 ?Init5@?$Init5Of@UTag01@exe_al@@@exe_al@@QAEPAU12@H@Z size=29
template struct Init5Of<Tag01>;
// FUNCTION: SpinTires.exe 0x008aa2b0 ?Init5@?$Init5Of@UTag02@exe_al@@@exe_al@@QAEPAU12@H@Z size=29
template struct Init5Of<Tag02>;
// FUNCTION: SpinTires.exe 0x008ab7c0 ?Init5@?$Init5Of@UTag03@exe_al@@@exe_al@@QAEPAU12@H@Z size=29
template struct Init5Of<Tag03>;
// FUNCTION: SpinTires.exe 0x008adac0 ?Init5@?$Init5Of@UTag04@exe_al@@@exe_al@@QAEPAU12@H@Z size=29
template struct Init5Of<Tag04>;
// FUNCTION: SpinTires.exe 0x008aed10 ?Init5@?$Init5Of@UTag05@exe_al@@@exe_al@@QAEPAU12@H@Z size=29
template struct Init5Of<Tag05>;
// FUNCTION: SpinTires.exe 0x008af250 ?Init5@?$Init5Of@UTag06@exe_al@@@exe_al@@QAEPAU12@H@Z size=29
template struct Init5Of<Tag06>;

// FUNCTION: SpinTires.exe 0x008a34e0 ?Assign@Mixed4@exe_al@@QAEXPBU12@@Z size=29
void Mixed4::Assign(const Mixed4* o) {
    m_a = o->m_a;
    m_b = o->m_b;
    m_c = o->m_c;
    m_d = o->m_d;
}

// FUNCTION: SpinTires.exe 0x008a4e40 ?Init@BigInit@exe_al@@QAEPAU12@XZ size=45
BigInit* BigInit::Init() {
    m_a = 1;
    m_b = 0;
    m_c = 0;
    m_d = 0;
    m_e = 0;
    m_f = 0;
    m_g = 0;
    m_h = 0;
    m_i = 0;
    m_j = 0;
    m_k = 3;
    return this;
}

// FUNCTION: SpinTires.exe 0x008a4f60 ?Set@FloatBits@exe_al@@QAEXI@Z size=15
void FloatBits::Set(u32 v) {
    m_bits = v | 0x3f000000u;
}

// FUNCTION: SpinTires.exe 0x008a4f70 ?Set@FloatBitsB@exe_al@@QAEXI@Z size=15
void FloatBitsB::Set(u32 v) {
    m_bits = v | 0x3f000000u;
}

// FUNCTION: SpinTires.exe 0x008a55a0 ?Init@WordOnly@exe_al@@QAEPAU12@XZ size=11
WordOnly* WordOnly::Init() {
    m_w = 0xffff;
    return this;
}

// FUNCTION: SpinTires.exe 0x008a9170 ?Init@WordPair@exe_al@@QAEPAU12@XZ size=18
WordPair* WordPair::Init() {
    m_a = -1;
    m_b = 0xffff;
    return this;
}

// FUNCTION: SpinTires.exe 0x008a9310 ?FillA@exe_al@@YAXPAUE8C@1@H@Z size=44
void FillA(E8C* dst, int n) {
    if (n > 0) {
        do {
            if (dst) {
                dst->m_a = -1;
                dst->m_b = 0xffff;
            }
            ++dst;
            --n;
        } while (n);
    }
}

// FUNCTION: SpinTires.exe 0x008a9350 ?FillB@exe_al@@YAXPAUE8W@1@H@Z size=37
void FillB(E8W* dst, int n) {
    if (n > 0) {
        do {
            if (dst) {
                dst->m_a = 0xffff;
            }
            ++dst;
            --n;
        } while (n);
    }
}

// FUNCTION: SpinTires.exe 0x008aa040 ?Init@BufHeadB@exe_al@@QAEPAU12@H@Z size=24
BufHeadB* BufHeadB::Init(int v) {
    m_first = (char*)this + 0x10;
    m_last = v;
    m_end = 0x80000006;
    return this;
}

// FUNCTION: SpinTires.exe 0x008aa130 ?Init@FiveSkip@exe_al@@QAEPAU12@XZ size=23
FiveSkip* FiveSkip::Init() {
    m_a = 0;
    m_b = 0;
    m_c = 0x80000000u;
    m_e = 0;
    m_f = 0;
    return this;
}

// FUNCTION: SpinTires.exe 0x008ab4c0 ?Set@ByteSlot@exe_al@@QAEPAU12@E@Z size=11
ByteSlot* ByteSlot::Set(u8 v) {
    m_b = v;
    return this;
}

// FUNCTION: SpinTires.exe 0x008ab5c0 ?Init@Mixed9@exe_al@@QAEPAU12@XZ size=32
Mixed9* Mixed9::Init() {
    m_a = 0;
    m_b = 0;
    m_c = 0;
    m_d = 0;
    m_e = 0;
    m_f = 0;
    m_g = 0;
    m_h = 0;
    return this;
}

// FUNCTION: SpinTires.exe 0x008abad0 ?Or400@FlagBits16D@exe_al@@QAEXXZ size=10
void FlagBits16D::Or400() {
    m_flags |= 0x400;
}

// FUNCTION: SpinTires.exe 0x008abaf0 ?Assign@WordTriple@exe_al@@QAEXPBUTripleSrc@2@@Z size=29
void WordTriple::Assign(const TripleSrc* o) {
    m_a = o->m_a;
    m_b = o->m_b;
    m_c = o->m_c;
}

// FUNCTION: SpinTires.exe 0x008abb20 ?Init@VtblB@exe_al@@QAEPAU12@XZ size=9
VtblB* VtblB::Init() {
    m_vtbl = &g_AL_vtbl_8abb20;
    return this;
}

// FUNCTION: SpinTires.exe 0x008abb70 ?At@Elem6Arr@exe_al@@QAEPAUElem6@2@H@Z size=15
Elem6* Elem6Arr::At(int i) {
    return m_p + i;
}

// FUNCTION: SpinTires.exe 0x008ad060 ?Set@FloatBitsD@exe_al@@QAEXI@Z size=15
void FloatBitsD::Set(u32 v) {
    m_bits = v | 0x3f000000u;
}

// FUNCTION: SpinTires.exe 0x008ad070 ?Init@VtblSlot@exe_al@@QAEPAU12@H@Z size=18
VtblSlot* VtblSlot::Init(int v) {
    m_vtbl = &g_AL_vtbl_8ad070;
    m_x = v;
    return this;
}

// FUNCTION: SpinTires.exe 0x008ad100 ?Init@VtblQuad@exe_al@@QAEPAU12@HHH@Z size=32
VtblQuad* VtblQuad::Init(int a, int b, int c) {
    m_vtbl = &g_AL_vtbl_8ad100;
    m_b = c;
    m_c = a;
    m_d = b;
    return this;
}

// FUNCTION: SpinTires.exe 0x008adc70 ?Init@SixWords@exe_al@@QAEPAU12@XZ size=27
SixWords* SixWords::Init() {
    m_a = 0;
    m_b = 0;
    m_c = 0x80000000u;
    m_d = 0;
    m_e = 0;
    m_f = 0x80000000u;
    return this;
}

// FUNCTION: SpinTires.exe 0x008afcc0 ?Calc@Offsets44@exe_al@@QAEHXZ size=16
int Offsets44::Calc() {
    return (((m_a + 2) * 3) + m_b) << 4;
}

// FUNCTION: SpinTires.exe 0x008b0470 ?IsNeg@Pair24@exe_al@@QBEHXZ size=21
int Pair24::IsNeg() const {
    if (m_a < 0 && m_b < 0) {
        return 1;
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x008b0490 ?IsPos@Int20@exe_al@@QBEHXZ size=9
int Int20::IsPos() const {
    return m_a >= 0;
}

template <typename T>
int At64Of<T>::At64(int i) {
    return m_a + (i << 6);
}

// FUNCTION: SpinTires.exe 0x008b20a0 ?At64@?$At64Of@UTag00@exe_al@@@exe_al@@QAEHH@Z size=12
template struct At64Of<Tag00>;
// FUNCTION: SpinTires.exe 0x008bb060 ?At64@?$At64Of@UTag01@exe_al@@@exe_al@@QAEHH@Z size=12
template struct At64Of<Tag01>;

// FUNCTION: SpinTires.exe 0x008b2100 ?Init@Range20@exe_al@@QAEPAU12@XZ size=26
Range20* Range20::Init() {
    m_a = -1;
    m_b = -1;
    m_c = -1;
    m_d = -1;
    m_e = 0;
    m_f = 0;
    return this;
}

// FUNCTION: SpinTires.exe 0x008b2130 ?Get@Array64@exe_al@@QAEPAUE64@2@H@Z size=26
E64* Array64::Get(int i) {
    if (i < 0 || i >= m_count) {
        return 0;
    }
    return &m_data[i];
}

// FUNCTION: SpinTires.exe 0x008b2150 ?IsZero@Int4C@exe_al@@QBEHXZ size=11
int Int4C::IsZero() const {
    return m_a ? 0 : -1;
}

// FUNCTION: SpinTires.exe 0x008b2160 ?Next@Array64C@exe_al@@QAEPAUE64C@2@PAH@Z size=31
E64C* Array64C::Next(int* idx) {
    int i = *idx;
    if (i >= m_count) {
        return 0;
    }
    *idx = i + 1;
    return &m_data[i];
}

template <typename T>
float AbsFT(float x) {
    return fabsf(x);
}

// FUNCTION: SpinTires.exe 0x008b25f0 ??$AbsFT@UTag00@exe_al@@@exe_al@@YAMM@Z size=15
template float AbsFT<Tag00>(float);
// FUNCTION: SpinTires.exe 0x008b77f0 ??$AbsFT@UTag01@exe_al@@@exe_al@@YAMM@Z size=15
template float AbsFT<Tag01>(float);
// FUNCTION: SpinTires.exe 0x008bb1e0 ??$AbsFT@UTag02@exe_al@@@exe_al@@YAMM@Z size=15
template float AbsFT<Tag02>(float);

// FUNCTION: SpinTires.exe 0x008b3bd0 ?Get@Idx20@exe_al@@QAEHH@Z size=29
int Idx20::Get(int i) {
    int k = m_idx[i] - 1;
    if (k < 0) {
        return 0;
    }
    return m_data[k];
}

// FUNCTION: SpinTires.exe 0x008b4080 ?Assign@Quad@exe_al@@QAEXPBU12@@Z size=29
void Quad::Assign(const Quad* o) {
    m_a = o->m_a;
    m_b = o->m_b;
    m_c = o->m_c;
    m_d = o->m_d;
}

template <typename T>
int At2Of<T>::At2(int i) {
    return m_a + i * 2;
}

// FUNCTION: SpinTires.exe 0x008b6340 ?At2@?$At2Of@UTag00@exe_al@@@exe_al@@QAEHH@Z size=12
template struct At2Of<Tag00>;
// FUNCTION: SpinTires.exe 0x008b6350 ?At2@?$At2Of@UTag01@exe_al@@@exe_al@@QAEHH@Z size=12
template struct At2Of<Tag01>;
// FUNCTION: SpinTires.exe 0x008bafa0 ?At2@?$At2Of@UTag02@exe_al@@@exe_al@@QAEHH@Z size=12
template struct At2Of<Tag02>;
// FUNCTION: SpinTires.exe 0x008bb000 ?At2@?$At2Of@UTag03@exe_al@@@exe_al@@QAEHH@Z size=12
template struct At2Of<Tag03>;
// FUNCTION: SpinTires.exe 0x008bb010 ?At2@?$At2Of@UTag04@exe_al@@@exe_al@@QAEHH@Z size=12
template struct At2Of<Tag04>;

template <typename T>
int AddAOf<T>::AddA(int v) {
    return m_a + v;
}

// FUNCTION: SpinTires.exe 0x008b63e0 ?AddA@?$AddAOf@UTag00@exe_al@@@exe_al@@QAEHH@Z size=9
template struct AddAOf<Tag00>;
// FUNCTION: SpinTires.exe 0x008baf80 ?AddA@?$AddAOf@UTag01@exe_al@@@exe_al@@QAEHH@Z size=9
template struct AddAOf<Tag01>;
// FUNCTION: SpinTires.exe 0x008bb020 ?AddA@?$AddAOf@UTag02@exe_al@@@exe_al@@QAEHH@Z size=9
template struct AddAOf<Tag02>;
// FUNCTION: SpinTires.exe 0x008bb030 ?AddA@?$AddAOf@UTag03@exe_al@@@exe_al@@QAEHH@Z size=9
template struct AddAOf<Tag03>;

// FUNCTION: SpinTires.exe 0x008b6400 ?Set@TripleC@exe_al@@QAEXHHH@Z size=23
void TripleC::Set(int a, int b, int c) {
    m_a = a;
    m_b = b;
    m_c = c;
}

// FUNCTION: SpinTires.exe 0x008b6420 ?Set@TripleD@exe_al@@QAEXHHH@Z size=23
void TripleD::Set(int a, int b, int c) {
    m_a = a;
    m_b = b;
    m_c = c;
}

// FUNCTION: SpinTires.exe 0x008b64d0 ?Set@TripleE@exe_al@@QAEXHHH@Z size=23
void TripleE::Set(int a, int b, int c) {
    m_a = a;
    m_b = b;
    m_c = c;
}

// FUNCTION: SpinTires.exe 0x008b66c0 ?Get@Idx8B@exe_al@@QAEHH@Z size=28
int Idx8B::Get(int i) {
    int k = m_idx[i];
    if (k < 0) {
        return 0;
    }
    return m_data[k];
}

// FUNCTION: SpinTires.exe 0x008b8af0 ?Init@VtblC@exe_al@@QAEPAU12@H@Z size=11
VtblC* VtblC::Init(int unused) {
    m_vtbl = &g_AL_vtbl_8b8af0;
    return this;
}

// FUNCTION: SpinTires.exe 0x008ba2a0 ?Get@ShortArrF@exe_al@@QAEHH@Z size=17
int ShortArrF::Get(int i) {
    return m_p->m_arr[i];
}

// FUNCTION: SpinTires.exe 0x008ba2c0 ?Next@Holder8C@exe_al@@QAEPAUNode8C@2@XZ size=16
Node8C* Holder8C::Next() {
    Node8C* p = *m_pp;
    if (p) {
        return p->m_next;
    }
    return 0;
}

template <typename T>
TriResetFF<T>* TriResetFF<T>::ResetFF() {
    m_a = 0;
        m_b = 0;
        m_c = 0xffffffffu;
        return this;
}

// FUNCTION: SpinTires.exe 0x008ba3a0 ?ResetFF@?$TriResetFF@UTag00@exe_al@@@exe_al@@QAEPAU12@XZ size=23
template struct TriResetFF<Tag00>;
// FUNCTION: SpinTires.exe 0x008bfcf0 ?ResetFF@?$TriResetFF@UTag01@exe_al@@@exe_al@@QAEPAU12@XZ size=23
template struct TriResetFF<Tag01>;
// FUNCTION: SpinTires.exe 0x008bfd10 ?ResetFF@?$TriResetFF@UTag02@exe_al@@@exe_al@@QAEPAU12@XZ size=23
template struct TriResetFF<Tag02>;
// FUNCTION: SpinTires.exe 0x008bfd80 ?ResetFF@?$TriResetFF@UTag03@exe_al@@@exe_al@@QAEPAU12@XZ size=23
template struct TriResetFF<Tag03>;

// FUNCTION: SpinTires.exe 0x008bae70 ?Set@PairArgB@exe_al@@QAEXHPAUWordAt12B@2@@Z size=20
void PairArgB::Set(int v, WordAt12B* w) {
    m_sum = w->m_w + v;
    m_p = w;
}

template <typename T>
u8* At4Of<T>::At4(int i) {
    return m_p + i * 4;
}

// FUNCTION: SpinTires.exe 0x008baf50 ?At4@?$At4Of@UTag00@exe_al@@@exe_al@@QAEPAEH@Z size=12
template struct At4Of<Tag00>;
// FUNCTION: SpinTires.exe 0x008baf60 ?At4@?$At4Of@UTag01@exe_al@@@exe_al@@QAEPAEH@Z size=12
template struct At4Of<Tag01>;
// FUNCTION: SpinTires.exe 0x008baf70 ?At4@?$At4Of@UTag02@exe_al@@@exe_al@@QAEPAEH@Z size=12
template struct At4Of<Tag02>;
// FUNCTION: SpinTires.exe 0x008baf90 ?At4@?$At4Of@UTag03@exe_al@@@exe_al@@QAEPAEH@Z size=12
template struct At4Of<Tag03>;
// FUNCTION: SpinTires.exe 0x008bafb0 ?At4@?$At4Of@UTag04@exe_al@@@exe_al@@QAEPAEH@Z size=12
template struct At4Of<Tag04>;
// FUNCTION: SpinTires.exe 0x008bafc0 ?At4@?$At4Of@UTag05@exe_al@@@exe_al@@QAEPAEH@Z size=12
template struct At4Of<Tag05>;
// FUNCTION: SpinTires.exe 0x008baff0 ?At4@?$At4Of@UTag06@exe_al@@@exe_al@@QAEPAEH@Z size=12
template struct At4Of<Tag06>;
// FUNCTION: SpinTires.exe 0x008bfba0 ?At4@?$At4Of@UTag07@exe_al@@@exe_al@@QAEPAEH@Z size=12
template struct At4Of<Tag07>;

// FUNCTION: SpinTires.exe 0x008bb040 ?At16@IntSlotC@exe_al@@QAEHH@Z size=12
int IntSlotC::At16(int i) {
    return m_v + (i << 4);
}

template <typename T>
int At48Of<T>::At48(int i) {
    return m_a + i * 0x30;
}

// FUNCTION: SpinTires.exe 0x008bb050 ?At48@?$At48Of@UTag00@exe_al@@@exe_al@@QAEHH@Z size=15
template struct At48Of<Tag00>;
// FUNCTION: SpinTires.exe 0x008bb070 ?At48@?$At48Of@UTag01@exe_al@@@exe_al@@QAEHH@Z size=15
template struct At48Of<Tag01>;

// FUNCTION: SpinTires.exe 0x008bb090 ?At@Elem12Arr@exe_al@@QAEPAUE12@2@H@Z size=15
E12* Elem12Arr::At(int i) {
    return m_p + i;
}

// FUNCTION: SpinTires.exe 0x008bb0f0 ?Set@PairB@exe_al@@QAEPAU12@HH@Z size=18
PairB* PairB::Set(int a, int b) {
    m_a = a;
    m_b = b;
    return this;
}

// FUNCTION: SpinTires.exe 0x008bb110 ?Set@PairC@exe_al@@QAEPAU12@PBU12@@Z size=19
PairC* PairC::Set(const PairC* o) {
    m_a = o->m_a;
    m_b = o->m_b;
    return this;
}

// FUNCTION: SpinTires.exe 0x008bb150 ?Set@IntSlotD@exe_al@@QAEXH@Z size=9
void IntSlotD::Set(int v) {
    m_v = v;
}

// FUNCTION: SpinTires.exe 0x008bc690 ?Div@exe_al@@YAM_J0@Z size=19
float Div(__int64 a, __int64 b) {
    return (float)a / (float)b;
}

// FUNCTION: SpinTires.exe 0x008bc7a0 ?Pack2@exe_al@@YAIEEEE@Z size=36
unsigned Pack2(u8 a, u8 b, u8 c, u8 d) {
    return (d << 24) + (a << 16) + (b << 8) + c;
}

// FUNCTION: SpinTires.exe 0x008bc7d0 ?Mix@exe_al@@YAIHH@Z size=29
unsigned Mix(int a, int b) {
    return (g_AL_tab_00ca6e80[a & 0x1f] & 0xffffff) | (b << 24);
}

// FUNCTION: SpinTires.exe 0x008bd2d0 ?Hash@exe_al@@YAIII@Z size=15
unsigned Hash(unsigned a, unsigned b) {
    return (a * 0x9e3779b1) & b;
}

template <typename T>
void SetNegT(int* p) {
    *p = -1;
}

// FUNCTION: SpinTires.exe 0x008bd2e0 ??$SetNegT@UTag00@exe_al@@@exe_al@@YAXPAH@Z size=11
template void SetNegT<Tag00>(int*);
// FUNCTION: SpinTires.exe 0x008bdba0 ??$SetNegT@UTag01@exe_al@@@exe_al@@YAXPAH@Z size=11
template void SetNegT<Tag01>(int*);

// FUNCTION: SpinTires.exe 0x008bd2f0 ?NotMinus1@exe_al@@YAHH@Z size=11
int NotMinus1(int x) {
    return x != -1;
}

// FUNCTION: SpinTires.exe 0x008bd300 ?Eq@exe_al@@YAHHH@Z size=14
int Eq(int a, int b) {
    return a == b;
}

template <typename T>
u32 MaskBOf<T>::MaskB() const {
    return m_b & 0x7fffffffu;
}

// FUNCTION: SpinTires.exe 0x008bd350 ?MaskB@?$MaskBOf@UTag00@exe_al@@@exe_al@@QBEIXZ size=9
template struct MaskBOf<Tag00>;
// FUNCTION: SpinTires.exe 0x008bd3d0 ?MaskB@?$MaskBOf@UTag01@exe_al@@@exe_al@@QBEIXZ size=9
template struct MaskBOf<Tag01>;
// FUNCTION: SpinTires.exe 0x008bd450 ?MaskB@?$MaskBOf@UTag02@exe_al@@@exe_al@@QBEIXZ size=9
template struct MaskBOf<Tag02>;
// FUNCTION: SpinTires.exe 0x008bfc60 ?MaskB@?$MaskBOf@UTag03@exe_al@@@exe_al@@QBEIXZ size=9
template struct MaskBOf<Tag03>;
// FUNCTION: SpinTires.exe 0x008bfc90 ?MaskB@?$MaskBOf@UTag04@exe_al@@@exe_al@@QBEIXZ size=9
template struct MaskBOf<Tag04>;

template <typename T>
u32 NextCOf<T>::NextC() const {
    return (m_c + 1) & 0x7fffffffu;
}

// FUNCTION: SpinTires.exe 0x008bd360 ?NextC@?$NextCOf@UTag00@exe_al@@@exe_al@@QBEIXZ size=10
template struct NextCOf<Tag00>;
// FUNCTION: SpinTires.exe 0x008bd3e0 ?NextC@?$NextCOf@UTag01@exe_al@@@exe_al@@QBEIXZ size=10
template struct NextCOf<Tag01>;
// FUNCTION: SpinTires.exe 0x008bd460 ?NextC@?$NextCOf@UTag02@exe_al@@@exe_al@@QBEIXZ size=10
template struct NextCOf<Tag02>;

template <typename T>
int IsPow2T(unsigned v) {
    return (v & (v - 1)) == 0;
}

// FUNCTION: SpinTires.exe 0x008bd380 ??$IsPow2T@UTag00@exe_al@@@exe_al@@YAHI@Z size=15
template int IsPow2T<Tag00>(unsigned);
// FUNCTION: SpinTires.exe 0x008bd400 ??$IsPow2T@UTag01@exe_al@@@exe_al@@YAHI@Z size=15
template int IsPow2T<Tag01>(unsigned);
// FUNCTION: SpinTires.exe 0x008bd480 ??$IsPow2T@UTag02@exe_al@@@exe_al@@YAHI@Z size=15
template int IsPow2T<Tag02>(unsigned);

template <typename T>
int Get8Of<T>::Get8(int i) {
    return m_p[i * 2];
}

// FUNCTION: SpinTires.exe 0x008bd490 ?Get8@?$Get8Of@UTag00@exe_al@@@exe_al@@QAEHH@Z size=12
template struct Get8Of<Tag00>;
// FUNCTION: SpinTires.exe 0x008bd610 ?Get8@?$Get8Of@UTag01@exe_al@@@exe_al@@QAEHH@Z size=12
template struct Get8Of<Tag01>;
// FUNCTION: SpinTires.exe 0x008bfca0 ?Get8@?$Get8Of@UTag02@exe_al@@@exe_al@@QAEHH@Z size=12
template struct Get8Of<Tag02>;

template <typename T>
void SetAtOf<T>::SetAt(int i, int v) {
    m_p[i * 2 + 1] = v;
}

// FUNCTION: SpinTires.exe 0x008bd4a0 ?SetAt@?$SetAtOf@UTag00@exe_al@@@exe_al@@QAEXHH@Z size=17
template struct SetAtOf<Tag00>;
// FUNCTION: SpinTires.exe 0x008bd630 ?SetAt@?$SetAtOf@UTag01@exe_al@@@exe_al@@QAEXHH@Z size=17
template struct SetAtOf<Tag01>;

// FUNCTION: SpinTires.exe 0x008bd4c0 ?Size@Size8@exe_al@@QAEHXZ size=11
int Size8::Size() {
    return 8 + m_n * 8;
}

// FUNCTION: SpinTires.exe 0x008bd500 ?RoundUp4@exe_al@@YAHH@Z size=26
int RoundUp4(int n) {
    int r = 4;
    while (r < n) {
        r <<= 1;
    }
    return r << 4;
}

// FUNCTION: SpinTires.exe 0x008bd620 ?Get@IntArr8B@exe_al@@QAEHH@Z size=13
int IntArr8B::Get(int i) {
    return m_p[i].m_b;
}

// FUNCTION: SpinTires.exe 0x008bd8e0 ?Size@Size8B@exe_al@@QAEHXZ size=11
int Size8B::Size() {
    return 8 + m_n * 8;
}

// FUNCTION: SpinTires.exe 0x008bd990 ?RoundUp4B@exe_al@@YAHH@Z size=26
int RoundUp4B(int n) {
    int r = 4;
    while (r < n) {
        r <<= 1;
    }
    return r << 4;
}

// FUNCTION: SpinTires.exe 0x008bdb20 ?Size@Count8B@exe_al@@QAEHXZ size=8
int Count8B::Size() {
    return (m_count + 1) << 4;
}

// FUNCTION: SpinTires.exe 0x008bdb60 ?RoundUp5@exe_al@@YAHH@Z size=26
int RoundUp5(int n) {
    int r = 4;
    while (r < n) {
        r <<= 1;
    }
    return r << 5;
}

// FUNCTION: SpinTires.exe 0x008bdb80 ?Hash2@exe_al@@YAIII@Z size=18
unsigned Hash2(unsigned a, unsigned b) {
    return ((a >> 4) * 0x9e3779b1) & b;
}

// FUNCTION: SpinTires.exe 0x008bdbb0 ?Hash3@exe_al@@YAIIII@Z size=18
unsigned Hash3(unsigned a, unsigned b, unsigned c) {
    return ((a >> 4) * 0x9e3779b1) & c;
}

// FUNCTION: SpinTires.exe 0x008bdbd0 ?Clear2@exe_al@@YAXPAH@Z size=18
void Clear2(int* p) {
    p[0] = -1;
    p[1] = -1;
}

// FUNCTION: SpinTires.exe 0x008bdc10 ?Eq2@exe_al@@YAHHHHH@Z size=29
int Eq2(int a, int b, int c, int d) {
    return a == c && b == d;
}

// FUNCTION: SpinTires.exe 0x008bfbd0 ?Get@Base2C@exe_al@@QAEPAHPAUObj10@2@@Z size=16
int* Base2C::Get(Obj10* o) {
    return &m_base[o->m_idx];
}

// FUNCTION: SpinTires.exe 0x008bfe20 ?Init@Quad4@exe_al@@QAEPAU12@XZ size=18
Quad4* Quad4::Init() {
    m_b = 0;
    m_c = 0;
    m_d = -1;
    return this;
}

} // namespace exe_al

// ---------------------------------------------------------------------------
// Unmatched functions in this range, and their wall class (documented, not
// forced):
//
// x87 FCMOV min/max selects - FUCOMI+FCMOVxx is never emitted by MSVC 9.0
// SP1 from C++, so these cannot be expressed in clean C++:
//   0x008a3500 0x008a55b0 0x008aa730 0x008abd40 0x008b04c0 0x008b2570 0x008bb160
//   0x008a3520 0x008a55d0 0x008aa750 0x008abd60 0x008adf00 0x008b04e0 0x008b2590 0x008bb180
//
// CRT hand-written helpers (assembly-authored in the CRT):
//   0x008babe0  (__allmul)
//   0x008bac20  (__ftol2)
//
// Register/schedule wall - same instruction multiset, different hoisted
// load order (source pointer loaded before destination) or register
// assignment:
//   0x008a2ad0 0x008a5010 0x008a9980 0x008a9a10 0x008ab630 0x008ad350 0x008aeb80 0x008af0c0
//   0x008a93e0
//   0x008a9460
//   0x008a94b0
//   0x008abc30
//   0x008b21f0
//   0x008b2530
//   0x008ba210
//   0x008baf20
//   0x008bd690 0x008bddd0 0x008bfd50
//   0x008bd6c0 0x008bdb00 0x008bfcb0
//   0x008bdaa0
//   0x008bdac0
//   0x008bdae0
//   0x008bdbf0
//   0x008bdc30 0x008bdc70 0x008bdc90
//   0x008be4f0
//   0x008be8d0
//
// x87 init schedule wall - float constant stores interleaved differently
// from the C++ statement order:
//   0x008a5550
//   0x008a5790 0x008aa7b0
//   0x008a9130
//   0x008aa480
//   0x008b09a0
//   0x008b09e0
//   0x008b66e0
//   0x008bc750
//
// Large vtable/EH-shaped bodies (aligned frame + x87 arguments):
//   0x008a0f50
//   0x008a0fb0
//   0x008a2840
// ---------------------------------------------------------------------------
