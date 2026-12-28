#include "exe/exe_n.h"
#include "exe/exe_y.h"
#include "exe/wave38_tls.h"
#include "exe/wave38_tls2.h"
#include "exe/wave38_destroy.h"
#include "exe/exe_o.h"
#include "exe/wave38_vec.h"

#include <math.h>
#include <windows.h>

extern "C" unsigned long g_exe_00cba834;  // SpinTires.exe 0x00cba834 (TLS index)

// ---------------------------------------------------------------------------
// SpinTires.exe 0x005a0000..0x005bffff clean ABI leaves (unit exe/exe_n).
// ---------------------------------------------------------------------------

namespace exe_n {
// FUNCTION: SpinTires.exe 0x005a0cb0 ??0TriA@exe_n@@QAE@XZ size=23
TriA::TriA() : m_a(0), m_b(0), m_c(INT_MIN) {
}

// FUNCTION: SpinTires.exe 0x005a0f70 ??0TriB@exe_n@@QAE@XZ size=23
TriB::TriB() : m_a(0), m_b(0), m_c(INT_MIN) {
}

// FUNCTION: SpinTires.exe 0x005a1a80 ??0TriC@exe_n@@QAE@XZ size=23
TriC::TriC() : m_a(0), m_b(0), m_c(INT_MIN) {
}

// FUNCTION: SpinTires.exe 0x005a2910 ??0TriD@exe_n@@QAE@XZ size=23
TriD::TriD() : m_a(0), m_b(0), m_c(INT_MIN) {
}

// FUNCTION: SpinTires.exe 0x005a2970 ??0TriE@exe_n@@QAE@XZ size=23
TriE::TriE() : m_a(0), m_b(0), m_c(INT_MIN) {
}

// FUNCTION: SpinTires.exe 0x005a3410 ??0TriF@exe_n@@QAE@XZ size=23
TriF::TriF() : m_a(0), m_b(0), m_c(INT_MIN) {
}

// FUNCTION: SpinTires.exe 0x005a9e10 ??0TriG@exe_n@@QAE@XZ size=23
TriG::TriG() : m_a(0), m_b(0), m_c(INT_MIN) {
}

// FUNCTION: SpinTires.exe 0x005aa010 ??0TriH@exe_n@@QAE@XZ size=23
TriH::TriH() : m_a(0), m_b(0), m_c(INT_MIN) {
}

// FUNCTION: SpinTires.exe 0x005aa440 ??0TriI@exe_n@@QAE@XZ size=23
TriI::TriI() : m_a(0), m_b(0), m_c(INT_MIN) {
}

// FUNCTION: SpinTires.exe 0x005b0e00 ??0TriJ@exe_n@@QAE@XZ size=23
TriJ::TriJ() : m_a(0), m_b(0), m_c(INT_MIN) {
}

// FUNCTION: SpinTires.exe 0x005b22b0 ??0TriK@exe_n@@QAE@XZ size=23
TriK::TriK() : m_a(0), m_b(0), m_c(INT_MIN) {
}

// FUNCTION: SpinTires.exe 0x005b22f0 ??0TriL@exe_n@@QAE@XZ size=23
TriL::TriL() : m_a(0), m_b(0), m_c(INT_MIN) {
}

// FUNCTION: SpinTires.exe 0x005b2360 ??0TriM@exe_n@@QAE@XZ size=23
TriM::TriM() : m_a(0), m_b(0), m_c(INT_MIN) {
}

// FUNCTION: SpinTires.exe 0x005b23c0 ??0TriN@exe_n@@QAE@XZ size=23
TriN::TriN() : m_a(0), m_b(0), m_c(INT_MIN) {
}

// FUNCTION: SpinTires.exe 0x005b2480 ??0TriO@exe_n@@QAE@XZ size=23
TriO::TriO() : m_a(0), m_b(0), m_c(INT_MIN) {
}

// FUNCTION: SpinTires.exe 0x005b24e0 ??0TriP@exe_n@@QAE@XZ size=23
TriP::TriP() : m_a(0), m_b(0), m_c(INT_MIN) {
}

// FUNCTION: SpinTires.exe 0x005b2550 ??0TriQ@exe_n@@QAE@XZ size=23
TriQ::TriQ() : m_a(0), m_b(0), m_c(INT_MIN) {
}

// FUNCTION: SpinTires.exe 0x005b28d0 ??0TriR@exe_n@@QAE@XZ size=23
TriR::TriR() : m_a(0), m_b(0), m_c(INT_MIN) {
}

// FUNCTION: SpinTires.exe 0x005b2a40 ??0TriS@exe_n@@QAE@XZ size=23
TriS::TriS() : m_a(0), m_b(0), m_c(INT_MIN) {
}

// FUNCTION: SpinTires.exe 0x005b2d30 ??0TriT@exe_n@@QAE@XZ size=23
TriT::TriT() : m_a(0), m_b(0), m_c(INT_MIN) {
}

// FUNCTION: SpinTires.exe 0x005b2d60 ??0TriU@exe_n@@QAE@XZ size=23
TriU::TriU() : m_a(0), m_b(0), m_c(INT_MIN) {
}

// FUNCTION: SpinTires.exe 0x005b2d80 ??0TriV@exe_n@@QAE@XZ size=23
TriV::TriV() : m_a(0), m_b(0), m_c(INT_MIN) {
}

// FUNCTION: SpinTires.exe 0x005b2da0 ??0TriW@exe_n@@QAE@XZ size=23
TriW::TriW() : m_a(0), m_b(0), m_c(INT_MIN) {
}

// FUNCTION: SpinTires.exe 0x005b2dc0 ??0TriX@exe_n@@QAE@XZ size=23
TriX::TriX() : m_a(0), m_b(0), m_c(INT_MIN) {
}

// FUNCTION: SpinTires.exe 0x005b2e40 ??0TriY@exe_n@@QAE@XZ size=23
TriY::TriY() : m_a(0), m_b(0), m_c(INT_MIN) {
}

// FUNCTION: SpinTires.exe 0x005b2e70 ??0TriZ@exe_n@@QAE@XZ size=23
TriZ::TriZ() : m_a(0), m_b(0), m_c(INT_MIN) {
}

// FUNCTION: SpinTires.exe 0x005b2ed0 ??0TriAA@exe_n@@QAE@XZ size=23
TriAA::TriAA() : m_a(0), m_b(0), m_c(INT_MIN) {
}

// FUNCTION: SpinTires.exe 0x005b35c0 ??0TriAB@exe_n@@QAE@XZ size=23
TriAB::TriAB() : m_a(0), m_b(0), m_c(INT_MIN) {
}

// FUNCTION: SpinTires.exe 0x005b9860 ??0TriAC@exe_n@@QAE@XZ size=23
TriAC::TriAC() : m_a(0), m_b(0), m_c(INT_MIN) {
}

// FUNCTION: SpinTires.exe 0x005b9980 ??0TriAD@exe_n@@QAE@XZ size=23
TriAD::TriAD() : m_a(0), m_b(0), m_c(INT_MIN) {
}

// FUNCTION: SpinTires.exe 0x005a0d20 ?Value@MaskA@exe_n@@QBEHXZ size=9
int MaskA::Value() const {
    return m_flags & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x005a19d0 ?Value@MaskB@exe_n@@QBEHXZ size=9
int MaskB::Value() const {
    return m_flags & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x005a2a30 ?Value@MaskC@exe_n@@QBEHXZ size=9
int MaskC::Value() const {
    return m_flags & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x005a2ab0 ?Value@MaskD@exe_n@@QBEHXZ size=9
int MaskD::Value() const {
    return m_flags & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x005a9ec0 ?Value@MaskE@exe_n@@QBEHXZ size=9
int MaskE::Value() const {
    return m_flags & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x005abe60 ?Value@MaskF@exe_n@@QBEHXZ size=9
int MaskF::Value() const {
    return m_flags & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x005b25d0 ?Value@MaskG@exe_n@@QBEHXZ size=9
int MaskG::Value() const {
    return m_flags & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x005b26b0 ?Value@MaskH@exe_n@@QBEHXZ size=9
int MaskH::Value() const {
    return m_flags & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x005b26f0 ?Value@MaskI@exe_n@@QBEHXZ size=9
int MaskI::Value() const {
    return m_flags & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x005b2760 ?Value@MaskJ@exe_n@@QBEHXZ size=9
int MaskJ::Value() const {
    return m_flags & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x005b2a10 ?Value@MaskK@exe_n@@QBEHXZ size=9
int MaskK::Value() const {
    return m_flags & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x005b2ab0 ?Value@MaskL@exe_n@@QBEHXZ size=9
int MaskL::Value() const {
    return m_flags & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x005b2b00 ?Value@MaskM@exe_n@@QBEHXZ size=9
int MaskM::Value() const {
    return m_flags & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x005b2b40 ?Value@MaskN@exe_n@@QBEHXZ size=9
int MaskN::Value() const {
    return m_flags & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x005b6410 ?Value@MaskO@exe_n@@QBEHXZ size=9
int MaskO::Value() const {
    return m_flags & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x005b65f0 ?Value@MaskP@exe_n@@QBEHXZ size=9
int MaskP::Value() const {
    return m_flags & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x005b98b0 ?Value@MaskQ@exe_n@@QBEHXZ size=9
int MaskQ::Value() const {
    return m_flags & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x005bc3b0 ?Value@MaskR@exe_n@@QBEHXZ size=9
int MaskR::Value() const {
    return m_flags & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x005bfef0 ?Value@MaskS@exe_n@@QBEHXZ size=9
int MaskS::Value() const {
    return m_flags & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x005a0ce0 ?At@Vec4A@exe_n@@QAEPAHH@Z size=12
s32* Vec4A::At(int index) {
    return m_data + index;
}

// FUNCTION: SpinTires.exe 0x005a19c0 ?At@Vec4B@exe_n@@QAEPAHH@Z size=12
s32* Vec4B::At(int index) {
    return m_data + index;
}

// FUNCTION: SpinTires.exe 0x005a29a0 ?At@Vec4C@exe_n@@QAEPAHH@Z size=12
s32* Vec4C::At(int index) {
    return m_data + index;
}

// FUNCTION: SpinTires.exe 0x005a9e40 ?At@Vec4D@exe_n@@QAEPAHH@Z size=12
s32* Vec4D::At(int index) {
    return m_data + index;
}

// FUNCTION: SpinTires.exe 0x005a9e90 ?At@Vec4E@exe_n@@QAEPAHH@Z size=12
s32* Vec4E::At(int index) {
    return m_data + index;
}

// FUNCTION: SpinTires.exe 0x005abe30 ?At@Vec4F@exe_n@@QAEPAHH@Z size=12
s32* Vec4F::At(int index) {
    return m_data + index;
}

// FUNCTION: SpinTires.exe 0x005abe40 ?At@Vec4G@exe_n@@QAEPAHH@Z size=12
s32* Vec4G::At(int index) {
    return m_data + index;
}

// FUNCTION: SpinTires.exe 0x005b2320 ?At@Vec4H@exe_n@@QAEPAHH@Z size=12
s32* Vec4H::At(int index) {
    return m_data + index;
}

// FUNCTION: SpinTires.exe 0x005b2330 ?At@Vec4I@exe_n@@QAEPAHH@Z size=12
s32* Vec4I::At(int index) {
    return m_data + index;
}

// FUNCTION: SpinTires.exe 0x005b2510 ?At@Vec4J@exe_n@@QAEPAHH@Z size=12
s32* Vec4J::At(int index) {
    return m_data + index;
}

// FUNCTION: SpinTires.exe 0x005b2580 ?At@Vec4K@exe_n@@QAEPAHH@Z size=12
s32* Vec4K::At(int index) {
    return m_data + index;
}

// FUNCTION: SpinTires.exe 0x005b6460 ?At@Vec4L@exe_n@@QAEPAHH@Z size=12
s32* Vec4L::At(int index) {
    return m_data + index;
}

// FUNCTION: SpinTires.exe 0x005b9890 ?At@Vec4M@exe_n@@QAEPAHH@Z size=12
s32* Vec4M::At(int index) {
    return m_data + index;
}

// FUNCTION: SpinTires.exe 0x005bd340 ?At@Vec4N@exe_n@@QAEPAHH@Z size=12
s32* Vec4N::At(int index) {
    return m_data + index;
}

// FUNCTION: SpinTires.exe 0x005a0d80 ?Reset@Slot4A@exe_n@@QAEXXZ size=8
void Slot4A::Reset() {
    m_value = 0;
}

// FUNCTION: SpinTires.exe 0x005a2c00 ?Reset@Slot4B@exe_n@@QAEXXZ size=8
void Slot4B::Reset() {
    m_value = 0;
}

// FUNCTION: SpinTires.exe 0x005a2c20 ?Reset@Slot4C@exe_n@@QAEXXZ size=8
void Slot4C::Reset() {
    m_value = 0;
}

// FUNCTION: SpinTires.exe 0x005aa0c0 ?Reset@Slot4D@exe_n@@QAEXXZ size=8
void Slot4D::Reset() {
    m_value = 0;
}

// FUNCTION: SpinTires.exe 0x005b2a70 ?Reset@Slot4E@exe_n@@QAEXXZ size=8
void Slot4E::Reset() {
    m_value = 0;
}

// FUNCTION: SpinTires.exe 0x005b2b10 ?Reset@Slot4F@exe_n@@QAEXXZ size=8
void Slot4F::Reset() {
    m_value = 0;
}

// FUNCTION: SpinTires.exe 0x005b2f20 ?Reset@Slot4G@exe_n@@QAEXXZ size=8
void Slot4G::Reset() {
    m_value = 0;
}

// FUNCTION: SpinTires.exe 0x005b3610 ?Reset@Slot4H@exe_n@@QAEXXZ size=8
void Slot4H::Reset() {
    m_value = 0;
}

// FUNCTION: SpinTires.exe 0x005b3620 ?Reset@Slot4I@exe_n@@QAEXXZ size=8
void Slot4I::Reset() {
    m_value = 0;
}

// FUNCTION: SpinTires.exe 0x005b6640 ?Reset@Slot4J@exe_n@@QAEXXZ size=8
void Slot4J::Reset() {
    m_value = 0;
}

// FUNCTION: SpinTires.exe 0x005b9ad0 ?Reset@Slot4K@exe_n@@QAEXXZ size=8
void Slot4K::Reset() {
    m_value = 0;
}

// FUNCTION: SpinTires.exe 0x005a0d00 ??0CTriA@exe_n@@QAE@HHH@Z size=31
CTriA::CTriA(s32 a, s32 b, s32 c) : m_a(a), m_b(b), m_c(c | (s32)0x80000000) {
}

// FUNCTION: SpinTires.exe 0x005a0ff0 ??0CTriB@exe_n@@QAE@HHH@Z size=31
CTriB::CTriB(s32 a, s32 b, s32 c) : m_a(a), m_b(b), m_c(c | (s32)0x80000000) {
}

// FUNCTION: SpinTires.exe 0x005b25b0 ??0CTriC@exe_n@@QAE@HHH@Z size=31
CTriC::CTriC(s32 a, s32 b, s32 c) : m_a(a), m_b(b), m_c(c | (s32)0x80000000) {
}

// FUNCTION: SpinTires.exe 0x005b26c0 ??0CTriD@exe_n@@QAE@HHH@Z size=31
CTriD::CTriD(s32 a, s32 b, s32 c) : m_a(a), m_b(b), m_c(c | (s32)0x80000000) {
}

// FUNCTION: SpinTires.exe 0x005b3360 ??0CTriE@exe_n@@QAE@HHH@Z size=31
CTriE::CTriE(s32 a, s32 b, s32 c) : m_a(a), m_b(b), m_c(c | (s32)0x80000000) {
}

// FUNCTION: SpinTires.exe 0x005b3380 ??0CTriF@exe_n@@QAE@HHH@Z size=31
CTriF::CTriF(s32 a, s32 b, s32 c) : m_a(a), m_b(b), m_c(c | (s32)0x80000000) {
}

// FUNCTION: SpinTires.exe 0x005b4e00 ??0CTriG@exe_n@@QAE@HHH@Z size=31
CTriG::CTriG(s32 a, s32 b, s32 c) : m_a(a), m_b(b), m_c(c | (s32)0x80000000) {
}

// FUNCTION: SpinTires.exe 0x005bc350 ??0CTriH@exe_n@@QAE@HHH@Z size=31
CTriH::CTriH(s32 a, s32 b, s32 c) : m_a(a), m_b(b), m_c(c | (s32)0x80000000) {
}

// FUNCTION: SpinTires.exe 0x005a2ba0 ?Sub@CntA@exe_n@@QAEXH@Z size=10
void CntA::Sub(s32 n) {
    m_count -= n;
}

// FUNCTION: SpinTires.exe 0x005a2bb0 ?Sub@CntB@exe_n@@QAEXH@Z size=10
void CntB::Sub(s32 n) {
    m_count -= n;
}

// FUNCTION: SpinTires.exe 0x005aa030 ?Sub@CntC@exe_n@@QAEXH@Z size=10
void CntC::Sub(s32 n) {
    m_count -= n;
}

// FUNCTION: SpinTires.exe 0x005b2fe0 ?Sub@CntD@exe_n@@QAEXH@Z size=10
void CntD::Sub(s32 n) {
    m_count -= n;
}

// FUNCTION: SpinTires.exe 0x005b30e0 ?Sub@CntE@exe_n@@QAEXH@Z size=10
void CntE::Sub(s32 n) {
    m_count -= n;
}

// FUNCTION: SpinTires.exe 0x005b52e0 ?Sub@CntF@exe_n@@QAEXH@Z size=10
void CntF::Sub(s32 n) {
    m_count -= n;
}

// FUNCTION: SpinTires.exe 0x005bc490 ?Sub@CntG@exe_n@@QAEXH@Z size=10
void CntG::Sub(s32 n) {
    m_count -= n;
}

// FUNCTION: SpinTires.exe 0x005a04c0 ?Assign@AsnA@exe_n@@QAEPAU12@H@Z size=11
AsnA* AsnA::Assign(s32 v) {
    m_x = v;
    return this;
}

// FUNCTION: SpinTires.exe 0x005ac9d0 ?Assign@AsnB@exe_n@@QAEPAU12@H@Z size=11
AsnB* AsnB::Assign(s32 v) {
    m_x = v;
    return this;
}

// FUNCTION: SpinTires.exe 0x005b2030 ?Assign@AsnC@exe_n@@QAEPAU12@H@Z size=11
AsnC* AsnC::Assign(s32 v) {
    m_x = v;
    return this;
}

// FUNCTION: SpinTires.exe 0x005b2070 ?Assign@AsnD@exe_n@@QAEPAU12@H@Z size=11
AsnD* AsnD::Assign(s32 v) {
    m_x = v;
    return this;
}

// FUNCTION: SpinTires.exe 0x005b20a0 ?Assign@AsnE@exe_n@@QAEPAU12@H@Z size=11
AsnE* AsnE::Assign(s32 v) {
    m_x = v;
    return this;
}

// FUNCTION: SpinTires.exe 0x005bfee0 ?Assign@AsnF@exe_n@@QAEPAU12@H@Z size=11
AsnF* AsnF::Assign(s32 v) {
    m_x = v;
    return this;
}

// FUNCTION: SpinTires.exe 0x005a29b0 ?Back@BckA@exe_n@@QAEPAHXZ size=10
s32* BckA::Back() {
    return &m_data[m_count - 1];
}

// FUNCTION: SpinTires.exe 0x005b2340 ?Back@BckB@exe_n@@QAEPAHXZ size=10
s32* BckB::Back() {
    return &m_data[m_count - 1];
}

// FUNCTION: SpinTires.exe 0x005b2520 ?Back@BckC@exe_n@@QAEPAHXZ size=10
s32* BckC::Back() {
    return &m_data[m_count - 1];
}

// FUNCTION: SpinTires.exe 0x005b4fb0 ?Back@BckD@exe_n@@QAEPAHXZ size=10
s32* BckD::Back() {
    return &m_data[m_count - 1];
}

// FUNCTION: SpinTires.exe 0x005a2940 ?At@At12A@exe_n@@QAEPAHH@Z size=15
s32* At12A::At(int index) {
    return m_data + index * 3;
}

// FUNCTION: SpinTires.exe 0x005b2390 ?At@At12B@exe_n@@QAEPAHH@Z size=15
s32* At12B::At(int index) {
    return m_data + index * 3;
}

// FUNCTION: SpinTires.exe 0x005b23a0 ?At@At12C@exe_n@@QAEPAHH@Z size=15
s32* At12C::At(int index) {
    return m_data + index * 3;
}

// FUNCTION: SpinTires.exe 0x005b2460 ?At@At12D@exe_n@@QAEPAHH@Z size=15
s32* At12D::At(int index) {
    return m_data + index * 3;
}

// FUNCTION: SpinTires.exe 0x005a9ed0 ?Set@Set3A@exe_n@@QAEXHHH@Z size=23
void Set3A::Set(s32 a, s32 b, s32 c) {
    m_a = a;
    m_b = b;
    m_c = c;
}

// FUNCTION: SpinTires.exe 0x005b2900 ?Set@Set3B@exe_n@@QAEXHHH@Z size=23
void Set3B::Set(s32 a, s32 b, s32 c) {
    m_a = a;
    m_b = b;
    m_c = c;
}

// FUNCTION: SpinTires.exe 0x005b6440 ?Set@Set3C@exe_n@@QAEXHHH@Z size=23
void Set3C::Set(s32 a, s32 b, s32 c) {
    m_a = a;
    m_b = b;
    m_c = c;
}

// FUNCTION: SpinTires.exe 0x005bc3e0 ?Set@Set3D@exe_n@@QAEXHHH@Z size=23
void Set3D::Set(s32 a, s32 b, s32 c) {
    m_a = a;
    m_b = b;
    m_c = c;
}

// FUNCTION: SpinTires.exe 0x005b2440 ?LessEq@CmpA@exe_n@@QBEPA_NPA_NH@Z size=19
bool* CmpA::LessEq(bool* out, s32 v) const {
    *out = v <= m_value;
    return out;
}

// FUNCTION: SpinTires.exe 0x005b2eb0 ?LessEq@CmpB@exe_n@@QBEPA_NPA_NH@Z size=19
bool* CmpB::LessEq(bool* out, s32 v) const {
    *out = v <= m_value;
    return out;
}

// FUNCTION: SpinTires.exe 0x005b8120 ?LessEq@CmpC@exe_n@@QBEPA_NPA_NH@Z size=19
bool* CmpC::LessEq(bool* out, s32 v) const {
    *out = v <= m_value;
    return out;
}

// FUNCTION: SpinTires.exe 0x005beec0 ?LessEq@CmpD@exe_n@@QBEPA_NPA_NH@Z size=19
bool* CmpD::LessEq(bool* out, s32 v) const {
    *out = v <= m_value;
    return out;
}

// FUNCTION: SpinTires.exe 0x005b2290 ??0NegA@exe_n@@QAE@XZ size=23
NegA::NegA() : m_a(0), m_b(0), m_c(-1) {
}

// FUNCTION: SpinTires.exe 0x005b37f0 ??0NegB@exe_n@@QAE@XZ size=23
NegB::NegB() : m_a(0), m_b(0), m_c(-1) {
}

// FUNCTION: SpinTires.exe 0x005b53a0 ??0NegC@exe_n@@QAE@XZ size=23
NegC::NegC() : m_a(0), m_b(0), m_c(-1) {
}

// FUNCTION: SpinTires.exe 0x005becb0 ??0NegD@exe_n@@QAE@XZ size=23
NegD::NegD() : m_a(0), m_b(0), m_c(-1) {
}

// FUNCTION: SpinTires.exe 0x005b22d0 ?At@Vec8A@exe_n@@QAEPAHH@Z size=12
s32* Vec8A::At(int index) {
    return m_data + index * 2;
}

// FUNCTION: SpinTires.exe 0x005b2590 ?At@Vec8B@exe_n@@QAEPAHH@Z size=12
s32* Vec8B::At(int index) {
    return m_data + index * 2;
}

// FUNCTION: SpinTires.exe 0x005bc380 ?At@Vec8C@exe_n@@QAEPAHH@Z size=12
s32* Vec8C::At(int index) {
    return m_data + index * 2;
}

// FUNCTION: SpinTires.exe 0x005ac9e0 ?Set@StoreA@exe_n@@QAEXH@Z size=9
void StoreA::Set(s32 v) {
    m_value = v;
}

// FUNCTION: SpinTires.exe 0x005bd1d0 ?Set@StoreB@exe_n@@QAEXH@Z size=9
void StoreB::Set(s32 v) {
    m_value = v;
}

// FUNCTION: SpinTires.exe 0x005bd1f0 ?Set@StoreC@exe_n@@QAEXH@Z size=9
void StoreC::Set(s32 v) {
    m_value = v;
}

// FUNCTION: SpinTires.exe 0x005a2b20 ?AddA@exe_n@@YAHHH@Z size=11
int AddA(s32 a, s32 b) {
    return b + a;
}

// FUNCTION: SpinTires.exe 0x005b29e0 ?AddB@exe_n@@YAHHH@Z size=11
int AddB(s32 a, s32 b) {
    return b + a;
}

// FUNCTION: SpinTires.exe 0x005b2aa0 ?AddC@exe_n@@YAHHH@Z size=11
int AddC(s32 a, s32 b) {
    return b + a;
}

// ---------------------------------------------------------------------------
// Free helpers.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x005a0d50 ?FillA@exe_n@@YAXPAHHPBH@Z size=33
void FillA(s32* dst, int count, const s32* value) {
    for (int i = 0; i < count; ++i) {
        dst[i] = *value;
    }
}

// FUNCTION: SpinTires.exe 0x005a2af0 ?FillB@exe_n@@YAXPAHHPBH@Z size=33
void FillB(s32* dst, int count, const s32* value) {
    for (int i = 0; i < count; ++i) {
        dst[i] = *value;
    }
}

// FUNCTION: SpinTires.exe 0x005a3c70 ?FillC@exe_n@@YAXPAHHPBH@Z size=33
void FillC(s32* dst, int count, const s32* value) {
    for (int i = 0; i < count; ++i) {
        dst[i] = *value;
    }
}

// FUNCTION: SpinTires.exe 0x005a9f20 ?FillD@exe_n@@YAXPAHHPBH@Z size=33
void FillD(s32* dst, int count, const s32* value) {
    for (int i = 0; i < count; ++i) {
        dst[i] = *value;
    }
}

// FUNCTION: SpinTires.exe 0x005a1b20 ?CopyFlag@exe_n@@YAPAEPBUNode16@1@PAE@Z size=14
u8* CopyFlag(const Node16* node, u8* out) {
    *out = node->m_flag;
    return out;
}

// FUNCTION: SpinTires.exe 0x005a1b30 ?Shift@exe_n@@YAXPAUNode8@1@@Z size=10
void Shift(Node8* node) {
    node->m_b = node->m_a;
}

// FUNCTION: SpinTires.exe 0x005a1d90 ?GetValue@exe_n@@YAHPBUNode12@1@@Z size=8
s32 GetValue(const Node12* node) {
    return node->m_value;
}

// Residue: target `sub al, 0x20` vs base `add al, 0xe0` (register/schedule).
// FUNCTION: SpinTires.exe 0x005a3620 ?ToUpper@exe_n@@YADD@Z size=17
char ToUpper(char c) {
    if (c >= 'a' && c <= 'z') {
        c -= 'a' - 'A';
    }
    return c;
}

// FUNCTION: SpinTires.exe 0x005a3640 ?ToLower@exe_n@@YADD@Z size=17
char ToLower(char c) {
    if (c >= 'A' && c <= 'Z') {
        c += 'a' - 'A';
    }
    return c;
}

// Residue: target `lea edx, [eax+0x1]` vs base `lea ecx, [eax+0x1]` (register/schedule).
// FUNCTION: SpinTires.exe 0x005a37e0 ?StrLen@exe_n@@YAHPBD@Z size=17
int StrLen(const char* s) {
    const char* p = s + 1;
    while (*s++)
        ;
    return s - p;
}

// FUNCTION: SpinTires.exe 0x005a3d50 ?Swap@exe_n@@YAXPAM0@Z size=25
void Swap(float* a, float* b) {
    float t = *a;
    *a = *b;
    *b = t;
}

// FUNCTION: SpinTires.exe 0x005a9e60 ?IntLess@exe_n@@YA_NPBI0@Z size=17
bool IntLess(const u32* a, const u32* b) {
    return *a < *b;
}

// FUNCTION: SpinTires.exe 0x005a9eb0 ?Half@exe_n@@YAHH@Z size=8
int Half(int x) {
    return (x - 1) >> 1;
}

// FUNCTION: SpinTires.exe 0x005a9f70 ?TwicePlus1@exe_n@@YAHH@Z size=9
int TwicePlus1(int x) {
    return 2 * x + 1;
}

// FUNCTION: SpinTires.exe 0x005a9f80 ?TwicePlus2@exe_n@@YAHH@Z size=9
int TwicePlus2(int x) {
    return 2 * x + 2;
}

// FUNCTION: SpinTires.exe 0x005aa540 ?Sub16@exe_n@@YAHH@Z size=8
int Sub16(int x) {
    return x - 16;
}

// FUNCTION: SpinTires.exe 0x005aa5d0 ?IsAligned16@exe_n@@YA_NI@Z size=14
bool IsAligned16(u32 x) {
    return (x & 0xf) == 0;
}

// FUNCTION: SpinTires.exe 0x005aa7f0 ?AlignUp16@exe_n@@YAII@Z size=11
u32 AlignUp16(u32 x) {
    return (x + 0x1f) & ~0xf;
}

// ---------------------------------------------------------------------------
// Referenced globals (SpinTires.exe base 0x00400000; addresses pinned by the
// // RELOC: annotations). The exe has no .reloc section, so every absolute
// data reference must be declared here explicitly.
// ---------------------------------------------------------------------------
extern "C" s32 g_N_00CC0BCC;   // SpinTires.exe 0x00cc0bcc
extern "C" u8 g_N_00CC0BD4;    // SpinTires.exe 0x00cc0bd4
extern "C" u32 g_N_00C9D02C;   // SpinTires.exe 0x00c9d02c
extern "C" u32 g_N_00BEFBE4;   // SpinTires.exe 0x00befbe4
extern "C" u32 g_N_00BECE58;   // SpinTires.exe 0x00bece58

// ---------------------------------------------------------------------------
// Small data-reference helpers.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x005a04d0 _FUN_005a04d0 size=10
// RELOC: 0x5 DIR32 _g_N_00CC0BCC
extern "C" void __cdecl FUN_005a04d0(s32 v) {
    g_N_00CC0BCC = v;
}

// FUNCTION: SpinTires.exe 0x005a0750 _FUN_005a0750@4 size=8
// RELOC: 0x1 DIR32 _g_N_00C9D02C
extern "C" void* __stdcall FUN_005a0750(int) {
    return &g_N_00C9D02C;
}

// FUNCTION: SpinTires.exe 0x005a0790 _FUN_005a0790 size=13
// RELOC: 0x6 DIR32 _g_N_00CC0BD4
extern "C" void __cdecl FUN_005a0790(u8* out) {
    *out = g_N_00CC0BD4;
}



// FUNCTION: SpinTires.exe 0x005a82e0 ??0VtblA@exe_n@@QAE@XZ size=9
// RELOC: 0x4 DIR32 _g_N_00BEFBE4
VtblA::VtblA() : m_vtbl(&g_N_00BEFBE4) {}

// FUNCTION: SpinTires.exe 0x005a29d0 ?IsZero@Slot4A@exe_n@@QBEPA_NPA_N@Z size=16
bool* Slot4A::IsZero(bool* out) const {
    *out = m_value == 0;
    return out;
}

// FUNCTION: SpinTires.exe 0x005a2b30 ??0TwoRanges@exe_n@@QAE@XZ size=30
TwoRanges::TwoRanges()
    : m_a0(0), m_a1(0), m_a2(INT_MIN), m_b0(0), m_b1(0), m_b2(INT_MIN), m_tail(0) {}

// FUNCTION: SpinTires.exe 0x005a2fb0 ?Set@SlotC@exe_n@@QAEXH@Z size=10
void SlotC::Set(s32 v) {
    m_value = v;
}

// FUNCTION: SpinTires.exe 0x005a2950 ?Back@At12E@exe_n@@QAEPAHXZ size=13
s32* At12E::Back() {
    return (s32*)&m_data[m_count - 1];
}

// FUNCTION: SpinTires.exe 0x005a31b0 ?SetFlag@Flags16@exe_n@@QAEXXZ size=10
void Flags16::SetFlag() {
    m_flags |= 0x8000;
}

// FUNCTION: SpinTires.exe 0x005a31f0 ?ClearFlag@Flags16@exe_n@@QAEXXZ size=10
void Flags16::ClearFlag() {
    m_flags &= 0x7fff;
}

// FUNCTION: SpinTires.exe 0x005a3de0 ?FabsF@exe_n@@YAMM@Z size=15
float FabsF(float x) {
    x = fabsf(x);
    return x;
}

// FUNCTION: SpinTires.exe 0x005a3e60 ?SwapPairs@FloatState@exe_n@@QAEXXZ size=57
void FloatState::SwapPairs() {
    float t;
    t = m_value[4];
    m_value[4] = m_value[1];
    m_value[1] = t;
    t = m_value[8];
    m_value[8] = m_value[2];
    m_value[2] = t;
    t = m_value[9];
    m_value[9] = m_value[6];
    m_value[6] = t;
}

// FUNCTION: SpinTires.exe 0x005a6650 ?Set00@FloatLayout@exe_n@@QAEXPBM@Z size=11
void FloatLayout::Set00(const float* v) {
    m_00 = *v;
}

// FUNCTION: SpinTires.exe 0x005a6670 ?Get10@FloatLayout@exe_n@@QBEXPAM@Z size=12
void FloatLayout::Get10(float* out) const {
    *out = m_10;
}

// FUNCTION: SpinTires.exe 0x005a6680 ?Get20@FloatLayout@exe_n@@QBEXPAM@Z size=12
void FloatLayout::Get20(float* out) const {
    *out = m_20;
}

// FUNCTION: SpinTires.exe 0x005a6690 ?Get24@FloatLayout@exe_n@@QBEXPAM@Z size=12
void FloatLayout::Get24(float* out) const {
    *out = m_24;
}

// FUNCTION: SpinTires.exe 0x005a66b0 ?Get00@FloatLayout@exe_n@@QBEXPAM@Z size=11
void FloatLayout::Get00(float* out) const {
    *out = m_00;
}

// FUNCTION: SpinTires.exe 0x005a66c0 ?Get14@FloatLayout@exe_n@@QBEXPAM@Z size=12
void FloatLayout::Get14(float* out) const {
    *out = m_14;
}

// FUNCTION: SpinTires.exe 0x005a66d0 ?Get28@FloatLayout@exe_n@@QBEXPAM@Z size=12
void FloatLayout::Get28(float* out) const {
    *out = m_28;
}

// FUNCTION: SpinTires.exe 0x005a80f0 ?Set@FloatSlot@exe_n@@QAEXPBM@Z size=12
void FloatSlot::Set(const float* v) {
    m_value = *v;
}


// FUNCTION: SpinTires.exe 0x005a7b00 ?Set@Mat3@exe_n@@QAEXPBUElem16@2@00@Z size=83
void Mat3::Set(const Elem16* a, const Elem16* b, const Elem16* c) {
    m[0] = *a;
    m[1] = *b;
    m[2] = *c;
}

// FUNCTION: SpinTires.exe 0x005a7b60 ?At@At16A@exe_n@@QAEPAEH@Z size=12
u8* At16A::At(int index) {
    return reinterpret_cast<u8*>(this) + (index << 4);
}

// FUNCTION: SpinTires.exe 0x005a7b70 ?At@At16B@exe_n@@QAEPAEH@Z size=12
u8* At16B::At(int index) {
    return reinterpret_cast<u8*>(this) + (index << 4);
}

// FUNCTION: SpinTires.exe 0x005a7bc0 ?At@Mat4@exe_n@@QAEPAHHH@Z size=17
int* Mat4::At(int i, int j) {
    return &((Elem16*)this)[j].m_values[i];
}

// FUNCTION: SpinTires.exe 0x005a7be0 ?Set@Mat4@exe_n@@QAEXPBUElem16@2@000@Z size=110
void Mat4::Set(const Elem16* a, const Elem16* b, const Elem16* c, const Elem16* d) {
    m[0] = *a;
    m[1] = *b;
    m[2] = *c;
    m[3] = *d;
}

// FUNCTION: SpinTires.exe 0x005a8220 ??0SixNeg@exe_n@@QAE@XZ size=23
SixNeg::SixNeg() : m_00(-1), m_04(-1), m_08(-1), m_0c(-1), m_10(-1), m_14(-1) {}

// FUNCTION: SpinTires.exe 0x005a8250 ?Set28@WideSlots@exe_n@@QAEXH@Z size=10
void WideSlots::Set28(s32 v) {
    m_28 = v;
}

// FUNCTION: SpinTires.exe 0x005a8260 ?Set2c@WideSlots@exe_n@@QAEXH@Z size=10
void WideSlots::Set2c(s32 v) {
    m_2c = v;
}

// FUNCTION: SpinTires.exe 0x005a8270 ?Set30@WideSlots@exe_n@@QAEXH@Z size=10
void WideSlots::Set30(s32 v) {
    m_30 = v;
}

// FUNCTION: SpinTires.exe 0x005a8280 ?Set34@WideSlots@exe_n@@QAEXH@Z size=10
void WideSlots::Set34(s32 v) {
    m_34 = v;
}

// FUNCTION: SpinTires.exe 0x005a82a0 ?Set38@WideSlots@exe_n@@QAEXH@Z size=10
void WideSlots::Set38(s32 v) {
    m_38 = v;
}

// FUNCTION: SpinTires.exe 0x005a8bf0 ?And@WordAnd@exe_n@@QBEHH@Z size=9
s32 WordAnd::And(s32 v) const {
    return m_value & v;
}

// FUNCTION: SpinTires.exe 0x005a8cd0 ?NotZero@Flag10A@exe_n@@QBEPA_NPA_N@Z size=16
bool* Flag10A::NotZero(bool* out) const {
    *out = m_value != 0;
    return out;
}

// FUNCTION: SpinTires.exe 0x005a8df0 ??0PairA@exe_n@@QAE@XZ size=16
PairA::PairA() : m_a(0), m_b(0) {}

// FUNCTION: SpinTires.exe 0x005aa4b0 ?Flag1@TaggedPtr@exe_n@@QBEHXZ size=9
int TaggedPtr::Flag1() const {
    return (m_value >> 1) & 1;
}

// FUNCTION: SpinTires.exe 0x005aa4e0 ?Data@TaggedPtr@exe_n@@QAEPAEXZ size=9
u8* TaggedPtr::Data() {
    return reinterpret_cast<u8*>(this) + (m_value & ~3u);
}

// FUNCTION: SpinTires.exe 0x005aa500 ?Offset@TaggedPtr@exe_n@@QAEPAEH@Z size=9
u8* TaggedPtr::Offset(int i) {
    return reinterpret_cast<u8*>(this) + i;
}

// FUNCTION: SpinTires.exe 0x005aa510 ?Base@TaggedPtr@exe_n@@QAEPAEH@Z size=9
u8* TaggedPtr::Base(int i) {
    return reinterpret_cast<u8*>(this) - i;
}

// FUNCTION: SpinTires.exe 0x005aa530 ?End@TaggedPtr@exe_n@@QBEPAEXZ size=10
u8* TaggedPtr::End() const {
    return reinterpret_cast<u8*>(m_value & ~3u) - 16;
}

// FUNCTION: SpinTires.exe 0x005aa610 ?Len@SpanA@exe_n@@QBEHXZ size=10
int SpanA::Len() const {
    return m_end - m_begin - 16;
}

// FUNCTION: SpinTires.exe 0x005aa640 ?NotZero@Slot4A@exe_n@@QBE_NXZ size=9
bool Slot4A::NotZero() const {
    return m_value != 0;
}

// FUNCTION: SpinTires.exe 0x005aa670 ??0WordA@exe_n@@QAE@XZ size=9
WordA::WordA() : m_value(0) {}

// FUNCTION: SpinTires.exe 0x005aa680 ?HasValue@WordA@exe_n@@QBEPA_NPA_N@Z size=15
bool* WordA::HasValue(bool* out) const {
    *out = m_value != 0;
    return out;
}

// FUNCTION: SpinTires.exe 0x005aa690 ?Value@PtrHolder@exe_n@@QBEHXZ size=9
s32 PtrHolder::Value() const {
    return m_ptr->m_x & ~3;
}

// FUNCTION: SpinTires.exe 0x005aa6b0 ?Flag@PtrHolder@exe_n@@QBEPA_NPA_N@Z size=19
bool* PtrHolder::Flag(bool* out) const {
    *out = (m_ptr->m_x >> 1) & 1;
    return out;
}

// FUNCTION: SpinTires.exe 0x005aa6d0 ?SetBit@BitFlags@exe_n@@QAEPAU12@H@Z size=19
BitFlags* BitFlags::SetBit(int bit) {
    m_flags |= 1u << bit;
    return this;
}

// FUNCTION: SpinTires.exe 0x005aa6f0 ?ClearBit@BitFlags@exe_n@@QAEPAU12@H@Z size=21
BitFlags* BitFlags::ClearBit(int bit) {
    m_flags &= ~(1u << bit);
    return this;
}

// FUNCTION: SpinTires.exe 0x005aa710 ?TestBit@BitFlags@exe_n@@QBE_NH@Z size=25
bool BitFlags::TestBit(int bit) const {
    return (m_flags & (1u << bit)) != 0;
}

// FUNCTION: SpinTires.exe 0x005aa820 ?Ge@SpanU@exe_n@@QBE_NI@Z size=13
bool SpanU::Ge(u32 x) const {
    return x >= m_value;
}

// ---------------------------------------------------------------------------
// More object shapes.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x005a1280 ??0BufferCtorA@exe_n@@QAE@H@Z size=24
BufferCtorA::BufferCtorA(s32 size) : m_ptr(m_inline), m_size(size), m_cap(0x80000080) {}

// FUNCTION: SpinTires.exe 0x005a3450 ?Init@MixedInitA@exe_n@@QAEPAU12@H@Z size=41
MixedInitA* MixedInitA::Init(s32 v) {
    m_0c = v;
    m_00 = 0;
    m_04 = 0;
    m_08 = INT_MIN;
    m_10 = -1;
    m_14 = -1;
    return this;
}

// FUNCTION: SpinTires.exe 0x005acd50 ??0TableInitA@exe_n@@QAE@XZ size=48
TableInitA::TableInitA() {
    m_00 = 0;
    m_04 = 0x10;
    m_08 = 4;
    m_0c = 2;
    m_10 = 0;
    m_14 = 0;
    m_18 = '>';
    m_19 = '_';
    m_1a = 0;
    m_1b = 0;
}

// FUNCTION: SpinTires.exe 0x005a9de0 ??0Ctor4A@exe_n@@QAE@HHHH@Z size=32
Ctor4A::Ctor4A(s32 a, s32 b, s32 c, s32 d) : m_00(a), m_04(b), m_08(c), m_0c(d) {}

// FUNCTION: SpinTires.exe 0x005aa650 ??0Ctor3A@exe_n@@QAE@HHH@Z size=25
Ctor3A::Ctor3A(s32 a, s32 b, s32 c) : m_00(a), m_04(b), m_08(c) {}

// FUNCTION: SpinTires.exe 0x005ac550 ??0Ctor12A@exe_n@@QAE@HHHHHHHHHHHHH@Z size=88
Ctor12A::Ctor12A(s32 a0, s32 a1, s32 a2, s32, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8,
                 s32 a9, s32 a10, s32 a11) {
    m_value[0] = a0;
    m_value[1] = a1;
    m_value[2] = a2;
    m_value[3] = a3;
    m_value[4] = a4;
    m_value[5] = a5;
    m_value[6] = a6;
    m_value[7] = a7;
    m_value[8] = a8;
    m_value[9] = a9;
    m_value[10] = a10;
    m_value[11] = a11;
}

// FUNCTION: SpinTires.exe 0x005b3eb0 ??0BufferCtorB@exe_n@@QAE@H@Z size=24
BufferCtorB::BufferCtorB(s32 size) : m_ptr(m_inline), m_size(size), m_cap(0x80000010) {}

// FUNCTION: SpinTires.exe 0x005ac0f0 ?At@At20A@exe_n@@QAEPAHH@Z size=16
s32* At20A::At(int i) {
    return m_data + i * 5;
}

// FUNCTION: SpinTires.exe 0x005ac190 ?At@At24A@exe_n@@QAEPAHH@Z size=16
s32* At24A::At(int i) {
    return (s32*)(m_data + i);
}

// FUNCTION: SpinTires.exe 0x005ac2f0 ?Set@Slot8A@exe_n@@QAEXH@Z size=10
void Slot8A::Set(s32 v) {
    m_value = v;
}

// FUNCTION: SpinTires.exe 0x005b23e0 ?Add@SumA@exe_n@@QBEHH@Z size=9
s32 SumA::Add(s32 v) const {
    return m_value + v;
}

// FUNCTION: SpinTires.exe 0x005b23f0 ?Back@ByteBuf@exe_n@@QAEPAEXZ size=10
u8* ByteBuf::Back() {
    return m_data + m_count - 1;
}

// FUNCTION: SpinTires.exe 0x005b2410 ?At@At36A@exe_n@@QAEPAHH@Z size=15
s32* At36A::At(int i) {
    return (s32*)(m_data + i);
}

// FUNCTION: SpinTires.exe 0x005b2420 ?At@At36B@exe_n@@QAEPAHH@Z size=15
s32* At36B::At(int i) {
    return (s32*)(m_data + i);
}

// FUNCTION: SpinTires.exe 0x005b24b0 ?At@At112A@exe_n@@QAEPAHH@Z size=12
s32* At112A::At(int i) {
    return (s32*)(m_data + i);
}

// FUNCTION: SpinTires.exe 0x005b24c0 ?At@At112B@exe_n@@QAEPAHH@Z size=12
s32* At112B::At(int i) {
    return (s32*)(m_data + i);
}

// FUNCTION: SpinTires.exe 0x005b25a0 ?IsNotMinus1@exe_n@@YA_NH@Z size=11
bool IsNotMinus1(int x) {
    return x != -1;
}

// FUNCTION: SpinTires.exe 0x005b3070 ?Alloc@ByteBuf@exe_n@@QAEPAEH@Z size=19
u8* ByteBuf::Alloc(s32 n) {
    s32 old = m_count;
    m_count = old + n;
    return m_data + old;
}

// Residue: target `lea eax, [edx+eax*0x4]` vs base `push esi` (register/schedule).
// FUNCTION: SpinTires.exe 0x005b3130 ?Push@IntVecA@exe_n@@QAEXPBH@Z size=22
void IntVecA::Push(const s32* v) {
    s32* slot = m_data + m_count;
    s32* const* slotView = &slot;
    **slotView = *v;
    m_count++;
}

// FUNCTION: SpinTires.exe 0x005b3630 ?Truncate@ByteBuf@exe_n@@QAEXXZ size=15
void ByteBuf::Truncate() {
    m_count -= 2;
    m_data[m_count - 1] = 0;
}

// ---------------------------------------------------------------------------
// Coverage wave: +0x04 word getter (26 ICF-identical copies).
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x005a0cf0 ?Get@Get04A@exe_n@@QBEHXZ size=4
s32 Get04A::Get() const { return m_value; }
// FUNCTION: SpinTires.exe 0x005a2960 ?Get@Get04B@exe_n@@QBEHXZ size=4
s32 Get04B::Get() const { return m_value; }
// FUNCTION: SpinTires.exe 0x005a29c0 ?Get@Get04C@exe_n@@QBEHXZ size=4
s32 Get04C::Get() const { return m_value; }
// FUNCTION: SpinTires.exe 0x005a8c70 ?Get@Get04D@exe_n@@QBEHXZ size=4
s32 Get04D::Get() const { return m_value; }
// FUNCTION: SpinTires.exe 0x005a9e50 ?Get@Get04E@exe_n@@QBEHXZ size=4
s32 Get04E::Get() const { return m_value; }
// FUNCTION: SpinTires.exe 0x005aa000 ?Get@Get04F@exe_n@@QBEHXZ size=4
s32 Get04F::Get() const { return m_value; }
// FUNCTION: SpinTires.exe 0x005abe50 ?Get@Get04G@exe_n@@QBEHXZ size=4
s32 Get04G::Get() const { return m_value; }
// FUNCTION: SpinTires.exe 0x005abf60 ?Get@Get04H@exe_n@@QBEHXZ size=4
s32 Get04H::Get() const { return m_value; }
// FUNCTION: SpinTires.exe 0x005abf70 ?Get@Get04I@exe_n@@QBEHXZ size=4
s32 Get04I::Get() const { return m_value; }
// FUNCTION: SpinTires.exe 0x005b2240 ?Get@Get04J@exe_n@@QBEHXZ size=4
s32 Get04J::Get() const { return m_value; }
// FUNCTION: SpinTires.exe 0x005b22e0 ?Get@Get04K@exe_n@@QBEHXZ size=4
s32 Get04K::Get() const { return m_value; }
// FUNCTION: SpinTires.exe 0x005b2350 ?Get@Get04L@exe_n@@QBEHXZ size=4
s32 Get04L::Get() const { return m_value; }
// FUNCTION: SpinTires.exe 0x005b23b0 ?Get@Get04M@exe_n@@QBEHXZ size=4
s32 Get04M::Get() const { return m_value; }
// FUNCTION: SpinTires.exe 0x005b2400 ?Get@Get04N@exe_n@@QBEHXZ size=4
s32 Get04N::Get() const { return m_value; }
// FUNCTION: SpinTires.exe 0x005b2430 ?Get@Get04O@exe_n@@QBEHXZ size=4
s32 Get04O::Get() const { return m_value; }
// FUNCTION: SpinTires.exe 0x005b2470 ?Get@Get04P@exe_n@@QBEHXZ size=4
s32 Get04P::Get() const { return m_value; }
// FUNCTION: SpinTires.exe 0x005b24d0 ?Get@Get04Q@exe_n@@QBEHXZ size=4
s32 Get04Q::Get() const { return m_value; }
// FUNCTION: SpinTires.exe 0x005b2530 ?Get@Get04R@exe_n@@QBEHXZ size=4
s32 Get04R::Get() const { return m_value; }
// FUNCTION: SpinTires.exe 0x005b2e60 ?Get@Get04S@exe_n@@QBEHXZ size=4
s32 Get04S::Get() const { return m_value; }
// FUNCTION: SpinTires.exe 0x005b6400 ?Get@Get04T@exe_n@@QBEHXZ size=4
s32 Get04T::Get() const { return m_value; }
// FUNCTION: SpinTires.exe 0x005b7130 ?Get@Get04U@exe_n@@QBEHXZ size=4
s32 Get04U::Get() const { return m_value; }
// FUNCTION: SpinTires.exe 0x005b98a0 ?Get@Get04V@exe_n@@QBEHXZ size=4
s32 Get04V::Get() const { return m_value; }
// FUNCTION: SpinTires.exe 0x005bc3a0 ?Get@Get04W@exe_n@@QBEHXZ size=4
s32 Get04W::Get() const { return m_value; }
// FUNCTION: SpinTires.exe 0x005bd930 ?Get@Get04X@exe_n@@QBEHXZ size=4
s32 Get04X::Get() const { return m_value; }
// FUNCTION: SpinTires.exe 0x005bd940 ?Get@Get04Y@exe_n@@QBEHXZ size=4
s32 Get04Y::Get() const { return m_value; }
// FUNCTION: SpinTires.exe 0x005be8f0 ?Get@Get04Z@exe_n@@QBEHXZ size=4
s32 Get04Z::Get() const { return m_value; }

// ---------------------------------------------------------------------------
// Coverage wave: +0x08 word getter (5 ICF-identical copies).
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x005ac2e0 ?Get@Get08A@exe_n@@QBEHXZ size=4
s32 Get08A::Get() const { return m_value; }
// FUNCTION: SpinTires.exe 0x005bd950 ?Get@Get08B@exe_n@@QBEHXZ size=4
s32 Get08B::Get() const { return m_value; }
// FUNCTION: SpinTires.exe 0x005bd970 ?Get@Get08C@exe_n@@QBEHXZ size=4
s32 Get08C::Get() const { return m_value; }
// FUNCTION: SpinTires.exe 0x005be4d0 ?Get@Get08D@exe_n@@QBEHXZ size=4
s32 Get08D::Get() const { return m_value; }
// FUNCTION: SpinTires.exe 0x005be910 ?Get@Get08E@exe_n@@QBEHXZ size=4
s32 Get08E::Get() const { return m_value; }

// ---------------------------------------------------------------------------
// Coverage wave: +0x0C word getter (3 ICF-identical copies).
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x005a8810 ?Get@Get0CA@exe_n@@QBEHXZ size=4
s32 Get0CA::Get() const { return m_value; }
// FUNCTION: SpinTires.exe 0x005ac030 ?Get@Get0CB@exe_n@@QBEHXZ size=4
s32 Get0CB::Get() const { return m_value; }
// FUNCTION: SpinTires.exe 0x005b7490 ?Get@Get0CC@exe_n@@QBEHXZ size=4
s32 Get0CC::Get() const { return m_value; }

// ---------------------------------------------------------------------------
// Coverage wave: +0x10 / +0x14 word getters (2 ICF-identical copies each).
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x005aa5f0 ?Get@Get10A@exe_n@@QBEHXZ size=4
s32 Get10A::Get() const { return m_value; }
// FUNCTION: SpinTires.exe 0x005aa620 ?Get@Get10B@exe_n@@QBEHXZ size=4
s32 Get10B::Get() const { return m_value; }
// FUNCTION: SpinTires.exe 0x005aa630 ?Get@Get14A@exe_n@@QBEHXZ size=4
s32 Get14A::Get() const { return m_value; }
// FUNCTION: SpinTires.exe 0x005ac100 ?Get@Get14B@exe_n@@QBEHXZ size=4
s32 Get14B::Get() const { return m_value; }

// ---------------------------------------------------------------------------
// Coverage wave: address getter `this + N`.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x005a7ba0 ?Addr@Addr10A@exe_n@@QAEPAEXZ size=4
u8* Addr10A::Addr() { return reinterpret_cast<u8*>(this) + 0x10; }
// FUNCTION: SpinTires.exe 0x005aa520 ?Addr@Addr10B@exe_n@@QAEPAEXZ size=4
u8* Addr10B::Addr() { return reinterpret_cast<u8*>(this) + 0x10; }
// FUNCTION: SpinTires.exe 0x005bd8b0 ?Addr@Addr10C@exe_n@@QAEPAEXZ size=4
u8* Addr10C::Addr() { return reinterpret_cast<u8*>(this) + 0x10; }
// FUNCTION: SpinTires.exe 0x005ac530 ?Addr@Addr28A@exe_n@@QAEPAEXZ size=4
u8* Addr28A::Addr() { return reinterpret_cast<u8*>(this) + 0x28; }
// FUNCTION: SpinTires.exe 0x005ac540 ?Addr@Addr28B@exe_n@@QAEPAEXZ size=4
u8* Addr28B::Addr() { return reinterpret_cast<u8*>(this) + 0x28; }

// ---------------------------------------------------------------------------
// Coverage wave: free functions returning the second argument.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x005a1b10 ?SecondA@exe_n@@YAHHH@Z size=5
int SecondA(int, int b) { return b; }
// FUNCTION: SpinTires.exe 0x005a1f10 ?SecondB@exe_n@@YAHHH@Z size=5
int SecondB(int, int b) { return b; }
// FUNCTION: SpinTires.exe 0x005a2290 ?SecondC@exe_n@@YAHHH@Z size=5
int SecondC(int, int b) { return b; }
// FUNCTION: SpinTires.exe 0x005a2f90 ?SecondD@exe_n@@YAHHH@Z size=5
int SecondD(int, int b) { return b; }
// FUNCTION: SpinTires.exe 0x005a8c40 ?SecondE@exe_n@@YAHHH@Z size=5
int SecondE(int, int b) { return b; }
// FUNCTION: SpinTires.exe 0x005acd80 ?SecondF@exe_n@@YAHHH@Z size=5
int SecondF(int, int b) { return b; }
// FUNCTION: SpinTires.exe 0x005b5a20 ?SecondG@exe_n@@YAHHH@Z size=5
int SecondG(int, int b) { return b; }
// FUNCTION: SpinTires.exe 0x005b7c60 ?SecondH@exe_n@@YAHHH@Z size=5
int SecondH(int, int b) { return b; }
// FUNCTION: SpinTires.exe 0x005b7c70 ?SecondI@exe_n@@YAHHH@Z size=5
int SecondI(int, int b) { return b; }
// FUNCTION: SpinTires.exe 0x005beba0 ?SecondJ@exe_n@@YAHHH@Z size=5
int SecondJ(int, int b) { return b; }
// FUNCTION: SpinTires.exe 0x005bebb0 ?SecondK@exe_n@@YAHHH@Z size=5
int SecondK(int, int b) { return b; }
// FUNCTION: SpinTires.exe 0x005bec30 ?SecondL@exe_n@@YAHHH@Z size=5
int SecondL(int, int b) { return b; }
// FUNCTION: SpinTires.exe 0x005bec40 ?SecondM@exe_n@@YAHHH@Z size=5
int SecondM(int, int b) { return b; }
// FUNCTION: SpinTires.exe 0x005bec70 ?SecondN@exe_n@@YAHHH@Z size=5
int SecondN(int, int b) { return b; }
// FUNCTION: SpinTires.exe 0x005bec80 ?SecondO@exe_n@@YAHHH@Z size=5
int SecondO(int, int b) { return b; }
// FUNCTION: SpinTires.exe 0x005bed40 ?SecondP@exe_n@@YAHHH@Z size=5
int SecondP(int, int b) { return b; }
// FUNCTION: SpinTires.exe 0x005bed50 ?SecondQ@exe_n@@YAHHH@Z size=5
int SecondQ(int, int b) { return b; }

// ---------------------------------------------------------------------------
// Coverage wave: constructors storing the shared vtable pointer.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x005a0de0 ?Install@VtsA@exe_n@@QAEXXZ size=7
// RELOC: 0x2 DIR32 _g_N_00BECE58
void VtsA::Install() { m_vtbl = &g_N_00BECE58; }
// FUNCTION: SpinTires.exe 0x005a0ea0 ?Install@VtsB@exe_n@@QAEXXZ size=7
// RELOC: 0x2 DIR32 _g_N_00BECE58
void VtsB::Install() { m_vtbl = &g_N_00BECE58; }
// FUNCTION: SpinTires.exe 0x005a0f20 ?Install@VtsC@exe_n@@QAEXXZ size=7
// RELOC: 0x2 DIR32 _g_N_00BECE58
void VtsC::Install() { m_vtbl = &g_N_00BECE58; }
// FUNCTION: SpinTires.exe 0x005a1300 ?Install@VtsD@exe_n@@QAEXXZ size=7
// RELOC: 0x2 DIR32 _g_N_00BECE58
void VtsD::Install() { m_vtbl = &g_N_00BECE58; }
// FUNCTION: SpinTires.exe 0x005aca50 ?Install@VtsE@exe_n@@QAEXXZ size=7
// RELOC: 0x2 DIR32 _g_N_00BECE58
void VtsE::Install() { m_vtbl = &g_N_00BECE58; }
// FUNCTION: SpinTires.exe 0x005aca60 ?Install@VtsF@exe_n@@QAEXXZ size=7
// RELOC: 0x2 DIR32 _g_N_00BECE58
void VtsF::Install() { m_vtbl = &g_N_00BECE58; }
// FUNCTION: SpinTires.exe 0x005aca70 ?Install@VtsG@exe_n@@QAEXXZ size=7
// RELOC: 0x2 DIR32 _g_N_00BECE58
void VtsG::Install() { m_vtbl = &g_N_00BECE58; }
// FUNCTION: SpinTires.exe 0x005b5000 ?Install@VtsH@exe_n@@QAEXXZ size=7
// RELOC: 0x2 DIR32 _g_N_00BECE58
void VtsH::Install() { m_vtbl = &g_N_00BECE58; }
// FUNCTION: SpinTires.exe 0x005b5620 ?Install@VtsI@exe_n@@QAEXXZ size=7
// RELOC: 0x2 DIR32 _g_N_00BECE58
void VtsI::Install() { m_vtbl = &g_N_00BECE58; }
// FUNCTION: SpinTires.exe 0x005b5670 ?Install@VtsJ@exe_n@@QAEXXZ size=7
// RELOC: 0x2 DIR32 _g_N_00BECE58
void VtsJ::Install() { m_vtbl = &g_N_00BECE58; }
// FUNCTION: SpinTires.exe 0x005b5680 ?Install@VtsK@exe_n@@QAEXXZ size=7
// RELOC: 0x2 DIR32 _g_N_00BECE58
void VtsK::Install() { m_vtbl = &g_N_00BECE58; }

// ---------------------------------------------------------------------------
// Coverage wave: `mov eax,ecx; ret 4` methods returning this.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x005a2c30 ?Ret@RetThisA@exe_n@@QAEPAU12@H@Z size=5
RetThisA* RetThisA::Ret(int) { return this; }
// FUNCTION: SpinTires.exe 0x005b0e20 ?Ret@RetThisB@exe_n@@QAEPAU12@H@Z size=5
RetThisB* RetThisB::Ret(int) { return this; }
// FUNCTION: SpinTires.exe 0x005b2210 ?Ret@RetThisC@exe_n@@QAEPAU12@H@Z size=5
RetThisC* RetThisC::Ret(int) { return this; }
// FUNCTION: SpinTires.exe 0x005b2d50 ?Ret@RetThisD@exe_n@@QAEPAU12@H@Z size=5
RetThisD* RetThisD::Ret(int) { return this; }
// FUNCTION: SpinTires.exe 0x005bebe0 ?Ret@RetThisE@exe_n@@QAEPAU12@H@Z size=5
RetThisE* RetThisE::Ret(int) { return this; }
// FUNCTION: SpinTires.exe 0x005becd0 ?Ret@RetThisF@exe_n@@QAEPAU12@H@Z size=5
RetThisF* RetThisF::Ret(int) { return this; }
// FUNCTION: SpinTires.exe 0x005bf050 ?Ret@RetThisG@exe_n@@QAEPAU12@H@Z size=5
RetThisG* RetThisG::Ret(int) { return this; }
// FUNCTION: SpinTires.exe 0x005bf060 ?Ret@RetThisH@exe_n@@QAEPAU12@H@Z size=5
RetThisH* RetThisH::Ret(int) { return this; }

// ---------------------------------------------------------------------------
// Coverage wave 2: small repeated leaf shapes.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x005a9f50 ?SwapA@exe_n@@YAXPAH0@Z size=19
void SwapA(s32* a, s32* b) { s32 t = *a; *a = *b; *b = t; }
// FUNCTION: SpinTires.exe 0x005aa0a0 ?SwapB@exe_n@@YAXPAH0@Z size=19
void SwapB(s32* a, s32* b) { s32 t = *a; *a = *b; *b = t; }
// FUNCTION: SpinTires.exe 0x005b6470 ?SwapC@exe_n@@YAXPAH0@Z size=19
void SwapC(s32* a, s32* b) { s32 t = *a; *a = *b; *b = t; }
// FUNCTION: SpinTires.exe 0x005b6490 ?SwapD@exe_n@@YAXPAH0@Z size=19
void SwapD(s32* a, s32* b) { s32 t = *a; *a = *b; *b = t; }

// FUNCTION: SpinTires.exe 0x005a0530 ?Ret1A@exe_n@@YGHH@Z size=8
int __stdcall Ret1A(int) { return 1; }
// FUNCTION: SpinTires.exe 0x005a05d0 ?Ret1B@exe_n@@YGHH@Z size=8
int __stdcall Ret1B(int) { return 1; }
// FUNCTION: SpinTires.exe 0x005a8790 ?Ret1C@exe_n@@YGHH@Z size=8
int __stdcall Ret1C(int) { return 1; }
// FUNCTION: SpinTires.exe 0x005ab170 ?Ret1D@exe_n@@YGHH@Z size=8
int __stdcall Ret1D(int) { return 1; }

// FUNCTION: SpinTires.exe 0x005acb30 ?SetTrueA@exe_n@@YGXPA_N@Z size=10
void __stdcall SetTrueA(bool* p) { *p = true; }
// FUNCTION: SpinTires.exe 0x005b69a0 ?SetTrueB@exe_n@@YGXPA_N@Z size=10
void __stdcall SetTrueB(bool* p) { *p = true; }
// FUNCTION: SpinTires.exe 0x005b7470 ?SetTrueC@exe_n@@YGXPA_N@Z size=10
void __stdcall SetTrueC(bool* p) { *p = true; }
// FUNCTION: SpinTires.exe 0x005b7480 ?SetTrueD@exe_n@@YGXPA_N@Z size=10
void __stdcall SetTrueD(bool* p) { *p = true; }

// FUNCTION: SpinTires.exe 0x005a0dd0 ?Ret1x8A@exe_n@@YGHHH@Z size=8
int __stdcall Ret1x8A(int, int) { return 1; }
// FUNCTION: SpinTires.exe 0x005b69c0 ?Ret1x8B@exe_n@@YGHHH@Z size=8
int __stdcall Ret1x8B(int, int) { return 1; }
// FUNCTION: SpinTires.exe 0x005be200 ?Ret1x8C@exe_n@@YGHHH@Z size=8
int __stdcall Ret1x8C(int, int) { return 1; }

// FUNCTION: SpinTires.exe 0x005ab970 ?Ret0A@exe_n@@YGHH@Z size=5
int __stdcall Ret0A(int) { return 0; }
// FUNCTION: SpinTires.exe 0x005ac010 ?Ret0B@exe_n@@YGHH@Z size=5
int __stdcall Ret0B(int) { return 0; }
// FUNCTION: SpinTires.exe 0x005ac020 ?Ret0C@exe_n@@YGHH@Z size=5
int __stdcall Ret0C(int) { return 0; }

// FUNCTION: SpinTires.exe 0x005b69b0 ?SetFalseA@exe_n@@YGXPA_N@Z size=10
void __stdcall SetFalseA(bool* p) { *p = false; }
// FUNCTION: SpinTires.exe 0x005be220 ?SetFalseB@exe_n@@YGXPA_N@Z size=10
void __stdcall SetFalseB(bool* p) { *p = false; }

// FUNCTION: SpinTires.exe 0x005bec20 ?IsPow2A@exe_n@@YA_NH@Z size=15
bool IsPow2A(int n) { return (n & (n - 1)) == 0; }
// FUNCTION: SpinTires.exe 0x005bed30 ?IsPow2B@exe_n@@YA_NH@Z size=15
bool IsPow2B(int n) { return (n & (n - 1)) == 0; }

// FUNCTION: SpinTires.exe 0x005bebf0 ?Get@Mask31A@exe_n@@QBEHXZ size=9
s32 Mask31A::Get() const { return m_value & 0x7fffffff; }
// FUNCTION: SpinTires.exe 0x005bece0 ?Get@Mask31B@exe_n@@QBEHXZ size=9
s32 Mask31B::Get() const { return m_value & 0x7fffffff; }

// FUNCTION: SpinTires.exe 0x005bec00 ?Get@IncMaskA@exe_n@@QBEHXZ size=10
s32 IncMaskA::Get() const { return (m_value + 1) & 0x7fffffff; }
// FUNCTION: SpinTires.exe 0x005becf0 ?Get@IncMaskB@exe_n@@QBEHXZ size=10
s32 IncMaskB::Get() const { return (m_value + 1) & 0x7fffffff; }

// FUNCTION: SpinTires.exe 0x005aca10 ?Get@Byte0DA@exe_n@@QBEIXZ size=5
u32 Byte0DA::Get() const { return m_value; }
// FUNCTION: SpinTires.exe 0x005bdb50 ?Get@Byte0DB@exe_n@@QBEIXZ size=5
u32 Byte0DB::Get() const { return m_value; }

// FUNCTION: SpinTires.exe 0x005a04e0 ?GlobalGetA@exe_n@@YAHXZ size=6
// RELOC: 0x1 DIR32 _g_N_00CC0BCC
s32 GlobalGetA() { return g_N_00CC0BCC; }
// FUNCTION: SpinTires.exe 0x005a04f0 ?GlobalGetB@exe_n@@YAHXZ size=6
// RELOC: 0x1 DIR32 _g_N_00CC0BCC
s32 GlobalGetB() { return g_N_00CC0BCC; }

// FUNCTION: SpinTires.exe 0x005a0540 ?Neg1A@exe_n@@YAHXZ size=4
int Neg1A() { return -1; }
// FUNCTION: SpinTires.exe 0x005be210 ?Neg1B@exe_n@@YAHXZ size=4
int Neg1B() { return -1; }

// FUNCTION: SpinTires.exe 0x005a0550 ?BoolTrueA@exe_n@@YG_NH@Z size=5
bool __stdcall BoolTrueA(int) { return true; }
// FUNCTION: SpinTires.exe 0x005a0560 ?BoolTrueB@exe_n@@YG_NH@Z size=5
bool __stdcall BoolTrueB(int) { return true; }

// FUNCTION: SpinTires.exe 0x005b63e0 ?At@At5A@exe_n@@QAEPAHH@Z size=15
s32* At5A::At(int i) { return m_data + i * 5; }
// FUNCTION: SpinTires.exe 0x005b63f0 ?At@At5B@exe_n@@QAEPAHH@Z size=15
s32* At5B::At(int i) { return m_data + i * 5; }

// FUNCTION: SpinTires.exe 0x005a6970 ?Fabs2A@exe_n@@YAMM@Z size=15
float Fabs2A(float x) { x = fabsf(x); return x; }
// FUNCTION: SpinTires.exe 0x005ba150 ?Fabs2B@exe_n@@YAMM@Z size=15
float Fabs2B(float x) { x = fabsf(x); return x; }

// ---------------------------------------------------------------------------
// Coverage wave 3: multi-copy record shapes.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x005b8000 ?Swap@Swap3A@exe_n@@QAEXPAU12@@Z size=45
void Swap3A::Swap(Swap3A* o) {
    s32 t0 = m_00;
    m_00 = o->m_00;
    s32 t1 = m_04;
    m_04 = o->m_04;
    s32 t2 = m_08;
    m_08 = o->m_08;
    o->m_08 = t2;
    o->m_04 = t1;
    o->m_00 = t0;
}
// FUNCTION: SpinTires.exe 0x005bee20 ?Swap@Swap3B@exe_n@@QAEXPAU12@@Z size=45
void Swap3B::Swap(Swap3B* o) {
    s32 t0 = m_00;
    m_00 = o->m_00;
    s32 t1 = m_04;
    m_04 = o->m_04;
    s32 t2 = m_08;
    m_08 = o->m_08;
    o->m_08 = t2;
    o->m_04 = t1;
    o->m_00 = t0;
}
// FUNCTION: SpinTires.exe 0x005bef30 ?Swap@Swap3C@exe_n@@QAEXPAU12@@Z size=45
void Swap3C::Swap(Swap3C* o) {
    s32 t0 = m_00;
    m_00 = o->m_00;
    s32 t1 = m_04;
    m_04 = o->m_04;
    s32 t2 = m_08;
    m_08 = o->m_08;
    o->m_08 = t2;
    o->m_04 = t1;
    o->m_00 = t0;
}

// FUNCTION: SpinTires.exe 0x005bede0 ?Init@CTriDecA@exe_n@@QAEXHHH@Z size=30
void CTriDecA::Init(s32 a, s32 b, s32 c) { m_a = a; m_b = b | (s32)0x80000000; m_c = c - 1; }
// FUNCTION: SpinTires.exe 0x005beef0 ?Init@CTriDecB@exe_n@@QAEXHHH@Z size=30
void CTriDecB::Init(s32 a, s32 b, s32 c) { m_a = a; m_b = b | (s32)0x80000000; m_c = c - 1; }

// FUNCTION: SpinTires.exe 0x005aa100 ?Init@CTriOrA@exe_n@@QAEXHHH@Z size=28
void CTriOrA::Init(s32 a, s32 b, s32 c) { m_a = a; m_b = b; m_c = c | (s32)0x80000000; }
// FUNCTION: SpinTires.exe 0x005bc4f0 ?Init@CTriOrB@exe_n@@QAEXHHH@Z size=28
void CTriOrB::Init(s32 a, s32 b, s32 c) { m_a = a; m_b = b; m_c = c | (s32)0x80000000; }

// FUNCTION: SpinTires.exe 0x005aa080 ?Init@Ctor4ArgA@exe_n@@QAEXHHHH@Z size=23
void Ctor4ArgA::Init(s32 a, s32 b, s32 c, s32) {
    m_a = a;
    m_b = b;
    m_c = c;
}
// FUNCTION: SpinTires.exe 0x005bc4c0 ?Init@Ctor4ArgB@exe_n@@QAEXHHHH@Z size=23
void Ctor4ArgB::Init(s32 a, s32 b, s32 c, s32) {
    m_a = a;
    m_b = b;
    m_c = c;
}

// FUNCTION: SpinTires.exe 0x005bd540 ?Push@ListPushA@exe_n@@QAEXPAUListNode@2@H@Z size=18
void ListPushA::Push(ListNode* node, int) {
    ListNode* old = m_head;
    ++m_count;
    node->m_next = old;
    m_head = node;
}
// FUNCTION: SpinTires.exe 0x005bd5a0 ?Push@ListPushB@exe_n@@QAEXPAUListNode@2@H@Z size=18
void ListPushB::Push(ListNode* node, int) {
    ListNode* old = m_head;
    ++m_count;
    node->m_next = old;
    m_head = node;
}

// FUNCTION: SpinTires.exe 0x005b2050 ?Equals@EqualsA@exe_n@@QBEPA_NPA_NH@Z size=18
bool* EqualsA::Equals(bool* out, s32 v) const {
    *out = m_value == v;
    return out;
}
// FUNCTION: SpinTires.exe 0x005b20c0 ?Equals@EqualsB@exe_n@@QBEPA_NPA_NH@Z size=18
bool* EqualsB::Equals(bool* out, s32 v) const {
    *out = m_value == v;
    return out;
}

// ---------------------------------------------------------------------------
// Coverage wave 4: single-field getters at assorted offsets.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x005ac180 ?Get@Get1CA@exe_n@@QBEHXZ size=4
s32 Get1CA::Get() const { return m_value; }
// FUNCTION: SpinTires.exe 0x005ac330 ?Get@Get2CA@exe_n@@QBEHXZ size=4
s32 Get2CA::Get() const { return m_value; }
// FUNCTION: SpinTires.exe 0x005bc690 ?Get@Get30A@exe_n@@QBEHXZ size=4
s32 Get30A::Get() const { return m_value; }
// FUNCTION: SpinTires.exe 0x005bc680 ?Get@Get34A@exe_n@@QBEHXZ size=4
s32 Get34A::Get() const { return m_value; }
// FUNCTION: SpinTires.exe 0x005a8290 ?Get@Get38A@exe_n@@QBEHXZ size=4
s32 Get38A::Get() const { return m_value; }
// FUNCTION: SpinTires.exe 0x005abaf0 ?Get@Get54A@exe_n@@QBEHXZ size=4
s32 Get54A::Get() const { return m_value; }
// FUNCTION: SpinTires.exe 0x005ab190 ?Get@GetD4A@exe_n@@QBEHXZ size=7
s32 GetD4A::Get() const { return m_value; }
// FUNCTION: SpinTires.exe 0x005a1410 ?Get@Get250A@exe_n@@QBEHXZ size=7
s32 Get250A::Get() const { return m_value; }
// FUNCTION: SpinTires.exe 0x005a9500 ?Get@GetAB4A@exe_n@@QBEHXZ size=7
s32 GetAB4A::Get() const { return m_value; }
// FUNCTION: SpinTires.exe 0x005a7b90 ?Addr@Addr20A@exe_n@@QAEPAEXZ size=4
u8* Addr20A::Addr() { return reinterpret_cast<u8*>(this) + 0x20; }
// FUNCTION: SpinTires.exe 0x005a7b80 ?Addr@Addr30A@exe_n@@QAEPAEXZ size=4
u8* Addr30A::Addr() { return reinterpret_cast<u8*>(this) + 0x30; }

// ---------------------------------------------------------------------------
// Coverage wave 5: x87 square-root wrappers.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x005a3da0 ?SqrtA@exe_n@@YAMM@Z size=18
float SqrtA(float x) { x = sqrtf(x); return x; }
// FUNCTION: SpinTires.exe 0x005a6930 ?SqrtB@exe_n@@YAMM@Z size=18
float SqrtB(float x) { x = sqrtf(x); return x; }
// FUNCTION: SpinTires.exe 0x005abab0 ?SqrtC@exe_n@@YAMM@Z size=18
float SqrtC(float x) { x = sqrtf(x); return x; }
// FUNCTION: SpinTires.exe 0x005a3dc0 ?InvSqrtA@exe_n@@YAMM@Z size=30
float InvSqrtA(float x) { x = sqrtf(x); x = 1.0f / x; return x; }
// FUNCTION: SpinTires.exe 0x005a6950 ?InvSqrtB@exe_n@@YAMM@Z size=30
float InvSqrtB(float x) { x = sqrtf(x); x = 1.0f / x; return x; }

// ---------------------------------------------------------------------------
// Coverage wave 28: exact-twin harvest.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x005ab180 ?Ret1NoArg@exe_n@@YAHXZ size=6
int Ret1NoArg() { return 1; }
// FUNCTION: SpinTires.exe 0x005b8070 ?Next@Next08A@exe_n@@QBEHXZ size=5
s32 Next08A::Next() const { return m_value + 1; }

extern "C" void __cdecl FUN_005a6980(void* a, void* b);
// FUNCTION: SpinTires.exe 0x005a7990 ?Forward5a6980@exe_n@@YAXPAX0@Z size=5
// RELOC: 0x1 REL32 _FUN_005a6980
void Forward5a6980(void* a, void* b) { FUN_005a6980(a, b); }

// ---------------------------------------------------------------------------
// Near misses (register/schedule wall; kept for the byte coverage and the
// exact remaining delta):
//   0x005a3620 ?ToUpper@exe_n@@YADD@Z   91.4%: target `sub al, 0x20`, base
//       `add al, 0xe0` (same value; every char/int spelling tried canonicalises
//       to add -0x20).
//   0x005a37e0 ?StrLen@exe_n@@YAHPBD@Z  96.9%: register swap only (target
//       edx = s + 1, cl = char; base ecx = s + 1, dl = char).
//   0x005b3130 ?Push@IntVecA@exe_n@@QAEXPBH@Z  70.5%: target computes the
//       element address with `lea eax, [edx+eax*4]` and loads the value into
//       edx; base keeps the `[edx+eax*4]` addressing form and uses esi.
// ---------------------------------------------------------------------------

} // namespace exe_n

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
extern "C" int __cdecl FUN_00597460(void*, void*, u32);
extern "C" void __cdecl FUN_005b27a0(void*, int, int, void*);
extern "C" void __cdecl FUN_005bd240(void*, int, int, void*);
extern "C" void __fastcall FUN_005bf2e0(void* self);
extern "C" void __stdcall FUN_005bfc20(void* a, int n);
extern "C" void* __fastcall FUN_005a14d0(void* self);
extern "C" void* __fastcall FUN_005a2170(void* self);
extern "C" void* __fastcall FUN_005b53f0(void* self);
extern "C" void* __fastcall FUN_005b58c0(void* self);
extern "C" void* __fastcall FUN_005b5a60(void* self);
extern "C" void* __fastcall FUN_005b5f70(void* self);
extern "C" void* __fastcall FUN_005b6a30(void* self);
extern "C" void* __fastcall FUN_005b7900(void* self);
extern "C" void* __fastcall FUN_005b7ca0(void* self);
extern "C" void* __fastcall FUN_005b7cd0(void* self);
extern "C" void* __fastcall FUN_005b7d00(void* self);
extern "C" void* __fastcall FUN_005b7d30(void* self);
extern "C" void* __fastcall FUN_005b8100(void* self);
extern "C" void* __fastcall FUN_005b8460(void* self);
extern "C" void* __fastcall FUN_005bc760(void* self);
extern "C" void* __fastcall FUN_005be260(void* self);
extern "C" void* __fastcall FUN_005bf130(void* self);
extern "C" void* __fastcall FUN_005bf2b0(void* self);
extern "C" void* __fastcall FUN_005bfbf0(void* self);
extern "C" void* __fastcall FUN_005c20a0(void* self);
namespace w30 { extern "C" unsigned long g_ExeQ_CBA834; }
namespace w30 { struct AdjBaseA_4 { virtual void Method(); };
struct AdjBaseB_4 { virtual void Method(); }; }
namespace w30 { struct AllocR { virtual void m0(); virtual void m1(); virtual void m2(void*, u32);
    virtual void m3(); virtual void Deallocate(void*, u32); }; }
namespace w30 { struct Call_005aba40 { void Method(int x); }; }
namespace w30 { struct Callee005a2170 { void call(); }; }
namespace w30 { struct Callee005a8820 { void call(); }; }
namespace w30 { struct Callee005a98d0 { void call(); }; }
namespace w30 { struct Callee005aa940 { void call(); }; }
namespace w30 { struct Callee005b6190 { void call(); }; }
namespace w30 { struct Callee005bbf60 { void call(); }; }
namespace w30 { struct Callee005bc760 { void call(); }; }
namespace w30 { struct DispatchVtbl2 { virtual void slot0(); virtual void* slot1(int); virtual void slot2(void*, int); };
struct TlsDispatch2 { u8 m_pad[0x2c]; DispatchVtbl2* m_dispatch; }; }
namespace w30 { struct FUN_005bf2e0 { void Go(void* p); }; struct FUN_005bed80 { void Method(); }; }
namespace w30 { struct Grow_005bf070 { void Grow(void*, u32, u32); }; }
namespace w30 { struct Grow_005bfb80 { void Grow(void*, u32, u32); }; }
namespace w30 { struct Rec8 { int m_key; int m_pad; }; }
namespace w30 { struct TailObj005a4b80 { void g_005a4b80(); }; }
namespace w30 { struct TailObj005aba30 { void g_005aba30(); }; }
namespace w30 { struct TlsB2 { u32 m_pad[2]; u32 m_limit; u32 m_cur; u32 m_pad10; u32 m_guard; };
struct Shrink005a27d0 { void Alloc(void* p, u32 bytes); }; }

// FUNCTION: SpinTires.exe 0x005a0510 _FUN_005a0510@4 size=3
extern "C" void __stdcall FUN_005a0510(void* a) {}

// FUNCTION: SpinTires.exe 0x005a0520 _FUN_005a0520 size=1
extern "C" void FUN_005a0520(void) {}

// FUNCTION: SpinTires.exe 0x005a05a0 _FUN_005a05a0 size=1
extern "C" void FUN_005a05a0(void) {}

// FUNCTION: SpinTires.exe 0x005a05b0 _FUN_005a05b0 size=1
extern "C" void FUN_005a05b0(void) {}

// FUNCTION: SpinTires.exe 0x005a05c0 _FUN_005a05c0@8 size=5
extern "C" int __stdcall FUN_005a05c0(int, int) { return 0; }

// FUNCTION: SpinTires.exe 0x005a05e0 _FUN_005a05e0@4 size=3
extern "C" void __stdcall FUN_005a05e0(void* a) {}

// FUNCTION: SpinTires.exe 0x005a05f0 _FUN_005a05f0@4 size=3
extern "C" void __stdcall FUN_005a05f0(void* a) {}

// FUNCTION: SpinTires.exe 0x005a0600 _FUN_005a0600@8 size=3
extern "C" void __stdcall FUN_005a0600(int a0, int a1) {}

// FUNCTION: SpinTires.exe 0x005a0650 @FUN_005a0650@4 size=5
// RELOC: 0x1 REL32 @FUN_005a2170@4
extern "C" void* __fastcall FUN_005a0650(void* self) { return FUN_005a2170(self); }

// FUNCTION: SpinTires.exe 0x005a06f0 _FUN_005a06f0@8 size=7
extern "C" int __stdcall FUN_005a06f0(int a, int b) { return b; }

// FUNCTION: SpinTires.exe 0x005a0720 ?method@RetSelf005a0720@w30@@QAEPAU12@H@Z size=14
// RELOC: 0x4 REL32 ?call@Callee005a2170@w30@@QAEXXZ
namespace w30 { struct RetSelf005a0720 { RetSelf005a0720* method(int arg); }; }
w30::RetSelf005a0720* w30::RetSelf005a0720::method(int arg) {
    ((w30::Callee005a2170*)this)->call();
    return this;
}

// FUNCTION: SpinTires.exe 0x005a0760 _FUN_005a0760 size=1
extern "C" void FUN_005a0760(void) {}

// FUNCTION: SpinTires.exe 0x005a0c80 @FUN_005a0c80@4 size=3
extern "C" void* __fastcall FUN_005a0c80(void* self) { return self; }

// FUNCTION: SpinTires.exe 0x005a0ca0 @FUN_005a0ca0@4 size=3
extern "C" void* __fastcall FUN_005a0ca0(void* self) { return self; }

// FUNCTION: SpinTires.exe 0x005a0cd0 _FUN_005a0cd0 size=1
extern "C" void FUN_005a0cd0(void) {}

// FUNCTION: SpinTires.exe 0x005a0d30 _FUN_005a0d30 size=1
extern "C" void FUN_005a0d30(void) {}

// FUNCTION: SpinTires.exe 0x005a0d90 ?Dispatch@Disp005a0d90@w30@@QAEXHH@Z size=19
namespace w30 { struct Disp005a0d90;
struct DispInner005a0d90 {
    void* m_pad[4];
    void (__thiscall* m_fn)(Disp005a0d90*, int, int);
};
struct Disp005a0d90 {
    DispInner005a0d90* m_p;
    void* m_pad[2];
    void Dispatch(int a, int b);
}; }
void w30::Disp005a0d90::Dispatch(int a, int b) {
    void (__thiscall* fn)(Disp005a0d90*, int, int) = m_p->m_fn;
    fn(this, a, b * 4);
}

// FUNCTION: SpinTires.exe 0x005a0e00 _FUN_005a0e00 size=34
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_005a0e00(u32 p) { w30::SetTls28(p); }

// FUNCTION: SpinTires.exe 0x005a0e70 _FUN_005a0e70 size=35
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_005a0e70(void* p) { w30::NotifyTls28(p); }

// FUNCTION: SpinTires.exe 0x005a0eb0 _FUN_005a0eb0 size=34
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_005a0eb0(u32 p) { w30::SetTls28(p); }

// FUNCTION: SpinTires.exe 0x005a0ee0 _FUN_005a0ee0 size=13
// RELOC: 0x1 DIR32 _g_EJ_TlsIndex
extern "C" unsigned long g_EJ_TlsIndex;
extern "C" void* __cdecl FUN_005a0ee0() { return TlsGetValue(g_EJ_TlsIndex); }

// FUNCTION: SpinTires.exe 0x005a0f10 _FUN_005a0f10 size=1
extern "C" void FUN_005a0f10(void) {}

// FUNCTION: SpinTires.exe 0x005a0f30 ?ConstructVt@VtCtor005a0f30@w30@@QAEPAX_N@Z size=50
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
// RELOC: 0xa DIR32 _g_exe_00bece58
namespace w30 { struct VtCtor005a0f30 {
    void* m_vt;
    void* ConstructVt(bool freeBlock);
}; }
void* w30::VtCtor005a0f30::ConstructVt(bool freeBlock) {
    bool doFree = (freeBlock & 1) != 0;
    m_vt = &w30::g_exe_00bece58;
    if (doFree) w30::FreeTlsFlag28(this);
    return this;
}

// FUNCTION: SpinTires.exe 0x005a0fb0 ?Push@PushA005a0fb0@w30@@QAEPAHPAXPAH@Z size=55
// RELOC: 0x19 REL32 _FUN_00597460
namespace w30 { struct PushA005a0fb0 {
    s32* m_data; int m_size; u32 m_cap;
    s32* Push(void* alloc, s32* item);
}; }
s32* w30::PushA005a0fb0::Push(void* alloc, s32* item) {
    if (m_size == (m_cap & 0x3fffffff))
        FUN_00597460(alloc, this, 4);
    s32* dst = &m_data[m_size];
    *dst = *item;
    m_size++;
    return dst;
}

// FUNCTION: SpinTires.exe 0x005a1010 ?ReleaseWithAlloc@BV005a1010@w30@@QAEXPAX@Z size=58
namespace w30 { struct BV005a1010 {
    void* m_data; u32 m_size; u32 m_cap;
    void ReleaseWithAlloc(void* alloc);
}; }
void w30::BV005a1010::ReleaseWithAlloc(void* alloc) {
    u32 cap = m_cap; m_size = 0;
    if ((cap & 0x80000000u) == 0) {
        DeallocVtbl28* vt = *(DeallocVtbl28**)alloc;
        vt->m_dealloc(alloc, m_data, (cap & 0x3fffffffu) * 4);
    }
    m_data = 0; m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x005a1050 _FUN_005a1050 size=35
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_005a1050(void* p) { w30::NotifyTls28(p); }

// FUNCTION: SpinTires.exe 0x005a1080 ?ConstructVt@VtCtor005a1080@w30@@QAEPAX_N@Z size=50
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
// RELOC: 0xa DIR32 _g_exe_00bece58
namespace w30 { struct VtCtor005a1080 {
    void* m_vt;
    void* ConstructVt(bool freeBlock);
}; }
void* w30::VtCtor005a1080::ConstructVt(bool freeBlock) {
    bool doFree = (freeBlock & 1) != 0;
    m_vt = &w30::g_exe_00bece58;
    if (doFree) w30::FreeTlsFlag28(this);
    return this;
}

// FUNCTION: SpinTires.exe 0x005a10c0 ?ConstructVt@VtCtor005a10c0@w30@@QAEPAX_N@Z size=50
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
// RELOC: 0xa DIR32 _g_exe_00bece58
namespace w30 { struct VtCtor005a10c0 {
    void* m_vt;
    void* ConstructVt(bool freeBlock);
}; }
void* w30::VtCtor005a10c0::ConstructVt(bool freeBlock) {
    bool doFree = (freeBlock & 1) != 0;
    m_vt = &w30::g_exe_00bece58;
    if (doFree) w30::FreeTlsFlag28(this);
    return this;
}

// FUNCTION: SpinTires.exe 0x005a1100 ?Push4@PushB005a1100@w30@@QAEPAHPAH@Z size=55
// RELOC: 0x19 REL32 _FUN_00597460
namespace w30 { struct PushB005a1100 {
    s32* m_data; int m_size; u32 m_cap;
    s32* Push4(s32* item);
}; }
s32* w30::PushB005a1100::Push4(s32* item) {
    if (m_size == (m_cap & 0x3fffffff))
        FUN_00597460((void*)0x00c9d034, this, 4);
    s32* dst = &m_data[m_size];
    *dst = *item;
    m_size++;
    return dst;
}

// FUNCTION: SpinTires.exe 0x005a1140 ?Push4@PushB005a1140@w30@@QAEPAHPAH@Z size=55
// RELOC: 0x19 REL32 _FUN_00597460
namespace w30 { struct PushB005a1140 {
    s32* m_data; int m_size; u32 m_cap;
    s32* Push4(s32* item);
}; }
s32* w30::PushB005a1140::Push4(s32* item) {
    if (m_size == (m_cap & 0x3fffffff))
        FUN_00597460(&w30::g_AN_Allocc9d02c, this, 4);
    s32* dst = &m_data[m_size];
    *dst = *item;
    m_size++;
    return dst;
}

// FUNCTION: SpinTires.exe 0x005a1180 @FUN_005a1180@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_005a1180(w30::GlobVec28* self) { w30::ReleaseGlob4(self); }

// FUNCTION: SpinTires.exe 0x005a11c0 @FUN_005a11c0@4 size=61
// RELOC: 0x13 DIR32 _g_W_c9d02c
// RELOC: 0x28 DIR32 _g_W_c9d02c
extern "C" void __fastcall FUN_005a11c0(w30::WCont* self) {
    self->m_count = 0;
    if (!(self->m_flags & 0x80000000)) {
        reinterpret_cast<w30::WAlloc2*>(&w30::g_W_c9d02c)->m4(self->m_data, (self->m_flags & 0x3fffffff) * 4);
    }
    self->m_data = 0; self->m_flags = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x005a1200 @FUN_005a1200@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_005a1200(w30::GlobVec28* self) { w30::ReleaseGlob4(self); }

// FUNCTION: SpinTires.exe 0x005a1240 @FUN_005a1240@4 size=61
// RELOC: 0x13 DIR32 _g_W_c9d02c
// RELOC: 0x28 DIR32 _g_W_c9d02c
extern "C" void __fastcall FUN_005a1240(w30::WCont* self) {
    self->m_count = 0;
    if (!(self->m_flags & 0x80000000)) {
        reinterpret_cast<w30::WAlloc2*>(&w30::g_W_c9d02c)->m4(self->m_data, (self->m_flags & 0x3fffffff) * 4);
    }
    self->m_data = 0; self->m_flags = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x005a12a0 @FUN_005a12a0@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_005a12a0(w30::GlobVec28* self) { w30::ReleaseGlob4(self); }

// FUNCTION: SpinTires.exe 0x005a12e0 _FUN_005a12e0 size=1
extern "C" void FUN_005a12e0(void) {}

// FUNCTION: SpinTires.exe 0x005a12f0 _FUN_005a12f0 size=1
extern "C" void FUN_005a12f0(void) {}

// FUNCTION: SpinTires.exe 0x005a1310 _FUN_005a1310 size=1
extern "C" void FUN_005a1310(void) {}

// FUNCTION: SpinTires.exe 0x005a1320 _FUN_005a1320 size=1
extern "C" void FUN_005a1320(void) {}

// FUNCTION: SpinTires.exe 0x005a1330 _FUN_005a1330 size=1
extern "C" void FUN_005a1330(void) {}

// FUNCTION: SpinTires.exe 0x005a1340 _FUN_005a1340 size=1
extern "C" void FUN_005a1340(void) {}

// FUNCTION: SpinTires.exe 0x005a19b0 ?Go@TailAdj_005a19b0@w30@@QAEXXZ size=8
namespace w30 { struct AdjCallee_005a19b0 { void Method(); };
struct TailAdj_005a19b0 { u8 m_pad[4]; void Go(); }; }
void w30::TailAdj_005a19b0::Go() { ((w30::AdjCallee_005a19b0*)((u8*)this + 4))->Method(); }

// FUNCTION: SpinTires.exe 0x005a19e0 _FUN_005a19e0 size=1
extern "C" void FUN_005a19e0(void) {}

// FUNCTION: SpinTires.exe 0x005a1a00 _FUN_005a1a00 size=35
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_005a1a00(void* p) { w30::NotifyTls28(p); }

// FUNCTION: SpinTires.exe 0x005a1a30 ?ConstructVt@VtCtor005a1a30@w30@@QAEPAX_N@Z size=50
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
// RELOC: 0xa DIR32 _g_exe_00bece58
namespace w30 { struct VtCtor005a1a30 {
    void* m_vt;
    void* ConstructVt(bool freeBlock);
}; }
void* w30::VtCtor005a1a30::ConstructVt(bool freeBlock) {
    bool doFree = (freeBlock & 1) != 0;
    m_vt = &w30::g_exe_00bece58;
    if (doFree) w30::FreeTlsFlag28(this);
    return this;
}

// FUNCTION: SpinTires.exe 0x005a1a70 @FUN_005a1a70@4 size=5
// RELOC: 0x1 REL32 @FUN_005a2170@4
extern "C" void* __fastcall FUN_005a1a70(void* self) { return FUN_005a2170(self); }

// FUNCTION: SpinTires.exe 0x005a1ad0 ?Construct@Ftor005a1ad0@w30@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_005a14d0@4
// RELOC: 0x10 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
namespace w30 { struct Ftor005a1ad0 { void* Construct(bool freeBlock); }; }
void* w30::Ftor005a1ad0::Construct(bool freeBlock) {
    FUN_005a14d0(this);
    if (freeBlock & 1) w30::FreeTlsFlag28(this);
    return this;
}

// FUNCTION: SpinTires.exe 0x005a1cc0 @FUN_005a1cc0@4 size=3
extern "C" void* __fastcall FUN_005a1cc0(void* self) { return self; }

// FUNCTION: SpinTires.exe 0x005a1cd0 @FUN_005a1cd0@4 size=3
extern "C" void* __fastcall FUN_005a1cd0(void* self) { return *(void**)self; }

// FUNCTION: SpinTires.exe 0x005a1ce0 ?initA@TlsSlot_005a1ce0@w30@@QAEPAU12@XZ size=15
// RELOC: 0x5 DIR32 __imp__TlsAlloc@0
namespace w30 { struct TlsSlot_005a1ce0 { unsigned long m_index; TlsSlot_005a1ce0* initA(); }; }
w30::TlsSlot_005a1ce0* w30::TlsSlot_005a1ce0::initA() { m_index = TlsAlloc(); return this; }

// FUNCTION: SpinTires.exe 0x005a1cf0 ?freeA@TlsSlot_005a1cf0@w30@@QAEXXZ size=10
// RELOC: 0x5 DIR32 __imp__TlsFree@4
namespace w30 { struct TlsSlot_005a1cf0 { unsigned long m_index; void freeA(); }; }
void w30::TlsSlot_005a1cf0::freeA() { TlsFree(m_index); }

// FUNCTION: SpinTires.exe 0x005a1d00 ?setA@TlsSlot_005a1d00@w30@@QAEXPAX@Z size=17
// RELOC: 0xa DIR32 __imp__TlsSetValue@8
namespace w30 { struct TlsSlot_005a1d00 { unsigned long m_index; void setA(void* value); }; }
void w30::TlsSlot_005a1d00::setA(void* value) { TlsSetValue(m_index, value); }

// FUNCTION: SpinTires.exe 0x005a1da0 @FUN_005a1da0@4 size=3
extern "C" void* __fastcall FUN_005a1da0(void* self) { return self; }

// FUNCTION: SpinTires.exe 0x005a1f20 @FUN_005a1f20@4 size=5
// RELOC: 0x1 REL32 @FUN_005b6a30@4
extern "C" void* __fastcall FUN_005a1f20(void* self) { return FUN_005b6a30(self); }

// FUNCTION: SpinTires.exe 0x005a1f30 ?GetS6_8fa590@LeafHead_005a1f30@w30@@QAEHXZ size=5
namespace w30 { struct LeafHead_005a1f30 { u8 m_pad[6]; s16 m_6; s32 GetS6_8fa590(); }; }
s32 w30::LeafHead_005a1f30::GetS6_8fa590() { return m_6; }

// FUNCTION: SpinTires.exe 0x005a20f0 _FUN_005a20f0 size=35
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_005a20f0(void* p) { w30::NotifyTls28(p); }

// FUNCTION: SpinTires.exe 0x005a2120 ?Construct@Ftor005a2120@w30@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_005b6a30@4
// RELOC: 0x10 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
namespace w30 { struct Ftor005a2120 { void* Construct(bool freeBlock); }; }
void* w30::Ftor005a2120::Construct(bool freeBlock) {
    FUN_005b6a30(this);
    if (freeBlock & 1) w30::FreeTlsFlag28(this);
    return this;
}

// FUNCTION: SpinTires.exe 0x005a2160 _FUN_005a2160 size=1
extern "C" void FUN_005a2160(void) {}

// FUNCTION: SpinTires.exe 0x005a22a0 _FUN_005a22a0 size=1
extern "C" void FUN_005a22a0(void) {}

// FUNCTION: SpinTires.exe 0x005a2930 _FUN_005a2930 size=1
extern "C" void FUN_005a2930(void) {}

// FUNCTION: SpinTires.exe 0x005a2990 _FUN_005a2990 size=1
extern "C" void FUN_005a2990(void) {}

// FUNCTION: SpinTires.exe 0x005a2a40 ?Reserve_005a2a40@Grow12_005a2a40@w30@@QAEPAHPAHH@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
namespace w30 { struct Grow12_005a2a40 {
    u8 m_pad[8]; u32 m_cap;
    s32* Reserve_005a2a40(s32* dst, int n);
}; }
s32* w30::Grow12_005a2a40::Reserve_005a2a40(s32* dst, int n) {
    u32 cap = m_cap & 0x3fffffff;
    if ((int)cap < n) {
        u32 newCap = cap + cap;
        if (n >= (int)newCap) newCap = n;
        return (s32*)FUN_005973d0(dst, this, newCap, 12);
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x005a2a80 ?Go@TailSlot1_005a2a80@w30@@QAEXPAXI@Z size=22
namespace w30 { struct TailSlot1_005a2a80 {
    void* m_vt;
    void Go(void* p, u32 count);
}; }
void w30::TailSlot1_005a2a80::Go(void* p, u32 count) {
    void (__thiscall* dealloc)(void*, void*, u32) = *(void (__thiscall**)(void*, void*, u32))((char*)m_vt + 0x10);
    dealloc(this, p, count * 12);
}

// FUNCTION: SpinTires.exe 0x005a2aa0 _FUN_005a2aa0 size=1
extern "C" void FUN_005a2aa0(void) {}

// FUNCTION: SpinTires.exe 0x005a2ac0 ?Dispatch@Disp005a2ac0@w30@@QAEXHH@Z size=19
namespace w30 { struct Disp005a2ac0;
struct DispInner005a2ac0 {
    void* m_pad[4];
    void (__thiscall* m_fn)(Disp005a2ac0*, int, int);
};
struct Disp005a2ac0 {
    DispInner005a2ac0* m_p;
    void* m_pad[2];
    void Dispatch(int a, int b);
}; }
void w30::Disp005a2ac0::Dispatch(int a, int b) {
    void (__thiscall* fn)(Disp005a2ac0*, int, int) = m_p->m_fn;
    fn(this, a, b * 4);
}

// FUNCTION: SpinTires.exe 0x005a2ae0 _FUN_005a2ae0 size=1
extern "C" void FUN_005a2ae0(void) {}

// FUNCTION: SpinTires.exe 0x005a2b50 _FUN_005a2b50 size=1
extern "C" void FUN_005a2b50(void) {}

// FUNCTION: SpinTires.exe 0x005a2b60 _FUN_005a2b60@4 size=3
extern "C" void __stdcall FUN_005a2b60(void* a) {}

// FUNCTION: SpinTires.exe 0x005a2b70 _FUN_005a2b70@8 size=7
extern "C" int __stdcall FUN_005a2b70(int a, int b) { return b; }

// FUNCTION: SpinTires.exe 0x005a2b80 ?method@RetSelf005a2b80@w30@@QAEPAU12@H@Z size=14
// RELOC: 0x4 REL32 ?call@Callee005a2170@w30@@QAEXXZ
namespace w30 { struct RetSelf005a2b80 { RetSelf005a2b80* method(int arg); }; }
w30::RetSelf005a2b80* w30::RetSelf005a2b80::method(int arg) {
    ((w30::Callee005a2170*)this)->call();
    return this;
}

// FUNCTION: SpinTires.exe 0x005a2b90 _FUN_005a2b90 size=1
extern "C" void FUN_005a2b90(void) {}

// FUNCTION: SpinTires.exe 0x005a2bc0 ?Push@PushA005a2bc0@w30@@QAEPAHPAXPAH@Z size=55
// RELOC: 0x19 REL32 _FUN_00597460
namespace w30 { struct PushA005a2bc0 {
    s32* m_data; int m_size; u32 m_cap;
    s32* Push(void* alloc, s32* item);
}; }
s32* w30::PushA005a2bc0::Push(void* alloc, s32* item) {
    if (m_size == (m_cap & 0x3fffffff))
        FUN_00597460(alloc, this, 4);
    s32* dst = &m_data[m_size];
    *dst = *item;
    m_size++;
    return dst;
}

// FUNCTION: SpinTires.exe 0x005a2c10 _FUN_005a2c10 size=1
extern "C" void FUN_005a2c10(void) {}

// FUNCTION: SpinTires.exe 0x005a2c40 ?Release@BufRelA_005a2c40@w30@@QAEXPAUAlloc_005a2c40@2@@Z size=61
namespace w30 { struct Alloc_005a2c40 {
    virtual void m0(); virtual void m1(); virtual void m2();
    virtual void m3(); virtual void Free(void* p, u32 bytes);
};
struct BufRelA_005a2c40 { void* m_ptr; int m_count; u32 m_size;
    void Release(Alloc_005a2c40* a); }; }
void w30::BufRelA_005a2c40::Release(Alloc_005a2c40* a) {
    m_count = 0;
    if (!(m_size & 0x80000000u)) a->Free(m_ptr, (m_size & 0x3fffffffu) * 12);
    m_ptr = 0; m_size = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x005a2d40 ?ReleaseWithAlloc@BV005a2d40@w30@@QAEXPAX@Z size=58
namespace w30 { struct BV005a2d40 {
    void* m_data; u32 m_size; u32 m_cap;
    void ReleaseWithAlloc(void* alloc);
}; }
void w30::BV005a2d40::ReleaseWithAlloc(void* alloc) {
    u32 cap = m_cap; m_size = 0;
    if ((cap & 0x80000000u) == 0) {
        DeallocVtbl28* vt = *(DeallocVtbl28**)alloc;
        vt->m_dealloc(alloc, m_data, (cap & 0x3fffffffu) * 4);
    }
    m_data = 0; m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x005a2df0 @FUN_005a2df0@4 size=5
// RELOC: 0x1 REL32 @FUN_005b8100@4
extern "C" void* __fastcall FUN_005a2df0(void* self) { return FUN_005b8100(self); }

// FUNCTION: SpinTires.exe 0x005a2f50 @FUN_005a2f50@4 size=24
// RELOC: 0xf REL32 _Handle_005b80c0@4
extern "C" void __stdcall Handle_005b80c0(u32 v);
extern "C" u32 __fastcall FUN_005a2f50(u32 x) {
    union { u32 v; u8 b; } u;
    u.b = 0;
    Handle_005b80c0(u.v);
    return x;
}

// FUNCTION: SpinTires.exe 0x005a2f70 @FUN_005a2f70@4 size=5
// RELOC: 0x1 REL32 @FUN_005b7d30@4
extern "C" void* __fastcall FUN_005a2f70(void* self) { return FUN_005b7d30(self); }

// FUNCTION: SpinTires.exe 0x005a2f80 @FUN_005a2f80@4 size=5
// RELOC: 0x1 REL32 @FUN_005b8460@4
extern "C" void* __fastcall FUN_005a2f80(void* self) { return FUN_005b8460(self); }

// FUNCTION: SpinTires.exe 0x005a2fa0 _FUN_005a2fa0 size=1
extern "C" void FUN_005a2fa0(void) {}

// FUNCTION: SpinTires.exe 0x005a2fe0 ?method@RetSelf005a2fe0@w30@@QAEPAU12@H@Z size=14
// RELOC: 0x4 REL32 ?call@Callee005b6190@w30@@QAEXXZ
namespace w30 { struct RetSelf005a2fe0 { RetSelf005a2fe0* method(int arg); }; }
w30::RetSelf005a2fe0* w30::RetSelf005a2fe0::method(int arg) {
    ((w30::Callee005b6190*)this)->call();
    return this;
}

// FUNCTION: SpinTires.exe 0x005a3190 _FUN_005a3190@4 size=3
extern "C" void __stdcall FUN_005a3190(void* a) {}

// FUNCTION: SpinTires.exe 0x005a31a0 _FUN_005a31a0 size=1
extern "C" void FUN_005a31a0(void) {}

// FUNCTION: SpinTires.exe 0x005a3200 _FUN_005a3200 size=1
extern "C" void FUN_005a3200(void) {}

// FUNCTION: SpinTires.exe 0x005a3210 _FUN_005a3210 size=1
extern "C" void FUN_005a3210(void) {}

// FUNCTION: SpinTires.exe 0x005a3430 _FUN_005a3430 size=1
extern "C" void FUN_005a3430(void) {}

// FUNCTION: SpinTires.exe 0x005a3440 @FUN_005a3440@4 size=3
extern "C" void* __fastcall FUN_005a3440(void* self) { return *(void**)self; }

// FUNCTION: SpinTires.exe 0x005a3480 @FUN_005a3480@4 size=3
extern "C" void* __fastcall FUN_005a3480(void* self) { return *(void**)self; }

// FUNCTION: SpinTires.exe 0x005a3490 ?tlsCall005a3490@w30@@YAXH@Z size=28
// RELOC: 0x1 DIR32 g_EM_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
namespace w30 { void __cdecl tlsCall005a3490(int arg); }
void __cdecl w30::tlsCall005a3490(int arg) {
    TlsDispatch* obj = (TlsDispatch*)TlsGetValue(g_EM_TlsIndex);
    obj->m_dispatch->slot1(arg);
}

// FUNCTION: SpinTires.exe 0x005a34b0 ?tlsCall_005a34b0@w30@@YAXPAX@Z size=36
// RELOC: 0xa DIR32 g_EM_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
namespace w30 { void __cdecl tlsCall_005a34b0(void* p); }
void __cdecl w30::tlsCall_005a34b0(void* p) {
    if (p != 0) {
        w30::TlsDispatch2* obj = (w30::TlsDispatch2*)TlsGetValue(g_EM_TlsIndex);
        obj->m_dispatch->slot2(p, 0x18);
    }
}

// FUNCTION: SpinTires.exe 0x005a3520 @FUN_005a3520@4 size=57
// RELOC: 0x13 DIR32 _g_AM_00C9D02C
// RELOC: 0x24 DIR32 _g_AM_00C9D02C
extern "C" void __fastcall FUN_005a3520(w30::WCont* self) {
    self->m_count = 0;
    if (!(self->m_flags & 0x80000000)) {
        reinterpret_cast<w30::WAlloc2*>(&w30::g_AM_00C9D02C)->m4(self->m_data, (self->m_flags & 0x3fffffff) * 1);
    }
    self->m_data = 0; self->m_flags = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x005a3560 @FUN_005a3560@4 size=57
// RELOC: 0x13 DIR32 _g_AM_00C9D02C
// RELOC: 0x24 DIR32 _g_AM_00C9D02C
extern "C" void __fastcall FUN_005a3560(w30::WCont* self) {
    self->m_count = 0;
    if (!(self->m_flags & 0x80000000)) {
        reinterpret_cast<w30::WAlloc2*>(&w30::g_AM_00C9D02C)->m4(self->m_data, (self->m_flags & 0x3fffffff) * 1);
    }
    self->m_data = 0; self->m_flags = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x005a35a0 @FUN_005a35a0@4 size=57
// RELOC: 0x13 DIR32 _g_AM_00C9D02C
// RELOC: 0x24 DIR32 _g_AM_00C9D02C
extern "C" void __fastcall FUN_005a35a0(w30::WCont* self) {
    self->m_count = 0;
    if (!(self->m_flags & 0x80000000)) {
        reinterpret_cast<w30::WAlloc2*>(&w30::g_AM_00C9D02C)->m4(self->m_data, (self->m_flags & 0x3fffffff) * 1);
    }
    self->m_data = 0; self->m_flags = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x005a35e0 @FUN_005a35e0@4 size=57
// RELOC: 0x13 DIR32 _g_AM_00C9D02C
// RELOC: 0x24 DIR32 _g_AM_00C9D02C
extern "C" void __fastcall FUN_005a35e0(w30::WCont* self) {
    self->m_count = 0;
    if (!(self->m_flags & 0x80000000)) {
        reinterpret_cast<w30::WAlloc2*>(&w30::g_AM_00C9D02C)->m4(self->m_data, (self->m_flags & 0x3fffffff) * 1);
    }
    self->m_data = 0; self->m_flags = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x005a3cd0 ?Push@PushA005a3cd0@w30@@QAEPAHPAXPAH@Z size=55
// RELOC: 0x19 REL32 _FUN_00597460
namespace w30 { struct PushA005a3cd0 {
    s32* m_data; int m_size; u32 m_cap;
    s32* Push(void* alloc, s32* item);
}; }
s32* w30::PushA005a3cd0::Push(void* alloc, s32* item) {
    if (m_size == (m_cap & 0x3fffffff))
        FUN_00597460(alloc, this, 4);
    s32* dst = &m_data[m_size];
    *dst = *item;
    m_size++;
    return dst;
}

// FUNCTION: SpinTires.exe 0x005a3d10 ?Push4@PushB005a3d10@w30@@QAEPAHPAH@Z size=55
// RELOC: 0x19 REL32 _FUN_00597460
namespace w30 { struct PushB005a3d10 {
    s32* m_data; int m_size; u32 m_cap;
    s32* Push4(s32* item);
}; }
s32* w30::PushB005a3d10::Push4(s32* item) {
    if (m_size == (m_cap & 0x3fffffff))
        FUN_00597460((void*)0x00c9d034, this, 4);
    s32* dst = &m_data[m_size];
    *dst = *item;
    m_size++;
    return dst;
}

// FUNCTION: SpinTires.exe 0x005a3ea0 ?setTranspose@HkTransform_005a3ea0@w30@@QAEXABU12@@Z size=70
namespace w30 { struct HkVec4 { float x, y, z, w; };
struct HkTransform_005a3ea0 { HkVec4 m_col0, m_col1, m_col2;
    void setTranspose(const HkTransform_005a3ea0& t); }; }
void w30::HkTransform_005a3ea0::setTranspose(const HkTransform_005a3ea0& t) {
    m_col0.x = t.m_col0.x; m_col1.y = t.m_col1.y; m_col2.z = t.m_col2.z;
    m_col0.w = 0.0f; m_col1.w = 0.0f; m_col2.w = 0.0f;
    m_col0.y = t.m_col1.x; m_col1.x = t.m_col0.y;
    m_col0.z = t.m_col2.x; m_col2.x = t.m_col0.z;
    m_col1.z = t.m_col2.y; m_col2.y = t.m_col1.z;
}

// FUNCTION: SpinTires.exe 0x005a3fd0 ?Sub@Vec12F_005a3fd0@w30@@QAEXPBU12@@Z size=112
namespace w30 { struct Vec12F_005a3fd0 { float m_f[12];
    void Sub(const Vec12F_005a3fd0* p); }; }
void w30::Vec12F_005a3fd0::Sub(const Vec12F_005a3fd0* p) {
    for (int i = 0; i < 4; ++i) m_f[i] -= p->m_f[i];
    for (int i = 4; i < 8; ++i) m_f[i] -= p->m_f[i];
    for (int i = 8; i < 12; ++i) m_f[i] -= p->m_f[i];
}

// FUNCTION: SpinTires.exe 0x005a5100 ?call_005a5100@w30@@YAXPAUTailObj005a4b80@1@@Z size=9
// RELOC: 0x5 REL32 ?g_005a4b80@TailObj005a4b80@w30@@QAEXXZ
namespace w30 { void call_005a5100(TailObj005a4b80* p); }
void w30::call_005a5100(TailObj005a4b80* p) { p->g_005a4b80(); }

// FUNCTION: SpinTires.exe 0x005a7bb0 @FUN_005a7bb0@4 size=3
extern "C" void* __fastcall FUN_005a7bb0(void* self) { return self; }

// FUNCTION: SpinTires.exe 0x005a7ce0 _FUN_005a7ce0 size=6
// RELOC: 0x1 DIR32 _g_exe_d_00BED100
extern "C" char g_exe_d_00BED100;
extern "C" void* FUN_005a7ce0(void) { return &g_exe_d_00BED100; }

// FUNCTION: SpinTires.exe 0x005a81f0 _FUN_005a81f0 size=1
extern "C" void FUN_005a81f0(void) {}

// FUNCTION: SpinTires.exe 0x005a8240 @FUN_005a8240@4 size=3
extern "C" void* __fastcall FUN_005a8240(void* self) { return self; }

// FUNCTION: SpinTires.exe 0x005a8c00 ?method@RetSelf005a8c00@w30@@QAEPAU12@H@Z size=14
// RELOC: 0x4 REL32 ?call@Callee005a8820@w30@@QAEXXZ
namespace w30 { struct RetSelf005a8c00 { RetSelf005a8c00* method(int arg); }; }
w30::RetSelf005a8c00* w30::RetSelf005a8c00::method(int arg) {
    ((w30::Callee005a8820*)this)->call();
    return this;
}

// FUNCTION: SpinTires.exe 0x005a8c50 _FUN_005a8c50 size=1
extern "C" void FUN_005a8c50(void) {}

// FUNCTION: SpinTires.exe 0x005a8c60 @FUN_005a8c60@4 size=5
// RELOC: 0x1 REL32 @FUN_005bc760@4
extern "C" void* __fastcall FUN_005a8c60(void* self) { return FUN_005bc760(self); }

// FUNCTION: SpinTires.exe 0x005a8e30 _FUN_005a8e30 size=1
extern "C" void FUN_005a8e30(void) {}

// FUNCTION: SpinTires.exe 0x005a8e40 ?ClearBoth@ZeroPair_005a8e40@w30@@QAEPAU12@XZ size=19
// RELOC: 0x7 REL32 @FUN_005bc760@4
// RELOC: 0xf REL32 @FUN_005a2170@4
extern "C" void* __fastcall FUN_005bc760(void* self);
extern "C" void* __fastcall FUN_005a2170(void* self);
namespace w30 { struct ZeroPair_005a8e40 { void* m_first; void* m_second;
    ZeroPair_005a8e40* ClearBoth(); }; }
w30::ZeroPair_005a8e40* w30::ZeroPair_005a8e40::ClearBoth() {
    FUN_005bc760(&m_second);
    return (ZeroPair_005a8e40*)FUN_005a2170(this);
}

// FUNCTION: SpinTires.exe 0x005a9dd0 ?method@RetSelf005a9dd0@w30@@QAEPAU12@H@Z size=14
// RELOC: 0x4 REL32 ?call@Callee005bc760@w30@@QAEXXZ
namespace w30 { struct RetSelf005a9dd0 { RetSelf005a9dd0* method(int arg); }; }
w30::RetSelf005a9dd0* w30::RetSelf005a9dd0::method(int arg) {
    ((w30::Callee005bc760*)this)->call();
    return this;
}

// FUNCTION: SpinTires.exe 0x005a9e30 _FUN_005a9e30 size=1
extern "C" void FUN_005a9e30(void) {}

// FUNCTION: SpinTires.exe 0x005a9e80 _FUN_005a9e80 size=1
extern "C" void FUN_005a9e80(void) {}

// FUNCTION: SpinTires.exe 0x005a9ea0 @FUN_005a9ea0@4 size=3
extern "C" void* __fastcall FUN_005a9ea0(void* self) { return *(void**)self; }

// FUNCTION: SpinTires.exe 0x005a9ef0 ?Dispatch@Disp005a9ef0@w30@@QAEXHH@Z size=19
namespace w30 { struct Disp005a9ef0;
struct DispInner005a9ef0 {
    void* m_pad[4];
    void (__thiscall* m_fn)(Disp005a9ef0*, int, int);
};
struct Disp005a9ef0 {
    DispInner005a9ef0* m_p;
    void* m_pad[2];
    void Dispatch(int a, int b);
}; }
void w30::Disp005a9ef0::Dispatch(int a, int b) {
    void (__thiscall* fn)(Disp005a9ef0*, int, int) = m_p->m_fn;
    fn(this, a, b * 4);
}

// FUNCTION: SpinTires.exe 0x005a9f10 _FUN_005a9f10 size=1
extern "C" void FUN_005a9f10(void) {}

// FUNCTION: SpinTires.exe 0x005a9fd0 _FUN_005a9fd0 size=1
extern "C" void FUN_005a9fd0(void) {}

// FUNCTION: SpinTires.exe 0x005a9fe0 ?Method@Adj_005a9fe0@w30@@W3AEXXZ size=8
// RELOC: 0x4 REL32 ?Method@Adj_005a9fe0@w30@@UAEXXZ
extern "C" void __fastcall FUN_02a388ea(void* self);
namespace w30 { struct Adj_005a9fe0 : AdjBaseA_4, AdjBaseB_4 {
    void Method();
};
void Adj_005a9fe0::Method() { FUN_02a388ea(this); }
Adj_005a9fe0 g_adj_005a9fe0; }

// FUNCTION: SpinTires.exe 0x005a9ff0 @FUN_005a9ff0@4 size=3
extern "C" void* __fastcall FUN_005a9ff0(void* self) { return *(void**)self; }

// FUNCTION: SpinTires.exe 0x005aa040 ?Push@PushA005aa040@w30@@QAEPAHPAXPAH@Z size=55
// RELOC: 0x19 REL32 _FUN_00597460
namespace w30 { struct PushA005aa040 {
    s32* m_data; int m_size; u32 m_cap;
    s32* Push(void* alloc, s32* item);
}; }
s32* w30::PushA005aa040::Push(void* alloc, s32* item) {
    if (m_size == (m_cap & 0x3fffffff))
        FUN_00597460(alloc, this, 4);
    s32* dst = &m_data[m_size];
    *dst = *item;
    m_size++;
    return dst;
}

// FUNCTION: SpinTires.exe 0x005aa120 ?Push4@PushB005aa120@w30@@QAEPAHPAH@Z size=55
// RELOC: 0x19 REL32 _FUN_00597460
namespace w30 { struct PushB005aa120 {
    s32* m_data; int m_size; u32 m_cap;
    s32* Push4(s32* item);
}; }
s32* w30::PushB005aa120::Push4(s32* item) {
    if (m_size == (m_cap & 0x3fffffff))
        FUN_00597460((void*)0x00c9d034, this, 4);
    s32* dst = &m_data[m_size];
    *dst = *item;
    m_size++;
    return dst;
}

// FUNCTION: SpinTires.exe 0x005aa160 ?ReleaseWithAlloc@BV005aa160@w30@@QAEXPAX@Z size=58
namespace w30 { struct BV005aa160 {
    void* m_data; u32 m_size; u32 m_cap;
    void ReleaseWithAlloc(void* alloc);
}; }
void w30::BV005aa160::ReleaseWithAlloc(void* alloc) {
    u32 cap = m_cap; m_size = 0;
    if ((cap & 0x80000000u) == 0) {
        DeallocVtbl28* vt = *(DeallocVtbl28**)alloc;
        vt->m_dealloc(alloc, m_data, (cap & 0x3fffffffu) * 4);
    }
    m_data = 0; m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x005aa230 ?method@RetSelf005aa230@w30@@QAEPAU12@H@Z size=14
// RELOC: 0x4 REL32 ?call@Callee005a98d0@w30@@QAEXXZ
namespace w30 { struct RetSelf005aa230 { RetSelf005aa230* method(int arg); }; }
w30::RetSelf005aa230* w30::RetSelf005aa230::method(int arg) {
    ((w30::Callee005a98d0*)this)->call();
    return this;
}

// FUNCTION: SpinTires.exe 0x005aa320 @FUN_005aa320@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_005aa320(w30::GlobVec28* self) { w30::ReleaseGlob4(self); }

// FUNCTION: SpinTires.exe 0x005aa370 @FUN_005aa370@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_005aa370(w30::GlobVec28* self) { w30::ReleaseGlob4(self); }

// FUNCTION: SpinTires.exe 0x005aa460 @FUN_005aa460@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_005aa460(w30::GlobVec28* self) { w30::ReleaseGlob4(self); }

// FUNCTION: SpinTires.exe 0x005aa850 _FUN_005aa850 size=12
extern "C" int FUN_005aa850(int n) { return 1 << n; }

// FUNCTION: SpinTires.exe 0x005aa880 @FUN_005aa880@4 size=5
// RELOC: 0x1 REL32 @FUN_005a2170@4
extern "C" void* __fastcall FUN_005aa880(void* self) { return FUN_005a2170(self); }

// FUNCTION: SpinTires.exe 0x005ab160 _FUN_005ab160@4 size=3
extern "C" void __stdcall FUN_005ab160(void* a) {}

// FUNCTION: SpinTires.exe 0x005ab940 _FUN_005ab940 size=1
extern "C" void FUN_005ab940(void) {}

// FUNCTION: SpinTires.exe 0x005ab950 ?Method@Adj_005ab950@w30@@W3AEXXZ size=8
// RELOC: 0x4 REL32 ?Method@Adj_005ab950@w30@@UAEXXZ
extern "C" void __fastcall FUN_00b3a25a(void* self);
namespace w30 { struct Adj_005ab950 : AdjBaseA_4, AdjBaseB_4 {
    void Method();
};
void Adj_005ab950::Method() { FUN_00b3a25a(this); }
Adj_005ab950 g_adj_005ab950; }

// FUNCTION: SpinTires.exe 0x005ab960 _FUN_005ab960 size=1
extern "C" void FUN_005ab960(void) {}

// FUNCTION: SpinTires.exe 0x005ab980 _FUN_005ab980@8 size=3
extern "C" void __stdcall FUN_005ab980(int a0, int a1) {}

// FUNCTION: SpinTires.exe 0x005ab990 _FUN_005ab990@8 size=7
extern "C" int __stdcall FUN_005ab990(int a, int b) { return b; }

// FUNCTION: SpinTires.exe 0x005ab9a0 ?method@RetSelf005ab9a0@w30@@QAEPAU12@H@Z size=14
// RELOC: 0x4 REL32 ?call@Callee005a2170@w30@@QAEXXZ
namespace w30 { struct RetSelf005ab9a0 { RetSelf005ab9a0* method(int arg); }; }
w30::RetSelf005ab9a0* w30::RetSelf005ab9a0::method(int arg) {
    ((w30::Callee005a2170*)this)->call();
    return this;
}

// FUNCTION: SpinTires.exe 0x005ab9b0 ?method@RetSelf005ab9b0@w30@@QAEPAU12@H@Z size=14
// RELOC: 0x4 REL32 ?call@Callee005aa940@w30@@QAEXXZ
namespace w30 { struct RetSelf005ab9b0 { RetSelf005ab9b0* method(int arg); }; }
w30::RetSelf005ab9b0* w30::RetSelf005ab9b0::method(int arg) {
    ((w30::Callee005aa940*)this)->call();
    return this;
}

// FUNCTION: SpinTires.exe 0x005ab9c0 ?Push4@PushB005ab9c0@w30@@QAEPAHPAH@Z size=55
// RELOC: 0x19 REL32 _FUN_00597460
namespace w30 { struct PushB005ab9c0 {
    s32* m_data; int m_size; u32 m_cap;
    s32* Push4(s32* item);
}; }
s32* w30::PushB005ab9c0::Push4(s32* item) {
    if (m_size == (m_cap & 0x3fffffff))
        FUN_00597460((void*)0x00c9d034, this, 4);
    s32* dst = &m_data[m_size];
    *dst = *item;
    m_size++;
    return dst;
}

// FUNCTION: SpinTires.exe 0x005aba60 ?call_005aba60@w30@@YAXPAUTailObj005aba30@1@@Z size=9
// RELOC: 0x5 REL32 ?g_005aba30@TailObj005aba30@w30@@QAEXXZ
namespace w30 { void call_005aba60(TailObj005aba30* p); }
void w30::call_005aba60(TailObj005aba30* p) { p->g_005aba30(); }

// FUNCTION: SpinTires.exe 0x005aba70 _FUN_005aba70 size=15
// RELOC: 0xa REL32 ?Method@Call_005aba40@w30@@QAEXH@Z
extern "C" void __cdecl FUN_005aba70(void* self, int x) {
    ((w30::Call_005aba40*)self)->Method(x);
}

// FUNCTION: SpinTires.exe 0x005abcb0 ?Fwd@S_AdjP10_005abcb0@w30@@QAEXXZ size=8
// RELOC: 0x4 REL32 ?F@Target_0044e790@w30@@QAEXXZ
namespace w30 { struct Target_0044e790 { void F(); };
struct S_AdjP10_005abcb0 { u8 m_pad[0x10]; void Fwd(); }; }
void w30::S_AdjP10_005abcb0::Fwd() { ((Target_0044e790*)((char*)this + 0x10))->F(); }

// FUNCTION: SpinTires.exe 0x005abe70 _FUN_005abe70 size=33
extern "C" void __cdecl FUN_005abe70(int* dst, int n, const int* src) {
    for (int i = 0; i < n; ++i) dst[i] = *src;
}

// FUNCTION: SpinTires.exe 0x005abea0 ?Push@PushA005abea0@w30@@QAEPAHPAXPAH@Z size=55
// RELOC: 0x19 REL32 _FUN_00597460
namespace w30 { struct PushA005abea0 {
    s32* m_data; int m_size; u32 m_cap;
    s32* Push(void* alloc, s32* item);
}; }
s32* w30::PushA005abea0::Push(void* alloc, s32* item) {
    if (m_size == (m_cap & 0x3fffffff))
        FUN_00597460(alloc, this, 4);
    s32* dst = &m_data[m_size];
    *dst = *item;
    m_size++;
    return dst;
}

// FUNCTION: SpinTires.exe 0x005abee0 @FUN_005abee0@4 size=3
extern "C" void* __fastcall FUN_005abee0(void* self) { return *(void**)self; }

// FUNCTION: SpinTires.exe 0x005abef0 @FUN_005abef0@4 size=3
extern "C" void* __fastcall FUN_005abef0(void* self) { return *(void**)self; }

// FUNCTION: SpinTires.exe 0x005abf50 @FUN_005abf50@4 size=3
extern "C" void* __fastcall FUN_005abf50(void* self) { return *(void**)self; }

// FUNCTION: SpinTires.exe 0x005ac170 _FUN_005ac170 size=5
// RELOC: 0x1 REL32 _FUN_005ac130
extern "C" void __cdecl FUN_005ac130(void);
extern "C" void __cdecl FUN_005ac170(void) { FUN_005ac130(); }

// FUNCTION: SpinTires.exe 0x005ac9c0 ?get@ByteCell_005ac9c0@w30@@QBEHXZ size=4
namespace w30 { struct ByteCell_005ac9c0 { u8 m_value; int get() const; }; }
int w30::ByteCell_005ac9c0::get() const { return m_value; }

// FUNCTION: SpinTires.exe 0x005aca00 ?Get_33f0@Byte0C_005aca00@w30@@QAEIXZ size=5
namespace w30 { struct Byte0C_005aca00 { u8 m_pad[0xc]; u8 m0c; u32 Get_33f0(); }; }
u32 w30::Byte0C_005aca00::Get_33f0() { return m0c; }

// FUNCTION: SpinTires.exe 0x005aca40 _FUN_005aca40 size=1
extern "C" void FUN_005aca40(void) {}

// FUNCTION: SpinTires.exe 0x005acc10 _FUN_005acc10 size=35
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_005acc10(void* p) { w30::NotifyTls28(p); }

// FUNCTION: SpinTires.exe 0x005acc40 ?ConstructVt@VtCtor005acc40@w30@@QAEPAX_N@Z size=50
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
// RELOC: 0xa DIR32 _g_exe_00bece58
namespace w30 { struct VtCtor005acc40 {
    void* m_vt;
    void* ConstructVt(bool freeBlock);
}; }
void* w30::VtCtor005acc40::ConstructVt(bool freeBlock) {
    bool doFree = (freeBlock & 1) != 0;
    m_vt = &w30::g_exe_00bece58;
    if (doFree) w30::FreeTlsFlag28(this);
    return this;
}

// FUNCTION: SpinTires.exe 0x005acca0 _FUN_005acca0 size=35
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_005acca0(void* p) { w30::NotifyTls28(p); }

// FUNCTION: SpinTires.exe 0x005accd0 ?ConstructVt@VtCtor005accd0@w30@@QAEPAX_N@Z size=50
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
// RELOC: 0xa DIR32 _g_exe_00bece58
namespace w30 { struct VtCtor005accd0 {
    void* m_vt;
    void* ConstructVt(bool freeBlock);
}; }
void* w30::VtCtor005accd0::ConstructVt(bool freeBlock) {
    bool doFree = (freeBlock & 1) != 0;
    m_vt = &w30::g_exe_00bece58;
    if (doFree) w30::FreeTlsFlag28(this);
    return this;
}

// FUNCTION: SpinTires.exe 0x005acd10 ?ConstructVt@VtCtor005acd10@w30@@QAEPAX_N@Z size=50
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
// RELOC: 0xa DIR32 _g_exe_00bece58
namespace w30 { struct VtCtor005acd10 {
    void* m_vt;
    void* ConstructVt(bool freeBlock);
}; }
void* w30::VtCtor005acd10::ConstructVt(bool freeBlock) {
    bool doFree = (freeBlock & 1) != 0;
    m_vt = &w30::g_exe_00bece58;
    if (doFree) w30::FreeTlsFlag28(this);
    return this;
}

// FUNCTION: SpinTires.exe 0x005ad200 @FUN_005ad200@4 size=37
extern "C" unsigned __fastcall FUN_005ad200(unsigned n) {
    n--;
    n |= n >> 1;
    n |= n >> 2;
    n |= n >> 4;
    n |= n >> 8;
    n |= n >> 16;
    return n + 1;
}

// FUNCTION: SpinTires.exe 0x005adc40 _FUN_005adc40 size=1
extern "C" void FUN_005adc40(void) {}

// FUNCTION: SpinTires.exe 0x005b2040 @FUN_005b2040@4 size=3
extern "C" void* __fastcall FUN_005b2040(void* self) { return *(void**)self; }

// FUNCTION: SpinTires.exe 0x005b2080 @FUN_005b2080@4 size=3
extern "C" void* __fastcall FUN_005b2080(void* self) { return *(void**)self; }

// FUNCTION: SpinTires.exe 0x005b2090 @FUN_005b2090@4 size=3
extern "C" void* __fastcall FUN_005b2090(void* self) { return self; }

// FUNCTION: SpinTires.exe 0x005b20b0 @FUN_005b20b0@4 size=3
extern "C" void* __fastcall FUN_005b20b0(void* self) { return *(void**)self; }

// FUNCTION: SpinTires.exe 0x005b20e0 ?IsEqual@CmpNeOut_005b20e0@w30@@QBEPA_NPA_NH@Z size=18
namespace w30 { struct CmpNeOut_005b20e0 { s32 m_val; bool* IsEqual(bool* out, s32 v) const; }; }
bool* w30::CmpNeOut_005b20e0::IsEqual(bool* out, s32 v) const { *out = m_val != v; return out; }

// FUNCTION: SpinTires.exe 0x005b2130 ?Go@GlobRel_005b2130@w30@@QAEXXZ size=21
// RELOC: 0x9 REL32 ?Go@FUN_005bf2e0@w30@@QAEXPAX@Z
// RELOC: 0x11 REL32 ?Method@FUN_005bed80@w30@@QAEXXZ
namespace w30 { struct GlobRel_005b2130 { void Go(); }; }
void w30::GlobRel_005b2130::Go() {
    ((FUN_005bf2e0*)this)->Go((void*)0x00c9d034);
    ((FUN_005bed80*)this)->Method();
}

// FUNCTION: SpinTires.exe 0x005b2150 @FUN_005b2150@4 size=24
// RELOC: 0xf REL32 _Handle_005b80c0@4
extern "C" void __stdcall Handle_005b80c0(u32 v);
extern "C" u32 __fastcall FUN_005b2150(u32 x) {
    union { u32 v; u8 b; } u;
    u.b = 0;
    Handle_005b80c0(u.v);
    return x;
}

// FUNCTION: SpinTires.exe 0x005b2170 @FUN_005b2170@4 size=5
// RELOC: 0x1 REL32 @FUN_005b7d30@4
extern "C" void* __fastcall FUN_005b2170(void* self) { return FUN_005b7d30(self); }

// FUNCTION: SpinTires.exe 0x005b2180 @FUN_005b2180@4 size=5
// RELOC: 0x1 REL32 @FUN_005b8460@4
extern "C" void* __fastcall FUN_005b2180(void* self) { return FUN_005b8460(self); }

// FUNCTION: SpinTires.exe 0x005b2190 @FUN_005b2190@4 size=5
// RELOC: 0x1 REL32 @FUN_005b7ca0@4
extern "C" void* __fastcall FUN_005b2190(void* self) { return FUN_005b7ca0(self); }

// FUNCTION: SpinTires.exe 0x005b21a0 @FUN_005b21a0@4 size=5
// RELOC: 0x1 REL32 @FUN_005b7cd0@4
extern "C" void* __fastcall FUN_005b21a0(void* self) { return FUN_005b7cd0(self); }

// FUNCTION: SpinTires.exe 0x005b21b0 @FUN_005b21b0@4 size=5
// RELOC: 0x1 REL32 @FUN_005b7d00@4
extern "C" void* __fastcall FUN_005b21b0(void* self) { return FUN_005b7d00(self); }

// FUNCTION: SpinTires.exe 0x005b21c0 _FUN_005b21c0@8 size=22
// RELOC: 0xc REL32 _FUN_005b8120@8
extern "C" void __stdcall FUN_005b8120(u32 a, u32 b);
extern "C" u32 __stdcall FUN_005b21c0(u32 a, u32 b) { FUN_005b8120(a, b); return a; }

// FUNCTION: SpinTires.exe 0x005b2220 ?Call@WrapA005b2220@w30@@QAEXII@Z size=23
// RELOC: 0x10 REL32 ?Grow@Grow_005bf070@w30@@QAEXPAXII@Z
// RELOC: 0xb DIR32 _g_exe_r_alloc
namespace w30 { struct WrapA005b2220 { void Call(u32 a, u32 b); }; }
void w30::WrapA005b2220::Call(u32 a, u32 b) {
    ((Grow_005bf070*)this)->Grow(&g_exe_r_alloc, a, b);
}

// FUNCTION: SpinTires.exe 0x005b2250 ?Probe@NeqBool_005b2250@w30@@QAEPA_NPA_N@Z size=17
namespace w30 { struct NeqBool_005b2250 { s32 m_a; u8 m_pad[8]; s32 m_c; bool* Probe(bool* out); }; }
bool* w30::NeqBool_005b2250::Probe(bool* out) { *out = m_c != m_a; return out; }

// FUNCTION: SpinTires.exe 0x005b2270 _FUN_005b2270@4 size=18
// RELOC: 0xb REL32 _FUN_005bfc20@8
extern "C" void __stdcall FUN_005bfc20(void* a, int n);
extern "C" void __stdcall FUN_005b2270(int n) { FUN_005bfc20((void*)0x00c9d034, n); }

// FUNCTION: SpinTires.exe 0x005b2310 _FUN_005b2310 size=1
extern "C" void FUN_005b2310(void) {}

// FUNCTION: SpinTires.exe 0x005b2380 _FUN_005b2380 size=1
extern "C" void FUN_005b2380(void) {}

// FUNCTION: SpinTires.exe 0x005b24a0 _FUN_005b24a0 size=1
extern "C" void FUN_005b24a0(void) {}

// FUNCTION: SpinTires.exe 0x005b2500 _FUN_005b2500 size=1
extern "C" void FUN_005b2500(void) {}

// FUNCTION: SpinTires.exe 0x005b2540 @FUN_005b2540@4 size=3
extern "C" void* __fastcall FUN_005b2540(void* self) { return *(void**)self; }

// FUNCTION: SpinTires.exe 0x005b2570 _FUN_005b2570 size=1
extern "C" void FUN_005b2570(void) {}

// FUNCTION: SpinTires.exe 0x005b25e0 ?Grow@GrowV005b25e0@w30@@QAEHPAXH@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
namespace w30 { struct GrowV005b25e0 {
    void* m_pad[2]; u32 m_cap;
    int Grow(void* alloc, int desired);
}; }
int w30::GrowV005b25e0::Grow(void* alloc, int desired) {
    int cap = (int)(m_cap & 0x3fffffffu);
    if (cap < desired) {
        int next = cap * 2;
        if (desired >= next) next = desired;
        return FUN_005973d0(alloc, this, next, 4);
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x005b2620 _FUN_005b2620 size=1
extern "C" void FUN_005b2620(void) {}

// FUNCTION: SpinTires.exe 0x005b2630 _FUN_005b2630 size=33
extern "C" void __cdecl FUN_005b2630(int* dst, int n, const int* src) {
    for (int i = 0; i < n; ++i) dst[i] = *src;
}

// FUNCTION: SpinTires.exe 0x005b2660 _FUN_005b2660 size=1
extern "C" void FUN_005b2660(void) {}

// FUNCTION: SpinTires.exe 0x005b2670 _FUN_005b2670 size=33
extern "C" void __cdecl FUN_005b2670(u8* dst, int n, const u8* src) {
    for (int i = 0; i < n; ++i) dst[i] = *src;
}

// FUNCTION: SpinTires.exe 0x005b26a0 _FUN_005b26a0 size=1
extern "C" void FUN_005b26a0(void) {}

// FUNCTION: SpinTires.exe 0x005b26e0 _FUN_005b26e0 size=1
extern "C" void FUN_005b26e0(void) {}

// FUNCTION: SpinTires.exe 0x005b2700 ?Reserve_005b2700@Grow12_005b2700@w30@@QAEPAHPAHH@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
namespace w30 { struct Grow12_005b2700 {
    u8 m_pad[8]; u32 m_cap;
    s32* Reserve_005b2700(s32* dst, int n);
}; }
s32* w30::Grow12_005b2700::Reserve_005b2700(s32* dst, int n) {
    u32 cap = m_cap & 0x3fffffff;
    if ((int)cap < n) {
        u32 newCap = cap + cap;
        if (n >= (int)newCap) newCap = n;
        return (s32*)FUN_005973d0(dst, this, newCap, 12);
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x005b2740 _FUN_005b2740 size=1
extern "C" void FUN_005b2740(void) {}

// FUNCTION: SpinTires.exe 0x005b2750 _FUN_005b2750 size=1
extern "C" void FUN_005b2750(void) {}

// FUNCTION: SpinTires.exe 0x005b2770 _FUN_005b2770 size=33
extern "C" void __cdecl FUN_005b2770(int* dst, int n, const int* src) {
    for (int i = 0; i < n; ++i) dst[i] = *src;
}

// FUNCTION: SpinTires.exe 0x005b2860 _FUN_005b2860 size=1
extern "C" void FUN_005b2860(void) {}

// FUNCTION: SpinTires.exe 0x005b28f0 _FUN_005b28f0 size=1
extern "C" void FUN_005b28f0(void) {}

// FUNCTION: SpinTires.exe 0x005b29f0 ?Dispatch@Disp005b29f0@w30@@QAEXHH@Z size=19
namespace w30 { struct Disp005b29f0;
struct DispInner005b29f0 {
    void* m_pad[4];
    void (__thiscall* m_fn)(Disp005b29f0*, int, int);
};
struct Disp005b29f0 {
    DispInner005b29f0* m_p;
    void* m_pad[2];
    void Dispatch(int a, int b);
}; }
void w30::Disp005b29f0::Dispatch(int a, int b) {
    void (__thiscall* fn)(Disp005b29f0*, int, int) = m_p->m_fn;
    fn(this, a, b * 4);
}

// FUNCTION: SpinTires.exe 0x005b2a20 ?Go@TailSlot1_005b2a20@w30@@QAEXPAXI@Z size=22
namespace w30 { struct TailSlot1_005b2a20 {
    void* m_vt;
    void Go(void* p, u32 count);
}; }
void w30::TailSlot1_005b2a20::Go(void* p, u32 count) {
    void (__thiscall* dealloc)(void*, void*, u32) = *(void (__thiscall**)(void*, void*, u32))((char*)m_vt + 0x10);
    dealloc(this, p, count * 12);
}

// FUNCTION: SpinTires.exe 0x005b2a60 _FUN_005b2a60 size=1
extern "C" void FUN_005b2a60(void) {}

// FUNCTION: SpinTires.exe 0x005b2a80 ?Go@TailSlot1_005b2a80@w30@@QAEXPAXI@Z size=22
namespace w30 { struct TailSlot1_005b2a80 {
    void* m_vt;
    void Go(void* p, u32 count);
}; }
void w30::TailSlot1_005b2a80::Go(void* p, u32 count) {
    void (__thiscall* dealloc)(void*, void*, u32) = *(void (__thiscall**)(void*, void*, u32))((char*)m_vt + 0x10);
    dealloc(this, p, count * 12);
}

// FUNCTION: SpinTires.exe 0x005b2ac0 ?Forward@Scale_005b2ac0@w30@@QAEXHH@Z size=18
namespace w30 { struct ScaleVt_005b2ac0 { void* m_pad[4];
    void (__thiscall* m_fn)(void*, int, int); };
struct Scale_005b2ac0 { ScaleVt_005b2ac0* m_vt; void Forward(int a, int b); }; }
void w30::Scale_005b2ac0::Forward(int a, int b) { m_vt->m_fn(this, a, b * 112); }

// FUNCTION: SpinTires.exe 0x005b2ae0 ?Dispatch@Disp005b2ae0@w30@@QAEXHH@Z size=19
namespace w30 { struct Disp005b2ae0;
struct DispInner005b2ae0 {
    void* m_pad[4];
    void (__thiscall* m_fn)(Disp005b2ae0*, int, int);
};
struct Disp005b2ae0 {
    DispInner005b2ae0* m_p;
    void* m_pad[2];
    void Dispatch(int a, int b);
}; }
void w30::Disp005b2ae0::Dispatch(int a, int b) {
    void (__thiscall* fn)(Disp005b2ae0*, int, int) = m_p->m_fn;
    fn(this, a, b * 4);
}

// FUNCTION: SpinTires.exe 0x005b2b20 ?Dispatch@Disp005b2b20@w30@@QAEXHH@Z size=19
namespace w30 { struct Disp005b2b20;
struct DispInner005b2b20 {
    void* m_pad[4];
    void (__thiscall* m_fn)(Disp005b2b20*, int, int);
};
struct Disp005b2b20 {
    DispInner005b2b20* m_p;
    void* m_pad[2];
    void Dispatch(int a, int b);
}; }
void w30::Disp005b2b20::Dispatch(int a, int b) {
    void (__thiscall* fn)(Disp005b2b20*, int, int) = m_p->m_fn;
    fn(this, a, b * 4);
}

// FUNCTION: SpinTires.exe 0x005b2b50 ?Go@TailSlot_005b2b50@w30@@QAEXPAXI@Z size=21
namespace w30 { struct TailSlotVt_005b2b50 {
    void* m_pad[4];
    void (__thiscall* m_dealloc)(void*, void*, u32);
};
struct TailSlot_005b2b50 {
    TailSlotVt_005b2b50* m_vt;
    void Go(void* p, u32 count);
}; }
void w30::TailSlot_005b2b50::Go(void* p, u32 count) {
    void (__thiscall* dealloc)(void*, void*, u32) = m_vt->m_dealloc;
    dealloc(this, p, count * 8);
}

// FUNCTION: SpinTires.exe 0x005b2b70 _FUN_005b2b70 size=1
extern "C" void FUN_005b2b70(void) {}

// FUNCTION: SpinTires.exe 0x005b2b80 _FUN_005b2b80 size=1
extern "C" void FUN_005b2b80(void) {}

// FUNCTION: SpinTires.exe 0x005b2b90 ?Dispatch36@Dispatcher_005b2b90@w30@@QAEXHH@Z size=22
namespace w30 { struct Dispatcher_005b2b90 { virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void Visit(int, int);
    void Dispatch36(int first, int index); }; }
void w30::Dispatcher_005b2b90::Dispatch36(int first, int index) { Visit(first, index * 36); }

// FUNCTION: SpinTires.exe 0x005b2bd0 ?tlsCall005b2bd0@w30@@YAXH@Z size=28
// RELOC: 0x1 DIR32 g_EM_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
namespace w30 { void __cdecl tlsCall005b2bd0(int arg); }
void __cdecl w30::tlsCall005b2bd0(int arg) {
    TlsDispatch* obj = (TlsDispatch*)TlsGetValue(g_EM_TlsIndex);
    obj->m_dispatch->slot1(arg);
}

// FUNCTION: SpinTires.exe 0x005b2bf0 _FUN_005b2bf0 size=36
// RELOC: 0xa DIR32 _g_EJ_00CBA834
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_005b2bf0(void* p) { w30::ExeJFreeIf<0x70>(p); }

// FUNCTION: SpinTires.exe 0x005b2c70 @FUN_005b2c70@4 size=3
extern "C" void* __fastcall FUN_005b2c70(void* self) { return *(void**)self; }

// FUNCTION: SpinTires.exe 0x005b2d10 ?Go@GlobRel_005b2d10@w30@@QAEXXZ size=21
// RELOC: 0x9 REL32 ?Go@FUN_005bf2e0@w30@@QAEXPAX@Z
// RELOC: 0x11 REL32 ?Method@FUN_005bed80@w30@@QAEXXZ
namespace w30 { struct GlobRel_005b2d10 { void Go(); }; }
void w30::GlobRel_005b2d10::Go() {
    ((FUN_005bf2e0*)this)->Go((void*)0x00c9d034);
    ((FUN_005bed80*)this)->Method();
}

// FUNCTION: SpinTires.exe 0x005b2e20 ?Call@WrapA005b2e20@w30@@QAEXII@Z size=23
// RELOC: 0x10 REL32 ?Grow@Grow_005bf070@w30@@QAEXPAXII@Z
// RELOC: 0xb DIR32 _g_exe_r_alloc
namespace w30 { struct WrapA005b2e20 { void Call(u32 a, u32 b); }; }
void w30::WrapA005b2e20::Call(u32 a, u32 b) {
    ((Grow_005bf070*)this)->Grow(&g_exe_r_alloc, a, b);
}

// FUNCTION: SpinTires.exe 0x005b2e90 ?Call@WrapA005b2e90@w30@@QAEXII@Z size=23
// RELOC: 0x10 REL32 ?Grow@Grow_005bf070@w30@@QAEXPAXII@Z
// RELOC: 0xb DIR32 _g_exe_r_alloc
namespace w30 { struct WrapA005b2e90 { void Call(u32 a, u32 b); }; }
void w30::WrapA005b2e90::Call(u32 a, u32 b) {
    ((Grow_005bf070*)this)->Grow(&g_exe_r_alloc, a, b);
}

// FUNCTION: SpinTires.exe 0x005b2ef0 ?Init@Init48_005b2ef0@w30@@QAEPAU12@H@Z size=48
// RELOC: 0x21 DIR32 _g_AN_Allocc9d034
// RELOC: 0x26 REL32 _FUN_005bfc20@8
extern "C" void __stdcall FUN_005bfc20(void* a, int n);
namespace w30 { struct Init48_005b2ef0 {
    void* m_0; void* m_4; int m_8;
    Init48_005b2ef0* Init(s32 n);
}; }
w30::Init48_005b2ef0* w30::Init48_005b2ef0::Init(s32 n) {
    m_0 = 0; m_4 = 0; m_8 = -1;
    if (n) FUN_005bfc20(&g_AN_Allocc9d034, n);
    return this;
}

// FUNCTION: SpinTires.exe 0x005b2f30 ?Push@PushA005b2f30@w30@@QAEPAHPAXPAH@Z size=55
// RELOC: 0x19 REL32 _FUN_00597460
namespace w30 { struct PushA005b2f30 {
    s32* m_data; int m_size; u32 m_cap;
    s32* Push(void* alloc, s32* item);
}; }
s32* w30::PushA005b2f30::Push(void* alloc, s32* item) {
    if (m_size == (m_cap & 0x3fffffff))
        FUN_00597460(alloc, this, 4);
    s32* dst = &m_data[m_size];
    *dst = *item;
    m_size++;
    return dst;
}

// FUNCTION: SpinTires.exe 0x005b2fa0 ?ResizeWith@ResizeV005b2fa0@w30@@QAEXPAXH@Z size=53
// RELOC: 0x26 REL32 _FUN_005973d0
namespace w30 { struct ResizeV005b2fa0 {
    void* m_pad; int m_size; u32 m_cap;
    void ResizeWith(void* alloc, int newSize);
}; }
void w30::ResizeV005b2fa0::ResizeWith(void* alloc, int newSize) {
    int cap = (int)(m_cap & 0x3fffffffu);
    if (cap < newSize) {
        int next = cap * 2;
        if (newSize >= next) next = newSize;
        FUN_005973d0(alloc, this, next, 4);
    }
    m_size = newSize;
}

// FUNCTION: SpinTires.exe 0x005b3030 ?ResizeWith@ResizeV005b3030@w30@@QAEXPAXH@Z size=53
// RELOC: 0x26 REL32 _FUN_005973d0
namespace w30 { struct ResizeV005b3030 {
    void* m_pad; int m_size; u32 m_cap;
    void ResizeWith(void* alloc, int newSize);
}; }
void w30::ResizeV005b3030::ResizeWith(void* alloc, int newSize) {
    int cap = (int)(m_cap & 0x3fffffffu);
    if (cap < newSize) {
        int next = cap * 2;
        if (newSize >= next) next = newSize;
        FUN_005973d0(alloc, this, next, 1);
    }
    m_size = newSize;
}

// FUNCTION: SpinTires.exe 0x005b30b0 ?Next@KeyList_005b30b0@w30@@QBEHH@Z size=33
namespace w30 { struct KeyList_005b30b0 { Rec8* m_data; int m_pad04; int m_limit;
    int Next(int index) const; }; }
int w30::KeyList_005b30b0::Next(int index) const {
    ++index;
    while (index <= m_limit && m_data[index].m_key == -1) ++index;
    return index;
}

// FUNCTION: SpinTires.exe 0x005b3150 ?Grow@GrowV005b3150@w30@@QAEHPAXH@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
namespace w30 { struct GrowV005b3150 {
    void* m_pad[2]; u32 m_cap;
    int Grow(void* alloc, int desired);
}; }
int w30::GrowV005b3150::Grow(void* alloc, int desired) {
    int cap = (int)(m_cap & 0x3fffffffu);
    if (cap < desired) {
        int next = cap * 2;
        if (desired >= next) next = desired;
        return FUN_005973d0(alloc, this, next, 4);
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x005b3190 _FUN_005b3190 size=32
// RELOC: 0x18 REL32 _FUN_005b27a0
extern "C" void __cdecl FUN_005b3190(void* a, int n, void* c) {
    if (n > 1) FUN_005b27a0(a, 0, n - 1, c);
}

// FUNCTION: SpinTires.exe 0x005b3310 _FUN_005b3310 size=70
// RELOC: 0x1 DIR32 _g_ExeQ_CBA834
// RELOC: 0x41 REL32 ?Alloc@Shrink005a27d0@w30@@QAEXPAXI@Z
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_005b3310(void* p, int count) {
    w30::TlsB2* b = (w30::TlsB2*)TlsGetValue(w30::g_ExeQ_CBA834);
    u32 n = (count * 4 + 0x7f) & ~0x7fu;
    u32 a = (n + 0xf) & ~0xfu;
    if ((int)n > (int)b->m_limit || (u32)((char*)p + a) != b->m_cur || b->m_guard == (u32)p) {
        ((w30::Shrink005a27d0*)b)->Alloc(p, a);
        return;
    }
    b->m_cur = (u32)p;
}

// FUNCTION: SpinTires.exe 0x005b33e0 ?ReleaseWithAlloc@BV005b33e0@w30@@QAEXPAX@Z size=58
namespace w30 { struct BV005b33e0 {
    void* m_data; u32 m_size; u32 m_cap;
    void ReleaseWithAlloc(void* alloc);
}; }
void w30::BV005b33e0::ReleaseWithAlloc(void* alloc) {
    u32 cap = m_cap; m_size = 0;
    if ((cap & 0x80000000u) == 0) {
        DeallocVtbl28* vt = *(DeallocVtbl28**)alloc;
        vt->m_dealloc(alloc, m_data, (cap & 0x3fffffffu) * 4);
    }
    m_data = 0; m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x005b3420 ?Reserve_005b3420@Grow12_005b3420@w30@@QAEPAHPAHH@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
namespace w30 { struct Grow12_005b3420 {
    u8 m_pad[8]; u32 m_cap;
    s32* Reserve_005b3420(s32* dst, int n);
}; }
s32* w30::Grow12_005b3420::Reserve_005b3420(s32* dst, int n) {
    u32 cap = m_cap & 0x3fffffff;
    if ((int)cap < n) {
        u32 newCap = cap + cap;
        if (n >= (int)newCap) newCap = n;
        return (s32*)FUN_005973d0(dst, this, newCap, 12);
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x005b3490 ?Release@BufRelA_005b3490@w30@@QAEXPAUAlloc_005b3490@2@@Z size=61
namespace w30 { struct Alloc_005b3490 {
    virtual void m0(); virtual void m1(); virtual void m2();
    virtual void m3(); virtual void Free(void* p, u32 bytes);
};
struct BufRelA_005b3490 { void* m_ptr; int m_count; u32 m_size;
    void Release(Alloc_005b3490* a); }; }
void w30::BufRelA_005b3490::Release(Alloc_005b3490* a) {
    m_count = 0;
    if (!(m_size & 0x80000000u)) a->Free(m_ptr, (m_size & 0x3fffffffu) * 12);
    m_ptr = 0; m_size = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x005b34d0 _FUN_005b34d0 size=47
namespace w30 { struct Elem12 { u8 m_pad[12]; }; }
extern "C" void __cdecl FUN_005b34d0(w30::Elem12* dst, int count, const w30::Elem12* value) {
    if (count > 0) {
        w30::Elem12* p = dst;
        do {
            if (p != 0) *p = *value;
            ++p;
        } while (--count);
    }
}

// FUNCTION: SpinTires.exe 0x005b3540 ?ReleaseWithAlloc@BV005b3540@w30@@QAEXPAX@Z size=58
namespace w30 { struct BV005b3540 {
    void* m_data; u32 m_size; u32 m_cap;
    void ReleaseWithAlloc(void* alloc);
}; }
void w30::BV005b3540::ReleaseWithAlloc(void* alloc) {
    u32 cap = m_cap; m_size = 0;
    if ((cap & 0x80000000u) == 0) {
        DeallocVtbl28* vt = *(DeallocVtbl28**)alloc;
        vt->m_dealloc(alloc, m_data, (cap & 0x3fffffffu) * 4);
    }
    m_data = 0; m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x005b3580 ?Grow@GrowV005b3580@w30@@QAEHPAXH@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
namespace w30 { struct GrowV005b3580 {
    void* m_pad[2]; u32 m_cap;
    int Grow(void* alloc, int desired);
}; }
int w30::GrowV005b3580::Grow(void* alloc, int desired) {
    int cap = (int)(m_cap & 0x3fffffffu);
    if (cap < desired) {
        int next = cap * 2;
        if (desired >= next) next = desired;
        return FUN_005973d0(alloc, this, next, 4);
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x005b35e0 _FUN_005b35e0 size=36
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
// RELOC: 0xa DIR32 _g_EJ_00CBA834
extern "C" void __cdecl FUN_005b35e0(void* p) { w30::ExeJFreeIf<0x0c>(p); }

// FUNCTION: SpinTires.exe 0x005b3640 ?Push4@PushB005b3640@w30@@QAEPAHPAH@Z size=55
// RELOC: 0x19 REL32 _FUN_00597460
namespace w30 { struct PushB005b3640 {
    s32* m_data; int m_size; u32 m_cap;
    s32* Push4(s32* item);
}; }
s32* w30::PushB005b3640::Push4(s32* item) {
    if (m_size == (m_cap & 0x3fffffff))
        FUN_00597460((void*)0x00c9d034, this, 4);
    s32* dst = &m_data[m_size];
    *dst = *item;
    m_size++;
    return dst;
}

// FUNCTION: SpinTires.exe 0x005b36b0 ?Resize@ResizeG005b36b0@w30@@QAEXH@Z size=53
// RELOC: 0x26 REL32 _FUN_005973d0
namespace w30 { struct ResizeG005b36b0 {
    void* m_pad; int m_size; u32 m_cap;
    void Resize(int newSize);
}; }
void w30::ResizeG005b36b0::Resize(int newSize) {
    int cap = (int)(m_cap & 0x3fffffffu);
    if (cap < newSize) {
        int next = cap * 2;
        if (newSize >= next) next = newSize;
        FUN_005973d0((void*)0x00c9d034, this, next, 4);
    }
    m_size = newSize;
}

// FUNCTION: SpinTires.exe 0x005b3830 ?Next@KeyList_005b3830@w30@@QBEHH@Z size=33
namespace w30 { struct KeyList_005b3830 { Rec8* m_data; int m_pad04; int m_limit;
    int Next(int index) const; }; }
int w30::KeyList_005b3830::Next(int index) const {
    ++index;
    while (index <= m_limit && m_data[index].m_key == -1) ++index;
    return index;
}

// FUNCTION: SpinTires.exe 0x005b39f0 @FUN_005b39f0@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_005b39f0(w30::GlobVec28* self) { w30::ReleaseGlob4(self); }

// FUNCTION: SpinTires.exe 0x005b3a70 @FUN_005b3a70@4 size=64
// RELOC: 0x15 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x2b DIR32 _g_S_Allocator_c9d034
extern "C" void __fastcall FUN_005b3a70(w30::WCont* self) {
    self->m_count = 0;
    if (!(self->m_flags & 0x80000000)) {
        reinterpret_cast<w30::WAlloc2*>(&w30::g_S_Allocator_c9d034)->m4(self->m_data, (self->m_flags & 0x3fffffff) * 12);
    }
    self->m_data = 0; self->m_flags = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x005b3ab0 @FUN_005b3ab0@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_005b3ab0(w30::GlobVec28* self) { w30::ReleaseGlob4(self); }

// FUNCTION: SpinTires.exe 0x005b3af0 _FUN_005b3af0 size=46
namespace w30 { struct E12b { u32 w[3]; }; }
extern "C" void __cdecl FUN_005b3af0(w30::E12b* p, int n) {
    if (n > 0) {
        do {
            if (p != 0) { p->w[0] = 0; p->w[1] = 0; p->w[2] = 0x80000000; }
            ++p;
        } while (--n);
    }
}

// FUNCTION: SpinTires.exe 0x005b3b50 ?ReleaseWithAlloc@BV005b3b50@w30@@QAEXPAX@Z size=58
namespace w30 { struct BV005b3b50 {
    void* m_data; u32 m_size; u32 m_cap;
    void ReleaseWithAlloc(void* alloc);
}; }
void w30::BV005b3b50::ReleaseWithAlloc(void* alloc) {
    u32 cap = m_cap; m_size = 0;
    if ((cap & 0x80000000u) == 0) {
        DeallocVtbl28* vt = *(DeallocVtbl28**)alloc;
        vt->m_dealloc(alloc, m_data, (cap & 0x3fffffffu) * 4);
    }
    m_data = 0; m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x005b3dc0 @FUN_005b3dc0@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_005b3dc0(w30::GlobVec28* self) { w30::ReleaseGlob4(self); }

// FUNCTION: SpinTires.exe 0x005b3e70 @FUN_005b3e70@4 size=64
// RELOC: 0x15 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x2b DIR32 _g_S_Allocator_c9d034
extern "C" void __fastcall FUN_005b3e70(w30::WCont* self) {
    self->m_count = 0;
    if (!(self->m_flags & 0x80000000)) {
        reinterpret_cast<w30::WAlloc2*>(&w30::g_S_Allocator_c9d034)->m4(self->m_data, (self->m_flags & 0x3fffffff) * 12);
    }
    self->m_data = 0; self->m_flags = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x005b3ed0 @FUN_005b3ed0@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_005b3ed0(w30::GlobVec28* self) { w30::ReleaseGlob4(self); }

// FUNCTION: SpinTires.exe 0x005b3f10 ??0InlineArrayC_005b3f10@w30@@QAE@H@Z size=24
namespace w30 { struct InlineArrayC_005b3f10 {
    int* m_data; int m_count; u32 m_capacity;
    InlineArrayC_005b3f10(int n);
}; }
w30::InlineArrayC_005b3f10::InlineArrayC_005b3f10(int n)
    : m_data((int*)((char*)this + 0xc)), m_count(n), m_capacity(0x80000006u) {}

// FUNCTION: SpinTires.exe 0x005b3f30 @FUN_005b3f30@4 size=61
// RELOC: 0x13 DIR32 _g_W_c9d02c
// RELOC: 0x28 DIR32 _g_W_c9d02c
extern "C" void __fastcall FUN_005b3f30(w30::WCont* self) {
    self->m_count = 0;
    if (!(self->m_flags & 0x80000000)) {
        reinterpret_cast<w30::WAlloc2*>(&w30::g_W_c9d02c)->m4(self->m_data, (self->m_flags & 0x3fffffff) * 4);
    }
    self->m_data = 0; self->m_flags = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x005b3f70 ?Release@RelV_005b3f70@w30@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_exe_r_alloc
// RELOC: 0x2a DIR32 _g_exe_r_alloc
namespace w30 { struct RelV_005b3f70 { void* m_first; int m_count; u32 m_cap; void Release(); }; }
void w30::RelV_005b3f70::Release() {
    m_count = 0;
    u32 cap = m_cap;
    if ((cap & 0x80000000u) == 0)
        ((w30::AllocR*)&g_exe_r_alloc)->Deallocate(m_first, (cap & 0x3fffffffu) * 8);
    m_first = 0; m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x005b4120 @FUN_005b4120@4 size=64
// RELOC: 0x15 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x2b DIR32 _g_S_Allocator_c9d034
extern "C" void __fastcall FUN_005b4120(w30::WCont* self) {
    self->m_count = 0;
    if (!(self->m_flags & 0x80000000)) {
        reinterpret_cast<w30::WAlloc2*>(&w30::g_S_Allocator_c9d034)->m4(self->m_data, (self->m_flags & 0x3fffffff) * 12);
    }
    self->m_data = 0; self->m_flags = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x005b4260 @FUN_005b4260@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_005b4260(w30::GlobVec28* self) { w30::ReleaseGlob4(self); }

// FUNCTION: SpinTires.exe 0x005b42a0 @FUN_005b42a0@4 size=61
// RELOC: 0x13 DIR32 _g_W_c9d02c
// RELOC: 0x28 DIR32 _g_W_c9d02c
extern "C" void __fastcall FUN_005b42a0(w30::WCont* self) {
    self->m_count = 0;
    if (!(self->m_flags & 0x80000000)) {
        reinterpret_cast<w30::WAlloc2*>(&w30::g_W_c9d02c)->m4(self->m_data, (self->m_flags & 0x3fffffff) * 4);
    }
    self->m_data = 0; self->m_flags = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x005b42e0 ?Release@RelV_005b42e0@w30@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_exe_r_alloc
// RELOC: 0x2a DIR32 _g_exe_r_alloc
namespace w30 { struct RelV_005b42e0 { void* m_first; int m_count; u32 m_cap; void Release(); }; }
void w30::RelV_005b42e0::Release() {
    m_count = 0;
    u32 cap = m_cap;
    if ((cap & 0x80000000u) == 0)
        ((w30::AllocR*)&g_exe_r_alloc)->Deallocate(m_first, (cap & 0x3fffffffu) * 8);
    m_first = 0; m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x005b4b10 _FUN_005b4b10 size=3
extern "C" s32 __cdecl FUN_005b4b10(void) { return 0; }

// FUNCTION: SpinTires.exe 0x005b4da0 ?GetAt@PtrBase_005b4da0@w30@@QAEPAEH@Z size=9
namespace w30 { struct PtrBase_005b4da0 { u8* m_base; u8* GetAt(int off); }; }
u8* w30::PtrBase_005b4da0::GetAt(int off) { return m_base + off; }

// FUNCTION: SpinTires.exe 0x005b4db0 _FUN_005b4db0 size=34
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_005b4db0(u32 p) { w30::SetTls28(p); }

// FUNCTION: SpinTires.exe 0x005b4de0 @FUN_005b4de0@4 size=3
extern "C" void* __fastcall FUN_005b4de0(void* self) { return *(void**)self; }

// FUNCTION: SpinTires.exe 0x005b4df0 ?Get@ByteArrayA_005b4df0@w30@@QBECH@Z size=12
namespace w30 { struct ByteArrayA_005b4df0 { s8* m_data; s8 Get(s32 index) const; }; }
s8 w30::ByteArrayA_005b4df0::Get(s32 index) const { return m_data[index]; }

// FUNCTION: SpinTires.exe 0x005b4e20 _FUN_005b4e20 size=34
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_005b4e20(u32 p) { w30::SetTls28(p); }

// FUNCTION: SpinTires.exe 0x005b4e50 _FUN_005b4e50 size=34
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_005b4e50(u32 p) { w30::SetTls28(p); }

// FUNCTION: SpinTires.exe 0x005b4e80 _FUN_005b4e80 size=34
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_005b4e80(u32 p) { w30::SetTls28(p); }

// FUNCTION: SpinTires.exe 0x005b4eb0 ?Resize@ResizeG005b4eb0@w30@@QAEXH@Z size=53
// RELOC: 0x26 REL32 _FUN_005973d0
namespace w30 { struct ResizeG005b4eb0 {
    void* m_pad; int m_size; u32 m_cap;
    void Resize(int newSize);
}; }
void w30::ResizeG005b4eb0::Resize(int newSize) {
    int cap = (int)(m_cap & 0x3fffffffu);
    if (cap < newSize) {
        int next = cap * 2;
        if (newSize >= next) next = newSize;
        FUN_005973d0((void*)0x00c9d02c, this, next, 1);
    }
    m_size = newSize;
}

// FUNCTION: SpinTires.exe 0x005b4ef0 ??0BufferCtorA_005b4ef0@w30@@QAE@H@Z size=24
namespace w30 { struct BufferCtorA_005b4ef0 {
    s32* m_ptr; s32 m_size; u32 m_cap;
    BufferCtorA_005b4ef0(s32 size);
}; }
w30::BufferCtorA_005b4ef0::BufferCtorA_005b4ef0(s32 size) : m_ptr((s32*)((char*)this + 0xc)), m_size(size), m_cap(0x80000080) {}

// FUNCTION: SpinTires.exe 0x005b4f70 @FUN_005b4f70@4 size=3
extern "C" void* __fastcall FUN_005b4f70(void* self) { return self; }

// FUNCTION: SpinTires.exe 0x005b4f80 @FUN_005b4f80@4 size=5
// RELOC: 0x1 REL32 @FUN_005bf130@4
extern "C" void* __fastcall FUN_005b4f80(void* self) { return FUN_005bf130(self); }

// FUNCTION: SpinTires.exe 0x005b4f90 @FUN_005b4f90@4 size=5
// RELOC: 0x1 REL32 @FUN_005bfbf0@4
extern "C" void* __fastcall FUN_005b4f90(void* self) { return FUN_005bfbf0(self); }

// FUNCTION: SpinTires.exe 0x005b4fa0 @FUN_005b4fa0@4 size=5
// RELOC: 0x1 REL32 @FUN_005bf2b0@4
extern "C" void* __fastcall FUN_005b4fa0(void* self) { return FUN_005bf2b0(self); }

// FUNCTION: SpinTires.exe 0x005b4fe0 _FUN_005b4fe0@8 size=3
extern "C" void __stdcall FUN_005b4fe0(int a0, int a1) {}

// FUNCTION: SpinTires.exe 0x005b4ff0 _FUN_005b4ff0 size=1
extern "C" void FUN_005b4ff0(void) {}

// FUNCTION: SpinTires.exe 0x005b5030 ?Go@TailAdj_005b5030@w30@@QAEXXZ size=8
namespace w30 { struct AdjCallee_005b5030 { void Method(); };
struct TailAdj_005b5030 { u8 m_pad[8]; void Go(); }; }
void w30::TailAdj_005b5030::Go() { ((w30::AdjCallee_005b5030*)((u8*)this + 8))->Method(); }

// FUNCTION: SpinTires.exe 0x005b52f0 _FUN_005b52f0 size=35
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_005b52f0(void* p) { w30::NotifyTls28(p); }

// FUNCTION: SpinTires.exe 0x005b5320 ?Go@GlobRel_005b5320@w30@@QAEXXZ size=21
// RELOC: 0x9 REL32 ?Go@FUN_005bf2e0@w30@@QAEXPAX@Z
// RELOC: 0x11 REL32 ?Method@FUN_005bed80@w30@@QAEXXZ
namespace w30 { struct GlobRel_005b5320 { void Go(); }; }
void w30::GlobRel_005b5320::Go() {
    ((FUN_005bf2e0*)this)->Go((void*)0x00c9d034);
    ((FUN_005bed80*)this)->Method();
}

// FUNCTION: SpinTires.exe 0x005b5340 ?ConstructVt@VtCtor005b5340@w30@@QAEPAX_N@Z size=50
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
// RELOC: 0xa DIR32 _g_exe_00bece58
namespace w30 { struct VtCtor005b5340 {
    void* m_vt;
    void* ConstructVt(bool freeBlock);
}; }
void* w30::VtCtor005b5340::ConstructVt(bool freeBlock) {
    bool doFree = (freeBlock & 1) != 0;
    m_vt = &w30::g_exe_00bece58;
    if (doFree) w30::FreeTlsFlag28(this);
    return this;
}

// FUNCTION: SpinTires.exe 0x005b5380 ?Call@WrapA005b5380@w30@@QAEXII@Z size=23
// RELOC: 0x10 REL32 ?Grow@Grow_005bf070@w30@@QAEXPAXII@Z
// RELOC: 0xb DIR32 _g_exe_r_alloc
namespace w30 { struct WrapA005b5380 { void Call(u32 a, u32 b); }; }
void w30::WrapA005b5380::Call(u32 a, u32 b) {
    ((Grow_005bf070*)this)->Grow(&g_exe_r_alloc, a, b);
}

// FUNCTION: SpinTires.exe 0x005b53c0 _FUN_005b53c0 size=35
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_005b53c0(void* p) { w30::NotifyTls28(p); }

// FUNCTION: SpinTires.exe 0x005b5450 ?Construct@Ftor005b5450@w30@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_005b53f0@4
// RELOC: 0x10 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
namespace w30 { struct Ftor005b5450 { void* Construct(bool freeBlock); }; }
void* w30::Ftor005b5450::Construct(bool freeBlock) {
    FUN_005b53f0(this);
    if (freeBlock & 1) w30::FreeTlsFlag28(this);
    return this;
}

// FUNCTION: SpinTires.exe 0x005b54e0 ?F@Pass8_005b54e0@w30@@QAEHH@Z size=22
namespace w30 { struct Obj8_005b54e0 {
    virtual void m0(); virtual void m1(); virtual void Slot8(int x);
};
struct Pass8_005b54e0 { u8 m_pad[8]; Obj8_005b54e0* m_obj; int F(int x); }; }
int w30::Pass8_005b54e0::F(int x) { m_obj->Slot8(x); return x; }

// FUNCTION: SpinTires.exe 0x005b5550 ?F@Pass8_005b5550@w30@@QAEHH@Z size=22
namespace w30 { struct Obj8_005b5550 {
    virtual void m0(); virtual void m1(); virtual void Slot8(int x);
};
struct Pass8_005b5550 { u8 m_pad[8]; Obj8_005b5550* m_obj; int F(int x); }; }
int w30::Pass8_005b5550::F(int x) { m_obj->Slot8(x); return x; }

// FUNCTION: SpinTires.exe 0x005b56a0 _FUN_005b56a0 size=3
extern "C" bool __cdecl FUN_005b56a0(void) { return false; }

// FUNCTION: SpinTires.exe 0x005b56c0 _FUN_005b56c0 size=35
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_005b56c0(void* p) { w30::NotifyTls28(p); }

// FUNCTION: SpinTires.exe 0x005b56f0 ?ConstructVt@VtCtor005b56f0@w30@@QAEPAX_N@Z size=50
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
// RELOC: 0xa DIR32 _g_exe_00bece58
namespace w30 { struct VtCtor005b56f0 {
    void* m_vt;
    void* ConstructVt(bool freeBlock);
}; }
void* w30::VtCtor005b56f0::ConstructVt(bool freeBlock) {
    bool doFree = (freeBlock & 1) != 0;
    m_vt = &w30::g_exe_00bece58;
    if (doFree) w30::FreeTlsFlag28(this);
    return this;
}

// FUNCTION: SpinTires.exe 0x005b5730 _FUN_005b5730 size=35
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_005b5730(void* p) { w30::NotifyTls28(p); }

// FUNCTION: SpinTires.exe 0x005b5760 _FUN_005b5760 size=35
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_005b5760(void* p) { w30::NotifyTls28(p); }

// FUNCTION: SpinTires.exe 0x005b5790 _FUN_005b5790 size=35
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_005b5790(void* p) { w30::NotifyTls28(p); }

// FUNCTION: SpinTires.exe 0x005b57c0 ?ConstructVt@VtCtor005b57c0@w30@@QAEPAX_N@Z size=50
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
// RELOC: 0xa DIR32 _g_exe_00bece58
namespace w30 { struct VtCtor005b57c0 {
    void* m_vt;
    void* ConstructVt(bool freeBlock);
}; }
void* w30::VtCtor005b57c0::ConstructVt(bool freeBlock) {
    bool doFree = (freeBlock & 1) != 0;
    m_vt = &w30::g_exe_00bece58;
    if (doFree) w30::FreeTlsFlag28(this);
    return this;
}

// FUNCTION: SpinTires.exe 0x005b5800 ?ConstructVt@VtCtor005b5800@w30@@QAEPAX_N@Z size=50
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
// RELOC: 0xa DIR32 _g_exe_00bece58
namespace w30 { struct VtCtor005b5800 {
    void* m_vt;
    void* ConstructVt(bool freeBlock);
}; }
void* w30::VtCtor005b5800::ConstructVt(bool freeBlock) {
    bool doFree = (freeBlock & 1) != 0;
    m_vt = &w30::g_exe_00bece58;
    if (doFree) w30::FreeTlsFlag28(this);
    return this;
}

// FUNCTION: SpinTires.exe 0x005b5840 _FUN_005b5840 size=34
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_005b5840(u32 p) { w30::SetTls28(p); }

// FUNCTION: SpinTires.exe 0x005b58b0 @FUN_005b58b0@4 size=9
extern "C" void* __fastcall FUN_005b58b0(void* self) { *(int*)self = 0; return self; }

// FUNCTION: SpinTires.exe 0x005b59f0 ?get@Acc_005b59f0@w30@@QAE_JXZ size=7
namespace w30 { struct Acc_005b59f0 { u8 m_pad[8]; __int64 m_q; __int64 get(); }; }
__int64 w30::Acc_005b59f0::get() { return m_q; }

// FUNCTION: SpinTires.exe 0x005b5a00 @FUN_005b5a00@4 size=3
extern "C" void* __fastcall FUN_005b5a00(void* self) { return *(void**)self; }

// FUNCTION: SpinTires.exe 0x005b5a10 @FUN_005b5a10@4 size=5
// RELOC: 0x1 REL32 @FUN_005b58c0@4
extern "C" void* __fastcall FUN_005b5a10(void* self) { return FUN_005b58c0(self); }

// FUNCTION: SpinTires.exe 0x005b6190 @FUN_005b6190@4 size=5
// RELOC: 0x1 REL32 @FUN_005b5f70@4
extern "C" void* __fastcall FUN_005b6190(void* self) { return FUN_005b5f70(self); }

// FUNCTION: SpinTires.exe 0x005b63d0 @FUN_005b63d0@4 size=3
extern "C" void* __fastcall FUN_005b63d0(void* self) { return self; }

// FUNCTION: SpinTires.exe 0x005b6420 @FUN_005b6420@4 size=3
extern "C" void* __fastcall FUN_005b6420(void* self) { return *(void**)self; }

// FUNCTION: SpinTires.exe 0x005b6430 @FUN_005b6430@4 size=3
extern "C" void* __fastcall FUN_005b6430(void* self) { return *(void**)self; }

// FUNCTION: SpinTires.exe 0x005b64f0 @FUN_005b64f0@4 size=3
extern "C" void* __fastcall FUN_005b64f0(void* self) { return *(void**)self; }

// FUNCTION: SpinTires.exe 0x005b6500 ?Forward@Scale_005b6500@w30@@QAEXHH@Z size=22
namespace w30 { struct ScaleVt_005b6500 { void* m_pad[4];
    void (__thiscall* m_fn)(void*, int, int); };
struct Scale_005b6500 { ScaleVt_005b6500* m_vt; void Forward(int a, int b); }; }
void w30::Scale_005b6500::Forward(int a, int b) { m_vt->m_fn(this, a, b * 20); }

// FUNCTION: SpinTires.exe 0x005b6520 _FUN_005b6520 size=1
extern "C" void FUN_005b6520(void) {}

// FUNCTION: SpinTires.exe 0x005b6530 _FUN_005b6530 size=1
extern "C" void FUN_005b6530(void) {}

// FUNCTION: SpinTires.exe 0x005b6540 _FUN_005b6540 size=1
extern "C" void FUN_005b6540(void) {}

// FUNCTION: SpinTires.exe 0x005b6550 _FUN_005b6550 size=1
extern "C" void FUN_005b6550(void) {}

// FUNCTION: SpinTires.exe 0x005b65a0 _FUN_005b65a0 size=1
extern "C" void FUN_005b65a0(void) {}

// FUNCTION: SpinTires.exe 0x005b6720 ?Grow@GrowV005b6720@w30@@QAEHPAXH@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
namespace w30 { struct GrowV005b6720 {
    void* m_pad[2]; u32 m_cap;
    int Grow(void* alloc, int desired);
}; }
int w30::GrowV005b6720::Grow(void* alloc, int desired) {
    int cap = (int)(m_cap & 0x3fffffffu);
    if (cap < desired) {
        int next = cap * 2;
        if (desired >= next) next = desired;
        return FUN_005973d0(alloc, this, next, 4);
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x005b6760 ?Grow@GrowV005b6760@w30@@QAEHPAXH@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
namespace w30 { struct GrowV005b6760 {
    void* m_pad[2]; u32 m_cap;
    int Grow(void* alloc, int desired);
}; }
int w30::GrowV005b6760::Grow(void* alloc, int desired) {
    int cap = (int)(m_cap & 0x3fffffffu);
    if (cap < desired) {
        int next = cap * 2;
        if (desired >= next) next = desired;
        return FUN_005973d0(alloc, this, next, 4);
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x005b67a0 _FUN_005b67a0 size=35
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_005b67a0(void* p) { w30::NotifyTls28(p); }

// FUNCTION: SpinTires.exe 0x005b67d0 ?Construct@Ftor005b67d0@w30@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_005b5a60@4
// RELOC: 0x10 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
namespace w30 { struct Ftor005b67d0 { void* Construct(bool freeBlock); }; }
void* w30::Ftor005b67d0::Construct(bool freeBlock) {
    FUN_005b5a60(this);
    if (freeBlock & 1) w30::FreeTlsFlag28(this);
    return this;
}

// FUNCTION: SpinTires.exe 0x005b6870 ?ResizeWith@ResizeV005b6870@w30@@QAEXPAXH@Z size=53
// RELOC: 0x26 REL32 _FUN_005973d0
namespace w30 { struct ResizeV005b6870 {
    void* m_pad; int m_size; u32 m_cap;
    void ResizeWith(void* alloc, int newSize);
}; }
void w30::ResizeV005b6870::ResizeWith(void* alloc, int newSize) {
    int cap = (int)(m_cap & 0x3fffffffu);
    if (cap < newSize) {
        int next = cap * 2;
        if (newSize >= next) next = newSize;
        FUN_005973d0(alloc, this, next, 4);
    }
    m_size = newSize;
}

// FUNCTION: SpinTires.exe 0x005b68b0 ?ResizeWith@ResizeV005b68b0@w30@@QAEXPAXH@Z size=53
// RELOC: 0x26 REL32 _FUN_005973d0
namespace w30 { struct ResizeV005b68b0 {
    void* m_pad; int m_size; u32 m_cap;
    void ResizeWith(void* alloc, int newSize);
}; }
void w30::ResizeV005b68b0::ResizeWith(void* alloc, int newSize) {
    int cap = (int)(m_cap & 0x3fffffffu);
    if (cap < newSize) {
        int next = cap * 2;
        if (newSize >= next) next = newSize;
        FUN_005973d0(alloc, this, next, 4);
    }
    m_size = newSize;
}

// FUNCTION: SpinTires.exe 0x005b68f0 ?Resize@ResizeG005b68f0@w30@@QAEXH@Z size=53
// RELOC: 0x26 REL32 _FUN_005973d0
namespace w30 { struct ResizeG005b68f0 {
    void* m_pad; int m_size; u32 m_cap;
    void Resize(int newSize);
}; }
void w30::ResizeG005b68f0::Resize(int newSize) {
    int cap = (int)(m_cap & 0x3fffffffu);
    if (cap < newSize) {
        int next = cap * 2;
        if (newSize >= next) next = newSize;
        FUN_005973d0((void*)0x00c9d034, this, next, 4);
    }
    m_size = newSize;
}

// FUNCTION: SpinTires.exe 0x005b6930 ?Resize@ResizeG005b6930@w30@@QAEXH@Z size=53
// RELOC: 0x26 REL32 _FUN_005973d0
namespace w30 { struct ResizeG005b6930 {
    void* m_pad; int m_size; u32 m_cap;
    void Resize(int newSize);
}; }
void w30::ResizeG005b6930::Resize(int newSize) {
    int cap = (int)(m_cap & 0x3fffffffu);
    if (cap < newSize) {
        int next = cap * 2;
        if (newSize >= next) next = newSize;
        FUN_005973d0((void*)0x00c9d034, this, next, 4);
    }
    m_size = newSize;
}

// FUNCTION: SpinTires.exe 0x005b6a50 ?F@Pass8_005b6a50@w30@@QAEHH@Z size=22
namespace w30 { struct Obj8_005b6a50 {
    virtual void m0(); virtual void m1(); virtual void Slot8(int x);
};
struct Pass8_005b6a50 { u8 m_pad[8]; Obj8_005b6a50* m_obj; int F(int x); }; }
int w30::Pass8_005b6a50::F(int x) { m_obj->Slot8(x); return x; }

// FUNCTION: SpinTires.exe 0x005b6db0 ?Call@DOuterAt_005b6db0@w30@@QAEXXZ size=10
namespace w30 { struct DOuterVt_005b6db0 { virtual void s0(); virtual void s1();
    virtual void s2(); virtual void s3(); virtual void Dispatch(); };
struct DOuterAt_005b6db0 { u8 m_pad[8]; DOuterVt_005b6db0* m_inner; void Call(); }; }
void w30::DOuterAt_005b6db0::Call() { m_inner->Dispatch(); }

// FUNCTION: SpinTires.exe 0x005b7150 _FUN_005b7150 size=35
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_005b7150(void* p) { w30::NotifyTls28(p); }

// FUNCTION: SpinTires.exe 0x005b7180 ?Construct@Ftor005b7180@w30@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_005b6a30@4
// RELOC: 0x10 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
namespace w30 { struct Ftor005b7180 { void* Construct(bool freeBlock); }; }
void* w30::Ftor005b7180::Construct(bool freeBlock) {
    FUN_005b6a30(this);
    if (freeBlock & 1) w30::FreeTlsFlag28(this);
    return this;
}

// FUNCTION: SpinTires.exe 0x005b7210 _FUN_005b7210 size=34
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_005b7210(u32 p) { w30::SetTls28(p); }

// FUNCTION: SpinTires.exe 0x005b7240 _FUN_005b7240 size=35
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_005b7240(void* p) { w30::NotifyTls28(p); }

// FUNCTION: SpinTires.exe 0x005b72d0 _FUN_005b72d0 size=34
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_005b72d0(u32 p) { w30::SetTls28(p); }

// FUNCTION: SpinTires.exe 0x005b74b0 _FUN_005b74b0 size=35
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_005b74b0(void* p) { w30::NotifyTls28(p); }

// FUNCTION: SpinTires.exe 0x005b74e0 _FUN_005b74e0 size=36
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
// RELOC: 0xa DIR32 _g_EJ_00CBA834
extern "C" void __cdecl FUN_005b74e0(void* p) { w30::ExeJFreeIf<0x0c>(p); }

// FUNCTION: SpinTires.exe 0x005b79a0 _FUN_005b79a0 size=35
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_005b79a0(void* p) { w30::NotifyTls28(p); }

// FUNCTION: SpinTires.exe 0x005b79d0 ?Construct@Ftor005b79d0@w30@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_005b7900@4
// RELOC: 0x10 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
namespace w30 { struct Ftor005b79d0 { void* Construct(bool freeBlock); }; }
void* w30::Ftor005b79d0::Construct(bool freeBlock) {
    FUN_005b7900(this);
    if (freeBlock & 1) w30::FreeTlsFlag28(this);
    return this;
}

// FUNCTION: SpinTires.exe 0x005b7c80 _FUN_005b7c80 size=1
extern "C" void FUN_005b7c80(void) {}

// FUNCTION: SpinTires.exe 0x005b7c90 _FUN_005b7c90 size=1
extern "C" void FUN_005b7c90(void) {}

// FUNCTION: SpinTires.exe 0x005b7cc0 ?GetField4@Search12_005b7cc0@w30@@QBEHH@Z size=16
namespace w30 { struct Elem12_005b7cc0 { s32 m_v[3]; };
struct Search12_005b7cc0 { Elem12_005b7cc0* m_items; s32 GetField4(int index) const; }; }
s32 w30::Search12_005b7cc0::GetField4(int index) const { return m_items[index].m_v[1]; }

// FUNCTION: SpinTires.exe 0x005b7cd0 ?GetField8@Search12_005b7cd0@w30@@QBEHH@Z size=16
namespace w30 { struct Elem12_005b7cd0 { s32 m_v[3]; };
struct Search12_005b7cd0 { Elem12_005b7cd0* m_items; s32 GetField8(int index) const; }; }
s32 w30::Search12_005b7cd0::GetField8(int index) const { return m_items[index].m_v[2]; }

// FUNCTION: SpinTires.exe 0x005b7ce0 ?SetField8@Search12_005b7ce0@w30@@QAEXHH@Z size=20
namespace w30 { struct Elem12_005b7ce0 { s32 m_v[3]; };
struct Search12_005b7ce0 { Elem12_005b7ce0* m_items; void SetField8(int index, s32 v); }; }
void w30::Search12_005b7ce0::SetField8(int index, s32 v) { m_items[index].m_v[2] = v; }

// FUNCTION: SpinTires.exe 0x005b7d00 ?FindNext@Search12_005b7d00@w30@@QBEHH@Z size=38
namespace w30 { struct Elem12_005b7d00 { s32 m_v[3]; };
struct Search12_005b7d00 { Elem12_005b7d00* m_items; u32 m_pad; int m_count;
    int FindNext(int index) const; }; }
int w30::Search12_005b7d00::FindNext(int index) const {
    int i = index + 1;
    if (i > m_count) return i;
    Elem12_005b7d00* p = m_items + i;
    do {
        if (p->m_v[0] != -1) return i;
        p++;
    } while (++i <= m_count);
    return i;
}

// FUNCTION: SpinTires.exe 0x005b8330 ?tlsCall005b8330@w30@@YAXH@Z size=28
// RELOC: 0x1 DIR32 g_EM_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
namespace w30 { void __cdecl tlsCall005b8330(int arg); }
void __cdecl w30::tlsCall005b8330(int arg) {
    TlsDispatch* obj = (TlsDispatch*)TlsGetValue(g_EM_TlsIndex);
    obj->m_dispatch->slot1(arg);
}

// FUNCTION: SpinTires.exe 0x005b8350 ?tlsCall_005b8350@w30@@YAXPAX@Z size=36
// RELOC: 0xa DIR32 g_EM_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
namespace w30 { void __cdecl tlsCall_005b8350(void* p); }
void __cdecl w30::tlsCall_005b8350(void* p) {
    if (p != 0) {
        w30::TlsDispatch2* obj = (w30::TlsDispatch2*)TlsGetValue(g_EM_TlsIndex);
        obj->m_dispatch->slot2(p, 0x10);
    }
}

// FUNCTION: SpinTires.exe 0x005b84f0 @FUN_005b84f0@4 size=3
extern "C" void* __fastcall FUN_005b84f0(void* self) { return self; }

// FUNCTION: SpinTires.exe 0x005b9880 _FUN_005b9880 size=1
extern "C" void FUN_005b9880(void) {}

// FUNCTION: SpinTires.exe 0x005b98c0 _FUN_005b98c0 size=33
extern "C" void __cdecl FUN_005b98c0(int* dst, int n, const int* src) {
    for (int i = 0; i < n; ++i) dst[i] = *src;
}

// FUNCTION: SpinTires.exe 0x005b98f0 _FUN_005b98f0 size=32
extern "C" void __cdecl FUN_005b98f0(u8* dst, u8* src, int n) {
    if (n > 0) {
        u8* d = dst; u8* s = src; int delta = (int)(s - d);
        do { *d = d[delta]; ++d; } while (--n != 0);
    }
}

// FUNCTION: SpinTires.exe 0x005b9960 _FUN_005b9960 size=32
extern "C" void __cdecl FUN_005b9960(u8* dst, u8* src, int n) {
    if (n > 0) {
        u8* d = dst; u8* s = src; int delta = (int)(s - d);
        do { *d = d[delta]; ++d; } while (--n != 0);
    }
}

// FUNCTION: SpinTires.exe 0x005b99a0 ?Push@PushA005b99a0@w30@@QAEPAHPAXPAH@Z size=55
// RELOC: 0x19 REL32 _FUN_00597460
namespace w30 { struct PushA005b99a0 {
    s32* m_data; int m_size; u32 m_cap;
    s32* Push(void* alloc, s32* item);
}; }
s32* w30::PushA005b99a0::Push(void* alloc, s32* item) {
    if (m_size == (m_cap & 0x3fffffff))
        FUN_00597460(alloc, this, 4);
    s32* dst = &m_data[m_size];
    *dst = *item;
    m_size++;
    return dst;
}

// FUNCTION: SpinTires.exe 0x005b9b60 ?Push4@PushB005b9b60@w30@@QAEPAHPAH@Z size=55
// RELOC: 0x19 REL32 _FUN_00597460
namespace w30 { struct PushB005b9b60 {
    s32* m_data; int m_size; u32 m_cap;
    s32* Push4(s32* item);
}; }
s32* w30::PushB005b9b60::Push4(s32* item) {
    if (m_size == (m_cap & 0x3fffffff))
        FUN_00597460(&w30::g_AN_Allocc9d02c, this, 4);
    s32* dst = &m_data[m_size];
    *dst = *item;
    m_size++;
    return dst;
}

// FUNCTION: SpinTires.exe 0x005b9bc0 ?ReleaseWithAlloc@BV005b9bc0@w30@@QAEXPAX@Z size=58
namespace w30 { struct BV005b9bc0 {
    void* m_data; u32 m_size; u32 m_cap;
    void ReleaseWithAlloc(void* alloc);
}; }
void w30::BV005b9bc0::ReleaseWithAlloc(void* alloc) {
    u32 cap = m_cap; m_size = 0;
    if ((cap & 0x80000000u) == 0) {
        DeallocVtbl28* vt = *(DeallocVtbl28**)alloc;
        vt->m_dealloc(alloc, m_data, (cap & 0x3fffffffu) * 4);
    }
    m_data = 0; m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x005b9d20 @FUN_005b9d20@4 size=61
// RELOC: 0x13 DIR32 _g_W_c9d02c
// RELOC: 0x28 DIR32 _g_W_c9d02c
extern "C" void __fastcall FUN_005b9d20(w30::WCont* self) {
    self->m_count = 0;
    if (!(self->m_flags & 0x80000000)) {
        reinterpret_cast<w30::WAlloc2*>(&w30::g_W_c9d02c)->m4(self->m_data, (self->m_flags & 0x3fffffff) * 4);
    }
    self->m_data = 0; self->m_flags = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x005b9d60 @FUN_005b9d60@4 size=61
// RELOC: 0x13 DIR32 _g_W_c9d02c
// RELOC: 0x28 DIR32 _g_W_c9d02c
extern "C" void __fastcall FUN_005b9d60(w30::WCont* self) {
    self->m_count = 0;
    if (!(self->m_flags & 0x80000000)) {
        reinterpret_cast<w30::WAlloc2*>(&w30::g_W_c9d02c)->m4(self->m_data, (self->m_flags & 0x3fffffff) * 4);
    }
    self->m_data = 0; self->m_flags = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x005bad30 ?F@S65f860_005bad30@w30@@QAEXPBM00@Z size=61
namespace w30 { struct S65f860_005bad30 { float m[4];
    void F(const float* add, const float* a, const float* b); }; }
void w30::S65f860_005bad30::F(const float* add, const float* a, const float* b) {
    for (int i = 0; i < 4; ++i) m[i] = a[i] * b[i] + add[i];
}

// FUNCTION: SpinTires.exe 0x005bad70 ?Madd@Vec4A_005bad70@w30@@QAEXPBU12@0@Z size=55
namespace w30 { struct Vec4A_005bad70 { float m_x, m_y, m_z, m_w;
    void Madd(const Vec4A_005bad70* a, const Vec4A_005bad70* b); }; }
void w30::Vec4A_005bad70::Madd(const Vec4A_005bad70* a, const Vec4A_005bad70* b) {
    m_x += a->m_x * b->m_x; m_y += a->m_y * b->m_y;
    m_z += a->m_z * b->m_z; m_w += a->m_w * b->m_w;
}

// FUNCTION: SpinTires.exe 0x005badb0 ?CopyFrom@Quad4_005badb0@w30@@QAEXPBU12@@Z size=106
namespace w30 { struct Quad { u32 w0, w1, w2, w3; };
struct Quad4_005badb0 { Quad q0, q1, q2, q3;
    void CopyFrom(const Quad4_005badb0* src); }; }
void w30::Quad4_005badb0::CopyFrom(const Quad4_005badb0* src) {
    q0 = src->q0; q1 = src->q1; q2 = src->q2; q3 = src->q3;
}

// FUNCTION: SpinTires.exe 0x005bae20 ?getf@S_00461770_005bae20@w30@@QAEXPAM@Z size=12
namespace w30 { struct S_00461770_005bae20 { u8 m_pad[0xc]; float m_f0c;
    void getf(float* out); }; }
void w30::S_00461770_005bae20::getf(float* out) { *out = m_f0c; }

// FUNCTION: SpinTires.exe 0x005bae30 ?GetA@FloatAt_005bae30@w30@@QBEXPAM@Z size=12
namespace w30 { struct FloatAt_005bae30 { u8 m_pad[0x1c]; float m_value;
    void GetA(float* out) const; }; }
void w30::FloatAt_005bae30::GetA(float* out) const { *out = m_value; }

// FUNCTION: SpinTires.exe 0x005bae40 ?GetB@FloatAt_005bae40@w30@@QBEXPAM@Z size=12
namespace w30 { struct FloatAt_005bae40 { u8 m_pad[0x2c]; float m_value;
    void GetB(float* out) const; }; }
void w30::FloatAt_005bae40::GetB(float* out) const { *out = m_value; }

// FUNCTION: SpinTires.exe 0x005bae50 ?Get@FloatAt_005bae50@w30@@QBEXPAM@Z size=12
namespace w30 { struct FloatAt_005bae50 { u8 m_pad[0x3c]; float m_value;
    void Get(float* out) const; }; }
void w30::FloatAt_005bae50::Get(float* out) const { *out = m_value; }

// FUNCTION: SpinTires.exe 0x005baf20 ?setAll@Vec4_005baf20@w30@@QAEXPBM@Z size=28
namespace w30 { struct Vec4_005baf20 { float x, y, z, w;
    void setAll(const float* p); }; }
void w30::Vec4_005baf20::setAll(const float* p) {
    float v = *p; x = v; y = v; z = v; w = v;
}

// FUNCTION: SpinTires.exe 0x005bb4f0 ??0PairA_005bb4f0@w30@@QAE@XZ size=16
namespace w30 { struct PairA_005bb4f0 { s32 m_a; s32 m_b; PairA_005bb4f0(); }; }
w30::PairA_005bb4f0::PairA_005bb4f0() : m_a(0), m_b(0) {}

// FUNCTION: SpinTires.exe 0x005bbe80 ?Sum_610280@Sum04_005bbe80@w30@@QBEHXZ size=6
namespace w30 { struct Sum04_005bbe80 { int m_a; int m_b; int Sum_610280() const; }; }
int w30::Sum04_005bbe80::Sum_610280() const { return m_b + m_a; }

// FUNCTION: SpinTires.exe 0x005bc370 _FUN_005bc370 size=1
extern "C" void FUN_005bc370(void) {}

// FUNCTION: SpinTires.exe 0x005bc390 ?End@EndPtr8_005bc390@w30@@QBEPAEXZ size=10
namespace w30 { struct Elem8_005bc390 { u8 m[8]; };
struct EndPtr8_005bc390 { Elem8_005bc390* m_data; int m_count; u8* End() const; }; }
u8* w30::EndPtr8_005bc390::End() const { return (u8*)&m_data[m_count] - 8; }

// FUNCTION: SpinTires.exe 0x005bc3c0 _FUN_005bc3c0 size=1
extern "C" void FUN_005bc3c0(void) {}

// FUNCTION: SpinTires.exe 0x005bc3d0 _FUN_005bc3d0 size=1
extern "C" void FUN_005bc3d0(void) {}

// FUNCTION: SpinTires.exe 0x005bc430 _FUN_005bc430 size=1
extern "C" void FUN_005bc430(void) {}

// FUNCTION: SpinTires.exe 0x005bc440 _FUN_005bc440@8 size=7
extern "C" int __stdcall FUN_005bc440(int a, int b) { return b; }

// FUNCTION: SpinTires.exe 0x005bc4a0 ?Add@AddElem8_005bc4a0@w30@@QAEPAEH@Z size=20
namespace w30 { struct Elem8_005bc4a0 { u8 m[8]; };
struct AddElem8_005bc4a0 { Elem8_005bc4a0* m_data; int m_count; u8* Add(int v); }; }
u8* w30::AddElem8_005bc4a0::Add(int v) {
    int old = m_count;
    m_count = old + v;
    return (u8*)&m_data[old];
}

// FUNCTION: SpinTires.exe 0x005bc4e0 ?method@RetSelf005bc4e0@w30@@QAEPAU12@H@Z size=14
// RELOC: 0x4 REL32 ?call@Callee005bbf60@w30@@QAEXXZ
namespace w30 { struct RetSelf005bc4e0 { RetSelf005bc4e0* method(int arg); }; }
w30::RetSelf005bc4e0* w30::RetSelf005bc4e0::method(int arg) {
    ((w30::Callee005bbf60*)this)->call();
    return this;
}

// FUNCTION: SpinTires.exe 0x005bc510 ?set@S65b0_005bc510@w30@@QAEXI@Z size=10
namespace w30 { struct S65b0_005bc510 { u8 m_pad[0x1c]; u32 m_1c; void set(u32 v); }; }
void w30::S65b0_005bc510::set(u32 v) { m_1c = v; }

// FUNCTION: SpinTires.exe 0x005bc5c0 _FUN_005bc5c0@8 size=7
extern "C" int __stdcall FUN_005bc5c0(int a, int b) { return b; }

// FUNCTION: SpinTires.exe 0x005bd1b0 @FUN_005bd1b0@4 size=5
// RELOC: 0x1 REL32 @FUN_005c20a0@4
extern "C" void* __fastcall FUN_005bd1b0(void* self) { return FUN_005c20a0(self); }

// FUNCTION: SpinTires.exe 0x005bd1c0 @FUN_005bd1c0@4 size=5
// RELOC: 0x1 REL32 @FUN_005c20a0@4
extern "C" void* __fastcall FUN_005bd1c0(void* self) { return FUN_005c20a0(self); }

// FUNCTION: SpinTires.exe 0x005bd1e0 @FUN_005bd1e0@4 size=3
extern "C" void* __fastcall FUN_005bd1e0(void* self) { return *(void**)self; }

// FUNCTION: SpinTires.exe 0x005bd200 @FUN_005bd200@4 size=3
extern "C" void* __fastcall FUN_005bd200(void* self) { return *(void**)self; }

// FUNCTION: SpinTires.exe 0x005bd210 @FUN_005bd210@4 size=3
extern "C" void* __fastcall FUN_005bd210(void* self) { return *(void**)self; }

// FUNCTION: SpinTires.exe 0x005bd220 @FUN_005bd220@4 size=3
extern "C" void* __fastcall FUN_005bd220(void* self) { return self; }

// FUNCTION: SpinTires.exe 0x005bd230 @FUN_005bd230@4 size=3
extern "C" void* __fastcall FUN_005bd230(void* self) { return self; }

// FUNCTION: SpinTires.exe 0x005bd350 @FUN_005bd350@4 size=3
extern "C" void* __fastcall FUN_005bd350(void* self) { return *(void**)self; }

// FUNCTION: SpinTires.exe 0x005bd360 _FUN_005bd360 size=32
// RELOC: 0x18 REL32 _FUN_005bd240
extern "C" void __cdecl FUN_005bd360(void* a, int n, void* c) {
    if (n > 1) FUN_005bd240(a, 0, n - 1, c);
}

// FUNCTION: SpinTires.exe 0x005bd3d0 _FUN_005bd3d0 size=70
// RELOC: 0x1 DIR32 _g_ExeQ_CBA834
// RELOC: 0x41 REL32 ?Alloc@Shrink005a27d0@w30@@QAEXPAXI@Z
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_005bd3d0(void* p, int count) {
    w30::TlsB2* b = (w30::TlsB2*)TlsGetValue(w30::g_ExeQ_CBA834);
    u32 n = (count * 4 + 0x7f) & ~0x7fu;
    u32 a = (n + 0xf) & ~0xfu;
    if ((int)n > (int)b->m_limit || (u32)((char*)p + a) != b->m_cur || b->m_guard == (u32)p) {
        ((w30::Shrink005a27d0*)b)->Alloc(p, a);
        return;
    }
    b->m_cur = (u32)p;
}

// FUNCTION: SpinTires.exe 0x005bd5c0 _FUN_005bd5c0@12 size=7
extern "C" u32 __stdcall FUN_005bd5c0(u32 a, u32, u32) { return a; }

// FUNCTION: SpinTires.exe 0x005bd6a0 ?Go@TailAdj_005bd6a0@w30@@QAEXXZ size=8
namespace w30 { struct AdjCallee_005bd6a0 { void Method(); };
struct TailAdj_005bd6a0 { u8 m_pad[4]; void Go(); }; }
void w30::TailAdj_005bd6a0::Go() { ((w30::AdjCallee_005bd6a0*)((u8*)this + 4))->Method(); }

// FUNCTION: SpinTires.exe 0x005bd6e0 _FUN_005bd6e0 size=1
extern "C" void FUN_005bd6e0(void) {}

// FUNCTION: SpinTires.exe 0x005bd730 _FUN_005bd730 size=1
extern "C" void FUN_005bd730(void) {}

// FUNCTION: SpinTires.exe 0x005bd830 ?tlsCall005bd830@w30@@YAXH@Z size=28
// RELOC: 0x1 DIR32 g_EM_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
namespace w30 { void __cdecl tlsCall005bd830(int arg); }
void __cdecl w30::tlsCall005bd830(int arg) {
    TlsDispatch* obj = (TlsDispatch*)TlsGetValue(g_EM_TlsIndex);
    obj->m_dispatch->slot1(arg);
}

// FUNCTION: SpinTires.exe 0x005be1b0 ?Set@S4a20_005be1b0@w30@@QAEPAXE@Z size=11
namespace w30 { struct S4a20_005be1b0 { u8 m_c; void* Set(u8 c); }; }
void* w30::S4a20_005be1b0::Set(u8 c) { m_c = c; return this; }

// FUNCTION: SpinTires.exe 0x005be490 ?Set@S451d0_005be490@w30@@QAEX_N@Z size=10
namespace w30 { struct S451d0_005be490 { u8 m_pad[0xc]; bool m_flag; void Set(bool v); }; }
void w30::S451d0_005be490::Set(bool v) { m_flag = v; }

// FUNCTION: SpinTires.exe 0x005be4a0 ?get@ByteOut0cA_005be4a0@w30@@QBEPACPAC@Z size=12
namespace w30 { struct ByteOut0cA_005be4a0 { u8 m_pad[0x0c]; s8 m_0c; s8* get(s8* out) const; }; }
s8* w30::ByteOut0cA_005be4a0::get(s8* out) const { *out = m_0c; return out; }

// FUNCTION: SpinTires.exe 0x005be4b0 ?F@Pass8_005be4b0@w30@@QAEHH@Z size=22
namespace w30 { struct Obj8_005be4b0 {
    virtual void m0(); virtual void m1(); virtual void Slot8(int x);
};
struct Pass8_005be4b0 { u8 m_pad[8]; Obj8_005be4b0* m_obj; int F(int x); }; }
int w30::Pass8_005be4b0::F(int x) { m_obj->Slot8(x); return x; }

// FUNCTION: SpinTires.exe 0x005be880 _FUN_005be880 size=35
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_005be880(void* p) { w30::NotifyTls28(p); }

// FUNCTION: SpinTires.exe 0x005be8b0 ?Construct@Ftor005be8b0@w30@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_005be260@4
// RELOC: 0x10 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
namespace w30 { struct Ftor005be8b0 { void* Construct(bool freeBlock); }; }
void* w30::Ftor005be8b0::Construct(bool freeBlock) {
    FUN_005be260(this);
    if (freeBlock & 1) w30::FreeTlsFlag28(this);
    return this;
}

// FUNCTION: SpinTires.exe 0x005be900 @FUN_005be900@4 size=3
extern "C" void* __fastcall FUN_005be900(void* self) { return *(void**)self; }

// FUNCTION: SpinTires.exe 0x005beb60 ?Push4@PushB005beb60@w30@@QAEPAHPAH@Z size=55
// RELOC: 0x19 REL32 _FUN_00597460
namespace w30 { struct PushB005beb60 {
    s32* m_data; int m_size; u32 m_cap;
    s32* Push4(s32* item);
}; }
s32* w30::PushB005beb60::Push4(s32* item) {
    if (m_size == (m_cap & 0x3fffffff))
        FUN_00597460((void*)0x00c9d034, this, 4);
    s32* dst = &m_data[m_size];
    *dst = *item;
    m_size++;
    return dst;
}

// FUNCTION: SpinTires.exe 0x005bebc0 _FUN_005bebc0 size=1
extern "C" void FUN_005bebc0(void) {}

// FUNCTION: SpinTires.exe 0x005bebd0 _FUN_005bebd0 size=1
extern "C" void FUN_005bebd0(void) {}

// FUNCTION: SpinTires.exe 0x005bec10 @FUN_005bec10@4 size=3
extern "C" void* __fastcall FUN_005bec10(void* self) { return *(void**)self; }

// FUNCTION: SpinTires.exe 0x005bec50 _FUN_005bec50 size=1
extern "C" void FUN_005bec50(void) {}

// FUNCTION: SpinTires.exe 0x005bec60 _FUN_005bec60 size=1
extern "C" void FUN_005bec60(void) {}

// FUNCTION: SpinTires.exe 0x005bec90 _FUN_005bec90 size=1
extern "C" void FUN_005bec90(void) {}

// FUNCTION: SpinTires.exe 0x005beca0 _FUN_005beca0 size=1
extern "C" void FUN_005beca0(void) {}

// FUNCTION: SpinTires.exe 0x005bed00 @FUN_005bed00@4 size=3
extern "C" void* __fastcall FUN_005bed00(void* self) { return *(void**)self; }

// FUNCTION: SpinTires.exe 0x005bed10 ?CheckClear@NegF_005bed10@w30@@QBEPA_NPA_N@Z size=19
namespace w30 { struct NegF_005bed10 { u32 m_pad; u32 m_flags;
    bool* CheckClear(bool* result) const; }; }
bool* w30::NegF_005bed10::CheckClear(bool* result) const {
    int v = m_flags & 0x80000000;
    *result = v == 0;
    return result;
}

// FUNCTION: SpinTires.exe 0x005bed60 _FUN_005bed60 size=1
extern "C" void FUN_005bed60(void) {}

// FUNCTION: SpinTires.exe 0x005bed70 _FUN_005bed70 size=1
extern "C" void FUN_005bed70(void) {}

// FUNCTION: SpinTires.exe 0x005bed80 _FUN_005bed80 size=1
extern "C" void FUN_005bed80(void) {}

// FUNCTION: SpinTires.exe 0x005bed90 ?GetA@SIdx_005bed90@w30@@QBEHH@Z size=12
namespace w30 { struct Pair8_005bed90 { int m_a; int m_b; };
struct SIdx_005bed90 { Pair8_005bed90* m_first; int GetA(int index) const; }; }
int w30::SIdx_005bed90::GetA(int index) const { return m_first[index].m_a; }

// FUNCTION: SpinTires.exe 0x005beda0 ?GetB@SIdx_005beda0@w30@@QBEHH@Z size=13
namespace w30 { struct Pair8_005beda0 { int m_a; int m_b; };
struct SIdx_005beda0 { Pair8_005beda0* m_first; int GetB(int index) const; }; }
int w30::SIdx_005beda0::GetB(int index) const { return m_first[index].m_b; }

// FUNCTION: SpinTires.exe 0x005bedb0 ?SetValue@RecordArray_005bedb0@w30@@QAEXHH@Z size=17
namespace w30 { struct RecVal_005bedb0 { int m_pad; int m_value; };
struct RecordArray_005bedb0 { RecVal_005bedb0* m_data; void SetValue(int index, int value); }; }
void w30::RecordArray_005bedb0::SetValue(int index, int value) { m_data[index].m_value = value; }

// FUNCTION: SpinTires.exe 0x005bedd0 ?Size@Size8_005bedd0@w30@@QAEHXZ size=11
namespace w30 { struct Size8_005bedd0 { u8 m_pad[8]; int m_n; int Size(); }; }
int w30::Size8_005bedd0::Size() { return 8 + m_n * 8; }

// FUNCTION: SpinTires.exe 0x005bee50 _FUN_005bee50 size=1
extern "C" void FUN_005bee50(void) {}

// FUNCTION: SpinTires.exe 0x005beee0 ?Size@Count8B_005beee0@w30@@QAEHXZ size=8
namespace w30 { struct Count8B_005beee0 { u8 m_pad[8]; int m_count; int Size(); }; }
int w30::Count8B_005beee0::Size() { return (m_count + 1) << 4; }

// FUNCTION: SpinTires.exe 0x005bef10 ?RoundCap16_005bef10@exe_h@@YAHH@Z size=26
namespace exe_h { s32 RoundCap16_005bef10(s32 n) {
    s32 c = n * 2; s32 cap = 8;
    while (cap < c) cap *= 2;
    return cap << 4;
} }

// FUNCTION: SpinTires.exe 0x005bef60 ?Hash2_005bef60@exe_h@@YAIII@Z size=18
namespace exe_h { unsigned Hash2_005bef60(unsigned a, unsigned b) { return ((a >> 4) * 0x9e3779b1) & b; } }

// FUNCTION: SpinTires.exe 0x005bef80 ?SetNegT_005bef80@w30@@YAXPAH@Z size=11
namespace w30 { void SetNegT_005bef80(int* p); }
void w30::SetNegT_005bef80(int* p) { *p = -1; }

// FUNCTION: SpinTires.exe 0x005bef90 _FUN_005bef90 size=14
extern "C" bool __cdecl FUN_005bef90(int a, int b) { return a == b; }

// FUNCTION: SpinTires.exe 0x005befa0 ?Hash3_005befa0@exe_h@@YAIIII@Z size=18
namespace exe_h { unsigned Hash3_005befa0(unsigned a, unsigned b, unsigned c) { return ((a >> 4) * 0x9e3779b1) & c; } }

// FUNCTION: SpinTires.exe 0x005befc0 ?Clear2_005befc0@exe_h@@YAXPAH@Z size=18
namespace exe_h { void Clear2_005befc0(int* p) { p[0] = -1; p[1] = -1; } }

// FUNCTION: SpinTires.exe 0x005bf000 ?EqualInts_005bf000@w30@@YA_NHHHH@Z size=29
namespace w30 { bool EqualInts_005bf000(s32 x1, s32 y1, s32 x2, s32 y2); }
bool w30::EqualInts_005bf000(s32 x1, s32 y1, s32 x2, s32 y2) { return x1 == x2 && y1 == y2; }

// FUNCTION: SpinTires.exe 0x005bf030 ?CheckClear@NegF_005bf030@w30@@QBEPA_NPA_N@Z size=19
namespace w30 { struct NegF_005bf030 { u32 m_pad; u32 m_flags;
    bool* CheckClear(bool* result) const; }; }
bool* w30::NegF_005bf030::CheckClear(bool* result) const {
    int v = m_flags & 0x80000000;
    *result = v == 0;
    return result;
}

// FUNCTION: SpinTires.exe 0x005bf930 ?tlsCall005bf930@w30@@YAXH@Z size=28
// RELOC: 0x1 DIR32 g_EM_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
namespace w30 { void __cdecl tlsCall005bf930(int arg); }
void __cdecl w30::tlsCall005bf930(int arg) {
    TlsDispatch* obj = (TlsDispatch*)TlsGetValue(g_EM_TlsIndex);
    obj->m_dispatch->slot1(arg);
}

// FUNCTION: SpinTires.exe 0x005bf950 _FUN_005bf950 size=36
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
// RELOC: 0xa DIR32 _g_EJ_00CBA834
extern "C" void __cdecl FUN_005bf950(void* p) { w30::ExeJFreeIf<0x0c>(p); }

// FUNCTION: SpinTires.exe 0x005bf980 ?Check_8e73a0@Limit8_005bf980@w30@@QAEPAXPA_NH@Z size=29
// RELOC: 0x9 REL32 ?FUN_005bf0f0@Call_005bf0f0@w30@@QAEHH@Z
namespace w30 { struct Call_005bf0f0 { int FUN_005bf0f0(int a); };
struct Limit8_005bf980 { u8 m_pad[8]; int m_8;
    void* Check_8e73a0(bool* out, s32 a); }; }
void* w30::Limit8_005bf980::Check_8e73a0(bool* out, s32 a) {
    s32 r = ((Call_005bf0f0*)this)->FUN_005bf0f0(a);
    *out = (r <= m_8);
    return out;
}

// FUNCTION: SpinTires.exe 0x005bf9a0 ?tlsCall005bf9a0@w30@@YAXH@Z size=28
// RELOC: 0x1 DIR32 g_EM_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
namespace w30 { void __cdecl tlsCall005bf9a0(int arg); }
void __cdecl w30::tlsCall005bf9a0(int arg) {
    TlsDispatch* obj = (TlsDispatch*)TlsGetValue(g_EM_TlsIndex);
    obj->m_dispatch->slot1(arg);
}

// FUNCTION: SpinTires.exe 0x005bf9c0 _FUN_005bf9c0 size=36
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
// RELOC: 0xa DIR32 _g_EJ_00CBA834
extern "C" void __cdecl FUN_005bf9c0(void* p) { w30::ExeJFreeIf<0x0c>(p); }

// FUNCTION: SpinTires.exe 0x005bf9f0 ?tlsCall005bf9f0@w30@@YAXH@Z size=28
// RELOC: 0x1 DIR32 g_EM_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
namespace w30 { void __cdecl tlsCall005bf9f0(int arg); }
void __cdecl w30::tlsCall005bf9f0(int arg) {
    TlsDispatch* obj = (TlsDispatch*)TlsGetValue(g_EM_TlsIndex);
    obj->m_dispatch->slot1(arg);
}

// FUNCTION: SpinTires.exe 0x005bfa10 _FUN_005bfa10 size=36
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
// RELOC: 0xa DIR32 _g_EJ_00CBA834
extern "C" void __cdecl FUN_005bfa10(void* p) { w30::ExeJFreeIf<0x0c>(p); }

// FUNCTION: SpinTires.exe 0x005bfa40 ?Check_8e7370@Limit8C_005bfa40@w30@@QAEXPA_NHH@Z size=36
// RELOC: 0x10 REL32 ?FUN_005bf530@Call_005bf530@w30@@QAEHHH@Z
namespace w30 { struct Call_005bf530 { int FUN_005bf530(int a, int b); };
struct Limit8C_005bfa40 { u8 m_pad[8]; int m_8;
    void Check_8e7370(bool* out, s32 a, s32 b); }; }
void w30::Limit8C_005bfa40::Check_8e7370(bool* out, s32 a, s32 b) {
    s32 r = ((Call_005bf530*)this)->FUN_005bf530(a, b);
    *out = (r <= m_8);
}

// FUNCTION: SpinTires.exe 0x005bfa70 ?tlsCall005bfa70@w30@@YAXH@Z size=28
// RELOC: 0x1 DIR32 g_EM_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
namespace w30 { void __cdecl tlsCall005bfa70(int arg); }
void __cdecl w30::tlsCall005bfa70(int arg) {
    TlsDispatch* obj = (TlsDispatch*)TlsGetValue(g_EM_TlsIndex);
    obj->m_dispatch->slot1(arg);
}

// FUNCTION: SpinTires.exe 0x005bfa90 _FUN_005bfa90 size=36
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
// RELOC: 0xa DIR32 _g_EJ_00CBA834
extern "C" void __cdecl FUN_005bfa90(void* p) { w30::ExeJFreeIf<0x0c>(p); }

// FUNCTION: SpinTires.exe 0x005bfac0 _FUN_005bfac0 size=11
// RELOC: 0x1 DIR32 _g_AN_Allocc9d034
// RELOC: 0x6 REL32 _FUN_005bf7d0@4
extern "C" void __stdcall FUN_005bf7d0(void* a);
extern "C" void __cdecl FUN_005bfac0(void) { FUN_005bf7d0((void*)&w30::g_AN_Allocc9d034); }

// FUNCTION: SpinTires.exe 0x005bfb00 ?Fwd@Chain_005bfb00@w30@@QAEPAU12@HH@Z size=26
// RELOC: 0x10 REL32 ?Call_005bf330@Target_005bf330@w30@@QAEHHH@Z
namespace w30 { struct Target_005bf330 { int Call_005bf330(int a, int b); };
struct Chain_005bfb00 { Chain_005bfb00* Fwd(s32 a, s32 b); }; }
w30::Chain_005bfb00* w30::Chain_005bfb00::Fwd(s32 a, s32 b) {
    ((w30::Target_005bf330*)this)->Call_005bf330(a, b);
    return this;
}

// FUNCTION: SpinTires.exe 0x005bfc40 ?Fwd@Chain_005bfc40@w30@@QAEPAU12@HH@Z size=26
// RELOC: 0x10 REL32 ?Call_005bf810@Target_005bf810@w30@@QAEHHH@Z
namespace w30 { struct Target_005bf810 { int Call_005bf810(int a, int b); };
struct Chain_005bfc40 { Chain_005bfc40* Fwd(s32 a, s32 b); }; }
w30::Chain_005bfc40* w30::Chain_005bfc40::Fwd(s32 a, s32 b) {
    ((w30::Target_005bf810*)this)->Call_005bf810(a, b);
    return this;
}

// FUNCTION: SpinTires.exe 0x005bfdf0 ?Call@WrapA005bfdf0@w30@@QAEXII@Z size=23
// RELOC: 0x10 REL32 ?Grow@Grow_005bfb80@w30@@QAEXPAXII@Z
// RELOC: 0xb DIR32 _g_exe_r_alloc
namespace w30 { struct WrapA005bfdf0 { void Call(u32 a, u32 b); }; }
void w30::WrapA005bfdf0::Call(u32 a, u32 b) {
    ((Grow_005bfb80*)this)->Grow(&g_exe_r_alloc, a, b);
}

// FUNCTION: SpinTires.exe 0x005bfe10 ?Fwd@Chain_005bfe10@w30@@QAEPAU12@HH@Z size=26
// RELOC: 0x10 REL32 ?Call_005bfc40@Target_005bfc40@w30@@QAEHHH@Z
namespace w30 { struct Target_005bfc40 { int Call_005bfc40(int a, int b); };
struct Chain_005bfe10 { Chain_005bfe10* Fwd(s32 a, s32 b); }; }
w30::Chain_005bfe10* w30::Chain_005bfe10::Fwd(s32 a, s32 b) {
    ((w30::Target_005bfc40*)this)->Call_005bfc40(a, b);
    return this;
}

// FUNCTION: SpinTires.exe 0x005bfe90 _FUN_005bfe90@4 size=18
// RELOC: 0xb REL32 _FUN_005bfd90@8
extern "C" void __stdcall FUN_005bfd90(void* a, int n);
extern "C" void __stdcall FUN_005bfe90(int n) { FUN_005bfd90((void*)0x00c9d034, n); }

// FUNCTION: SpinTires.exe 0x005bfeb0 ?Init@Init48_005bfeb0@w30@@QAEPAU12@H@Z size=48
// RELOC: 0x21 DIR32 _g_AN_Allocc9d034
// RELOC: 0x26 REL32 _FUN_005bfd90@8
extern "C" void __stdcall FUN_005bfd90(void* a, int n);
namespace w30 { struct Init48_005bfeb0 {
    void* m_0; void* m_4; int m_8;
    Init48_005bfeb0* Init(s32 n);
}; }
w30::Init48_005bfeb0* w30::Init48_005bfeb0::Init(s32 n) {
    m_0 = 0; m_4 = 0; m_8 = -1;
    if (n) FUN_005bfd90(&g_AN_Allocc9d034, n);
    return this;
}

// === WAVE 30 TWIN HARVEST END ===
// === WAVE 30 SKIPPED CANDIDATES ===
// Wave 30 skipped twin candidates (wall class, first differing instruction vs template).
// 0x005a0f90 (25B, template 0x005dd180) -- inline/call-set (macro/template twin: normalized instruction stream identical; REL32 displacement to sibling callee differs); first diff: 0x0c: je 0x5a0fa6
// 0x005a1aa0 (48B, template 0x00621b50) -- inline/call-set (macro/template twin: normalized instruction stream identical; REL32 displacement to sibling callee differs); first diff: 0x0e: jne 0x5a1ac0
// 0x005a1d60 (33B, template 0x00652890) -- inline/call-set (macro/template twin: normalized instruction stream identical; REL32 displacement to sibling callee differs); first diff: no differing instruction after REL32 masking
// 0x005a2c80 (51B, template 0x0059d9d0) -- inline/call-set (macro/template twin: normalized instruction stream identical; REL32 displacement to sibling callee differs); first diff: 0x0e: jne 0x5a2ca0
// 0x005a3660 (5B, template 0x00467d30) -- inline/call-set (IAT/jmp thunk run, not a standalone function); first diff: 0x00: jmp <MSVCR90.DLL import thunk> vs template 0x00467d30 jmp <local function>
// 0x005a36e0 (5B, template 0x00467d30) -- inline/call-set (IAT/jmp thunk run, not a standalone function); first diff: 0x00: jmp <MSVCR90.DLL import thunk> vs template 0x00467d30 jmp <local function>
// 0x005a3800 (21B, template 0x00a20640) -- inline/call-set (macro/template twin: normalized instruction stream identical; REL32 displacement to sibling callee differs); first diff: 0x0c: calll 0x59470e
// 0x005a3840 (5B, template 0x00467d30) -- inline/call-set (IAT/jmp thunk run, not a standalone function); first diff: 0x00: jmp <MSVCR90.DLL import thunk> vs template 0x00467d30 jmp <local function>
// 0x005a3850 (5B, template 0x00467d30) -- inline/call-set (IAT/jmp thunk run, not a standalone function); first diff: 0x00: jmp <MSVCR90.DLL import thunk> vs template 0x00467d30 jmp <local function>
// 0x005a3860 (5B, template 0x00467d30) -- inline/call-set (IAT/jmp thunk run, not a standalone function); first diff: 0x00: jmp <MSVCR90.DLL import thunk> vs template 0x00467d30 jmp <local function>
// 0x005a3970 (5B, template 0x00467d30) -- inline/call-set (IAT/jmp thunk run, not a standalone function); first diff: 0x00: jmp <MSVCR90.DLL import thunk> vs template 0x00467d30 jmp <local function>
// 0x005a3980 (5B, template 0x00467d30) -- inline/call-set (IAT/jmp thunk run, not a standalone function); first diff: 0x00: jmp <MSVCR90.DLL import thunk> vs template 0x00467d30 jmp <local function>
// 0x005a3990 (5B, template 0x00467d30) -- inline/call-set (IAT/jmp thunk run, not a standalone function); first diff: 0x00: jmp <MSVCR90.DLL import thunk> vs template 0x00467d30 jmp <local function>
// 0x005b2920 (52B, template 0x0065fe20) -- inline/call-set (macro/template twin: normalized instruction stream identical; REL32 displacement to sibling callee differs); first diff: no differing instruction after REL32 masking
// 0x005b2f70 (42B, template 0x0078ede0) -- inline/call-set (macro/template twin: normalized instruction stream identical; REL32 displacement to sibling callee differs); first diff: 0x0f: jge 0x5b2f95
// 0x005b30f0 (53B, template 0x00719230) -- inline/call-set (macro/template twin: normalized instruction stream identical; REL32 displacement to sibling callee differs); first diff: 0x12: jge 0x5b311d
// 0x005b32b0 (30B, template 0x006d6bc0) -- inline/call-set (macro/template twin: normalized instruction stream identical; REL32 displacement to sibling callee differs); first diff: no differing instruction after REL32 masking
// 0x005b3500 (49B, template 0x006e2bd0) -- inline/call-set (macro/template twin: normalized instruction stream identical; REL32 displacement to sibling callee differs); first diff: 0x0e: jge 0x5b352c
// 0x005b3680 (42B, template 0x00620610) -- inline/call-set (macro/template twin: normalized instruction stream identical; REL32 displacement to sibling callee differs); first diff: 0x0f: jge 0x5b36a5
// 0x005b3770 (53B, template 0x00719430) -- inline/call-set (macro/template twin: normalized instruction stream identical; REL32 displacement to sibling callee differs); first diff: 0x12: jge 0x5b379d
// 0x005b37b0 (49B, template 0x008ad8b0) -- inline/call-set (macro/template twin: normalized instruction stream identical; REL32 displacement to sibling callee differs); first diff: 0x0e: jge 0x5b37dc
// 0x005b3900 (74B, template 0x00904a30) -- inline/call-set (macro/template twin: normalized instruction stream identical; REL32 displacement to sibling callee differs); first diff: 0x0e: jne 0x5b3920
// 0x005b3b90 (60B, template 0x005c9ee0) -- inline/call-set (macro/template twin: normalized instruction stream identical; REL32 displacement to sibling callee differs); first diff: 0x0f: js 0x5b3bbb
// 0x005b3cd0 (74B, template 0x00904ac0) -- inline/call-set (macro/template twin: normalized instruction stream identical; REL32 displacement to sibling callee differs); first diff: 0x0e: jne 0x5b3cf0
// 0x005b4160 (105B, template 0x007e27f0) -- inline/call-set (macro/template twin: normalized instruction stream identical; REL32 displacement to sibling callee differs); first diff: 0x1b: je 0x5b41b4
// 0x005b41d0 (143B, template 0x007e2860) -- inline/call-set (macro/template twin: normalized instruction stream identical; REL32 displacement to sibling callee differs); first diff: 0x09: jne 0x5b41e2
// 0x005b64b0 (28B, template 0x005c5d50) -- inline/call-set (macro/template twin: normalized instruction stream identical; REL32 displacement to sibling callee differs); first diff: 0x0a: je 0x5b64c3
// 0x005b64d0 (22B, template 0x005c43e0) -- inline/call-set (macro/template twin: normalized instruction stream identical; REL32 displacement to sibling callee differs); first diff: 0x07: je 0x5b64de
// 0x005b6810 (61B, template 0x00618310) -- inline/call-set (macro/template twin: normalized instruction stream identical; REL32 displacement to sibling callee differs); first diff: 0x0f: js 0x5b683c
// 0x005b71c0 (36B, template 0x00613860) -- inline/call-set (macro/template twin: normalized instruction stream identical; REL32 displacement to sibling callee differs); first diff: 0x07: je 0x5b71e2
// 0x005b7290 (50B, template 0x00638c50) -- inline/call-set (macro/template twin: normalized instruction stream identical; REL32 displacement to sibling callee differs); first diff: 0x03: calll 0x5c1b40
// 0x005b75f0 (49B, template 0x005cde70) -- inline/call-set (macro/template twin: normalized instruction stream identical; REL32 displacement to sibling callee differs); first diff: 0x03: calll 0x5b7570
// 0x005b7a10 (5B, template 0x00467d30) -- inline/call-set (IAT/jmp thunk run, not a standalone function); first diff: 0x00: jmp <MSVCR90.DLL import thunk> vs template 0x00467d30 jmp <local function>
// 0x005b7a20 (5B, template 0x00467d30) -- inline/call-set (IAT/jmp thunk run, not a standalone function); first diff: 0x00: jmp <MSVCR90.DLL import thunk> vs template 0x00467d30 jmp <local function>


// Wave 31: all scan2 twin candidates in 0x005a..0x005b are the W30-documented
// skips (IAT/jmp thunk runs and REL32 callee-divergent twin sites); no new claims.

// ---------------------------------------------------------------------------
// Wave 38: exact shape twins pinned from the target instruction streams.
// ---------------------------------------------------------------------------

namespace exe_a {
struct TlsVtable28;
struct TlsObj28 { TlsVtable28* m_vt; };
DECOMP_OFFSET_ASSERT(TlsObj28, m_vt, 0x00);
struct TlsVtable28 {
    u8 m_pad00[4];  // +0x00..+0x03
    void (__thiscall TlsObj28::*m_set)(short);        // +0x04
    void (__thiscall TlsObj28::*m_notify)(void*, u16); // +0x08
};
DECOMP_OFFSET_ASSERT(TlsVtable28, m_notify, 0x08);
struct TlsContext28 {
    u8 m_pad00[0x2c];  // +0x00..+0x2B
    TlsObj28* m_obj;   // +0x2C
};
DECOMP_OFFSET_ASSERT(TlsContext28, m_obj, 0x2c);
inline void NotifyTls28(void* p) {
    TlsContext28* ctx = (TlsContext28*)TlsGetValue(g_exe_00cba834);
    TlsObj28* obj = ctx->m_obj;
    (obj->*obj->m_vt->m_notify)(p, *(u16*)((char*)p + 4));
}
}

// FUNCTION: SpinTires.exe 0x005a0330 _FUN_005a0330 size=35
// RELOC: 0x01 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x09 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_005a0330(void* p) { exe_a::NotifyTls28(p); }

// FUNCTION: SpinTires.exe 0x005a0df0 _FUN_005a0df0 size=13
// RELOC: 0x01 DIR32 _g_exe_00cba834
// RELOC: 0x08 DIR32 __imp__TlsFree@4
extern "C" void FUN_005a0df0() { TlsFree(g_exe_00cba834); }

namespace exe_a {
struct TlsKey28 { unsigned long m_key; void* Get() const; };
DECOMP_OFFSET_ASSERT(TlsKey28, m_key, 0x00);
}
// FUNCTION: SpinTires.exe 0x005aba20 ?Get@TlsKey28@exe_a@@QBEPAXXZ size=10
// RELOC: 0x05 DIR32 __imp__CloseHandle@4
void* exe_a::TlsKey28::Get() const { return (void*)CloseHandle((HANDLE)m_key); }

namespace exe_y {
struct CountList {
    Record8* m_data;  // +0x00
    int m_pad04;      // +0x04
    int m_count;      // +0x08
    int Count() const;
};
DECOMP_OFFSET_ASSERT(CountList, m_count, 0x08);
}
// FUNCTION: SpinTires.exe 0x005b3090 ?Count@CountList@exe_y@@QBEHXZ size=30
int exe_y::CountList::Count() const {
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

// FUNCTION: SpinTires.exe 0x005b3810 @FUN_005b3810@4 size=30
extern "C" int __fastcall FUN_005b3810(exe_y::CountList* self) { return self->Count(); }

// Sentinel-count twins in the mid band (stride 12 / stride 8, 30 B each).
namespace exe_n {
struct Sentinel12 { s32 m_key; s32 m_1; s32 m_2; };
struct CountView12 {
    u8* m_0;
    s32 m_4;
    s32 m_8;
    s32 Count() const;
};
DECOMP_OFFSET_ASSERT(CountView12, m_8, 0x08);
}
// FUNCTION: SpinTires.exe 0x005b7ca0 ?Count@CountView12@exe_n@@QBEHXZ size=30
int exe_n::CountView12::Count() const {
    int n = m_8;
    int i = 0;
    if (n >= 0) {
        Sentinel12* p = (Sentinel12*)m_0;
        do {
            if (p->m_key != -1)
                break;
            ++i;
            ++p;
        } while (i <= n);
    }
    return i;
}

namespace exe_n {
struct Record8b { s32 m_key; s32 m_pad; };
struct CountList8 {
    Record8b* m_data;
    int m_pad04;
    int m_count;
    int Count() const;
};
DECOMP_OFFSET_ASSERT(CountList8, m_count, 0x08);
}
// FUNCTION: SpinTires.exe 0x00652fe0 ?Count@CountList8@exe_n@@QBEHXZ size=30
int exe_n::CountList8::Count() const {
    int n = 0;
    if (m_count >= 0) {
        Record8b* p = m_data;
        do {
            if (p->m_key != -1)
                break;
            ++n;
            ++p;
        } while (n <= m_count);
    }
    return n;
}

// Family: constant return (`mov eax, imm32; ret`, 6 B sites).
// FUNCTION: SpinTires.exe 0x005b6e00 _FUN_005b6e00 size=6
extern "C" __declspec(noinline) u32 __cdecl FUN_005b6e00(void) { return 0xcc0c68u; }
// FUNCTION: SpinTires.exe 0x005b74a0 _FUN_005b74a0 size=6
extern "C" __declspec(noinline) u32 __cdecl FUN_005b74a0(void) { return 0xcc0cd4u; }
// FUNCTION: SpinTires.exe 0x005b7950 _FUN_005b7950 size=6
extern "C" __declspec(noinline) u32 __cdecl FUN_005b7950(void) { return 0xcc0c98u; }

// TLS dispatch with +0x30 dispatch pointer and constant tag (39 B).
// FUNCTION: SpinTires.exe 0x005b2c40 _FUN_005b2c40 size=39
// RELOC: 0x0a DIR32 g_EM_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_005b2c40(exe_m::SomeObj* p) { w38::tlsCallQ<0x88, 0x30>(p); }
// FUNCTION: SpinTires.exe 0x005bd850 _FUN_005bd850 size=36
// RELOC: 0x0a DIR32 g_EM_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_005bd850(exe_m::SomeObj* p) { w38::tlsCallQ<0x3c, 0x2c>(p); }

// Wave 38b new skip ledger (mid-band candidates not claimed):
// - 0x005a3b50, 0x005a3b70 (30 B, tpl 0x006d6bc0): inline/call-set; first diff
//   0x0d: immediate/REL32 callee divergence against the template byte stream.
// - 0x005a3ca0 (37 B, tpl 0x00618ac0), 0x005b3b20 (39 B, tpl 0x007097f0),
//   0x005b2c20 (28 B, tpl 0x00524f30), 0x005a08a0 (49 B, tpl 0x008236b0):
//   inline/call-set (sibling-callee REL32 divergence); first differing
//   instruction is the call/jcc at +0x0a..+0x15.
// - 0x005b32d0, 0x005bd390 (58 B, tpl 0x006163f0, 65.5%): LTCG-ABI; first
//   diff 0x03: register assignment in the outlined callee prologue.
// - 99 x 6 B IAT jmp thunks at 0x00593f9a..0x00594978: skipped as an IAT/jmp
//   thunk run (ff 25 <import>), not standalone functions.

// Vtable installers with the +0x06 init word (18 B each).
#define W38N_VT_CTOR(name, vt)                                            \
    struct name {                                                         \
        void* m_vtbl;                                                     \
        u16 m_pad4;                                                       \
        u16 m_flags;                                                      \
        name();                                                           \
    };                                                                    \
    DECOMP_OFFSET_ASSERT(name, m_flags, 0x06);                            \
    name::name() { m_flags = 1; m_vtbl = (void*)(vt); }

namespace exe_n {
// FUNCTION: SpinTires.exe 0x005a0db0 ??0Vt_5a0db0@exe_n@@QAE@XZ size=18
W38N_VT_CTOR(Vt_5a0db0, 0x00befc74);
// FUNCTION: SpinTires.exe 0x005a0e30 ??0Vt_5a0e30@exe_n@@QAE@XZ size=18
W38N_VT_CTOR(Vt_5a0e30, 0x00befc8c);
// FUNCTION: SpinTires.exe 0x005a0ef0 ??0Vt_5a0ef0@exe_n@@QAE@XZ size=18
W38N_VT_CTOR(Vt_5a0ef0, 0x00befcd4);
// FUNCTION: SpinTires.exe 0x005a1970 ??0Vt_5a1970@exe_n@@QAE@XZ size=18
W38N_VT_CTOR(Vt_5a1970, 0x00befcf8);
// FUNCTION: SpinTires.exe 0x005aca20 ??0Vt_5aca20@exe_n@@QAE@XZ size=18
W38N_VT_CTOR(Vt_5aca20, 0x00bf03ac);
// FUNCTION: SpinTires.exe 0x005b4fc0 ??0Vt_5b4fc0@exe_n@@QAE@XZ size=18
W38N_VT_CTOR(Vt_5b4fc0, 0x00bf0de4);
// FUNCTION: SpinTires.exe 0x005b5600 ??0Vt_5b5600@exe_n@@QAE@XZ size=18
W38N_VT_CTOR(Vt_5b5600, 0x00bf0e80);
} // namespace exe_n
#undef W38N_VT_CTOR

// Item-array destruction loop (38 B).
extern "C" void __fastcall FUN_005ad240(void*);
// FUNCTION: SpinTires.exe 0x005b3460 _Destroy_5b3460 size=38
// RELOC: 0x17 REL32 @FUN_005ad240@4
extern "C" void __cdecl Destroy_5b3460(W38Item<0x24>* p, int n) { W38_DESTROY_ITEMS(FUN_005ad240); }

// TLS allocator release (33 B).
// FUNCTION: SpinTires.exe 0x005a1de0 _FUN_005a1de0 size=33
// RELOC: 0x01 DIR32 _g_O_TlsIndex
// RELOC: 0x08 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_005a1de0(void* a, void* b) { W38_TlsRelease<0x30, 0x10>(a, b); }

// Dynamic array destruction through the 0x00c9d030 allocator (57 B each).
extern "C" u32 g_N_Alloc_c9d030;
struct W38AllocDealloc {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(void* p, u32 size);
    virtual void Slot3();
    virtual void Deallocate(void* p, u32 size);  // +0x10
};
#define W38N_DYNARR_DESTROY(name)                                                 \
    struct name {                                                                 \
        void* m_data;                                                             \
        s32 m_size;                                                               \
        u32 m_cap;                                                                \
        void destroy();                                                           \
    };                                                                            \
    DECOMP_OFFSET_ASSERT(name, m_cap, 0x08);                                      \
    void name::destroy() {                                                        \
        s32 capacity = (s32)m_cap;                                                \
        m_size = 0;                                                               \
        if ((capacity & 0x80000000) == 0) {                                       \
            W38AllocDealloc* alloc = (W38AllocDealloc*)&g_N_Alloc_c9d030;         \
            alloc->Deallocate(m_data, capacity & 0x3fffffff);                     \
        }                                                                         \
        m_data = 0;                                                               \
        m_cap = 0x80000000u;                                                      \
    }

namespace w38n {
// FUNCTION: SpinTires.exe 0x005b3a30 ?destroy@DynArrN_5b3a30@w38n@@QAEXXZ size=57
// RELOC: 0x13 DIR32 _g_N_Alloc_c9d030
// RELOC: 0x24 DIR32 _g_N_Alloc_c9d030
W38N_DYNARR_DESTROY(DynArrN_5b3a30);
// FUNCTION: SpinTires.exe 0x005b3e00 ?destroy@DynArrN_5b3e00@w38n@@QAEXXZ size=57
// RELOC: 0x13 DIR32 _g_N_Alloc_c9d030
// RELOC: 0x24 DIR32 _g_N_Alloc_c9d030
W38N_DYNARR_DESTROY(DynArrN_5b3e00);
// FUNCTION: SpinTires.exe 0x005b40e0 ?destroy@DynArrN_5b40e0@w38n@@QAEXXZ size=57
// RELOC: 0x13 DIR32 _g_N_Alloc_c9d030
// RELOC: 0x24 DIR32 _g_N_Alloc_c9d030
W38N_DYNARR_DESTROY(DynArrN_5b40e0);
} // namespace w38n
#undef W38N_DYNARR_DESTROY

// Vtable + index initializers (25 B each).
#define W38N_VT_IDX_CTOR(name, vt, idx)                                       \
    struct name {                                                             \
        void* m_vtbl;                                                         \
        u16 m_pad4;                                                           \
        u16 m_flags;                                                          \
        s32 m_index;                                                          \
        name();                                                               \
    };                                                                        \
    DECOMP_OFFSET_ASSERT(name, m_index, 0x08);                                \
    name::name() { m_flags = 1; m_vtbl = (void*)(vt); m_index = (idx); }

namespace exe_n {
// FUNCTION: SpinTires.exe 0x005b5630 ??0VtIdx_5b5630@exe_n@@QAE@XZ size=25
W38N_VT_IDX_CTOR(VtIdx_5b5630, 0x00bf0eb0, 0);
// FUNCTION: SpinTires.exe 0x005b5650 ??0VtIdx_5b5650@exe_n@@QAE@XZ size=25
W38N_VT_IDX_CTOR(VtIdx_5b5650, 0x00bf0ee0, 0);
} // namespace exe_n
#undef W38N_VT_IDX_CTOR

// Descending clear over 112-byte records (48 B).
extern "C" void __fastcall FUN_005ae120(void*);
// FUNCTION: SpinTires.exe 0x005b44e0 ?Clear@?$W38_RefVecArrClear@$0HA@$1?FUN_005ae120@@YIXPAX@Z@@QAEXXZ size=48
// RELOC: 0x19 REL32 @FUN_005ae120@4
template struct W38_RefVecArrClear<112, FUN_005ae120>;

// Reverse destroy of 36-byte records + global allocator release (100 B each).
extern "C" void* __fastcall FUN_00595ad0(void*);
template <int Stride, int Site>
void W38_DestroyRelease<Stride, Site>::F() {
    u8* first = m_first;
    int i = m_count - 1;
    if (i >= 0) {
        for (;;) {
            FUN_00595ad0(first + i * Stride);
            --i;
            if (i < 0) break;
        }
    }
    m_count = 0;
    u32 cap = m_cap;
    if ((cap & 0x80000000u) == 0) {
        W38AllocDealloc* alloc = (W38AllocDealloc*)&exe_o::g_O_alloc0;
        alloc->Deallocate(m_first, (cap & 0x3fffffffu) * Stride);
    }
    m_cap = 0x80000000u;
    m_first = 0;
}
// FUNCTION: SpinTires.exe 0x005b4350 ?F@?$W38_DestroyRelease@$0CE@$00@@QAEXXZ size=100
// RELOC: 0x18 REL32 @FUN_00595ad0@4
// RELOC: 0x49 DIR32 _g_O_alloc0
// RELOC: 0x52 DIR32 _g_O_alloc0
template void W38_DestroyRelease<36, 0>::F();
// FUNCTION: SpinTires.exe 0x005b4470 ?F@?$W38_DestroyRelease@$0CE@$0A@@@QAEXXZ size=100
// RELOC: 0x18 REL32 @FUN_00595ad0@4
// RELOC: 0x49 DIR32 _g_O_alloc0
// RELOC: 0x52 DIR32 _g_O_alloc0
template void W38_DestroyRelease<36, 1>::F();
