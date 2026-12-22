#include "exe/exe_ae.h"
#include <math.h>
#include <string.h>
#include <new>
#include <math.h>

namespace exe_ae {

// FUNCTION: SpinTires.exe 0x007c08e0 ??0ArrayA@exe_ae@@QAE@XZ size=23
ArrayA::ArrayA() : m_data(0), m_count(0), m_capacity(0x80000000u) {}
// FUNCTION: SpinTires.exe 0x007c0960 ?Capacity@ArrayA@exe_ae@@QBEHXZ size=9
int ArrayA::Capacity() const {
    return m_capacity & 0x3fffffffu;
}
// FUNCTION: SpinTires.exe 0x007c0910 ?At@ArrayA@exe_ae@@QAEPAHH@Z size=12
int* ArrayA::At(int i) {
    return m_data + i;
}
// FUNCTION: SpinTires.exe 0x007c0b90 ?Clear@ArrayA@exe_ae@@QAEXXZ size=8
void ArrayA::Clear() {
    m_count = 0;
}
// FUNCTION: SpinTires.exe 0x007c0930 ??0ArrayA@exe_ae@@QAE@HHH@Z size=31
ArrayA::ArrayA(int a, int b, int c)
    : m_data((s32*)a), m_count(b), m_capacity((u32)c | 0x80000000u) {}
// FUNCTION: SpinTires.exe 0x007c0ba0 ?Erase@ArrayA@exe_ae@@QAEXH@Z size=25
void ArrayA::Erase(int i) {
    if (--m_count != i) {
        m_data[i] = m_data[m_count];
    }
}
// FUNCTION: SpinTires.exe 0x007c0c00 ?Push@ArrayA@exe_ae@@QAEPAHABH@Z size=22
int* ArrayA::Push(const int& v) {
    int* slot = m_data + m_count;
    *slot = v;
    ++m_count;
    return slot;
}
// FUNCTION: SpinTires.exe 0x007c0b70 ??0ArrayB@exe_ae@@QAE@XZ size=23
ArrayB::ArrayB() : m_data(0), m_count(0), m_capacity(0x80000000u) {}
// FUNCTION: SpinTires.exe 0x007c0990 ?Capacity@ArrayB@exe_ae@@QBEHXZ size=9
int ArrayB::Capacity() const {
    return m_capacity & 0x3fffffffu;
}
// FUNCTION: SpinTires.exe 0x007c59b0 ?At@ArrayB@exe_ae@@QAEPAHH@Z size=12
int* ArrayB::At(int i) {
    return m_data + i;
}
// FUNCTION: SpinTires.exe 0x007c0e10 ?Clear@ArrayB@exe_ae@@QAEXXZ size=8
void ArrayB::Clear() {
    m_count = 0;
}
// FUNCTION: SpinTires.exe 0x007c0970 ??0ArrayB@exe_ae@@QAE@HHH@Z size=31
ArrayB::ArrayB(int a, int b, int c)
    : m_data((s32*)a), m_count(b), m_capacity((u32)c | 0x80000000u) {}
// FUNCTION: SpinTires.exe 0x007c9a00 ?Erase@ArrayB@exe_ae@@QAEXH@Z size=25
void ArrayB::Erase(int i) {
    if (--m_count != i) {
        m_data[i] = m_data[m_count];
    }
}
// FUNCTION: SpinTires.exe 0x007c5960 ??0ArrayC@exe_ae@@QAE@XZ size=23
ArrayC::ArrayC() : m_data(0), m_count(0), m_capacity(0x80000000u) {}
// FUNCTION: SpinTires.exe 0x007c5a50 ?Capacity@ArrayC@exe_ae@@QBEHXZ size=9
int ArrayC::Capacity() const {
    return m_capacity & 0x3fffffffu;
}
// FUNCTION: SpinTires.exe 0x007cc7d0 ?At@ArrayC@exe_ae@@QAEPAHH@Z size=12
int* ArrayC::At(int i) {
    return m_data + i;
}
// FUNCTION: SpinTires.exe 0x007c0cb0 ??0ArrayC@exe_ae@@QAE@HHH@Z size=31
ArrayC::ArrayC(int a, int b, int c)
    : m_data((s32*)a), m_count(b), m_capacity((u32)c | 0x80000000u) {}
// FUNCTION: SpinTires.exe 0x007cdc00 ?Erase@ArrayC@exe_ae@@QAEXH@Z size=25
void ArrayC::Erase(int i) {
    if (--m_count != i) {
        m_data[i] = m_data[m_count];
    }
}
// FUNCTION: SpinTires.exe 0x007c59d0 ??0ArrayD@exe_ae@@QAE@XZ size=23
ArrayD::ArrayD() : m_data(0), m_count(0), m_capacity(0x80000000u) {}
// FUNCTION: SpinTires.exe 0x007c5ac0 ?Capacity@ArrayD@exe_ae@@QBEHXZ size=9
int ArrayD::Capacity() const {
    return m_capacity & 0x3fffffffu;
}
// FUNCTION: SpinTires.exe 0x007cd920 ?At@ArrayD@exe_ae@@QAEPAHH@Z size=12
int* ArrayD::At(int i) {
    return m_data + i;
}
// FUNCTION: SpinTires.exe 0x007c5da0 ?Clear@ArrayD@exe_ae@@QAEXXZ size=8
void ArrayD::Clear() {
    m_count = 0;
}
// FUNCTION: SpinTires.exe 0x007c0cd0 ??0ArrayD@exe_ae@@QAE@HHH@Z size=31
ArrayD::ArrayD(int a, int b, int c)
    : m_data((s32*)a), m_count(b), m_capacity((u32)c | 0x80000000u) {}
// FUNCTION: SpinTires.exe 0x007cdd10 ?Erase@ArrayD@exe_ae@@QAEXH@Z size=25
void ArrayD::Erase(int i) {
    if (--m_count != i) {
        m_data[i] = m_data[m_count];
    }
}
// FUNCTION: SpinTires.exe 0x007c5cb0 ??0ArrayE@exe_ae@@QAE@XZ size=23
ArrayE::ArrayE() : m_data(0), m_count(0), m_capacity(0x80000000u) {}
// FUNCTION: SpinTires.exe 0x007c97b0 ?Capacity@ArrayE@exe_ae@@QBEHXZ size=9
int ArrayE::Capacity() const {
    return m_capacity & 0x3fffffffu;
}
// FUNCTION: SpinTires.exe 0x007d2a20 ?At@ArrayE@exe_ae@@QAEPAHH@Z size=12
int* ArrayE::At(int i) {
    return m_data + i;
}
// FUNCTION: SpinTires.exe 0x007c5e60 ?Clear@ArrayE@exe_ae@@QAEXXZ size=8
void ArrayE::Clear() {
    m_count = 0;
}
// FUNCTION: SpinTires.exe 0x007cd980 ??0ArrayE@exe_ae@@QAE@HHH@Z size=31
ArrayE::ArrayE(int a, int b, int c)
    : m_data((s32*)a), m_count(b), m_capacity((u32)c | 0x80000000u) {}
// FUNCTION: SpinTires.exe 0x007d5a30 ?Erase@ArrayE@exe_ae@@QAEXH@Z size=25
void ArrayE::Erase(int i) {
    if (--m_count != i) {
        m_data[i] = m_data[m_count];
    }
}
// FUNCTION: SpinTires.exe 0x007c5d00 ??0ArrayF@exe_ae@@QAE@XZ size=23
ArrayF::ArrayF() : m_data(0), m_count(0), m_capacity(0x80000000u) {}
// FUNCTION: SpinTires.exe 0x007cadf0 ?Capacity@ArrayF@exe_ae@@QBEHXZ size=9
int ArrayF::Capacity() const {
    return m_capacity & 0x3fffffffu;
}
// FUNCTION: SpinTires.exe 0x007d2c60 ?At@ArrayF@exe_ae@@QAEPAHH@Z size=12
int* ArrayF::At(int i) {
    return m_data + i;
}
// FUNCTION: SpinTires.exe 0x007cb000 ?Clear@ArrayF@exe_ae@@QAEXXZ size=8
void ArrayF::Clear() {
    m_count = 0;
}
// FUNCTION: SpinTires.exe 0x007cdd70 ??0ArrayF@exe_ae@@QAE@HHH@Z size=31
ArrayF::ArrayF(int a, int b, int c)
    : m_data((s32*)a), m_count(b), m_capacity((u32)c | 0x80000000u) {}
// FUNCTION: SpinTires.exe 0x007d9740 ?Erase@ArrayF@exe_ae@@QAEXH@Z size=25
void ArrayF::Erase(int i) {
    if (--m_count != i) {
        m_data[i] = m_data[m_count];
    }
}
// FUNCTION: SpinTires.exe 0x007caca0 ??0ArrayG@exe_ae@@QAE@XZ size=23
ArrayG::ArrayG() : m_data(0), m_count(0), m_capacity(0x80000000u) {}
// FUNCTION: SpinTires.exe 0x007cae20 ?Capacity@ArrayG@exe_ae@@QBEHXZ size=9
int ArrayG::Capacity() const {
    return m_capacity & 0x3fffffffu;
}
// FUNCTION: SpinTires.exe 0x007d58c0 ?At@ArrayG@exe_ae@@QAEPAHH@Z size=12
int* ArrayG::At(int i) {
    return m_data + i;
}
// FUNCTION: SpinTires.exe 0x007cb990 ?Clear@ArrayG@exe_ae@@QAEXXZ size=8
void ArrayG::Clear() {
    m_count = 0;
}
// FUNCTION: SpinTires.exe 0x007dd1a0 ?Erase@ArrayG@exe_ae@@QAEXH@Z size=25
void ArrayG::Erase(int i) {
    if (--m_count != i) {
        m_data[i] = m_data[m_count];
    }
}
// FUNCTION: SpinTires.exe 0x007cb870 ??0ArrayH@exe_ae@@QAE@XZ size=23
ArrayH::ArrayH() : m_data(0), m_count(0), m_capacity(0x80000000u) {}
// FUNCTION: SpinTires.exe 0x007cae50 ?Capacity@ArrayH@exe_ae@@QBEHXZ size=9
int ArrayH::Capacity() const {
    return m_capacity & 0x3fffffffu;
}
// FUNCTION: SpinTires.exe 0x007d58d0 ?At@ArrayH@exe_ae@@QAEPAHH@Z size=12
int* ArrayH::At(int i) {
    return m_data + i;
}
// FUNCTION: SpinTires.exe 0x007cb9a0 ?Clear@ArrayH@exe_ae@@QAEXXZ size=8
void ArrayH::Clear() {
    m_count = 0;
}
// FUNCTION: SpinTires.exe 0x007dea40 ?Erase@ArrayH@exe_ae@@QAEXH@Z size=25
void ArrayH::Erase(int i) {
    if (--m_count != i) {
        m_data[i] = m_data[m_count];
    }
}
// FUNCTION: SpinTires.exe 0x007cd840 ??0ArrayI@exe_ae@@QAE@XZ size=23
ArrayI::ArrayI() : m_data(0), m_count(0), m_capacity(0x80000000u) {}
// FUNCTION: SpinTires.exe 0x007cae80 ?Capacity@ArrayI@exe_ae@@QBEHXZ size=9
int ArrayI::Capacity() const {
    return m_capacity & 0x3fffffffu;
}
// FUNCTION: SpinTires.exe 0x007d6580 ?At@ArrayI@exe_ae@@QAEPAHH@Z size=12
int* ArrayI::At(int i) {
    return m_data + i;
}
// FUNCTION: SpinTires.exe 0x007cb9b0 ?Clear@ArrayI@exe_ae@@QAEXXZ size=8
void ArrayI::Clear() {
    m_count = 0;
}
// FUNCTION: SpinTires.exe 0x007cd8b0 ??0ArrayJ@exe_ae@@QAE@XZ size=23
ArrayJ::ArrayJ() : m_data(0), m_count(0), m_capacity(0x80000000u) {}
// FUNCTION: SpinTires.exe 0x007caeb0 ?Capacity@ArrayJ@exe_ae@@QBEHXZ size=9
int ArrayJ::Capacity() const {
    return m_capacity & 0x3fffffffu;
}
// FUNCTION: SpinTires.exe 0x007d6590 ?At@ArrayJ@exe_ae@@QAEPAHH@Z size=12
int* ArrayJ::At(int i) {
    return m_data + i;
}
// FUNCTION: SpinTires.exe 0x007cb9c0 ?Clear@ArrayJ@exe_ae@@QAEXXZ size=8
void ArrayJ::Clear() {
    m_count = 0;
}
// FUNCTION: SpinTires.exe 0x007cd8f0 ??0ArrayK@exe_ae@@QAE@XZ size=23
ArrayK::ArrayK() : m_data(0), m_count(0), m_capacity(0x80000000u) {}
// FUNCTION: SpinTires.exe 0x007caee0 ?Capacity@ArrayK@exe_ae@@QBEHXZ size=9
int ArrayK::Capacity() const {
    return m_capacity & 0x3fffffffu;
}
// FUNCTION: SpinTires.exe 0x007d7ad0 ?At@ArrayK@exe_ae@@QAEPAHH@Z size=12
int* ArrayK::At(int i) {
    return m_data + i;
}
// FUNCTION: SpinTires.exe 0x007cb9d0 ?Clear@ArrayK@exe_ae@@QAEXXZ size=8
void ArrayK::Clear() {
    m_count = 0;
}
// FUNCTION: SpinTires.exe 0x007cdba0 ??0ArrayL@exe_ae@@QAE@XZ size=23
ArrayL::ArrayL() : m_data(0), m_count(0), m_capacity(0x80000000u) {}
// FUNCTION: SpinTires.exe 0x007caf10 ?Capacity@ArrayL@exe_ae@@QBEHXZ size=9
int ArrayL::Capacity() const {
    return m_capacity & 0x3fffffffu;
}
// FUNCTION: SpinTires.exe 0x007d7e40 ?At@ArrayL@exe_ae@@QAEPAHH@Z size=12
int* ArrayL::At(int i) {
    return m_data + i;
}
// FUNCTION: SpinTires.exe 0x007cb9e0 ?Clear@ArrayL@exe_ae@@QAEXXZ size=8
void ArrayL::Clear() {
    m_count = 0;
}
// FUNCTION: SpinTires.exe 0x007cdbc0 ??0ArrayM@exe_ae@@QAE@XZ size=23
ArrayM::ArrayM() : m_data(0), m_count(0), m_capacity(0x80000000u) {}
// FUNCTION: SpinTires.exe 0x007caf40 ?Capacity@ArrayM@exe_ae@@QBEHXZ size=9
int ArrayM::Capacity() const {
    return m_capacity & 0x3fffffffu;
}
// FUNCTION: SpinTires.exe 0x007d9680 ?At@ArrayM@exe_ae@@QAEPAHH@Z size=12
int* ArrayM::At(int i) {
    return m_data + i;
}
// FUNCTION: SpinTires.exe 0x007cb9f0 ?Clear@ArrayM@exe_ae@@QAEXXZ size=8
void ArrayM::Clear() {
    m_count = 0;
}
// FUNCTION: SpinTires.exe 0x007cdbe0 ??0ArrayN@exe_ae@@QAE@XZ size=23
ArrayN::ArrayN() : m_data(0), m_count(0), m_capacity(0x80000000u) {}
// FUNCTION: SpinTires.exe 0x007caf70 ?Capacity@ArrayN@exe_ae@@QBEHXZ size=9
int ArrayN::Capacity() const {
    return m_capacity & 0x3fffffffu;
}
// FUNCTION: SpinTires.exe 0x007dd030 ?At@ArrayN@exe_ae@@QAEPAHH@Z size=12
int* ArrayN::At(int i) {
    return m_data + i;
}
// FUNCTION: SpinTires.exe 0x007cba00 ?Clear@ArrayN@exe_ae@@QAEXXZ size=8
void ArrayN::Clear() {
    m_count = 0;
}
// FUNCTION: SpinTires.exe 0x007d0260 ??0ArrayO@exe_ae@@QAE@XZ size=23
ArrayO::ArrayO() : m_data(0), m_count(0), m_capacity(0x80000000u) {}
// FUNCTION: SpinTires.exe 0x007cafa0 ?Capacity@ArrayO@exe_ae@@QBEHXZ size=9
int ArrayO::Capacity() const {
    return m_capacity & 0x3fffffffu;
}
// FUNCTION: SpinTires.exe 0x007dd560 ?At@ArrayO@exe_ae@@QAEPAHH@Z size=12
int* ArrayO::At(int i) {
    return m_data + i;
}
// FUNCTION: SpinTires.exe 0x007cba10 ?Clear@ArrayO@exe_ae@@QAEXXZ size=8
void ArrayO::Clear() {
    m_count = 0;
}
// FUNCTION: SpinTires.exe 0x007d0360 ??0ArrayP@exe_ae@@QAE@XZ size=23
ArrayP::ArrayP() : m_data(0), m_count(0), m_capacity(0x80000000u) {}
// FUNCTION: SpinTires.exe 0x007cafd0 ?Capacity@ArrayP@exe_ae@@QBEHXZ size=9
int ArrayP::Capacity() const {
    return m_capacity & 0x3fffffffu;
}
// FUNCTION: SpinTires.exe 0x007cdae0 ?Clear@ArrayP@exe_ae@@QAEXXZ size=8
void ArrayP::Clear() {
    m_count = 0;
}
// FUNCTION: SpinTires.exe 0x007d2350 ??0ArrayQ@exe_ae@@QAE@XZ size=23
ArrayQ::ArrayQ() : m_data(0), m_count(0), m_capacity(0x80000000u) {}
// FUNCTION: SpinTires.exe 0x007cd9a0 ?Capacity@ArrayQ@exe_ae@@QBEHXZ size=9
int ArrayQ::Capacity() const {
    return m_capacity & 0x3fffffffu;
}
// FUNCTION: SpinTires.exe 0x007cdb70 ?Clear@ArrayQ@exe_ae@@QAEXXZ size=8
void ArrayQ::Clear() {
    m_count = 0;
}
// FUNCTION: SpinTires.exe 0x007d2540 ??0ArrayR@exe_ae@@QAE@XZ size=23
ArrayR::ArrayR() : m_data(0), m_count(0), m_capacity(0x80000000u) {}
// FUNCTION: SpinTires.exe 0x007cd9f0 ?Capacity@ArrayR@exe_ae@@QBEHXZ size=9
int ArrayR::Capacity() const {
    return m_capacity & 0x3fffffffu;
}
// FUNCTION: SpinTires.exe 0x007d0410 ?Clear@ArrayR@exe_ae@@QAEXXZ size=8
void ArrayR::Clear() {
    m_count = 0;
}
// FUNCTION: SpinTires.exe 0x007d3bc0 ??0ArrayS@exe_ae@@QAE@XZ size=23
ArrayS::ArrayS() : m_data(0), m_count(0), m_capacity(0x80000000u) {}
// FUNCTION: SpinTires.exe 0x007cda90 ?Capacity@ArrayS@exe_ae@@QBEHXZ size=9
int ArrayS::Capacity() const {
    return m_capacity & 0x3fffffffu;
}
// FUNCTION: SpinTires.exe 0x007d2570 ?Clear@ArrayS@exe_ae@@QAEXXZ size=8
void ArrayS::Clear() {
    m_count = 0;
}
// FUNCTION: SpinTires.exe 0x007d3c40 ??0ArrayT@exe_ae@@QAE@XZ size=23
ArrayT::ArrayT() : m_data(0), m_count(0), m_capacity(0x80000000u) {}
// FUNCTION: SpinTires.exe 0x007d02b0 ?Capacity@ArrayT@exe_ae@@QBEHXZ size=9
int ArrayT::Capacity() const {
    return m_capacity & 0x3fffffffu;
}
// FUNCTION: SpinTires.exe 0x007d3c60 ?Clear@ArrayT@exe_ae@@QAEXXZ size=8
void ArrayT::Clear() {
    m_count = 0;
}
// FUNCTION: SpinTires.exe 0x007d5890 ??0ArrayU@exe_ae@@QAE@XZ size=23
ArrayU::ArrayU() : m_data(0), m_count(0), m_capacity(0x80000000u) {}
// FUNCTION: SpinTires.exe 0x007d2400 ?Capacity@ArrayU@exe_ae@@QBEHXZ size=9
int ArrayU::Capacity() const {
    return m_capacity & 0x3fffffffu;
}
// FUNCTION: SpinTires.exe 0x007d5a20 ?Clear@ArrayU@exe_ae@@QAEXXZ size=8
void ArrayU::Clear() {
    m_count = 0;
}
// FUNCTION: SpinTires.exe 0x007d5a00 ??0ArrayV@exe_ae@@QAE@XZ size=23
ArrayV::ArrayV() : m_data(0), m_count(0), m_capacity(0x80000000u) {}
// FUNCTION: SpinTires.exe 0x007d3bf0 ?Capacity@ArrayV@exe_ae@@QBEHXZ size=9
int ArrayV::Capacity() const {
    return m_capacity & 0x3fffffffu;
}
// FUNCTION: SpinTires.exe 0x007d8de0 ?Clear@ArrayV@exe_ae@@QAEXXZ size=8
void ArrayV::Clear() {
    m_count = 0;
}
// FUNCTION: SpinTires.exe 0x007d6540 ??0ArrayW@exe_ae@@QAE@XZ size=23
ArrayW::ArrayW() : m_data(0), m_count(0), m_capacity(0x80000000u) {}
// FUNCTION: SpinTires.exe 0x007d58f0 ?Capacity@ArrayW@exe_ae@@QBEHXZ size=9
int ArrayW::Capacity() const {
    return m_capacity & 0x3fffffffu;
}
// FUNCTION: SpinTires.exe 0x007dd120 ?Clear@ArrayW@exe_ae@@QAEXXZ size=8
void ArrayW::Clear() {
    m_count = 0;
}
// FUNCTION: SpinTires.exe 0x007d6560 ??0ArrayX@exe_ae@@QAE@XZ size=23
ArrayX::ArrayX() : m_data(0), m_count(0), m_capacity(0x80000000u) {}
// FUNCTION: SpinTires.exe 0x007d7f40 ?Capacity@ArrayX@exe_ae@@QBEHXZ size=9
int ArrayX::Capacity() const {
    return m_capacity & 0x3fffffffu;
}
// FUNCTION: SpinTires.exe 0x007dd6a0 ?Clear@ArrayX@exe_ae@@QAEXXZ size=8
void ArrayX::Clear() {
    m_count = 0;
}
// FUNCTION: SpinTires.exe 0x007d6fa0 ??0ArrayY@exe_ae@@QAE@XZ size=23
ArrayY::ArrayY() : m_data(0), m_count(0), m_capacity(0x80000000u) {}
// FUNCTION: SpinTires.exe 0x007dd0d0 ?Capacity@ArrayY@exe_ae@@QBEHXZ size=9
int ArrayY::Capacity() const {
    return m_capacity & 0x3fffffffu;
}
// FUNCTION: SpinTires.exe 0x007d6fc0 ??0ArrayZ@exe_ae@@QAE@XZ size=23
ArrayZ::ArrayZ() : m_data(0), m_count(0), m_capacity(0x80000000u) {}
// FUNCTION: SpinTires.exe 0x007dd650 ?Capacity@ArrayZ@exe_ae@@QBEHXZ size=9
int ArrayZ::Capacity() const {
    return m_capacity & 0x3fffffffu;
}
// FUNCTION: SpinTires.exe 0x007d7da0 ??0ArrayAA@exe_ae@@QAE@XZ size=23
ArrayAA::ArrayAA() : m_data(0), m_count(0), m_capacity(0x80000000u) {}
// FUNCTION: SpinTires.exe 0x007df9c0 ?Capacity@ArrayAA@exe_ae@@QBEHXZ size=9
int ArrayAA::Capacity() const {
    return m_capacity & 0x3fffffffu;
}
// FUNCTION: SpinTires.exe 0x007d7df0 ??0ArrayAB@exe_ae@@QAE@XZ size=23
ArrayAB::ArrayAB() : m_data(0), m_count(0), m_capacity(0x80000000u) {}
// FUNCTION: SpinTires.exe 0x007d7e20 ??0ArrayAC@exe_ae@@QAE@XZ size=23
ArrayAC::ArrayAC() : m_data(0), m_count(0), m_capacity(0x80000000u) {}
// FUNCTION: SpinTires.exe 0x007d7e60 ??0ArrayAD@exe_ae@@QAE@XZ size=23
ArrayAD::ArrayAD() : m_data(0), m_count(0), m_capacity(0x80000000u) {}
// FUNCTION: SpinTires.exe 0x007d8c10 ??0ArrayAE@exe_ae@@QAE@XZ size=23
ArrayAE::ArrayAE() : m_data(0), m_count(0), m_capacity(0x80000000u) {}
// FUNCTION: SpinTires.exe 0x007d8c30 ??0ArrayAF@exe_ae@@QAE@XZ size=23
ArrayAF::ArrayAF() : m_data(0), m_count(0), m_capacity(0x80000000u) {}
// FUNCTION: SpinTires.exe 0x007d8c50 ??0ArrayAG@exe_ae@@QAE@XZ size=23
ArrayAG::ArrayAG() : m_data(0), m_count(0), m_capacity(0x80000000u) {}
// FUNCTION: SpinTires.exe 0x007d8c70 ??0ArrayAH@exe_ae@@QAE@XZ size=23
ArrayAH::ArrayAH() : m_data(0), m_count(0), m_capacity(0x80000000u) {}
// FUNCTION: SpinTires.exe 0x007dd000 ??0ArrayAI@exe_ae@@QAE@XZ size=23
ArrayAI::ArrayAI() : m_data(0), m_count(0), m_capacity(0x80000000u) {}
// FUNCTION: SpinTires.exe 0x007dd180 ??0ArrayAJ@exe_ae@@QAE@XZ size=23
ArrayAJ::ArrayAJ() : m_data(0), m_count(0), m_capacity(0x80000000u) {}
// FUNCTION: SpinTires.exe 0x007dd530 ??0ArrayAK@exe_ae@@QAE@XZ size=23
ArrayAK::ArrayAK() : m_data(0), m_count(0), m_capacity(0x80000000u) {}
// FUNCTION: SpinTires.exe 0x007dea20 ??0ArrayAL@exe_ae@@QAE@XZ size=23
ArrayAL::ArrayAL() : m_data(0), m_count(0), m_capacity(0x80000000u) {}
// FUNCTION: SpinTires.exe 0x007df900 ??0ArrayAM@exe_ae@@QAE@XZ size=23
ArrayAM::ArrayAM() : m_data(0), m_count(0), m_capacity(0x80000000u) {}
// FUNCTION: SpinTires.exe 0x007dfa60 ??0ArrayAN@exe_ae@@QAE@XZ size=23
ArrayAN::ArrayAN() : m_data(0), m_count(0), m_capacity(0x80000000u) {}
// FUNCTION: SpinTires.exe 0x007dfa80 ??0ArrayAO@exe_ae@@QAE@XZ size=23
ArrayAO::ArrayAO() : m_data(0), m_count(0), m_capacity(0x80000000u) {}

// FUNCTION: SpinTires.exe 0x007c1650 ?Clear@Slot10@exe_ae@@QAEXXZ size=8
void Slot10::Clear() {
    m_field = 0;
}


// ---------------------------------------------------------------------------
// Range comparison.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x007c08c0 ?NotEqual@RangeCmpA@exe_ae@@QBEPA_NPA_N@Z size=17
bool* RangeCmpA::NotEqual(bool* out) const {
    *out = m_last != m_first;
    return out;
}

// FUNCTION: SpinTires.exe 0x007c5940 ?IsNotEmpty@RangeCmpA@exe_ae@@QBEPA_NPA_N@Z size=17
bool* RangeCmpA::IsNotEmpty(bool* out) const {
    *out = m_last != m_first;
    return out;
}

// FUNCTION: SpinTires.exe 0x007d9db0 ?HasChanged@RangeCmpA@exe_ae@@QBEPA_NPA_N@Z size=17
bool* RangeCmpA::HasChanged(bool* out) const {
    *out = m_last != m_first;
    return out;
}

// ---------------------------------------------------------------------------
// Block fill instantiations.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x007c09b0 ??$Fill@H@exe_ae@@YAXPAHHPBH@Z size=33
template void Fill<int>(int* dst, int count, const int* value);

// FUNCTION: SpinTires.exe 0x007cd9c0 ??$Fill@I@exe_ae@@YAXPAIHPBI@Z size=33
template void Fill<unsigned>(unsigned* dst, int count, const unsigned* value);

// FUNCTION: SpinTires.exe 0x007cdab0 ??$Fill@J@exe_ae@@YAXPAJHPBJ@Z size=33
template void Fill<long>(long* dst, int count, const long* value);

// FUNCTION: SpinTires.exe 0x007d5910 ??$Fill@K@exe_ae@@YAXPAKHPBK@Z size=33
template void Fill<unsigned long>(unsigned long* dst, int count, const unsigned long* value);

// FUNCTION: SpinTires.exe 0x007d7f10 ??$Fill@PAX@exe_ae@@YAXPAPAXHPBQAX@Z size=33
template void Fill<void*>(void** dst, int count, void* const* value);

// FUNCTION: SpinTires.exe 0x007d96a0 ??$Fill@PAH@exe_ae@@YAXPAPAHHPBQAH@Z size=33
template void Fill<int*>(int** dst, int count, int* const* value);

// FUNCTION: SpinTires.exe 0x007dd0f0 ??$Fill@PAD@exe_ae@@YAXPAPADHPBQAD@Z size=33
template void Fill<char*>(char** dst, int count, char* const* value);

// FUNCTION: SpinTires.exe 0x007dd670 ??$Fill@PAE@exe_ae@@YAXPAPAEHPBQAE@Z size=33
template void Fill<unsigned char*>(unsigned char** dst, int count, unsigned char* const* value);

// ---------------------------------------------------------------------------
// Forward copy instantiations.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x007c9780 ?CopyForwardA@exe_ae@@YAXPAHHPBH@Z size=34
void CopyForwardA(int* dst, int count, const int* src) {
    for (int i = 0; i < count; ++i) {
        dst[i] = src[i];
    }
}

// FUNCTION: SpinTires.exe 0x007d7af0 ?CopyForwardB@exe_ae@@YAXPAIPBIH@Z size=34
void CopyForwardB(unsigned* dst, const unsigned* src, int count) {
    for (int i = 0; i < count; ++i) {
        dst[i] = src[i];
    }
}

// FUNCTION: SpinTires.exe 0x007d96d0 ?CopyForwardC@exe_ae@@YAXPAPAXPBQAXH@Z size=34
void CopyForwardC(void** dst, void* const* src, int count) {
    for (int i = 0; i < count; ++i) {
        dst[i] = src[i];
    }
}

// ---------------------------------------------------------------------------
// 8-byte copy with null-destination skip.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x007c5db0 ??$CopySkipNull@UPair8A@exe_ae@@@exe_ae@@YAXPAUPair8A@0@HPBU10@@Z size=41
template void CopySkipNull<Pair8A>(Pair8A* dst, int count, const Pair8A* src);

// FUNCTION: SpinTires.exe 0x007d03e0 ??$CopySkipNull@UPair8B@exe_ae@@@exe_ae@@YAXPAUPair8B@0@HPBU10@@Z size=41
template void CopySkipNull<Pair8B>(Pair8B* dst, int count, const Pair8B* src);

// ---------------------------------------------------------------------------
// Addition of a step to a counter through a pointer; returns the input.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x007c9730 ?Advance2@exe_ae@@YAPAHPAHAAH@Z size=12
int* Advance2(int* p, int& n) {
    n += 2;
    return p;
}

// FUNCTION: SpinTires.exe 0x007c9740 ?Advance3@exe_ae@@YAPAHPAHAAH@Z size=12
int* Advance3(int* p, int& n) {
    n += 3;
    return p;
}

// FUNCTION: SpinTires.exe 0x007c9750 ?Advance2b@exe_ae@@YAPAHPAHAAH@Z size=12
int* Advance2b(int* p, int& n) {
    n += 2;
    return p;
}

// FUNCTION: SpinTires.exe 0x007c9760 ?Advance3b@exe_ae@@YAPAHPAHAAH@Z size=12
int* Advance3b(int* p, int& n) {
    n += 3;
    return p;
}

// FUNCTION: SpinTires.exe 0x007c9770 ?Advance3c@exe_ae@@YAPAHPAHAAH@Z size=12
int* Advance3c(int* p, int& n) {
    n += 3;
    return p;
}

// ---------------------------------------------------------------------------
// Absolute value.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x007c15d0 ?AbsA@exe_ae@@YAMM@Z size=15
float AbsA(float x) {
    return fabsf(x);
}

// FUNCTION: SpinTires.exe 0x007d05b0 ?AbsB@exe_ae@@YAMM@Z size=15
float AbsB(float x) {
    return fabsf(x);
}

// FUNCTION: SpinTires.exe 0x007d1360 ?AbsC@exe_ae@@YAMM@Z size=15
float AbsC(float x) {
    return fabsf(x);
}

// FUNCTION: SpinTires.exe 0x007d3e00 ?AbsD@exe_ae@@YAMM@Z size=15
float AbsD(float x) {
    return fabsf(x);
}

// FUNCTION: SpinTires.exe 0x007d7050 ?AbsE@exe_ae@@YAMM@Z size=15
float AbsE(float x) {
    return fabsf(x);
}

// ---------------------------------------------------------------------------
// Vtable installers.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x007c9ec0 ??0VtObjA@exe_ae@@QAE@H@Z size=11
// RELOC: 0x4 DIR32 _g_vtbl_c09364
VtObjA::VtObjA(int) {
    m_vt = &g_vtbl_c09364;
}

// FUNCTION: SpinTires.exe 0x007c9ef0 ??0VtObjB@exe_ae@@QAE@H@Z size=11
// RELOC: 0x4 DIR32 _g_vtbl_c09370
VtObjB::VtObjB(int) {
    m_vt = &g_vtbl_c09370;
}

// FUNCTION: SpinTires.exe 0x007c9f20 ??0VtObjC@exe_ae@@QAE@H@Z size=11
// RELOC: 0x4 DIR32 _g_vtbl_c0937c
VtObjC::VtObjC(int) {
    m_vt = &g_vtbl_c0937c;
}

// FUNCTION: SpinTires.exe 0x007ca330 ?ResetVtA@exe_ae@@YAXPAUVtSlotA@1@@Z size=15
// RELOC: 0xa DIR32 _g_vtbl_c09370
void ResetVtA(VtSlotA* p) {
    if (p) {
        p->m_vt = &g_vtbl_c09370;
    }
}

// FUNCTION: SpinTires.exe 0x007ca370 ?ResetVtB@exe_ae@@YAXPAUVtSlotB@1@@Z size=15
// RELOC: 0xa DIR32 _g_vtbl_c0937c
void ResetVtB(VtSlotB* p) {
    if (p) {
        p->m_vt = &g_vtbl_c0937c;
    }
}

// FUNCTION: SpinTires.exe 0x007ca3b0 ?ResetVtC@exe_ae@@YAXPAUVtSlotC@1@@Z size=15
// RELOC: 0xa DIR32 _g_vtbl_c09364
void ResetVtC(VtSlotC* p) {
    if (p) {
        p->m_vt = &g_vtbl_c09364;
    }
}

// FUNCTION: SpinTires.exe 0x007ca910 ?ResetVtD@exe_ae@@YAXPAUVtSlotD@1@@Z size=15
// RELOC: 0xa DIR32 _g_vtbl_c09438
void ResetVtD(VtSlotD* p) {
    if (p) {
        p->m_vt = &g_vtbl_c09438;
    }
}

// FUNCTION: SpinTires.exe 0x007ca930 ?ResetVtE@exe_ae@@YAXPAUVtSlotE@1@@Z size=15
// RELOC: 0xa DIR32 _g_vtbl_c09444
void ResetVtE(VtSlotE* p) {
    if (p) {
        p->m_vt = &g_vtbl_c09444;
    }
}

// FUNCTION: SpinTires.exe 0x007ca970 ?ResetVtF@exe_ae@@YAXPAUVtSlotF@1@@Z size=15
// RELOC: 0xa DIR32 _g_vtbl_c09450
void ResetVtF(VtSlotF* p) {
    if (p) {
        p->m_vt = &g_vtbl_c09450;
    }
}

// FUNCTION: SpinTires.exe 0x007caa00 ?ResetVtG@exe_ae@@YAXPAUVtSlotG@1@@Z size=15
// RELOC: 0xa DIR32 _g_vtbl_c0947c
void ResetVtG(VtSlotG* p) {
    if (p) {
        p->m_vt = &g_vtbl_c0947c;
    }
}

// FUNCTION: SpinTires.exe 0x007cab30 ?ResetVtH@exe_ae@@YAXPAUVtSlotH@1@@Z size=15
// RELOC: 0xa DIR32 _g_vtbl_c0950c
void ResetVtH(VtSlotH* p) {
    if (p) {
        p->m_vt = &g_vtbl_c0950c;
    }
}

// FUNCTION: SpinTires.exe 0x007cab50 ?ResetVtI@exe_ae@@YAXPAUVtSlotI@1@@Z size=15
// RELOC: 0xa DIR32 _g_vtbl_c09518
void ResetVtI(VtSlotI* p) {
    if (p) {
        p->m_vt = &g_vtbl_c09518;
    }
}

// FUNCTION: SpinTires.exe 0x007cab70 ?ResetVtJ@exe_ae@@YAXPAUVtSlotJ@1@@Z size=15
// RELOC: 0xa DIR32 _g_vtbl_c09524
void ResetVtJ(VtSlotJ* p) {
    if (p) {
        p->m_vt = &g_vtbl_c09524;
    }
}

// FUNCTION: SpinTires.exe 0x007cab90 ?ResetVtK@exe_ae@@YAXPAUVtSlotK@1@@Z size=15
// RELOC: 0xa DIR32 _g_vtbl_c09530
void ResetVtK(VtSlotK* p) {
    if (p) {
        p->m_vt = &g_vtbl_c09530;
    }
}

// ---------------------------------------------------------------------------
// One-field setters.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x007d01f0 ?Set@Slot8@exe_ae@@QAEXH@Z size=10
void Slot8::Set(int v) {
    m_field = v;
}

// FUNCTION: SpinTires.exe 0x007d6500 ?Set@Slot3C@exe_ae@@QAEXH@Z size=10
void Slot3C::Set(int v) {
    m_field = v;
}

// FUNCTION: SpinTires.exe 0x007d0250 ?SetF@Slot10B@exe_ae@@QAEXM@Z size=10
void Slot10B::SetF(float v) {
    m_field = v;
}

// FUNCTION: SpinTires.exe 0x007d7060 ?SetF@Slot48@exe_ae@@QAEXM@Z size=10
void Slot48::SetF(float v) {
    m_field = v;
}

// FUNCTION: SpinTires.exe 0x007d22e0 ?Set@FirstInt@exe_ae@@QAEXH@Z size=9
void FirstInt::Set(int v) {
    m_first = v;
}



// ---------------------------------------------------------------------------
// Referenced global defaults (12 words at 0x00bed100..0x00bed12c).
// ---------------------------------------------------------------------------
extern "C" s32 g_bed100;
extern "C" s32 g_bed104;
extern "C" s32 g_bed108;
extern "C" s32 g_bed10c;
extern "C" s32 g_bed110;
extern "C" s32 g_bed114;
extern "C" s32 g_bed118;
extern "C" s32 g_bed11c;
extern "C" s32 g_bed120;
extern "C" s32 g_bed124;
extern "C" s32 g_bed128;
extern "C" s32 g_bed12c;

// ---------------------------------------------------------------------------
// Float block initialisation.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x007c0880 ??0ZeroBlockA@exe_ae@@QAE@XZ size=58
ZeroBlockA::ZeroBlockA() {
    m_f00 = 0.0f;
    m_f04 = 0.0f;
    m_f10 = 0.0f;
    m_f14 = 0.0f;
    m_f18 = 0.0f;
    m_f1c = 0.0f;
    m_f20 = 0.0f;
    m_f24 = 0.0f;
    m_f28 = 0.0f;
    m_f2c = 0.0f;
    m_f30 = 0.0f;
    m_f34 = 0.0f;
    m_f38 = 0.0f;
    m_f3c = 0.0f;
    m_f40 = 0.0f;
    m_f44 = 0.0f;
    m_f48 = 0.0f;
    m_f4c = 0.0f;
}

// FUNCTION: SpinTires.exe 0x007c0a30 ??0BigElement@exe_ae@@QAE@XZ size=190
// RELOC: 0x3b DIR32 _g_bed100
// RELOC: 0x44 DIR32 _g_bed104
// RELOC: 0x4d DIR32 _g_bed108
// RELOC: 0x56 DIR32 _g_bed10c
// RELOC: 0x5f DIR32 _g_bed110
// RELOC: 0x68 DIR32 _g_bed114
// RELOC: 0x71 DIR32 _g_bed118
// RELOC: 0x7a DIR32 _g_bed11c
// RELOC: 0x83 DIR32 _g_bed120
// RELOC: 0x8c DIR32 _g_bed124
// RELOC: 0x95 DIR32 _g_bed128
// RELOC: 0x9e DIR32 _g_bed12c
BigElement::BigElement() {
    m_f00 = 0.0f;
    m_f04 = 0.0f;
    m_f10 = 0.0f;
    m_f14 = 0.0f;
    m_f18 = 0.0f;
    m_f1c = 0.0f;
    m_f20 = 0.0f;
    m_f24 = 0.0f;
    m_f28 = 0.0f;
    m_f2c = 0.0f;
    m_f30 = 0.0f;
    m_f34 = 0.0f;
    m_f38 = 0.0f;
    m_f3c = 0.0f;
    m_f40 = 0.0f;
    m_f44 = 0.0f;
    m_f48 = 0.0f;
    m_f4c = 0.0f;
    m_d50 = g_bed100;
    m_d54 = g_bed104;
    m_d58 = g_bed108;
    m_d5c = g_bed10c;
    m_d60 = g_bed110;
    m_d64 = g_bed114;
    m_d68 = g_bed118;
    m_d6c = g_bed11c;
    m_d70 = g_bed120;
    m_d74 = g_bed124;
    m_d78 = g_bed128;
    m_d7c = g_bed12c;
    for (int i = 0; i < 4; ++i) {
        m_f80[i] = 0.0f;
    }
}

// Residue: not yet classified
// FUNCTION: SpinTires.exe 0x007c0af0 ??0CopyBlockA@exe_ae@@QAE@ABU0@@Z size=117
CopyBlockA::CopyBlockA(const CopyBlockA& other) {
    m_f00 = other.m_f00;
    m_f04 = other.m_f04;
    m_w10 = other.m_w10;
    m_w14 = other.m_w14;
    m_w18 = other.m_w18;
    m_w1c = other.m_w1c;
    m_w20 = other.m_w20;
    m_w24 = other.m_w24;
    m_w28 = other.m_w28;
    m_w2c = other.m_w2c;
    m_w30 = other.m_w30;
    m_w34 = other.m_w34;
    m_w38 = other.m_w38;
    m_w3c = other.m_w3c;
    m_w40 = other.m_w40;
    m_w44 = other.m_w44;
    m_w48 = other.m_w48;
    m_w4c = other.m_w4c;
}

// ---------------------------------------------------------------------------
// Residue: target `mov ecx, [esp+0x8]` vs base `mov edx, [esp+0x8]` (register/schedule).
// FUNCTION: SpinTires.exe 0x007c0cf0 ?FillBigElements@exe_ae@@YAXPAUBigElement@1@H@Z size=222
void FillBigElements(BigElement* p, int count) {
    if (count > 0) {
        do {
            if (p) {
            p->m_f00 = 0.0f;
            p->m_f04 = 0.0f;
            p->m_f10 = 0.0f;
            p->m_f14 = 0.0f;
            p->m_f18 = 0.0f;
            p->m_f1c = 0.0f;
            p->m_f20 = 0.0f;
            p->m_f24 = 0.0f;
            p->m_f28 = 0.0f;
            p->m_f2c = 0.0f;
            p->m_f30 = 0.0f;
            p->m_f34 = 0.0f;
            p->m_f38 = 0.0f;
            p->m_f3c = 0.0f;
            p->m_f40 = 0.0f;
            p->m_f44 = 0.0f;
            p->m_f48 = 0.0f;
            p->m_f4c = 0.0f;
            p->m_d50 = g_bed100;
            p->m_d54 = g_bed104;
            p->m_d58 = g_bed108;
            p->m_d5c = g_bed10c;
            p->m_d60 = g_bed110;
            p->m_d64 = g_bed114;
            p->m_d68 = g_bed118;
            p->m_d6c = g_bed11c;
            p->m_d70 = g_bed120;
            p->m_d74 = g_bed124;
            p->m_d78 = g_bed128;
            p->m_d7c = g_bed12c;
            for (int i = 0; i < 4; ++i) {
                p->m_f80[i] = 0.0f;
            }
            }
            ++p;
        } while (--count);
    }
}




// ---------------------------------------------------------------------------
// More referenced globals and vtable stand-ins.
// ---------------------------------------------------------------------------
extern "C" float g_bed0c0;
extern "C" float g_beff60;
extern "C" int g_vtbl_c05db8;
extern "C" int g_vtbl_c05dd0;
extern "C" int g_vtbl_c05e5c;
extern "C" int g_vtbl_c05e68;
extern "C" int g_vtbl_c09428;
extern "C" int g_vtbl_c09450;
extern "C" int g_vtbl_c0947c;
extern "C" int g_vtbl_c094dc;
extern "C" int g_vtbl_c093e0;
extern "C" int g_vtbl_c0a1ac;
extern "C" int g_vtbl_c0a7d0;
extern "C" int g_vtbl_c0a7f4;
extern "C" int g_vtbl_c09dec;

extern "C" void Handler_7c1370();

// ---------------------------------------------------------------------------
// Inline-storage array constructors.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x007c1130 ??0InlineArrayA@exe_ae@@QAE@H@Z size=24
InlineArrayA::InlineArrayA(int n)
    : m_data(m_storage), m_count(n), m_capacity(0x80000010u) {}

// FUNCTION: SpinTires.exe 0x007c1310 ??0InlineArrayB@exe_ae@@QAE@H@Z size=24
InlineArrayB::InlineArrayB(int n)
    : m_data(m_storage), m_count(n), m_capacity(0x80000002u) {}

// FUNCTION: SpinTires.exe 0x007ce160 ??0InlineArrayC@exe_ae@@QAE@H@Z size=24
InlineArrayC::InlineArrayC(int n)
    : m_data(m_storage), m_count(n), m_capacity(0x80000006u) {}

// ---------------------------------------------------------------------------
// Global function-pointer install.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x007c15a0 ?InstallHandler@exe_ae@@YAXXZ size=11
// RELOC: 0x6 DIR32 _Handler_7c1370
void InstallHandler() {
    *reinterpret_cast<void (**)()>(0x00ca9cf0) = Handler_7c1370;
}

// ---------------------------------------------------------------------------
// Two-word initialiser.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x007c15e0 ??0Init8@exe_ae@@QAE@XZ size=16
Init8::Init8() : m_a(8), m_b(8) {}

// ---------------------------------------------------------------------------
// Polymorphic header + pair payload.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x007c1660 ??0VtPairA@exe_ae@@QAE@PBUPair8A@1@@Z size=42
// RELOC: 0x11 DIR32 _g_vtbl_c05dd0
VtPairA::VtPairA(const Pair8A* p) {
    m_flags = 1;
    m_vt = &g_vtbl_c05dd0;
    m_a = p->m_a;
    m_b = p->m_b;
    m_c = 0;
}

// ---------------------------------------------------------------------------
// Four-word block copy.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x007c5890 ?CopyFrom@Fields40@exe_ae@@QAEXPBH@Z size=30
void Fields40::CopyFrom(const s32* src) {
    m_v[0] = src[0];
    m_v[1] = src[1];
    m_v[2] = src[2];
    m_v[3] = src[3];
}

// ---------------------------------------------------------------------------
// Polymorphic header with a flag word.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x007c58b0 ??0VtWordA@exe_ae@@QAE@XZ size=18
// RELOC: 0xd DIR32 _g_vtbl_c05db8
VtWordA::VtWordA() {
    m_flags = 1;
    m_vt = &g_vtbl_c05db8;
}

// ---------------------------------------------------------------------------
// Global float load.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x007c59c0 ?StoreGlobal@exe_ae@@YAXPAM@Z size=13
// RELOC: 0x2 DIR32 _g_bed0c0
void StoreGlobal(float* out) {
    *out = g_bed0c0;
}

// ---------------------------------------------------------------------------
// Integer addition.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x007c5ab0 ?AddA@exe_ae@@YAHHH@Z size=11
int AddA(int a, int b) {
    return a + b;
}

// FUNCTION: SpinTires.exe 0x007d02e0 ?AddB@exe_ae@@YAHHH@Z size=11
int AddB(int a, int b) {
    return a + b;
}

// ---------------------------------------------------------------------------
// Counter decrement.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x007c5d70 ?SubA@Span4A@exe_ae@@QAEXH@Z size=10
void Span4A::SubA(int n) {
    m_count -= n;
}

// FUNCTION: SpinTires.exe 0x007c5d80 ?SubB@Span4A@exe_ae@@QAEXH@Z size=10
void Span4A::SubB(int n) {
    m_count -= n;
}

// ---------------------------------------------------------------------------
// Flag getters.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x007c6500 ?Mask4@Flags36@exe_ae@@QBEHXZ size=8
int Flags36::Mask4() const {
    return m_flags & 4;
}

// FUNCTION: SpinTires.exe 0x007c6560 ?MaskHigh@Flags6C@exe_ae@@QBEIXZ size=9
u32 Flags6C::MaskHigh() const {
    return m_flags & 0xc0ffffffu;
}

// ---------------------------------------------------------------------------
// Three-word setter.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x007c6510 ?Set@ThreeSet@exe_ae@@QAEXHHH@Z size=23
void ThreeSet::Set(int a, int b, int c) {
    m_a = a;
    m_b = b;
    m_c = c;
}

// ---------------------------------------------------------------------------
// Split-table index mapping: first half is a dense 2-byte table, the tail is
// a 3-byte table.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x007c6530 ?MapIndex@SplitTable@exe_ae@@QBEHH@Z size=42
int SplitTable::MapIndex(int i) const {
    if (i < m_split) {
        return i >> 1;
    }
    return (i - m_split) / 3 + (m_split >> 1);
}

// ---------------------------------------------------------------------------
// 12-byte-stride table accessors.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x007c9710 ?AtA@Stride12A@exe_ae@@QAEPAUE12@2@H@Z size=15
E12* Stride12A::AtA(int i) {
    return m_data + i;
}

// FUNCTION: SpinTires.exe 0x007d7dc0 ?AtB@Stride12A@exe_ae@@QAEPAUE12@2@H@Z size=15
E12* Stride12A::AtB(int i) {
    return m_data + i;
}

// FUNCTION: SpinTires.exe 0x007d7e90 ?AtC@Stride12A@exe_ae@@QAEPAUE12@2@H@Z size=15
E12* Stride12A::AtC(int i) {
    return m_data + i;
}

// FUNCTION: SpinTires.exe 0x007c9b90 ?At@Stride12B@exe_ae@@QAEPAUE12@2@H@Z size=16
E12* Stride12B::At(int i) {
    return m_data + i;
}

// ---------------------------------------------------------------------------
// 16-bit comparisons.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x007c99d0 ?Equals@WordCompare@exe_ae@@QBEHG@Z size=16
int WordCompare::Equals(u16 v) const {
    return m_value == v;
}

// FUNCTION: SpinTires.exe 0x007c99e0 ?NotEquals@WordCompare@exe_ae@@QBEHG@Z size=16
int WordCompare::NotEquals(u16 v) const {
    return m_value != v;
}

// ---------------------------------------------------------------------------
// Bit array over a pointee whose word count lives at +8 and words at +0xc.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x007c9b50 ?BitCapacity@BitArrayA@exe_ae@@QBEHH@Z size=19
int BitArrayA::BitCapacity(int i) const {
    return (m_data[2] * i >> 5) + 3;
}

// FUNCTION: SpinTires.exe 0x007c9b70 ?BitTest@BitArrayA@exe_ae@@QBEHH@Z size=30
int BitArrayA::BitTest(int i) const {
    return ((u32)m_data[(m_data[2] * i >> 5) + 3] >> (i & 0x1f)) & 1;
}

// ---------------------------------------------------------------------------
// Four-word setters.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x007c9c80 ??0FourF@exe_ae@@QAE@MMMM@Z size=32
FourF::FourF(float a, float b, float c, float d) {
    m_f0 = a;
    m_f1 = b;
    m_f2 = c;
    m_f3 = d;
}

// FUNCTION: SpinTires.exe 0x007c9ca0 ??0FourI@exe_ae@@QAE@HHHH@Z size=32
FourI::FourI(int a, int b, int c, int d) {
    m_v[0] = a;
    m_v[1] = b;
    m_v[2] = c;
    m_v[3] = d;
}

// ---------------------------------------------------------------------------
// Byte constructor.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x007cabc0 ??0ByteCtorA@exe_ae@@QAE@E@Z size=11
ByteCtorA::ByteCtorA(u8 v) : m_b(v) {}

// FUNCTION: SpinTires.exe 0x007d3b90 ??0ByteCtorB@exe_ae@@QAE@E@Z size=11
ByteCtorB::ByteCtorB(u8 v) : m_b(v) {}

// FUNCTION: SpinTires.exe 0x007d3bb0 ??0ByteCtorC@exe_ae@@QAE@E@Z size=11
ByteCtorC::ByteCtorC(u8 v) : m_b(v) {}

// FUNCTION: SpinTires.exe 0x007d5850 ??0ByteCtorD@exe_ae@@QAE@E@Z size=11
ByteCtorD::ByteCtorD(u8 v) : m_b(v) {}

// ---------------------------------------------------------------------------
// Span tail.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x007d2310 ?End@Span4A@exe_ae@@QAEPAHXZ size=9
s32* Span4A::End() {
    return m_data + m_count;
}

// ---------------------------------------------------------------------------
// 16-byte-stride table.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x007d2380 ?AtA@Stride16@exe_ae@@QAEPAUE16@2@H@Z size=12
E16* Stride16::AtA(int i) {
    return m_data + i;
}

// FUNCTION: SpinTires.exe 0x007dd200 ?AtB@Stride16@exe_ae@@QAEPAUE16@2@H@Z size=12
E16* Stride16::AtB(int i) {
    return m_data + i;
}

// FUNCTION: SpinTires.exe 0x007d23b0 ?End@Stride16@exe_ae@@QAEPAUE16@2@XZ size=9
E16* Stride16::End() {
    return m_data + m_count;
}

// ---------------------------------------------------------------------------
// Larger-stride table accessors.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x007d9900 ?At@Stride80@exe_ae@@QAEPAUE80@2@H@Z size=15
E80* Stride80::At(int i) {
    return m_data + i;
}

// FUNCTION: SpinTires.exe 0x007dcfa0 ?At@Stride48@exe_ae@@QAEPAUE48@2@H@Z size=15
E48* Stride48::At(int i) {
    return m_data + i;
}

// FUNCTION: SpinTires.exe 0x007dcfb0 ?At@Stride40@exe_ae@@QAEPAUE40@2@H@Z size=15
E40* Stride40::At(int i) {
    return m_data + i;
}

// FUNCTION: SpinTires.exe 0x007dcfe0 ?At@Stride224@exe_ae@@QAEPAUE224@2@H@Z size=15
E224* Stride224::At(int i) {
    return m_data + i;
}

// FUNCTION: SpinTires.exe 0x007df930 ?At@Stride128@exe_ae@@QAEPAUE128@2@H@Z size=12
E128* Stride128::At(int i) {
    return m_data + i;
}

// ---------------------------------------------------------------------------
// Byte pointer offset.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x007dcfc0 ?AddOffset@PtrAdd@exe_ae@@QAEPAEH@Z size=9
u8* PtrAdd::AddOffset(int n) {
    return m_ptr + n;
}

// ---------------------------------------------------------------------------
// Byte views.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x007d2c50 ?Set@ByteSet@exe_ae@@QAEXE@Z size=9
void ByteSet::Set(u8 v) {
    m_b = v;
}

// FUNCTION: SpinTires.exe 0x007d5860 ?Or@ByteOr@exe_ae@@QAEXE@Z size=9
void ByteOr::Or(u8 v) {
    m_b |= v;
}

// FUNCTION: SpinTires.exe 0x007d5870 ?And@ByteOr@exe_ae@@QAEXE@Z size=9
void ByteOr::And(u8 v) {
    m_b &= v;
}

// FUNCTION: SpinTires.exe 0x007d5960 ?Bit0@ByteFlagsC@exe_ae@@QBEHXZ size=8
int ByteFlagsC::Bit0() const {
    return m_flags & 1;
}

// FUNCTION: SpinTires.exe 0x007d5980 ?Bit2@ByteFlagsC@exe_ae@@QBEHXZ size=11
int ByteFlagsC::Bit2() const {
    return (m_flags >> 2) & 1;
}


// ---------------------------------------------------------------------------
// More vtable stand-ins.
// ---------------------------------------------------------------------------
extern "C" int g_vtbl_bf64d4;
extern "C" int g_vtbl_bf64ec;
extern "C" int g_vtbl_bf6500;
extern "C" int g_vtbl_bf64e0;
extern "C" int g_vtbl_bfdbf0;
extern "C" int g_vtbl_bfdbe0;
extern "C" int g_vtbl_bece58;
extern "C" int g_vtbl_c093e0;
extern "C" int g_vtbl_c093d4;
extern "C" int g_vtbl_c093c0;
extern "C" int g_vtbl_c093b4;
extern "C" int g_vtbl_c093a8;
extern "C" int g_vtbl_c09388;
extern "C" int g_vtbl_c0941c;
extern "C" int g_vtbl_c09408;
extern "C" int g_vtbl_c093fc;
extern "C" int g_vtbl_c093f0;
extern "C" int g_vtbl_c094dc;
extern "C" int g_vtbl_c094d0;
extern "C" int g_vtbl_c094bc;
extern "C" int g_vtbl_c094b0;
extern "C" int g_vtbl_c094a4;
extern "C" int g_vtbl_c09488;
extern "C" int g_vtbl_c04f70;
extern "C" int g_vtbl_c05d50;
extern "C" int g_vtbl_c0a1ac;
extern "C" int g_vtbl_c0a18c;
extern "C" int g_vtbl_c0a17c;
extern "C" int g_vtbl_c0a160;

// ---------------------------------------------------------------------------
// 8-byte-stride table.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x007c5990 ?AtA@Stride8@exe_ae@@QAEPAUE8@2@H@Z size=12
E8* Stride8::AtA(int i) {
    return m_data + i;
}

// FUNCTION: SpinTires.exe 0x007d0290 ?AtB@Stride8@exe_ae@@QAEPAUE8@2@H@Z size=12
E8* Stride8::AtB(int i) {
    return m_data + i;
}

// FUNCTION: SpinTires.exe 0x007d7e10 ?AtC@Stride8@exe_ae@@QAEPAUE8@2@H@Z size=12
E8* Stride8::AtC(int i) {
    return m_data + i;
}

// FUNCTION: SpinTires.exe 0x007d7eb0 ?AtD@Stride8@exe_ae@@QAEPAUE8@2@H@Z size=12
E8* Stride8::AtD(int i) {
    return m_data + i;
}

// ---------------------------------------------------------------------------
// Pair array field access.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x007c5cf0 ?GetBA@PairArrayA@exe_ae@@QBEHH@Z size=13
s32 PairArrayA::GetBA(int i) const {
    return m_data[i].m_b;
}

// FUNCTION: SpinTires.exe 0x007d8cb0 ?GetBB@PairArrayA@exe_ae@@QBEHH@Z size=13
s32 PairArrayA::GetBB(int i) const {
    return m_data[i].m_b;
}

// ---------------------------------------------------------------------------
// { 0, 0, -1 } initialisers.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x007c5e70 ??0TripleFfA@exe_ae@@QAE@XZ size=23
TripleFfA::TripleFfA() : m_a(0), m_b(0), m_c(0xffffffffu) {}

// FUNCTION: SpinTires.exe 0x007d8e70 ??0TripleFfB@exe_ae@@QAE@XZ size=23
TripleFfB::TripleFfB() : m_a(0), m_b(0), m_c(0xffffffffu) {}

// ---------------------------------------------------------------------------
// Polymorphic headers with flag word.
// ---------------------------------------------------------------------------

// Residue: target `mov dword ptr [eax], 0xc05e5c` vs base `mov [eax+0x8], ecx` (referent).
// FUNCTION: SpinTires.exe 0x007c6170 ??0VtBigA@exe_ae@@QAE@XZ size=42
VtBaseA::VtBaseA() : m_flags(1) {}

VtBigA::VtBigA() {
    m_8 = 0;
    m_C = 0;
    m_10 = 0x80000000u;
    m_14 = -1;
    m_18 = -1;
}

// Residue: target `mov dword ptr [eax], 0xc05e68` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x007c6360 ??0VtBigB@exe_ae@@QAE@XZ size=33
VtBigB::VtBigB() {
    m_flags = 1;
    m_8 = 0;
    m_C = 0;
    m_10 = 0x80000000u;
}

// ---------------------------------------------------------------------------
// Vtable-only constructors.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x007cb6e0 ??0VtArgA@exe_ae@@QAE@H@Z size=11
VtArgA::VtArgA(int) {
    m_vt = &g_vtbl_c09438;
}

// FUNCTION: SpinTires.exe 0x007cb770 ??0VtArgB@exe_ae@@QAE@H@Z size=11
// RELOC: 0x4 DIR32 _g_vtbl_c09444
VtArgB::VtArgB(int) {
    m_vt = &g_vtbl_c09444;
}

// FUNCTION: SpinTires.exe 0x007cc0c0 ??0VtArgC@exe_ae@@QAE@H@Z size=11
// RELOC: 0x4 DIR32 _g_vtbl_c09450
VtArgC::VtArgC(int) {
    m_vt = &g_vtbl_c09450;
}

// FUNCTION: SpinTires.exe 0x007cc4c0 ??0VtArgD@exe_ae@@QAE@H@Z size=11
// RELOC: 0x4 DIR32 _g_vtbl_c0947c
VtArgD::VtArgD(int) {
    m_vt = &g_vtbl_c0947c;
}

// FUNCTION: SpinTires.exe 0x007cc7c0 ??0VtArgE@exe_ae@@QAE@H@Z size=11
// RELOC: 0x4 DIR32 _g_vtbl_c0950c
VtArgE::VtArgE(int) {
    m_vt = &g_vtbl_c0950c;
}

// FUNCTION: SpinTires.exe 0x007cc890 ??0VtArgF@exe_ae@@QAE@H@Z size=11
// RELOC: 0x4 DIR32 _g_vtbl_c09518
VtArgF::VtArgF(int) {
    m_vt = &g_vtbl_c09518;
}

// FUNCTION: SpinTires.exe 0x007ccc60 ??0VtArgG@exe_ae@@QAE@H@Z size=11
// RELOC: 0x4 DIR32 _g_vtbl_c09524
VtArgG::VtArgG(int) {
    m_vt = &g_vtbl_c09524;
}

// FUNCTION: SpinTires.exe 0x007ccca0 ??0VtArgH@exe_ae@@QAE@H@Z size=11
// RELOC: 0x4 DIR32 _g_vtbl_c09530
VtArgH::VtArgH(int) {
    m_vt = &g_vtbl_c09530;
}

// FUNCTION: SpinTires.exe 0x007cd830 ??0VtNoArgA@exe_ae@@QAE@XZ size=9
// RELOC: 0x4 DIR32 _g_vtbl_c09dec
VtNoArgA::VtNoArgA() {
    m_vt = &g_vtbl_c09dec;
}

// ---------------------------------------------------------------------------
// Multi-vtable constructors.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x007cb590 ?Reset@MultiVtA@exe_ae@@QAEXXZ size=35
// RELOC: 0x3 DIR32 _g_vtbl_bf64e0
// RELOC: 0xa DIR32 _g_vtbl_bf6500
// RELOC: 0x11 DIR32 _g_vtbl_bf64ec
// RELOC: 0x18 DIR32 _g_vtbl_bf64d4
// RELOC: 0x1e DIR32 _g_vtbl_bece58
void MultiVtA::Reset() {
    m_p14 = &g_vtbl_bf64e0;
    m_p10 = &g_vtbl_bf6500;
    m_pC = &g_vtbl_bf64ec;
    m_p8 = &g_vtbl_bf64d4;
    m_p0 = &g_vtbl_bece58;
}

// FUNCTION: SpinTires.exe 0x007cb410 ??0MultiVtB@exe_ae@@QAE@H@Z size=81
// RELOC: 0x5 DIR32 ??_7MB1@exe_ae@@6B@
// RELOC: 0xc DIR32 ??_7MB2@exe_ae@@6B@
// RELOC: 0x13 DIR32 ??_7MB3@exe_ae@@6B@
// RELOC: 0x1a DIR32 ??_7MB4@exe_ae@@6B@
// RELOC: 0x21 DIR32 ??_7MB5@exe_ae@@6B@
// RELOC: 0x27 DIR32 ??_7MultiVtB@exe_ae@@6BMB0@1@@
// RELOC: 0x2e DIR32 ??_7MultiVtB@exe_ae@@6BMB1@1@@
// RELOC: 0x35 DIR32 ??_7MultiVtB@exe_ae@@6BMB2@1@@
// RELOC: 0x3c DIR32 ??_7MultiVtB@exe_ae@@6BMB3@1@@
// RELOC: 0x43 DIR32 ??_7MultiVtB@exe_ae@@6BMB4@1@@
// RELOC: 0x4a DIR32 ??_7MultiVtB@exe_ae@@6BMB5@1@@
MultiVtB::MultiVtB(int) {}

// FUNCTION: SpinTires.exe 0x007cb540 ??0MultiVtC@exe_ae@@QAE@H@Z size=67
MultiVtC::MultiVtC(int) {}

// FUNCTION: SpinTires.exe 0x007cc540 ??0MultiVtD@exe_ae@@QAE@H@Z size=81
MultiVtD::MultiVtD(int) {}

// FUNCTION: SpinTires.exe 0x007d1ac0 ??0MultiVtE@exe_ae@@QAE@H@Z size=53
MultiVtE::MultiVtE(int) {}

// FUNCTION: SpinTires.exe 0x007ca8b0 ?ResetMultiVtA@exe_ae@@YAXPAUMultiVtC2@1@@Z size=71
// RELOC: 0xb DIR32 ??_7MB1@exe_ae@@6B@
// RELOC: 0x12 DIR32 ??_7MB2@exe_ae@@6B@
// RELOC: 0x19 DIR32 ??_7MB3@exe_ae@@6B@
// RELOC: 0x20 DIR32 ??_7MB4@exe_ae@@6B@
// RELOC: 0x26 DIR32 ??_7MultiVtC2@exe_ae@@6BMB0@1@@
// RELOC: 0x2d DIR32 ??_7MultiVtC2@exe_ae@@6BMB1@1@@
// RELOC: 0x34 DIR32 ??_7MultiVtC2@exe_ae@@6BMB2@1@@
// RELOC: 0x3b DIR32 ??_7MultiVtC2@exe_ae@@6BMB3@1@@
// RELOC: 0x42 DIR32 ??_7MultiVtC2@exe_ae@@6BMB4@1@@
void ResetMultiVtA(MultiVtC2* p) {
    if (p) {
        new (p) MultiVtC2();
    }
}

// FUNCTION: SpinTires.exe 0x007d0210 ?SetSlot@SlotArrayA@exe_ae@@QAEXHABUE16@2@@Z size=41
void SlotArrayA::SetSlot(int i, const E16& v) {
    m_slots[i + 2] = v;
}

// ---------------------------------------------------------------------------
// Word-array element.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x007d1960 ?Get@ArrAt4@exe_ae@@QBEHH@Z size=11
int ArrAt4::Get(int i) const {
    return m_arr[i];
}

// FUNCTION: SpinTires.exe 0x007d1970 ?GetWord@Obj28@exe_ae@@QBEHXZ size=8
int Obj28::GetWord() const {
    return m_node->m_w;
}

// ---------------------------------------------------------------------------
// Lexicographic pair compare.
// ---------------------------------------------------------------------------

// Residue: target `mov eax, [esp+0x8]` vs base `mov edx, [esp+0x8]` (register/schedule).
// FUNCTION: SpinTires.exe 0x007d1980 ?PairLess@exe_ae@@YAPA_NPA_NPBUPair32@1@1@Z size=42
bool* PairLess(bool* out, const Pair32* a, const Pair32* b) {
    *out = !(a->m_hi > b->m_hi || (a->m_hi == b->m_hi && a->m_lo >= b->m_lo));
    return out;
}

// FUNCTION: SpinTires.exe 0x007d19b0 ?KeyLess@exe_ae@@YAPA_NPA_NPBUCmpD0@1@1@Z size=30
bool* KeyLess(bool* out, const CmpD0* a, const CmpD0* b) {
    *out = a->m_key < b->m_key;
    return out;
}

// ---------------------------------------------------------------------------
// Five-word zero initialiser.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x007d2c80 ??0FiveWords@exe_ae@@QAE@XZ size=19
FiveWords::FiveWords() {
    m_v[0] = 0;
    m_v[1] = 0;
    m_v[2] = 0;
    m_v[3] = 0;
    m_v[4] = 0;
}

// ---------------------------------------------------------------------------
// Ring buffer pop-front.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x007d2ca0 ?Pop@Ring@exe_ae@@QAEXPAH@Z size=38
void Ring::Pop(int* out) {
    *out = m_data[m_head];
    ++m_head;
    --m_size;
    if (m_head == m_capacity) {
        m_head = 0;
    }
}

// ---------------------------------------------------------------------------
// Null tests through an out-parameter.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x007d2cd0 ?IsZero@Bits10@exe_ae@@QBEPA_NPA_N@Z size=16
bool* Bits10::IsZero(bool* out) const {
    *out = m_field == 0;
    return out;
}

// FUNCTION: SpinTires.exe 0x007d4a20 ?Has@Has60@exe_ae@@QBEPA_NPA_N@Z size=16
bool* Has60::Has(bool* out) const {
    *out = m_field != 0;
    return out;
}

// FUNCTION: SpinTires.exe 0x007d7ac0 ?Has@Has8@exe_ae@@QBEPA_NPA_N@Z size=16
bool* Has8::Has(bool* out) const {
    *out = m_field != 0;
    return out;
}

// ---------------------------------------------------------------------------
// Float defaults from a global constant.
// ---------------------------------------------------------------------------

// Residue: target `<nop>` vs base `fstp dword ptr [eax+0x10], st` (FP/frame/EH).
// FUNCTION: SpinTires.exe 0x007d3b70 ??0TwoF@exe_ae@@QAE@XZ size=15
// RELOC: 0x2 DIR32 _g_beff60
// RELOC: 0x9 DIR32 _g_beff60
TwoF::TwoF() {
    m_a = g_beff60;
    m_b = g_beff60;
}

// ---------------------------------------------------------------------------
// Span erase-from-index (shift tail left by one element).
// ---------------------------------------------------------------------------

// Residue: target `<nop>` vs base `lea ecx, [ecx+edx*0x4]` (register/schedule).
// FUNCTION: SpinTires.exe 0x007d4a30 ?EraseFrom@Span4A@exe_ae@@QAEXH@Z size=53
void Span4A::EraseFrom(int index) {
    --m_count;
    memcpy(&m_data[index], &m_data[index + 1], (m_count - index) * 4);
}

// FUNCTION: SpinTires.exe 0x007d9dd0 ?EndB@Span4A@exe_ae@@QAEPAHXZ size=9
s32* Span4A::EndB() {
    return m_data + m_count;
}

// ---------------------------------------------------------------------------
// Small initialisers.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x007d6510 ??0TwoInit@exe_ae@@QAE@XZ size=13
TwoInit::TwoInit() {
    m_b0 = 0;
    m_d4 = 0;
}

// FUNCTION: SpinTires.exe 0x007d6520 ??0BytesInit@exe_ae@@QAE@XZ size=24
BytesInit::BytesInit() {
    m_b0 = 0;
    m_b1 = 0;
    m_d4 = 0;
    m_b8 = 1;
    m_b9 = 1;
    m_bA = 0;
}

// FUNCTION: SpinTires.exe 0x007d7d70 ??0TripleNeg@exe_ae@@QAE@XZ size=17
TripleNeg::TripleNeg() {
    m_a = -1;
    m_b = 0;
    m_c = 0;
}

// ---------------------------------------------------------------------------
// Default-fill of 12-byte triples.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x007d7ed0 ?FillTriples@exe_ae@@YAXPAUTriple@1@H@Z size=41
void FillTriples(Triple* p, int count) {
    if (count > 0) {
        do {
            if (p) {
                p->m_a = -1;
                p->m_b = 0;
                p->m_c = 0;
            }
            ++p;
        } while (--count);
    }
}

// ---------------------------------------------------------------------------
// Signed compare through an out-parameter.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x007d8cc0 ?LessEqual@Cmp8@exe_ae@@QBEPA_NPA_NH@Z size=19
bool* Cmp8::LessEqual(bool* out, int v) const {
    *out = v <= m_field;
    return out;
}

// ---------------------------------------------------------------------------
// Single-word constructors.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x007dc430 ??0Field0CtorA@exe_ae@@QAE@H@Z size=11
Field0CtorA::Field0CtorA(int v) : m_v(v) {}

// FUNCTION: SpinTires.exe 0x007dc4c0 ??0Field0CtorB@exe_ae@@QAE@H@Z size=11
Field0CtorB::Field0CtorB(int v) : m_v(v) {}

// ---------------------------------------------------------------------------
// Linear search for a word.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x007cd870 ?FindA@FindArray@exe_ae@@QBEHPBHHH@Z size=51
int FindArray::FindA(const int* value, int start, int end) const {
    if (end < 0) {
        end = m_count;
    }
    for (; start < end; ++start) {
        if (m_data[start] == *value) {
            return start;
        }
    }
    return -1;
}

// FUNCTION: SpinTires.exe 0x007cd940 ?FindB@FindArray@exe_ae@@QBEHPBHHH@Z size=51
int FindArray::FindB(const int* value, int start, int end) const {
    if (end < 0) {
        end = m_count;
    }
    for (; start < end; ++start) {
        if (m_data[start] == *value) {
            return start;
        }
    }
    return -1;
}

// FUNCTION: SpinTires.exe 0x007dd050 ?FindC@FindArray@exe_ae@@QBEHPBHHH@Z size=51
int FindArray::FindC(const int* value, int start, int end) const {
    if (end < 0) {
        end = m_count;
    }
    for (; start < end; ++start) {
        if (m_data[start] == *value) {
            return start;
        }
    }
    return -1;
}

// FUNCTION: SpinTires.exe 0x007dd090 ?SetB@FirstInt@exe_ae@@QAEXH@Z size=9
void FirstInt::SetB(int v) {
    m_first = v;
}

// ---------------------------------------------------------------------------
// Empty test: both words null.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x007dd490 ?IsEmpty@EmptyCheck@exe_ae@@QBEHXZ size=21
int EmptyCheck::IsEmpty() const {
    return m_fieldC == 0 && m_field8 == 0;
}

// ---------------------------------------------------------------------------
// 8-byte global table lookup.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x007dd5b0 ?Lookup@exe_ae@@YA_JH@Z size=19
__int64 Lookup(int i) {
    return g_table_c0b458[i];
}

// ---------------------------------------------------------------------------
// Inverted pair.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x007dd640 ?Get@NotPair@exe_ae@@QBE_JXZ size=11
__int64 NotPair::Get() const {
    return ~*(const __int64*)&m_lo;
}

// ---------------------------------------------------------------------------
// Polymorphic headers with inverted words.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x007dd580 ??0VtNotA@exe_ae@@QAE@HH@Z size=38
VtNotA::VtNotA(int a, int b) {
    m_flags = 1;
    m_vt = &g_vtbl_c0a7d0;
    m_a = ~(u32)a;
    m_b = ~(u32)b;
}

// FUNCTION: SpinTires.exe 0x007dd850 ??0VtNotB@exe_ae@@QAE@HH@Z size=38
VtNotB::VtNotB(int a, int b) {
    m_flags = 1;
    m_a = ~(u32)a;
    m_b = ~(u32)b;
    m_vt = &g_vtbl_c0a7f4;
}

// FUNCTION: SpinTires.exe 0x007dd8f0 ??0VtNotC@exe_ae@@QAE@HH@Z size=42
VtNotC::VtNotC(int a, int b) {
    m_flags = 1;
    m_a = ~(u32)a;
    m_b = ~(u32)b;
    m_vt = &g_vtbl_c0a7f4;
    m_flag10 = 1;
}

// ---------------------------------------------------------------------------
// Padded triple initialiser.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x007dec60 ??0PadCtor@exe_ae@@QAE@XZ size=18
PadCtor::PadCtor() {
    m_a = 0;
    m_b = 0;
    m_c = 0x80000000u;
}


// FUNCTION: SpinTires.exe 0x007d68c0 ??0VtBigC@exe_ae@@QAE@XZ size=36
VtBigC::VtBigC() {
    m_flags = 1;
    m_vt = &g_vtbl_c09450;
    m_C = 0;
    m_10 = 0;
    m_14 = 0x80000000u;
    m_8 = 0;
}

// Residue: target `mov dword ptr [eax], 0xc0947c` vs base `mov ecx, 0x1` (register/schedule).
// FUNCTION: SpinTires.exe 0x007d90b0 ??0VtBigD@exe_ae@@QAE@XZ size=52
VtBigD::VtBigD() {
    m_vt = &g_vtbl_c0947c;
    m_flags = 1;
    m_8 = 0;
    m_C = 0;
    m_10 = 0x80000000u;
    m_14 = 0;
    m_18 = 0;
    m_1C = 0x80000000u;
    m_20 = 0;
    m_24 = 0;
    m_28 = 0x80000000u;
}




// ---------------------------------------------------------------------------
// Blocked / not byte-exact (NOT annotated, or annotated as near matches):
//
// x87 FUCOMI + FCMOV selects (never emitted by MSVC 9.0 SP1 from C++; see
// PROJECT.md section 5.8 - document and stop):
//   0x007c15b0 (23B)  fcmovnb  float max
//   0x007ce3a0 (23B)  fcmovnb  float max
//   0x007ce3c0 (23B)  fcmovb   float min
//   0x007ded70 (23B)  fcmovnb  float max
//   0x007ded90 (23B)  fcmovb   float min
//
// Register/schedule walls (annotated; exact instruction multiset, different
// register or induction-pointer choice):
//   0x007c0af0 (117B) ??0CopyBlockA  the target normalises the source pointer
//       to +0x40 (`add ecx,0x40`) and copies 0x10..0x4c from negative
//       displacements; cl.exe keeps the source at +0x0. A 64-byte struct copy
//       is folded to `rep movsl`, a 16-iteration loop is not unrolled.
//   0x007c0cf0 (222B) FillBigElements (84%)  the target biases the element
//       induction pointer by +0x38 (`lea edx,[eax-0x38]` for the null test,
//       stores at eax-0x38..eax+0x54); cl.exe keeps the element pointer
//       unbiased.
//   0x007c6170 (42B) ??0VtBigA   target stores the vtable slot before the +8
//       and +0xc word stores; cl.exe sinks it after them.
//   0x007c6360 (33B) ??0VtBigB   same vtable-store sinking (69%).
//   0x007d90b0 (52B) ??0VtBigD   same vtable-store sinking (91%).
//   0x007d1980 (42B) PairLess    target keeps the second pair in ecx; cl.exe
//       uses esi and pushes it (66%).
//   0x007d3b70 (15B) ??0TwoF     target loads the global once and stores it
//       twice (fsts + fstps); every source form reloads (44%).
//   0x007d4a30 (53B) EraseFrom   target inlines a dword memcpy expansion
//       (`dec/shr 2/inc`); cl.exe emits `call _memcpy` for a variable size.
// ---------------------------------------------------------------------------
} // namespace exe_ae
