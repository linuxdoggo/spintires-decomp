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

// FUNCTION: SpinTires.exe 0x8a27e0 ?F@?$FwdV@UTag00@exe_al@@$07@exe_al@@QAEXHH@Z size=21
template struct FwdV<Tag00, 8>;
// FUNCTION: SpinTires.exe 0x008a4f20 ?F@?$FwdV@UTag01@exe_al@@$07@exe_al@@QAEXHH@Z size=21
template struct FwdV<Tag01, 8>;
// FUNCTION: SpinTires.exe 0x008a9490 ?F@?$FwdV@UTag02@exe_al@@$07@exe_al@@QAEXHH@Z size=21
template struct FwdV<Tag02, 8>;
// FUNCTION: SpinTires.exe 0x008a9540 ?F@?$FwdV@UTag03@exe_al@@$07@exe_al@@QAEXHH@Z size=21
template struct FwdV<Tag03, 8>;
// FUNCTION: SpinTires.exe 0x008ab580 ?F@?$FwdV@UTag04@exe_al@@$07@exe_al@@QAEXHH@Z size=21
template struct FwdV<Tag04, 8>;
// FUNCTION: SpinTires.exe 0x008abcd0 ?F@?$FwdV@UTag05@exe_al@@$07@exe_al@@QAEXHH@Z size=21
template struct FwdV<Tag05, 8>;
// FUNCTION: SpinTires.exe 0x008ae860 ?F@?$FwdV@UTag06@exe_al@@$07@exe_al@@QAEXHH@Z size=21
template struct FwdV<Tag06, 8>;
// FUNCTION: SpinTires.exe 0x008af040 ?F@?$FwdV@UTag07@exe_al@@$07@exe_al@@QAEXHH@Z size=21
template struct FwdV<Tag07, 8>;
// FUNCTION: SpinTires.exe 0x008b6590 ?F@?$FwdV@UTag08@exe_al@@$07@exe_al@@QAEXHH@Z size=21
template struct FwdV<Tag08, 8>;
// FUNCTION: SpinTires.exe 0x008b65c0 ?F@?$FwdV@UTag09@exe_al@@$07@exe_al@@QAEXHH@Z size=21
template struct FwdV<Tag09, 8>;
// FUNCTION: SpinTires.exe 0x8a9500 ?F@?$FwdV@UTag10@exe_al@@$0FA@@exe_al@@QAEXHH@Z size=21
template struct FwdV<Tag10, 80>;
// FUNCTION: SpinTires.exe 0x8b6560 ?F@?$FwdV@UTag11@exe_al@@$01@exe_al@@QAEXHH@Z size=17
template struct FwdV<Tag11, 2>;
template struct FwdV<Tag01, 8>;
template struct FwdV<Tag02, 8>;
template struct FwdV<Tag03, 8>;
template struct FwdV<Tag04, 8>;
template struct FwdV<Tag05, 8>;
template struct FwdV<Tag06, 8>;
template struct FwdV<Tag07, 8>;
template struct FwdV<Tag08, 8>;
template struct FwdV<Tag09, 8>;
template struct FwdV<Tag10, 80>;
template struct FwdV<Tag11, 2>;

template <typename T>
int IdentityT(int unused, int x) {
    return x;
}

// FUNCTION: SpinTires.exe 0x8bd310 ??$IdentityT@UTag00@exe_al@@@exe_al@@YAHHH@Z size=5
template int IdentityT<Tag00>(int, int);
// FUNCTION: SpinTires.exe 0x8bd320 ??$IdentityT@UTag01@exe_al@@@exe_al@@YAHHH@Z size=5
template int IdentityT<Tag01>(int, int);
// FUNCTION: SpinTires.exe 0x8bd390 ??$IdentityT@UTag02@exe_al@@@exe_al@@YAHHH@Z size=5
template int IdentityT<Tag02>(int, int);
// FUNCTION: SpinTires.exe 0x8bd3a0 ??$IdentityT@UTag03@exe_al@@@exe_al@@YAHHH@Z size=5
template int IdentityT<Tag03>(int, int);
// FUNCTION: SpinTires.exe 0x8bd410 ??$IdentityT@UTag04@exe_al@@@exe_al@@YAHHH@Z size=5
template int IdentityT<Tag04>(int, int);
// FUNCTION: SpinTires.exe 0x8bd420 ??$IdentityT@UTag05@exe_al@@@exe_al@@YAHHH@Z size=5
template int IdentityT<Tag05>(int, int);

template <typename T>
float SqrtT(float x) {
    return sqrtf(x);
}

// FUNCTION: SpinTires.exe 0x8a55f0 ??$SqrtT@UTag00@exe_al@@@exe_al@@YAMM@Z size=18
// RELOC: 0x5 REL32 _sqrtf
template float SqrtT<Tag00>(float);
// FUNCTION: SpinTires.exe 0x8b25b0 ??$SqrtT@UTag01@exe_al@@@exe_al@@YAMM@Z size=18
// RELOC: 0x5 REL32 _sqrtf
template float SqrtT<Tag01>(float);
// FUNCTION: SpinTires.exe 0x8b2600 ??$SqrtT@UTag02@exe_al@@@exe_al@@YAMM@Z size=18
// RELOC: 0x5 REL32 _sqrtf
template float SqrtT<Tag02>(float);
// FUNCTION: SpinTires.exe 0x8b2620 ??$SqrtT@UTag03@exe_al@@@exe_al@@YAMM@Z size=18
// RELOC: 0x5 REL32 _sqrtf
template float SqrtT<Tag03>(float);
// FUNCTION: SpinTires.exe 0x8b77b0 ??$SqrtT@UTag04@exe_al@@@exe_al@@YAMM@Z size=18
// RELOC: 0x5 REL32 _sqrtf
template float SqrtT<Tag04>(float);
// FUNCTION: SpinTires.exe 0x8bb1a0 ??$SqrtT@UTag05@exe_al@@@exe_al@@YAMM@Z size=18
// RELOC: 0x5 REL32 _sqrtf
template float SqrtT<Tag05>(float);

template <typename T>
float InvSqrtT(float x) {
    return 1.0f / sqrtf(x);
}

// FUNCTION: SpinTires.exe 0x8a5610 ??$InvSqrtT@UTag00@exe_al@@@exe_al@@YAMM@Z size=30
// RELOC: 0x5 REL32 _sqrtf
template float InvSqrtT<Tag00>(float);
// FUNCTION: SpinTires.exe 0x8b25d0 ??$InvSqrtT@UTag01@exe_al@@@exe_al@@YAMM@Z size=30
// RELOC: 0x5 REL32 _sqrtf
template float InvSqrtT<Tag01>(float);
// FUNCTION: SpinTires.exe 0x8b77d0 ??$InvSqrtT@UTag02@exe_al@@@exe_al@@YAMM@Z size=30
// RELOC: 0x5 REL32 _sqrtf
template float InvSqrtT<Tag02>(float);
// FUNCTION: SpinTires.exe 0x8bb1c0 ??$InvSqrtT@UTag03@exe_al@@@exe_al@@YAMM@Z size=30
// RELOC: 0x5 REL32 _sqrtf
template float InvSqrtT<Tag03>(float);

// Residue (register/schedule): target keeps the first stack argument in edx;
// base uses ecx. Calling convention and all other instructions agree.
template <typename T>
void* __stdcall AllocThunkT(void* a, void* b) {
    return FUN_005bf070(&g_AL_alloc, a, b);
}

// FUNCTION: SpinTires.exe 0x8ba2f0 ??$AllocThunkT@UTag00@exe_al@@@exe_al@@YGPAXPAX0@Z size=23
// RELOC: 0xb DIR32 _g_AL_alloc
// RELOC: 0x10 REL32 _FUN_005bf070@12
template void* __stdcall AllocThunkT<Tag00>(void*, void*);
// FUNCTION: SpinTires.exe 0x8bfc40 ??$AllocThunkT@UTag01@exe_al@@@exe_al@@YGPAXPAX0@Z size=23
// RELOC: 0xb DIR32 _g_AL_alloc
// RELOC: 0x10 REL32 _FUN_005bf070@12
template void* __stdcall AllocThunkT<Tag01>(void*, void*);
// FUNCTION: SpinTires.exe 0x8bfc70 ??$AllocThunkT@UTag02@exe_al@@@exe_al@@YGPAXPAX0@Z size=23
// RELOC: 0xb DIR32 _g_AL_alloc
// RELOC: 0x10 REL32 _FUN_005bf070@12
template void* __stdcall AllocThunkT<Tag02>(void*, void*);
// FUNCTION: SpinTires.exe 0x8bfcd0 ??$AllocThunkT@UTag03@exe_al@@@exe_al@@YGPAXPAX0@Z size=23
// RELOC: 0xb DIR32 _g_AL_alloc
// RELOC: 0x10 REL32 _FUN_005bf070@12
template void* __stdcall AllocThunkT<Tag03>(void*, void*);

extern "C" void* __stdcall FUN_008a2d30(void* alloc, void* a, void* b);

template <typename T>
void* __stdcall AllocThunkA(void* a, void* b) {
    return FUN_008a2d30(&g_AL_alloc, a, b);
}

// FUNCTION: SpinTires.exe 0x8a2e20 ??$AllocThunkA@UTag00@exe_al@@@exe_al@@YGPAXPAX0@Z size=23
// RELOC: 0xb DIR32 _g_AL_alloc
// RELOC: 0x10 REL32 _FUN_008a2d30@12
template void* __stdcall AllocThunkA<Tag00>(void*, void*);

template <typename T>
void Vec8ResetArg<T>::Reset(Allocator* a) {
    m_count = 0;
    if (!(m_cap & 0x80000000)) {
        a->m_vtbl->m_free(a, m_data, (m_cap & 0x3fffffff) * 8);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x8a2c20 ?Reset@?$Vec8ResetArg@UTag00@exe_al@@@exe_al@@QAEXPAUAllocator@2@@Z size=60
template struct Vec8ResetArg<Tag00>;
// FUNCTION: SpinTires.exe 0x008a50b0 ?Reset@?$Vec8ResetArg@UTag01@exe_al@@@exe_al@@QAEXPAUAllocator@2@@Z size=60
template struct Vec8ResetArg<Tag01>;
// FUNCTION: SpinTires.exe 0x008a9890 ?Reset@?$Vec8ResetArg@UTag02@exe_al@@@exe_al@@QAEXPAUAllocator@2@@Z size=60
template struct Vec8ResetArg<Tag02>;
// FUNCTION: SpinTires.exe 0x008a9d90 ?Reset@?$Vec8ResetArg@UTag03@exe_al@@@exe_al@@QAEXPAUAllocator@2@@Z size=60
template struct Vec8ResetArg<Tag03>;
// FUNCTION: SpinTires.exe 0x008ab660 ?Reset@?$Vec8ResetArg@UTag04@exe_al@@@exe_al@@QAEXPAUAllocator@2@@Z size=60
template struct Vec8ResetArg<Tag04>;
// FUNCTION: SpinTires.exe 0x008ad960 ?Reset@?$Vec8ResetArg@UTag05@exe_al@@@exe_al@@QAEXPAUAllocator@2@@Z size=60
template struct Vec8ResetArg<Tag05>;
// FUNCTION: SpinTires.exe 0x008aebb0 ?Reset@?$Vec8ResetArg@UTag06@exe_al@@@exe_al@@QAEXPAUAllocator@2@@Z size=60
template struct Vec8ResetArg<Tag06>;
// FUNCTION: SpinTires.exe 0x008af0f0 ?Reset@?$Vec8ResetArg@UTag07@exe_al@@@exe_al@@QAEXPAUAllocator@2@@Z size=60
template struct Vec8ResetArg<Tag07>;

template <typename T>
void Vec8PushArg<T>::Push(Allocator* a, const Elem8* v) {
    if (m_count == (m_cap & 0x3fffffff))
        FUN_00597460(a, this, 8);
    Elem8* e = m_data + m_count;
    if (e)
        *e = *v;
    m_count++;
}

// FUNCTION: SpinTires.exe 0x8a2c60 ?Push@?$Vec8PushArg@UTag00@exe_al@@@exe_al@@QAEXPAUAllocator@2@PBUElem8@2@@Z size=65
// RELOC: 0x19 REL32 _FUN_00597460
template struct Vec8PushArg<Tag00>;
// FUNCTION: SpinTires.exe 0x008a50f0 ?Push@?$Vec8PushArg@UTag01@exe_al@@@exe_al@@QAEXPAUAllocator@2@PBUElem8@2@@Z size=65
// RELOC: 0x19 REL32 _FUN_00597460
template struct Vec8PushArg<Tag01>;
// FUNCTION: SpinTires.exe 0x008a9bb0 ?Push@?$Vec8PushArg@UTag02@exe_al@@@exe_al@@QAEXPAUAllocator@2@PBUElem8@2@@Z size=65
// RELOC: 0x19 REL32 _FUN_00597460
template struct Vec8PushArg<Tag02>;
// FUNCTION: SpinTires.exe 0x008a9dd0 ?Push@?$Vec8PushArg@UTag03@exe_al@@@exe_al@@QAEXPAUAllocator@2@PBUElem8@2@@Z size=65
// RELOC: 0x19 REL32 _FUN_00597460
template struct Vec8PushArg<Tag03>;
// FUNCTION: SpinTires.exe 0x008ab6a0 ?Push@?$Vec8PushArg@UTag04@exe_al@@@exe_al@@QAEXPAUAllocator@2@PBUElem8@2@@Z size=65
// RELOC: 0x19 REL32 _FUN_00597460
template struct Vec8PushArg<Tag04>;
// FUNCTION: SpinTires.exe 0x008ad9a0 ?Push@?$Vec8PushArg@UTag05@exe_al@@@exe_al@@QAEXPAUAllocator@2@PBUElem8@2@@Z size=65
// RELOC: 0x19 REL32 _FUN_00597460
template struct Vec8PushArg<Tag05>;
// FUNCTION: SpinTires.exe 0x008aebf0 ?Push@?$Vec8PushArg@UTag06@exe_al@@@exe_al@@QAEXPAUAllocator@2@PBUElem8@2@@Z size=65
// RELOC: 0x19 REL32 _FUN_00597460
template struct Vec8PushArg<Tag06>;
// FUNCTION: SpinTires.exe 0x008af130 ?Push@?$Vec8PushArg@UTag07@exe_al@@@exe_al@@QAEXPAUAllocator@2@PBUElem8@2@@Z size=65
// RELOC: 0x19 REL32 _FUN_00597460
template struct Vec8PushArg<Tag07>;

template <typename T>
void Vec8PushG<T>::Push(const Elem8* v) {
    if (m_count == (m_cap & 0x3fffffff))
        FUN_00597460(&g_AL_alloc, this, 8);
    Elem8* e = m_data + m_count;
    if (e)
        *e = *v;
    m_count++;
}

// FUNCTION: SpinTires.exe 0x8a2dd0 ?Push@?$Vec8PushG@UTag00@exe_al@@@exe_al@@QAEXPBUElem8@2@@Z size=65
// RELOC: 0x14 DIR32 _g_AL_alloc
// RELOC: 0x19 REL32 _FUN_00597460
template struct Vec8PushG<Tag00>;
// FUNCTION: SpinTires.exe 0x008a5180 ?Push@?$Vec8PushG@UTag01@exe_al@@@exe_al@@QAEXPBUElem8@2@@Z size=65
// RELOC: 0x14 DIR32 _g_AL_alloc
// RELOC: 0x19 REL32 _FUN_00597460
template struct Vec8PushG<Tag01>;
// FUNCTION: SpinTires.exe 0x008a9f50 ?Push@?$Vec8PushG@UTag02@exe_al@@@exe_al@@QAEXPBUElem8@2@@Z size=65
// RELOC: 0x14 DIR32 _g_AL_alloc
// RELOC: 0x19 REL32 _FUN_00597460
template struct Vec8PushG<Tag02>;
// FUNCTION: SpinTires.exe 0x008aa0e0 ?Push@?$Vec8PushG@UTag03@exe_al@@@exe_al@@QAEXPBUElem8@2@@Z size=65
// RELOC: 0x14 DIR32 _g_AL_alloc
// RELOC: 0x19 REL32 _FUN_00597460
template struct Vec8PushG<Tag03>;
// FUNCTION: SpinTires.exe 0x008ab730 ?Push@?$Vec8PushG@UTag04@exe_al@@@exe_al@@QAEXPBUElem8@2@@Z size=65
// RELOC: 0x14 DIR32 _g_AL_alloc
// RELOC: 0x19 REL32 _FUN_00597460
template struct Vec8PushG<Tag04>;
// FUNCTION: SpinTires.exe 0x008ada30 ?Push@?$Vec8PushG@UTag05@exe_al@@@exe_al@@QAEXPBUElem8@2@@Z size=65
// RELOC: 0x14 DIR32 _g_AL_alloc
// RELOC: 0x19 REL32 _FUN_00597460
template struct Vec8PushG<Tag05>;
// FUNCTION: SpinTires.exe 0x008aec80 ?Push@?$Vec8PushG@UTag06@exe_al@@@exe_al@@QAEXPBUElem8@2@@Z size=65
// RELOC: 0x14 DIR32 _g_AL_alloc
// RELOC: 0x19 REL32 _FUN_00597460
template struct Vec8PushG<Tag06>;
// FUNCTION: SpinTires.exe 0x008af1c0 ?Push@?$Vec8PushG@UTag07@exe_al@@@exe_al@@QAEXPBUElem8@2@@Z size=65
// RELOC: 0x14 DIR32 _g_AL_alloc
// RELOC: 0x19 REL32 _FUN_00597460
template struct Vec8PushG<Tag07>;

template <typename T>
void Copy8T(Elem8* dst, int n, const Elem8* v) {
    if (n <= 0) return;
    Elem8* d = dst;
    const Elem8* s = v;
    do {
        if (d) *d = *s;
        ++d;
    } while (--n);
}

// FUNCTION: SpinTires.exe 0x8a2ad0 ??$Copy8T@UTag00@exe_al@@@exe_al@@YAXPAUElem8@0@HPBU10@@Z size=41
template void Copy8T<Tag00>(Elem8* dst, int n, const Elem8* v);
// FUNCTION: SpinTires.exe 0x008a5010 ??$Copy8T@UTag01@exe_al@@@exe_al@@YAXPAUElem8@0@HPBU10@@Z size=41
template void Copy8T<Tag01>(Elem8* dst, int n, const Elem8* v);
// FUNCTION: SpinTires.exe 0x008a9980 ??$Copy8T@UTag02@exe_al@@@exe_al@@YAXPAUElem8@0@HPBU10@@Z size=41
template void Copy8T<Tag02>(Elem8* dst, int n, const Elem8* v);
// FUNCTION: SpinTires.exe 0x008a9a10 ??$Copy8T@UTag03@exe_al@@@exe_al@@YAXPAUElem8@0@HPBU10@@Z size=41
template void Copy8T<Tag03>(Elem8* dst, int n, const Elem8* v);
// FUNCTION: SpinTires.exe 0x008ab630 ??$Copy8T@UTag04@exe_al@@@exe_al@@YAXPAUElem8@0@HPBU10@@Z size=41
template void Copy8T<Tag04>(Elem8* dst, int n, const Elem8* v);
// FUNCTION: SpinTires.exe 0x008ad350 ??$Copy8T@UTag05@exe_al@@@exe_al@@YAXPAUElem8@0@HPBU10@@Z size=41
template void Copy8T<Tag05>(Elem8* dst, int n, const Elem8* v);
// FUNCTION: SpinTires.exe 0x008aeb80 ??$Copy8T@UTag06@exe_al@@@exe_al@@YAXPAUElem8@0@HPBU10@@Z size=41
template void Copy8T<Tag06>(Elem8* dst, int n, const Elem8* v);
// FUNCTION: SpinTires.exe 0x008af0c0 ??$Copy8T@UTag07@exe_al@@@exe_al@@YAXPAUElem8@0@HPBU10@@Z size=41
template void Copy8T<Tag07>(Elem8* dst, int n, const Elem8* v);

template <typename T, unsigned N>
int Vec8Push<T, N>::Push(void* v) {
    Elem8 tmp;
    tmp.m_a = v;
    tmp.m_b = N;
    if (m_count == (m_cap & 0x3fffffff))
        FUN_00597460(&g_AL_alloc, this, 8);
    Elem8* e = m_data + m_count;
    if (e)
        *e = tmp;
    m_count++;
    return 0;
}

// FUNCTION: SpinTires.exe 0x8a2ea0 ?Push@?$Vec8Push@UTag00@exe_al@@$0IAAAAAAA@@exe_al@@QAEHPAX@Z size=71
// RELOC: 0x1f DIR32 _g_AL_alloc
// RELOC: 0x24 REL32 _FUN_00597460
template struct Vec8Push<Tag00, 0x80000000u>;
// FUNCTION: SpinTires.exe 0x008a2ef0 ?Push@?$Vec8Push@UTag01@exe_al@@$0IAAAAAAA@@exe_al@@QAEHPAX@Z size=71
// RELOC: 0x1f DIR32 _g_AL_alloc
// RELOC: 0x24 REL32 _FUN_00597460
template struct Vec8Push<Tag01, 2147483648u>;
// FUNCTION: SpinTires.exe 0x008a2f40 ?Push@?$Vec8Push@UTag02@exe_al@@$0IAAAAAAA@@exe_al@@QAEHPAX@Z size=71
// RELOC: 0x1f DIR32 _g_AL_alloc
// RELOC: 0x24 REL32 _FUN_00597460
template struct Vec8Push<Tag02, 2147483648u>;
// FUNCTION: SpinTires.exe 0x008a5230 ?Push@?$Vec8Push@UTag03@exe_al@@$0IAAAAAAA@@exe_al@@QAEHPAX@Z size=71
// RELOC: 0x1f DIR32 _g_AL_alloc
// RELOC: 0x24 REL32 _FUN_00597460
template struct Vec8Push<Tag03, 2147483648u>;
// FUNCTION: SpinTires.exe 0x008a5280 ?Push@?$Vec8Push@UTag04@exe_al@@$0IAAAAAAA@@exe_al@@QAEHPAX@Z size=71
// RELOC: 0x1f DIR32 _g_AL_alloc
// RELOC: 0x24 REL32 _FUN_00597460
template struct Vec8Push<Tag04, 2147483648u>;
// FUNCTION: SpinTires.exe 0x008a52d0 ?Push@?$Vec8Push@UTag05@exe_al@@$0IAAAAAAA@@exe_al@@QAEHPAX@Z size=71
// RELOC: 0x1f DIR32 _g_AL_alloc
// RELOC: 0x24 REL32 _FUN_00597460
template struct Vec8Push<Tag05, 2147483648u>;
// FUNCTION: SpinTires.exe 0x008aa370 ?Push@?$Vec8Push@UTag06@exe_al@@$0IAAAAAAA@@exe_al@@QAEHPAX@Z size=71
// RELOC: 0x1f DIR32 _g_AL_alloc
// RELOC: 0x24 REL32 _FUN_00597460
template struct Vec8Push<Tag06, 2147483648u>;
// FUNCTION: SpinTires.exe 0x008aa3c0 ?Push@?$Vec8Push@UTag07@exe_al@@$0IAAAAAAA@@exe_al@@QAEHPAX@Z size=71
// RELOC: 0x1f DIR32 _g_AL_alloc
// RELOC: 0x24 REL32 _FUN_00597460
template struct Vec8Push<Tag07, 2147483648u>;
// FUNCTION: SpinTires.exe 0x008ab830 ?Push@?$Vec8Push@UTag08@exe_al@@$0IAAAAAAA@@exe_al@@QAEHPAX@Z size=71
// RELOC: 0x1f DIR32 _g_AL_alloc
// RELOC: 0x24 REL32 _FUN_00597460
template struct Vec8Push<Tag08, 2147483648u>;
// FUNCTION: SpinTires.exe 0x008ab880 ?Push@?$Vec8Push@UTag09@exe_al@@$0IAAAAAAA@@exe_al@@QAEHPAX@Z size=71
// RELOC: 0x1f DIR32 _g_AL_alloc
// RELOC: 0x24 REL32 _FUN_00597460
template struct Vec8Push<Tag09, 2147483648u>;
// FUNCTION: SpinTires.exe 0x008adb80 ?Push@?$Vec8Push@UTag10@exe_al@@$0IAAAAAAA@@exe_al@@QAEHPAX@Z size=71
// RELOC: 0x1f DIR32 _g_AL_alloc
// RELOC: 0x24 REL32 _FUN_00597460
template struct Vec8Push<Tag10, 2147483648u>;
// FUNCTION: SpinTires.exe 0x008adbd0 ?Push@?$Vec8Push@UTag11@exe_al@@$0IAAAAAAA@@exe_al@@QAEHPAX@Z size=71
// RELOC: 0x1f DIR32 _g_AL_alloc
// RELOC: 0x24 REL32 _FUN_00597460
template struct Vec8Push<Tag11, 2147483648u>;
// FUNCTION: SpinTires.exe 0x008adc20 ?Push@?$Vec8Push@UTag12@exe_al@@$0IAAAAAAA@@exe_al@@QAEHPAX@Z size=71
// RELOC: 0x1f DIR32 _g_AL_alloc
// RELOC: 0x24 REL32 _FUN_00597460
template struct Vec8Push<Tag12, 2147483648u>;
// FUNCTION: SpinTires.exe 0x008aa2d0 ?Push@?$Vec8Push@UTag13@exe_al@@$01@exe_al@@QAEHPAX@Z size=71
// RELOC: 0x1f DIR32 _g_AL_alloc
// RELOC: 0x24 REL32 _FUN_00597460
template struct Vec8Push<Tag13, 2u>;
// FUNCTION: SpinTires.exe 0x008ab7e0 ?Push@?$Vec8Push@UTag14@exe_al@@$01@exe_al@@QAEHPAX@Z size=71
// RELOC: 0x1f DIR32 _g_AL_alloc
// RELOC: 0x24 REL32 _FUN_00597460
template struct Vec8Push<Tag14, 2u>;
// FUNCTION: SpinTires.exe 0x008adb30 ?Push@?$Vec8Push@UTag15@exe_al@@$01@exe_al@@QAEHPAX@Z size=71
// RELOC: 0x1f DIR32 _g_AL_alloc
// RELOC: 0x24 REL32 _FUN_00597460
template struct Vec8Push<Tag15, 2u>;
// FUNCTION: SpinTires.exe 0x008aed30 ?Push@?$Vec8Push@UTag16@exe_al@@$01@exe_al@@QAEHPAX@Z size=71
// RELOC: 0x1f DIR32 _g_AL_alloc
// RELOC: 0x24 REL32 _FUN_00597460
template struct Vec8Push<Tag16, 2u>;
// FUNCTION: SpinTires.exe 0x008adae0 ?Push@?$Vec8Push@UTag17@exe_al@@$05@exe_al@@QAEHPAX@Z size=71
// RELOC: 0x1f DIR32 _g_AL_alloc
// RELOC: 0x24 REL32 _FUN_00597460
template struct Vec8Push<Tag17, 6u>;
// FUNCTION: SpinTires.exe 0x008af270 ?Push@?$Vec8Push@UTag18@exe_al@@$0DA@@exe_al@@QAEHPAX@Z size=71
// RELOC: 0x1f DIR32 _g_AL_alloc
// RELOC: 0x24 REL32 _FUN_00597460
template struct Vec8Push<Tag18, 48u>;
// FUNCTION: SpinTires.exe 0x008af2c0 ?Push@?$Vec8Push@UTag19@exe_al@@$0BA@@exe_al@@QAEHPAX@Z size=71
// RELOC: 0x1f DIR32 _g_AL_alloc
// RELOC: 0x24 REL32 _FUN_00597460
template struct Vec8Push<Tag19, 16u>;
// FUNCTION: SpinTires.exe 0x008aa320 ?Push@?$Vec8Push@UTag20@exe_al@@$00@exe_al@@QAEHPAX@Z size=71
// RELOC: 0x1f DIR32 _g_AL_alloc
// RELOC: 0x24 REL32 _FUN_00597460
template struct Vec8Push<Tag20, 1u>;

template <typename T>
void RelHolder<T>::Release() {
    if (m_p)
        FUN_005953e0(m_p);
    m_p = 0;
}

// FUNCTION: SpinTires.exe 0x008a2670 ?Release@?$RelHolder@UTag00@exe_al@@@exe_al@@QAEXXZ size=22
template struct RelHolder<Tag00>;
// FUNCTION: SpinTires.exe 0x008a4e80 ?Release@?$RelHolder@UTag01@exe_al@@@exe_al@@QAEXXZ size=22
template struct RelHolder<Tag01>;
// FUNCTION: SpinTires.exe 0x008a9290 ?Release@?$RelHolder@UTag02@exe_al@@@exe_al@@QAEXXZ size=22
template struct RelHolder<Tag02>;
// FUNCTION: SpinTires.exe 0x008ab4e0 ?Release@?$RelHolder@UTag03@exe_al@@@exe_al@@QAEXXZ size=22
template struct RelHolder<Tag03>;
// FUNCTION: SpinTires.exe 0x008ae7d0 ?Release@?$RelHolder@UTag04@exe_al@@@exe_al@@QAEXXZ size=22
template struct RelHolder<Tag04>;
// FUNCTION: SpinTires.exe 0x008aefb0 ?Release@?$RelHolder@UTag05@exe_al@@@exe_al@@QAEXXZ size=22
template struct RelHolder<Tag05>;
// FUNCTION: SpinTires.exe 0x008b6600 ?Release@?$RelHolder@UTag06@exe_al@@@exe_al@@QAEXXZ size=22
template struct RelHolder<Tag06>;
// FUNCTION: SpinTires.exe 0x008ba250 ?Release@?$RelHolder@UTag07@exe_al@@@exe_al@@QAEXXZ size=22
template struct RelHolder<Tag07>;

template <typename T>
void Vec8Reset<T>::Reset() {
    m_count = 0;
    if (!(m_cap & 0x80000000)) {
        g_AL_alloc.m_vtbl->m_free(&g_AL_alloc, m_data, (m_cap & 0x3fffffff) * 8);
    }
    m_data = 0;
    m_cap = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x8a2d90 ?Reset@?$Vec8Reset@UTag00@exe_al@@@exe_al@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_AL_alloc
// RELOC: 0x2a DIR32 _g_AL_alloc
template struct Vec8Reset<Tag00>;
// FUNCTION: SpinTires.exe 0x8a2e40 ?Reset@?$Vec8Reset@UTag01@exe_al@@@exe_al@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_AL_alloc
// RELOC: 0x2a DIR32 _g_AL_alloc
template struct Vec8Reset<Tag01>;
// FUNCTION: SpinTires.exe 0x8a3120 ?Reset@?$Vec8Reset@UTag02@exe_al@@@exe_al@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_AL_alloc
// RELOC: 0x2a DIR32 _g_AL_alloc
template struct Vec8Reset<Tag02>;
// FUNCTION: SpinTires.exe 0x8a5140 ?Reset@?$Vec8Reset@UTag03@exe_al@@@exe_al@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_AL_alloc
// RELOC: 0x2a DIR32 _g_AL_alloc
template struct Vec8Reset<Tag03>;
// FUNCTION: SpinTires.exe 0x8a51d0 ?Reset@?$Vec8Reset@UTag04@exe_al@@@exe_al@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_AL_alloc
// RELOC: 0x2a DIR32 _g_AL_alloc
template struct Vec8Reset<Tag04>;
// FUNCTION: SpinTires.exe 0x8a5320 ?Reset@?$Vec8Reset@UTag05@exe_al@@@exe_al@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_AL_alloc
// RELOC: 0x2a DIR32 _g_AL_alloc
template struct Vec8Reset<Tag05>;
// FUNCTION: SpinTires.exe 0x8a9d10 ?Reset@?$Vec8Reset@UTag06@exe_al@@@exe_al@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_AL_alloc
// RELOC: 0x2a DIR32 _g_AL_alloc
template struct Vec8Reset<Tag06>;
// FUNCTION: SpinTires.exe 0x8aa000 ?Reset@?$Vec8Reset@UTag07@exe_al@@@exe_al@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_AL_alloc
// RELOC: 0x2a DIR32 _g_AL_alloc
template struct Vec8Reset<Tag07>;
// FUNCTION: SpinTires.exe 0x8aa0a0 ?Reset@?$Vec8Reset@UTag08@exe_al@@@exe_al@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_AL_alloc
// RELOC: 0x2a DIR32 _g_AL_alloc
template struct Vec8Reset<Tag08>;
// FUNCTION: SpinTires.exe 0x8aa270 ?Reset@?$Vec8Reset@UTag09@exe_al@@@exe_al@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_AL_alloc
// RELOC: 0x2a DIR32 _g_AL_alloc
template struct Vec8Reset<Tag09>;
// FUNCTION: SpinTires.exe 0x8aa5a0 ?Reset@?$Vec8Reset@UTag10@exe_al@@@exe_al@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_AL_alloc
// RELOC: 0x2a DIR32 _g_AL_alloc
template struct Vec8Reset<Tag10>;
// FUNCTION: SpinTires.exe 0x8ab6f0 ?Reset@?$Vec8Reset@UTag11@exe_al@@@exe_al@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_AL_alloc
// RELOC: 0x2a DIR32 _g_AL_alloc
template struct Vec8Reset<Tag11>;
// FUNCTION: SpinTires.exe 0x8ab780 ?Reset@?$Vec8Reset@UTag12@exe_al@@@exe_al@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_AL_alloc
// RELOC: 0x2a DIR32 _g_AL_alloc
template struct Vec8Reset<Tag12>;
// FUNCTION: SpinTires.exe 0x8ab8d0 ?Reset@?$Vec8Reset@UTag13@exe_al@@@exe_al@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_AL_alloc
// RELOC: 0x2a DIR32 _g_AL_alloc
template struct Vec8Reset<Tag13>;
// FUNCTION: SpinTires.exe 0x8ad9f0 ?Reset@?$Vec8Reset@UTag14@exe_al@@@exe_al@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_AL_alloc
// RELOC: 0x2a DIR32 _g_AL_alloc
template struct Vec8Reset<Tag14>;
// FUNCTION: SpinTires.exe 0x8ada80 ?Reset@?$Vec8Reset@UTag15@exe_al@@@exe_al@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_AL_alloc
// RELOC: 0x2a DIR32 _g_AL_alloc
template struct Vec8Reset<Tag15>;
// FUNCTION: SpinTires.exe 0x8adc90 ?Reset@?$Vec8Reset@UTag16@exe_al@@@exe_al@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_AL_alloc
// RELOC: 0x2a DIR32 _g_AL_alloc
template struct Vec8Reset<Tag16>;
// FUNCTION: SpinTires.exe 0x8aec40 ?Reset@?$Vec8Reset@UTag17@exe_al@@@exe_al@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_AL_alloc
// RELOC: 0x2a DIR32 _g_AL_alloc
template struct Vec8Reset<Tag17>;
// FUNCTION: SpinTires.exe 0x8aecd0 ?Reset@?$Vec8Reset@UTag18@exe_al@@@exe_al@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_AL_alloc
// RELOC: 0x2a DIR32 _g_AL_alloc
template struct Vec8Reset<Tag18>;
// FUNCTION: SpinTires.exe 0x8aedd0 ?Reset@?$Vec8Reset@UTag19@exe_al@@@exe_al@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_AL_alloc
// RELOC: 0x2a DIR32 _g_AL_alloc
template struct Vec8Reset<Tag19>;
// FUNCTION: SpinTires.exe 0x8af180 ?Reset@?$Vec8Reset@UTag20@exe_al@@@exe_al@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_AL_alloc
// RELOC: 0x2a DIR32 _g_AL_alloc
template struct Vec8Reset<Tag20>;
// FUNCTION: SpinTires.exe 0x8af210 ?Reset@?$Vec8Reset@UTag21@exe_al@@@exe_al@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_AL_alloc
// RELOC: 0x2a DIR32 _g_AL_alloc
template struct Vec8Reset<Tag21>;
// FUNCTION: SpinTires.exe 0x8af310 ?Reset@?$Vec8Reset@UTag22@exe_al@@@exe_al@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_AL_alloc
// RELOC: 0x2a DIR32 _g_AL_alloc
template struct Vec8Reset<Tag22>;

template <typename T>
int Get0Of<T>::Get() const {
    return m_v;
}

// FUNCTION: SpinTires.exe 0x008a2690 ?Get@?$Get0Of@UTag00@exe_al@@@exe_al@@QBEHXZ size=3
template struct Get0Of<Tag00>;
// FUNCTION: SpinTires.exe 0x008a26f0 ?Get@?$Get0Of@UTag01@exe_al@@@exe_al@@QBEHXZ size=3
template struct Get0Of<Tag01>;
// FUNCTION: SpinTires.exe 0x008a2710 ?Get@?$Get0Of@UTag02@exe_al@@@exe_al@@QBEHXZ size=3
template struct Get0Of<Tag02>;
// FUNCTION: SpinTires.exe 0x008a2970 ?Get@?$Get0Of@UTag03@exe_al@@@exe_al@@QBEHXZ size=3
template struct Get0Of<Tag03>;
// FUNCTION: SpinTires.exe 0x008a4ea0 ?Get@?$Get0Of@UTag04@exe_al@@@exe_al@@QBEHXZ size=3
template struct Get0Of<Tag04>;
// FUNCTION: SpinTires.exe 0x008a4eb0 ?Get@?$Get0Of@UTag05@exe_al@@@exe_al@@QBEHXZ size=3
template struct Get0Of<Tag05>;
// FUNCTION: SpinTires.exe 0x008a4fd0 ?Get@?$Get0Of@UTag06@exe_al@@@exe_al@@QBEHXZ size=3
template struct Get0Of<Tag06>;
// FUNCTION: SpinTires.exe 0x008a9380 ?Get@?$Get0Of@UTag07@exe_al@@@exe_al@@QBEHXZ size=3
template struct Get0Of<Tag07>;
// FUNCTION: SpinTires.exe 0x008a97c0 ?Get@?$Get0Of@UTag08@exe_al@@@exe_al@@QBEHXZ size=3
template struct Get0Of<Tag08>;
// FUNCTION: SpinTires.exe 0x008ab500 ?Get@?$Get0Of@UTag09@exe_al@@@exe_al@@QBEHXZ size=3
template struct Get0Of<Tag09>;
// FUNCTION: SpinTires.exe 0x008ab510 ?Get@?$Get0Of@UTag10@exe_al@@@exe_al@@QBEHXZ size=3
template struct Get0Of<Tag10>;
// FUNCTION: SpinTires.exe 0x008ab5f0 ?Get@?$Get0Of@UTag11@exe_al@@@exe_al@@QBEHXZ size=3
template struct Get0Of<Tag11>;
// FUNCTION: SpinTires.exe 0x008abb80 ?Get@?$Get0Of@UTag12@exe_al@@@exe_al@@QBEHXZ size=3
template struct Get0Of<Tag12>;
// FUNCTION: SpinTires.exe 0x008abbc0 ?Get@?$Get0Of@UTag13@exe_al@@@exe_al@@QBEHXZ size=3
template struct Get0Of<Tag13>;
// FUNCTION: SpinTires.exe 0x008ae7f0 ?Get@?$Get0Of@UTag14@exe_al@@@exe_al@@QBEHXZ size=3
template struct Get0Of<Tag14>;
// FUNCTION: SpinTires.exe 0x008aeb40 ?Get@?$Get0Of@UTag15@exe_al@@@exe_al@@QBEHXZ size=3
template struct Get0Of<Tag15>;
// FUNCTION: SpinTires.exe 0x008aefd0 ?Get@?$Get0Of@UTag16@exe_al@@@exe_al@@QBEHXZ size=3
template struct Get0Of<Tag16>;
// FUNCTION: SpinTires.exe 0x008af080 ?Get@?$Get0Of@UTag17@exe_al@@@exe_al@@QBEHXZ size=3
template struct Get0Of<Tag17>;
// FUNCTION: SpinTires.exe 0x008b2120 ?Get@?$Get0Of@UTag18@exe_al@@@exe_al@@QBEHXZ size=3
template struct Get0Of<Tag18>;
// FUNCTION: SpinTires.exe 0x008b3bb0 ?Get@?$Get0Of@UTag19@exe_al@@@exe_al@@QBEHXZ size=3
template struct Get0Of<Tag19>;
// FUNCTION: SpinTires.exe 0x008b6300 ?Get@?$Get0Of@UTag20@exe_al@@@exe_al@@QBEHXZ size=3
template struct Get0Of<Tag20>;
// FUNCTION: SpinTires.exe 0x008b63f0 ?Get@?$Get0Of@UTag21@exe_al@@@exe_al@@QBEHXZ size=3
template struct Get0Of<Tag21>;
// FUNCTION: SpinTires.exe 0x008b6490 ?Get@?$Get0Of@UTag22@exe_al@@@exe_al@@QBEHXZ size=3
template struct Get0Of<Tag22>;
// FUNCTION: SpinTires.exe 0x008b6a20 ?Get@?$Get0Of@UTag23@exe_al@@@exe_al@@QBEHXZ size=3
template struct Get0Of<Tag23>;
// FUNCTION: SpinTires.exe 0x008baf30 ?Get@?$Get0Of@UTag24@exe_al@@@exe_al@@QBEHXZ size=3
template struct Get0Of<Tag24>;
// FUNCTION: SpinTires.exe 0x008baf40 ?Get@?$Get0Of@UTag25@exe_al@@@exe_al@@QBEHXZ size=3
template struct Get0Of<Tag25>;
// FUNCTION: SpinTires.exe 0x008bd370 ?Get@?$Get0Of@UTag26@exe_al@@@exe_al@@QBEHXZ size=3
template struct Get0Of<Tag26>;
// FUNCTION: SpinTires.exe 0x008bd3f0 ?Get@?$Get0Of@UTag27@exe_al@@@exe_al@@QBEHXZ size=3
template struct Get0Of<Tag27>;
// FUNCTION: SpinTires.exe 0x008bd470 ?Get@?$Get0Of@UTag28@exe_al@@@exe_al@@QBEHXZ size=3
template struct Get0Of<Tag28>;
// FUNCTION: SpinTires.exe 0x008bfbc0 ?Get@?$Get0Of@UTag29@exe_al@@@exe_al@@QBEHXZ size=3
template struct Get0Of<Tag29>;

template <typename T>
int Get4Of<T>::Get() const {
    return m_v;
}

// FUNCTION: SpinTires.exe 0x008a26e0 ?Get@?$Get4Of@UTag00@exe_al@@@exe_al@@QBEHXZ size=4
template struct Get4Of<Tag00>;
// FUNCTION: SpinTires.exe 0x008a2780 ?Get@?$Get4Of@UTag01@exe_al@@@exe_al@@QBEHXZ size=4
template struct Get4Of<Tag01>;
// FUNCTION: SpinTires.exe 0x008a4f00 ?Get@?$Get4Of@UTag02@exe_al@@@exe_al@@QBEHXZ size=4
template struct Get4Of<Tag02>;
// FUNCTION: SpinTires.exe 0x008a91f0 ?Get@?$Get4Of@UTag03@exe_al@@@exe_al@@QBEHXZ size=4
template struct Get4Of<Tag03>;
// FUNCTION: SpinTires.exe 0x008a9270 ?Get@?$Get4Of@UTag04@exe_al@@@exe_al@@QBEHXZ size=4
template struct Get4Of<Tag04>;
// FUNCTION: SpinTires.exe 0x008a93d0 ?Get@?$Get4Of@UTag05@exe_al@@@exe_al@@QBEHXZ size=4
template struct Get4Of<Tag05>;
// FUNCTION: SpinTires.exe 0x008ab560 ?Get@?$Get4Of@UTag06@exe_al@@@exe_al@@QBEHXZ size=4
template struct Get4Of<Tag06>;
// FUNCTION: SpinTires.exe 0x008abcb0 ?Get@?$Get4Of@UTag07@exe_al@@@exe_al@@QBEHXZ size=4
template struct Get4Of<Tag07>;
// FUNCTION: SpinTires.exe 0x008ae840 ?Get@?$Get4Of@UTag08@exe_al@@@exe_al@@QBEHXZ size=4
template struct Get4Of<Tag08>;
// FUNCTION: SpinTires.exe 0x008af020 ?Get@?$Get4Of@UTag09@exe_al@@@exe_al@@QBEHXZ size=4
template struct Get4Of<Tag09>;
// FUNCTION: SpinTires.exe 0x008b20b0 ?Get@?$Get4Of@UTag10@exe_al@@@exe_al@@QBEHXZ size=4
template struct Get4Of<Tag10>;
// FUNCTION: SpinTires.exe 0x008b3ba0 ?Get@?$Get4Of@UTag11@exe_al@@@exe_al@@QBEHXZ size=4
template struct Get4Of<Tag11>;
// FUNCTION: SpinTires.exe 0x008bb0b0 ?Get@?$Get4Of@UTag12@exe_al@@@exe_al@@QBEHXZ size=4
template struct Get4Of<Tag12>;
// FUNCTION: SpinTires.exe 0x008bfbb0 ?Get@?$Get4Of@UTag13@exe_al@@@exe_al@@QBEHXZ size=4
template struct Get4Of<Tag13>;

template <typename T>
s32* Lea8Of<T>::Get() {
    return &m_v;
}

// FUNCTION: SpinTires.exe 0x008b4060 ?Get@?$Lea8Of@UTag00@exe_al@@@exe_al@@QAEPAHXZ size=4
template struct Lea8Of<Tag00>;
// FUNCTION: SpinTires.exe 0x008bf320 ?Get@?$Lea8Of@UTag01@exe_al@@@exe_al@@QAEPAHXZ size=4
template struct Lea8Of<Tag01>;

template <typename T>
void Swap3<T>::Swap(Swap3<T>* o) {
    s32 t;
    t = m_a; m_a = o->m_a; o->m_a = t;
    t = m_b; m_b = o->m_b; o->m_b = t;
    t = m_c; m_c = o->m_c; o->m_c = t;
}

// FUNCTION: SpinTires.exe 0x8a9200 ?Swap@?$Swap3@UTag00@exe_al@@@exe_al@@QAEXPAU12@@Z size=41
template struct Swap3<Tag00>;
// FUNCTION: SpinTires.exe 0x8abb90 ?Swap@?$Swap3@UTag01@exe_al@@@exe_al@@QAEXPAU12@@Z size=41
template struct Swap3<Tag01>;
// FUNCTION: SpinTires.exe 0x8abbd0 ?Swap@?$Swap3@UTag02@exe_al@@@exe_al@@QAEXPAU12@@Z size=41
template struct Swap3<Tag02>;

// Residue (register/schedule): target reuses eax for the out pointer after the
// compare is dead; base loads it into edx.
template <typename T>
void Check8<T>::Check(bool* r, int i) {
    bool v = i <= m_n;
    *r = v;
}

// FUNCTION: SpinTires.exe 0x8bd6c0 ?Check@?$Check8@UTag00@exe_al@@@exe_al@@QAEXPA_NH@Z size=19
template struct Check8<Tag00>;
// FUNCTION: SpinTires.exe 0x8bfcb0 ?Check@?$Check8@UTag01@exe_al@@@exe_al@@QAEXPA_NH@Z size=19
template struct Check8<Tag01>;
// FUNCTION: SpinTires.exe 0x8bdb00 ?Check@?$Check8@UTag02@exe_al@@@exe_al@@QAEXPA_NH@Z size=19
template struct Check8<Tag02>;


extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

struct VObjTLS {
    virtual void v0();
    virtual void v1(void*);
};

struct TDataTLS {
    u8 m_pad[0x2c];     // +0x00..+0x2B
    VObjTLS* m_obj;     // +0x2C
};

template <typename T>
void TlsCall1(void* p) {
    TDataTLS* td = (TDataTLS*)TlsGetValue(*reinterpret_cast<unsigned long*>(0x00CBA834));
    td->m_obj->v1(p);
}

// FUNCTION: SpinTires.exe 0x8a9590 ??$TlsCall1@UTag00@exe_al@@@exe_al@@YAXPAX@Z size=28
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
template void TlsCall1<Tag00>(void*);
// FUNCTION: SpinTires.exe 0x8be9f0 ??$TlsCall1@UTag01@exe_al@@@exe_al@@YAXPAX@Z size=28
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
template void TlsCall1<Tag01>(void*);
// FUNCTION: SpinTires.exe 0x8bea40 ??$TlsCall1@UTag02@exe_al@@@exe_al@@YAXPAX@Z size=28
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
template void TlsCall1<Tag02>(void*);
// FUNCTION: SpinTires.exe 0x8bea90 ??$TlsCall1@UTag03@exe_al@@@exe_al@@YAXPAX@Z size=28
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
template void TlsCall1<Tag03>(void*);

struct RetTLS {
    s32 m_f0;           // +0x00
    s16 m_f4;           // +0x04
};

struct ArgTLS {
    s32 m_f0;           // +0x00
    u16 m_f4;           // +0x04
};

struct VObjTLS2 {
    virtual void v0();
    virtual RetTLS* v1(int x);
    virtual void v2(ArgTLS* a, int n);
};

struct TDataTLS2 {
    u8 m_pad[0x2c];     // +0x00..+0x2B
    VObjTLS2* m_obj;    // +0x2C
};

template <typename T>
void TlsRetCall(int x) {
    TDataTLS2* td = (TDataTLS2*)TlsGetValue(*reinterpret_cast<unsigned long*>(0x00CBA834));
    RetTLS* r = td->m_obj->v1(x);
    r->m_f4 = (s16)x;
}

// FUNCTION: SpinTires.exe 0x8b6660 ??$TlsRetCall@UTag00@exe_al@@@exe_al@@YAXH@Z size=34
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void TlsRetCall<Tag00>(int);
// FUNCTION: SpinTires.exe 0x8bd230 ??$TlsRetCall@UTag01@exe_al@@@exe_al@@YAXH@Z size=34
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void TlsRetCall<Tag01>(int);
// FUNCTION: SpinTires.exe 0x8bfda0 ??$TlsRetCall@UTag02@exe_al@@@exe_al@@YAXH@Z size=34
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void TlsRetCall<Tag02>(int);
// FUNCTION: SpinTires.exe 0x8bfdd0 ??$TlsRetCall@UTag03@exe_al@@@exe_al@@YAXH@Z size=34
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void TlsRetCall<Tag03>(int);

template <typename T>
void TlsArgCall(ArgTLS* a) {
    TDataTLS2* td = (TDataTLS2*)TlsGetValue(*reinterpret_cast<unsigned long*>(0x00CBA834));
    td->m_obj->v2(a, a->m_f4);
}

// FUNCTION: SpinTires.exe 0x8b7590 ??$TlsArgCall@UTag00@exe_al@@@exe_al@@YAXPAUArgTLS@0@@Z size=35
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void TlsArgCall<Tag00>(ArgTLS*);
// FUNCTION: SpinTires.exe 0x8bd260 ??$TlsArgCall@UTag01@exe_al@@@exe_al@@YAXPAUArgTLS@0@@Z size=35
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void TlsArgCall<Tag01>(ArgTLS*);
// FUNCTION: SpinTires.exe 0x8bf2a0 ??$TlsArgCall@UTag02@exe_al@@@exe_al@@YAXPAUArgTLS@0@@Z size=35
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void TlsArgCall<Tag02>(ArgTLS*);

template <typename T, unsigned N>
void TlsFreeCall(void* p) {
    if (p) {
        TDataTLS2* td = (TDataTLS2*)TlsGetValue(*reinterpret_cast<unsigned long*>(0x00CBA834));
        td->m_obj->v2((ArgTLS*)p, N);
    }
}

// FUNCTION: SpinTires.exe 0x008ad090 ??$TlsFreeCall@UTag00@exe_al@@$07@exe_al@@YAXPAX@Z size=36
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
template void TlsFreeCall<Tag00, 8>(void*);
// FUNCTION: SpinTires.exe 0x008b6630 ??$TlsFreeCall@UTag01@exe_al@@$07@exe_al@@YAXPAX@Z size=36
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
template void TlsFreeCall<Tag01, 8>(void*);
// FUNCTION: SpinTires.exe 0x008b6690 ??$TlsFreeCall@UTag02@exe_al@@$07@exe_al@@YAXPAX@Z size=36
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
template void TlsFreeCall<Tag02, 8>(void*);
// FUNCTION: SpinTires.exe 0x008bea10 ??$TlsFreeCall@UTag03@exe_al@@$0M@@exe_al@@YAXPAX@Z size=36
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
template void TlsFreeCall<Tag03, 12>(void*);
// FUNCTION: SpinTires.exe 0x008bea60 ??$TlsFreeCall@UTag04@exe_al@@$0M@@exe_al@@YAXPAX@Z size=36
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
template void TlsFreeCall<Tag04, 12>(void*);
// FUNCTION: SpinTires.exe 0x008beab0 ??$TlsFreeCall@UTag05@exe_al@@$0M@@exe_al@@YAXPAX@Z size=36
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
template void TlsFreeCall<Tag05, 12>(void*);
// FUNCTION: SpinTires.exe 0x008a28a0 ??$TlsFreeCall@UTag06@exe_al@@$03@exe_al@@YAXPAX@Z size=36
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
template void TlsFreeCall<Tag06, 4>(void*);
// FUNCTION: SpinTires.exe 0x008ad000 ??$TlsFreeCall@UTag07@exe_al@@$03@exe_al@@YAXPAX@Z size=36
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
template void TlsFreeCall<Tag07, 4>(void*);

// ---------------------------------------------------------------------------
// Second-pass coverage: empty no-op methods (40 x 1 B bare `ret`).
// ---------------------------------------------------------------------------
template <typename T>
void EmptyObj<T>::Clear() {}

// FUNCTION: SpinTires.exe 0x0008a26c0 ?Clear@?$EmptyObj@UTag33@exe_al@@@exe_al@@QAEXXZ size=1
template struct EmptyObj<Tag33>;
// FUNCTION: SpinTires.exe 0x0008a2720 ?Clear@?$EmptyObj@UTag34@exe_al@@@exe_al@@QAEXXZ size=1
template struct EmptyObj<Tag34>;
// FUNCTION: SpinTires.exe 0x0008a2730 ?Clear@?$EmptyObj@UTag35@exe_al@@@exe_al@@QAEXXZ size=1
template struct EmptyObj<Tag35>;
// FUNCTION: SpinTires.exe 0x0008a2760 ?Clear@?$EmptyObj@UTag36@exe_al@@@exe_al@@QAEXXZ size=1
template struct EmptyObj<Tag36>;
// FUNCTION: SpinTires.exe 0x0008a2800 ?Clear@?$EmptyObj@UTag37@exe_al@@@exe_al@@QAEXXZ size=1
template struct EmptyObj<Tag37>;
// FUNCTION: SpinTires.exe 0x0008a4ee0 ?Clear@?$EmptyObj@UTag38@exe_al@@@exe_al@@QAEXXZ size=1
template struct EmptyObj<Tag38>;
// FUNCTION: SpinTires.exe 0x0008a4f40 ?Clear@?$EmptyObj@UTag39@exe_al@@@exe_al@@QAEXXZ size=1
template struct EmptyObj<Tag39>;
// FUNCTION: SpinTires.exe 0x0008a9190 ?Clear@?$EmptyObj@UTag40@exe_al@@@exe_al@@QAEXXZ size=1
template struct EmptyObj<Tag40>;
// FUNCTION: SpinTires.exe 0x0008a91d0 ?Clear@?$EmptyObj@UTag41@exe_al@@@exe_al@@QAEXXZ size=1
template struct EmptyObj<Tag41>;
// FUNCTION: SpinTires.exe 0x0008a9250 ?Clear@?$EmptyObj@UTag42@exe_al@@@exe_al@@QAEXXZ size=1
template struct EmptyObj<Tag42>;
// FUNCTION: SpinTires.exe 0x0008a9300 ?Clear@?$EmptyObj@UTag43@exe_al@@@exe_al@@QAEXXZ size=1
template struct EmptyObj<Tag43>;
// FUNCTION: SpinTires.exe 0x0008a9340 ?Clear@?$EmptyObj@UTag44@exe_al@@@exe_al@@QAEXXZ size=1
template struct EmptyObj<Tag44>;
// FUNCTION: SpinTires.exe 0x0008a93b0 ?Clear@?$EmptyObj@UTag45@exe_al@@@exe_al@@QAEXXZ size=1
template struct EmptyObj<Tag45>;
// FUNCTION: SpinTires.exe 0x0008a9560 ?Clear@?$EmptyObj@UTag46@exe_al@@@exe_al@@QAEXXZ size=1
template struct EmptyObj<Tag46>;
// FUNCTION: SpinTires.exe 0x0008a9570 ?Clear@?$EmptyObj@UTag47@exe_al@@@exe_al@@QAEXXZ size=1
template struct EmptyObj<Tag47>;
// FUNCTION: SpinTires.exe 0x0008ab540 ?Clear@?$EmptyObj@UTag48@exe_al@@@exe_al@@QAEXXZ size=1
template struct EmptyObj<Tag48>;
// FUNCTION: SpinTires.exe 0x0008ab5a0 ?Clear@?$EmptyObj@UTag49@exe_al@@@exe_al@@QAEXXZ size=1
template struct EmptyObj<Tag49>;
// FUNCTION: SpinTires.exe 0x0008abc60 ?Clear@?$EmptyObj@UTag50@exe_al@@@exe_al@@QAEXXZ size=1
template struct EmptyObj<Tag50>;
// FUNCTION: SpinTires.exe 0x0008abc90 ?Clear@?$EmptyObj@UTag51@exe_al@@@exe_al@@QAEXXZ size=1
template struct EmptyObj<Tag51>;
// FUNCTION: SpinTires.exe 0x0008abcf0 ?Clear@?$EmptyObj@UTag52@exe_al@@@exe_al@@QAEXXZ size=1
template struct EmptyObj<Tag52>;
// FUNCTION: SpinTires.exe 0x0008ae820 ?Clear@?$EmptyObj@UTag53@exe_al@@@exe_al@@QAEXXZ size=1
template struct EmptyObj<Tag53>;
// FUNCTION: SpinTires.exe 0x0008ae880 ?Clear@?$EmptyObj@UTag54@exe_al@@@exe_al@@QAEXXZ size=1
template struct EmptyObj<Tag54>;
// FUNCTION: SpinTires.exe 0x0008af000 ?Clear@?$EmptyObj@UTag55@exe_al@@@exe_al@@QAEXXZ size=1
template struct EmptyObj<Tag55>;
// FUNCTION: SpinTires.exe 0x0008af060 ?Clear@?$EmptyObj@UTag56@exe_al@@@exe_al@@QAEXXZ size=1
template struct EmptyObj<Tag56>;
// FUNCTION: SpinTires.exe 0x0008b2090 ?Clear@?$EmptyObj@UTag57@exe_al@@@exe_al@@QAEXXZ size=1
template struct EmptyObj<Tag57>;
// FUNCTION: SpinTires.exe 0x0008b20f0 ?Clear@?$EmptyObj@UTag58@exe_al@@@exe_al@@QAEXXZ size=1
template struct EmptyObj<Tag58>;
// FUNCTION: SpinTires.exe 0x0008b6330 ?Clear@?$EmptyObj@UTag59@exe_al@@@exe_al@@QAEXXZ size=1
template struct EmptyObj<Tag59>;
// FUNCTION: SpinTires.exe 0x0008b6380 ?Clear@?$EmptyObj@UTag60@exe_al@@@exe_al@@QAEXXZ size=1
template struct EmptyObj<Tag60>;
// FUNCTION: SpinTires.exe 0x0008b63d0 ?Clear@?$EmptyObj@UTag61@exe_al@@@exe_al@@QAEXXZ size=1
template struct EmptyObj<Tag61>;
// FUNCTION: SpinTires.exe 0x0008b6440 ?Clear@?$EmptyObj@UTag62@exe_al@@@exe_al@@QAEXXZ size=1
template struct EmptyObj<Tag62>;
// FUNCTION: SpinTires.exe 0x0008b6450 ?Clear@?$EmptyObj@UTag63@exe_al@@@exe_al@@QAEXXZ size=1
template struct EmptyObj<Tag63>;
// FUNCTION: SpinTires.exe 0x0008b64c0 ?Clear@?$EmptyObj@UTag64@exe_al@@@exe_al@@QAEXXZ size=1
template struct EmptyObj<Tag64>;
// FUNCTION: SpinTires.exe 0x0008b6520 ?Clear@?$EmptyObj@UTag65@exe_al@@@exe_al@@QAEXXZ size=1
template struct EmptyObj<Tag65>;
// FUNCTION: SpinTires.exe 0x0008b6620 ?Clear@?$EmptyObj@UTag66@exe_al@@@exe_al@@QAEXXZ size=1
template struct EmptyObj<Tag66>;
// FUNCTION: SpinTires.exe 0x0008bd330 ?Clear@?$EmptyObj@UTag67@exe_al@@@exe_al@@QAEXXZ size=1
template struct EmptyObj<Tag67>;
// FUNCTION: SpinTires.exe 0x0008bd340 ?Clear@?$EmptyObj@UTag68@exe_al@@@exe_al@@QAEXXZ size=1
template struct EmptyObj<Tag68>;
// FUNCTION: SpinTires.exe 0x0008bd3b0 ?Clear@?$EmptyObj@UTag69@exe_al@@@exe_al@@QAEXXZ size=1
template struct EmptyObj<Tag69>;
// FUNCTION: SpinTires.exe 0x0008bd3c0 ?Clear@?$EmptyObj@UTag70@exe_al@@@exe_al@@QAEXXZ size=1
template struct EmptyObj<Tag70>;
// FUNCTION: SpinTires.exe 0x0008bd430 ?Clear@?$EmptyObj@UTag71@exe_al@@@exe_al@@QAEXXZ size=1
template struct EmptyObj<Tag71>;
// FUNCTION: SpinTires.exe 0x0008bd440 ?Clear@?$EmptyObj@UTag72@exe_al@@@exe_al@@QAEXXZ size=1
template struct EmptyObj<Tag72>;

// Vtable installers: store one constant vtable address into +0 (7 B).
template <typename T>
void VtblStore<T>::Set() { m_vtbl = &g_AL_vtbl_8a0f20; }
template <>
void VtblStore<Tag34>::Set() { m_vtbl = &g_AL_vtbl_8abae0; }
template <>
void VtblStore<Tag36>::Set() { m_vtbl = &g_AL_vtbl_8abae0; }

// FUNCTION: SpinTires.exe 0x008a0f20 ?Set@?$VtblStore@UTag33@exe_al@@@exe_al@@QAEXXZ size=7
// RELOC: 0x2 DIR32 _g_AL_vtbl_8a0f20
template struct VtblStore<Tag33>;
// FUNCTION: SpinTires.exe 0x008abae0 ?Set@?$VtblStore@UTag34@exe_al@@@exe_al@@QAEXXZ size=7
// RELOC: 0x2 DIR32 _g_AL_vtbl_8abae0
template struct VtblStore<Tag34>;
// FUNCTION: SpinTires.exe 0x008abb10 ?Set@?$VtblStore@UTag35@exe_al@@@exe_al@@QAEXXZ size=7
// RELOC: 0x2 DIR32 _g_AL_vtbl_8a0f20
template struct VtblStore<Tag35>;
// FUNCTION: SpinTires.exe 0x008abb30 ?Set@?$VtblStore@UTag36@exe_al@@@exe_al@@QAEXXZ size=7
// RELOC: 0x2 DIR32 _g_AL_vtbl_8abae0
template struct VtblStore<Tag36>;

// FUNCTION: SpinTires.exe 0x008ad1d0 ?Set@VtblStoreRet4@exe_al@@QAEPAXH@Z size=11
// RELOC: 0x4 DIR32 _g_AL_vtbl_8abae0
void* VtblStoreRet4::Set(int) { m_vtbl = &g_AL_vtbl_8abae0; return this; }

// Compact field views (3-7 B each).
// FUNCTION: SpinTires.exe 0x008a0ec0 ?Get@WordAtC@exe_al@@QBEIXZ size=5
unsigned WordAtC::Get() const { return m_val; }

// FUNCTION: SpinTires.exe 0x008bd0f0 ?Get@IntAt8@exe_al@@QBEHXZ size=4
int IntAt8::Get() const { return m_val; }

// FUNCTION: SpinTires.exe 0x008bff70 ?Get@IntAt10@exe_al@@QBEHXZ size=4
int IntAt10::Get() const { return m_val; }

// FUNCTION: SpinTires.exe 0x008a32c0 ?Get@IntAt90@exe_al@@QBEHXZ size=7
int IntAt90::Get() const { return m_val; }

// FUNCTION: SpinTires.exe 0x008b4070 ?Addr@PtrAt14@exe_al@@QAEPAPAHXZ size=4
int** PtrAt14::Addr() { return &m_p; }

// FUNCTION: SpinTires.exe 0x008bf330 ?Addr@PtrAt38@exe_al@@QAEPAPAHXZ size=4
int** PtrAt38::Addr() { return &m_p; }

// FUNCTION: SpinTires.exe 0x008bf310 ?Self@IdentityRet@exe_al@@QBEHXZ size=3
int IdentityRet::Self() const { return (int)this; }

// FUNCTION: SpinTires.exe 0x008ba230 ?SelfArg@IdentityRet@exe_al@@QBEHH@Z size=5
int IdentityRet::SelfArg(int) const { return (int)this; }

// Tail-call forwarders (5 B each).
// FUNCTION: SpinTires.exe 0x008b6530 ??$ThunkTo595ad0@UTag44@exe_al@@@exe_al@@YAXXZ size=5
// RELOC: 0x1 REL32 _FUN_00595ad0
template void ThunkTo595ad0<Tag44>();
// FUNCTION: SpinTires.exe 0x008ba200 ??$ThunkTo5bf130@UTag44@exe_al@@@exe_al@@YAXXZ size=5
// RELOC: 0x1 REL32 _FUN_005bf130
template void ThunkTo5bf130<Tag44>();
// FUNCTION: SpinTires.exe 0x008bfb80 ??$ThunkTo5bf130@UTag45@exe_al@@@exe_al@@YAXXZ size=5
// RELOC: 0x1 REL32 _FUN_005bf130
template void ThunkTo5bf130<Tag45>();
// FUNCTION: SpinTires.exe 0x008bfb90 ??$ThunkTo5bf130@UTag46@exe_al@@@exe_al@@YAXXZ size=5
// RELOC: 0x1 REL32 _FUN_005bf130
template void ThunkTo5bf130<Tag46>();
// FUNCTION: SpinTires.exe 0x008bc6b0 ??$ThunkTo8cb430@UTag44@exe_al@@@exe_al@@YAXXZ size=5
// RELOC: 0x1 REL32 _FUN_008cb430
template void ThunkTo8cb430<Tag44>();
// FUNCTION: SpinTires.exe 0x008bc6c0 ??$ThunkTo8cb450@UTag44@exe_al@@@exe_al@@YAXXZ size=5
// RELOC: 0x1 REL32 _FUN_008cb450
template void ThunkTo8cb450<Tag44>();
// FUNCTION: SpinTires.exe 0x008ba960 ??$ThunkToD2d10b@UTag44@exe_al@@@exe_al@@YAXXZ size=5
// RELOC: 0x1 REL32 _FUN_00d2d10b
template void ThunkToD2d10b<Tag44>();
// FUNCTION: SpinTires.exe 0x008baa7a ??$ThunkToD2d127@UTag44@exe_al@@@exe_al@@YAXXZ size=5
// RELOC: 0x1 REL32 _FUN_00d2d127
template void ThunkToD2d127<Tag44>();
// Capacity-doubling reservation family over FUN_005973d0 (49 B each).
template <typename T, unsigned Elem>
int CapGrowArg<T, Elem>::Grow(Allocator* alloc, int need) {
    int cap = m_cap & 0x3fffffff;
    if (cap < need) {
        cap += cap;
        if (need >= cap)
            cap = need;
        return FUN_005973d0(alloc, this, cap, Elem);
    }
    return 0;
}

template <typename T, unsigned Elem>
int CapGrowG02C<T, Elem>::Grow(int need) {
    int cap = m_cap & 0x3fffffff;
    if (cap < need) {
        cap += cap;
        if (need >= cap)
            cap = need;
        return FUN_005973d0(&g_AL_alloc_00c9d02c, this, cap, Elem);
    }
    return 0;
}

template <typename T, unsigned Elem>
int CapGrowG034<T, Elem>::Grow(int need) {
    int cap = m_cap & 0x3fffffff;
    if (cap < need) {
        cap += cap;
        if (need >= cap)
            cap = need;
        return FUN_005973d0(&g_AL_alloc_00c9d034, this, cap, Elem);
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x008a29e0 ?Grow@?$CapGrowArg@UTag47@exe_al@@$0CA@@exe_al@@QAEHPAUAllocator@2@H@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
template struct CapGrowArg<Tag47, 32>;
// FUNCTION: SpinTires.exe 0x008a92c0 ?Grow@?$CapGrowArg@UTag48@exe_al@@$07@exe_al@@QAEHPAUAllocator@2@H@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
template struct CapGrowArg<Tag48, 8>;
// FUNCTION: SpinTires.exe 0x008a99b0 ?Grow@?$CapGrowArg@UTag49@exe_al@@$07@exe_al@@QAEHPAUAllocator@2@H@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
template struct CapGrowArg<Tag49, 8>;
// FUNCTION: SpinTires.exe 0x008ad270 ?Grow@?$CapGrowArg@UTag50@exe_al@@$05@exe_al@@QAEHPAUAllocator@2@H@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
template struct CapGrowArg<Tag50, 6>;
// FUNCTION: SpinTires.exe 0x008b6ae0 ?Grow@?$CapGrowArg@UTag51@exe_al@@$01@exe_al@@QAEHPAUAllocator@2@H@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
template struct CapGrowArg<Tag51, 2>;
// FUNCTION: SpinTires.exe 0x008b6b20 ?Grow@?$CapGrowArg@UTag52@exe_al@@$07@exe_al@@QAEHPAUAllocator@2@H@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
template struct CapGrowArg<Tag52, 8>;

// FUNCTION: SpinTires.exe 0x008a5040 ?Grow@?$CapGrowG02C@UTag53@exe_al@@$0CA@@exe_al@@QAEHH@Z size=49
// RELOC: 0x1d DIR32 _g_AL_alloc_00c9d02c
// RELOC: 0x22 REL32 _FUN_005973d0
template struct CapGrowG02C<Tag53, 32>;
// FUNCTION: SpinTires.exe 0x008ad7f0 ?Grow@?$CapGrowG034@UTag54@exe_al@@$05@exe_al@@QAEHH@Z size=49
// RELOC: 0x1d DIR32 _g_AL_alloc_00c9d034
// RELOC: 0x22 REL32 _FUN_005973d0
template struct CapGrowG034<Tag54, 6>;
// FUNCTION: SpinTires.exe 0x008ad8b0 ?Grow@?$CapGrowG02C@UTag55@exe_al@@$03@exe_al@@QAEHH@Z size=49
// RELOC: 0x1d DIR32 _g_AL_alloc_00c9d02c
// RELOC: 0x22 REL32 _FUN_005973d0
template struct CapGrowG02C<Tag55, 4>;
// Vtable slot dispatchers (7 B / 10 B).
typedef void (*DispatchFn)();
// Int-returning __thiscall slot dispatch forces `jmp eax` (void dispatch gave
// `mov edx,[eax+0x10]; jmp edx`).
// FUNCTION: SpinTires.exe 0x008b65f0 ?Call@Dispatch10@exe_al@@QAEHXZ size=7
int Dispatch10::Call() {
    typedef int (__thiscall *Fn)(Dispatch10*);
    void** const vt = *reinterpret_cast<void***>(this);
    Fn fn = (Fn)vt[4];
    return fn(this);
}

// FUNCTION: SpinTires.exe 0x008bd0c0 ?Call@Dispatch0C@exe_al@@QAEXXZ size=10
void Dispatch0C::Call() {
    DispatchFn f = (DispatchFn)((void**)*m_obj)[3];
    f();
}

// Free a vector's storage through the global allocator (40 B each).
template <typename T>
void FreeBytes<T>::Free() {
    if (!(m_cap & 0x80000000u)) {
        Alloc2* a = &g_AL_alloc_00c9d034;
        a->m_vtbl->m_free(a, m_data, m_count * 8 + 8);
    }
}

// FUNCTION: SpinTires.exe 0x008bdcf0 ?Free@?$FreeBytes@UTag56@exe_al@@@exe_al@@QAEXXZ size=40
// RELOC: 0x18 DIR32 _g_AL_alloc_00c9d034
// RELOC: 0x21 DIR32 _g_AL_alloc_00c9d034
template struct FreeBytes<Tag56>;
// FUNCTION: SpinTires.exe 0x008be1f0 ?Free@?$FreeBytes@UTag57@exe_al@@@exe_al@@QAEXXZ size=40
// RELOC: 0x18 DIR32 _g_AL_alloc_00c9d034
// RELOC: 0x21 DIR32 _g_AL_alloc_00c9d034
template struct FreeBytes<Tag57>;

// Guarded virtual release (17 B).
// FUNCTION: SpinTires.exe 0x008b42d0 ?ReleaseWithFlag@exe_al@@YAXPAUReleaseObj@1@@Z size=17
void ReleaseWithFlag(ReleaseObj* p) { if (p) p->m_release(1); }

// FUNCTION: SpinTires.exe 0x008b42b0 ?ReleaseWithFlag2@exe_al@@YAXPAUReleaseObj@1@@Z size=17
void ReleaseWithFlag2(ReleaseObj* p) { if (p) p->m_release(1); }

// Stdcall forwarding wrappers (20-30 B).
// FUNCTION: SpinTires.exe 0x008a2c00 _WrapA2C00@16 size=30
// RELOC: 0x17 REL32 _FUN_008a2a20@20
int __stdcall WrapA2C00(void* a, void* b, int c, void* d) {
    void* e = d;
    int n = c;
    void* p = b;
    void* q = a;
    return FUN_008a2a20(q, p, 0, n, e);
}

// FUNCTION: SpinTires.exe 0x008a2d30 _WrapA2D30@12 size=25
// RELOC: 0x12 REL32 _WrapA2C00@16
int __stdcall WrapA2D30(void* a, void* b, void* c) {
    return WrapA2C00(a, b, 1, c);
}

// FUNCTION: SpinTires.exe 0x008b7ee0 ?WrapB7EE0@exe_al@@YGXPAX@Z size=20
// RELOC: 0x7 DIR32 _g_AL_arg_c9d040
// RELOC: 0xd REL32 _FUN_008b7b30@12
void __stdcall WrapB7EE0(void* a) {
    FUN_008b7b30(a, &g_AL_arg_c9d040, 0);
}

// Six-field initializer (24 B).
// FUNCTION: SpinTires.exe 0x008b04a0 ?Init@FillBlocks@exe_al@@QAEXXZ size=24
void FillBlocks::Init() {
    s32 v = -1;
    m_a = v; m_b = v; m_c = v; m_d = v;
    v = 0;
    m_e = v; m_f = v;
}
// Guarded virtual call through a global allocator (24 B).
// FUNCTION: SpinTires.exe 0x008bae50 ?Invoke@GuardedCall@exe_al@@QAEPAXXZ size=24
// RELOC: 0x8 DIR32 _g_AL_ptr_ccabbc
void* GuardedCall::Invoke() {
    void* p = m_ptr;
    if (p) {
        CallGlobalAlloc* a = (CallGlobalAlloc*)g_AL_ptr_ccabbc;
        return a->m_vtbl->m_fn(p);
    }
    return 0;
}

// Chained this-returning calls (39 B).
// FUNCTION: SpinTires.exe 0x008bf340 ?ChainCalls@exe_al@@YAXPAX0@Z size=39
// RELOC: 0x9 DIR32 _g_AL_arg_bf041c
// RELOC: 0xf DIR32 _g_AL_arg_c14fc4
// RELOC: 0x14 REL32 @ChainStep@8
// RELOC: 0x1b REL32 @ChainStep@8
// RELOC: 0x22 REL32 @ChainStep@8
void ChainCalls(void* a, void* b) {
    void* p = ChainStep(b, &g_AL_arg_c14fc4);
    p = ChainStep(p, a);
    ChainStep(p, &g_AL_arg_bf041c);
}

// Global guard with initializer (45 B).
// FUNCTION: SpinTires.exe 0x008bcde0 ?GuardedInit@exe_al@@YAXXZ size=45
// RELOC: 0x7 DIR32 _g_AL_flag_ccabb8
// RELOC: 0xf DIR32 _g_AL_flag_ccabb8
// RELOC: 0x16 DIR32 _g_AL_word_ccabb0
// RELOC: 0x1b DIR32 _g_AL_word_ccabb4
// RELOC: 0x20 DIR32 _g_AL_word_ccabb0
// RELOC: 0x25 REL32 _FUN_008bcd00
void GuardedInit() {
    if (!(g_AL_flag_ccabb8 & 1)) {
        g_AL_flag_ccabb8 |= 1;
        g_AL_word_ccabb0 = 0;
        g_AL_word_ccabb4 = 0;
    }
    FUN_008bcd00(&g_AL_word_ccabb0);
}

// x87 floor wrapper returning its argument (27 B).
// FUNCTION: SpinTires.exe 0x008bc7f0 ?FloorCall@exe_al@@YAMM@Z size=27
// RELOC: 0xb REL32 _FUN_00a0107a
float FloorCall(float x) {
    x = (float)FUN_00a0107a((double)x);
    return x;
}
// Chained field views (7 B each).
// FUNCTION: SpinTires.exe 0x008ad0c0 ?Get@NestedAt4@exe_al@@QBEHXZ size=7
int NestedAt4::Get() const { return m_inner->m_val; }

// FUNCTION: SpinTires.exe 0x008b3bc0 ?Get@NestedAt2C@exe_al@@QBEHXZ size=7
int NestedAt2C::Get() const { return m_inner->m_val; }

// Free a 16-byte-word vector through the global allocator (37 B).
template <typename T>
void FreeWords<T>::Free() {
    if (!(m_cap & 0x80000000u)) {
        Alloc2* a = &g_AL_alloc_00c9d034;
        a->m_vtbl->m_free(a, m_data, (m_count + 1) * 16);
    }
}

// FUNCTION: SpinTires.exe 0x008bda70 ?Free@?$FreeWords@UTag58@exe_al@@@exe_al@@QAEXXZ size=37
// RELOC: 0x10 DIR32 _g_AL_alloc_00c9d034
// RELOC: 0x1e DIR32 _g_AL_alloc_00c9d034
template struct FreeWords<Tag58>;

// Capacity-doubling tail-forwarders (31 B each).
template <typename T>
void __cdecl CapPrepareD9B0(int n) {
    int need = n * 3;
    int cap = 4;
    if (cap < need) {
        cap += cap;
        if (cap > need)
            cap = need;
    }
    FUN_008bd9b0(cap);
}

template <typename T>
void __cdecl CapPrepareE090(int n) {
    int need = n * 3;
    int cap = 4;
    if (cap < need) {
        cap += cap;
        if (cap > need)
            cap = need;
    }
    FUN_008be090(cap);
}

// FUNCTION: SpinTires.exe 0x008be3d0 ??$CapPrepareD9B0@UTag59@exe_al@@@exe_al@@YAXH@Z size=31
// RELOC: 0x1b REL32 _FUN_008bd9b0
template void CapPrepareD9B0<Tag59>(int);
// FUNCTION: SpinTires.exe 0x008bed60 ??$CapPrepareE090@UTag60@exe_al@@@exe_al@@YAXH@Z size=31
// RELOC: 0x1b REL32 _FUN_008be090
template void CapPrepareE090<Tag60>(int);

// FUNCTION: SpinTires.exe 0x008bdc30 ?CheckClear@NegFlag4@exe_al@@QBEPA_NPA_N@Z size=19
bool* NegFlag4::CheckClear(bool* result) const {
    int v = m_flags & 0x80000000;
    *result = v == 0;
    return result;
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
//   0x008bdc70 0x008bdc90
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
//
// Second-pass near-matches (class 4 register/schedule residue; exact first
// differing instruction vs. retail):
//   0x008b65f0 (96.7%) `mov eax,[eax+0x10]; jmp eax` vs `mov ecx,[eax+0x10]; jmp ecx`
//   0x008bd0c0 (92.5%) `mov ecx,[ecx+8]` vs `mov eax,[ecx+8]`
//   0x008a2c00 (79.9%) `mov edx,[esp+0xc]` vs `mov ecx,[esp+0xc]`
//   0x008a2d30 (75.4%) `push 1` before `push eax` vs `push eax` before `push 1`
//   0x008bae50 (80.9%) `mov edx,[ecx]; mov eax,[edx+0xc]; call eax` vs
//                      `mov ecx,[ecx]; mov edx,[ecx+0xc]; call edx`
//   0x008bf340 (40.8%) `push &g_bf041c; push eax; push &g_c14fc4; call` hoisted
//                      into `mov edx,&g_c14fc4; call; mov edx,[esp+4]; call`
//   0x008bcde0 (94.5%) `add esp,4` vs `pop ecx` in the epilogue
//   0x008be3d0 (75.0%) `mov edx,[eax+eax*2]; mov eax,4` vs
//                      `mov eax,[eax+eax*2]; mov ecx,4`
//   0x008bed60 (75.0%) same residue as 0x008be3d0
// ---------------------------------------------------------------------------

// === WAVE 30 BEGIN ===
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern "C" void __cdecl FUN_00597460(void* alloc, void* cont, int size);
extern "C" __declspec(dllimport) int __cdecl memmove_s(void* dst, unsigned dstSize, const void* src, unsigned srcSize);
// Wave 30 shared type/referent support (copied from the verified exe_a / exe_b strata).
extern "C" {
extern unsigned long g_TlsIdx_00CBA834;
extern u32 g_exe_00c9d034;
}
namespace w30_support {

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
struct TlsVtbl4 {
    void* m_pad0;
    u8* (__stdcall *slot1)(u32 p);
};
DECOMP_OFFSET_ASSERT(TlsVtbl4, slot1, 4);
struct TlsHolder4 { TlsVtbl4* m_vt; };
struct TlsBlock4 { u8 m_pad00[0x2c]; TlsHolder4* m_holder; };
DECOMP_OFFSET_ASSERT(TlsBlock4, m_holder, 0x2c);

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

template <u32 Scale>
inline void ReleaseGlob(GlobVec28* v) {
    v->m_count = 0;
    u32 cap = v->m_cap;
    if ((cap & 0x80000000u) == 0) {
        ((GlobalAlloc28*)&g_exe_00c9d034)->Free(v->m_first, (cap & 0x3fffffffu) * Scale);
    }
    v->m_first = 0;
    v->m_cap = 0x80000000u;
}

} // namespace w30_support
using namespace w30_support;


// Wave 30 second-stratum allocator / table types.
extern "C" char g_w30_alloc_c9d034[];
extern "C" unsigned long g_w30_tls_cba834[];

struct W30_WAlloc2 {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4(void* p, int bytes);
};
struct W30_WCont {
    void* m_data;    // +0x00
    int m_count;     // +0x04
    int m_flags;     // +0x08
};
DECOMP_OFFSET_ASSERT(W30_WCont, m_count, 0x04);
DECOMP_OFFSET_ASSERT(W30_WCont, m_flags, 0x08);
inline void W30_ReleaseWCont(W30_WCont* self, u32 scale) {
    self->m_count = 0;
    if (!(self->m_flags & 0x80000000)) {
        ((W30_WAlloc2*)g_w30_alloc_c9d034)->m4(self->m_data, (self->m_flags & 0x3fffffff) * (int)scale);
    }
    self->m_data = 0;
    self->m_flags = 0x80000000;
}

struct W30_SBufAlloc {
    virtual void Pad0(); virtual void Pad1(); virtual void Pad2();
    virtual void* Alloc(int* bytes);         // +0x0c
    virtual void Free(void* ptr, u32 bytes); // +0x10
};
inline void W30_ReleaseSBuf(void* ptr, int unused, u32* size, u32 scale) {
    unused = 0;
    if ((*size & 0x80000000u) == 0) {
        ((W30_SBufAlloc*)g_w30_alloc_c9d034)->Free(ptr, (*size & 0x3fffffffu) * scale);
    }
    ptr = 0;
    *size = 0x80000000u;
}

struct W30_Alloc2 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(void* p, u32 size);
    virtual void Slot3();
    virtual void Deallocate(void* p, u32 size);
};
inline void W30_ReleaseRelVec(u32*& first, u32& count, u32& cap, u32 elem) {
    count = 0;
    u32 c = cap;
    if ((c & 0x80000000u) == 0) {
        ((W30_Alloc2*)g_w30_alloc_c9d034)->Deallocate(first, (c & 0x3fffffffu) * elem);
    }
    first = 0;
    cap = 0x80000000u;
}

struct W30_DeallocVtblThis {
    void* m_slot0; void* m_slot1; void* m_slot2; void* m_slot3;
    void (__thiscall* m_dealloc)(void* self, void* p, u32 bytes); // +0x10
};
inline void W30_ReleaseTaggedBuf(void*& data, int& size, u32& cap, void* alloc, u32 scale) {
    u32 c = cap;
    size = 0;
    if ((c & 0x80000000u) == 0) {
        W30_DeallocVtblThis* vt = *(W30_DeallocVtblThis**)alloc;
        vt->m_dealloc(alloc, data, (c & 0x3fffffffu) * scale);
    }
    data = 0;
    cap = 0x80000000u;
}

struct W30_ZeroArg { u32 x; };
struct W30_ReleaseTail { void Method(); };
namespace exe_q { struct TlsAllocHelper { void Alloc(void* p, u32 n); }; }
struct W30_ResAlloc {
    virtual void P0() {} virtual void P1() {} virtual void P2() {}
    virtual u32 Reserve(int* bytes) = 0; // +0x0c
};
struct W30_SResReq { u32 m_count; };
template<int Tag> struct W30_SReserve : W30_ResAlloc {
    u32 F(W30_SResReq* req) {
        int bytes = req->m_count * 4;
        u32 ret = Reserve(&bytes);
        req->m_count = bytes / 4;
        return ret;
    }
};

struct W30_VtFwd {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void slot(s32 a, s32 b);
};
template<int Scale>
struct W30_ScaleFwd {
    void Forward(s32 a, s32 b) { ((W30_VtFwd*)this)->slot(a, b * Scale); }
};

struct W30_DispInner;
struct W30_Dispatch28 {
    W30_DispInner* m_p;
    void* m_pad[2];
    void Dispatch(int a, int b);
};
struct W30_DispInner {
    void* m_pad[4];
    void (__thiscall* m_fn)(void*, int, int);
};
DECOMP_OFFSET_ASSERT(W30_DispInner, m_fn, 0x10);

struct W30_Disp4506a0 {
    u8 m_pad00[0x0C];
    void* m_obj; // +0x0C
    void* m_fn;  // +0x10
    void invoke(int a, int b, int c, int d);
};
DECOMP_OFFSET_ASSERT(W30_Disp4506a0, m_obj, 0x0C);
DECOMP_OFFSET_ASSERT(W30_Disp4506a0, m_fn, 0x10);

struct W30_AoSwap3 {
    s32 m_0, m_4, m_8;
    void Swap(W30_AoSwap3* other);
};
struct W30_Rec8 { int m_key; int m_value; };
struct W30_KeyList {
    W30_Rec8* m_data; // +0x00
    int m_pad04;
    int m_limit;      // +0x08
    int Next(int index) const;
};
DECOMP_OFFSET_ASSERT(W30_KeyList, m_limit, 0x08);

struct W30_TlsAlloc2 {
    u8 m_pad[8];
    u32 m_limit;  // +0x08
    u32 m_cur;    // +0x0C
    u8 m_pad2[4];
    u32 m_14;     // +0x14
};
DECOMP_OFFSET_ASSERT(W30_TlsAlloc2, m_limit, 0x08);
DECOMP_OFFSET_ASSERT(W30_TlsAlloc2, m_cur, 0x0C);
DECOMP_OFFSET_ASSERT(W30_TlsAlloc2, m_14, 0x14);


extern "C" int __cdecl FUN_005973d0(void*, void*, u32, u32);
template <u32 Unit>
inline int EnsureImpl(u32* cap, void* self, void* alloc, int n) {
    int c = (int)(*cap & 0x3fffffffu);
    if (c < n) {
        return FUN_005973d0(alloc, self, n, Unit);
    }
    return 0;
}
template <u32 Unit>
inline int EnsureDoubledImpl(u32* cap, void* self, void* alloc, int n) {
    int c = (int)(*cap & 0x3fffffffu);
    if (c < n) {
        int next = c * 2;
        if (n >= next) next = n;
        return FUN_005973d0(alloc, self, next, Unit);
    }
    return 0;
}


struct W30_AfAllocObj;
struct W30_AfAllocVtbl {
    u8 m_pad[0x10];
    void (W30_AfAllocObj::*m_dealloc)(void*, u32); // +0x10
};
DECOMP_OFFSET_ASSERT(W30_AfAllocVtbl, m_dealloc, 0x10);
struct W30_AfAllocObj {
    W30_AfAllocVtbl* m_vt;
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void Dealloc(void*, u32);
};
inline void W30_AfDealloc(void* p, u32 sz) {
    void (W30_AfAllocObj::*fn)(void*, u32) = ((W30_AfAllocVtbl*)*(void**)&g_exe_00c9d034)->m_dealloc;
    (((W30_AfAllocObj*)&g_exe_00c9d034)->*fn)(p, sz);
}
struct W30_AfTlsArena {
    u8 m_pad00[8];
    u32 m_limit; // +0x08
    u32 m_cur;   // +0x0c
    u32 m_end;   // +0x10
    u32 m_guard; // +0x14
};
DECOMP_OFFSET_ASSERT(W30_AfTlsArena, m_limit, 8);
DECOMP_OFFSET_ASSERT(W30_AfTlsArena, m_cur, 0x0c);
DECOMP_OFFSET_ASSERT(W30_AfTlsArena, m_guard, 0x14);

extern "C" char g_w30_alloc_c9d02c[];

// ---------------------------------------------------------------------------
// Wave 30 systematic twin harvest (verified 100% MATCH shape templates).
// ---------------------------------------------------------------------------
struct ScaleFwd_008a27b0 { void Forward(s32 a, s32 b); };
// FUNCTION: SpinTires.exe 0x008a27b0 ?Forward@ScaleFwd_008a27b0@@QAEXHH@Z size=18
void ScaleFwd_008a27b0::Forward(s32 a, s32 b) { ((W30_VtFwd*)this)->slot(a, b * 32); }

struct Range3_008a2bc0 { void* m_begin; u32 m_size; u32 m_limit; void Free32(); };
// FUNCTION: SpinTires.exe 0x008a2bc0 ?Free32@Range3_008a2bc0@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_w30_alloc_c9d02c
// RELOC: 0x27 DIR32 _g_w30_alloc_c9d02c
void Range3_008a2bc0::Free32() {
    u32 cap = m_limit;
    m_size = 0;
    if (!(cap & 0x80000000)) {
        ((W30_Alloc2*)&g_w30_alloc_c9d02c)->Deallocate(m_begin, (cap & 0x3fffffff) * 32);
    }
    m_begin = 0;
    m_limit = 0x80000000;
}

struct Range3_008a2d50 { void* m_begin; u32 m_size; u32 m_limit; void Free32(); };
// FUNCTION: SpinTires.exe 0x008a2d50 ?Free32@Range3_008a2d50@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_w30_alloc_c9d02c
// RELOC: 0x27 DIR32 _g_w30_alloc_c9d02c
void Range3_008a2d50::Free32() {
    u32 cap = m_limit;
    m_size = 0;
    if (!(cap & 0x80000000)) {
        ((W30_Alloc2*)&g_w30_alloc_c9d02c)->Deallocate(m_begin, (cap & 0x3fffffff) * 32);
    }
    m_begin = 0;
    m_limit = 0x80000000;
}

struct PushObj_008aa060 { void* m_data; u32 m_count; u32 m8; void Rel(); };
// FUNCTION: SpinTires.exe 0x008aa060 ?Rel@PushObj_008aa060@@QAEXXZ size=63
// RELOC: 0x15 DIR32 _g_exe_00c9d034
// RELOC: 0x2a DIR32 _g_exe_00c9d034
void PushObj_008aa060::Rel() {
    m_count = 0;
    if (!(m8 & 0x80000000)) {
        void* data = m_data;
        W30_Alloc2* a = (W30_Alloc2*)&g_exe_00c9d034;
        u32 size = (m8 & 0x3fffffff) * 0x50;
        a->Deallocate(data, size);
    }
    m_data = 0;
    m8 = 0x80000000;
}

struct PushObj_008aa230 { void* m_data; u32 m_count; u32 m8; void Rel(); };
// FUNCTION: SpinTires.exe 0x008aa230 ?Rel@PushObj_008aa230@@QAEXXZ size=63
// RELOC: 0x15 DIR32 _g_exe_00c9d034
// RELOC: 0x2a DIR32 _g_exe_00c9d034
void PushObj_008aa230::Rel() {
    m_count = 0;
    if (!(m8 & 0x80000000)) {
        void* data = m_data;
        W30_Alloc2* a = (W30_Alloc2*)&g_exe_00c9d034;
        u32 size = (m8 & 0x3fffffff) * 0x50;
        a->Deallocate(data, size);
    }
    m_data = 0;
    m8 = 0x80000000;
}

struct PushView_008ad870 { s32* m_data; int m_size; u32 m_cap; s32* Push4(s32* item); };
DECOMP_OFFSET_ASSERT(PushView_008ad870, m_size, 0x04);
DECOMP_OFFSET_ASSERT(PushView_008ad870, m_cap, 0x08);
// FUNCTION: SpinTires.exe 0x008ad870 ?Push4@PushView_008ad870@@QAEPAHPAH@Z size=55
s32* PushView_008ad870::Push4(s32* item) {
    if (m_size == (m_cap & 0x3fffffff))
        FUN_00597460((void*)0x00c9d02c, this, 4);
    s32* dst = &m_data[m_size];
    *dst = *item;
    m_size++;
    return dst;
}

struct ScaleFwd_008b20d0 { void Forward(s32 a, s32 b); };
// FUNCTION: SpinTires.exe 0x008b20d0 ?Forward@ScaleFwd_008b20d0@@QAEXHH@Z size=18
void ScaleFwd_008b20d0::Forward(s32 a, s32 b) { ((W30_VtFwd*)this)->slot(a, b * 64); }

struct RelVec_008b2380 { u32* m_first; u32 m_count; u32 m_cap; void Release(); };
// FUNCTION: SpinTires.exe 0x008b2380 ?Release@RelVec_008b2380@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x27 DIR32 _g_exe_00c9d034
void RelVec_008b2380::Release() {
    m_count = 0;
    u32 cap = m_cap;
    if ((cap & 0x80000000u) == 0) {
        ((W30_Alloc2*)&g_exe_00c9d034)->Deallocate(m_first, (cap & 0x3fffffffu) * 64);
    }
    m_first = 0; m_cap = 0x80000000u;
}

struct RelVec_008b2420 { u32* m_first; u32 m_count; u32 m_cap; void Release(); };
// FUNCTION: SpinTires.exe 0x008b2420 ?Release@RelVec_008b2420@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x27 DIR32 _g_exe_00c9d034
void RelVec_008b2420::Release() {
    m_count = 0;
    u32 cap = m_cap;
    if ((cap & 0x80000000u) == 0) {
        ((W30_Alloc2*)&g_exe_00c9d034)->Deallocate(m_first, (cap & 0x3fffffffu) * 64);
    }
    m_first = 0; m_cap = 0x80000000u;
}

struct RelVec_008b2480 { u32* m_first; u32 m_count; u32 m_cap; void Release(); };
// FUNCTION: SpinTires.exe 0x008b2480 ?Release@RelVec_008b2480@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x27 DIR32 _g_exe_00c9d034
void RelVec_008b2480::Release() {
    m_count = 0;
    u32 cap = m_cap;
    if ((cap & 0x80000000u) == 0) {
        ((W30_Alloc2*)&g_exe_00c9d034)->Deallocate(m_first, (cap & 0x3fffffffu) * 64);
    }
    m_first = 0; m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x008b6f50 @FUN_008b6f50@4 size=59
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x26 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_008b6f50(W30_WCont* self) {
    self->m_count = 0;
    if (!(self->m_flags & 0x80000000)) {
        ((W30_WAlloc2*)&g_exe_00c9d034)->m4(self->m_data, (self->m_flags & 0x3fffffff) * 2);
    }
    self->m_data = 0;
    self->m_flags = 0x80000000;
}

struct DynArr_008b6fc0 { void* m_data; u32 m_size; u32 m_capacityAndFlags; void destroy(W30_Alloc2* alloc); };
// FUNCTION: SpinTires.exe 0x008b6fc0 ?destroy@DynArr_008b6fc0@@QAEXPAUW30_Alloc2@@@Z size=54
void DynArr_008b6fc0::destroy(W30_Alloc2* alloc) {
    int capacity = m_capacityAndFlags;
    m_size = 0;
    if ((capacity & 0x80000000) == 0) {
        alloc->Deallocate(m_data, capacity & 0x3fffffff);
    }
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}

extern "C" int __cdecl FUN_005973d0(void*, void*, u32, u32);
struct ResizeVec_008b7060 { void* m_data; u32 m_size; u32 m_cap; void Resize(int newSize); };
// FUNCTION: SpinTires.exe 0x008b7060 ?Resize@ResizeVec_008b7060@@QAEXH@Z size=53
void ResizeVec_008b7060::Resize(int newSize) {
    int cap = (int)(m_cap & 0x3fffffffu);
    if (cap < newSize) {
        int next = cap * 2;
        if (newSize >= next) next = newSize;
        FUN_005973d0((void*)0x00c9d034, this, next, 2);
    }
    m_size = newSize;
}

// FUNCTION: SpinTires.exe 0x008b70a0 @FUN_008b70a0@4 size=59
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x26 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_008b70a0(W30_WCont* self) {
    self->m_count = 0;
    if (!(self->m_flags & 0x80000000)) {
        ((W30_WAlloc2*)&g_exe_00c9d034)->m4(self->m_data, (self->m_flags & 0x3fffffff) * 2);
    }
    self->m_data = 0;
    self->m_flags = 0x80000000;
}

struct DynArr_008b7170 { void* m_data; u32 m_size; u32 m_capacityAndFlags; void destroy(); };
// FUNCTION: SpinTires.exe 0x008b7170 ?destroy@DynArr_008b7170@@QAEXXZ size=57
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x24 DIR32 _g_exe_00c9d034
void DynArr_008b7170::destroy() {
    int capacity = m_capacityAndFlags;
    m_size = 0;
    if ((capacity & 0x80000000) == 0) {
        ((W30_Alloc2*)&g_exe_00c9d034)->Deallocate(m_data, capacity & 0x3fffffff);
    }
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}

struct DynArr_008b72e0 { void* m_data; u32 m_size; u32 m_capacityAndFlags; void destroy(); };
// FUNCTION: SpinTires.exe 0x008b72e0 ?destroy@DynArr_008b72e0@@QAEXXZ size=57
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x24 DIR32 _g_exe_00c9d034
void DynArr_008b72e0::destroy() {
    int capacity = m_capacityAndFlags;
    m_size = 0;
    if ((capacity & 0x80000000) == 0) {
        ((W30_Alloc2*)&g_exe_00c9d034)->Deallocate(m_data, capacity & 0x3fffffff);
    }
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}

struct NeqBool_008ba210 { int m_a; u8 m_pad[8]; int m_c; bool* Probe(bool* out); };
// FUNCTION: SpinTires.exe 0x008ba210 ?Probe@NeqBool_008ba210@@QAEPA_NPA_N@Z size=17
bool* NeqBool_008ba210::Probe(bool* out) { *out = m_c != m_a; return out; }

struct RefSlot_008ba270 { void* m_p; void Assign(void* p); };
// FUNCTION: SpinTires.exe 0x008ba270 ?Assign@RefSlot_008ba270@@QAEXPAX@Z size=37
// RELOC: 0xf REL32 @FUN_00595340@4
// RELOC: 0x1a REL32 @FUN_005953e0@4
extern "C" void __fastcall W30RefA_595340(void*);
extern "C" void __fastcall W30RefB_5953e0(void*);
void RefSlot_008ba270::Assign(void* p) {
    if (p) W30RefA_595340(p);
    void* old = m_p;
    if (old) W30RefB_5953e0(old);
    m_p = p;
}

// FUNCTION: SpinTires.exe 0x008ba350 _FUN_008ba350 size=70
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_008ba350(void* p, u32 n) {
    W30_TlsAlloc2* b = (W30_TlsAlloc2*)TlsGetValue(g_TlsIdx_00CBA834);
    u32 sz = (n * 4 + 0x7f) & 0xffffff80u;
    u32 asz = (sz + 0xf) & 0xfffffff0u;
    if ((int)sz > (int)b->m_limit || (u32)((char*)p + asz) != b->m_cur || b->m_14 == (u32)p) {
        ((exe_q::TlsAllocHelper*)b)->Alloc(p, asz);
        return;
    }
    b->m_cur = (u32)p;
}

struct W30_Arena105Method { void* Alloc(u32 sz); };
struct Reserve105_008ba570 {
    void* m_data;  // +0x00
    u32 m_count;   // +0x04
    u32 m_cap;     // +0x08
    void* m_tail;  // +0x0c
    u32 m_n;       // +0x10
    void* Init(u32 n);
};
DECOMP_OFFSET_ASSERT(Reserve105_008ba570, m_tail, 0x0c);
DECOMP_OFFSET_ASSERT(Reserve105_008ba570, m_n, 0x10);
// FUNCTION: SpinTires.exe 0x008ba570 ?Init@Reserve105_008ba570@@QAEPAXI@Z size=105
// RELOC: 0x1e DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x26 DIR32 __imp__TlsGetValue@4
// RELOC: 0x4f REL32 @FUN_005a25a0@4
void* Reserve105_008ba570::Init(u32 n) {
    m_data = 0; m_count = 0; m_cap = 0x80000000u; m_n = n;
    void* p = 0;
    if (n != 0) {
        W30_AfTlsArena* a = (W30_AfTlsArena*)TlsGetValue(g_TlsIdx_00CBA834);
        u32 sz = (n * 4 + 0x7f) & ~0x7fu;
        u32 cur = a->m_cur;
        u32 next = cur + sz;
        if ((s32)sz <= (s32)a->m_limit && next <= a->m_end) {
            a->m_cur = next;
            p = (void*)cur;
        } else {
            p = ((W30_Arena105Method*)a)->Alloc(sz);
        }
    }
    m_cap = n | 0x80000000u;
    m_data = p;
    m_tail = p;
    return this;
}

struct AfDestruct143_008ba5e0 {
    void* m_data;   // +0x00
    u32 m_count;    // +0x04
    u32 m_capacity; // +0x08
    void* m_tail;   // +0x0c
    u32 m_n;        // +0x10
    void Destroy();
};
DECOMP_OFFSET_ASSERT(AfDestruct143_008ba5e0, m_n, 0x10);
// FUNCTION: SpinTires.exe 0x008ba5e0 ?Destroy@AfDestruct143_008ba5e0@@QAEXXZ size=143
// RELOC: 0x13 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x1e DIR32 __imp__TlsGetValue@4
// RELOC: 0x4f REL32 ?Alloc@TlsAllocHelper@exe_q@@QAEXPAXI@Z
// RELOC: 0x68 DIR32 _g_exe_00c9d034
// RELOC: 0x7d DIR32 _g_exe_00c9d034
void AfDestruct143_008ba5e0::Destroy() {
    void* p = m_tail;
    if (p == m_data) { m_count = 0; }
    u32 n = m_n;
    W30_AfTlsArena* a = (W30_AfTlsArena*)TlsGetValue(g_TlsIdx_00CBA834);
    u32 bytes = (n * 4 + 0x7f) & ~0x7fu;
    u32 aligned = (bytes + 0xf) & ~0xfu;
    if ((s32)bytes <= (s32)a->m_limit && (u32)p + aligned == a->m_cur && a->m_guard != (u32)p) {
        a->m_cur = (u32)p;
    } else {
        ((exe_q::TlsAllocHelper*)a)->Alloc(p, aligned);
    }
    m_count = 0;
    u32 cap = m_capacity;
    u32 own = 0x80000000u;
    if (!(cap & own)) {
        ((W30_Alloc2*)&g_exe_00c9d034)->Deallocate(m_data, (cap & 0x3fffffffu) * 4u);
    }
    m_capacity = own;
    m_data = 0;
}

struct FlagCtor_008ba670 { u8 m_pad00[4]; u16 m_size; void* Construct(bool freeBlock); };
extern "C" void __fastcall W30Fast_008b8b00(void*);
// FUNCTION: SpinTires.exe 0x008ba670 ?Construct@FlagCtor_008ba670@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_008b8b00@4
// RELOC: 0x10 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
void* FlagCtor_008ba670::Construct(bool freeBlock) {
    W30Fast_008b8b00(this);
    if (freeBlock & 1) {
        FreeTlsFlag28(this);
    }
    return this;
}

struct WordA_008baf20 { u32 m_value; bool* HasValue(bool* out) const; };
// FUNCTION: SpinTires.exe 0x008baf20 ?HasValue@WordA_008baf20@@QBEPA_NPA_N@Z size=15
bool* WordA_008baf20::HasValue(bool* out) const { *out = m_value != 0; return out; }

struct W30_SlotObj_008bd0d0 { virtual void v0(); virtual void v1(); virtual void Slot8(int); };
struct PassThrough8_008bd0d0 { u8 m_pad[8]; W30_SlotObj_008bd0d0* m_obj; int F(int x); };
// FUNCTION: SpinTires.exe 0x008bd0d0 ?F@PassThrough8_008bd0d0@@QAEHH@Z size=22
int PassThrough8_008bd0d0::F(int x) { m_obj->Slot8(x); return x; }

struct FlagCtor_008bd290 { u8 m_pad00[4]; u16 m_size; void* Construct(bool freeBlock); };
extern "C" void __fastcall W30Fast_008bcfa0(void*);
// FUNCTION: SpinTires.exe 0x008bd290 ?Construct@FlagCtor_008bd290@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_008bcfa0@4
// RELOC: 0x10 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
void* FlagCtor_008bd290::Construct(bool freeBlock) {
    W30Fast_008bcfa0(this);
    if (freeBlock & 1) {
        FreeTlsFlag28(this);
    }
    return this;
}

struct AoSwap3_008bd4d0 { s32 m_0, m_4, m_8; void Swap(AoSwap3_008bd4d0* other); };
// FUNCTION: SpinTires.exe 0x008bd4d0 ?Swap@AoSwap3_008bd4d0@@QAEXPAU1@@Z size=45
void AoSwap3_008bd4d0::Swap(AoSwap3_008bd4d0* other) {
    s32 a = m_0, b = m_4, c = m_8;
    m_0 = other->m_0; m_4 = other->m_4; m_8 = other->m_8;
    other->m_0 = a; other->m_4 = b; other->m_8 = c;
}

struct KeyList_008bd690 { W30_Rec8* m_data; int m_pad04; int m_limit; int Next(int index) const; };
DECOMP_OFFSET_ASSERT(KeyList_008bd690, m_limit, 0x08);
// FUNCTION: SpinTires.exe 0x008bd690 ?Next@KeyList_008bd690@@QBEHH@Z size=33
int KeyList_008bd690::Next(int index) const {
    ++index;
    while (index <= m_limit && m_data[index].m_key == -1) ++index;
    return index;
}

struct AoSwap3_008bd960 { s32 m_0, m_4, m_8; void Swap(AoSwap3_008bd960* other); };
// FUNCTION: SpinTires.exe 0x008bd960 ?Swap@AoSwap3_008bd960@@QAEXPAU1@@Z size=45
void AoSwap3_008bd960::Swap(AoSwap3_008bd960* other) {
    s32 a = m_0, b = m_4, c = m_8;
    m_0 = other->m_0; m_4 = other->m_4; m_8 = other->m_8;
    other->m_0 = a; other->m_4 = b; other->m_8 = c;
}

struct AoSwap3_008bdb30 { s32 m_0, m_4, m_8; void Swap(AoSwap3_008bdb30* other); };
// FUNCTION: SpinTires.exe 0x008bdb30 ?Swap@AoSwap3_008bdb30@@QAEXPAU1@@Z size=45
void AoSwap3_008bdb30::Swap(AoSwap3_008bdb30* other) {
    s32 a = m_0, b = m_4, c = m_8;
    m_0 = other->m_0; m_4 = other->m_4; m_8 = other->m_8;
    other->m_0 = a; other->m_4 = b; other->m_8 = c;
}

struct NegFlag4_008bdc70 { u32 m_pad; u32 m_flags; bool* CheckClear(bool* result) const; };
// FUNCTION: SpinTires.exe 0x008bdc70 ?CheckClear@NegFlag4_008bdc70@@QBEPA_NPA_N@Z size=19
bool* NegFlag4_008bdc70::CheckClear(bool* result) const {
    int v = m_flags & 0x80000000;
    *result = v == 0;
    return result;
}

struct NegFlag4_008bdc90 { u32 m_pad; u32 m_flags; bool* CheckClear(bool* result) const; };
// FUNCTION: SpinTires.exe 0x008bdc90 ?CheckClear@NegFlag4_008bdc90@@QBEPA_NPA_N@Z size=19
bool* NegFlag4_008bdc90::CheckClear(bool* result) const {
    int v = m_flags & 0x80000000;
    *result = v == 0;
    return result;
}

struct KeyList_008bddd0 { W30_Rec8* m_data; int m_pad04; int m_limit; int Next(int index) const; };
DECOMP_OFFSET_ASSERT(KeyList_008bddd0, m_limit, 0x08);
// FUNCTION: SpinTires.exe 0x008bddd0 ?Next@KeyList_008bddd0@@QBEHH@Z size=33
int KeyList_008bddd0::Next(int index) const {
    ++index;
    while (index <= m_limit && m_data[index].m_key == -1) ++index;
    return index;
}

struct FlagCtor_008bf2d0 { u8 m_pad00[4]; u16 m_size; void* Construct(bool freeBlock); };
extern "C" void __fastcall W30Fast_008bf1e0(void*);
// FUNCTION: SpinTires.exe 0x008bf2d0 ?Construct@FlagCtor_008bf2d0@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_008bf1e0@4
// RELOC: 0x10 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
void* FlagCtor_008bf2d0::Construct(bool freeBlock) {
    W30Fast_008bf1e0(this);
    if (freeBlock & 1) {
        FreeTlsFlag28(this);
    }
    return this;
}

extern "C" void __stdcall FUN_005bf2e0(void*);
struct GlobalRelease_008bfc00 { void* m_pad; void Go(); void Method(); };
// FUNCTION: SpinTires.exe 0x008bfc00 ?Go@GlobalRelease_008bfc00@@QAEXXZ size=21
// RELOC: 0x9 REL32 _FUN_005bf2e0@4
// RELOC: 0x11 REL32 _FUN_005bed80
void GlobalRelease_008bfc00::Go() {
    FUN_005bf2e0((void*)0x00c9d034);
    ((W30_ReleaseTail*)this)->Method();
}

extern "C" void __stdcall FUN_005bf2e0(void*);
struct GlobalRelease_008bfc20 { void* m_pad; void Go(); void Method(); };
// FUNCTION: SpinTires.exe 0x008bfc20 ?Go@GlobalRelease_008bfc20@@QAEXXZ size=21
// RELOC: 0x9 REL32 _FUN_005bf2e0@4
// RELOC: 0x11 REL32 _FUN_005bed80
void GlobalRelease_008bfc20::Go() {
    FUN_005bf2e0((void*)0x00c9d034);
    ((W30_ReleaseTail*)this)->Method();
}

struct KeyList_008bfd50 { W30_Rec8* m_data; int m_pad04; int m_limit; int Next(int index) const; };
DECOMP_OFFSET_ASSERT(KeyList_008bfd50, m_limit, 0x08);
// FUNCTION: SpinTires.exe 0x008bfd50 ?Next@KeyList_008bfd50@@QBEHH@Z size=33
int KeyList_008bfd50::Next(int index) const {
    ++index;
    while (index <= m_limit && m_data[index].m_key == -1) ++index;
    return index;
}

// === WAVE 30 END ===
// === WAVE 31 HARVEST BEGIN ===
struct W31_AllocObjAE {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void m10(void*, u32);
};
extern "C" unsigned long g_AL_TlsIndex_cba834; // 0x00cba834
extern "C" char g_AL_Alloc_c9d034[];           // 0x00c9d034
extern "C" char g_AL_Alloc_c9d02c[];           // 0x00c9d02c

namespace exe_al {

struct W31_VecAllocPool {
    virtual void Slot0();
    virtual void Slot1(void* p);
    virtual void Slot2(void* p, int size);
    virtual void Slot3(void* p, int size);
    virtual void Free(void* p, int size);
};
struct W31_VecRel32 {
    void* m_data; s32 m_count; u32 m_cap;
    void Release(void* pool);
};


template <int Id, int Elem> struct W31_ReserveAlloc {
    u8 m_pad00[0x04]; int m_count; int m_capacity;
    void Reserve(void* alloc, int count);
};
template <int Id, int Elem> void W31_ReserveAlloc<Id, Elem>::Reserve(void* alloc, int count) {
    unsigned cap = (unsigned)m_capacity & 0x3fffffffu;
    if ((int)cap < count) {
        int n = (int)(cap * 2);
        if (count >= n) n = count;
        FUN_005973d0(alloc, this, n, Elem);
    }
    m_count = count;
}
template <int Id, int Elem> struct W31_ReserveGlobal {
    u8 m_pad00[0x04]; int m_count; int m_capacity;
    void Reserve(int count);
};
template <int Id, int Elem> void W31_ReserveGlobal<Id, Elem>::Reserve(int count) {
    unsigned cap = (unsigned)m_capacity & 0x3fffffffu;
    if ((int)cap < count) {
        int n = (int)(cap * 2);
        if (count >= n) n = count;
        FUN_005973d0(&g_AL_Alloc_c9d034, this, n, Elem);
    }
    m_count = count;
}

template <int Elem> struct W31_Append {
    u8* m_data; u32 m_count; u32 m_cap;
    u8* Append(void* alloc);
};
template <int Elem> u8* W31_Append<Elem>::Append(void* alloc) {
    u32 cap = m_cap & 0x3fffffff;
    if (m_count == cap) FUN_00597460(alloc, this, Elem);
    u8* p = m_data + m_count * Elem;
    m_count++;
    return p;
}

struct W31_Quad16 { u32 m[4]; };
void __cdecl W31_CopyQuads(W31_Quad16* dst, const W31_Quad16* src, int n);


struct W31_CallBase {
    virtual void V0(); virtual void V1(); virtual void V2();
    virtual s32 V3(s32* p);
};
template <int Tag> struct W31_WrapEC06W {
    void* m_vt;
    s32 Run(s32* io) {
        s32 v = *io * 16;
        s32 r = ((W31_CallBase*)this)->V3(&v);
        *io = v / 16;
        return r;
    }
};

struct W31_Pair { u32 m_a, m_b; };
void __cdecl W31_CopyPairs(W31_Pair* dst, const W31_Pair* src, int n);


struct W31_ExeJTls { u8 m_pad00[0x2c]; void* m_alloc; };
DECOMP_OFFSET_ASSERT(W31_ExeJTls, m_alloc, 0x2c);
struct W31_ExeJAllocVtbl { u8 m_pad[8]; void (__stdcall* m_free)(void*, u32); };
DECOMP_OFFSET_ASSERT(W31_ExeJAllocVtbl, m_free, 8);
struct W31_ExeJAllocObj { W31_ExeJAllocVtbl* m_vtbl; };
inline W31_ExeJAllocVtbl* W31_ExeJAlloc() {
    W31_ExeJTls* tls = (W31_ExeJTls*)TlsGetValue(g_AL_TlsIndex_cba834);
    return ((W31_ExeJAllocObj*)tls->m_alloc)->m_vtbl;
}
template <int N> inline void W31_ExeJFreeIf(void* p) {
    if (p) W31_ExeJAlloc()->m_free(p, N);
}

struct W31_ArrayRelease {
    u8* m_data; u32 m_count; u32 m_capacity;
    void Release(W31_AllocObjAE* alloc);
};
struct W31_ArrayRelease80 {
    u8* m_data; u32 m_count; u32 m_capacity;
    void Release(::W31_AllocObjAE* alloc);
};
template <int Stride> inline void W31_ArrayReleaseImpl(W31_ArrayRelease* self, W31_AllocObjAE* alloc) {
    u32 cap = self->m_capacity;
    self->m_count = 0;
    if (!(cap & 0x80000000u)) {
        void (W31_AllocObjAE::*fn)(void*, u32) = *(void (W31_AllocObjAE::**)(void*, u32))((char*)*(void**)alloc + 0x10);
        u32 bytes = (cap & 0x3fffffffu) * Stride;
        (alloc->*fn)(self->m_data, bytes);
    }
    self->m_data = 0;
    self->m_capacity = 0x80000000u;
}
struct W31_AllocatorJ {
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2();
    virtual void Slot3(); virtual void Deallocate(void* p, int size);
};
struct W31_RelVecJ {
    u32* m_first; u32 m_count; u32 m_cap;
    void Release();
};


} // namespace exe_al

// FUNCTION: SpinTires.exe 0x008a29a0 ?Release@W31_VecRel32@exe_al@@QAEXPAX@Z size=57
void exe_al::W31_VecRel32::Release(void* pool) {
    u32 cap = m_cap;
    m_count = 0;
    if (cap & 0x80000000u) { m_data = 0; m_cap = 0x80000000u; return; }
    ((exe_al::W31_VecAllocPool*)pool)->Free(m_data, (cap & 0x3fffffffu) * 32);
    m_data = 0; m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x008a2b80 ?Reserve@?$W31_ReserveAlloc@$00$0CA@@exe_al@@QAEXPAXH@Z size=53
// RELOC: 0x26 REL32 _FUN_005973d0
template void exe_al::W31_ReserveAlloc<1, 32>::Reserve(void*, int);

// FUNCTION: SpinTires.exe 0x008a2cb0 ?Reserve@?$W31_ReserveGlobal@$00$0CA@@exe_al@@QAEXH@Z size=53
// RELOC: 0x21 DIR32 _g_AL_Alloc_c9d034
// RELOC: 0x26 REL32 _FUN_005973d0
template void exe_al::W31_ReserveGlobal<1, 32>::Reserve(int);

// FUNCTION: SpinTires.exe 0x008a4f80 ?Append@?$W31_Append@$0CA@@exe_al@@QAEPAEPAX@Z size=50
// RELOC: 0x19 REL32 _FUN_00597460
template u8* exe_al::W31_Append<32>::Append(void*);

// FUNCTION: SpinTires.exe 0x008a93e0 ?W31_CopyQuads@exe_al@@YAXPAUW31_Quad16@1@PBU21@H@Z size=55
void __cdecl exe_al::W31_CopyQuads(W31_Quad16* dst, const W31_Quad16* src, int n) {
    for (int i = 0; i < n; ++i) dst[i] = src[i];
}

// FUNCTION: SpinTires.exe 0x008a9420 ?Run@?$W31_WrapEC06W@$00@exe_al@@QAEHPAH@Z size=49
template struct exe_al::W31_WrapEC06W<1>;

// FUNCTION: SpinTires.exe 0x008a9460 ?W31_CopyPairs@exe_al@@YAXPAUW31_Pair@1@PBU21@H@Z size=41
void __cdecl exe_al::W31_CopyPairs(W31_Pair* dst, const W31_Pair* src, int n) {
    for (int i = 0; i < n; i++) dst[i] = src[i];
}

// FUNCTION: SpinTires.exe 0x008a95b0 _W31_ExeJFreeIf_18 size=36
// RELOC: 0xa DIR32 _g_AL_TlsIndex_cba834
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl W31_ExeJFreeIf_18(void* p) { exe_al::W31_ExeJFreeIf<0x18>(p); }

// FUNCTION: SpinTires.exe 0x008a9d50 ?Release@W31_ArrayRelease80@exe_al@@QAEXPAUW31_AllocObjAE@@@Z size=60
void exe_al::W31_ArrayRelease80::Release(::W31_AllocObjAE* alloc) {
    u32 cap = m_capacity;
    m_count = 0;
    if (!(cap & 0x80000000u)) {
        void (::W31_AllocObjAE::*fn)(void*, u32) = *(void (::W31_AllocObjAE::**)(void*, u32))((char*)*(void**)alloc + 0x10);
        u32 bytes = (cap & 0x3fffffffu) * 80;
        (alloc->*fn)(m_data, bytes);
    }
    m_data = 0;
    m_capacity = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x008aa1f0 ?Release@W31_RelVecJ@exe_al@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_AL_Alloc_c9d034
// RELOC: 0x27 DIR32 _g_AL_Alloc_c9d034
void exe_al::W31_RelVecJ::Release() {
    u32 cap = m_cap; m_count = 0;
    if (!(cap & 0x80000000u)) {
        W31_AllocatorJ* alloc = (W31_AllocatorJ*)&g_AL_Alloc_c9d034;
        alloc->Deallocate(m_first, (cap & 0x3fffffffu) * 16);
    }
    m_first = 0; m_cap = 0x80000000u;
}
// === WAVE 31 PART 2 ===
namespace exe_al {

extern "C" unsigned long g_AL_Alloc_c9d02c[];
extern "C" char g_AL_grow_c9d034[];

template <typename T>
__forceinline T* W31_PushBackPtr(T** data, u32* count, u32* cap, void* alloc, int elem_size) {
    if (*count == (*cap & 0x3fffffffu)) {
        FUN_00597460(alloc, data, elem_size);
    }
    return *data + (*count)++;
}
struct W31_PushBack4 { s32* m_data; u32 m_count; u32 m_capacity; s32* Push(void* alloc); };

struct W31_GrowSetView { u8 m_pad00[4]; s32 m_4; s32 m_8; void Set4(s32 idx); };

struct W31_VecAllocPool64 {
    virtual void Slot0(); virtual void Slot1(void*);
    virtual void Slot2(void*, int); virtual void Slot3(void*, int);
    virtual void Free(void*, int);
};
struct W31_VecRel64 {
    void* m_data; s32 m_count; u32 m_cap;
    void Release(void* pool);
};

struct W31_ResAlloc {
    virtual void P0(); virtual void P1(); virtual void P2();
    virtual u32 Reserve(int* bytes);
};
struct W31_ResReq { u32 m_count; };
template <int Tag, int Scale> struct W31_SReserveScaled : W31_ResAlloc {
    u32 F(W31_ResReq* req);
};
template <int Tag, int Scale> u32 W31_SReserveScaled<Tag, Scale>::F(W31_ResReq* req) {
    int bytes = req->m_count * Scale;
    u32 ret = Reserve(&bytes);
    req->m_count = bytes / Scale;
    return ret;
}

struct W31_AllocFreeIface {
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2();
    virtual void Slot3(); virtual void Free(void* p, u32 size) = 0;
};
template <int Tag, int Scale> struct W31_TaggedRelease {
    void* m_ptr; u32 m_count; s32 m_cap;
    void Release(void* alloc);
};
template <int Tag, int Scale> void W31_TaggedRelease<Tag, Scale>::Release(void* alloc) {
    m_count = 0;
    u32 cap = (u32)m_cap;
    if (!(cap & 0x80000000u)) {
        ((W31_AllocFreeIface*)alloc)->Free(m_ptr, (cap & 0x3fffffffu) * Scale);
    }
    m_ptr = 0;
    m_cap = 0x80000000;
}

template <int Tag> struct W31_ResizeVec {
    u8* m_data; int m_size; u32 m_cap;
    void ResizeWith(void* alloc, int newSize);
};
template <int Tag> void W31_ResizeVec<Tag>::ResizeWith(void* alloc, int newSize) {
    int cap = (int)(m_cap & 0x3fffffffu);
    if (cap < newSize) {
        int next = cap * 2;
        if (newSize >= next) next = newSize;
        FUN_005973d0(alloc, this, next, 2);
    }
    m_size = newSize;
}

struct W31_BaseDtor { void Destroy(); };
struct W31_TlsArgAL { u8 m_pad00[4]; unsigned short m_w4; };
struct W31_TlsObjDealloc {
    virtual void m_00(); virtual void m_04();
    virtual void m_08(void* ptr, unsigned short tag);
};
struct W31_TlsBlockAL { u8 m_pad00[0x2c]; W31_TlsObjDealloc* m_obj; };
DECOMP_OFFSET_ASSERT(W31_TlsBlockAL, m_obj, 0x2c);
template <int Id> struct W31_DelDtor : W31_BaseDtor {
    void* Delete(unsigned flags);
};

struct W31_Call8A { int F(int a); };
struct W31_Limit8A { u8 m_pad[8]; int m_8; void* Check(bool* out, s32 a); };
struct W31_Call8B { int F(int a, int b); };
struct W31_Limit8B { u8 m_pad[8]; int m_8; void Check(bool* out, s32 a, s32 b); };

} // namespace exe_al

// FUNCTION: SpinTires.exe 0x008ad2f0 ?Push@W31_PushBack4@exe_al@@QAEPAHPAX@Z size=48
// RELOC: 0x19 REL32 _FUN_00597460
s32* exe_al::W31_PushBack4::Push(void* alloc) {
    return W31_PushBackPtr(&m_data, &m_count, &m_capacity, alloc, 4);
}

// FUNCTION: SpinTires.exe 0x008ad920 ?Set4@W31_GrowSetView@exe_al@@QAEXH@Z size=53
// RELOC: 0x21 DIR32 _g_AL_Alloc_c9d02c
// RELOC: 0x26 REL32 _FUN_005973d0
void exe_al::W31_GrowSetView::Set4(s32 idx) {
    s32 n = m_8 & 0x3fffffff;
    if (n < idx) {
        n *= 2;
        if (idx >= n) n = idx;
        FUN_005973d0((void*)&g_AL_Alloc_c9d02c, this, n, 4);
    }
    m_4 = idx;
}

// FUNCTION: SpinTires.exe 0x008b22e0 ?Release@W31_VecRel64@exe_al@@QAEXPAX@Z size=57
void exe_al::W31_VecRel64::Release(void* pool) {
    u32 cap = m_cap; m_count = 0;
    if (cap & 0x80000000u) { m_data = 0; m_cap = 0x80000000u; return; }
    ((W31_VecAllocPool64*)pool)->Free(m_data, (cap & 0x3fffffffu) * 64);
    m_data = 0; m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x008b64f0 ?F@?$W31_SReserveScaled@$0A@$00@exe_al@@QAEIPAUW31_ResReq@2@@Z size=33
template u32 exe_al::W31_SReserveScaled<0, 1>::F(exe_al::W31_ResReq*);

// FUNCTION: SpinTires.exe 0x008b6aa0 ?Release@?$W31_TaggedRelease@$00$01@exe_al@@QAEXPAX@Z size=56
template struct exe_al::W31_TaggedRelease<1, 2>;

// FUNCTION: SpinTires.exe 0x008b6f10 ?ResizeWith@?$W31_ResizeVec@$00@exe_al@@QAEXPAXH@Z size=53
// RELOC: 0x26 REL32 _FUN_005973d0
template void exe_al::W31_ResizeVec<1>::ResizeWith(void*, int);

// FUNCTION: SpinTires.exe 0x008b7770 ?Delete@?$W31_DelDtor@$03@exe_al@@QAEPAXI@Z size=49
// RELOC: 0x4 REL32 ?Destroy@W31_BaseDtor@exe_al@@QAEXXZ
// RELOC: 0x10 DIR32 _g_AL_TlsIndex_cba834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
void* exe_al::W31_DelDtor<4>::Delete(unsigned flags) {
    ((W31_BaseDtor*)this)->Destroy();
    if (flags & 1) {
        W31_TlsBlockAL* blk = (W31_TlsBlockAL*)TlsGetValue(g_AL_TlsIndex_cba834);
        ((W31_TlsObjDealloc*)blk->m_obj)->m_08(this, ((W31_TlsArgAL*)this)->m_w4);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x008bdc50 ?Check@W31_Limit8A@exe_al@@QAEPAXPA_NH@Z size=29
// RELOC: 0x9 REL32 ?F@W31_Call8A@exe_al@@QAEHH@Z
void* exe_al::W31_Limit8A::Check(bool* out, s32 a) {
    s32 r = ((W31_Call8A*)this)->F(a);
    *out = (r <= m_8);
    return out;
}

// FUNCTION: SpinTires.exe 0x008beae0 ?Check@W31_Limit8B@exe_al@@QAEXPA_NHH@Z size=36
// RELOC: 0x10 REL32 ?F@W31_Call8B@exe_al@@QAEHHH@Z
void exe_al::W31_Limit8B::Check(bool* out, s32 a, s32 b) {
    s32 r = ((W31_Call8B*)this)->F(a, b);
    *out = (r <= m_8);
}
// === WAVE 31 END ===

// --- Wave 38: TLS size-tagged release wrapper (shape twin 0x0075a9b0) ---
extern "C" unsigned long g_AL_TlsIdx_cba834;
namespace exe_al {
struct AlReleaseVtbl { u8 m_pad[0x08]; void (__thiscall* m_release)(void*, void*, u32); };
DECOMP_OFFSET_ASSERT(AlReleaseVtbl, m_release, 0x08);
struct AlReleaseObj { AlReleaseVtbl* m_vtable; };
struct AlHeapHeader { u8 m_pad[0x2c]; AlReleaseObj* m_alloc; };
DECOMP_OFFSET_ASSERT(AlHeapHeader, m_alloc, 0x2c);
// FUNCTION: SpinTires.exe 0x008a3290 ?TlsFree_8a3290@exe_al@@YAXPAX@Z size=39
// RELOC: 0xa DIR32 _g_AL_TlsIdx_cba834
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
void __cdecl TlsFree_8a3290(void* p) {
    if (p) {
        AlHeapHeader* heap = (AlHeapHeader*)TlsGetValue(g_AL_TlsIdx_cba834);
        AlReleaseObj* alloc = heap->m_alloc;
        alloc->m_vtable->m_release(alloc, p, 0xac);
    }
}
} // namespace exe_al

// --- Wave 38: PushBackPtr / MakeRoom variants (twins 0x005e65c0, 0x005f6060, 0x00620670) ---
template<class T>
__forceinline T* AlPushBackPtr(T** data, u32* count, u32* cap, void* alloc) {
    if (*count == (*cap & 0x3fffffffu)) {
        FUN_00597460(alloc, data, sizeof(T));
    }
    return *data + (*count)++;
}
struct AlElem6 { u8 m_a[6]; };
struct AlPush6_8ad830 { AlElem6* m_data; u32 m_count; u32 m_capacity; AlElem6* Push(); };
// FUNCTION: SpinTires.exe 0x008ad830 ?Push@AlPush6_8ad830@@QAEPAUAlElem6@@XZ size=49
// RELOC: 0x14 DIR32 _g_AL_Alloc_c9d034
// RELOC: 0x19 REL32 FUN_00597460
AlElem6* AlPush6_8ad830::Push() {
    return AlPushBackPtr(&m_data, &m_count, &m_capacity, &g_AL_Alloc_c9d034);
}
struct AlElem12 { u8 m_a[12]; };
struct AlPush12_8de5d0 { AlElem12* m_data; u32 m_count; u32 m_capacity; AlElem12* Push(); };
// FUNCTION: SpinTires.exe 0x008de5d0 ?Push@AlPush12_8de5d0@@QAEPAUAlElem12@@XZ size=49
// RELOC: 0x14 DIR32 _g_AL_Alloc_c9d02c
// RELOC: 0x19 REL32 FUN_00597460
AlElem12* AlPush12_8de5d0::Push() {
    return AlPushBackPtr(&m_data, &m_count, &m_capacity, &g_AL_Alloc_c9d02c);
}
struct AlPush4_8ad8f0 { s32* m_data; u32 m_count; u32 m_capacity; s32* Push(); };
// FUNCTION: SpinTires.exe 0x008ad8f0 ?Push@AlPush4_8ad8f0@@QAEPAHXZ size=46
// RELOC: 0x14 DIR32 _g_AL_Alloc_c9d02c
// RELOC: 0x19 REL32 FUN_00597460
s32* AlPush4_8ad8f0::Push() {
    return AlPushBackPtr(&m_data, &m_count, &m_capacity, &g_AL_Alloc_c9d02c);
}
struct AlPush4_8de4f0 { s32* m_data; u32 m_count; u32 m_capacity; s32* Push(); };
// FUNCTION: SpinTires.exe 0x008de4f0 ?Push@AlPush4_8de4f0@@QAEPAHXZ size=46
// RELOC: 0x14 DIR32 _g_AL_Alloc_c9d02c
// RELOC: 0x19 REL32 FUN_00597460
s32* AlPush4_8de4f0::Push() {
    return AlPushBackPtr(&m_data, &m_count, &m_capacity, &g_AL_Alloc_c9d02c);
}
struct AlElem20 { u8 m_a[0x20]; };
struct AlMakeRoom_8a5080 { AlElem20* m_first; u32 m_count; u32 m_cap; AlElem20* MakeRoom(); };
DECOMP_OFFSET_ASSERT(AlMakeRoom_8a5080, m_cap, 0x08);
// FUNCTION: SpinTires.exe 0x008a5080 ?MakeRoom@AlMakeRoom_8a5080@@QAEPAUAlElem20@@XZ size=48
// RELOC: 0x14 DIR32 _g_AL_Alloc_c9d02c
// RELOC: 0x19 REL32 FUN_00597460
AlElem20* AlMakeRoom_8a5080::MakeRoom() {
    if (m_count == (m_cap & 0x3fffffffu)) {
        FUN_00597460(&g_AL_Alloc_c9d02c, this, 0x20);
    }
    return &m_first[m_count++];
}

// --- Wave 38: guarded pair-copy loop (shape twin 0x00a0e650) ---
// FUNCTION: SpinTires.exe 0x008a94b0 _FUN_008a94b0 size=45
extern "C" void __cdecl FUN_008a94b0(int* dst, int count, const int* src) {
    if (count <= 0) return;
    int* d = dst;
    const int* s = src;
    int c = count;
    do {
        if (d) { d[0] = s[0]; d[1] = s[1]; }
        d += 2;
        s += 2;
    } while (--c);
}

// Wave 38 skipped twin candidates (evidence only, not annotated):
// - 23 B FCMOV min/max (e.g. 0x008a55b0, 0x008a55d0, 0x008adf00,
//   0x008b04c0, 0x008b04e0): FP/frame/EH wall; first differing instruction
//   `fucomi %st(1),%st; fcmovnb/fcmovb %st(1),%st` (target) vs MSVC 9's
//   branchy `fcom`/`fnstsw`/`jp` sequence (/fp:precise has no float_control).
// - 6 B IAT jmp thunk run 0x008ba6a8..0x008ba726: IAT thunk, not standalone.
// Wave 39 resolution of the 27 B loop-header fragments: functions.tsv truncates
// these 30 B Count methods at +27; all seven sites below are exact 30 B twins
// of 0x00705860 / 0x005b3090 (the `7e f3 c3` continuation is part of the body).

// --- Wave 39: 30 B sentinel Count twins (functions.tsv size 27 truncated) ---
namespace w39_al {
struct Rec8 { s32 m_key; s32 m_pad; };
struct Count8 {
    Rec8* m_data;
    s32 m_pad;
    s32 m_count;
};
DECOMP_OFFSET_ASSERT(Count8, m_count, 0x08);
__forceinline int Count8Impl(const Count8* self) {
    int n = 0;
    s32 limit = self->m_count;
    if (limit >= 0) {
        Rec8* p = self->m_data;
        do {
            if (p->m_key != -1) break;
            ++n;
            ++p;
        } while (n <= limit);
    }
    return n;
}
}
// FUNCTION: SpinTires.exe 0x008bd5f0 @FUN_008bd5f0@4 size=30
extern "C" int __fastcall FUN_008bd5f0(w39_al::Count8* self) { return w39_al::Count8Impl(self); }
// FUNCTION: SpinTires.exe 0x008bddb0 @FUN_008bddb0@4 size=30
extern "C" int __fastcall FUN_008bddb0(w39_al::Count8* self) { return w39_al::Count8Impl(self); }
// FUNCTION: SpinTires.exe 0x008bfd30 @FUN_008bfd30@4 size=30
extern "C" int __fastcall FUN_008bfd30(w39_al::Count8* self) { return w39_al::Count8Impl(self); }

// --- Wave 39: 44/52 B descending 8-byte-element clear (tpls 0x005c6c90/0x005c6cf0) ---
namespace w39_al {
struct Elem8 { void* m_ptr; u32 m_pad; };
struct Vec8 { Elem8* m_data; s32 m_size; void Clear(); };
void __cdecl Clear8(Elem8* data, int size);
DECOMP_OFFSET_ASSERT(Elem8, m_pad, 0x04);
DECOMP_OFFSET_ASSERT(Vec8, m_size, 0x04);
}
extern "C" void __fastcall FUN_005953e0(void*);
// FUNCTION: SpinTires.exe 0x008b7030 ?Clear8@w39_al@@YAXPAUElem8@1@H@Z size=44
// RELOC: 0x18 REL32 @FUN_005953e0@4
void __cdecl w39_al::Clear8(w39_al::Elem8* data, int size) {
    for (int i = size - 1; i >= 0; --i) {
        void* p = data[i].m_ptr;
        if (p) FUN_005953e0(p);
        data[i].m_ptr = 0;
    }
}
// FUNCTION: SpinTires.exe 0x008b7210 ?Clear@Vec8@w39_al@@QAEXXZ size=52
// RELOC: 0x18 REL32 @FUN_005953e0@4
void w39_al::Vec8::Clear() {
    Elem8* data = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        void* p = data[i].m_ptr;
        if (p) FUN_005953e0(p);
        data[i].m_ptr = 0;
    }
    m_size = 0;
}

// Wave 39 skipped twin candidates (evidence only, not annotated):
// - 58 B TLS bump-reserve twins (0x008ba310, 0x008f7300, 0x008febc0,
//   0x008fec50, 0x00912250, 0x00934f60; templates 0x006163f0 [65.5%],
//   0x006176c0 [65.4%]): register/schedule wall (exe_q.cpp ledger); first
//   differing instruction at +5 target `push esi; push eax; call TlsGetValue`
//   vs compiled `push eax; call TlsGetValue` (no ESI live across the call).
// - 57 B TLS bump-reserve twins (0x008f7270, 0x009188e0, 0x00918970,
//   0x0093f190; template 0x006c51b0 [53.6%]): same LTCG schedule wall;
//   first differing instruction at +5 target `push esi` before `TlsGetValue`.
// - 113 B FloatScale twins (0x008ade80, 0x008afe10, 0x008c03d0, 0x0093f5c0,
//   0x0096d890, 0x0096dfc0, 0x009701a0; template 0x00add300): register/schedule
//   wall documented in exe_bc.cpp (84.5%). First differing instruction at +0x4:
//   target `push esi; fstps [esp+8]` vs compiled `fstps [esp+4]`.

// Descending clear loop over 8-byte records (tpl 0x005a0020 / 0x005a0090).
extern "C" void* __fastcall FUN_00595ad0(void* self);
namespace al_big {
template <int Stride> void __cdecl ClearStride(void* arr, int count) {
    for (int i = count - 1; i >= 0; --i) {
        FUN_00595ad0((u8*)arr + i * Stride);
    }
}
template <int Stride> struct ClearStrideMember {
    void* m_ptr;   // +0x00
    s32 m_count;   // +0x04
    void Clear() {
        u8* base = (u8*)m_ptr;
        for (int i = m_count - 1; i >= 0; --i) {
            FUN_00595ad0(base + i * Stride);
        }
        m_count = 0;
    }
};
DECOMP_OFFSET_ASSERT(ClearStrideMember<8>, m_count, 0x04);
}
// FUNCTION: SpinTires.exe 0x008b6f90 ??$ClearStride@$07@al_big@@YAXPAXH@Z size=36
// RELOC: 0x15 REL32 @FUN_00595ad0@4
template void __cdecl al_big::ClearStride<8>(void*, int);
// FUNCTION: SpinTires.exe 0x008b7000 ?Clear@?$ClearStrideMember@$07@al_big@@QAEXXZ size=44
// RELOC: 0x15 REL32 @FUN_00595ad0@4
template struct al_big::ClearStrideMember<8>;
