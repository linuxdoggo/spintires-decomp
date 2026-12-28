#include "exe/exe_ae.h"
#include "exe/exe_o.h"
#include "exe/wave38_destroy.h"
#include "exe/wave38_obj8.h"
#include <math.h>
#include <string.h>
#include <new>
#include <math.h>

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(u32 index);
struct S_Call_7da110 { void* F(int arg); };
struct S_Call_7db1d0 { void* F(int arg); };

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




// === COVERAGE BLOCK START (generated) ===
// Small leaf/dispatch/container shapes claimed from analysis/SpinTires.exe/functions.tsv.
// Each name is unique; the numeric suffix is the retail VA.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

#define EMPTY_LEAF(name) void name() {}
#define SELF_LEAF(name) struct name { void* Get(); }; void* name::Get() { return this; }
#define SELFRET4_LEAF(name) struct name { void* Get(int); }; void* name::Get(int) { return this; }
#define GET0_LEAF(name) struct name { int m; int Get() const; }; DECOMP_OFFSET_ASSERT(name, m, 0); int name::Get() const { return m; }
#define GETN_LEAF(name, off) struct name { char pad[off]; int m; int Get() const; }; DECOMP_OFFSET_ASSERT(name, m, off); int name::Get() const { return m; }
#define LEAN_LEAF(name, off) struct name { char pad[off]; int m; int* Get(); }; DECOMP_OFFSET_ASSERT(name, m, off); int* name::Get() { return &m; }
#define ARG2_LEAF(name) int name(int a, int b) { return b; }
#define STD1_LEAF(name) void __stdcall name(int) {}
#define STD2_LEAF(name) void __stdcall name(int, int) {}

#define PTRGET_LEAF(name) struct name { int* m_p; int Get(); }; DECOMP_OFFSET_ASSERT(name, m_p, 0); int name::Get() { return *m_p; }
#define PTRGET8_LEAF(name) struct name { int* m_p; int Get(); }; int name::Get() { return m_p[2]; }
#define MASKGET_LEAF(name, off) struct name { char pad[off]; int m; int Get() const; }; DECOMP_OFFSET_ASSERT(name, m, off); int name::Get() const { return m & ~1; }
#define FLOATGET_LEAF(name, off) struct name { char pad[off]; float m; float Get() const; }; DECOMP_OFFSET_ASSERT(name, m, off); float name::Get() const { return m; }
#define SXBYTE_LEAF(name) struct name { signed char m; int Get() const; }; DECOMP_OFFSET_ASSERT(name, m, 0); int name::Get() const { return m; }
#define BYTEGET_LEAF(name) struct name { char m; char Get() const; }; DECOMP_OFFSET_ASSERT(name, m, 0); char name::Get() const { return m; }
#define AND2_LEAF(name, off) struct name { char pad[off]; unsigned char m; void Clear(); }; DECOMP_OFFSET_ASSERT(name, m, off); void name::Clear() { m &= ~2; }
#define OR2RET4_LEAF(name, off) struct name { char pad[off]; unsigned char m; void Set(int); }; DECOMP_OFFSET_ASSERT(name, m, off); void name::Set(int) { m |= 2; }
struct VBase13 { virtual void M(int) = 0; };
#define DISPATCH13(name) void name(VBase13* p) { p->M(0); }

struct RetTLS { int f0; short f4; };
struct ArgTLS { int f0; unsigned short f4; };
struct VObjTLS { virtual void v0(); virtual RetTLS* v1(int); virtual void v2(ArgTLS*, int); };
struct TDataTLS { char pad[0x2c]; VObjTLS* m_obj; };
#define TLS34_LEAF(name) void name(int x) { TDataTLS* td = (TDataTLS*)TlsGetValue(*reinterpret_cast<unsigned long*>(0x00CBA834)); RetTLS* r = td->m_obj->v1(x); r->f4 = (short)x; }
#define TLS35_LEAF(name) void name(ArgTLS* a) { TDataTLS* td = (TDataTLS*)TlsGetValue(*reinterpret_cast<unsigned long*>(0x00CBA834)); td->m_obj->v2(a, a->f4); }

struct IAlloc58 { virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3(); virtual void Free(void*, int); };
#define REL58_LEAF(name) struct name { void* m_data; int m_count; unsigned m_cap; void Release(IAlloc58*); }; \
    void name::Release(IAlloc58* a) { unsigned cap = m_cap; m_count = 0; \
        if (!(cap & 0x80000000u)) a->Free(m_data, (cap & 0x3fffffffu) * 4); \
        m_data = 0; m_cap = 0x80000000u; }

// FUNCTION: SpinTires.exe 0x007c0900 ?Empty_7c0900@exe_ae@@YAXXZ
EMPTY_LEAF(Empty_7c0900)
// FUNCTION: SpinTires.exe 0x007c0950 ?Empty_7c0950@exe_ae@@YAXXZ
EMPTY_LEAF(Empty_7c0950)
// FUNCTION: SpinTires.exe 0x007c09a0 ?Empty_7c09a0@exe_ae@@YAXXZ
EMPTY_LEAF(Empty_7c09a0)
// FUNCTION: SpinTires.exe 0x007c0a20 ?Empty_7c0a20@exe_ae@@YAXXZ
EMPTY_LEAF(Empty_7c0a20)
// FUNCTION: SpinTires.exe 0x007c5980 ?Empty_7c5980@exe_ae@@YAXXZ
EMPTY_LEAF(Empty_7c5980)
// FUNCTION: SpinTires.exe 0x007c59f0 ?Empty_7c59f0@exe_ae@@YAXXZ
EMPTY_LEAF(Empty_7c59f0)
// FUNCTION: SpinTires.exe 0x007c5a70 ?Empty_7c5a70@exe_ae@@YAXXZ
EMPTY_LEAF(Empty_7c5a70)
// FUNCTION: SpinTires.exe 0x007c5a80 ?Empty_7c5a80@exe_ae@@YAXXZ
EMPTY_LEAF(Empty_7c5a80)
// FUNCTION: SpinTires.exe 0x007c5af0 ?Empty_7c5af0@exe_ae@@YAXXZ
EMPTY_LEAF(Empty_7c5af0)
// FUNCTION: SpinTires.exe 0x007c9800 ?Empty_7c9800@exe_ae@@YAXXZ
EMPTY_LEAF(Empty_7c9800)
// FUNCTION: SpinTires.exe 0x007ca3f0 ?Empty_7ca3f0@exe_ae@@YAXXZ
EMPTY_LEAF(Empty_7ca3f0)
// FUNCTION: SpinTires.exe 0x007ca470 ?Empty_7ca470@exe_ae@@YAXXZ
EMPTY_LEAF(Empty_7ca470)
// FUNCTION: SpinTires.exe 0x007ca490 ?Empty_7ca490@exe_ae@@YAXXZ
EMPTY_LEAF(Empty_7ca490)
// FUNCTION: SpinTires.exe 0x007ca5d0 ?Empty_7ca5d0@exe_ae@@YAXXZ
EMPTY_LEAF(Empty_7ca5d0)
// FUNCTION: SpinTires.exe 0x007caac0 ?Empty_7caac0@exe_ae@@YAXXZ
EMPTY_LEAF(Empty_7caac0)
// FUNCTION: SpinTires.exe 0x007caad0 ?Empty_7caad0@exe_ae@@YAXXZ
EMPTY_LEAF(Empty_7caad0)
// FUNCTION: SpinTires.exe 0x007cacc0 ?Empty_7cacc0@exe_ae@@YAXXZ
EMPTY_LEAF(Empty_7cacc0)
// FUNCTION: SpinTires.exe 0x007cacd0 ?Empty_7cacd0@exe_ae@@YAXXZ
EMPTY_LEAF(Empty_7cacd0)
// FUNCTION: SpinTires.exe 0x007cace0 ?Empty_7cace0@exe_ae@@YAXXZ
EMPTY_LEAF(Empty_7cace0)
// FUNCTION: SpinTires.exe 0x007cacf0 ?Empty_7cacf0@exe_ae@@YAXXZ
EMPTY_LEAF(Empty_7cacf0)
// FUNCTION: SpinTires.exe 0x007cad00 ?Empty_7cad00@exe_ae@@YAXXZ
EMPTY_LEAF(Empty_7cad00)
// FUNCTION: SpinTires.exe 0x007cad10 ?Empty_7cad10@exe_ae@@YAXXZ
EMPTY_LEAF(Empty_7cad10)
// FUNCTION: SpinTires.exe 0x007cad20 ?Empty_7cad20@exe_ae@@YAXXZ
EMPTY_LEAF(Empty_7cad20)
// FUNCTION: SpinTires.exe 0x007cad30 ?Empty_7cad30@exe_ae@@YAXXZ
EMPTY_LEAF(Empty_7cad30)
// FUNCTION: SpinTires.exe 0x007cad40 ?Empty_7cad40@exe_ae@@YAXXZ
EMPTY_LEAF(Empty_7cad40)
// FUNCTION: SpinTires.exe 0x007cad80 ?Empty_7cad80@exe_ae@@YAXXZ
EMPTY_LEAF(Empty_7cad80)
// FUNCTION: SpinTires.exe 0x007cadc0 ?Empty_7cadc0@exe_ae@@YAXXZ
EMPTY_LEAF(Empty_7cadc0)
// FUNCTION: SpinTires.exe 0x007cadd0 ?Empty_7cadd0@exe_ae@@YAXXZ
EMPTY_LEAF(Empty_7cadd0)
// FUNCTION: SpinTires.exe 0x007cade0 ?Empty_7cade0@exe_ae@@YAXXZ
EMPTY_LEAF(Empty_7cade0)
// FUNCTION: SpinTires.exe 0x007cb030 ?Empty_7cb030@exe_ae@@YAXXZ
EMPTY_LEAF(Empty_7cb030)
// FUNCTION: SpinTires.exe 0x007cb040 ?Empty_7cb040@exe_ae@@YAXXZ
EMPTY_LEAF(Empty_7cb040)
// FUNCTION: SpinTires.exe 0x007cb050 ?Empty_7cb050@exe_ae@@YAXXZ
EMPTY_LEAF(Empty_7cb050)
// FUNCTION: SpinTires.exe 0x007cb060 ?Empty_7cb060@exe_ae@@YAXXZ
EMPTY_LEAF(Empty_7cb060)
// FUNCTION: SpinTires.exe 0x007cb070 ?Empty_7cb070@exe_ae@@YAXXZ
EMPTY_LEAF(Empty_7cb070)
// FUNCTION: SpinTires.exe 0x007cb080 ?Empty_7cb080@exe_ae@@YAXXZ
EMPTY_LEAF(Empty_7cb080)
// FUNCTION: SpinTires.exe 0x007cb090 ?Empty_7cb090@exe_ae@@YAXXZ
EMPTY_LEAF(Empty_7cb090)
// FUNCTION: SpinTires.exe 0x007cb0a0 ?Empty_7cb0a0@exe_ae@@YAXXZ
EMPTY_LEAF(Empty_7cb0a0)
// FUNCTION: SpinTires.exe 0x007cb0b0 ?Empty_7cb0b0@exe_ae@@YAXXZ
EMPTY_LEAF(Empty_7cb0b0)
// FUNCTION: SpinTires.exe 0x007cd860 ?Empty_7cd860@exe_ae@@YAXXZ
EMPTY_LEAF(Empty_7cd860)
// FUNCTION: SpinTires.exe 0x007cd8d0 ?Empty_7cd8d0@exe_ae@@YAXXZ
EMPTY_LEAF(Empty_7cd8d0)
// FUNCTION: SpinTires.exe 0x007cd910 ?Empty_7cd910@exe_ae@@YAXXZ
EMPTY_LEAF(Empty_7cd910)
// FUNCTION: SpinTires.exe 0x007cd9b0 ?Empty_7cd9b0@exe_ae@@YAXXZ
EMPTY_LEAF(Empty_7cd9b0)
// FUNCTION: SpinTires.exe 0x007cdaa0 ?Empty_7cdaa0@exe_ae@@YAXXZ
EMPTY_LEAF(Empty_7cdaa0)
// FUNCTION: SpinTires.exe 0x007d0280 ?Empty_7d0280@exe_ae@@YAXXZ
EMPTY_LEAF(Empty_7d0280)
// FUNCTION: SpinTires.exe 0x007d02f0 ?Empty_7d02f0@exe_ae@@YAXXZ
EMPTY_LEAF(Empty_7d02f0)
// FUNCTION: SpinTires.exe 0x007d2370 ?Empty_7d2370@exe_ae@@YAXXZ
EMPTY_LEAF(Empty_7d2370)
// FUNCTION: SpinTires.exe 0x007d2410 ?Empty_7d2410@exe_ae@@YAXXZ
EMPTY_LEAF(Empty_7d2410)
// FUNCTION: SpinTires.exe 0x007d26a0 ?Empty_7d26a0@exe_ae@@YAXXZ
EMPTY_LEAF(Empty_7d26a0)
// FUNCTION: SpinTires.exe 0x007d3be0 ?Empty_7d3be0@exe_ae@@YAXXZ
EMPTY_LEAF(Empty_7d3be0)
// FUNCTION: SpinTires.exe 0x007d3c20 ?Empty_7d3c20@exe_ae@@YAXXZ
EMPTY_LEAF(Empty_7d3c20)
// FUNCTION: SpinTires.exe 0x007d58b0 ?Empty_7d58b0@exe_ae@@YAXXZ
EMPTY_LEAF(Empty_7d58b0)
// FUNCTION: SpinTires.exe 0x007d5900 ?Empty_7d5900@exe_ae@@YAXXZ
EMPTY_LEAF(Empty_7d5900)
// FUNCTION: SpinTires.exe 0x007d7e80 ?Empty_7d7e80@exe_ae@@YAXXZ
EMPTY_LEAF(Empty_7d7e80)
// FUNCTION: SpinTires.exe 0x007d7f00 ?Empty_7d7f00@exe_ae@@YAXXZ
EMPTY_LEAF(Empty_7d7f00)
// FUNCTION: SpinTires.exe 0x007d7f50 ?Empty_7d7f50@exe_ae@@YAXXZ
EMPTY_LEAF(Empty_7d7f50)
// FUNCTION: SpinTires.exe 0x007d7f80 ?Empty_7d7f80@exe_ae@@YAXXZ
EMPTY_LEAF(Empty_7d7f80)
// FUNCTION: SpinTires.exe 0x007dd020 ?Empty_7dd020@exe_ae@@YAXXZ
EMPTY_LEAF(Empty_7dd020)
// FUNCTION: SpinTires.exe 0x007dd0e0 ?Empty_7dd0e0@exe_ae@@YAXXZ
EMPTY_LEAF(Empty_7dd0e0)
// FUNCTION: SpinTires.exe 0x007dd500 ?Empty_7dd500@exe_ae@@YAXXZ
EMPTY_LEAF(Empty_7dd500)
// FUNCTION: SpinTires.exe 0x007dd510 ?Empty_7dd510@exe_ae@@YAXXZ
EMPTY_LEAF(Empty_7dd510)
// FUNCTION: SpinTires.exe 0x007dd550 ?Empty_7dd550@exe_ae@@YAXXZ
EMPTY_LEAF(Empty_7dd550)
// FUNCTION: SpinTires.exe 0x007dd660 ?Empty_7dd660@exe_ae@@YAXXZ
EMPTY_LEAF(Empty_7dd660)
// FUNCTION: SpinTires.exe 0x007df920 ?Empty_7df920@exe_ae@@YAXXZ
EMPTY_LEAF(Empty_7df920)
// FUNCTION: SpinTires.exe 0x007df9b0 ?Empty_7df9b0@exe_ae@@YAXXZ
EMPTY_LEAF(Empty_7df9b0)
// FUNCTION: SpinTires.exe 0x007c5930 ?Get@Self_7c5930@exe_ae@@QAEPAXXZ
SELF_LEAF(Self_7c5930)
// FUNCTION: SpinTires.exe 0x007c64f0 ?Get@Self_7c64f0@exe_ae@@QAEPAXXZ
SELF_LEAF(Self_7c64f0)
// FUNCTION: SpinTires.exe 0x007c6570 ?Get@Self_7c6570@exe_ae@@QAEPAXXZ
SELF_LEAF(Self_7c6570)
// FUNCTION: SpinTires.exe 0x007c9700 ?Get@Self_7c9700@exe_ae@@QAEPAXXZ
SELF_LEAF(Self_7c9700)
// FUNCTION: SpinTires.exe 0x007cabd0 ?Get@Self_7cabd0@exe_ae@@QAEPAXXZ
SELF_LEAF(Self_7cabd0)
// FUNCTION: SpinTires.exe 0x007d2500 ?Get@Self_7d2500@exe_ae@@QAEPAXXZ
SELF_LEAF(Self_7d2500)
// FUNCTION: SpinTires.exe 0x007d25e0 ?Get@Self_7d25e0@exe_ae@@QAEPAXXZ
SELF_LEAF(Self_7d25e0)
// FUNCTION: SpinTires.exe 0x007d2c40 ?Get@Self_7d2c40@exe_ae@@QAEPAXXZ
SELF_LEAF(Self_7d2c40)
// FUNCTION: SpinTires.exe 0x007d2cf0 ?Get@Self_7d2cf0@exe_ae@@QAEPAXXZ
SELF_LEAF(Self_7d2cf0)
// FUNCTION: SpinTires.exe 0x007d3b80 ?Get@Self_7d3b80@exe_ae@@QAEPAXXZ
SELF_LEAF(Self_7d3b80)
// FUNCTION: SpinTires.exe 0x007d3ba0 ?Get@Self_7d3ba0@exe_ae@@QAEPAXXZ
SELF_LEAF(Self_7d3ba0)
// FUNCTION: SpinTires.exe 0x007d3c30 ?Get@Self_7d3c30@exe_ae@@QAEPAXXZ
SELF_LEAF(Self_7d3c30)
// FUNCTION: SpinTires.exe 0x007dd0c0 ?Get@Self_7dd0c0@exe_ae@@QAEPAXXZ
SELF_LEAF(Self_7dd0c0)
// FUNCTION: SpinTires.exe 0x007dd210 ?Get@Self_7dd210@exe_ae@@QAEPAXXZ
SELF_LEAF(Self_7dd210)
// FUNCTION: SpinTires.exe 0x007cabe0 ?Get@SelfRet4_7cabe0@exe_ae@@QAEPAXH@Z
SELFRET4_LEAF(SelfRet4_7cabe0)
// FUNCTION: SpinTires.exe 0x007cabf0 ?Get@SelfRet4_7cabf0@exe_ae@@QAEPAXH@Z
SELFRET4_LEAF(SelfRet4_7cabf0)
// FUNCTION: SpinTires.exe 0x007cac00 ?Get@SelfRet4_7cac00@exe_ae@@QAEPAXH@Z
SELFRET4_LEAF(SelfRet4_7cac00)
// FUNCTION: SpinTires.exe 0x007cac10 ?Get@SelfRet4_7cac10@exe_ae@@QAEPAXH@Z
SELFRET4_LEAF(SelfRet4_7cac10)
// FUNCTION: SpinTires.exe 0x007cac20 ?Get@SelfRet4_7cac20@exe_ae@@QAEPAXH@Z
SELFRET4_LEAF(SelfRet4_7cac20)
// FUNCTION: SpinTires.exe 0x007cac30 ?Get@SelfRet4_7cac30@exe_ae@@QAEPAXH@Z
SELFRET4_LEAF(SelfRet4_7cac30)
// FUNCTION: SpinTires.exe 0x007cac40 ?Get@SelfRet4_7cac40@exe_ae@@QAEPAXH@Z
SELFRET4_LEAF(SelfRet4_7cac40)
// FUNCTION: SpinTires.exe 0x007cac50 ?Get@SelfRet4_7cac50@exe_ae@@QAEPAXH@Z
SELFRET4_LEAF(SelfRet4_7cac50)
// FUNCTION: SpinTires.exe 0x007cac60 ?Get@SelfRet4_7cac60@exe_ae@@QAEPAXH@Z
SELFRET4_LEAF(SelfRet4_7cac60)
// FUNCTION: SpinTires.exe 0x007cac70 ?Get@SelfRet4_7cac70@exe_ae@@QAEPAXH@Z
SELFRET4_LEAF(SelfRet4_7cac70)
// FUNCTION: SpinTires.exe 0x007cac80 ?Get@SelfRet4_7cac80@exe_ae@@QAEPAXH@Z
SELFRET4_LEAF(SelfRet4_7cac80)
// FUNCTION: SpinTires.exe 0x007cac90 ?Get@SelfRet4_7cac90@exe_ae@@QAEPAXH@Z
SELFRET4_LEAF(SelfRet4_7cac90)
// FUNCTION: SpinTires.exe 0x007cad50 ?Get@SelfRet4_7cad50@exe_ae@@QAEPAXH@Z
SELFRET4_LEAF(SelfRet4_7cad50)
// FUNCTION: SpinTires.exe 0x007cad90 ?Get@SelfRet4_7cad90@exe_ae@@QAEPAXH@Z
SELFRET4_LEAF(SelfRet4_7cad90)
// FUNCTION: SpinTires.exe 0x007cb890 ?Get@SelfRet4_7cb890@exe_ae@@QAEPAXH@Z
SELFRET4_LEAF(SelfRet4_7cb890)
// FUNCTION: SpinTires.exe 0x007cb8a0 ?Get@SelfRet4_7cb8a0@exe_ae@@QAEPAXH@Z
SELFRET4_LEAF(SelfRet4_7cb8a0)
// FUNCTION: SpinTires.exe 0x007cb8b0 ?Get@SelfRet4_7cb8b0@exe_ae@@QAEPAXH@Z
SELFRET4_LEAF(SelfRet4_7cb8b0)
// FUNCTION: SpinTires.exe 0x007cb8c0 ?Get@SelfRet4_7cb8c0@exe_ae@@QAEPAXH@Z
SELFRET4_LEAF(SelfRet4_7cb8c0)
// FUNCTION: SpinTires.exe 0x007cb8d0 ?Get@SelfRet4_7cb8d0@exe_ae@@QAEPAXH@Z
SELFRET4_LEAF(SelfRet4_7cb8d0)
// FUNCTION: SpinTires.exe 0x007cb8e0 ?Get@SelfRet4_7cb8e0@exe_ae@@QAEPAXH@Z
SELFRET4_LEAF(SelfRet4_7cb8e0)
// FUNCTION: SpinTires.exe 0x007cb8f0 ?Get@SelfRet4_7cb8f0@exe_ae@@QAEPAXH@Z
SELFRET4_LEAF(SelfRet4_7cb8f0)
// FUNCTION: SpinTires.exe 0x007cb900 ?Get@SelfRet4_7cb900@exe_ae@@QAEPAXH@Z
SELFRET4_LEAF(SelfRet4_7cb900)
// FUNCTION: SpinTires.exe 0x007cb910 ?Get@SelfRet4_7cb910@exe_ae@@QAEPAXH@Z
SELFRET4_LEAF(SelfRet4_7cb910)
// FUNCTION: SpinTires.exe 0x007cb920 ?Get@SelfRet4_7cb920@exe_ae@@QAEPAXH@Z
SELFRET4_LEAF(SelfRet4_7cb920)
// FUNCTION: SpinTires.exe 0x007cb930 ?Get@SelfRet4_7cb930@exe_ae@@QAEPAXH@Z
SELFRET4_LEAF(SelfRet4_7cb930)
// FUNCTION: SpinTires.exe 0x007cb940 ?Get@SelfRet4_7cb940@exe_ae@@QAEPAXH@Z
SELFRET4_LEAF(SelfRet4_7cb940)
// FUNCTION: SpinTires.exe 0x007cc710 ?Get@SelfRet4_7cc710@exe_ae@@QAEPAXH@Z
SELFRET4_LEAF(SelfRet4_7cc710)
// FUNCTION: SpinTires.exe 0x007cc720 ?Get@SelfRet4_7cc720@exe_ae@@QAEPAXH@Z
SELFRET4_LEAF(SelfRet4_7cc720)
// FUNCTION: SpinTires.exe 0x007d22f0 ?Get@SelfRet4_7d22f0@exe_ae@@QAEPAXH@Z
SELFRET4_LEAF(SelfRet4_7d22f0)
// FUNCTION: SpinTires.exe 0x007d2560 ?Get@SelfRet4_7d2560@exe_ae@@QAEPAXH@Z
SELFRET4_LEAF(SelfRet4_7d2560)
// FUNCTION: SpinTires.exe 0x007c5a00 ?Get@Get0_7c5a00@exe_ae@@QBEHXZ
GET0_LEAF(Get0_7c5a00)
// FUNCTION: SpinTires.exe 0x007c5a60 ?Get@Get0_7c5a60@exe_ae@@QBEHXZ
GET0_LEAF(Get0_7c5a60)
// FUNCTION: SpinTires.exe 0x007c5d90 ?Get@Get0_7c5d90@exe_ae@@QBEHXZ
GET0_LEAF(Get0_7c5d90)
// FUNCTION: SpinTires.exe 0x007cd8e0 ?Get@Get0_7cd8e0@exe_ae@@QBEHXZ
GET0_LEAF(Get0_7cd8e0)
// FUNCTION: SpinTires.exe 0x007d22d0 ?Get@Get0_7d22d0@exe_ae@@QBEHXZ
GET0_LEAF(Get0_7d22d0)
// FUNCTION: SpinTires.exe 0x007d2300 ?Get@Get0_7d2300@exe_ae@@QBEHXZ
GET0_LEAF(Get0_7d2300)
// FUNCTION: SpinTires.exe 0x007d23a0 ?Get@Get0_7d23a0@exe_ae@@QBEHXZ
GET0_LEAF(Get0_7d23a0)
// FUNCTION: SpinTires.exe 0x007d7de0 ?Get@Get0_7d7de0@exe_ae@@QBEHXZ
GET0_LEAF(Get0_7d7de0)
// FUNCTION: SpinTires.exe 0x007dd0a0 ?Get@Get0_7dd0a0@exe_ae@@QBEHXZ
GET0_LEAF(Get0_7dd0a0)
// FUNCTION: SpinTires.exe 0x007dd0b0 ?Get@Get0_7dd0b0@exe_ae@@QBEHXZ
GET0_LEAF(Get0_7dd0b0)
// FUNCTION: SpinTires.exe 0x007c0920 ?Get@GetN_7c0920@exe_ae@@QBEHXZ
GETN_LEAF(GetN_7c0920, 4)
// FUNCTION: SpinTires.exe 0x007c5840 ?Get@GetN_7c5840@exe_ae@@QBEHXZ
GETN_LEAF(GetN_7c5840, 52)
// FUNCTION: SpinTires.exe 0x007c59a0 ?Get@GetN_7c59a0@exe_ae@@QBEHXZ
GETN_LEAF(GetN_7c59a0, 4)
// FUNCTION: SpinTires.exe 0x007c9720 ?Get@GetN_7c9720@exe_ae@@QBEHXZ
GETN_LEAF(GetN_7c9720, 4)
// FUNCTION: SpinTires.exe 0x007cc7e0 ?Get@GetN_7cc7e0@exe_ae@@QBEHXZ
GETN_LEAF(GetN_7cc7e0, 4)
// FUNCTION: SpinTires.exe 0x007cd930 ?Get@GetN_7cd930@exe_ae@@QBEHXZ
GETN_LEAF(GetN_7cd930, 4)
// FUNCTION: SpinTires.exe 0x007d01e0 ?Get@GetN_7d01e0@exe_ae@@QBEHXZ
GETN_LEAF(GetN_7d01e0, 8)
// FUNCTION: SpinTires.exe 0x007d02a0 ?Get@GetN_7d02a0@exe_ae@@QBEHXZ
GETN_LEAF(GetN_7d02a0, 4)
// FUNCTION: SpinTires.exe 0x007d2390 ?Get@GetN_7d2390@exe_ae@@QBEHXZ
GETN_LEAF(GetN_7d2390, 4)
// FUNCTION: SpinTires.exe 0x007d2a10 ?Get@GetN_7d2a10@exe_ae@@QBEHXZ
GETN_LEAF(GetN_7d2a10, 8)
// FUNCTION: SpinTires.exe 0x007d2a30 ?Get@GetN_7d2a30@exe_ae@@QBEHXZ
GETN_LEAF(GetN_7d2a30, 4)
// FUNCTION: SpinTires.exe 0x007d2a40 ?Get@GetN_7d2a40@exe_ae@@QBEHXZ
GETN_LEAF(GetN_7d2a40, 8)
// FUNCTION: SpinTires.exe 0x007d2c70 ?Get@GetN_7d2c70@exe_ae@@QBEHXZ
GETN_LEAF(GetN_7d2c70, 4)
// FUNCTION: SpinTires.exe 0x007d2ce0 ?Get@GetN_7d2ce0@exe_ae@@QBEHXZ
GETN_LEAF(GetN_7d2ce0, 16)
// FUNCTION: SpinTires.exe 0x007d58e0 ?Get@GetN_7d58e0@exe_ae@@QBEHXZ
GETN_LEAF(GetN_7d58e0, 4)
// FUNCTION: SpinTires.exe 0x007d64f0 ?Get@GetN_7d64f0@exe_ae@@QBEHXZ
GETN_LEAF(GetN_7d64f0, 60)
// FUNCTION: SpinTires.exe 0x007d65a0 ?Get@GetN_7d65a0@exe_ae@@QBEHXZ
GETN_LEAF(GetN_7d65a0, 4)
// FUNCTION: SpinTires.exe 0x007d7ae0 ?Get@GetN_7d7ae0@exe_ae@@QBEHXZ
GETN_LEAF(GetN_7d7ae0, 4)
// FUNCTION: SpinTires.exe 0x007d7dd0 ?Get@GetN_7d7dd0@exe_ae@@QBEHXZ
GETN_LEAF(GetN_7d7dd0, 4)
// FUNCTION: SpinTires.exe 0x007d7e50 ?Get@GetN_7d7e50@exe_ae@@QBEHXZ
GETN_LEAF(GetN_7d7e50, 4)
// FUNCTION: SpinTires.exe 0x007d7ea0 ?Get@GetN_7d7ea0@exe_ae@@QBEHXZ
GETN_LEAF(GetN_7d7ea0, 4)
// FUNCTION: SpinTires.exe 0x007d7ec0 ?Get@GetN_7d7ec0@exe_ae@@QBEHXZ
GETN_LEAF(GetN_7d7ec0, 4)
// FUNCTION: SpinTires.exe 0x007d9690 ?Get@GetN_7d9690@exe_ae@@QBEHXZ
GETN_LEAF(GetN_7d9690, 4)
// FUNCTION: SpinTires.exe 0x007d9910 ?Get@GetN_7d9910@exe_ae@@QBEHXZ
GETN_LEAF(GetN_7d9910, 4)
// FUNCTION: SpinTires.exe 0x007dcfd0 ?Get@GetN_7dcfd0@exe_ae@@QBEHXZ
GETN_LEAF(GetN_7dcfd0, 4)
// FUNCTION: SpinTires.exe 0x007dcff0 ?Get@GetN_7dcff0@exe_ae@@QBEHXZ
GETN_LEAF(GetN_7dcff0, 4)
// FUNCTION: SpinTires.exe 0x007dd040 ?Get@GetN_7dd040@exe_ae@@QBEHXZ
GETN_LEAF(GetN_7dd040, 4)
// FUNCTION: SpinTires.exe 0x007dd570 ?Get@GetN_7dd570@exe_ae@@QBEHXZ
GETN_LEAF(GetN_7dd570, 4)
// FUNCTION: SpinTires.exe 0x007df940 ?Get@GetN_7df940@exe_ae@@QBEHXZ
GETN_LEAF(GetN_7df940, 4)
// FUNCTION: SpinTires.exe 0x007c5850 ?Get@Lean_7c5850@exe_ae@@QAEPAHXZ
LEAN_LEAF(Lean_7c5850, 80)
// FUNCTION: SpinTires.exe 0x007c5860 ?Get@Lean_7c5860@exe_ae@@QAEPAHXZ
LEAN_LEAF(Lean_7c5860, 16)
// FUNCTION: SpinTires.exe 0x007c5870 ?Get@Lean_7c5870@exe_ae@@QAEPAHXZ
LEAN_LEAF(Lean_7c5870, 32)
// FUNCTION: SpinTires.exe 0x007c5880 ?Get@Lean_7c5880@exe_ae@@QAEPAHXZ
LEAN_LEAF(Lean_7c5880, 48)
// FUNCTION: SpinTires.exe 0x007d0200 ?Get@Lean_7d0200@exe_ae@@QAEPAHXZ
LEAN_LEAF(Lean_7d0200, 32)
// FUNCTION: SpinTires.exe 0x007d0240 ?Get@Lean_7d0240@exe_ae@@QAEPAHXZ
LEAN_LEAF(Lean_7d0240, 32)
// FUNCTION: SpinTires.exe 0x007d2c30 ?Get@Lean_7d2c30@exe_ae@@QAEPAHXZ
LEAN_LEAF(Lean_7d2c30, 16)
// FUNCTION: SpinTires.exe 0x007c9cf0 ?Arg2_7c9cf0@exe_ae@@YAHHH@Z
ARG2_LEAF(Arg2_7c9cf0)
// FUNCTION: SpinTires.exe 0x007c9d40 ?Arg2_7c9d40@exe_ae@@YAHHH@Z
ARG2_LEAF(Arg2_7c9d40)
// FUNCTION: SpinTires.exe 0x007c9dc0 ?Arg2_7c9dc0@exe_ae@@YAHHH@Z
ARG2_LEAF(Arg2_7c9dc0)
// FUNCTION: SpinTires.exe 0x007c9e10 ?Arg2_7c9e10@exe_ae@@YAHHH@Z
ARG2_LEAF(Arg2_7c9e10)
// FUNCTION: SpinTires.exe 0x007c9e20 ?Arg2_7c9e20@exe_ae@@YAHHH@Z
ARG2_LEAF(Arg2_7c9e20)
// FUNCTION: SpinTires.exe 0x007c9e70 ?Arg2_7c9e70@exe_ae@@YAHHH@Z
ARG2_LEAF(Arg2_7c9e70)
// FUNCTION: SpinTires.exe 0x007c9eb0 ?Arg2_7c9eb0@exe_ae@@YAHHH@Z
ARG2_LEAF(Arg2_7c9eb0)
// FUNCTION: SpinTires.exe 0x007c9ee0 ?Arg2_7c9ee0@exe_ae@@YAHHH@Z
ARG2_LEAF(Arg2_7c9ee0)
// FUNCTION: SpinTires.exe 0x007c9f10 ?Arg2_7c9f10@exe_ae@@YAHHH@Z
ARG2_LEAF(Arg2_7c9f10)
// FUNCTION: SpinTires.exe 0x007c9f40 ?Arg2_7c9f40@exe_ae@@YAHHH@Z
ARG2_LEAF(Arg2_7c9f40)
// FUNCTION: SpinTires.exe 0x007c9f50 ?Arg2_7c9f50@exe_ae@@YAHHH@Z
ARG2_LEAF(Arg2_7c9f50)
// FUNCTION: SpinTires.exe 0x007c9f60 ?Arg2_7c9f60@exe_ae@@YAHHH@Z
ARG2_LEAF(Arg2_7c9f60)
// FUNCTION: SpinTires.exe 0x007c9f70 ?Arg2_7c9f70@exe_ae@@YAHHH@Z
ARG2_LEAF(Arg2_7c9f70)
// FUNCTION: SpinTires.exe 0x007c9f80 ?Arg2_7c9f80@exe_ae@@YAHHH@Z
ARG2_LEAF(Arg2_7c9f80)
// FUNCTION: SpinTires.exe 0x007c9f90 ?Arg2_7c9f90@exe_ae@@YAHHH@Z
ARG2_LEAF(Arg2_7c9f90)
// FUNCTION: SpinTires.exe 0x007c9fa0 ?Arg2_7c9fa0@exe_ae@@YAHHH@Z
ARG2_LEAF(Arg2_7c9fa0)
// FUNCTION: SpinTires.exe 0x007c9fb0 ?Arg2_7c9fb0@exe_ae@@YAHHH@Z
ARG2_LEAF(Arg2_7c9fb0)
// FUNCTION: SpinTires.exe 0x007c9fc0 ?Arg2_7c9fc0@exe_ae@@YAHHH@Z
ARG2_LEAF(Arg2_7c9fc0)
// FUNCTION: SpinTires.exe 0x007c9fd0 ?Arg2_7c9fd0@exe_ae@@YAHHH@Z
ARG2_LEAF(Arg2_7c9fd0)
// FUNCTION: SpinTires.exe 0x007c9fe0 ?Arg2_7c9fe0@exe_ae@@YAHHH@Z
ARG2_LEAF(Arg2_7c9fe0)
// FUNCTION: SpinTires.exe 0x007c9ff0 ?Arg2_7c9ff0@exe_ae@@YAHHH@Z
ARG2_LEAF(Arg2_7c9ff0)
// FUNCTION: SpinTires.exe 0x007ca000 ?Arg2_7ca000@exe_ae@@YAHHH@Z
ARG2_LEAF(Arg2_7ca000)
// FUNCTION: SpinTires.exe 0x007ca010 ?Arg2_7ca010@exe_ae@@YAHHH@Z
ARG2_LEAF(Arg2_7ca010)
// FUNCTION: SpinTires.exe 0x007ca020 ?Arg2_7ca020@exe_ae@@YAHHH@Z
ARG2_LEAF(Arg2_7ca020)
// FUNCTION: SpinTires.exe 0x007ca030 ?Arg2_7ca030@exe_ae@@YAHHH@Z
ARG2_LEAF(Arg2_7ca030)
// FUNCTION: SpinTires.exe 0x007ca040 ?Arg2_7ca040@exe_ae@@YAHHH@Z
ARG2_LEAF(Arg2_7ca040)
// FUNCTION: SpinTires.exe 0x007ca050 ?Arg2_7ca050@exe_ae@@YAHHH@Z
ARG2_LEAF(Arg2_7ca050)
// FUNCTION: SpinTires.exe 0x007ca060 ?Arg2_7ca060@exe_ae@@YAHHH@Z
ARG2_LEAF(Arg2_7ca060)
// FUNCTION: SpinTires.exe 0x007ca070 ?Arg2_7ca070@exe_ae@@YAHHH@Z
ARG2_LEAF(Arg2_7ca070)
// FUNCTION: SpinTires.exe 0x007ca080 ?Arg2_7ca080@exe_ae@@YAHHH@Z
ARG2_LEAF(Arg2_7ca080)
// FUNCTION: SpinTires.exe 0x007cceb0 ?Std1_7cceb0@exe_ae@@YGXH@Z
STD1_LEAF(Std1_7cceb0)
// FUNCTION: SpinTires.exe 0x007ccec0 ?Std1_7ccec0@exe_ae@@YGXH@Z
STD1_LEAF(Std1_7ccec0)
// FUNCTION: SpinTires.exe 0x007d34f0 ?Std1_7d34f0@exe_ae@@YGXH@Z
STD1_LEAF(Std1_7d34f0)
// FUNCTION: SpinTires.exe 0x007d3d40 ?Std1_7d3d40@exe_ae@@YGXH@Z
STD1_LEAF(Std1_7d3d40)
// FUNCTION: SpinTires.exe 0x007d5990 ?Std1_7d5990@exe_ae@@YGXH@Z
STD1_LEAF(Std1_7d5990)
// FUNCTION: SpinTires.exe 0x007d5f90 ?Std1_7d5f90@exe_ae@@YGXH@Z
STD1_LEAF(Std1_7d5f90)
// FUNCTION: SpinTires.exe 0x007d9130 ?Std1_7d9130@exe_ae@@YGXH@Z
STD1_LEAF(Std1_7d9130)
// FUNCTION: SpinTires.exe 0x007d9e10 ?Std1_7d9e10@exe_ae@@YGXH@Z
STD1_LEAF(Std1_7d9e10)
// FUNCTION: SpinTires.exe 0x007d9e20 ?Std1_7d9e20@exe_ae@@YGXH@Z
STD1_LEAF(Std1_7d9e20)
// FUNCTION: SpinTires.exe 0x007db060 ?Std1_7db060@exe_ae@@YGXH@Z
STD1_LEAF(Std1_7db060)
// FUNCTION: SpinTires.exe 0x007dc110 ?Std1_7dc110@exe_ae@@YGXH@Z
STD1_LEAF(Std1_7dc110)
// FUNCTION: SpinTires.exe 0x007d28b0 ?Std2_7d28b0@exe_ae@@YGXHH@Z
STD2_LEAF(Std2_7d28b0)
// FUNCTION: SpinTires.exe 0x007d28c0 ?Std2_7d28c0@exe_ae@@YGXHH@Z
STD2_LEAF(Std2_7d28c0)
// FUNCTION: SpinTires.exe 0x007d3d30 ?Std2_7d3d30@exe_ae@@YGXHH@Z
STD2_LEAF(Std2_7d3d30)
// FUNCTION: SpinTires.exe 0x007d5bd0 ?Std2_7d5bd0@exe_ae@@YGXHH@Z
STD2_LEAF(Std2_7d5bd0)
// FUNCTION: SpinTires.exe 0x007ca0c0 ?Dispatch13_7ca0c0@exe_ae@@YAXPAUVBase13@1@@Z
DISPATCH13(Dispatch13_7ca0c0)
// FUNCTION: SpinTires.exe 0x007ca140 ?Dispatch13_7ca140@exe_ae@@YAXPAUVBase13@1@@Z
DISPATCH13(Dispatch13_7ca140)
// FUNCTION: SpinTires.exe 0x007ca1c0 ?Dispatch13_7ca1c0@exe_ae@@YAXPAUVBase13@1@@Z
DISPATCH13(Dispatch13_7ca1c0)
// FUNCTION: SpinTires.exe 0x007ca210 ?Dispatch13_7ca210@exe_ae@@YAXPAUVBase13@1@@Z
DISPATCH13(Dispatch13_7ca210)
// FUNCTION: SpinTires.exe 0x007ca260 ?Dispatch13_7ca260@exe_ae@@YAXPAUVBase13@1@@Z
DISPATCH13(Dispatch13_7ca260)
// FUNCTION: SpinTires.exe 0x007ca2e0 ?Dispatch13_7ca2e0@exe_ae@@YAXPAUVBase13@1@@Z
DISPATCH13(Dispatch13_7ca2e0)
// FUNCTION: SpinTires.exe 0x007ca340 ?Dispatch13_7ca340@exe_ae@@YAXPAUVBase13@1@@Z
DISPATCH13(Dispatch13_7ca340)
// FUNCTION: SpinTires.exe 0x007ca380 ?Dispatch13_7ca380@exe_ae@@YAXPAUVBase13@1@@Z
DISPATCH13(Dispatch13_7ca380)
// FUNCTION: SpinTires.exe 0x007ca3c0 ?Dispatch13_7ca3c0@exe_ae@@YAXPAUVBase13@1@@Z
DISPATCH13(Dispatch13_7ca3c0)
// FUNCTION: SpinTires.exe 0x007ca430 ?Dispatch13_7ca430@exe_ae@@YAXPAUVBase13@1@@Z
DISPATCH13(Dispatch13_7ca430)
// FUNCTION: SpinTires.exe 0x007ca4b0 ?Dispatch13_7ca4b0@exe_ae@@YAXPAUVBase13@1@@Z
DISPATCH13(Dispatch13_7ca4b0)
// FUNCTION: SpinTires.exe 0x007ca4d0 ?Dispatch13_7ca4d0@exe_ae@@YAXPAUVBase13@1@@Z
DISPATCH13(Dispatch13_7ca4d0)
// FUNCTION: SpinTires.exe 0x007ca4f0 ?Dispatch13_7ca4f0@exe_ae@@YAXPAUVBase13@1@@Z
DISPATCH13(Dispatch13_7ca4f0)
// FUNCTION: SpinTires.exe 0x007ca510 ?Dispatch13_7ca510@exe_ae@@YAXPAUVBase13@1@@Z
DISPATCH13(Dispatch13_7ca510)
// FUNCTION: SpinTires.exe 0x007ca530 ?Dispatch13_7ca530@exe_ae@@YAXPAUVBase13@1@@Z
DISPATCH13(Dispatch13_7ca530)
// FUNCTION: SpinTires.exe 0x007ca570 ?Dispatch13_7ca570@exe_ae@@YAXPAUVBase13@1@@Z
DISPATCH13(Dispatch13_7ca570)
// FUNCTION: SpinTires.exe 0x007ca590 ?Dispatch13_7ca590@exe_ae@@YAXPAUVBase13@1@@Z
DISPATCH13(Dispatch13_7ca590)
// FUNCTION: SpinTires.exe 0x007ca5b0 ?Dispatch13_7ca5b0@exe_ae@@YAXPAUVBase13@1@@Z
DISPATCH13(Dispatch13_7ca5b0)
// FUNCTION: SpinTires.exe 0x007ca5f0 ?Dispatch13_7ca5f0@exe_ae@@YAXPAUVBase13@1@@Z
DISPATCH13(Dispatch13_7ca5f0)
// FUNCTION: SpinTires.exe 0x007ca610 ?Dispatch13_7ca610@exe_ae@@YAXPAUVBase13@1@@Z
DISPATCH13(Dispatch13_7ca610)
// FUNCTION: SpinTires.exe 0x007ca630 ?Dispatch13_7ca630@exe_ae@@YAXPAUVBase13@1@@Z
DISPATCH13(Dispatch13_7ca630)
// FUNCTION: SpinTires.exe 0x007ca650 ?Dispatch13_7ca650@exe_ae@@YAXPAUVBase13@1@@Z
DISPATCH13(Dispatch13_7ca650)
// FUNCTION: SpinTires.exe 0x007ca670 ?Dispatch13_7ca670@exe_ae@@YAXPAUVBase13@1@@Z
DISPATCH13(Dispatch13_7ca670)
// FUNCTION: SpinTires.exe 0x007ca6b0 ?Dispatch13_7ca6b0@exe_ae@@YAXPAUVBase13@1@@Z
DISPATCH13(Dispatch13_7ca6b0)
// FUNCTION: SpinTires.exe 0x007ca710 ?Dispatch13_7ca710@exe_ae@@YAXPAUVBase13@1@@Z
DISPATCH13(Dispatch13_7ca710)
// FUNCTION: SpinTires.exe 0x007ca770 ?Dispatch13_7ca770@exe_ae@@YAXPAUVBase13@1@@Z
DISPATCH13(Dispatch13_7ca770)
// FUNCTION: SpinTires.exe 0x007ca7d0 ?Dispatch13_7ca7d0@exe_ae@@YAXPAUVBase13@1@@Z
DISPATCH13(Dispatch13_7ca7d0)
// FUNCTION: SpinTires.exe 0x007ca830 ?Dispatch13_7ca830@exe_ae@@YAXPAUVBase13@1@@Z
DISPATCH13(Dispatch13_7ca830)
// FUNCTION: SpinTires.exe 0x007c5b30 ?Tls34_7c5b30@exe_ae@@YAXH@Z
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
TLS34_LEAF(Tls34_7c5b30)
// FUNCTION: SpinTires.exe 0x007c5b60 ?Tls34_7c5b60@exe_ae@@YAXH@Z
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
TLS34_LEAF(Tls34_7c5b60)
// FUNCTION: SpinTires.exe 0x007d0300 ?Tls34_7d0300@exe_ae@@YAXH@Z
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
TLS34_LEAF(Tls34_7d0300)
// FUNCTION: SpinTires.exe 0x007d0330 ?Tls34_7d0330@exe_ae@@YAXH@Z
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
TLS34_LEAF(Tls34_7d0330)
// FUNCTION: SpinTires.exe 0x007d0be0 ?Tls34_7d0be0@exe_ae@@YAXH@Z
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
TLS34_LEAF(Tls34_7d0be0)
// FUNCTION: SpinTires.exe 0x007d0f50 ?Tls34_7d0f50@exe_ae@@YAXH@Z
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
TLS34_LEAF(Tls34_7d0f50)
// FUNCTION: SpinTires.exe 0x007d12f0 ?Tls34_7d12f0@exe_ae@@YAXH@Z
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
TLS34_LEAF(Tls34_7d12f0)
// FUNCTION: SpinTires.exe 0x007d1930 ?Tls34_7d1930@exe_ae@@YAXH@Z
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
TLS34_LEAF(Tls34_7d1930)
// FUNCTION: SpinTires.exe 0x007d65b0 ?Tls34_7d65b0@exe_ae@@YAXH@Z
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
TLS34_LEAF(Tls34_7d65b0)
// FUNCTION: SpinTires.exe 0x007d65e0 ?Tls34_7d65e0@exe_ae@@YAXH@Z
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
TLS34_LEAF(Tls34_7d65e0)
// FUNCTION: SpinTires.exe 0x007d7b60 ?Tls34_7d7b60@exe_ae@@YAXH@Z
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
TLS34_LEAF(Tls34_7d7b60)
// FUNCTION: SpinTires.exe 0x007d7f90 ?Tls34_7d7f90@exe_ae@@YAXH@Z
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
TLS34_LEAF(Tls34_7d7f90)
// FUNCTION: SpinTires.exe 0x007d9de0 ?Tls34_7d9de0@exe_ae@@YAXH@Z
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
TLS34_LEAF(Tls34_7d9de0)
// FUNCTION: SpinTires.exe 0x007db010 ?Tls34_7db010@exe_ae@@YAXH@Z
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
TLS34_LEAF(Tls34_7db010)
// FUNCTION: SpinTires.exe 0x007dc030 ?Tls34_7dc030@exe_ae@@YAXH@Z
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
TLS34_LEAF(Tls34_7dc030)
// FUNCTION: SpinTires.exe 0x007dc460 ?Tls34_7dc460@exe_ae@@YAXH@Z
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
TLS34_LEAF(Tls34_7dc460)
// FUNCTION: SpinTires.exe 0x007dd150 ?Tls34_7dd150@exe_ae@@YAXH@Z
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
TLS34_LEAF(Tls34_7dd150)
// FUNCTION: SpinTires.exe 0x007dd7a0 ?Tls34_7dd7a0@exe_ae@@YAXH@Z
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
TLS34_LEAF(Tls34_7dd7a0)
// FUNCTION: SpinTires.exe 0x007dd7d0 ?Tls34_7dd7d0@exe_ae@@YAXH@Z
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
TLS34_LEAF(Tls34_7dd7d0)
// FUNCTION: SpinTires.exe 0x007dfa30 ?Tls34_7dfa30@exe_ae@@YAXH@Z
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
TLS34_LEAF(Tls34_7dfa30)
// FUNCTION: SpinTires.exe 0x007c5b00 ?Tls35_7c5b00@exe_ae@@YAXPAUArgTLS@1@@Z
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
TLS35_LEAF(Tls35_7c5b00)
// FUNCTION: SpinTires.exe 0x007c5b90 ?Tls35_7c5b90@exe_ae@@YAXPAUArgTLS@1@@Z
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
TLS35_LEAF(Tls35_7c5b90)
// FUNCTION: SpinTires.exe 0x007c61a0 ?Tls35_7c61a0@exe_ae@@YAXPAUArgTLS@1@@Z
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
TLS35_LEAF(Tls35_7c61a0)
// FUNCTION: SpinTires.exe 0x007c6390 ?Tls35_7c6390@exe_ae@@YAXPAUArgTLS@1@@Z
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
TLS35_LEAF(Tls35_7c6390)
// FUNCTION: SpinTires.exe 0x007cb100 ?Tls35_7cb100@exe_ae@@YAXPAUArgTLS@1@@Z
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
TLS35_LEAF(Tls35_7cb100)
// FUNCTION: SpinTires.exe 0x007cb170 ?Tls35_7cb170@exe_ae@@YAXPAUArgTLS@1@@Z
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
TLS35_LEAF(Tls35_7cb170)
// FUNCTION: SpinTires.exe 0x007cb1e0 ?Tls35_7cb1e0@exe_ae@@YAXPAUArgTLS@1@@Z
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
TLS35_LEAF(Tls35_7cb1e0)
// FUNCTION: SpinTires.exe 0x007cb250 ?Tls35_7cb250@exe_ae@@YAXPAUArgTLS@1@@Z
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
TLS35_LEAF(Tls35_7cb250)
// FUNCTION: SpinTires.exe 0x007cb2c0 ?Tls35_7cb2c0@exe_ae@@YAXPAUArgTLS@1@@Z
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
TLS35_LEAF(Tls35_7cb2c0)
// FUNCTION: SpinTires.exe 0x007cb330 ?Tls35_7cb330@exe_ae@@YAXPAUArgTLS@1@@Z
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
TLS35_LEAF(Tls35_7cb330)
// FUNCTION: SpinTires.exe 0x007cb3a0 ?Tls35_7cb3a0@exe_ae@@YAXPAUArgTLS@1@@Z
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
TLS35_LEAF(Tls35_7cb3a0)
// FUNCTION: SpinTires.exe 0x007cb4d0 ?Tls35_7cb4d0@exe_ae@@YAXPAUArgTLS@1@@Z
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
TLS35_LEAF(Tls35_7cb4d0)
// FUNCTION: SpinTires.exe 0x007cb700 ?Tls35_7cb700@exe_ae@@YAXPAUArgTLS@1@@Z
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
TLS35_LEAF(Tls35_7cb700)
// FUNCTION: SpinTires.exe 0x007cb780 ?Tls35_7cb780@exe_ae@@YAXPAUArgTLS@1@@Z
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
TLS35_LEAF(Tls35_7cb780)
// FUNCTION: SpinTires.exe 0x007cc0d0 ?Tls35_7cc0d0@exe_ae@@YAXPAUArgTLS@1@@Z
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
TLS35_LEAF(Tls35_7cc0d0)
// FUNCTION: SpinTires.exe 0x007cc440 ?Tls35_7cc440@exe_ae@@YAXPAUArgTLS@1@@Z
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
TLS35_LEAF(Tls35_7cc440)
// FUNCTION: SpinTires.exe 0x007cc4d0 ?Tls35_7cc4d0@exe_ae@@YAXPAUArgTLS@1@@Z
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
TLS35_LEAF(Tls35_7cc4d0)
// FUNCTION: SpinTires.exe 0x007cc5f0 ?Tls35_7cc5f0@exe_ae@@YAXPAUArgTLS@1@@Z
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
TLS35_LEAF(Tls35_7cc5f0)
// FUNCTION: SpinTires.exe 0x007cc6a0 ?Tls35_7cc6a0@exe_ae@@YAXPAUArgTLS@1@@Z
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
TLS35_LEAF(Tls35_7cc6a0)
// FUNCTION: SpinTires.exe 0x007cc750 ?Tls35_7cc750@exe_ae@@YAXPAUArgTLS@1@@Z
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
TLS35_LEAF(Tls35_7cc750)
// FUNCTION: SpinTires.exe 0x007cc7f0 ?Tls35_7cc7f0@exe_ae@@YAXPAUArgTLS@1@@Z
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
TLS35_LEAF(Tls35_7cc7f0)
// FUNCTION: SpinTires.exe 0x007cc8a0 ?Tls35_7cc8a0@exe_ae@@YAXPAUArgTLS@1@@Z
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
TLS35_LEAF(Tls35_7cc8a0)
// FUNCTION: SpinTires.exe 0x007ccc70 ?Tls35_7ccc70@exe_ae@@YAXPAUArgTLS@1@@Z
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
TLS35_LEAF(Tls35_7ccc70)
// FUNCTION: SpinTires.exe 0x007cccb0 ?Tls35_7cccb0@exe_ae@@YAXPAUArgTLS@1@@Z
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
TLS35_LEAF(Tls35_7cccb0)
// FUNCTION: SpinTires.exe 0x007d2900 ?Tls35_7d2900@exe_ae@@YAXPAUArgTLS@1@@Z
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
TLS35_LEAF(Tls35_7d2900)
// FUNCTION: SpinTires.exe 0x007d3510 ?Tls35_7d3510@exe_ae@@YAXPAUArgTLS@1@@Z
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
TLS35_LEAF(Tls35_7d3510)
// FUNCTION: SpinTires.exe 0x007d3d50 ?Tls35_7d3d50@exe_ae@@YAXPAUArgTLS@1@@Z
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
TLS35_LEAF(Tls35_7d3d50)
// FUNCTION: SpinTires.exe 0x007d4a70 ?Tls35_7d4a70@exe_ae@@YAXPAUArgTLS@1@@Z
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
TLS35_LEAF(Tls35_7d4a70)
// FUNCTION: SpinTires.exe 0x007d4f60 ?Tls35_7d4f60@exe_ae@@YAXPAUArgTLS@1@@Z
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
TLS35_LEAF(Tls35_7d4f60)
// FUNCTION: SpinTires.exe 0x007d59c0 ?Tls35_7d59c0@exe_ae@@YAXPAUArgTLS@1@@Z
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
TLS35_LEAF(Tls35_7d59c0)
// FUNCTION: SpinTires.exe 0x007d5be0 ?Tls35_7d5be0@exe_ae@@YAXPAUArgTLS@1@@Z
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
TLS35_LEAF(Tls35_7d5be0)
// FUNCTION: SpinTires.exe 0x007d9e80 ?Tls35_7d9e80@exe_ae@@YAXPAUArgTLS@1@@Z
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
TLS35_LEAF(Tls35_7d9e80)
// FUNCTION: SpinTires.exe 0x007db0c0 ?Tls35_7db0c0@exe_ae@@YAXPAUArgTLS@1@@Z
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
TLS35_LEAF(Tls35_7db0c0)
// FUNCTION: SpinTires.exe 0x007dc0a0 ?Tls35_7dc0a0@exe_ae@@YAXPAUArgTLS@1@@Z
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
TLS35_LEAF(Tls35_7dc0a0)
// FUNCTION: SpinTires.exe 0x007dc490 ?Tls35_7dc490@exe_ae@@YAXPAUArgTLS@1@@Z
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
TLS35_LEAF(Tls35_7dc490)
// FUNCTION: SpinTires.exe 0x007dd420 ?Tls35_7dd420@exe_ae@@YAXPAUArgTLS@1@@Z
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
TLS35_LEAF(Tls35_7dd420)
// FUNCTION: SpinTires.exe 0x007dd880 ?Tls35_7dd880@exe_ae@@YAXPAUArgTLS@1@@Z
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
TLS35_LEAF(Tls35_7dd880)
// FUNCTION: SpinTires.exe 0x007dec30 ?Tls35_7dec30@exe_ae@@YAXPAUArgTLS@1@@Z
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
TLS35_LEAF(Tls35_7dec30)
// FUNCTION: SpinTires.exe 0x007c0dd0 ?Release@Rel58_7c0dd0@exe_ae@@QAEXPAUIAlloc58@2@@Z
REL58_LEAF(Rel58_7c0dd0)
// FUNCTION: SpinTires.exe 0x007cb950 ?Release@Rel58_7cb950@exe_ae@@QAEXPAUIAlloc58@2@@Z
REL58_LEAF(Rel58_7cb950)
// FUNCTION: SpinTires.exe 0x007cbb20 ?Release@Rel58_7cbb20@exe_ae@@QAEXPAUIAlloc58@2@@Z
REL58_LEAF(Rel58_7cbb20)
// FUNCTION: SpinTires.exe 0x007cbbe0 ?Release@Rel58_7cbbe0@exe_ae@@QAEXPAUIAlloc58@2@@Z
REL58_LEAF(Rel58_7cbbe0)
// FUNCTION: SpinTires.exe 0x007cbc20 ?Release@Rel58_7cbc20@exe_ae@@QAEXPAUIAlloc58@2@@Z
REL58_LEAF(Rel58_7cbc20)
// FUNCTION: SpinTires.exe 0x007cbc60 ?Release@Rel58_7cbc60@exe_ae@@QAEXPAUIAlloc58@2@@Z
REL58_LEAF(Rel58_7cbc60)
// FUNCTION: SpinTires.exe 0x007cbce0 ?Release@Rel58_7cbce0@exe_ae@@QAEXPAUIAlloc58@2@@Z
REL58_LEAF(Rel58_7cbce0)
// FUNCTION: SpinTires.exe 0x007cdd90 ?Release@Rel58_7cdd90@exe_ae@@QAEXPAUIAlloc58@2@@Z
REL58_LEAF(Rel58_7cdd90)
// FUNCTION: SpinTires.exe 0x007cde50 ?Release@Rel58_7cde50@exe_ae@@QAEXPAUIAlloc58@2@@Z
REL58_LEAF(Rel58_7cde50)
// FUNCTION: SpinTires.exe 0x007d3c70 ?Release@Rel58_7d3c70@exe_ae@@QAEXPAUIAlloc58@2@@Z
REL58_LEAF(Rel58_7d3c70)
// FUNCTION: SpinTires.exe 0x007d5a90 ?Release@Rel58_7d5a90@exe_ae@@QAEXPAUIAlloc58@2@@Z
REL58_LEAF(Rel58_7d5a90)
// FUNCTION: SpinTires.exe 0x007dd220 ?Release@Rel58_7dd220@exe_ae@@QAEXPAUIAlloc58@2@@Z
REL58_LEAF(Rel58_7dd220)
// FUNCTION: SpinTires.exe 0x007deae0 ?Release@Rel58_7deae0@exe_ae@@QAEXPAUIAlloc58@2@@Z
REL58_LEAF(Rel58_7deae0)

extern "C" int g_addr_7ca100;
// FUNCTION: SpinTires.exe 0x007ca100 ?GetAddr_7ca100@exe_ae@@YAPAHXZ
// RELOC: 0x1 DIR32 _g_addr_7ca100
int* GetAddr_7ca100() { return &g_addr_7ca100; }
extern "C" int g_addr_7ca180;
// FUNCTION: SpinTires.exe 0x007ca180 ?GetAddr_7ca180@exe_ae@@YAPAHXZ
// RELOC: 0x1 DIR32 _g_addr_7ca180
int* GetAddr_7ca180() { return &g_addr_7ca180; }
extern "C" int g_addr_7ca200;
// FUNCTION: SpinTires.exe 0x007ca200 ?GetAddr_7ca200@exe_ae@@YAPAHXZ
// RELOC: 0x1 DIR32 _g_addr_7ca200
int* GetAddr_7ca200() { return &g_addr_7ca200; }
extern "C" int g_addr_7ca220;
// FUNCTION: SpinTires.exe 0x007ca220 ?GetAddr_7ca220@exe_ae@@YAPAHXZ
// RELOC: 0x1 DIR32 _g_addr_7ca220
int* GetAddr_7ca220() { return &g_addr_7ca220; }
extern "C" int g_addr_7ca2a0;
// FUNCTION: SpinTires.exe 0x007ca2a0 ?GetAddr_7ca2a0@exe_ae@@YAPAHXZ
// RELOC: 0x1 DIR32 _g_addr_7ca2a0
int* GetAddr_7ca2a0() { return &g_addr_7ca2a0; }
extern "C" int g_addr_7ca320;
// FUNCTION: SpinTires.exe 0x007ca320 ?GetAddr_7ca320@exe_ae@@YAPAHXZ
// RELOC: 0x1 DIR32 _g_addr_7ca320
int* GetAddr_7ca320() { return &g_addr_7ca320; }
extern "C" int g_addr_7ca350;
// FUNCTION: SpinTires.exe 0x007ca350 ?GetAddr_7ca350@exe_ae@@YAPAHXZ
// RELOC: 0x1 DIR32 _g_addr_7ca350
int* GetAddr_7ca350() { return &g_addr_7ca350; }
extern "C" int g_addr_7ca360;
// FUNCTION: SpinTires.exe 0x007ca360 ?GetAddr_7ca360@exe_ae@@YAPAHXZ
// RELOC: 0x1 DIR32 _g_addr_7ca360
int* GetAddr_7ca360() { return &g_addr_7ca360; }
extern "C" int g_addr_7ca390;
// FUNCTION: SpinTires.exe 0x007ca390 ?GetAddr_7ca390@exe_ae@@YAPAHXZ
// RELOC: 0x1 DIR32 _g_addr_7ca390
int* GetAddr_7ca390() { return &g_addr_7ca390; }
extern "C" int g_addr_7ca3a0;
// FUNCTION: SpinTires.exe 0x007ca3a0 ?GetAddr_7ca3a0@exe_ae@@YAPAHXZ
// RELOC: 0x1 DIR32 _g_addr_7ca3a0
int* GetAddr_7ca3a0() { return &g_addr_7ca3a0; }
extern "C" int g_addr_7ca3d0;
// FUNCTION: SpinTires.exe 0x007ca3d0 ?GetAddr_7ca3d0@exe_ae@@YAPAHXZ
// RELOC: 0x1 DIR32 _g_addr_7ca3d0
int* GetAddr_7ca3d0() { return &g_addr_7ca3d0; }
extern "C" int g_addr_7ca3e0;
// FUNCTION: SpinTires.exe 0x007ca3e0 ?GetAddr_7ca3e0@exe_ae@@YAPAHXZ
// RELOC: 0x1 DIR32 _g_addr_7ca3e0
int* GetAddr_7ca3e0() { return &g_addr_7ca3e0; }
extern "C" int g_addr_7ca400;
// FUNCTION: SpinTires.exe 0x007ca400 ?GetAddr_7ca400@exe_ae@@YAPAHXZ
// RELOC: 0x1 DIR32 _g_addr_7ca400
int* GetAddr_7ca400() { return &g_addr_7ca400; }
extern "C" int g_addr_7ca460;
// FUNCTION: SpinTires.exe 0x007ca460 ?GetAddr_7ca460@exe_ae@@YAPAHXZ
// RELOC: 0x1 DIR32 _g_addr_7ca460
int* GetAddr_7ca460() { return &g_addr_7ca460; }
extern "C" int g_addr_7ca480;
// FUNCTION: SpinTires.exe 0x007ca480 ?GetAddr_7ca480@exe_ae@@YAPAHXZ
// RELOC: 0x1 DIR32 _g_addr_7ca480
int* GetAddr_7ca480() { return &g_addr_7ca480; }
extern "C" int g_addr_7ca4a0;
// FUNCTION: SpinTires.exe 0x007ca4a0 ?GetAddr_7ca4a0@exe_ae@@YAPAHXZ
// RELOC: 0x1 DIR32 _g_addr_7ca4a0
int* GetAddr_7ca4a0() { return &g_addr_7ca4a0; }
extern "C" int g_addr_7ca4c0;
// FUNCTION: SpinTires.exe 0x007ca4c0 ?GetAddr_7ca4c0@exe_ae@@YAPAHXZ
// RELOC: 0x1 DIR32 _g_addr_7ca4c0
int* GetAddr_7ca4c0() { return &g_addr_7ca4c0; }
extern "C" int g_addr_7ca4e0;
// FUNCTION: SpinTires.exe 0x007ca4e0 ?GetAddr_7ca4e0@exe_ae@@YAPAHXZ
// RELOC: 0x1 DIR32 _g_addr_7ca4e0
int* GetAddr_7ca4e0() { return &g_addr_7ca4e0; }
extern "C" int g_addr_7ca500;
// FUNCTION: SpinTires.exe 0x007ca500 ?GetAddr_7ca500@exe_ae@@YAPAHXZ
// RELOC: 0x1 DIR32 _g_addr_7ca500
int* GetAddr_7ca500() { return &g_addr_7ca500; }
extern "C" int g_addr_7ca520;
// FUNCTION: SpinTires.exe 0x007ca520 ?GetAddr_7ca520@exe_ae@@YAPAHXZ
// RELOC: 0x1 DIR32 _g_addr_7ca520
int* GetAddr_7ca520() { return &g_addr_7ca520; }
extern "C" int g_addr_7ca540;
// FUNCTION: SpinTires.exe 0x007ca540 ?GetAddr_7ca540@exe_ae@@YAPAHXZ
// RELOC: 0x1 DIR32 _g_addr_7ca540
int* GetAddr_7ca540() { return &g_addr_7ca540; }
extern "C" int g_addr_7ca550;
// FUNCTION: SpinTires.exe 0x007ca550 ?GetAddr_7ca550@exe_ae@@YAPAHXZ
// RELOC: 0x1 DIR32 _g_addr_7ca550
int* GetAddr_7ca550() { return &g_addr_7ca550; }
extern "C" int g_addr_7ca560;
// FUNCTION: SpinTires.exe 0x007ca560 ?GetAddr_7ca560@exe_ae@@YAPAHXZ
// RELOC: 0x1 DIR32 _g_addr_7ca560
int* GetAddr_7ca560() { return &g_addr_7ca560; }
extern "C" int g_addr_7ca580;
// FUNCTION: SpinTires.exe 0x007ca580 ?GetAddr_7ca580@exe_ae@@YAPAHXZ
// RELOC: 0x1 DIR32 _g_addr_7ca580
int* GetAddr_7ca580() { return &g_addr_7ca580; }
extern "C" int g_addr_7ca5a0;
// FUNCTION: SpinTires.exe 0x007ca5a0 ?GetAddr_7ca5a0@exe_ae@@YAPAHXZ
// RELOC: 0x1 DIR32 _g_addr_7ca5a0
int* GetAddr_7ca5a0() { return &g_addr_7ca5a0; }
extern "C" int g_addr_7ca5c0;
// FUNCTION: SpinTires.exe 0x007ca5c0 ?GetAddr_7ca5c0@exe_ae@@YAPAHXZ
// RELOC: 0x1 DIR32 _g_addr_7ca5c0
int* GetAddr_7ca5c0() { return &g_addr_7ca5c0; }
extern "C" int g_addr_7ca5e0;
// FUNCTION: SpinTires.exe 0x007ca5e0 ?GetAddr_7ca5e0@exe_ae@@YAPAHXZ
// RELOC: 0x1 DIR32 _g_addr_7ca5e0
int* GetAddr_7ca5e0() { return &g_addr_7ca5e0; }
extern "C" int g_addr_7ca600;
// FUNCTION: SpinTires.exe 0x007ca600 ?GetAddr_7ca600@exe_ae@@YAPAHXZ
// RELOC: 0x1 DIR32 _g_addr_7ca600
int* GetAddr_7ca600() { return &g_addr_7ca600; }
extern "C" int g_addr_7ca620;
// FUNCTION: SpinTires.exe 0x007ca620 ?GetAddr_7ca620@exe_ae@@YAPAHXZ
// RELOC: 0x1 DIR32 _g_addr_7ca620
int* GetAddr_7ca620() { return &g_addr_7ca620; }
extern "C" int g_addr_7ca640;
// FUNCTION: SpinTires.exe 0x007ca640 ?GetAddr_7ca640@exe_ae@@YAPAHXZ
// RELOC: 0x1 DIR32 _g_addr_7ca640
int* GetAddr_7ca640() { return &g_addr_7ca640; }
extern "C" int g_addr_7ca660;
// FUNCTION: SpinTires.exe 0x007ca660 ?GetAddr_7ca660@exe_ae@@YAPAHXZ
// RELOC: 0x1 DIR32 _g_addr_7ca660
int* GetAddr_7ca660() { return &g_addr_7ca660; }
extern "C" int g_addr_7ca680;
// FUNCTION: SpinTires.exe 0x007ca680 ?GetAddr_7ca680@exe_ae@@YAPAHXZ
// RELOC: 0x1 DIR32 _g_addr_7ca680
int* GetAddr_7ca680() { return &g_addr_7ca680; }
extern "C" int g_addr_7ca6e0;
// FUNCTION: SpinTires.exe 0x007ca6e0 ?GetAddr_7ca6e0@exe_ae@@YAPAHXZ
// RELOC: 0x1 DIR32 _g_addr_7ca6e0
int* GetAddr_7ca6e0() { return &g_addr_7ca6e0; }
extern "C" int g_addr_7ca740;
// FUNCTION: SpinTires.exe 0x007ca740 ?GetAddr_7ca740@exe_ae@@YAPAHXZ
// RELOC: 0x1 DIR32 _g_addr_7ca740
int* GetAddr_7ca740() { return &g_addr_7ca740; }
extern "C" int g_addr_7ca7a0;
// FUNCTION: SpinTires.exe 0x007ca7a0 ?GetAddr_7ca7a0@exe_ae@@YAPAHXZ
// RELOC: 0x1 DIR32 _g_addr_7ca7a0
int* GetAddr_7ca7a0() { return &g_addr_7ca7a0; }
extern "C" int g_addr_7ca800;
// FUNCTION: SpinTires.exe 0x007ca800 ?GetAddr_7ca800@exe_ae@@YAPAHXZ
// RELOC: 0x1 DIR32 _g_addr_7ca800
int* GetAddr_7ca800() { return &g_addr_7ca800; }
extern "C" int g_addr_7ca860;
// FUNCTION: SpinTires.exe 0x007ca860 ?GetAddr_7ca860@exe_ae@@YAPAHXZ
// RELOC: 0x1 DIR32 _g_addr_7ca860
int* GetAddr_7ca860() { return &g_addr_7ca860; }
extern "C" int g_addr_7ca900;
// FUNCTION: SpinTires.exe 0x007ca900 ?GetAddr_7ca900@exe_ae@@YAPAHXZ
// RELOC: 0x1 DIR32 _g_addr_7ca900
int* GetAddr_7ca900() { return &g_addr_7ca900; }
extern "C" int g_addr_7ca920;
// FUNCTION: SpinTires.exe 0x007ca920 ?GetAddr_7ca920@exe_ae@@YAPAHXZ
// RELOC: 0x1 DIR32 _g_addr_7ca920
int* GetAddr_7ca920() { return &g_addr_7ca920; }
extern "C" int g_addr_7ca940;
// FUNCTION: SpinTires.exe 0x007ca940 ?GetAddr_7ca940@exe_ae@@YAPAHXZ
// RELOC: 0x1 DIR32 _g_addr_7ca940
int* GetAddr_7ca940() { return &g_addr_7ca940; }
extern "C" int g_addr_7ca980;
// FUNCTION: SpinTires.exe 0x007ca980 ?GetAddr_7ca980@exe_ae@@YAPAHXZ
// RELOC: 0x1 DIR32 _g_addr_7ca980
int* GetAddr_7ca980() { return &g_addr_7ca980; }
extern "C" int g_addr_7caa10;
// FUNCTION: SpinTires.exe 0x007caa10 ?GetAddr_7caa10@exe_ae@@YAPAHXZ
// RELOC: 0x1 DIR32 _g_addr_7caa10
int* GetAddr_7caa10() { return &g_addr_7caa10; }
extern "C" int g_addr_7cab40;
// FUNCTION: SpinTires.exe 0x007cab40 ?GetAddr_7cab40@exe_ae@@YAPAHXZ
// RELOC: 0x1 DIR32 _g_addr_7cab40
int* GetAddr_7cab40() { return &g_addr_7cab40; }
extern "C" int g_addr_7cab60;
// FUNCTION: SpinTires.exe 0x007cab60 ?GetAddr_7cab60@exe_ae@@YAPAHXZ
// RELOC: 0x1 DIR32 _g_addr_7cab60
int* GetAddr_7cab60() { return &g_addr_7cab60; }
extern "C" int g_addr_7cab80;
// FUNCTION: SpinTires.exe 0x007cab80 ?GetAddr_7cab80@exe_ae@@YAPAHXZ
// RELOC: 0x1 DIR32 _g_addr_7cab80
int* GetAddr_7cab80() { return &g_addr_7cab80; }
extern "C" int g_addr_7caba0;
// FUNCTION: SpinTires.exe 0x007caba0 ?GetAddr_7caba0@exe_ae@@YAPAHXZ
// RELOC: 0x1 DIR32 _g_addr_7caba0
int* GetAddr_7caba0() { return &g_addr_7caba0; }
extern "C" int g_addr_7cb470;
// FUNCTION: SpinTires.exe 0x007cb470 ?GetAddr_7cb470@exe_ae@@YAPAHXZ
// RELOC: 0x1 DIR32 _g_addr_7cb470
int* GetAddr_7cb470() { return &g_addr_7cb470; }
extern "C" int g_addr_7ce2f0;
// FUNCTION: SpinTires.exe 0x007ce2f0 ?GetAddr_7ce2f0@exe_ae@@YAPAHXZ
// RELOC: 0x1 DIR32 _g_addr_7ce2f0
int* GetAddr_7ce2f0() { return &g_addr_7ce2f0; }
extern "C" int g_addr_7d9990;
// FUNCTION: SpinTires.exe 0x007d9990 ?GetAddr_7d9990@exe_ae@@YAPAHXZ
// RELOC: 0x1 DIR32 _g_addr_7d9990
int* GetAddr_7d9990() { return &g_addr_7d9990; }
extern "C" int g_addr_7db000;
// FUNCTION: SpinTires.exe 0x007db000 ?GetAddr_7db000@exe_ae@@YAPAHXZ
// RELOC: 0x1 DIR32 _g_addr_7db000
int* GetAddr_7db000() { return &g_addr_7db000; }
extern "C" int g_addr_7dc020;
// FUNCTION: SpinTires.exe 0x007dc020 ?GetAddr_7dc020@exe_ae@@YAPAHXZ
// RELOC: 0x1 DIR32 _g_addr_7dc020
int* GetAddr_7dc020() { return &g_addr_7dc020; }
extern "C" int g_addr_7dc120;
// FUNCTION: SpinTires.exe 0x007dc120 ?GetAddr_7dc120@exe_ae@@YAPAHXZ
// RELOC: 0x1 DIR32 _g_addr_7dc120
int* GetAddr_7dc120() { return &g_addr_7dc120; }
extern "C" int g_addr_7dc130;
// FUNCTION: SpinTires.exe 0x007dc130 ?GetAddr_7dc130@exe_ae@@YAPAHXZ
// RELOC: 0x1 DIR32 _g_addr_7dc130
int* GetAddr_7dc130() { return &g_addr_7dc130; }
extern "C" int g_addr_7dc5a0;
// FUNCTION: SpinTires.exe 0x007dc5a0 ?GetAddr_7dc5a0@exe_ae@@YAPAHXZ
// RELOC: 0x1 DIR32 _g_addr_7dc5a0
int* GetAddr_7dc5a0() { return &g_addr_7dc5a0; }
extern "C" int g_addr_7dcf90;
// FUNCTION: SpinTires.exe 0x007dcf90 ?GetAddr_7dcf90@exe_ae@@YAPAHXZ
// RELOC: 0x1 DIR32 _g_addr_7dcf90
int* GetAddr_7dcf90() { return &g_addr_7dcf90; }
extern "C" int g_addr_7dd4b0;
// FUNCTION: SpinTires.exe 0x007dd4b0 ?GetAddr_7dd4b0@exe_ae@@YAPAHXZ
// RELOC: 0x1 DIR32 _g_addr_7dd4b0
int* GetAddr_7dd4b0() { return &g_addr_7dd4b0; }
extern "C" int g_addr_7df8f0;
// FUNCTION: SpinTires.exe 0x007df8f0 ?GetAddr_7df8f0@exe_ae@@YAPAHXZ
// RELOC: 0x1 DIR32 _g_addr_7df8f0
int* GetAddr_7df8f0() { return &g_addr_7df8f0; }
extern "C" int g_mem_7d9e30;
// FUNCTION: SpinTires.exe 0x007d9e30 ?GetMem_7d9e30@exe_ae@@YAHXZ
// RELOC: 0x1 DIR32 _g_mem_7d9e30
int GetMem_7d9e30() { return g_mem_7d9e30; }
extern "C" int g_mem_7db070;
// FUNCTION: SpinTires.exe 0x007db070 ?GetMem_7db070@exe_ae@@YAHXZ
// RELOC: 0x1 DIR32 _g_mem_7db070
int GetMem_7db070() { return g_mem_7db070; }
extern "C" int g_mem_7dc060;
// FUNCTION: SpinTires.exe 0x007dc060 ?GetMem_7dc060@exe_ae@@YAHXZ
// RELOC: 0x1 DIR32 _g_mem_7dc060
int GetMem_7dc060() { return g_mem_7dc060; }
extern "C" int g_mem_7dd3d0;
// FUNCTION: SpinTires.exe 0x007dd3d0 ?GetMem_7dd3d0@exe_ae@@YAHXZ
// RELOC: 0x1 DIR32 _g_mem_7dd3d0
int GetMem_7dd3d0() { return g_mem_7dd3d0; }
extern "C" int g_mem_7debe0;
// FUNCTION: SpinTires.exe 0x007debe0 ?GetMem_7debe0@exe_ae@@YAHXZ
// RELOC: 0x1 DIR32 _g_mem_7debe0
int GetMem_7debe0() { return g_mem_7debe0; }
extern "C" int g_vt_7c5910;
struct VtStore_7c5910 { void* m_vt; void Set(); };
// FUNCTION: SpinTires.exe 0x007c5910 ?Set@VtStore_7c5910@exe_ae@@QAEXXZ
// RELOC: 0x2 DIR32 _g_vt_7c5910
void VtStore_7c5910::Set() { m_vt = &g_vt_7c5910; }
extern "C" int g_vt_7c5920;
struct VtStore_7c5920 { void* m_vt; void Set(); };
// FUNCTION: SpinTires.exe 0x007c5920 ?Set@VtStore_7c5920@exe_ae@@QAEXXZ
// RELOC: 0x2 DIR32 _g_vt_7c5920
void VtStore_7c5920::Set() { m_vt = &g_vt_7c5920; }
extern "C" int g_vt_7c9ed0;
struct VtStore_7c9ed0 { void* m_vt; void Set(); };
// FUNCTION: SpinTires.exe 0x007c9ed0 ?Set@VtStore_7c9ed0@exe_ae@@QAEXXZ
// RELOC: 0x2 DIR32 _g_vt_7c9ed0
void VtStore_7c9ed0::Set() { m_vt = &g_vt_7c9ed0; }
extern "C" int g_vt_7c9f00;
struct VtStore_7c9f00 { void* m_vt; void Set(); };
// FUNCTION: SpinTires.exe 0x007c9f00 ?Set@VtStore_7c9f00@exe_ae@@QAEXXZ
// RELOC: 0x2 DIR32 _g_vt_7c9f00
void VtStore_7c9f00::Set() { m_vt = &g_vt_7c9f00; }
extern "C" int g_vt_7c9f30;
struct VtStore_7c9f30 { void* m_vt; void Set(); };
// FUNCTION: SpinTires.exe 0x007c9f30 ?Set@VtStore_7c9f30@exe_ae@@QAEXXZ
// RELOC: 0x2 DIR32 _g_vt_7c9f30
void VtStore_7c9f30::Set() { m_vt = &g_vt_7c9f30; }
extern "C" int g_vt_7cb6f0;
struct VtStore_7cb6f0 { void* m_vt; void Set(); };
// FUNCTION: SpinTires.exe 0x007cb6f0 ?Set@VtStore_7cb6f0@exe_ae@@QAEXXZ
// RELOC: 0x2 DIR32 _g_vt_7cb6f0
void VtStore_7cb6f0::Set() { m_vt = &g_vt_7cb6f0; }
extern "C" int g_vt_7ccea0;
struct VtStore_7ccea0 { void* m_vt; void Set(); };
// FUNCTION: SpinTires.exe 0x007ccea0 ?Set@VtStore_7ccea0@exe_ae@@QAEXXZ
// RELOC: 0x2 DIR32 _g_vt_7ccea0
void VtStore_7ccea0::Set() { m_vt = &g_vt_7ccea0; }
extern "C" int g_vt_7dd4c0;
struct VtStore_7dd4c0 { void* m_vt; void Set(); };
// FUNCTION: SpinTires.exe 0x007dd4c0 ?Set@VtStore_7dd4c0@exe_ae@@QAEXXZ
// RELOC: 0x2 DIR32 _g_vt_7dd4c0
void VtStore_7dd4c0::Set() { m_vt = &g_vt_7dd4c0; }
extern "C" int g_vt_7dd4d0;
struct VtStore_7dd4d0 { void* m_vt; void Set(); };
// FUNCTION: SpinTires.exe 0x007dd4d0 ?Set@VtStore_7dd4d0@exe_ae@@QAEXXZ
// RELOC: 0x2 DIR32 _g_vt_7dd4d0
void VtStore_7dd4d0::Set() { m_vt = &g_vt_7dd4d0; }
extern "C" int g_vt_7dd520;
struct VtStore_7dd520 { void* m_vt; void Set(); };
// FUNCTION: SpinTires.exe 0x007dd520 ?Set@VtStore_7dd520@exe_ae@@QAEXXZ
// RELOC: 0x2 DIR32 _g_vt_7dd520
void VtStore_7dd520::Set() { m_vt = &g_vt_7dd520; }
extern "C" int fwd_7c57a0();
// FUNCTION: SpinTires.exe 0x007c57a0 ?Jmp_7c57a0@exe_ae@@YAHXZ
// RELOC: 0x1 REL32 _fwd_7c57a0
int Jmp_7c57a0() { return fwd_7c57a0(); }
extern "C" int fwd_7c9d30();
// FUNCTION: SpinTires.exe 0x007c9d30 ?Jmp_7c9d30@exe_ae@@YAHXZ
// RELOC: 0x1 REL32 _fwd_7c9d30
int Jmp_7c9d30() { return fwd_7c9d30(); }
extern "C" int fwd_7c9d80();
// FUNCTION: SpinTires.exe 0x007c9d80 ?Jmp_7c9d80@exe_ae@@YAHXZ
// RELOC: 0x1 REL32 _fwd_7c9d80
int Jmp_7c9d80() { return fwd_7c9d80(); }
extern "C" int fwd_7c9e00();
// FUNCTION: SpinTires.exe 0x007c9e00 ?Jmp_7c9e00@exe_ae@@YAHXZ
// RELOC: 0x1 REL32 _fwd_7c9e00
int Jmp_7c9e00() { return fwd_7c9e00(); }
extern "C" int fwd_7c9e60();
// FUNCTION: SpinTires.exe 0x007c9e60 ?Jmp_7c9e60@exe_ae@@YAHXZ
// RELOC: 0x1 REL32 _fwd_7c9e60
int Jmp_7c9e60() { return fwd_7c9e60(); }
extern "C" int fwd_7cabb0();
// FUNCTION: SpinTires.exe 0x007cabb0 ?Jmp_7cabb0@exe_ae@@YAHXZ
// RELOC: 0x1 REL32 _fwd_7cabb0
int Jmp_7cabb0() { return fwd_7cabb0(); }
extern "C" int fwd_7d23f0();
// FUNCTION: SpinTires.exe 0x007d23f0 ?Jmp_7d23f0@exe_ae@@YAHXZ
// RELOC: 0x1 REL32 _fwd_7d23f0
int Jmp_7d23f0() { return fwd_7d23f0(); }
extern "C" int fwd_7d2530();
// FUNCTION: SpinTires.exe 0x007d2530 ?Jmp_7d2530@exe_ae@@YAHXZ
// RELOC: 0x1 REL32 _fwd_7d2530
int Jmp_7d2530() { return fwd_7d2530(); }
extern "C" int fwd_7d4f50();
// FUNCTION: SpinTires.exe 0x007d4f50 ?Jmp_7d4f50@exe_ae@@YAHXZ
// RELOC: 0x1 REL32 _fwd_7d4f50
int Jmp_7d4f50() { return fwd_7d4f50(); }
extern "C" int fwd_7d52f0();
// FUNCTION: SpinTires.exe 0x007d52f0 ?Jmp_7d52f0@exe_ae@@YAHXZ
// RELOC: 0x1 REL32 _fwd_7d52f0
int Jmp_7d52f0() { return fwd_7d52f0(); }
extern "C" int fwd_7d7d90();
// FUNCTION: SpinTires.exe 0x007d7d90 ?Jmp_7d7d90@exe_ae@@YAHXZ
// RELOC: 0x1 REL32 _fwd_7d7d90
int Jmp_7d7d90() { return fwd_7d7d90(); }
// FUNCTION: SpinTires.exe 0x007c5900 ?ZeroStd_7c5900@exe_ae@@YGHH@Z
int __stdcall ZeroStd_7c5900(int) { return 0; }
// FUNCTION: SpinTires.exe 0x007c96f0 ?Get@SxByte_7c96f0@exe_ae@@QBEHXZ
SXBYTE_LEAF(SxByte_7c96f0)
// FUNCTION: SpinTires.exe 0x007c9840 ?Get@PtrGet_7c9840@exe_ae@@QAEHXZ
PTRGET_LEAF(PtrGet_7c9840)
// FUNCTION: SpinTires.exe 0x007c9850 ?Get@PtrGet8_7c9850@exe_ae@@QAEHXZ
PTRGET8_LEAF(PtrGet8_7c9850)
// FUNCTION: SpinTires.exe 0x007d3500 ?Std6_7d3500@exe_ae@@YGXHHHHHH@Z
void __stdcall Std6_7d3500(int, int, int, int, int, int) {}
// FUNCTION: SpinTires.exe 0x007d3630 ?Get@MaskGet_7d3630@exe_ae@@QBEHXZ
MASKGET_LEAF(MaskGet_7d3630, 12)
// FUNCTION: SpinTires.exe 0x007d5840 ?Get@FloatGet_7d5840@exe_ae@@QBEMXZ
FLOATGET_LEAF(FloatGet_7d5840, 20)
// FUNCTION: SpinTires.exe 0x007d5880 ?Get@ByteGet_7d5880@exe_ae@@QBEDXZ
BYTEGET_LEAF(ByteGet_7d5880)
// FUNCTION: SpinTires.exe 0x007d5970 ?Clear@Clear2_7d5970@exe_ae@@QAEXXZ
AND2_LEAF(Clear2_7d5970, 12)
// FUNCTION: SpinTires.exe 0x007d59f0 ?Set@Set2_7d59f0@exe_ae@@QAEXH@Z
OR2RET4_LEAF(Set2_7d59f0, 12)
// FUNCTION: SpinTires.exe 0x007d64d0 ?Get@MaskGet_7d64d0@exe_ae@@QBEHXZ
MASKGET_LEAF(MaskGet_7d64d0, 56)
// FUNCTION: SpinTires.exe 0x007d94d0 ?Zero_7d94d0@exe_ae@@YAHXZ
int Zero_7d94d0() { return 0; }

// ---------------------------------------------------------------------------
// Virtual tail-call adjustors: scale the second stack argument and tail-jump
// through vtable slot 4 (`mov [esp+8], scaled; jmp eax`).  The scale factor is
// the element stride: 4, 8, 12, 16, 32, 80, 128, 144 bytes.
// ---------------------------------------------------------------------------
struct VtTail4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(int a, int b);

#define DECL_VT_SCALE(name) void name(int a, int i);
    DECL_VT_SCALE(scale_7c0a00)
    DECL_VT_SCALE(scale_7cae00)
    DECL_VT_SCALE(scale_7cae90)
    DECL_VT_SCALE(scale_7caec0)
    DECL_VT_SCALE(scale_7caef0)
    DECL_VT_SCALE(scale_7caf50)
    DECL_VT_SCALE(scale_7cafb0)
    DECL_VT_SCALE(scale_7cafe0)
    DECL_VT_SCALE(scale_7cb010)
    DECL_VT_SCALE(scale_7cdaf0)
    DECL_VT_SCALE(scale_7cdb80)
    DECL_VT_SCALE(scale_7d3c00)
    DECL_VT_SCALE(scale_7d5940)
    DECL_VT_SCALE(scale_7dd130)
    DECL_VT_SCALE(scale_7dd6b0)
    DECL_VT_SCALE(scale_7c5a90)
    DECL_VT_SCALE(scale_7cae60)
    DECL_VT_SCALE(scale_7d02c0)
    DECL_VT_SCALE(scale_7c5ad0)
    DECL_VT_SCALE(scale_7d2510)
    DECL_VT_SCALE(scale_7caf20)
    DECL_VT_SCALE(scale_7dfa10)
    DECL_VT_SCALE(scale_7cae30)
    DECL_VT_SCALE(scale_7d7f60)
    DECL_VT_SCALE(scale_7c09e0)
    DECL_VT_SCALE(scale_7caf80)
#undef DECL_VT_SCALE
};
// FUNCTION: SpinTires.exe 0x007c0a00 ?scale_7c0a00@VtTail4@exe_ae@@QAEXHH@Z
void VtTail4::scale_7c0a00(int a, int i) { v4(a, i * 4); }
// FUNCTION: SpinTires.exe 0x007cae00 ?scale_7cae00@VtTail4@exe_ae@@QAEXHH@Z
void VtTail4::scale_7cae00(int a, int i) { v4(a, i * 4); }
// FUNCTION: SpinTires.exe 0x007cae90 ?scale_7cae90@VtTail4@exe_ae@@QAEXHH@Z
void VtTail4::scale_7cae90(int a, int i) { v4(a, i * 4); }
// FUNCTION: SpinTires.exe 0x007caec0 ?scale_7caec0@VtTail4@exe_ae@@QAEXHH@Z
void VtTail4::scale_7caec0(int a, int i) { v4(a, i * 4); }
// FUNCTION: SpinTires.exe 0x007caef0 ?scale_7caef0@VtTail4@exe_ae@@QAEXHH@Z
void VtTail4::scale_7caef0(int a, int i) { v4(a, i * 4); }
// FUNCTION: SpinTires.exe 0x007caf50 ?scale_7caf50@VtTail4@exe_ae@@QAEXHH@Z
void VtTail4::scale_7caf50(int a, int i) { v4(a, i * 4); }
// FUNCTION: SpinTires.exe 0x007cafb0 ?scale_7cafb0@VtTail4@exe_ae@@QAEXHH@Z
void VtTail4::scale_7cafb0(int a, int i) { v4(a, i * 4); }
// FUNCTION: SpinTires.exe 0x007cafe0 ?scale_7cafe0@VtTail4@exe_ae@@QAEXHH@Z
void VtTail4::scale_7cafe0(int a, int i) { v4(a, i * 4); }
// FUNCTION: SpinTires.exe 0x007cb010 ?scale_7cb010@VtTail4@exe_ae@@QAEXHH@Z
void VtTail4::scale_7cb010(int a, int i) { v4(a, i * 4); }
// FUNCTION: SpinTires.exe 0x007cdaf0 ?scale_7cdaf0@VtTail4@exe_ae@@QAEXHH@Z
void VtTail4::scale_7cdaf0(int a, int i) { v4(a, i * 4); }
// FUNCTION: SpinTires.exe 0x007cdb80 ?scale_7cdb80@VtTail4@exe_ae@@QAEXHH@Z
void VtTail4::scale_7cdb80(int a, int i) { v4(a, i * 4); }
// FUNCTION: SpinTires.exe 0x007d3c00 ?scale_7d3c00@VtTail4@exe_ae@@QAEXHH@Z
void VtTail4::scale_7d3c00(int a, int i) { v4(a, i * 4); }
// FUNCTION: SpinTires.exe 0x007d5940 ?scale_7d5940@VtTail4@exe_ae@@QAEXHH@Z
void VtTail4::scale_7d5940(int a, int i) { v4(a, i * 4); }
// FUNCTION: SpinTires.exe 0x007dd130 ?scale_7dd130@VtTail4@exe_ae@@QAEXHH@Z
void VtTail4::scale_7dd130(int a, int i) { v4(a, i * 4); }
// FUNCTION: SpinTires.exe 0x007dd6b0 ?scale_7dd6b0@VtTail4@exe_ae@@QAEXHH@Z
void VtTail4::scale_7dd6b0(int a, int i) { v4(a, i * 4); }
// FUNCTION: SpinTires.exe 0x007c5a90 ?scale_7c5a90@VtTail4@exe_ae@@QAEXHH@Z
void VtTail4::scale_7c5a90(int a, int i) { v4(a, i * 8); }
// FUNCTION: SpinTires.exe 0x007cae60 ?scale_7cae60@VtTail4@exe_ae@@QAEXHH@Z
void VtTail4::scale_7cae60(int a, int i) { v4(a, i * 8); }
// FUNCTION: SpinTires.exe 0x007d02c0 ?scale_7d02c0@VtTail4@exe_ae@@QAEXHH@Z
void VtTail4::scale_7d02c0(int a, int i) { v4(a, i * 8); }
// FUNCTION: SpinTires.exe 0x007c5ad0 ?scale_7c5ad0@VtTail4@exe_ae@@QAEXHH@Z
void VtTail4::scale_7c5ad0(int a, int i) { v4(a, i * 16); }
// FUNCTION: SpinTires.exe 0x007d2510 ?scale_7d2510@VtTail4@exe_ae@@QAEXHH@Z
void VtTail4::scale_7d2510(int a, int i) { v4(a, i * 16); }
// FUNCTION: SpinTires.exe 0x007caf20 ?scale_7caf20@VtTail4@exe_ae@@QAEXHH@Z
void VtTail4::scale_7caf20(int a, int i) { v4(a, i * 32); }
// FUNCTION: SpinTires.exe 0x007dfa10 ?scale_7dfa10@VtTail4@exe_ae@@QAEXHH@Z
void VtTail4::scale_7dfa10(int a, int i) { v4(a, i * 128); }
// FUNCTION: SpinTires.exe 0x007cae30 ?scale_7cae30@VtTail4@exe_ae@@QAEXHH@Z
void VtTail4::scale_7cae30(int a, int i) { v4(a, i * 12); }
// FUNCTION: SpinTires.exe 0x007d7f60 ?scale_7d7f60@VtTail4@exe_ae@@QAEXHH@Z
void VtTail4::scale_7d7f60(int a, int i) { v4(a, i * 12); }
// FUNCTION: SpinTires.exe 0x007c09e0 ?scale_7c09e0@VtTail4@exe_ae@@QAEXHH@Z
void VtTail4::scale_7c09e0(int a, int i) { v4(a, i * 144); }
// FUNCTION: SpinTires.exe 0x007caf80 ?scale_7caf80@VtTail4@exe_ae@@QAEXHH@Z
void VtTail4::scale_7caf80(int a, int i) { v4(a, i * 80); }

// ---------------------------------------------------------------------------
// TLS allocator release helpers: a null check followed by an indirect call to
// slot 8 of the TLS-resident allocator vtable with the block pointer and size.
// ---------------------------------------------------------------------------
extern "C" u32 g_exe_00cba834;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct TlsFreeVtblAE {
    u8 m_pad[4];
    void* (__stdcall* m4)(u32);
    void (__stdcall* m8)(void*, u32);
};
struct TlsFreeCtxAE { TlsFreeVtblAE* m_vtbl; };
struct TlsFreeBlockAE {
    u8 m_pad[0x2c];
    TlsFreeCtxAE* m2c;
};
DECOMP_OFFSET_ASSERT(TlsFreeVtblAE, m8, 0x08);
DECOMP_OFFSET_ASSERT(TlsFreeBlockAE, m2c, 0x2c);

// FUNCTION: SpinTires.exe 0x007cb680 ?tls_free_7cb680@exe_ae@@YAXPAX@Z
// RELOC: 0xa DIR32 _g_exe_00cba834
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
void tls_free_7cb680(void* p) {
    if (!p) return;
    void (__stdcall* fn)(void*, u32) = ((TlsFreeBlockAE*)TlsGetValue(g_exe_00cba834))->m2c->m_vtbl->m8;
    fn(p, 0x18);
}

#define DEF_TLS_FREE_BODY(name, sz) \
    void name(void* p) { \
        if (!p) return; \
        void (__stdcall* fn)(void*, u32) = ((TlsFreeBlockAE*)TlsGetValue(g_exe_00cba834))->m2c->m_vtbl->m8; \
        fn(p, sz); \
    }

// FUNCTION: SpinTires.exe 0x007cb6b0 ?tls_free_7cb6b0@exe_ae@@YAXPAX@Z
// RELOC: 0xa DIR32 _g_exe_00cba834
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
DEF_TLS_FREE_BODY(tls_free_7cb6b0, 0x20)
// FUNCTION: SpinTires.exe 0x007cba20 ?tls_free_7cba20@exe_ae@@YAXPAX@Z
// RELOC: 0xa DIR32 _g_exe_00cba834
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
DEF_TLS_FREE_BODY(tls_free_7cba20, 0x4)
// FUNCTION: SpinTires.exe 0x007cba50 ?tls_free_7cba50@exe_ae@@YAXPAX@Z
// RELOC: 0xa DIR32 _g_exe_00cba834
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
DEF_TLS_FREE_BODY(tls_free_7cba50, 0x4)
// FUNCTION: SpinTires.exe 0x007ce200 ?tls_free_7ce200@exe_ae@@YAXPAX@Z
// RELOC: 0xa DIR32 _g_exe_00cba834
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
DEF_TLS_FREE_BODY(tls_free_7ce200, 0x50)
// FUNCTION: SpinTires.exe 0x007d3300 ?tls_free_7d3300@exe_ae@@YAXPAX@Z
// RELOC: 0xa DIR32 _g_exe_00cba834
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
DEF_TLS_FREE_BODY(tls_free_7d3300, 0x14)
// FUNCTION: SpinTires.exe 0x007dd820 ?tls_free_7dd820@exe_ae@@YAXPAX@Z
// RELOC: 0xa DIR32 _g_exe_00cba834
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
DEF_TLS_FREE_BODY(tls_free_7dd820, 0x10)
#undef DEF_TLS_FREE_BODY

// ---------------------------------------------------------------------------
// TLS allocator slot-4 forwarding thunks.
// ---------------------------------------------------------------------------
struct TlsCall4VtblAE {
    u8 m_pad[4];
    int (__stdcall* m4)(int);
};
struct TlsCall4CtxAE { TlsCall4VtblAE* m_vtbl; };
struct TlsCall4BlockAE {
    u8 m_pad[0x2c];
    TlsCall4CtxAE* m2c;
};
DECOMP_OFFSET_ASSERT(TlsCall4VtblAE, m4, 0x04);
DECOMP_OFFSET_ASSERT(TlsCall4BlockAE, m2c, 0x2c);

// FUNCTION: SpinTires.exe 0x007d32e0 ?tls_call_7d32e0@exe_ae@@YGHH@Z size=25
// RELOC: 0x1 DIR32 _g_exe_00cba834
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
struct TlsCallObjAE {
    virtual int m4(int);
    virtual void m8(void*, u32);
};
int __stdcall tls_call_7d32e0(int a) {
    TlsCallObjAE* obj = (TlsCallObjAE*)((TlsCall4BlockAE*)TlsGetValue(g_exe_00cba834))->m2c;
    int (TlsCallObjAE::*fn)(int) = *(int (TlsCallObjAE::**)(int))((char*)*(void**)obj + 4);
    return (obj->*fn)(a);
}

// ---------------------------------------------------------------------------
// Stdcall flag setters and paired pointer clears.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x007cc690 ?SetTrue_7cc690@exe_ae@@YGXPAH@Z
void __stdcall SetTrue_7cc690(int* p) { *reinterpret_cast<char*>(p) = 1; }
// FUNCTION: SpinTires.exe 0x007d90f0 ?SetTrue_7d90f0@exe_ae@@YGXPAHHHHHH@Z
void __stdcall SetTrue_7d90f0(int* p, int, int, int, int, int) { *reinterpret_cast<char*>(p) = 1; }
// FUNCTION: SpinTires.exe 0x007d9100 ?SetTrue_7d9100@exe_ae@@YGXPAHHHHH@Z
void __stdcall SetTrue_7d9100(int* p, int, int, int, int) { *reinterpret_cast<char*>(p) = 1; }
// FUNCTION: SpinTires.exe 0x007d9110 ?SetTrue_7d9110@exe_ae@@YGXPAHHHHHHHH@Z
void __stdcall SetTrue_7d9110(int* p, int, int, int, int, int, int, int) { *reinterpret_cast<char*>(p) = 1; }
// FUNCTION: SpinTires.exe 0x007d9120 ?SetTrue_7d9120@exe_ae@@YGXPAHHH@Z
void __stdcall SetTrue_7d9120(int* p, int, int) { *reinterpret_cast<char*>(p) = 1; }
// FUNCTION: SpinTires.exe 0x007dd5d0 ?SetTrue_7dd5d0@exe_ae@@YGXPAH@Z
void __stdcall SetTrue_7dd5d0(int* p) { *reinterpret_cast<char*>(p) = 1; }

extern "C" int g_exe_00ca4da0;
// FUNCTION: SpinTires.exe 0x007d99b0 ?InitPair_7d99b0@exe_ae@@YGXPAH0@Z
// RELOC: 0xa DIR32 _g_exe_00ca4da0
void __stdcall InitPair_7d99b0(int* a, int* b) { *a = (int)&g_exe_00ca4da0; *b = 1; }
// FUNCTION: SpinTires.exe 0x007db040 ?ClearPair_7db040@exe_ae@@YGXPAH0@Z
void __stdcall ClearPair_7db040(int* a, int* b) { *a = 0; *b = 0; }

// ---------------------------------------------------------------------------
// Tagged array release: deallocate the buffer (capacity * element stride)
// through the allocator's slot-10 free function, then reset the header.
// The high bit of m_capacity marks an inline/unowned buffer.
// ---------------------------------------------------------------------------
struct AllocObjAE {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void m10(void*, u32);
};
struct AllocVtblAE10 {
    u8 m_pad[0x10];
    void (AllocObjAE::*m10)(void*, u32);
};
struct AllocCtxAE10 { AllocVtblAE10* m_vtbl; };
DECOMP_OFFSET_ASSERT(AllocVtblAE10, m10, 0x10);

#define DEF_ARRAY_RELEASE(name, stride) \
    struct name { \
        void* m_data; \
        int m_count; \
        u32 m_capacity; \
        void Release(AllocObjAE* alloc); \
    }; \
    DECOMP_OFFSET_ASSERT(name, m_count, 0x04); \
    DECOMP_OFFSET_ASSERT(name, m_capacity, 0x08); \
    void name::Release(AllocObjAE* alloc) { \
        u32 cap = m_capacity; \
        m_count = 0; \
        if (!(cap & 0x80000000u)) { \
            void (AllocObjAE::*fn)(void*, u32) = *(void (AllocObjAE::**)(void*, u32))((char*)*(void**)alloc + 0x10); \
            u32 bytes = (cap & 0x3fffffffu) * stride; \
            (alloc->*fn)(m_data, bytes); \
        } \
        m_data = 0; \
        m_capacity = 0x80000000u; \
    }

// FUNCTION: SpinTires.exe 0x007c0fb0 ?Release@ArrayRelease_7c0fb0@exe_ae@@QAEXPAUAllocObjAE@2@@Z
DEF_ARRAY_RELEASE(ArrayRelease_7c0fb0, 144)
// FUNCTION: SpinTires.exe 0x007c5de0 ?Release@ArrayRelease_7c5de0@exe_ae@@QAEXPAUAllocObjAE@2@@Z
DEF_ARRAY_RELEASE(ArrayRelease_7c5de0, 16)
// FUNCTION: SpinTires.exe 0x007c6000 ?Release@ArrayRelease_7c6000@exe_ae@@QAEXPAUAllocObjAE@2@@Z
DEF_ARRAY_RELEASE(ArrayRelease_7c6000, 8)
// FUNCTION: SpinTires.exe 0x007cbb60 ?Release@ArrayRelease_7cbb60@exe_ae@@QAEXPAUAllocObjAE@2@@Z
DEF_ARRAY_RELEASE(ArrayRelease_7cbb60, 12)
// FUNCTION: SpinTires.exe 0x007cbba0 ?Release@ArrayRelease_7cbba0@exe_ae@@QAEXPAUAllocObjAE@2@@Z
DEF_ARRAY_RELEASE(ArrayRelease_7cbba0, 8)
// FUNCTION: SpinTires.exe 0x007cbca0 ?Release@ArrayRelease_7cbca0@exe_ae@@QAEXPAUAllocObjAE@2@@Z
DEF_ARRAY_RELEASE(ArrayRelease_7cbca0, 32)
// FUNCTION: SpinTires.exe 0x007cbd20 ?Release@ArrayRelease_7cbd20@exe_ae@@QAEXPAUAllocObjAE@2@@Z
DEF_ARRAY_RELEASE(ArrayRelease_7cbd20, 80)
// FUNCTION: SpinTires.exe 0x007d04a0 ?Release@ArrayRelease_7d04a0@exe_ae@@QAEXPAUAllocObjAE@2@@Z
DEF_ARRAY_RELEASE(ArrayRelease_7d04a0, 8)
// FUNCTION: SpinTires.exe 0x007d25a0 ?Release@ArrayRelease_7d25a0@exe_ae@@QAEXPAUAllocObjAE@2@@Z
DEF_ARRAY_RELEASE(ArrayRelease_7d25a0, 16)
// FUNCTION: SpinTires.exe 0x007d8f40 ?Release@ArrayRelease_7d8f40@exe_ae@@QAEXPAUAllocObjAE@2@@Z
DEF_ARRAY_RELEASE(ArrayRelease_7d8f40, 12)
#undef DEF_ARRAY_RELEASE

// ---------------------------------------------------------------------------
// Small field accessors and table lookups.
// ---------------------------------------------------------------------------
struct Field4Setter {
    char m_pad[4];
    int m_value;
    void Set(int v);
};
DECOMP_OFFSET_ASSERT(Field4Setter, m_value, 0x04);
// FUNCTION: SpinTires.exe 0x007ce1f0 ?Set@Field4Setter@exe_ae@@QAEXH@Z
void Field4Setter::Set(int v) { m_value = v; }

extern "C" int g_exe_00cc6a8c;
// FUNCTION: SpinTires.exe 0x007dffb0 ?Get_7dffb0@exe_ae@@YAHXZ
// RELOC: 0x1 DIR32 _g_exe_00cc6a8c
int Get_7dffb0() { return g_exe_00cc6a8c; }

extern "C" int g_exe_00cc6a74[64];
struct IndexedGet {
    char m_pad[0x20];
    int m_index;
    int Get() const;
};
DECOMP_OFFSET_ASSERT(IndexedGet, m_index, 0x20);
// FUNCTION: SpinTires.exe 0x007dc420 ?Get@IndexedGet@exe_ae@@QBEHXZ
// RELOC: 0x6 DIR32 _g_exe_00cc6a74
int IndexedGet::Get() const { return g_exe_00cc6a74[m_index]; }

// ---------------------------------------------------------------------------
// Delta-based 8-byte block copy loops.
// ---------------------------------------------------------------------------
struct Pair8 { int a, b; };
// FUNCTION: SpinTires.exe 0x007cda30 ?Copy240@exe_ae@@YAXPAX0@Z
void Copy240(void* dst, void* src) {
    char* d = static_cast<char*>(dst);
    int delta = static_cast<int>(reinterpret_cast<unsigned int>(src) - reinterpret_cast<unsigned int>(dst));
    for (int i = 30; i != 0; i -= 1) {
        Pair8 v = *reinterpret_cast<Pair8*>(d + delta);
        *reinterpret_cast<Pair8*>(d) = v;
        d += 8;
    }
}

// ---------------------------------------------------------------------------
// TLS allocator slot-4 / slot-8 forwarding calls.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x007d3330 ?tls_call_7d3330@exe_ae@@YAHH@Z
// RELOC: 0x1 DIR32 _g_exe_00cba834
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
int __cdecl tls_call_7d3330(int a) {
    int v = a;
    v += v;
    v += v;
    int (__stdcall* fn)(int) = ((TlsCall4BlockAE*)TlsGetValue(g_exe_00cba834))->m2c->m_vtbl->m4;
    return fn(v);
}

extern "C" u32 g_exe_00cba834;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
struct TlsCall8VtblAE {
    u8 m_pad[4];
    void* (__stdcall* m4)(u32);
    void (__stdcall* m8)(void*, u32);
};
struct TlsCall8CtxAE { TlsCall8VtblAE* m_vtbl; };
struct TlsCall8BlockAE {
    u8 m_pad[0x2c];
    TlsCall8CtxAE* m2c;
};
DECOMP_OFFSET_ASSERT(TlsCall8VtblAE, m8, 0x08);
DECOMP_OFFSET_ASSERT(TlsCall8BlockAE, m2c, 0x2c);

// FUNCTION: SpinTires.exe 0x007d3350 ?tls_call_7d3350@exe_ae@@YAXPAXH@Z
// RELOC: 0x1 DIR32 _g_exe_00cba834
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
void __cdecl tls_call_7d3350(void* p, int n) {
    void (__stdcall* fn)(void*, u32) = ((TlsCall8BlockAE*)TlsGetValue(g_exe_00cba834))->m2c->m_vtbl->m8;
    fn(p, n * 4);
}

// ---------------------------------------------------------------------------
// Virtual dispatch with decrement and result flag.
// ---------------------------------------------------------------------------
struct VtCallDec_7c58d0 {
    virtual void v0();
    virtual void v1();
    virtual void m8(int a, int b);
    void Call(int* flagOut, int a2, int* counter, int a4, int a5);
};
// FUNCTION: SpinTires.exe 0x007c58d0 ?Call@VtCallDec_7c58d0@exe_ae@@QAEXPAHH0HH@Z
void VtCallDec_7c58d0::Call(int* flagOut, int a2, int* counter, int a4, int a5) {
    m8(a2, a5);
    --*counter;
    *reinterpret_cast<char*>(flagOut) = 1;
}

// ---------------------------------------------------------------------------
// Lazy one-shot initialisation through a virtual method.
// ---------------------------------------------------------------------------
struct LazyInit_7d50c0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    u8 m_pad[8];
    u8 m_flags;     // +0xc
    void Init();
};
DECOMP_OFFSET_ASSERT(LazyInit_7d50c0, m_flags, 0x0c);
// FUNCTION: SpinTires.exe 0x007d50c0 ?Init@LazyInit_7d50c0@exe_ae@@QAEXXZ
void LazyInit_7d50c0::Init() {
    if (!(m_flags & 1)) {
        v2();
        m_flags |= 1;
    }
}

// ---------------------------------------------------------------------------
// Linear index lookup in a tagged array.
// ---------------------------------------------------------------------------
struct FindArray_7cd080 {
    char m_pad[0x6c];
    int* m_data;    // +0x6c
    int m_count;    // +0x70
    int Find(int key);
};
DECOMP_OFFSET_ASSERT(FindArray_7cd080, m_data, 0x6c);
DECOMP_OFFSET_ASSERT(FindArray_7cd080, m_count, 0x70);
// FUNCTION: SpinTires.exe 0x007cd080 ?Find@FindArray_7cd080@exe_ae@@QAEHH@Z
int FindArray_7cd080::Find(int key) {
    int n = m_count;
    for (int i = 0; i < n; ++i) {
        if (m_data[i] == key) return i;
    }
    return -1;
}

// ---------------------------------------------------------------------------
// Reverse-order element destruction over an explicit (data, count) range.
// ---------------------------------------------------------------------------
struct Elem240 {
    virtual void Destroy(int flag);
    char m_pad[0xec];
};
DECOMP_SIZE_ASSERT(Elem240, 0xf0);
// FUNCTION: SpinTires.exe 0x007cda00 ?DestroyRange240@exe_ae@@YAXPAUElem240@1@H@Z
void DestroyRange240(Elem240* data, int count) {
    for (int i = count - 1; i >= 0; --i) {
        data[i].Destroy(0);
    }
}

struct Elem128 {
    virtual void Destroy(int flag);
    char m_pad[0x7c];
};
DECOMP_SIZE_ASSERT(Elem128, 0x80);
// FUNCTION: SpinTires.exe 0x007df950 ?DestroyRange128@exe_ae@@YAXPAUElem128@1@H@Z
void DestroyRange128(Elem128* data, int count) {
    for (int i = count - 1; i >= 0; --i) {
        data[i].Destroy(0);
    }
}

struct Array240Clear {
    Elem240* m_data;
    int m_count;
    u32 m_capacity;
    void Clear();
};
DECOMP_OFFSET_ASSERT(Array240Clear, m_count, 0x04);
// FUNCTION: SpinTires.exe 0x007cdb10 ?Clear@Array240Clear@exe_ae@@QAEXXZ
void Array240Clear::Clear() {
    DestroyRange240(m_data, m_count);
    m_count = 0;
}

struct Array128Clear {
    Elem128* m_data;
    int m_count;
    u32 m_capacity;
    void Clear();
};
DECOMP_OFFSET_ASSERT(Array128Clear, m_count, 0x04);
// FUNCTION: SpinTires.exe 0x007df9d0 ?Clear@Array128Clear@exe_ae@@QAEXXZ
void Array128Clear::Clear() {
    DestroyRange128(m_data, m_count);
    m_count = 0;
}

struct Alloc_c9d034 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void m10(void*, u32);
};
struct AllocVtbl_c9d034 {
    u8 m_pad[0x10];
    void (Alloc_c9d034::*m10)(void*, u32);
};
DECOMP_OFFSET_ASSERT(AllocVtbl_c9d034, m10, 0x10);
extern "C" u32 g_exe_00c9d034;
#define ALLOC_C9D034_CALL(p, sz) \
    do { \
        void (Alloc_c9d034::*fn)(void*, u32) = ((AllocVtbl_c9d034*)*(void**)&g_exe_00c9d034)->m10; \
        (((Alloc_c9d034*)&g_exe_00c9d034)->*fn)(p, sz); \
    } while (0)
struct Array240Full {
    Elem240* m_data;   // +0
    int m_count;       // +4
    u32 m_capacity;    // +8
    void DestroyAll();
};
DECOMP_OFFSET_ASSERT(Array240Full, m_count, 0x04);
DECOMP_OFFSET_ASSERT(Array240Full, m_capacity, 0x08);
// FUNCTION: SpinTires.exe 0x007cdfa0 ?DestroyAll@Array240Full@exe_ae@@QAEXXZ
// RELOC: 0x4a DIR32 _g_exe_00c9d034
// RELOC: 0x61 DIR32 _g_exe_00c9d034
void Array240Full::DestroyAll() {
    DestroyRange240(m_data, m_count);
    u32 cap = m_capacity;
    u32 own = 0x80000000u;
    m_count = 0;
    if (!(cap & own)) {
        u32 bytes = (cap & 0x3fffffffu) * 240u;
        ALLOC_C9D034_CALL(m_data, bytes);
    }
    m_capacity = own;
    m_data = 0;
}

struct Array240ArgFull {
    Elem240* m_data;   // +0
    int m_count;       // +4
    u32 m_capacity;    // +8
    void DestroyAll(AllocObjAE* alloc);
};
DECOMP_OFFSET_ASSERT(Array240ArgFull, m_count, 0x04);
DECOMP_OFFSET_ASSERT(Array240ArgFull, m_capacity, 0x08);
// FUNCTION: SpinTires.exe 0x007cddd0 ?DestroyAll@Array240ArgFull@exe_ae@@QAEXPAUAllocObjAE@2@@Z
void Array240ArgFull::DestroyAll(AllocObjAE* alloc) {
    DestroyRange240(m_data, m_count);
    u32 cap = m_capacity;
    u32 own = 0x80000000u;
    m_count = 0;
    if (!(cap & own)) {
        u32 bytes = (cap & 0x3fffffffu) * 240u;
        alloc->m10(m_data, bytes);
    }
    m_capacity = own;
    m_data = 0;
}

struct Array240Full_7ce0a0 {
    Elem240* m_data;
    int m_count;
    u32 m_capacity;
    void DestroyAll();
};
// FUNCTION: SpinTires.exe 0x007ce0a0 ?DestroyAll@Array240Full_7ce0a0@exe_ae@@QAEXXZ
// RELOC: 0x4a DIR32 _g_exe_00c9d034
// RELOC: 0x61 DIR32 _g_exe_00c9d034
void Array240Full_7ce0a0::DestroyAll() {
    DestroyRange240(m_data, m_count);
    u32 cap = m_capacity;
    u32 own = 0x80000000u;
    m_count = 0;
    if (!(cap & own)) {
        u32 bytes = (cap & 0x3fffffffu) * 240u;
        ALLOC_C9D034_CALL(m_data, bytes);
    }
    m_capacity = own;
    m_data = 0;
}

struct Array128ArgFull {
    Elem128* m_data;
    int m_count;
    u32 m_capacity;
    void DestroyAll(AllocObjAE* alloc);
};
DECOMP_OFFSET_ASSERT(Array128ArgFull, m_count, 0x04);
DECOMP_OFFSET_ASSERT(Array128ArgFull, m_capacity, 0x08);
// FUNCTION: SpinTires.exe 0x007dfaa0 ?DestroyAll@Array128ArgFull@exe_ae@@QAEXPAUAllocObjAE@2@@Z
void Array128ArgFull::DestroyAll(AllocObjAE* alloc) {
    DestroyRange128(m_data, m_count);
    u32 cap = m_capacity;
    u32 own = 0x80000000u;
    m_count = 0;
    if (!(cap & own)) {
        u32 bytes = (cap & 0x3fffffffu) * 128u;
        alloc->m10(m_data, bytes);
    }
    m_capacity = own;
    m_data = 0;
}

#define DEF_ARRAY128_FULL(name) \
    void name::DestroyAll() { \
        DestroyRange128(m_data, m_count); \
        u32 cap = m_capacity; \
        u32 own = 0x80000000u; \
        m_count = 0; \
        if (!(cap & own)) { \
            u32 bytes = (cap & 0x3fffffffu) * 128u; \
            ALLOC_C9D034_CALL(m_data, bytes); \
        } \
        m_capacity = own; \
        m_data = 0; \
    }
struct Array128Full_7dfcf0 {
    Elem128* m_data; int m_count; u32 m_capacity; void DestroyAll();
};
struct Array128Full_7dff00 {
    Elem128* m_data; int m_count; u32 m_capacity; void DestroyAll();
};
// FUNCTION: SpinTires.exe 0x007dfcf0 ?DestroyAll@Array128Full_7dfcf0@exe_ae@@QAEXXZ
// RELOC: 0x3d DIR32 _g_exe_00c9d034
// RELOC: 0x51 DIR32 _g_exe_00c9d034
DEF_ARRAY128_FULL(Array128Full_7dfcf0)
// FUNCTION: SpinTires.exe 0x007dff00 ?DestroyAll@Array128Full_7dff00@exe_ae@@QAEXXZ
// RELOC: 0x3d DIR32 _g_exe_00c9d034
// RELOC: 0x51 DIR32 _g_exe_00c9d034
DEF_ARRAY128_FULL(Array128Full_7dff00)
#undef DEF_ARRAY128_FULL

// === COVERAGE BLOCK END ===

// ---------------------------------------------------------------------------
// Coverage wave 28: MI adjustor thunks tail-jumping into 0x007ded30.
// ---------------------------------------------------------------------------
template<u32 Off> struct AdjBaseA {
    char m_pad[Off - 4];
    virtual void Method();
};
template<u32 Off> struct AdjBaseB {
    virtual void Method();
};
extern "C" void __fastcall FUN_007ded30(void* self);

struct Adj_007dec00 : AdjBaseA<0x28>, AdjBaseB<0x28> {
    void Method();
};
void Adj_007dec00::Method() { FUN_007ded30(this); }
Adj_007dec00 g_adj_007dec00;

// FUNCTION: SpinTires.exe 0x007dec00 ?Method@Adj_007dec00@exe_ae@@WCI@AEXXZ size=8
// RELOC: 0x4 REL32 ?Method@Adj_007dec00@exe_ae@@UAEXXZ

struct Adj_007dec10 : AdjBaseA<0x2c>, AdjBaseB<0x2c> {
    void Method();
};
void Adj_007dec10::Method() { FUN_007ded30(this); }
Adj_007dec10 g_adj_007dec10;

// FUNCTION: SpinTires.exe 0x007dec10 ?Method@Adj_007dec10@exe_ae@@WCM@AEXXZ size=8
// RELOC: 0x4 REL32 ?Method@Adj_007dec10@exe_ae@@UAEXXZ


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
//   0x007c58d0 (33B) Call@VtCallDec_7c58d0 (81.2%)  target loads the flag
//       pointer into eax after `dec dword ptr [eax]`; cl.exe hoists it into
//       ecx before the decrement.
//   0x007d32e0 (25B, 81.9%), 0x007d3330 (32B, 75.4%), 0x007d3350 (37B, 64.2%)
//       tls_call_*  target keeps the TLS ctx in ecx and calls the vtable
//       function non-tail-recursively (`mov edx,[ecx]; mov edx,[edx+4/8];
//       ...; call edx; ret`); cl.exe tail-jumps (`jmp edx`/`jmp eax`) and
//       folds `*4` into `lea`.
// ---------------------------------------------------------------------------
// === W30 HARVEST START ===

// ---------------------------------------------------------------------------
// Wave 30: systematic twin harvest. Each function below is a standalone
// SpinTires.exe function whose instruction stream matches an already-MATCHed
// template elsewhere in the image, differing only in REL32 call/jump operands.
// DIR32 data references and IAT slots are pinned from the target byte stream.
// ---------------------------------------------------------------------------

extern "C" unsigned long g_TlsIdx_00CBA834; // SpinTires.exe 0x00cba834
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern "C" u32 g_exe_00bece58;  // SpinTires.exe 0x00bece58
extern "C" u32 g_exe_00c9d034;  // SpinTires.exe 0x00c9d034
extern "C" u32 g_exe_00c9d02c;  // SpinTires.exe 0x00c9d02c
extern "C" void* g_exe_00bf664c; // SpinTires.exe 0x00bf664c
extern "C" void* g_exe_00bf662c; // SpinTires.exe 0x00bf662c
extern "C" float g_exe_00c56dc8; // SpinTires.exe 0x00c56dc8

struct W30_TlsVtable28;
struct W30_TlsObj28 {
    W30_TlsVtable28* m_vt;
    void* Set(short arg);
    void Notify(void* p, u16 w);
};
struct W30_TlsVtable28 {
    u8 m_pad00[4];
    void* (__thiscall W30_TlsObj28::*m_set)(short);        // +0x04
    void (__thiscall W30_TlsObj28::*m_notify)(void*, u16); // +0x08
};
DECOMP_OFFSET_ASSERT(W30_TlsVtable28, m_set, 0x04);
DECOMP_OFFSET_ASSERT(W30_TlsVtable28, m_notify, 0x08);
struct W30_TlsContext28 {
    u8 m_pad00[0x2c];
    W30_TlsObj28* m_obj; // +0x2c
};
DECOMP_OFFSET_ASSERT(W30_TlsContext28, m_obj, 0x2c);
struct W30_TlsVtbl4 { void* m_pad0; u8* (__stdcall *slot1)(u32 p); };
struct W30_TlsHolder4 { W30_TlsVtbl4* m_vt; };
struct W30_AllocVt8 {
    virtual void P0() {} virtual void P1() {}
    virtual void Free(void* p, u32 size) = 0;
};
struct W30_TlsBlock4 { u8 m_pad00[0x2c]; W30_TlsHolder4* m_holder; };
DECOMP_OFFSET_ASSERT(W30_TlsBlock4, m_holder, 0x2c);
struct W30_GlobalAlloc28 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* p, u32 size);
};
struct W30_GlobVec28 {
    u8* m_first; // +0x00
    int m_count; // +0x04
    u32 m_cap;   // +0x08
};
DECOMP_OFFSET_ASSERT(W30_GlobVec28, m_count, 0x04);
DECOMP_OFFSET_ASSERT(W30_GlobVec28, m_cap, 0x08);
struct W30_DeallocVtbl28 { u8 m_pad00[0x10]; void (__thiscall *m_dealloc)(void*, void*, u32); };
DECOMP_OFFSET_ASSERT(W30_DeallocVtbl28, m_dealloc, 0x10);

inline void W30_NotifyTls28(void* p) {
    W30_TlsContext28* ctx = (W30_TlsContext28*)TlsGetValue(g_TlsIdx_00CBA834);
    W30_TlsObj28* obj = ctx->m_obj;
    (obj->*obj->m_vt->m_notify)(p, *(u16*)((char*)p + 4));
}
inline void W30_SetTls28(u32 p) {
    W30_TlsBlock4* b = (W30_TlsBlock4*)TlsGetValue(g_TlsIdx_00CBA834);
    u8* r = b->m_holder->m_vt->slot1(p);
    *(u16*)(r + 4) = (u16)p;
}
inline void W30_FreeTlsFlag28(void* self) {
    W30_TlsContext28* tb = (W30_TlsContext28*)TlsGetValue(g_TlsIdx_00CBA834);
    W30_TlsObj28* obj = tb->m_obj;
    (obj->*obj->m_vt->m_notify)(self, *(u16*)((char*)self + 4));
}
inline void W30_ReleaseGlob4(W30_GlobVec28* v) {
    v->m_count = 0;
    u32 cap = v->m_cap;
    if ((cap & 0x80000000u) == 0) {
        ((W30_GlobalAlloc28*)&g_exe_00c9d034)->Free(v->m_first, (cap & 0x3fffffffu) * 4);
    }
    v->m_first = 0;
    v->m_cap = 0x80000000u;
}
struct W30_BufAlloc {
    virtual void Pad0() {} virtual void Pad1() {} virtual void Pad2() {}
    virtual void* Alloc(int* bytes) = 0;
    virtual void Free(void* ptr, u32 bytes) = 0;
};
struct W30_RelVecAlloc {
    virtual void Pad0() {} virtual void Pad1() {} virtual void Pad2() {}
    virtual void Deallocate(void* ptr, u32 bytes) = 0;
};
struct W30_RelVecAlloc4 {
    virtual void Pad0() {} virtual void Pad1() {} virtual void Pad2() {} virtual void Pad3() {}
    virtual void Deallocate(void* ptr, u32 bytes) = 0;
};
struct W30_Elem8 { u32 m_a; u32 m_b; };
struct W30_Elem12 { u32 m_v[3]; };
struct W30_ZeroArg { int m_zero; };
extern "C" int __cdecl W30_Callee_5973d0(void*, void*, int, int);
extern "C" void __fastcall W30_Callee_5953e0(void* p);
struct W30_PayloadByte {
    void* m_vtbl; // +0x00
    u8 m_flag;    // +0x04
    int m_value;  // +0x08
};
DECOMP_OFFSET_ASSERT(W30_PayloadByte, m_flag, 0x04);
DECOMP_OFFSET_ASSERT(W30_PayloadByte, m_value, 0x08);
struct W30_PayloadFloat {
    void* m_vtbl; // +0x00
    float m_f;    // +0x04
    u32 m_value;  // +0x08
};
DECOMP_OFFSET_ASSERT(W30_PayloadFloat, m_f, 0x04);
DECOMP_OFFSET_ASSERT(W30_PayloadFloat, m_value, 0x08);


// Opaque cdecl callees (pinned by REL32 from the target stream).
extern "C" void __cdecl W30_Callee_597460(...);
extern "C" void __cdecl W30_Callee_7d5300(...);


template<u32 Off> struct W30_AdjBaseA { char m_pad[Off - 4]; virtual void Method(); };
template<u32 Off> struct W30_AdjBaseB { virtual void Method(); };


// FUNCTION: SpinTires.exe 0x007c0bc0 ?Push@W30_PushView_7c0bc0@exe_ae@@QAEPAHPAXPAH@Z size=55
// RELOC: 0x19 REL32 _W30_Callee_597460
struct W30_PushView_7c0bc0 { s32* m_data; int m_size; u32 m_cap; s32* Push(void* alloc, s32* item); };
DECOMP_OFFSET_ASSERT(W30_PushView_7c0bc0, m_size, 0x04);
DECOMP_OFFSET_ASSERT(W30_PushView_7c0bc0, m_cap, 0x08);
s32* W30_PushView_7c0bc0::Push(void* alloc, s32* item) {
    if (m_size == (m_cap & 0x3fffffff))
        W30_Callee_597460(alloc, this, 4);
    s32* dst = &m_data[m_size];
    *dst = *item;
    m_size++;
    return dst;
}

// FUNCTION: SpinTires.exe 0x007c0c60 _FUN_7c0c60 size=70
// RELOC: 0x41 REL32 ?Alloc@W30_TlsAlloc_7c0c60@exe_ae@@QAEXPAXI@Z
struct W30_TlsAlloc2_7c0c60 {
    u8 m_pad[8]; u32 m_limit; u32 m_cur; u8 m_pad2[4]; u32 m_14;
    void Alloc(void* p, u32 alignedSz);
};
DECOMP_OFFSET_ASSERT(W30_TlsAlloc2_7c0c60, m_limit, 0x08);
DECOMP_OFFSET_ASSERT(W30_TlsAlloc2_7c0c60, m_cur, 0x0c);
DECOMP_OFFSET_ASSERT(W30_TlsAlloc2_7c0c60, m_14, 0x14);
extern "C" void __cdecl FUN_7c0c60(void* p, u32 n) {
    W30_TlsAlloc2_7c0c60* b = (W30_TlsAlloc2_7c0c60*)TlsGetValue(g_TlsIdx_00CBA834);
    u32 sz = (n * 4 + 0x7f) & 0xffffff80u;
    u32 asz = (sz + 0xf) & 0xfffffff0u;
    if ((int)sz > (int)b->m_limit || (u32)((char*)p + asz) != b->m_cur || b->m_14 == (u32)p) {
        b->Alloc(p, asz);
        return;
    }
    b->m_cur = (u32)p;
}

// FUNCTION: SpinTires.exe 0x007c0e20 ?Push4@W30_PushView_7c0e20@exe_ae@@QAEPAHPAH@Z size=55
// RELOC: 0x19 REL32 _W30_Callee_597460
struct W30_PushView_7c0e20 { s32* m_data; int m_size; u32 m_cap; s32* Push4(s32* item); };
DECOMP_OFFSET_ASSERT(W30_PushView_7c0e20, m_size, 0x04);
DECOMP_OFFSET_ASSERT(W30_PushView_7c0e20, m_cap, 0x08);
s32* W30_PushView_7c0e20::Push4(s32* item) {
    if (m_size == (m_cap & 0x3fffffff))
        W30_Callee_597460((void*)0x00c9d034, this, 4);
    s32* dst = &m_data[m_size];
    *dst = *item;
    m_size++;
    return dst;
}

// FUNCTION: SpinTires.exe 0x007c0f70 @FUN_7c0f70@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_7c0f70(W30_GlobVec28* self) { W30_ReleaseGlob4(self); }

// FUNCTION: SpinTires.exe 0x007c10f0 @FUN_7c10f0@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_7c10f0(W30_GlobVec28* self) { W30_ReleaseGlob4(self); }

// FUNCTION: SpinTires.exe 0x007c1150 ?Release_932c90@W30_Span_7c1150@exe_ae@@QAEXXZ size=63
// RELOC: 0x15 DIR32 _g_exe_00c9d034
// RELOC: 0x2a DIR32 _g_exe_00c9d034
struct W30_Span_7c1150 {
    void* m_data; int m_04; s32 m_size;
    void Release_932c90();
};
DECOMP_OFFSET_ASSERT(W30_Span_7c1150, m_04, 0x04);
DECOMP_OFFSET_ASSERT(W30_Span_7c1150, m_size, 0x08);
void W30_Span_7c1150::Release_932c90() {
    s32 n = m_size;
    m_04 = 0;
    if ((n & 0x80000000u) == 0) {
        ((W30_RelVecAlloc4*)&g_exe_00c9d034)->Deallocate(m_data, (n & 0x3fffffffu) * 144);
    }
    m_data = 0;
    m_size = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x007c1190 @FUN_7c1190@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_7c1190(W30_GlobVec28* self) { W30_ReleaseGlob4(self); }

// FUNCTION: SpinTires.exe 0x007c12d0 ?Release_932c90@W30_Span_7c12d0@exe_ae@@QAEXXZ size=63
// RELOC: 0x15 DIR32 _g_exe_00c9d034
// RELOC: 0x2a DIR32 _g_exe_00c9d034
struct W30_Span_7c12d0 {
    void* m_data; int m_04; s32 m_size;
    void Release_932c90();
};
DECOMP_OFFSET_ASSERT(W30_Span_7c12d0, m_04, 0x04);
DECOMP_OFFSET_ASSERT(W30_Span_7c12d0, m_size, 0x08);
void W30_Span_7c12d0::Release_932c90() {
    s32 n = m_size;
    m_04 = 0;
    if ((n & 0x80000000u) == 0) {
        ((W30_RelVecAlloc4*)&g_exe_00c9d034)->Deallocate(m_data, (n & 0x3fffffffu) * 144);
    }
    m_data = 0;
    m_size = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x007c1330 ?Release_932c90@W30_Span_7c1330@exe_ae@@QAEXXZ size=63
// RELOC: 0x15 DIR32 _g_exe_00c9d034
// RELOC: 0x2a DIR32 _g_exe_00c9d034
struct W30_Span_7c1330 {
    void* m_data; int m_04; s32 m_size;
    void Release_932c90();
};
DECOMP_OFFSET_ASSERT(W30_Span_7c1330, m_04, 0x04);
DECOMP_OFFSET_ASSERT(W30_Span_7c1330, m_size, 0x08);
void W30_Span_7c1330::Release_932c90() {
    s32 n = m_size;
    m_04 = 0;
    if ((n & 0x80000000u) == 0) {
        ((W30_RelVecAlloc4*)&g_exe_00c9d034)->Deallocate(m_data, (n & 0x3fffffffu) * 144);
    }
    m_data = 0;
    m_size = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x007c5bc0 ?ConstructVt@W30_CtorVt_7c5bc0@exe_ae@@QAEPAX_N@Z size=50
// RELOC: 0xa DIR32 _g_exe_00bece58
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
struct W30_CtorVt_7c5bc0 { void* m_vt; u16 m_size; void* ConstructVt(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_CtorVt_7c5bc0, m_size, 0x04);
void* W30_CtorVt_7c5bc0::ConstructVt(bool freeBlock) {
    bool doFree = (freeBlock & 1) != 0;
    m_vt = &g_exe_00bece58;
    if (doFree) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007c5c00 ?ConstructVt@W30_CtorVt_7c5c00@exe_ae@@QAEPAX_N@Z size=50
// RELOC: 0xa DIR32 _g_exe_00bece58
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
struct W30_CtorVt_7c5c00 { void* m_vt; u16 m_size; void* ConstructVt(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_CtorVt_7c5c00, m_size, 0x04);
void* W30_CtorVt_7c5c00::ConstructVt(bool freeBlock) {
    bool doFree = (freeBlock & 1) != 0;
    m_vt = &g_exe_00bece58;
    if (doFree) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007c5c40 ?Go@W30_GlobalRel_7c5c40@exe_ae@@QAEXXZ size=21
// RELOC: 0x9 REL32 _W30_Callee_5bf2e0@4
// RELOC: 0x11 REL32 ?Method@W30_GlobalRel_7c5c40@exe_ae@@QAEXXZ
// RELOC: 0x9 REL32 _W30_Callee_5bf2e0
extern "C" void __stdcall W30_Callee_5bf2e0(void* alloc);
struct W30_GlobalRel_7c5c40 { void Method(); void Go(); };
void W30_GlobalRel_7c5c40::Go() {
    W30_Callee_5bf2e0((void*)0x00c9d034);
    Method();
}

// FUNCTION: SpinTires.exe 0x007c5cd0 ?Call@W30_WrapA_7c5cd0@exe_ae@@QAEXII@Z size=23
// RELOC: 0x10 REL32 ?Grow@W30_WrapA_7c5cd0@exe_ae@@QAEXPAXII@Z
// RELOC: 0xb DIR32 _g_exe_00c9d034
struct W30_WrapA_7c5cd0 { u8 m_pad[8]; u32 m_cap; void Grow(void* alloc, u32 a, u32 b); void Call(u32 a, u32 b); };
DECOMP_OFFSET_ASSERT(W30_WrapA_7c5cd0, m_cap, 0x08);
void W30_WrapA_7c5cd0::Call(u32 a, u32 b) { Grow(&g_exe_00c9d034, a, b); }

// FUNCTION: SpinTires.exe 0x007c5e20 ?Grow@W30_GrowVec_7c5e20@exe_ae@@QAEHPAXH@Z size=49
// RELOC: 0x22 REL32 _W30_Callee_5973d0
struct W30_GrowVec_7c5e20 { u8 m_pad[8]; u32 m_cap; int Grow(void* alloc, int desired); };
DECOMP_OFFSET_ASSERT(W30_GrowVec_7c5e20, m_cap, 0x08);
int W30_GrowVec_7c5e20::Grow(void* alloc, int desired) {
    int cap = (int)(m_cap & 0x3fffffffu);
    if (cap < desired) {
        int next = cap * 2;
        if (desired >= next) {
            next = desired;
        }
        return W30_Callee_5973d0(alloc, this, next, 16);
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x007c5f30 ?Push@W30_Push2_7c5f30@exe_ae@@QAEXPAXPBUW30_Elem8@2@@Z size=65
// RELOC: 0x19 REL32 _W30_Callee_597460
struct W30_Push2_7c5f30 { W30_Elem8* m_first; int m_count; u32 m_cap; void Push(void* alloc, const W30_Elem8* src); };
DECOMP_OFFSET_ASSERT(W30_Push2_7c5f30, m_count, 0x04);
DECOMP_OFFSET_ASSERT(W30_Push2_7c5f30, m_cap, 0x08);
void W30_Push2_7c5f30::Push(void* alloc, const W30_Elem8* src) {
    if (m_count == (int)(m_cap & 0x3fffffffu)) {
        W30_Callee_597460(alloc, this, 8);
    }
    W30_Elem8* p = m_first + m_count;
    if (p) { *p = *src; }
    ++m_count;
}

// FUNCTION: SpinTires.exe 0x007c5f80 ?ResizeWith@W30_ResizeVec_7c5f80@exe_ae@@QAEXPAXH@Z size=53
// RELOC: 0x26 REL32 _W30_Callee_5973d0
struct W30_ResizeVec_7c5f80 { u8 m_pad[4]; int m_size; u32 m_cap; void ResizeWith(void* alloc, int newSize); };
DECOMP_OFFSET_ASSERT(W30_ResizeVec_7c5f80, m_size, 0x04);
DECOMP_OFFSET_ASSERT(W30_ResizeVec_7c5f80, m_cap, 0x08);
void W30_ResizeVec_7c5f80::ResizeWith(void* alloc, int newSize) {
    int cap = (int)(m_cap & 0x3fffffffu);
    if (cap < newSize) {
        int next = cap * 2;
        if (newSize >= next) {
            next = newSize;
        }
        W30_Callee_5973d0(alloc, this, next, 16);
    }
    m_size = newSize;
}

// FUNCTION: SpinTires.exe 0x007c5fc0 ?Release@W30_RelVec_7c5fc0@exe_ae@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x27 DIR32 _g_exe_00c9d034
struct W30_RelVec_7c5fc0 {
    void* m_first; int m_count; u32 m_cap;
    void Release();
};
DECOMP_OFFSET_ASSERT(W30_RelVec_7c5fc0, m_count, 0x04);
DECOMP_OFFSET_ASSERT(W30_RelVec_7c5fc0, m_cap, 0x08);
void W30_RelVec_7c5fc0::Release() {
    m_count = 0;
    u32 cap = m_cap;
    if ((cap & 0x80000000u) == 0) {
        ((W30_RelVecAlloc4*)&g_exe_00c9d034)->Deallocate(m_first, (cap & 0x3fffffffu) * 16);
    }
    m_first = 0;
    m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x007c6040 ?Push@W30_PushCopy8_7c6040@exe_ae@@QAEXPBUW30_Elem8@2@@Z size=65
// RELOC: 0x19 REL32 _W30_Callee_597460
// RELOC: 0x14 DIR32 _g_exe_00c9d034
struct W30_PushCopy8_7c6040 { W30_Elem8* m_data; int m_size; u32 m_cap; void Push(const W30_Elem8* src); };
DECOMP_OFFSET_ASSERT(W30_PushCopy8_7c6040, m_size, 0x04);
DECOMP_OFFSET_ASSERT(W30_PushCopy8_7c6040, m_cap, 0x08);
void W30_PushCopy8_7c6040::Push(const W30_Elem8* src) {
    if (m_size == (m_cap & 0x3fffffffu)) {
        W30_Callee_597460(&g_exe_00c9d034, this, 8);
    }
    W30_Elem8* p = m_data + m_size;
    if (p) { *p = *src; }
    ++m_size;
}

// FUNCTION: SpinTires.exe 0x007c60b0 ?Resize@W30_ResizeVec_7c60b0@exe_ae@@QAEXH@Z size=53
// RELOC: 0x26 REL32 _W30_Callee_5973d0
struct W30_ResizeVec_7c60b0 { u8 m_pad[4]; int m_size; u32 m_cap; void Resize(int newSize); };
DECOMP_OFFSET_ASSERT(W30_ResizeVec_7c60b0, m_size, 0x04);
DECOMP_OFFSET_ASSERT(W30_ResizeVec_7c60b0, m_cap, 0x08);
void W30_ResizeVec_7c60b0::Resize(int newSize) {
    int cap = (int)(m_cap & 0x3fffffffu);
    if (cap < newSize) {
        int next = cap * 2;
        if (newSize >= next) {
            next = newSize;
        }
        W30_Callee_5973d0((void*)0x00c9d034, this, next, 16);
    }
    m_size = newSize;
}

// FUNCTION: SpinTires.exe 0x007c60f0 ?Release@W30_RelVec_7c60f0@exe_ae@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x27 DIR32 _g_exe_00c9d034
struct W30_RelVec_7c60f0 {
    void* m_first; int m_count; u32 m_cap;
    void Release();
};
DECOMP_OFFSET_ASSERT(W30_RelVec_7c60f0, m_count, 0x04);
DECOMP_OFFSET_ASSERT(W30_RelVec_7c60f0, m_cap, 0x08);
void W30_RelVec_7c60f0::Release() {
    m_count = 0;
    u32 cap = m_cap;
    if ((cap & 0x80000000u) == 0) {
        ((W30_RelVecAlloc4*)&g_exe_00c9d034)->Deallocate(m_first, (cap & 0x3fffffffu) * 16);
    }
    m_first = 0;
    m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x007c6130 ?Release@W30_RelVec_7c6130@exe_ae@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x2a DIR32 _g_exe_00c9d034
struct W30_RelVec_7c6130 {
    void* m_first; int m_count; u32 m_cap;
    void Release();
};
DECOMP_OFFSET_ASSERT(W30_RelVec_7c6130, m_count, 0x04);
DECOMP_OFFSET_ASSERT(W30_RelVec_7c6130, m_cap, 0x08);
void W30_RelVec_7c6130::Release() {
    m_count = 0;
    u32 cap = m_cap;
    if ((cap & 0x80000000u) == 0) {
        ((W30_RelVecAlloc4*)&g_exe_00c9d034)->Deallocate(m_first, (cap & 0x3fffffffu) * 8);
    }
    m_first = 0;
    m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x007c6320 ?Release@W30_RelVec_7c6320@exe_ae@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x2a DIR32 _g_exe_00c9d034
struct W30_RelVec_7c6320 {
    void* m_first; int m_count; u32 m_cap;
    void Release();
};
DECOMP_OFFSET_ASSERT(W30_RelVec_7c6320, m_count, 0x04);
DECOMP_OFFSET_ASSERT(W30_RelVec_7c6320, m_cap, 0x08);
void W30_RelVec_7c6320::Release() {
    m_count = 0;
    u32 cap = m_cap;
    if ((cap & 0x80000000u) == 0) {
        ((W30_RelVecAlloc4*)&g_exe_00c9d034)->Deallocate(m_first, (cap & 0x3fffffffu) * 8);
    }
    m_first = 0;
    m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x007c97c0 ?Reserve_7c97c0@W30_Grow12_7c97c0@exe_ae@@QAEPAHPAHH@Z size=49
// RELOC: 0x22 REL32 _W30_Callee_5973d0
struct W30_Grow12_7c97c0 { int* m_data; int m_size; u32 m_cap; int* Reserve_7c97c0(int* dst, int n); };
DECOMP_OFFSET_ASSERT(W30_Grow12_7c97c0, m_cap, 0x08);
int* W30_Grow12_7c97c0::Reserve_7c97c0(int* dst, int n) {
    u32 cap = m_cap & 0x3fffffff;
    if ((int)cap < n) {
        u32 newCap = cap + cap;
        if (n >= (int)newCap) { newCap = n; }
        return (int*)W30_Callee_5973d0(dst, this, newCap, 12);
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x007c9a80 ?F@W30_PushSlot_7c9a80@exe_ae@@QAEPAEPAUW30_BufAlloc@2@@Z size=50
// RELOC: 0x19 REL32 _W30_Callee_597460
struct W30_PushSlot_7c9a80 { u8* m_first; int m_count; u32 m_cap; u8* F(W30_BufAlloc* alloc); };
DECOMP_OFFSET_ASSERT(W30_PushSlot_7c9a80, m_count, 0x04);
DECOMP_OFFSET_ASSERT(W30_PushSlot_7c9a80, m_cap, 0x08);
u8* W30_PushSlot_7c9a80::F(W30_BufAlloc* alloc) {
    if (m_count == (int)(m_cap & 0x3fffffffu)) {
        W30_Callee_597460(alloc, this, 16);
    }
    u8* p = m_first + m_count * 16;
    ++m_count;
    return p;
}

// FUNCTION: SpinTires.exe 0x007c9ac0 ?push@W30_Vec12_7c9ac0@exe_ae@@QAEPAUW30_Elem12@2@ABU32@@Z size=51
// RELOC: 0x19 REL32 _W30_Callee_597460
struct W30_Vec12_7c9ac0 { W30_Elem12* m_data; int m_size; u32 m_cap; W30_Elem12* push(const W30_Elem12& value); };
DECOMP_OFFSET_ASSERT(W30_Vec12_7c9ac0, m_size, 0x04);
DECOMP_OFFSET_ASSERT(W30_Vec12_7c9ac0, m_cap, 0x08);
W30_Elem12* W30_Vec12_7c9ac0::push(const W30_Elem12& value) {
    if (m_size == (m_cap & 0x3fffffff)) {
        W30_Callee_597460(&value, this, 12);
    }
    W30_Elem12* result = &m_data[m_size];
    ++m_size;
    return result;
}

// FUNCTION: SpinTires.exe 0x007c9ba0 ?Call@W30_WrapA_7c9ba0@exe_ae@@QAEXII@Z size=23
// RELOC: 0x10 REL32 ?Grow@W30_WrapA_7c9ba0@exe_ae@@QAEXPAXII@Z
// RELOC: 0xb DIR32 _g_exe_00c9d034
struct W30_WrapA_7c9ba0 { u8 m_pad[8]; u32 m_cap; void Grow(void* alloc, u32 a, u32 b); void Call(u32 a, u32 b); };
DECOMP_OFFSET_ASSERT(W30_WrapA_7c9ba0, m_cap, 0x08);
void W30_WrapA_7c9ba0::Call(u32 a, u32 b) { Grow(&g_exe_00c9d034, a, b); }

// FUNCTION: SpinTires.exe 0x007c9bc0 ?F@W30_PushSlot_7c9bc0@exe_ae@@QAEPAEXZ size=48
// RELOC: 0x19 REL32 _W30_Callee_597460
// RELOC: 0x14 DIR32 _g_exe_00c9d034
struct W30_PushSlot_7c9bc0 { u8* m_first; int m_count; u32 m_cap; u8* F(); };
DECOMP_OFFSET_ASSERT(W30_PushSlot_7c9bc0, m_count, 0x04);
DECOMP_OFFSET_ASSERT(W30_PushSlot_7c9bc0, m_cap, 0x08);
u8* W30_PushSlot_7c9bc0::F() {
    if (m_count == (int)(m_cap & 0x3fffffffu)) {
        W30_Callee_597460(&g_exe_00c9d034, this, 16);
    }
    u8* p = m_first + m_count * 16;
    ++m_count;
    return p;
}

// FUNCTION: SpinTires.exe 0x007c9bf0 ?Push@W30_Vec12_7c9bf0@exe_ae@@QAEPAUW30_Elem12@2@XZ size=49
// RELOC: 0x19 REL32 _W30_Callee_597460
// RELOC: 0x14 DIR32 _g_exe_00c9d034
struct W30_Vec12_7c9bf0 { W30_Elem12* m_data; int m_size; u32 m_cap; W30_Elem12* Push(); };
DECOMP_OFFSET_ASSERT(W30_Vec12_7c9bf0, m_size, 0x04);
DECOMP_OFFSET_ASSERT(W30_Vec12_7c9bf0, m_cap, 0x08);
W30_Elem12* W30_Vec12_7c9bf0::Push() {
    if (m_size == (m_cap & 0x3fffffff)) {
        W30_Callee_597460(&g_exe_00c9d034, this, 12);
    }
    W30_Elem12* result = &m_data[m_size];
    ++m_size;
    return result;
}

// FUNCTION: SpinTires.exe 0x007ca410 ?guard_7ca410@exe_ae@@YAXPAUW30_Opaque_7ca410@1@H@Z size=19
// RELOC: 0xe REL32 ?invoke@W30_Opaque_7ca410@exe_ae@@QAEXH@Z
struct W30_Opaque_7ca410 { void invoke(int arg); };
void __cdecl guard_7ca410(W30_Opaque_7ca410* p, int arg) {
    if (p != 0) {
        p->invoke(arg);
    }
}

// FUNCTION: SpinTires.exe 0x007ca440 ?make_7ca440@exe_ae@@YAHXZ size=28
// RELOC: 0x11 REL32 ?ctor@W30_Ctor_7ca440@exe_ae@@QAEXUW30_ZeroArg@2@@Z
struct __declspec(align(16)) W30_Ctor_7ca440 { int m_first; unsigned __int64 m_p0; unsigned __int64 m_p1; unsigned __int64 m_p2; unsigned __int64 m_p3; unsigned __int64 m_p4; unsigned __int64 m_p5; unsigned __int64 m_p6; void ctor(W30_ZeroArg z); };
int make_7ca440() {
    W30_Ctor_7ca440 obj;
    W30_ZeroArg z = { 0 };
    obj.ctor(z);
    return (int)obj.m_first;
}

// FUNCTION: SpinTires.exe 0x007ca690 ?guard_7ca690@exe_ae@@YAXPAUW30_Opaque_7ca690@1@H@Z size=19
// RELOC: 0xe REL32 ?invoke@W30_Opaque_7ca690@exe_ae@@QAEXH@Z
struct W30_Opaque_7ca690 { void invoke(int arg); };
void __cdecl guard_7ca690(W30_Opaque_7ca690* p, int arg) {
    if (p != 0) {
        p->invoke(arg);
    }
}

// FUNCTION: SpinTires.exe 0x007ca6c0 ?make_7ca6c0@exe_ae@@YAHXZ size=28
// RELOC: 0x11 REL32 ?ctor@W30_Ctor_7ca6c0@exe_ae@@QAEXUW30_ZeroArg@2@@Z
struct __declspec(align(16)) W30_Ctor_7ca6c0 { int m_first; unsigned __int64 m_p0; unsigned __int64 m_p1; unsigned __int64 m_p2; unsigned __int64 m_p3; unsigned __int64 m_p4; unsigned __int64 m_p5; unsigned __int64 m_p6; unsigned __int64 m_p7; unsigned __int64 m_p8; unsigned __int64 m_p9; unsigned __int64 m_p10; void ctor(W30_ZeroArg z); };
int make_7ca6c0() {
    W30_Ctor_7ca6c0 obj;
    W30_ZeroArg z = { 0 };
    obj.ctor(z);
    return (int)obj.m_first;
}

// FUNCTION: SpinTires.exe 0x007ca6f0 ?guard_7ca6f0@exe_ae@@YAXPAUW30_Opaque_7ca6f0@1@H@Z size=19
// RELOC: 0xe REL32 ?invoke@W30_Opaque_7ca6f0@exe_ae@@QAEXH@Z
struct W30_Opaque_7ca6f0 { void invoke(int arg); };
void __cdecl guard_7ca6f0(W30_Opaque_7ca6f0* p, int arg) {
    if (p != 0) {
        p->invoke(arg);
    }
}

// FUNCTION: SpinTires.exe 0x007ca720 ?make_7ca720@exe_ae@@YAHXZ size=28
// RELOC: 0x11 REL32 ?ctor@W30_Ctor_7ca720@exe_ae@@QAEXUW30_ZeroArg@2@@Z
struct __declspec(align(16)) W30_Ctor_7ca720 { int m_first; unsigned __int64 m_p0; unsigned __int64 m_p1; unsigned __int64 m_p2; void ctor(W30_ZeroArg z); };
int make_7ca720() {
    W30_Ctor_7ca720 obj;
    W30_ZeroArg z = { 0 };
    obj.ctor(z);
    return (int)obj.m_first;
}

// FUNCTION: SpinTires.exe 0x007ca750 ?guard_7ca750@exe_ae@@YAXPAUW30_Opaque_7ca750@1@H@Z size=19
// RELOC: 0xe REL32 ?invoke@W30_Opaque_7ca750@exe_ae@@QAEXH@Z
struct W30_Opaque_7ca750 { void invoke(int arg); };
void __cdecl guard_7ca750(W30_Opaque_7ca750* p, int arg) {
    if (p != 0) {
        p->invoke(arg);
    }
}

// FUNCTION: SpinTires.exe 0x007ca780 ?make_7ca780@exe_ae@@YAHXZ size=28
// RELOC: 0x11 REL32 ?ctor@W30_Ctor_7ca780@exe_ae@@QAEXUW30_ZeroArg@2@@Z
struct __declspec(align(16)) W30_Ctor_7ca780 { int m_first; unsigned __int64 m_p0; unsigned __int64 m_p1; unsigned __int64 m_p2; unsigned __int64 m_p3; unsigned __int64 m_p4; unsigned __int64 m_p5; unsigned __int64 m_p6; unsigned __int64 m_p7; unsigned __int64 m_p8; unsigned __int64 m_p9; unsigned __int64 m_p10; void ctor(W30_ZeroArg z); };
int make_7ca780() {
    W30_Ctor_7ca780 obj;
    W30_ZeroArg z = { 0 };
    obj.ctor(z);
    return (int)obj.m_first;
}

// FUNCTION: SpinTires.exe 0x007ca7b0 ?guard_7ca7b0@exe_ae@@YAXPAUW30_Opaque_7ca7b0@1@H@Z size=19
// RELOC: 0xe REL32 ?invoke@W30_Opaque_7ca7b0@exe_ae@@QAEXH@Z
struct W30_Opaque_7ca7b0 { void invoke(int arg); };
void __cdecl guard_7ca7b0(W30_Opaque_7ca7b0* p, int arg) {
    if (p != 0) {
        p->invoke(arg);
    }
}

// FUNCTION: SpinTires.exe 0x007ca810 ?guard_7ca810@exe_ae@@YAXPAUW30_Opaque_7ca810@1@H@Z size=19
// RELOC: 0xe REL32 ?invoke@W30_Opaque_7ca810@exe_ae@@QAEXH@Z
struct W30_Opaque_7ca810 { void invoke(int arg); };
void __cdecl guard_7ca810(W30_Opaque_7ca810* p, int arg) {
    if (p != 0) {
        p->invoke(arg);
    }
}

// FUNCTION: SpinTires.exe 0x007ca840 ?make_7ca840@exe_ae@@YAHXZ size=28
// RELOC: 0x11 REL32 ?ctor@W30_Ctor_7ca840@exe_ae@@QAEXUW30_ZeroArg@2@@Z
struct __declspec(align(16)) W30_Ctor_7ca840 { int m_first; unsigned __int64 m_p0; unsigned __int64 m_p1; unsigned __int64 m_p2; unsigned __int64 m_p3; unsigned __int64 m_p4; unsigned __int64 m_p5; unsigned __int64 m_p6; void ctor(W30_ZeroArg z); };
int make_7ca840() {
    W30_Ctor_7ca840 obj;
    W30_ZeroArg z = { 0 };
    obj.ctor(z);
    return (int)obj.m_first;
}

// FUNCTION: SpinTires.exe 0x007ca870 ?guard_7ca870@exe_ae@@YAXPAUW30_Opaque_7ca870@1@H@Z size=19
// RELOC: 0xe REL32 ?invoke@W30_Opaque_7ca870@exe_ae@@QAEXH@Z
struct W30_Opaque_7ca870 { void invoke(int arg); };
void __cdecl guard_7ca870(W30_Opaque_7ca870* p, int arg) {
    if (p != 0) {
        p->invoke(arg);
    }
}

// FUNCTION: SpinTires.exe 0x007ca890 ?make_7ca890@exe_ae@@YAHXZ size=28
// RELOC: 0x11 REL32 ?ctor@W30_Ctor_7ca890@exe_ae@@QAEXUW30_ZeroArg@2@@Z
struct __declspec(align(16)) W30_Ctor_7ca890 { int m_first; unsigned __int64 m_p0; unsigned __int64 m_p1; unsigned __int64 m_p2; unsigned __int64 m_p3; unsigned __int64 m_p4; unsigned __int64 m_p5; unsigned __int64 m_p6; void ctor(W30_ZeroArg z); };
int make_7ca890() {
    W30_Ctor_7ca890 obj;
    W30_ZeroArg z = { 0 };
    obj.ctor(z);
    return (int)obj.m_first;
}

// FUNCTION: SpinTires.exe 0x007ca950 ?call_7ca950@exe_ae@@YAXPAUW30_TailObj_7ca950@1@@Z size=9
// RELOC: 0x5 REL32 ?g_@W30_TailObj_7ca950@exe_ae@@QAEXXZ
struct W30_TailObj_7ca950 { void g_(); };
void call_7ca950(W30_TailObj_7ca950* p) { p->g_(); }

// FUNCTION: SpinTires.exe 0x007ca960 ?call_7ca960@exe_ae@@YAXPAUW30_TailObj_7ca960@1@@Z size=9
// RELOC: 0x5 REL32 ?g_@W30_TailObj_7ca960@exe_ae@@QAEXXZ
struct W30_TailObj_7ca960 { void g_(); };
void call_7ca960(W30_TailObj_7ca960* p) { p->g_(); }

// FUNCTION: SpinTires.exe 0x007caa20 ?guard_7caa20@exe_ae@@YAXPAUW30_Opaque_7caa20@1@H@Z size=19
// RELOC: 0xe REL32 ?invoke@W30_Opaque_7caa20@exe_ae@@QAEXH@Z
struct W30_Opaque_7caa20 { void invoke(int arg); };
void __cdecl guard_7caa20(W30_Opaque_7caa20* p, int arg) {
    if (p != 0) {
        p->invoke(arg);
    }
}

// FUNCTION: SpinTires.exe 0x007caa40 ?make_7caa40@exe_ae@@YAHXZ size=28
// RELOC: 0x11 REL32 ?ctor@W30_Ctor_7caa40@exe_ae@@QAEXUW30_ZeroArg@2@@Z
struct __declspec(align(16)) W30_Ctor_7caa40 { int m_first; unsigned __int64 m_p0; unsigned __int64 m_p1; unsigned __int64 m_p2; unsigned __int64 m_p3; unsigned __int64 m_p4; unsigned __int64 m_p5; unsigned __int64 m_p6; void ctor(W30_ZeroArg z); };
int make_7caa40() {
    W30_Ctor_7caa40 obj;
    W30_ZeroArg z = { 0 };
    obj.ctor(z);
    return (int)obj.m_first;
}

// FUNCTION: SpinTires.exe 0x007cad60 ?Clear@W30_PtrHolder_7cad60@exe_ae@@QAEXXZ size=22
// RELOC: 0xa REL32 _W30_Callee_5953e0
struct W30_PtrHolder_7cad60 { void* m_p; void Clear(); };
void W30_PtrHolder_7cad60::Clear() {
    void* p = m_p;
    if (p) { W30_Callee_5953e0(p); }
    m_p = 0;
}

// FUNCTION: SpinTires.exe 0x007cada0 ?Clear@W30_PtrHolder_7cada0@exe_ae@@QAEXXZ size=22
// RELOC: 0xa REL32 _W30_Callee_5953e0
struct W30_PtrHolder_7cada0 { void* m_p; void Clear(); };
void W30_PtrHolder_7cada0::Clear() {
    void* p = m_p;
    if (p) { W30_Callee_5953e0(p); }
    m_p = 0;
}

// FUNCTION: SpinTires.exe 0x007cb0c0 ?Clear@W30_PtrHolder_7cb0c0@exe_ae@@QAEXXZ size=22
// RELOC: 0xa REL32 _W30_Callee_5953e0
struct W30_PtrHolder_7cb0c0 { void* m_p; void Clear(); };
void W30_PtrHolder_7cb0c0::Clear() {
    void* p = m_p;
    if (p) { W30_Callee_5953e0(p); }
    m_p = 0;
}

// FUNCTION: SpinTires.exe 0x007cb0e0 ?Clear@W30_PtrHolder_7cb0e0@exe_ae@@QAEXXZ size=22
// RELOC: 0xa REL32 _W30_Callee_5953e0
struct W30_PtrHolder_7cb0e0 { void* m_p; void Clear(); };
void W30_PtrHolder_7cb0e0::Clear() {
    void* p = m_p;
    if (p) { W30_Callee_5953e0(p); }
    m_p = 0;
}

// FUNCTION: SpinTires.exe 0x007cb130 ?Construct@W30_FlagCtor_7cb130@exe_ae@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_769080@4
// RELOC: 0x10 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
extern "C" void __fastcall FUN_769080(void* self);
struct W30_FlagCtor_7cb130 { u8 m_pad00[4]; u16 m_size; void* Construct(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_FlagCtor_7cb130, m_size, 0x04);
void* W30_FlagCtor_7cb130::Construct(bool freeBlock) {
    FUN_769080(this);
    if (freeBlock & 1) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007cb1a0 ?Construct@W30_FlagCtor_7cb1a0@exe_ae@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_769080@4
// RELOC: 0x10 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
extern "C" void __fastcall FUN_769080(void* self);
struct W30_FlagCtor_7cb1a0 { u8 m_pad00[4]; u16 m_size; void* Construct(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_FlagCtor_7cb1a0, m_size, 0x04);
void* W30_FlagCtor_7cb1a0::Construct(bool freeBlock) {
    FUN_769080(this);
    if (freeBlock & 1) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007cb210 ?Construct@W30_FlagCtor_7cb210@exe_ae@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_767290@4
// RELOC: 0x10 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
extern "C" void __fastcall FUN_767290(void* self);
struct W30_FlagCtor_7cb210 { u8 m_pad00[4]; u16 m_size; void* Construct(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_FlagCtor_7cb210, m_size, 0x04);
void* W30_FlagCtor_7cb210::Construct(bool freeBlock) {
    FUN_767290(this);
    if (freeBlock & 1) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007cb280 ?Construct@W30_FlagCtor_7cb280@exe_ae@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_767290@4
// RELOC: 0x10 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
extern "C" void __fastcall FUN_767290(void* self);
struct W30_FlagCtor_7cb280 { u8 m_pad00[4]; u16 m_size; void* Construct(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_FlagCtor_7cb280, m_size, 0x04);
void* W30_FlagCtor_7cb280::Construct(bool freeBlock) {
    FUN_767290(this);
    if (freeBlock & 1) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007cb2f0 ?ConstructVt@W30_CtorVt_7cb2f0@exe_ae@@QAEPAX_N@Z size=50
// RELOC: 0xa DIR32 _g_exe_00bece58
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
struct W30_CtorVt_7cb2f0 { void* m_vt; u16 m_size; void* ConstructVt(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_CtorVt_7cb2f0, m_size, 0x04);
void* W30_CtorVt_7cb2f0::ConstructVt(bool freeBlock) {
    bool doFree = (freeBlock & 1) != 0;
    m_vt = &g_exe_00bece58;
    if (doFree) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007cb360 ?ConstructVt@W30_CtorVt_7cb360@exe_ae@@QAEPAX_N@Z size=50
// RELOC: 0xa DIR32 _g_exe_00bece58
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
struct W30_CtorVt_7cb360 { void* m_vt; u16 m_size; void* ConstructVt(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_CtorVt_7cb360, m_size, 0x04);
void* W30_CtorVt_7cb360::ConstructVt(bool freeBlock) {
    bool doFree = (freeBlock & 1) != 0;
    m_vt = &g_exe_00bece58;
    if (doFree) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007cb3d0 ?ConstructVt@W30_CtorVt_7cb3d0@exe_ae@@QAEPAX_N@Z size=50
// RELOC: 0xa DIR32 _g_exe_00bece58
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
struct W30_CtorVt_7cb3d0 { void* m_vt; u16 m_size; void* ConstructVt(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_CtorVt_7cb3d0, m_size, 0x04);
void* W30_CtorVt_7cb3d0::ConstructVt(bool freeBlock) {
    bool doFree = (freeBlock & 1) != 0;
    m_vt = &g_exe_00bece58;
    if (doFree) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007cb480 ?Method@W30_Adj_7cb480@exe_ae@@W7AEXXZ size=8
// RELOC: 0x4 REL32 @W30_Callee_7cb500@4
extern "C" void __fastcall W30_Callee_7cb500(void* self);
struct W30_Adj_7cb480 : W30_AdjBaseA<8>, W30_AdjBaseB<8> {
    void Method();
};
void W30_Adj_7cb480::Method() { W30_Callee_7cb500(this); }
W30_Adj_7cb480 g_W30_Adj_7cb480;

// FUNCTION: SpinTires.exe 0x007cb490 ?Method@W30_Adj_7cb490@exe_ae@@WM@AEXXZ size=8
// RELOC: 0x4 REL32 @FUN_7cb500@4
extern "C" void __fastcall FUN_7cb500(void* self);
struct W30_Adj_7cb490 : W30_AdjBaseA<12>, W30_AdjBaseB<12> {
    void Method();
};
void W30_Adj_7cb490::Method() { FUN_7cb500(this); }
W30_Adj_7cb490 g_W30_Adj_7cb490;

// FUNCTION: SpinTires.exe 0x007cb4a0 ?Method@W30_Adj_7cb4a0@exe_ae@@WBA@AEXXZ size=8
// RELOC: 0x4 REL32 @FUN_7cb500@4
extern "C" void __fastcall FUN_7cb500(void* self);
struct W30_Adj_7cb4a0 : W30_AdjBaseA<16>, W30_AdjBaseB<16> {
    void Method();
};
void W30_Adj_7cb4a0::Method() { FUN_7cb500(this); }
W30_Adj_7cb4a0 g_W30_Adj_7cb4a0;

// FUNCTION: SpinTires.exe 0x007cb4b0 ?Method@W30_Adj_7cb4b0@exe_ae@@WDA@AEXXZ size=8
// RELOC: 0x4 REL32 @FUN_7cb500@4
extern "C" void __fastcall FUN_7cb500(void* self);
struct W30_Adj_7cb4b0 : W30_AdjBaseA<48>, W30_AdjBaseB<48> {
    void Method();
};
void W30_Adj_7cb4b0::Method() { FUN_7cb500(this); }
W30_Adj_7cb4b0 g_W30_Adj_7cb4b0;

// FUNCTION: SpinTires.exe 0x007cb4c0 ?Method@W30_Adj_7cb4c0@exe_ae@@WBE@AEXXZ size=8
// RELOC: 0x4 REL32 @FUN_7cb500@4
extern "C" void __fastcall FUN_7cb500(void* self);
struct W30_Adj_7cb4c0 : W30_AdjBaseA<20>, W30_AdjBaseB<20> {
    void Method();
};
void W30_Adj_7cb4c0::Method() { FUN_7cb500(this); }
W30_Adj_7cb4c0 g_W30_Adj_7cb4c0;

// FUNCTION: SpinTires.exe 0x007cb500 ?Construct@W30_FlagCtor_7cb500@exe_ae@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_7d5ca0@4
// RELOC: 0x10 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
extern "C" void __fastcall FUN_7d5ca0(void* self);
struct W30_FlagCtor_7cb500 { u8 m_pad00[4]; u16 m_size; void* Construct(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_FlagCtor_7cb500, m_size, 0x04);
void* W30_FlagCtor_7cb500::Construct(bool freeBlock) {
    FUN_7d5ca0(this);
    if (freeBlock & 1) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007cb5c0 ?Method@W30_Adj_7cb5c0@exe_ae@@W7AEXXZ size=8
// RELOC: 0x4 REL32 @W30_Callee_7cb630@4
extern "C" void __fastcall W30_Callee_7cb630(void* self);
struct W30_Adj_7cb5c0 : W30_AdjBaseA<8>, W30_AdjBaseB<8> {
    void Method();
};
void W30_Adj_7cb5c0::Method() { W30_Callee_7cb630(this); }
W30_Adj_7cb5c0 g_W30_Adj_7cb5c0;

// FUNCTION: SpinTires.exe 0x007cb5d0 ?Method@W30_Adj_7cb5d0@exe_ae@@WM@AEXXZ size=8
// RELOC: 0x4 REL32 @FUN_7cb630@4
extern "C" void __fastcall FUN_7cb630(void* self);
struct W30_Adj_7cb5d0 : W30_AdjBaseA<12>, W30_AdjBaseB<12> {
    void Method();
};
void W30_Adj_7cb5d0::Method() { FUN_7cb630(this); }
W30_Adj_7cb5d0 g_W30_Adj_7cb5d0;

// FUNCTION: SpinTires.exe 0x007cb5e0 ?Method@W30_Adj_7cb5e0@exe_ae@@WBA@AEXXZ size=8
// RELOC: 0x4 REL32 @FUN_7cb630@4
extern "C" void __fastcall FUN_7cb630(void* self);
struct W30_Adj_7cb5e0 : W30_AdjBaseA<16>, W30_AdjBaseB<16> {
    void Method();
};
void W30_Adj_7cb5e0::Method() { FUN_7cb630(this); }
W30_Adj_7cb5e0 g_W30_Adj_7cb5e0;

// FUNCTION: SpinTires.exe 0x007cb600 _FUN_7cb600 size=35
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_7cb600(void* p) { W30_NotifyTls28(p); }

// FUNCTION: SpinTires.exe 0x007cb730 ?ConstructVt@W30_CtorVt_7cb730@exe_ae@@QAEPAX_N@Z size=50
// RELOC: 0xa DIR32 _g_exe_00bece58
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
struct W30_CtorVt_7cb730 { void* m_vt; u16 m_size; void* ConstructVt(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_CtorVt_7cb730, m_size, 0x04);
void* W30_CtorVt_7cb730::ConstructVt(bool freeBlock) {
    bool doFree = (freeBlock & 1) != 0;
    m_vt = &g_exe_00bece58;
    if (doFree) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007cbae0 @FUN_7cbae0@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_7cbae0(W30_GlobVec28* self) { W30_ReleaseGlob4(self); }

// FUNCTION: SpinTires.exe 0x007cbd60 ?Release@W30_PtrHolderFlag_7cbd60@exe_ae@@QAEPAX_N@Z size=58
// RELOC: 0xa REL32 @W30_Callee_5953e0@4
// RELOC: 0xa REL32 _W30_Callee_5953e0
extern "C" void __fastcall W30_Callee_5953e0(void* p);
struct W30_PtrHolderFlag_7cbd60 { void* m_p; void* Release(bool freeBlock); };
void* W30_PtrHolderFlag_7cbd60::Release(bool freeBlock) {
    void* p = m_p;
    if (p) { W30_Callee_5953e0(p); }
    m_p = 0;
    if (freeBlock & 1) {
        W30_TlsContext28* tb = (W30_TlsContext28*)TlsGetValue(g_TlsIdx_00CBA834);
        W30_TlsObj28* obj = tb->m_obj;
        (obj->*obj->m_vt->m_notify)(this, 4);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007cbda0 ?Release@W30_PtrHolderFlag_7cbda0@exe_ae@@QAEPAX_N@Z size=58
// RELOC: 0xa REL32 @W30_Callee_5953e0@4
// RELOC: 0xa REL32 _W30_Callee_5953e0
extern "C" void __fastcall W30_Callee_5953e0(void* p);
struct W30_PtrHolderFlag_7cbda0 { void* m_p; void* Release(bool freeBlock); };
void* W30_PtrHolderFlag_7cbda0::Release(bool freeBlock) {
    void* p = m_p;
    if (p) { W30_Callee_5953e0(p); }
    m_p = 0;
    if (freeBlock & 1) {
        W30_TlsContext28* tb = (W30_TlsContext28*)TlsGetValue(g_TlsIdx_00CBA834);
        W30_TlsObj28* obj = tb->m_obj;
        (obj->*obj->m_vt->m_notify)(this, 4);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007cbde0 @FUN_7cbde0@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_7cbde0(W30_GlobVec28* self) { W30_ReleaseGlob4(self); }

// FUNCTION: SpinTires.exe 0x007cbe20 @FUN_7cbe20@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_7cbe20(W30_GlobVec28* self) { W30_ReleaseGlob4(self); }

// FUNCTION: SpinTires.exe 0x007cbe60 ?Release@W30_BufRel_7cbe60@exe_ae@@QAEXXZ size=64
// RELOC: 0x15 DIR32 _g_exe_00c9d034
// RELOC: 0x2b DIR32 _g_exe_00c9d034
struct W30_BufRel_7cbe60 { void* m_ptr; int m_unused; u32 m_size; void Release(); };
DECOMP_OFFSET_ASSERT(W30_BufRel_7cbe60, m_size, 0x08);
void W30_BufRel_7cbe60::Release() {
    m_unused = 0;
    if ((m_size & 0x80000000u) == 0) {
        ((W30_BufAlloc*)&g_exe_00c9d034)->Free(m_ptr, (m_size & 0x3fffffff) * 12);
    }
    m_ptr = 0;
    m_size = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x007cbea0 ?Release@W30_RelVec_7cbea0@exe_ae@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x2a DIR32 _g_exe_00c9d034
struct W30_RelVec_7cbea0 {
    void* m_first; int m_count; u32 m_cap;
    void Release();
};
DECOMP_OFFSET_ASSERT(W30_RelVec_7cbea0, m_count, 0x04);
DECOMP_OFFSET_ASSERT(W30_RelVec_7cbea0, m_cap, 0x08);
void W30_RelVec_7cbea0::Release() {
    m_count = 0;
    u32 cap = m_cap;
    if ((cap & 0x80000000u) == 0) {
        ((W30_RelVecAlloc4*)&g_exe_00c9d034)->Deallocate(m_first, (cap & 0x3fffffffu) * 8);
    }
    m_first = 0;
    m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x007cbee0 @FUN_7cbee0@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_7cbee0(W30_GlobVec28* self) { W30_ReleaseGlob4(self); }

// FUNCTION: SpinTires.exe 0x007cbf20 @FUN_7cbf20@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_7cbf20(W30_GlobVec28* self) { W30_ReleaseGlob4(self); }

// FUNCTION: SpinTires.exe 0x007cbf60 @FUN_7cbf60@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_7cbf60(W30_GlobVec28* self) { W30_ReleaseGlob4(self); }

// FUNCTION: SpinTires.exe 0x007cbfa0 ?Release@W30_RelVec_7cbfa0@exe_ae@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x27 DIR32 _g_exe_00c9d034
struct W30_RelVec_7cbfa0 {
    void* m_first; int m_count; u32 m_cap;
    void Release();
};
DECOMP_OFFSET_ASSERT(W30_RelVec_7cbfa0, m_count, 0x04);
DECOMP_OFFSET_ASSERT(W30_RelVec_7cbfa0, m_cap, 0x08);
void W30_RelVec_7cbfa0::Release() {
    m_count = 0;
    u32 cap = m_cap;
    if ((cap & 0x80000000u) == 0) {
        ((W30_RelVecAlloc4*)&g_exe_00c9d034)->Deallocate(m_first, (cap & 0x3fffffffu) * 32);
    }
    m_first = 0;
    m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x007cbfe0 @FUN_7cbfe0@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_7cbfe0(W30_GlobVec28* self) { W30_ReleaseGlob4(self); }

// FUNCTION: SpinTires.exe 0x007cc020 ?Rel_730@W30_PushObj_7cc020@exe_ae@@QAEXXZ size=63
// RELOC: 0x15 DIR32 _g_exe_00c9d034
// RELOC: 0x2a DIR32 _g_exe_00c9d034
struct W30_PushObj_7cc020 { void* m_data; int m_count; u32 m8; void Rel_730(); };
DECOMP_OFFSET_ASSERT(W30_PushObj_7cc020, m8, 0x08);
void W30_PushObj_7cc020::Rel_730() {
    m_count = 0;
    if (!(m8 & 0x80000000u)) {
        ((W30_RelVecAlloc4*)&g_exe_00c9d034)->Deallocate(m_data, (m8 & 0x3fffffff) * 80);
    }
    m_data = 0;
    m8 = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x007cc060 ?W30_ClearPtrArray_7cc060@exe_ae@@YAXPAPAXH@Z size=44
// RELOC: 0x18 REL32 @W30_Callee_5953e0@4
// RELOC: 0x18 REL32 _W30_Callee_5953e0
void __cdecl W30_ClearPtrArray_7cc060(void** data, int size) {
    for (int i = size - 1; i >= 0; --i) {
        void* p = data[i];
        if (p) { W30_Callee_5953e0(p); }
        data[i] = 0;
    }
}

// FUNCTION: SpinTires.exe 0x007cc090 ?W30_ClearPtrArray_7cc090@exe_ae@@YAXPAPAXH@Z size=44
// RELOC: 0x18 REL32 @W30_Callee_5953e0@4
// RELOC: 0x18 REL32 _W30_Callee_5953e0
void __cdecl W30_ClearPtrArray_7cc090(void** data, int size) {
    for (int i = size - 1; i >= 0; --i) {
        void* p = data[i];
        if (p) { W30_Callee_5953e0(p); }
        data[i] = 0;
    }
}

// FUNCTION: SpinTires.exe 0x007cc100 ?Construct@W30_FlagCtor_7cc100@exe_ae@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_7d68f0@4
// RELOC: 0x10 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
extern "C" void __fastcall FUN_7d68f0(void* self);
struct W30_FlagCtor_7cc100 { u8 m_pad00[4]; u16 m_size; void* Construct(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_FlagCtor_7cc100, m_size, 0x04);
void* W30_FlagCtor_7cc100::Construct(bool freeBlock) {
    FUN_7d68f0(this);
    if (freeBlock & 1) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007cc140 @FUN_7cc140@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_7cc140(W30_GlobVec28* self) { W30_ReleaseGlob4(self); }

// FUNCTION: SpinTires.exe 0x007cc180 ?Release@W30_BufRel_7cc180@exe_ae@@QAEXXZ size=64
// RELOC: 0x15 DIR32 _g_exe_00c9d034
// RELOC: 0x2b DIR32 _g_exe_00c9d034
struct W30_BufRel_7cc180 { void* m_ptr; int m_unused; u32 m_size; void Release(); };
DECOMP_OFFSET_ASSERT(W30_BufRel_7cc180, m_size, 0x08);
void W30_BufRel_7cc180::Release() {
    m_unused = 0;
    if ((m_size & 0x80000000u) == 0) {
        ((W30_BufAlloc*)&g_exe_00c9d034)->Free(m_ptr, (m_size & 0x3fffffff) * 12);
    }
    m_ptr = 0;
    m_size = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x007cc1c0 ?Release@W30_RelVec_7cc1c0@exe_ae@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x2a DIR32 _g_exe_00c9d034
struct W30_RelVec_7cc1c0 {
    void* m_first; int m_count; u32 m_cap;
    void Release();
};
DECOMP_OFFSET_ASSERT(W30_RelVec_7cc1c0, m_count, 0x04);
DECOMP_OFFSET_ASSERT(W30_RelVec_7cc1c0, m_cap, 0x08);
void W30_RelVec_7cc1c0::Release() {
    m_count = 0;
    u32 cap = m_cap;
    if ((cap & 0x80000000u) == 0) {
        ((W30_RelVecAlloc4*)&g_exe_00c9d034)->Deallocate(m_first, (cap & 0x3fffffffu) * 8);
    }
    m_first = 0;
    m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x007cc200 @FUN_7cc200@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_7cc200(W30_GlobVec28* self) { W30_ReleaseGlob4(self); }

// FUNCTION: SpinTires.exe 0x007cc240 @FUN_7cc240@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_7cc240(W30_GlobVec28* self) { W30_ReleaseGlob4(self); }

// FUNCTION: SpinTires.exe 0x007cc280 @FUN_7cc280@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_7cc280(W30_GlobVec28* self) { W30_ReleaseGlob4(self); }

// FUNCTION: SpinTires.exe 0x007cc2c0 ?Release@W30_RelVec_7cc2c0@exe_ae@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x27 DIR32 _g_exe_00c9d034
struct W30_RelVec_7cc2c0 {
    void* m_first; int m_count; u32 m_cap;
    void Release();
};
DECOMP_OFFSET_ASSERT(W30_RelVec_7cc2c0, m_count, 0x04);
DECOMP_OFFSET_ASSERT(W30_RelVec_7cc2c0, m_cap, 0x08);
void W30_RelVec_7cc2c0::Release() {
    m_count = 0;
    u32 cap = m_cap;
    if ((cap & 0x80000000u) == 0) {
        ((W30_RelVecAlloc4*)&g_exe_00c9d034)->Deallocate(m_first, (cap & 0x3fffffffu) * 32);
    }
    m_first = 0;
    m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x007cc300 @FUN_7cc300@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_7cc300(W30_GlobVec28* self) { W30_ReleaseGlob4(self); }

// FUNCTION: SpinTires.exe 0x007cc340 ?Rel_730@W30_PushObj_7cc340@exe_ae@@QAEXXZ size=63
// RELOC: 0x15 DIR32 _g_exe_00c9d034
// RELOC: 0x2a DIR32 _g_exe_00c9d034
struct W30_PushObj_7cc340 { void* m_data; int m_count; u32 m8; void Rel_730(); };
DECOMP_OFFSET_ASSERT(W30_PushObj_7cc340, m8, 0x08);
void W30_PushObj_7cc340::Rel_730() {
    m_count = 0;
    if (!(m8 & 0x80000000u)) {
        ((W30_RelVecAlloc4*)&g_exe_00c9d034)->Deallocate(m_data, (m8 & 0x3fffffff) * 80);
    }
    m_data = 0;
    m8 = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x007cc380 ?Clear@W30_PtrVec_7cc380@exe_ae@@QAEXXZ size=52
// RELOC: 0x18 REL32 _W30_Callee_5953e0
struct W30_PtrVec_7cc380 { void** m_data; int m_size; u32 m_cap; void Clear(); };
DECOMP_OFFSET_ASSERT(W30_PtrVec_7cc380, m_size, 0x04);
void W30_PtrVec_7cc380::Clear() {
    void** data = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        void* p = data[i];
        if (p) {
            W30_Callee_5953e0(p);
        }
        data[i] = 0;
    }
    m_size = 0;
}

// FUNCTION: SpinTires.exe 0x007cc3c0 ?Clear@W30_PtrVec_7cc3c0@exe_ae@@QAEXXZ size=52
// RELOC: 0x18 REL32 _W30_Callee_5953e0
struct W30_PtrVec_7cc3c0 { void** m_data; int m_size; u32 m_cap; void Clear(); };
DECOMP_OFFSET_ASSERT(W30_PtrVec_7cc3c0, m_size, 0x04);
void W30_PtrVec_7cc3c0::Clear() {
    void** data = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        void* p = data[i];
        if (p) {
            W30_Callee_5953e0(p);
        }
        data[i] = 0;
    }
    m_size = 0;
}

// FUNCTION: SpinTires.exe 0x007cc500 ?Construct@W30_FlagCtor_7cc500@exe_ae@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_7d8a60@4
// RELOC: 0x10 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
extern "C" void __fastcall FUN_7d8a60(void* self);
struct W30_FlagCtor_7cc500 { u8 m_pad00[4]; u16 m_size; void* Construct(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_FlagCtor_7cc500, m_size, 0x04);
void* W30_FlagCtor_7cc500::Construct(bool freeBlock) {
    FUN_7d8a60(this);
    if (freeBlock & 1) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007cc5a0 ?Method@W30_Adj_7cc5a0@exe_ae@@W7AEXXZ size=8
// RELOC: 0x4 REL32 @W30_Callee_7cc620@4
extern "C" void __fastcall W30_Callee_7cc620(void* self);
struct W30_Adj_7cc5a0 : W30_AdjBaseA<8>, W30_AdjBaseB<8> {
    void Method();
};
void W30_Adj_7cc5a0::Method() { W30_Callee_7cc620(this); }
W30_Adj_7cc5a0 g_W30_Adj_7cc5a0;

// FUNCTION: SpinTires.exe 0x007cc5b0 ?Method@W30_Adj_7cc5b0@exe_ae@@WM@AEXXZ size=8
// RELOC: 0x4 REL32 @FUN_7cc620@4
extern "C" void __fastcall FUN_7cc620(void* self);
struct W30_Adj_7cc5b0 : W30_AdjBaseA<12>, W30_AdjBaseB<12> {
    void Method();
};
void W30_Adj_7cc5b0::Method() { FUN_7cc620(this); }
W30_Adj_7cc5b0 g_W30_Adj_7cc5b0;

// FUNCTION: SpinTires.exe 0x007cc5c0 ?Method@W30_Adj_7cc5c0@exe_ae@@WBA@AEXXZ size=8
// RELOC: 0x4 REL32 @FUN_7cc620@4
extern "C" void __fastcall FUN_7cc620(void* self);
struct W30_Adj_7cc5c0 : W30_AdjBaseA<16>, W30_AdjBaseB<16> {
    void Method();
};
void W30_Adj_7cc5c0::Method() { FUN_7cc620(this); }
W30_Adj_7cc5c0 g_W30_Adj_7cc5c0;

// FUNCTION: SpinTires.exe 0x007cc5d0 ?Method@W30_Adj_7cc5d0@exe_ae@@WDA@AEXXZ size=8
// RELOC: 0x4 REL32 @FUN_7cc620@4
extern "C" void __fastcall FUN_7cc620(void* self);
struct W30_Adj_7cc5d0 : W30_AdjBaseA<48>, W30_AdjBaseB<48> {
    void Method();
};
void W30_Adj_7cc5d0::Method() { FUN_7cc620(this); }
W30_Adj_7cc5d0 g_W30_Adj_7cc5d0;

// FUNCTION: SpinTires.exe 0x007cc5e0 ?Method@W30_Adj_7cc5e0@exe_ae@@WBE@AEXXZ size=8
// RELOC: 0x4 REL32 @FUN_7cc620@4
extern "C" void __fastcall FUN_7cc620(void* self);
struct W30_Adj_7cc5e0 : W30_AdjBaseA<20>, W30_AdjBaseB<20> {
    void Method();
};
void W30_Adj_7cc5e0::Method() { FUN_7cc620(this); }
W30_Adj_7cc5e0 g_W30_Adj_7cc5e0;

// FUNCTION: SpinTires.exe 0x007cc620 ?Construct@W30_FlagCtor_7cc620@exe_ae@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_7d9270@4
// RELOC: 0x10 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
extern "C" void __fastcall FUN_7d9270(void* self);
struct W30_FlagCtor_7cc620 { u8 m_pad00[4]; u16 m_size; void* Construct(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_FlagCtor_7cc620, m_size, 0x04);
void* W30_FlagCtor_7cc620::Construct(bool freeBlock) {
    FUN_7d9270(this);
    if (freeBlock & 1) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007cc6d0 ?Construct@W30_FlagCtor_7cc6d0@exe_ae@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_7d9610@4
// RELOC: 0x10 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
extern "C" void __fastcall FUN_7d9610(void* self);
struct W30_FlagCtor_7cc6d0 { u8 m_pad00[4]; u16 m_size; void* Construct(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_FlagCtor_7cc6d0, m_size, 0x04);
void* W30_FlagCtor_7cc6d0::Construct(bool freeBlock) {
    FUN_7d9610(this);
    if (freeBlock & 1) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007cc780 ?Construct@W30_FlagCtor_7cc780@exe_ae@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_7d2b60@4
// RELOC: 0x10 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
extern "C" void __fastcall FUN_7d2b60(void* self);
struct W30_FlagCtor_7cc780 { u8 m_pad00[4]; u16 m_size; void* Construct(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_FlagCtor_7cc780, m_size, 0x04);
void* W30_FlagCtor_7cc780::Construct(bool freeBlock) {
    FUN_7d2b60(this);
    if (freeBlock & 1) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007cc8d0 ?Construct@W30_FlagCtor_7cc8d0@exe_ae@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_7d9920@4
// RELOC: 0x10 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
extern "C" void __fastcall FUN_7d9920(void* self);
struct W30_FlagCtor_7cc8d0 { u8 m_pad00[4]; u16 m_size; void* Construct(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_FlagCtor_7cc8d0, m_size, 0x04);
void* W30_FlagCtor_7cc8d0::Construct(bool freeBlock) {
    FUN_7d9920(this);
    if (freeBlock & 1) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007cc910 ?ClearAndRelease@W30_RefVec_7cc910@exe_ae@@QAEXPAUW30_RelVecAlloc4@2@@Z size=99
// RELOC: 0x18 REL32 @W30_Callee_5953e0@4
// RELOC: 0x18 REL32 _W30_Callee_5953e0
extern "C" void __fastcall W30_Callee_5953e0(void* p);
struct W30_RefVec_7cc910 { void** m_first; int m_count; u32 m_cap; void ClearAndRelease(W30_RelVecAlloc4* alloc); };
DECOMP_OFFSET_ASSERT(W30_RefVec_7cc910, m_count, 0x04);
DECOMP_OFFSET_ASSERT(W30_RefVec_7cc910, m_cap, 0x08);
void W30_RefVec_7cc910::ClearAndRelease(W30_RelVecAlloc4* alloc) {
    void** base = m_first;
    int i = m_count - 1;
    if (i >= 0) {
        do {
            void* p = base[i];
            if (p) { W30_Callee_5953e0(p); }
            base[i] = 0;
        } while (--i >= 0);
    }
    m_count = 0;
    u32 cap = m_cap;
    if ((cap & 0x80000000u) == 0) {
        ((W30_RelVecAlloc4*)alloc)->Deallocate(m_first, (cap & 0x3fffffff) * 4);
    }
    m_cap = 0x80000000;
    m_first = 0;
}

// FUNCTION: SpinTires.exe 0x007cc980 ?ClearAndRelease@W30_RefVec_7cc980@exe_ae@@QAEXPAUW30_RelVecAlloc4@2@@Z size=99
// RELOC: 0x18 REL32 @W30_Callee_5953e0@4
// RELOC: 0x18 REL32 _W30_Callee_5953e0
extern "C" void __fastcall W30_Callee_5953e0(void* p);
struct W30_RefVec_7cc980 { void** m_first; int m_count; u32 m_cap; void ClearAndRelease(W30_RelVecAlloc4* alloc); };
DECOMP_OFFSET_ASSERT(W30_RefVec_7cc980, m_count, 0x04);
DECOMP_OFFSET_ASSERT(W30_RefVec_7cc980, m_cap, 0x08);
void W30_RefVec_7cc980::ClearAndRelease(W30_RelVecAlloc4* alloc) {
    void** base = m_first;
    int i = m_count - 1;
    if (i >= 0) {
        do {
            void* p = base[i];
            if (p) { W30_Callee_5953e0(p); }
            base[i] = 0;
        } while (--i >= 0);
    }
    m_count = 0;
    u32 cap = m_cap;
    if ((cap & 0x80000000u) == 0) {
        ((W30_RelVecAlloc4*)alloc)->Deallocate(m_first, (cap & 0x3fffffff) * 4);
    }
    m_cap = 0x80000000;
    m_first = 0;
}

// FUNCTION: SpinTires.exe 0x007cca60 ?Construct@W30_FlagCtor_7cca60@exe_ae@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @W30_Callee_7cc820@4
// RELOC: 0x4 REL32 _W30_Callee_7cc820
extern "C" void __fastcall W30_Callee_7cc820(void* self);
struct W30_FlagCtor_7cca60 { u8 m_pad00[4]; u16 m_size; void* Construct(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_FlagCtor_7cca60, m_size, 0x04);
void* W30_FlagCtor_7cca60::Construct(bool freeBlock) {
    W30_Callee_7cc820(this);
    if (freeBlock & 1) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007ccaa0 ?ClearAndReleaseGlobal@W30_RefVec_7ccaa0@exe_ae@@QAEXXZ size=102
// RELOC: 0x18 REL32 @W30_Callee_5953e0@4
// RELOC: 0x3e DIR32 _g_exe_00c9d034
// RELOC: 0x53 DIR32 _g_exe_00c9d034
// RELOC: 0x18 REL32 _W30_Callee_5953e0
extern "C" void __fastcall W30_Callee_5953e0(void* p);
struct W30_RefVec_7ccaa0 { void** m_first; int m_count; u32 m_cap; void ClearAndReleaseGlobal(); };
DECOMP_OFFSET_ASSERT(W30_RefVec_7ccaa0, m_count, 0x04);
DECOMP_OFFSET_ASSERT(W30_RefVec_7ccaa0, m_cap, 0x08);
void W30_RefVec_7ccaa0::ClearAndReleaseGlobal() {
    void** base = m_first;
    int i = m_count - 1;
    if (i >= 0) {
        do {
            void* p = base[i];
            if (p) { W30_Callee_5953e0(p); }
            base[i] = 0;
        } while (--i >= 0);
    }
    m_count = 0;
    u32 cap = m_cap;
    if ((cap & 0x80000000u) == 0) {
        ((W30_RelVecAlloc4*)(&g_exe_00c9d034))->Deallocate(m_first, (cap & 0x3fffffff) * 4);
    }
    m_cap = 0x80000000;
    m_first = 0;
}

// FUNCTION: SpinTires.exe 0x007ccb10 ?ClearAndReleaseGlobal@W30_RefVec_7ccb10@exe_ae@@QAEXXZ size=102
// RELOC: 0x18 REL32 @W30_Callee_5953e0@4
// RELOC: 0x3e DIR32 _g_exe_00c9d034
// RELOC: 0x53 DIR32 _g_exe_00c9d034
// RELOC: 0x18 REL32 _W30_Callee_5953e0
extern "C" void __fastcall W30_Callee_5953e0(void* p);
struct W30_RefVec_7ccb10 { void** m_first; int m_count; u32 m_cap; void ClearAndReleaseGlobal(); };
DECOMP_OFFSET_ASSERT(W30_RefVec_7ccb10, m_count, 0x04);
DECOMP_OFFSET_ASSERT(W30_RefVec_7ccb10, m_cap, 0x08);
void W30_RefVec_7ccb10::ClearAndReleaseGlobal() {
    void** base = m_first;
    int i = m_count - 1;
    if (i >= 0) {
        do {
            void* p = base[i];
            if (p) { W30_Callee_5953e0(p); }
            base[i] = 0;
        } while (--i >= 0);
    }
    m_count = 0;
    u32 cap = m_cap;
    if ((cap & 0x80000000u) == 0) {
        ((W30_RelVecAlloc4*)(&g_exe_00c9d034))->Deallocate(m_first, (cap & 0x3fffffff) * 4);
    }
    m_cap = 0x80000000;
    m_first = 0;
}

// FUNCTION: SpinTires.exe 0x007ccb80 ?ClearAndReleaseGlobal@W30_RefVec_7ccb80@exe_ae@@QAEXXZ size=102
// RELOC: 0x18 REL32 @W30_Callee_5953e0@4
// RELOC: 0x3e DIR32 _g_exe_00c9d034
// RELOC: 0x53 DIR32 _g_exe_00c9d034
// RELOC: 0x18 REL32 _W30_Callee_5953e0
extern "C" void __fastcall W30_Callee_5953e0(void* p);
struct W30_RefVec_7ccb80 { void** m_first; int m_count; u32 m_cap; void ClearAndReleaseGlobal(); };
DECOMP_OFFSET_ASSERT(W30_RefVec_7ccb80, m_count, 0x04);
DECOMP_OFFSET_ASSERT(W30_RefVec_7ccb80, m_cap, 0x08);
void W30_RefVec_7ccb80::ClearAndReleaseGlobal() {
    void** base = m_first;
    int i = m_count - 1;
    if (i >= 0) {
        do {
            void* p = base[i];
            if (p) { W30_Callee_5953e0(p); }
            base[i] = 0;
        } while (--i >= 0);
    }
    m_count = 0;
    u32 cap = m_cap;
    if ((cap & 0x80000000u) == 0) {
        ((W30_RelVecAlloc4*)(&g_exe_00c9d034))->Deallocate(m_first, (cap & 0x3fffffff) * 4);
    }
    m_cap = 0x80000000;
    m_first = 0;
}

// FUNCTION: SpinTires.exe 0x007ccbf0 ?ClearAndReleaseGlobal@W30_RefVec_7ccbf0@exe_ae@@QAEXXZ size=102
// RELOC: 0x18 REL32 @W30_Callee_5953e0@4
// RELOC: 0x3e DIR32 _g_exe_00c9d034
// RELOC: 0x53 DIR32 _g_exe_00c9d034
// RELOC: 0x18 REL32 _W30_Callee_5953e0
extern "C" void __fastcall W30_Callee_5953e0(void* p);
struct W30_RefVec_7ccbf0 { void** m_first; int m_count; u32 m_cap; void ClearAndReleaseGlobal(); };
DECOMP_OFFSET_ASSERT(W30_RefVec_7ccbf0, m_count, 0x04);
DECOMP_OFFSET_ASSERT(W30_RefVec_7ccbf0, m_cap, 0x08);
void W30_RefVec_7ccbf0::ClearAndReleaseGlobal() {
    void** base = m_first;
    int i = m_count - 1;
    if (i >= 0) {
        do {
            void* p = base[i];
            if (p) { W30_Callee_5953e0(p); }
            base[i] = 0;
        } while (--i >= 0);
    }
    m_count = 0;
    u32 cap = m_cap;
    if ((cap & 0x80000000u) == 0) {
        ((W30_RelVecAlloc4*)(&g_exe_00c9d034))->Deallocate(m_first, (cap & 0x3fffffff) * 4);
    }
    m_cap = 0x80000000;
    m_first = 0;
}

// FUNCTION: SpinTires.exe 0x007cce20 ?Construct@W30_FlagCtor_7cce20@exe_ae@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_7ccce0@4
// RELOC: 0x10 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
extern "C" void __fastcall FUN_7ccce0(void* self);
struct W30_FlagCtor_7cce20 { u8 m_pad00[4]; u16 m_size; void* Construct(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_FlagCtor_7cce20, m_size, 0x04);
void* W30_FlagCtor_7cce20::Construct(bool freeBlock) {
    FUN_7ccce0(this);
    if (freeBlock & 1) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007cce60 ?Construct@W30_FlagCtor_7cce60@exe_ae@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_7ccd60@4
// RELOC: 0x10 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
extern "C" void __fastcall FUN_7ccd60(void* self);
struct W30_FlagCtor_7cce60 { u8 m_pad00[4]; u16 m_size; void* Construct(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_FlagCtor_7cce60, m_size, 0x04);
void* W30_FlagCtor_7cce60::Construct(bool freeBlock) {
    FUN_7ccd60(this);
    if (freeBlock & 1) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007cdc20 ?Push@W30_PushView_7cdc20@exe_ae@@QAEPAHPAXPAH@Z size=55
// RELOC: 0x19 REL32 _W30_Callee_597460
struct W30_PushView_7cdc20 { s32* m_data; int m_size; u32 m_cap; s32* Push(void* alloc, s32* item); };
DECOMP_OFFSET_ASSERT(W30_PushView_7cdc20, m_size, 0x04);
DECOMP_OFFSET_ASSERT(W30_PushView_7cdc20, m_cap, 0x08);
s32* W30_PushView_7cdc20::Push(void* alloc, s32* item) {
    if (m_size == (m_cap & 0x3fffffff))
        W30_Callee_597460(alloc, this, 4);
    s32* dst = &m_data[m_size];
    *dst = *item;
    m_size++;
    return dst;
}

// FUNCTION: SpinTires.exe 0x007cdd30 ?Push@W30_PushView_7cdd30@exe_ae@@QAEPAHPAXPAH@Z size=55
// RELOC: 0x19 REL32 _W30_Callee_597460
struct W30_PushView_7cdd30 { s32* m_data; int m_size; u32 m_cap; s32* Push(void* alloc, s32* item); };
DECOMP_OFFSET_ASSERT(W30_PushView_7cdd30, m_size, 0x04);
DECOMP_OFFSET_ASSERT(W30_PushView_7cdd30, m_cap, 0x08);
s32* W30_PushView_7cdd30::Push(void* alloc, s32* item) {
    if (m_size == (m_cap & 0x3fffffff))
        W30_Callee_597460(alloc, this, 4);
    s32* dst = &m_data[m_size];
    *dst = *item;
    m_size++;
    return dst;
}

// FUNCTION: SpinTires.exe 0x007cde90 ?Push4@W30_PushView_7cde90@exe_ae@@QAEPAHPAH@Z size=55
// RELOC: 0x19 REL32 _W30_Callee_597460
struct W30_PushView_7cde90 { s32* m_data; int m_size; u32 m_cap; s32* Push4(s32* item); };
DECOMP_OFFSET_ASSERT(W30_PushView_7cde90, m_size, 0x04);
DECOMP_OFFSET_ASSERT(W30_PushView_7cde90, m_cap, 0x08);
s32* W30_PushView_7cde90::Push4(s32* item) {
    if (m_size == (m_cap & 0x3fffffff))
        W30_Callee_597460((void*)0x00c9d034, this, 4);
    s32* dst = &m_data[m_size];
    *dst = *item;
    m_size++;
    return dst;
}

// FUNCTION: SpinTires.exe 0x007cdf20 ?Push4@W30_PushView_7cdf20@exe_ae@@QAEPAHPAH@Z size=55
// RELOC: 0x19 REL32 _W30_Callee_597460
struct W30_PushView_7cdf20 { s32* m_data; int m_size; u32 m_cap; s32* Push4(s32* item); };
DECOMP_OFFSET_ASSERT(W30_PushView_7cdf20, m_size, 0x04);
DECOMP_OFFSET_ASSERT(W30_PushView_7cdf20, m_cap, 0x08);
s32* W30_PushView_7cdf20::Push4(s32* item) {
    if (m_size == (m_cap & 0x3fffffff))
        W30_Callee_597460((void*)0x00c9d034, this, 4);
    s32* dst = &m_data[m_size];
    *dst = *item;
    m_size++;
    return dst;
}

// FUNCTION: SpinTires.exe 0x007cdf60 @FUN_7cdf60@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_7cdf60(W30_GlobVec28* self) { W30_ReleaseGlob4(self); }

// FUNCTION: SpinTires.exe 0x007ce020 @FUN_7ce020@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_7ce020(W30_GlobVec28* self) { W30_ReleaseGlob4(self); }

// FUNCTION: SpinTires.exe 0x007ce060 @FUN_7ce060@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_7ce060(W30_GlobVec28* self) { W30_ReleaseGlob4(self); }

// FUNCTION: SpinTires.exe 0x007ce120 @FUN_7ce120@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_7ce120(W30_GlobVec28* self) { W30_ReleaseGlob4(self); }

// FUNCTION: SpinTires.exe 0x007ce180 @FUN_7ce180@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_7ce180(W30_GlobVec28* self) { W30_ReleaseGlob4(self); }

// FUNCTION: SpinTires.exe 0x007ce300 ?Method@W30_Adj_7ce300@exe_ae@@WFI@AEXXZ size=8
// RELOC: 0x4 REL32 @FUN_7ce360@4
extern "C" void __fastcall FUN_7ce360(void* self);
struct W30_Adj_7ce300 : W30_AdjBaseA<88>, W30_AdjBaseB<88> {
    void Method();
};
void W30_Adj_7ce300::Method() { FUN_7ce360(this); }
W30_Adj_7ce300 g_W30_Adj_7ce300;

// FUNCTION: SpinTires.exe 0x007ce310 ?Method@W30_Adj_7ce310@exe_ae@@WFM@AEXXZ size=8
// RELOC: 0x4 REL32 @FUN_7ce360@4
extern "C" void __fastcall FUN_7ce360(void* self);
struct W30_Adj_7ce310 : W30_AdjBaseA<92>, W30_AdjBaseB<92> {
    void Method();
};
void W30_Adj_7ce310::Method() { FUN_7ce360(this); }
W30_Adj_7ce310 g_W30_Adj_7ce310;

// FUNCTION: SpinTires.exe 0x007ce320 ?Method@W30_Adj_7ce320@exe_ae@@WGA@AEXXZ size=8
// RELOC: 0x4 REL32 @FUN_7ce360@4
extern "C" void __fastcall FUN_7ce360(void* self);
struct W30_Adj_7ce320 : W30_AdjBaseA<96>, W30_AdjBaseB<96> {
    void Method();
};
void W30_Adj_7ce320::Method() { FUN_7ce360(this); }
W30_Adj_7ce320 g_W30_Adj_7ce320;

// FUNCTION: SpinTires.exe 0x007ce330 ?Method@W30_Adj_7ce330@exe_ae@@WGE@AEXXZ size=8
// RELOC: 0x4 REL32 @FUN_7ce360@4
extern "C" void __fastcall FUN_7ce360(void* self);
struct W30_Adj_7ce330 : W30_AdjBaseA<100>, W30_AdjBaseB<100> {
    void Method();
};
void W30_Adj_7ce330::Method() { FUN_7ce360(this); }
W30_Adj_7ce330 g_W30_Adj_7ce330;

// FUNCTION: SpinTires.exe 0x007ce340 ?Method@W30_Adj_7ce340@exe_ae@@W7AEXXZ size=8
// RELOC: 0x4 REL32 @FUN_7ce360@4
extern "C" void __fastcall FUN_7ce360(void* self);
struct W30_Adj_7ce340 : W30_AdjBaseA<8>, W30_AdjBaseB<8> {
    void Method();
};
void W30_Adj_7ce340::Method() { FUN_7ce360(this); }
W30_Adj_7ce340 g_W30_Adj_7ce340;

// FUNCTION: SpinTires.exe 0x007ce350 ?Method@W30_Adj_7ce350@exe_ae@@WGI@AEXXZ size=8
// RELOC: 0x4 REL32 @FUN_7ce360@4
extern "C" void __fastcall FUN_7ce360(void* self);
struct W30_Adj_7ce350 : W30_AdjBaseA<104>, W30_AdjBaseB<104> {
    void Method();
};
void W30_Adj_7ce350::Method() { FUN_7ce360(this); }
W30_Adj_7ce350 g_W30_Adj_7ce350;

// FUNCTION: SpinTires.exe 0x007ce360 ?Construct@W30_FlagCtor_7ce360@exe_ae@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_7cd6c0@4
// RELOC: 0x10 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
extern "C" void __fastcall FUN_7cd6c0(void* self);
struct W30_FlagCtor_7ce360 { u8 m_pad00[4]; u16 m_size; void* Construct(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_FlagCtor_7ce360, m_size, 0x04);
void* W30_FlagCtor_7ce360::Construct(bool freeBlock) {
    FUN_7cd6c0(this);
    if (freeBlock & 1) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007ce3e0 ?sqrt_7ce3e0@exe_ae@@YAMM@Z size=18
float __cdecl sqrt_7ce3e0(float x) {
    return sqrt(x);
}

// FUNCTION: SpinTires.exe 0x007ce400 ?rsqrt_7ce400@exe_ae@@YAMM@Z size=30
float __cdecl rsqrt_7ce400(float x) {
    return 1.0f / sqrt(x);
}

// FUNCTION: SpinTires.exe 0x007d0420 ?Reserve@W30_ReserveExact_7d0420@exe_ae@@QAEHH@Z size=42
// RELOC: 0x16 DIR32 _g_exe_00c9d034
// RELOC: 0x1b REL32 _W30_Callee_5973d0
struct W30_ReserveExact_7d0420 { u8 m_pad[8]; u32 m_cap; int Reserve(int n); };
DECOMP_OFFSET_ASSERT(W30_ReserveExact_7d0420, m_cap, 0x08);
int W30_ReserveExact_7d0420::Reserve(int n) {
    int cap = m_cap & 0x3fffffff;
    if (cap < n) {
        return W30_Callee_5973d0(&g_exe_00c9d034, this, n, 4);
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x007d0450 ?Push@W30_Push2_7d0450@exe_ae@@QAEXPAXPBUW30_Elem8@2@@Z size=65
// RELOC: 0x19 REL32 _W30_Callee_597460
struct W30_Push2_7d0450 { W30_Elem8* m_first; int m_count; u32 m_cap; void Push(void* alloc, const W30_Elem8* src); };
DECOMP_OFFSET_ASSERT(W30_Push2_7d0450, m_count, 0x04);
DECOMP_OFFSET_ASSERT(W30_Push2_7d0450, m_cap, 0x08);
void W30_Push2_7d0450::Push(void* alloc, const W30_Elem8* src) {
    if (m_count == (int)(m_cap & 0x3fffffffu)) {
        W30_Callee_597460(alloc, this, 8);
    }
    W30_Elem8* p = m_first + m_count;
    if (p) { *p = *src; }
    ++m_count;
}

// FUNCTION: SpinTires.exe 0x007d04e0 ?Push@W30_PushCopy8_7d04e0@exe_ae@@QAEXPBUW30_Elem8@2@@Z size=65
// RELOC: 0x19 REL32 _W30_Callee_597460
// RELOC: 0x14 DIR32 _g_exe_00c9d034
struct W30_PushCopy8_7d04e0 { W30_Elem8* m_data; int m_size; u32 m_cap; void Push(const W30_Elem8* src); };
DECOMP_OFFSET_ASSERT(W30_PushCopy8_7d04e0, m_size, 0x04);
DECOMP_OFFSET_ASSERT(W30_PushCopy8_7d04e0, m_cap, 0x08);
void W30_PushCopy8_7d04e0::Push(const W30_Elem8* src) {
    if (m_size == (m_cap & 0x3fffffffu)) {
        W30_Callee_597460(&g_exe_00c9d034, this, 8);
    }
    W30_Elem8* p = m_data + m_size;
    if (p) { *p = *src; }
    ++m_size;
}

// FUNCTION: SpinTires.exe 0x007d0530 ?Release@W30_RelVec_7d0530@exe_ae@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x2a DIR32 _g_exe_00c9d034
struct W30_RelVec_7d0530 {
    void* m_first; int m_count; u32 m_cap;
    void Release();
};
DECOMP_OFFSET_ASSERT(W30_RelVec_7d0530, m_count, 0x04);
DECOMP_OFFSET_ASSERT(W30_RelVec_7d0530, m_cap, 0x08);
void W30_RelVec_7d0530::Release() {
    m_count = 0;
    u32 cap = m_cap;
    if ((cap & 0x80000000u) == 0) {
        ((W30_RelVecAlloc4*)&g_exe_00c9d034)->Deallocate(m_first, (cap & 0x3fffffffu) * 8);
    }
    m_first = 0;
    m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x007d0570 ?Release@W30_RelVec_7d0570@exe_ae@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x2a DIR32 _g_exe_00c9d034
struct W30_RelVec_7d0570 {
    void* m_first; int m_count; u32 m_cap;
    void Release();
};
DECOMP_OFFSET_ASSERT(W30_RelVec_7d0570, m_count, 0x04);
DECOMP_OFFSET_ASSERT(W30_RelVec_7d0570, m_cap, 0x08);
void W30_RelVec_7d0570::Release() {
    m_count = 0;
    u32 cap = m_cap;
    if ((cap & 0x80000000u) == 0) {
        ((W30_RelVecAlloc4*)&g_exe_00c9d034)->Deallocate(m_first, (cap & 0x3fffffffu) * 8);
    }
    m_first = 0;
    m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x007d0f80 ?sqrt_7d0f80@exe_ae@@YAMM@Z size=18
float __cdecl sqrt_7d0f80(float x) {
    return sqrt(x);
}

// FUNCTION: SpinTires.exe 0x007d0fa0 ?rsqrt_7d0fa0@exe_ae@@YAMM@Z size=30
float __cdecl rsqrt_7d0fa0(float x) {
    return 1.0f / sqrt(x);
}

// FUNCTION: SpinTires.exe 0x007d1320 ?sqrt_7d1320@exe_ae@@YAMM@Z size=18
float __cdecl sqrt_7d1320(float x) {
    return sqrt(x);
}

// FUNCTION: SpinTires.exe 0x007d1340 ?rsqrt_7d1340@exe_ae@@YAMM@Z size=30
float __cdecl rsqrt_7d1340(float x) {
    return 1.0f / sqrt(x);
}

// FUNCTION: SpinTires.exe 0x007d2580 _Wrap_7d2580 size=32
// RELOC: 0x18 REL32 _W30_Callee_7d2420
extern "C" void __cdecl W30_Callee_7d2420(void*, int, int, void*);
extern "C" void __cdecl Wrap_7d2580(void* a, int n, void* c) {
    if (n > 1) W30_Callee_7d2420(a, 0, n - 1, c);
}

// FUNCTION: SpinTires.exe 0x007d2620 ?GrowGlobal@W30_GrowVec_7d2620@exe_ae@@QAEHH@Z size=49
// RELOC: 0x22 REL32 _W30_Callee_5973d0
struct W30_GrowVec_7d2620 { u8 m_pad[8]; u32 m_cap; int GrowGlobal(int desired); };
DECOMP_OFFSET_ASSERT(W30_GrowVec_7d2620, m_cap, 0x08);
int W30_GrowVec_7d2620::GrowGlobal(int desired) {
    int cap = (int)(m_cap & 0x3fffffffu);
    if (cap < desired) {
        int next = cap * 2;
        if (desired >= next) {
            next = desired;
        }
        return W30_Callee_5973d0((void*)0x00c9d034, this, next, 4);
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x007d2660 ?Release@W30_RelVec_7d2660@exe_ae@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x27 DIR32 _g_exe_00c9d034
struct W30_RelVec_7d2660 {
    void* m_first; int m_count; u32 m_cap;
    void Release();
};
DECOMP_OFFSET_ASSERT(W30_RelVec_7d2660, m_count, 0x04);
DECOMP_OFFSET_ASSERT(W30_RelVec_7d2660, m_cap, 0x08);
void W30_RelVec_7d2660::Release() {
    m_count = 0;
    u32 cap = m_cap;
    if ((cap & 0x80000000u) == 0) {
        ((W30_RelVecAlloc4*)&g_exe_00c9d034)->Deallocate(m_first, (cap & 0x3fffffffu) * 16);
    }
    m_first = 0;
    m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x007d2810 ?F@W30_PushSlot_7d2810@exe_ae@@QAEPAEPAUW30_BufAlloc@2@@Z size=50
// RELOC: 0x19 REL32 _W30_Callee_597460
struct W30_PushSlot_7d2810 { u8* m_first; int m_count; u32 m_cap; u8* F(W30_BufAlloc* alloc); };
DECOMP_OFFSET_ASSERT(W30_PushSlot_7d2810, m_count, 0x04);
DECOMP_OFFSET_ASSERT(W30_PushSlot_7d2810, m_cap, 0x08);
u8* W30_PushSlot_7d2810::F(W30_BufAlloc* alloc) {
    if (m_count == (int)(m_cap & 0x3fffffffu)) {
        W30_Callee_597460(alloc, this, 16);
    }
    u8* p = m_first + m_count * 16;
    ++m_count;
    return p;
}

// FUNCTION: SpinTires.exe 0x007d2850 ?Release@W30_RelVec_7d2850@exe_ae@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x27 DIR32 _g_exe_00c9d034
struct W30_RelVec_7d2850 {
    void* m_first; int m_count; u32 m_cap;
    void Release();
};
DECOMP_OFFSET_ASSERT(W30_RelVec_7d2850, m_count, 0x04);
DECOMP_OFFSET_ASSERT(W30_RelVec_7d2850, m_cap, 0x08);
void W30_RelVec_7d2850::Release() {
    m_count = 0;
    u32 cap = m_cap;
    if ((cap & 0x80000000u) == 0) {
        ((W30_RelVecAlloc4*)&g_exe_00c9d034)->Deallocate(m_first, (cap & 0x3fffffffu) * 16);
    }
    m_first = 0;
    m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x007d2890 _Wrap_7d2890 size=32
// RELOC: 0x18 REL32 _W30_Callee_7d26b0
extern "C" void __cdecl W30_Callee_7d26b0(void*, int, int, void*);
extern "C" void __cdecl Wrap_7d2890(void* a, int n, void* c) {
    if (n > 1) W30_Callee_7d26b0(a, 0, n - 1, c);
}

// FUNCTION: SpinTires.exe 0x007d28d0 ?Method@W30_Adj_7d28d0@exe_ae@@W7AEXXZ size=8
// RELOC: 0x4 REL32 @FUN_7d29d0@4
extern "C" void __fastcall FUN_7d29d0(void* self);
struct W30_Adj_7d28d0 : W30_AdjBaseA<8>, W30_AdjBaseB<8> {
    void Method();
};
void W30_Adj_7d28d0::Method() { FUN_7d29d0(this); }
W30_Adj_7d28d0 g_W30_Adj_7d28d0;

// FUNCTION: SpinTires.exe 0x007d28e0 ?Method@W30_Adj_7d28e0@exe_ae@@WM@AEXXZ size=8
// RELOC: 0x4 REL32 @FUN_7d29d0@4
extern "C" void __fastcall FUN_7d29d0(void* self);
struct W30_Adj_7d28e0 : W30_AdjBaseA<12>, W30_AdjBaseB<12> {
    void Method();
};
void W30_Adj_7d28e0::Method() { FUN_7d29d0(this); }
W30_Adj_7d28e0 g_W30_Adj_7d28e0;

// FUNCTION: SpinTires.exe 0x007d28f0 ?Method@W30_Adj_7d28f0@exe_ae@@WBA@AEXXZ size=8
// RELOC: 0x4 REL32 @FUN_7d29d0@4
extern "C" void __fastcall FUN_7d29d0(void* self);
struct W30_Adj_7d28f0 : W30_AdjBaseA<16>, W30_AdjBaseB<16> {
    void Method();
};
void W30_Adj_7d28f0::Method() { FUN_7d29d0(this); }
W30_Adj_7d28f0 g_W30_Adj_7d28f0;

// FUNCTION: SpinTires.exe 0x007d2930 ?F@W30_PushSlot_7d2930@exe_ae@@QAEPAEXZ size=48
// RELOC: 0x19 REL32 _W30_Callee_597460
// RELOC: 0x14 DIR32 _g_exe_00c9d034
struct W30_PushSlot_7d2930 { u8* m_first; int m_count; u32 m_cap; u8* F(); };
DECOMP_OFFSET_ASSERT(W30_PushSlot_7d2930, m_count, 0x04);
DECOMP_OFFSET_ASSERT(W30_PushSlot_7d2930, m_cap, 0x08);
u8* W30_PushSlot_7d2930::F() {
    if (m_count == (int)(m_cap & 0x3fffffffu)) {
        W30_Callee_597460(&g_exe_00c9d034, this, 16);
    }
    u8* p = m_first + m_count * 16;
    ++m_count;
    return p;
}

// FUNCTION: SpinTires.exe 0x007d29d0 ?Construct@W30_FlagCtor_7d29d0@exe_ae@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_7d1b00@4
// RELOC: 0x10 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
extern "C" void __fastcall FUN_7d1b00(void* self);
struct W30_FlagCtor_7d29d0 { u8 m_pad00[4]; u16 m_size; void* Construct(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_FlagCtor_7d29d0, m_size, 0x04);
void* W30_FlagCtor_7d29d0::Construct(bool freeBlock) {
    FUN_7d1b00(this);
    if (freeBlock & 1) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007d35d0 ?Construct@W30_FlagCtor_7d35d0@exe_ae@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_7d2e90@4
// RELOC: 0x10 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
extern "C" void __fastcall FUN_7d2e90(void* self);
struct W30_FlagCtor_7d35d0 { u8 m_pad00[4]; u16 m_size; void* Construct(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_FlagCtor_7d35d0, m_size, 0x04);
void* W30_FlagCtor_7d35d0::Construct(bool freeBlock) {
    FUN_7d2e90(this);
    if (freeBlock & 1) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007d3610 ?sqrt_7d3610@exe_ae@@YAMM@Z size=18
float __cdecl sqrt_7d3610(float x) {
    return sqrt(x);
}

// FUNCTION: SpinTires.exe 0x007d3cb0 @FUN_7d3cb0@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_7d3cb0(W30_GlobVec28* self) { W30_ReleaseGlob4(self); }

// FUNCTION: SpinTires.exe 0x007d3cf0 @FUN_7d3cf0@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_7d3cf0(W30_GlobVec28* self) { W30_ReleaseGlob4(self); }

// FUNCTION: SpinTires.exe 0x007d3dc0 ?sqrt_7d3dc0@exe_ae@@YAMM@Z size=18
float __cdecl sqrt_7d3dc0(float x) {
    return sqrt(x);
}

// FUNCTION: SpinTires.exe 0x007d3de0 ?rsqrt_7d3de0@exe_ae@@YAMM@Z size=30
float __cdecl rsqrt_7d3de0(float x) {
    return 1.0f / sqrt(x);
}

// FUNCTION: SpinTires.exe 0x007d4f90 ?Construct@W30_FlagCtor_7d4f90@exe_ae@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_7d2e90@4
// RELOC: 0x10 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
extern "C" void __fastcall FUN_7d2e90(void* self);
struct W30_FlagCtor_7d4f90 { u8 m_pad00[4]; u16 m_size; void* Construct(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_FlagCtor_7d4f90, m_size, 0x04);
void* W30_FlagCtor_7d4f90::Construct(bool freeBlock) {
    FUN_7d2e90(this);
    if (freeBlock & 1) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007d4fd0 ?sqrt_7d4fd0@exe_ae@@YAMM@Z size=18
float __cdecl sqrt_7d4fd0(float x) {
    return sqrt(x);
}

// FUNCTION: SpinTires.exe 0x007d4ff0 ?rsqrt_7d4ff0@exe_ae@@YAMM@Z size=30
float __cdecl rsqrt_7d4ff0(float x) {
    return 1.0f / sqrt(x);
}

// FUNCTION: SpinTires.exe 0x007d53a0 _FUN_7d53a0@4 size=8
// RELOC: 0x1 REL32 _W30_Callee_7d5300
extern "C" void __stdcall FUN_7d53a0(int unused) { W30_Callee_7d5300(); }

// FUNCTION: SpinTires.exe 0x007d59b0 ?Method@W30_Adj_7d59b0@exe_ae@@W7AEXXZ size=8
// RELOC: 0x4 REL32 @FUN_7d5b50@4
extern "C" void __fastcall FUN_7d5b50(void* self);
struct W30_Adj_7d59b0 : W30_AdjBaseA<8>, W30_AdjBaseB<8> {
    void Method();
};
void W30_Adj_7d59b0::Method() { FUN_7d5b50(this); }
W30_Adj_7d59b0 g_W30_Adj_7d59b0;

// FUNCTION: SpinTires.exe 0x007d5a50 ?Push@W30_PushView_7d5a50@exe_ae@@QAEPAHPAXPAH@Z size=55
// RELOC: 0x19 REL32 _W30_Callee_597460
struct W30_PushView_7d5a50 { s32* m_data; int m_size; u32 m_cap; s32* Push(void* alloc, s32* item); };
DECOMP_OFFSET_ASSERT(W30_PushView_7d5a50, m_size, 0x04);
DECOMP_OFFSET_ASSERT(W30_PushView_7d5a50, m_cap, 0x08);
s32* W30_PushView_7d5a50::Push(void* alloc, s32* item) {
    if (m_size == (m_cap & 0x3fffffff))
        W30_Callee_597460(alloc, this, 4);
    s32* dst = &m_data[m_size];
    *dst = *item;
    m_size++;
    return dst;
}

// FUNCTION: SpinTires.exe 0x007d5ad0 ?Push4@W30_PushView_7d5ad0@exe_ae@@QAEPAHPAH@Z size=55
// RELOC: 0x19 REL32 _W30_Callee_597460
struct W30_PushView_7d5ad0 { s32* m_data; int m_size; u32 m_cap; s32* Push4(s32* item); };
DECOMP_OFFSET_ASSERT(W30_PushView_7d5ad0, m_size, 0x04);
DECOMP_OFFSET_ASSERT(W30_PushView_7d5ad0, m_cap, 0x08);
s32* W30_PushView_7d5ad0::Push4(s32* item) {
    if (m_size == (m_cap & 0x3fffffff))
        W30_Callee_597460((void*)0x00c9d034, this, 4);
    s32* dst = &m_data[m_size];
    *dst = *item;
    m_size++;
    return dst;
}

// FUNCTION: SpinTires.exe 0x007d5b10 @FUN_7d5b10@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_7d5b10(W30_GlobVec28* self) { W30_ReleaseGlob4(self); }

// FUNCTION: SpinTires.exe 0x007d5b50 ?Construct@W30_FlagCtor_7d5b50@exe_ae@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_7d52c0@4
// RELOC: 0x10 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
extern "C" void __fastcall FUN_7d52c0(void* self);
struct W30_FlagCtor_7d5b50 { u8 m_pad00[4]; u16 m_size; void* Construct(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_FlagCtor_7d5b50, m_size, 0x04);
void* W30_FlagCtor_7d5b50::Construct(bool freeBlock) {
    FUN_7d52c0(this);
    if (freeBlock & 1) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007d5b90 @FUN_7d5b90@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_7d5b90(W30_GlobVec28* self) { W30_ReleaseGlob4(self); }

// FUNCTION: SpinTires.exe 0x007d5c10 ?Construct@W30_FlagCtor_7d5c10@exe_ae@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_7d57d0@4
// RELOC: 0x10 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
extern "C" void __fastcall FUN_7d57d0(void* self);
struct W30_FlagCtor_7d5c10 { u8 m_pad00[4]; u16 m_size; void* Construct(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_FlagCtor_7d5c10, m_size, 0x04);
void* W30_FlagCtor_7d5c10::Construct(bool freeBlock) {
    FUN_7d57d0(this);
    if (freeBlock & 1) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007d7010 ?sqrt_7d7010@exe_ae@@YAMM@Z size=18
float __cdecl sqrt_7d7010(float x) {
    return sqrt(x);
}

// FUNCTION: SpinTires.exe 0x007d7030 ?rsqrt_7d7030@exe_ae@@YAMM@Z size=30
float __cdecl rsqrt_7d7030(float x) {
    return 1.0f / sqrt(x);
}

// FUNCTION: SpinTires.exe 0x007d7b20 ?F@W30_SReserve_7d7b20@exe_ae@@QAEIPAUW30_SResReq_7d7b20@2@@Z size=50
struct W30_SResReq_7d7b20 { u32 m_count; };
struct W30_SResAlloc_7d7b20 {
    virtual void P0() {} virtual void P1() {} virtual void P2() {}
    virtual u32 DoReserve(int* bytes) = 0;
};
struct W30_SReserve_7d7b20 : W30_SResAlloc_7d7b20 {
    u32 F(W30_SResReq_7d7b20* req);
};
u32 W30_SReserve_7d7b20::F(W30_SResReq_7d7b20* req) {
    int bytes = req->m_count * 4;
    u32 ret = DoReserve(&bytes);
    req->m_count = bytes / 4;
    return ret;
}

// FUNCTION: SpinTires.exe 0x007d7fc0 ?Go@W30_GlobalRel_7d7fc0@exe_ae@@QAEXXZ size=21
// RELOC: 0x9 REL32 _W30_Callee_5bf2e0@4
// RELOC: 0x11 REL32 ?Method@W30_GlobalRel_7d7fc0@exe_ae@@QAEXXZ
// RELOC: 0x9 REL32 _W30_Callee_5bf2e0
extern "C" void __stdcall W30_Callee_5bf2e0(void* alloc);
struct W30_GlobalRel_7d7fc0 { void Method(); void Go(); };
void W30_GlobalRel_7d7fc0::Go() {
    W30_Callee_5bf2e0((void*)0x00c9d034);
    Method();
}

// FUNCTION: SpinTires.exe 0x007d8c90 ?Call@W30_WrapA_7d8c90@exe_ae@@QAEXII@Z size=23
// RELOC: 0x10 REL32 ?Grow@W30_WrapA_7d8c90@exe_ae@@QAEXPAXII@Z
// RELOC: 0xb DIR32 _g_exe_00c9d034
struct W30_WrapA_7d8c90 { u8 m_pad[8]; u32 m_cap; void Grow(void* alloc, u32 a, u32 b); void Call(u32 a, u32 b); };
DECOMP_OFFSET_ASSERT(W30_WrapA_7d8c90, m_cap, 0x08);
void W30_WrapA_7d8c90::Call(u32 a, u32 b) { Grow(&g_exe_00c9d034, a, b); }

// FUNCTION: SpinTires.exe 0x007d8ce0 ?Push@W30_PushView_7d8ce0@exe_ae@@QAEPAHPAXPAH@Z size=55
// RELOC: 0x19 REL32 _W30_Callee_597460
struct W30_PushView_7d8ce0 { s32* m_data; int m_size; u32 m_cap; s32* Push(void* alloc, s32* item); };
DECOMP_OFFSET_ASSERT(W30_PushView_7d8ce0, m_size, 0x04);
DECOMP_OFFSET_ASSERT(W30_PushView_7d8ce0, m_cap, 0x08);
s32* W30_PushView_7d8ce0::Push(void* alloc, s32* item) {
    if (m_size == (m_cap & 0x3fffffff))
        W30_Callee_597460(alloc, this, 4);
    s32* dst = &m_data[m_size];
    *dst = *item;
    m_size++;
    return dst;
}

// FUNCTION: SpinTires.exe 0x007d8d20 ?push@W30_Vec12_7d8d20@exe_ae@@QAEPAUW30_Elem12@2@ABU32@@Z size=51
// RELOC: 0x19 REL32 _W30_Callee_597460
struct W30_Vec12_7d8d20 { W30_Elem12* m_data; int m_size; u32 m_cap; W30_Elem12* push(const W30_Elem12& value); };
DECOMP_OFFSET_ASSERT(W30_Vec12_7d8d20, m_size, 0x04);
DECOMP_OFFSET_ASSERT(W30_Vec12_7d8d20, m_cap, 0x08);
W30_Elem12* W30_Vec12_7d8d20::push(const W30_Elem12& value) {
    if (m_size == (m_cap & 0x3fffffff)) {
        W30_Callee_597460(&value, this, 12);
    }
    W30_Elem12* result = &m_data[m_size];
    ++m_size;
    return result;
}

// FUNCTION: SpinTires.exe 0x007d8d60 ?Reserve_7d8d60@W30_Grow12_7d8d60@exe_ae@@QAEPAHPAHH@Z size=49
// RELOC: 0x22 REL32 _W30_Callee_5973d0
struct W30_Grow12_7d8d60 { int* m_data; int m_size; u32 m_cap; int* Reserve_7d8d60(int* dst, int n); };
DECOMP_OFFSET_ASSERT(W30_Grow12_7d8d60, m_cap, 0x08);
int* W30_Grow12_7d8d60::Reserve_7d8d60(int* dst, int n) {
    u32 cap = m_cap & 0x3fffffff;
    if ((int)cap < n) {
        u32 newCap = cap + cap;
        if (n >= (int)newCap) { newCap = n; }
        return (int*)W30_Callee_5973d0(dst, this, newCap, 12);
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x007d8da0 ?Grow@W30_GrowVec_7d8da0@exe_ae@@QAEHPAXH@Z size=49
// RELOC: 0x22 REL32 _W30_Callee_5973d0
struct W30_GrowVec_7d8da0 { u8 m_pad[8]; u32 m_cap; int Grow(void* alloc, int desired); };
DECOMP_OFFSET_ASSERT(W30_GrowVec_7d8da0, m_cap, 0x08);
int W30_GrowVec_7d8da0::Grow(void* alloc, int desired) {
    int cap = (int)(m_cap & 0x3fffffffu);
    if (cap < desired) {
        int next = cap * 2;
        if (desired >= next) {
            next = desired;
        }
        return W30_Callee_5973d0(alloc, this, next, 8);
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x007d8df0 ?Push4@W30_PushView_7d8df0@exe_ae@@QAEPAHPAH@Z size=55
// RELOC: 0x19 REL32 _W30_Callee_597460
struct W30_PushView_7d8df0 { s32* m_data; int m_size; u32 m_cap; s32* Push4(s32* item); };
DECOMP_OFFSET_ASSERT(W30_PushView_7d8df0, m_size, 0x04);
DECOMP_OFFSET_ASSERT(W30_PushView_7d8df0, m_cap, 0x08);
s32* W30_PushView_7d8df0::Push4(s32* item) {
    if (m_size == (m_cap & 0x3fffffff))
        W30_Callee_597460((void*)0x00c9d034, this, 4);
    s32* dst = &m_data[m_size];
    *dst = *item;
    m_size++;
    return dst;
}

// FUNCTION: SpinTires.exe 0x007d8e30 ?Push@W30_Vec12_7d8e30@exe_ae@@QAEPAUW30_Elem12@2@XZ size=49
// RELOC: 0x19 REL32 _W30_Callee_597460
// RELOC: 0x14 DIR32 _g_exe_00c9d034
struct W30_Vec12_7d8e30 { W30_Elem12* m_data; int m_size; u32 m_cap; W30_Elem12* Push(); };
DECOMP_OFFSET_ASSERT(W30_Vec12_7d8e30, m_size, 0x04);
DECOMP_OFFSET_ASSERT(W30_Vec12_7d8e30, m_cap, 0x08);
W30_Elem12* W30_Vec12_7d8e30::Push() {
    if (m_size == (m_cap & 0x3fffffff)) {
        W30_Callee_597460(&g_exe_00c9d034, this, 12);
    }
    W30_Elem12* result = &m_data[m_size];
    ++m_size;
    return result;
}

// FUNCTION: SpinTires.exe 0x007d9030 ?Release@W30_BufRel_7d9030@exe_ae@@QAEXXZ size=64
// RELOC: 0x15 DIR32 _g_exe_00c9d034
// RELOC: 0x2b DIR32 _g_exe_00c9d034
struct W30_BufRel_7d9030 { void* m_ptr; int m_unused; u32 m_size; void Release(); };
DECOMP_OFFSET_ASSERT(W30_BufRel_7d9030, m_size, 0x08);
void W30_BufRel_7d9030::Release() {
    m_unused = 0;
    if ((m_size & 0x80000000u) == 0) {
        ((W30_BufAlloc*)&g_exe_00c9d034)->Free(m_ptr, (m_size & 0x3fffffff) * 12);
    }
    m_ptr = 0;
    m_size = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x007d9070 ?Release@W30_BufRel_7d9070@exe_ae@@QAEXXZ size=64
// RELOC: 0x15 DIR32 _g_exe_00c9d034
// RELOC: 0x2b DIR32 _g_exe_00c9d034
struct W30_BufRel_7d9070 { void* m_ptr; int m_unused; u32 m_size; void Release(); };
DECOMP_OFFSET_ASSERT(W30_BufRel_7d9070, m_size, 0x08);
void W30_BufRel_7d9070::Release() {
    m_unused = 0;
    if ((m_size & 0x80000000u) == 0) {
        ((W30_BufAlloc*)&g_exe_00c9d034)->Free(m_ptr, (m_size & 0x3fffffff) * 12);
    }
    m_ptr = 0;
    m_size = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x007d9700 ?F@W30_SReserve_7d9700@exe_ae@@QAEIPAUW30_SResReq_7d9700@2@@Z size=50
struct W30_SResReq_7d9700 { u32 m_count; };
struct W30_SResAlloc_7d9700 {
    virtual void P0() {} virtual void P1() {} virtual void P2() {}
    virtual u32 DoReserve(int* bytes) = 0;
};
struct W30_SReserve_7d9700 : W30_SResAlloc_7d9700 {
    u32 F(W30_SResReq_7d9700* req);
};
u32 W30_SReserve_7d9700::F(W30_SResReq_7d9700* req) {
    int bytes = req->m_count * 4;
    u32 ret = DoReserve(&bytes);
    req->m_count = bytes / 4;
    return ret;
}

// FUNCTION: SpinTires.exe 0x007d9760 ?Push@W30_PushView_7d9760@exe_ae@@QAEPAHPAXPAH@Z size=55
// RELOC: 0x19 REL32 _W30_Callee_597460
struct W30_PushView_7d9760 { s32* m_data; int m_size; u32 m_cap; s32* Push(void* alloc, s32* item); };
DECOMP_OFFSET_ASSERT(W30_PushView_7d9760, m_size, 0x04);
DECOMP_OFFSET_ASSERT(W30_PushView_7d9760, m_cap, 0x08);
s32* W30_PushView_7d9760::Push(void* alloc, s32* item) {
    if (m_size == (m_cap & 0x3fffffff))
        W30_Callee_597460(alloc, this, 4);
    s32* dst = &m_data[m_size];
    *dst = *item;
    m_size++;
    return dst;
}

// FUNCTION: SpinTires.exe 0x007d9830 ?Push4@W30_PushView_7d9830@exe_ae@@QAEPAHPAH@Z size=55
// RELOC: 0x19 REL32 _W30_Callee_597460
struct W30_PushView_7d9830 { s32* m_data; int m_size; u32 m_cap; s32* Push4(s32* item); };
DECOMP_OFFSET_ASSERT(W30_PushView_7d9830, m_size, 0x04);
DECOMP_OFFSET_ASSERT(W30_PushView_7d9830, m_cap, 0x08);
s32* W30_PushView_7d9830::Push4(s32* item) {
    if (m_size == (m_cap & 0x3fffffff))
        W30_Callee_597460((void*)0x00c9d034, this, 4);
    s32* dst = &m_data[m_size];
    *dst = *item;
    m_size++;
    return dst;
}

// FUNCTION: SpinTires.exe 0x007d9e40 ?Method@W30_Adj_7d9e40@exe_ae@@W7AEXXZ size=8
// RELOC: 0x4 REL32 @FUN_7d9f40@4
extern "C" void __fastcall FUN_7d9f40(void* self);
struct W30_Adj_7d9e40 : W30_AdjBaseA<8>, W30_AdjBaseB<8> {
    void Method();
};
void W30_Adj_7d9e40::Method() { FUN_7d9f40(this); }
W30_Adj_7d9e40 g_W30_Adj_7d9e40;

// FUNCTION: SpinTires.exe 0x007d9e50 ?Method@W30_Adj_7d9e50@exe_ae@@WCI@AEXXZ size=8
// RELOC: 0x4 REL32 @FUN_7d9f40@4
extern "C" void __fastcall FUN_7d9f40(void* self);
struct W30_Adj_7d9e50 : W30_AdjBaseA<40>, W30_AdjBaseB<40> {
    void Method();
};
void W30_Adj_7d9e50::Method() { FUN_7d9f40(this); }
W30_Adj_7d9e50 g_W30_Adj_7d9e50;

// FUNCTION: SpinTires.exe 0x007d9e60 ?Method@W30_Adj_7d9e60@exe_ae@@WCM@AEXXZ size=8
// RELOC: 0x4 REL32 @FUN_7d9f40@4
extern "C" void __fastcall FUN_7d9f40(void* self);
struct W30_Adj_7d9e60 : W30_AdjBaseA<44>, W30_AdjBaseB<44> {
    void Method();
};
void W30_Adj_7d9e60::Method() { FUN_7d9f40(this); }
W30_Adj_7d9e60 g_W30_Adj_7d9e60;

// FUNCTION: SpinTires.exe 0x007d9e70 ?Method@W30_Adj_7d9e70@exe_ae@@WCA@AEXXZ size=8
// RELOC: 0x4 REL32 @FUN_7d9f40@4
extern "C" void __fastcall FUN_7d9f40(void* self);
struct W30_Adj_7d9e70 : W30_AdjBaseA<32>, W30_AdjBaseB<32> {
    void Method();
};
void W30_Adj_7d9e70::Method() { FUN_7d9f40(this); }
W30_Adj_7d9e70 g_W30_Adj_7d9e70;

// FUNCTION: SpinTires.exe 0x007d9ef0 _FUN_7d9ef0 size=70
// RELOC: 0x41 REL32 ?Alloc@W30_TlsAlloc_7d9ef0@exe_ae@@QAEXPAXI@Z
struct W30_TlsAlloc2_7d9ef0 {
    u8 m_pad[8]; u32 m_limit; u32 m_cur; u8 m_pad2[4]; u32 m_14;
    void Alloc(void* p, u32 alignedSz);
};
DECOMP_OFFSET_ASSERT(W30_TlsAlloc2_7d9ef0, m_limit, 0x08);
DECOMP_OFFSET_ASSERT(W30_TlsAlloc2_7d9ef0, m_cur, 0x0c);
DECOMP_OFFSET_ASSERT(W30_TlsAlloc2_7d9ef0, m_14, 0x14);
extern "C" void __cdecl FUN_7d9ef0(void* p, u32 n) {
    W30_TlsAlloc2_7d9ef0* b = (W30_TlsAlloc2_7d9ef0*)TlsGetValue(g_TlsIdx_00CBA834);
    u32 sz = (n * 4 + 0x7f) & 0xffffff80u;
    u32 asz = (sz + 0xf) & 0xfffffff0u;
    if ((int)sz > (int)b->m_limit || (u32)((char*)p + asz) != b->m_cur || b->m_14 == (u32)p) {
        b->Alloc(p, asz);
        return;
    }
    b->m_cur = (u32)p;
}

// FUNCTION: SpinTires.exe 0x007d9f40 ?Construct@W30_FlagCtor_7d9f40@exe_ae@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_7d9a80@4
// RELOC: 0x10 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
extern "C" void __fastcall FUN_7d9a80(void* self);
struct W30_FlagCtor_7d9f40 { u8 m_pad00[4]; u16 m_size; void* Construct(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_FlagCtor_7d9f40, m_size, 0x04);
void* W30_FlagCtor_7d9f40::Construct(bool freeBlock) {
    FUN_7d9a80(this);
    if (freeBlock & 1) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007da080 ?sqrt_7da080@exe_ae@@YAMM@Z size=18
float __cdecl sqrt_7da080(float x) {
    return sqrt(x);
}

// FUNCTION: SpinTires.exe 0x007da0a0 ?rsqrt_7da0a0@exe_ae@@YAMM@Z size=30
float __cdecl rsqrt_7da0a0(float x) {
    return 1.0f / sqrt(x);
}

// FUNCTION: SpinTires.exe 0x007db080 ?Method@W30_Adj_7db080@exe_ae@@WCA@AEXXZ size=8
// RELOC: 0x4 REL32 @W30_Callee_7db0f0@4
extern "C" void __fastcall W30_Callee_7db0f0(void* self);
struct W30_Adj_7db080 : W30_AdjBaseA<32>, W30_AdjBaseB<32> {
    void Method();
};
void W30_Adj_7db080::Method() { W30_Callee_7db0f0(this); }
W30_Adj_7db080 g_W30_Adj_7db080;

// FUNCTION: SpinTires.exe 0x007db090 ?Method@W30_Adj_7db090@exe_ae@@W7AEXXZ size=8
// RELOC: 0x4 REL32 @FUN_7db0f0@4
extern "C" void __fastcall FUN_7db0f0(void* self);
struct W30_Adj_7db090 : W30_AdjBaseA<8>, W30_AdjBaseB<8> {
    void Method();
};
void W30_Adj_7db090::Method() { FUN_7db0f0(this); }
W30_Adj_7db090 g_W30_Adj_7db090;

// FUNCTION: SpinTires.exe 0x007db0a0 ?Method@W30_Adj_7db0a0@exe_ae@@WCI@AEXXZ size=8
// RELOC: 0x4 REL32 @FUN_7db0f0@4
extern "C" void __fastcall FUN_7db0f0(void* self);
struct W30_Adj_7db0a0 : W30_AdjBaseA<40>, W30_AdjBaseB<40> {
    void Method();
};
void W30_Adj_7db0a0::Method() { FUN_7db0f0(this); }
W30_Adj_7db0a0 g_W30_Adj_7db0a0;

// FUNCTION: SpinTires.exe 0x007db0b0 ?Method@W30_Adj_7db0b0@exe_ae@@WCM@AEXXZ size=8
// RELOC: 0x4 REL32 @FUN_7db0f0@4
extern "C" void __fastcall FUN_7db0f0(void* self);
struct W30_Adj_7db0b0 : W30_AdjBaseA<44>, W30_AdjBaseB<44> {
    void Method();
};
void W30_Adj_7db0b0::Method() { FUN_7db0f0(this); }
W30_Adj_7db0b0 g_W30_Adj_7db0b0;

// FUNCTION: SpinTires.exe 0x007db0f0 ?Construct@W30_FlagCtor_7db0f0@exe_ae@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_7da260@4
// RELOC: 0x10 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
extern "C" void __fastcall FUN_7da260(void* self);
struct W30_FlagCtor_7db0f0 { u8 m_pad00[4]; u16 m_size; void* Construct(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_FlagCtor_7db0f0, m_size, 0x04);
void* W30_FlagCtor_7db0f0::Construct(bool freeBlock) {
    FUN_7da260(this);
    if (freeBlock & 1) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007db130 ?sqrt_7db130@exe_ae@@YAMM@Z size=18
float __cdecl sqrt_7db130(float x) {
    return sqrt(x);
}

// FUNCTION: SpinTires.exe 0x007db150 ?rsqrt_7db150@exe_ae@@YAMM@Z size=30
float __cdecl rsqrt_7db150(float x) {
    return 1.0f / sqrt(x);
}

// FUNCTION: SpinTires.exe 0x007dc070 ?Method@W30_Adj_7dc070@exe_ae@@WCA@AEXXZ size=8
// RELOC: 0x4 REL32 @W30_Callee_7dc0d0@4
extern "C" void __fastcall W30_Callee_7dc0d0(void* self);
struct W30_Adj_7dc070 : W30_AdjBaseA<32>, W30_AdjBaseB<32> {
    void Method();
};
void W30_Adj_7dc070::Method() { W30_Callee_7dc0d0(this); }
W30_Adj_7dc070 g_W30_Adj_7dc070;

// FUNCTION: SpinTires.exe 0x007dc080 ?Method@W30_Adj_7dc080@exe_ae@@W7AEXXZ size=8
// RELOC: 0x4 REL32 @W30_Callee_7dc0d0@4
extern "C" void __fastcall W30_Callee_7dc0d0(void* self);
struct W30_Adj_7dc080 : W30_AdjBaseA<8>, W30_AdjBaseB<8> {
    void Method();
};
void W30_Adj_7dc080::Method() { W30_Callee_7dc0d0(this); }
W30_Adj_7dc080 g_W30_Adj_7dc080;

// FUNCTION: SpinTires.exe 0x007dc090 ?Method@W30_Adj_7dc090@exe_ae@@WCI@AEXXZ size=8
// RELOC: 0x4 REL32 @W30_Callee_7dc0d0@4
extern "C" void __fastcall W30_Callee_7dc0d0(void* self);
struct W30_Adj_7dc090 : W30_AdjBaseA<40>, W30_AdjBaseB<40> {
    void Method();
};
void W30_Adj_7dc090::Method() { W30_Callee_7dc0d0(this); }
W30_Adj_7dc090 g_W30_Adj_7dc090;

// FUNCTION: SpinTires.exe 0x007dc0d0 ?Construct@W30_FlagCtor_7dc0d0@exe_ae@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_7db240@4
// RELOC: 0x10 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
extern "C" void __fastcall FUN_7db240(void* self);
struct W30_FlagCtor_7dc0d0 { u8 m_pad00[4]; u16 m_size; void* Construct(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_FlagCtor_7dc0d0, m_size, 0x04);
void* W30_FlagCtor_7dc0d0::Construct(bool freeBlock) {
    FUN_7db240(this);
    if (freeBlock & 1) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007dc440 ?Method@W30_Adj_7dc440@exe_ae@@W7AEXXZ size=8
// RELOC: 0x4 REL32 @W30_Callee_7dc4d0@4
extern "C" void __fastcall W30_Callee_7dc4d0(void* self);
struct W30_Adj_7dc440 : W30_AdjBaseA<8>, W30_AdjBaseB<8> {
    void Method();
};
void W30_Adj_7dc440::Method() { W30_Callee_7dc4d0(this); }
W30_Adj_7dc440 g_W30_Adj_7dc440;

// FUNCTION: SpinTires.exe 0x007dc450 ?Method@W30_Adj_7dc450@exe_ae@@WCA@AEXXZ size=8
// RELOC: 0x4 REL32 @W30_Callee_7dc4d0@4
extern "C" void __fastcall W30_Callee_7dc4d0(void* self);
struct W30_Adj_7dc450 : W30_AdjBaseA<32>, W30_AdjBaseB<32> {
    void Method();
};
void W30_Adj_7dc450::Method() { W30_Callee_7dc4d0(this); }
W30_Adj_7dc450 g_W30_Adj_7dc450;

// FUNCTION: SpinTires.exe 0x007dc510 ?sqrt_7dc510@exe_ae@@YAMM@Z size=18
float __cdecl sqrt_7dc510(float x) {
    return sqrt(x);
}

// FUNCTION: SpinTires.exe 0x007dc530 ?rsqrt_7dc530@exe_ae@@YAMM@Z size=30
float __cdecl rsqrt_7dc530(float x) {
    return 1.0f / sqrt(x);
}

// FUNCTION: SpinTires.exe 0x007dd1c0 ?Push@W30_PushView_7dd1c0@exe_ae@@QAEPAHPAXPAH@Z size=55
// RELOC: 0x19 REL32 _W30_Callee_597460
struct W30_PushView_7dd1c0 { s32* m_data; int m_size; u32 m_cap; s32* Push(void* alloc, s32* item); };
DECOMP_OFFSET_ASSERT(W30_PushView_7dd1c0, m_size, 0x04);
DECOMP_OFFSET_ASSERT(W30_PushView_7dd1c0, m_cap, 0x08);
s32* W30_PushView_7dd1c0::Push(void* alloc, s32* item) {
    if (m_size == (m_cap & 0x3fffffff))
        W30_Callee_597460(alloc, this, 4);
    s32* dst = &m_data[m_size];
    *dst = *item;
    m_size++;
    return dst;
}

// FUNCTION: SpinTires.exe 0x007dd260 ?Push4@W30_PushView_7dd260@exe_ae@@QAEPAHPAH@Z size=55
// RELOC: 0x19 REL32 _W30_Callee_597460
struct W30_PushView_7dd260 { s32* m_data; int m_size; u32 m_cap; s32* Push4(s32* item); };
DECOMP_OFFSET_ASSERT(W30_PushView_7dd260, m_size, 0x04);
DECOMP_OFFSET_ASSERT(W30_PushView_7dd260, m_cap, 0x08);
s32* W30_PushView_7dd260::Push4(s32* item) {
    if (m_size == (m_cap & 0x3fffffff))
        W30_Callee_597460((void*)0x00c9d034, this, 4);
    s32* dst = &m_data[m_size];
    *dst = *item;
    m_size++;
    return dst;
}

// FUNCTION: SpinTires.exe 0x007dd350 @FUN_7dd350@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_7dd350(W30_GlobVec28* self) { W30_ReleaseGlob4(self); }

// FUNCTION: SpinTires.exe 0x007dd390 @FUN_7dd390@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_7dd390(W30_GlobVec28* self) { W30_ReleaseGlob4(self); }

// FUNCTION: SpinTires.exe 0x007dd3e0 ?Method@W30_Adj_7dd3e0@exe_ae@@WCA@AEXXZ size=8
// RELOC: 0x4 REL32 @W30_Callee_7dd450@4
extern "C" void __fastcall W30_Callee_7dd450(void* self);
struct W30_Adj_7dd3e0 : W30_AdjBaseA<32>, W30_AdjBaseB<32> {
    void Method();
};
void W30_Adj_7dd3e0::Method() { W30_Callee_7dd450(this); }
W30_Adj_7dd3e0 g_W30_Adj_7dd3e0;

// FUNCTION: SpinTires.exe 0x007dd3f0 ?Method@W30_Adj_7dd3f0@exe_ae@@W7AEXXZ size=8
// RELOC: 0x4 REL32 @FUN_7dd450@4
extern "C" void __fastcall FUN_7dd450(void* self);
struct W30_Adj_7dd3f0 : W30_AdjBaseA<8>, W30_AdjBaseB<8> {
    void Method();
};
void W30_Adj_7dd3f0::Method() { FUN_7dd450(this); }
W30_Adj_7dd3f0 g_W30_Adj_7dd3f0;

// FUNCTION: SpinTires.exe 0x007dd400 ?Method@W30_Adj_7dd400@exe_ae@@WCI@AEXXZ size=8
// RELOC: 0x4 REL32 @FUN_7dd450@4
extern "C" void __fastcall FUN_7dd450(void* self);
struct W30_Adj_7dd400 : W30_AdjBaseA<40>, W30_AdjBaseB<40> {
    void Method();
};
void W30_Adj_7dd400::Method() { FUN_7dd450(this); }
W30_Adj_7dd400 g_W30_Adj_7dd400;

// FUNCTION: SpinTires.exe 0x007dd410 ?Method@W30_Adj_7dd410@exe_ae@@WCM@AEXXZ size=8
// RELOC: 0x4 REL32 @FUN_7dd450@4
extern "C" void __fastcall FUN_7dd450(void* self);
struct W30_Adj_7dd410 : W30_AdjBaseA<44>, W30_AdjBaseB<44> {
    void Method();
};
void W30_Adj_7dd410::Method() { FUN_7dd450(this); }
W30_Adj_7dd410 g_W30_Adj_7dd410;

// FUNCTION: SpinTires.exe 0x007dd450 ?Construct@W30_FlagCtor_7dd450@exe_ae@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_7dce80@4
// RELOC: 0x10 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
extern "C" void __fastcall FUN_7dce80(void* self);
struct W30_FlagCtor_7dd450 { u8 m_pad00[4]; u16 m_size; void* Construct(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_FlagCtor_7dd450, m_size, 0x04);
void* W30_FlagCtor_7dd450::Construct(bool freeBlock) {
    FUN_7dce80(this);
    if (freeBlock & 1) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007dd800 ?tls_7dd800@exe_ae@@YAXH@Z size=28
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
struct W30_DispatchVtbl_7dd800 { virtual void slot0(); virtual void slot1(int arg); };
struct W30_TlsDispatch_7dd800 { u8 m_pad[0x2c]; W30_DispatchVtbl_7dd800* m_dispatch; };
DECOMP_OFFSET_ASSERT(W30_TlsDispatch_7dd800, m_dispatch, 0x2c);
void __cdecl tls_7dd800(int arg) {
    W30_TlsDispatch_7dd800* obj = (W30_TlsDispatch_7dd800*)TlsGetValue(g_TlsIdx_00CBA834);
    obj->m_dispatch->slot1(arg);
}

// FUNCTION: SpinTires.exe 0x007dd8b0 ?ConstructVt@W30_CtorVt_7dd8b0@exe_ae@@QAEPAX_N@Z size=50
// RELOC: 0xa DIR32 _g_exe_00bece58
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
struct W30_CtorVt_7dd8b0 { void* m_vt; u16 m_size; void* ConstructVt(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_CtorVt_7dd8b0, m_size, 0x04);
void* W30_CtorVt_7dd8b0::ConstructVt(bool freeBlock) {
    bool doFree = (freeBlock & 1) != 0;
    m_vt = &g_exe_00bece58;
    if (doFree) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007ddc20 ?Find@W30_Search40_7ddc20@exe_ae@@QAEHH@Z size=40
struct W30_Search40_7ddc20 { char m_pad[0x30]; int** m_ptrs; int m_count; int Find(int key); };
DECOMP_OFFSET_ASSERT(W30_Search40_7ddc20, m_ptrs, 0x30);
DECOMP_OFFSET_ASSERT(W30_Search40_7ddc20, m_count, 0x34);
int W30_Search40_7ddc20::Find(int key) {
    int n = m_count;
    int i = 0;
    if (n > 0) {
        int** p = m_ptrs;
        do {
            if (**p == key) { return i; }
            ++i; ++p;
        } while (i < n);
    }
    return -1;
}

// FUNCTION: SpinTires.exe 0x007dea60 ?Push@W30_PushView_7dea60@exe_ae@@QAEPAHPAXPAH@Z size=55
// RELOC: 0x19 REL32 _W30_Callee_597460
struct W30_PushView_7dea60 { s32* m_data; int m_size; u32 m_cap; s32* Push(void* alloc, s32* item); };
DECOMP_OFFSET_ASSERT(W30_PushView_7dea60, m_size, 0x04);
DECOMP_OFFSET_ASSERT(W30_PushView_7dea60, m_cap, 0x08);
s32* W30_PushView_7dea60::Push(void* alloc, s32* item) {
    if (m_size == (m_cap & 0x3fffffff))
        W30_Callee_597460(alloc, this, 4);
    s32* dst = &m_data[m_size];
    *dst = *item;
    m_size++;
    return dst;
}

// FUNCTION: SpinTires.exe 0x007deaa0 ?ConstructVt@W30_CtorVt_7deaa0@exe_ae@@QAEPAX_N@Z size=50
// RELOC: 0xa DIR32 _g_exe_00bece58
// RELOC: 0x11 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
struct W30_CtorVt_7deaa0 { void* m_vt; u16 m_size; void* ConstructVt(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_CtorVt_7deaa0, m_size, 0x04);
void* W30_CtorVt_7deaa0::ConstructVt(bool freeBlock) {
    bool doFree = (freeBlock & 1) != 0;
    m_vt = &g_exe_00bece58;
    if (doFree) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007deb20 ?Push4@W30_PushView_7deb20@exe_ae@@QAEPAHPAH@Z size=55
// RELOC: 0x19 REL32 _W30_Callee_597460
struct W30_PushView_7deb20 { s32* m_data; int m_size; u32 m_cap; s32* Push4(s32* item); };
DECOMP_OFFSET_ASSERT(W30_PushView_7deb20, m_size, 0x04);
DECOMP_OFFSET_ASSERT(W30_PushView_7deb20, m_cap, 0x08);
s32* W30_PushView_7deb20::Push4(s32* item) {
    if (m_size == (m_cap & 0x3fffffff))
        W30_Callee_597460((void*)0x00c9d034, this, 4);
    s32* dst = &m_data[m_size];
    *dst = *item;
    m_size++;
    return dst;
}

// FUNCTION: SpinTires.exe 0x007deb60 @FUN_7deb60@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_7deb60(W30_GlobVec28* self) { W30_ReleaseGlob4(self); }

// FUNCTION: SpinTires.exe 0x007deba0 @FUN_7deba0@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_7deba0(W30_GlobVec28* self) { W30_ReleaseGlob4(self); }

// FUNCTION: SpinTires.exe 0x007debf0 ?Method@W30_Adj_7debf0@exe_ae@@W7AEXXZ size=8
// RELOC: 0x4 REL32 @FUN_7ded30@4
extern "C" void __fastcall FUN_7ded30(void* self);
struct W30_Adj_7debf0 : W30_AdjBaseA<8>, W30_AdjBaseB<8> {
    void Method();
};
void W30_Adj_7debf0::Method() { FUN_7ded30(this); }
W30_Adj_7debf0 g_W30_Adj_7debf0;

// FUNCTION: SpinTires.exe 0x007dec20 ?Method@W30_Adj_7dec20@exe_ae@@WCA@AEXXZ size=8
// RELOC: 0x4 REL32 @FUN_7ded30@4
extern "C" void __fastcall FUN_7ded30(void* self);
struct W30_Adj_7dec20 : W30_AdjBaseA<32>, W30_AdjBaseB<32> {
    void Method();
};
void W30_Adj_7dec20::Method() { FUN_7ded30(this); }
W30_Adj_7dec20 g_W30_Adj_7dec20;

// FUNCTION: SpinTires.exe 0x007ded30 ?Construct@W30_FlagCtor_7ded30@exe_ae@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @W30_Callee_7de970@4
// RELOC: 0x4 REL32 _W30_Callee_7de970
extern "C" void __fastcall W30_Callee_7de970(void* self);
struct W30_FlagCtor_7ded30 { u8 m_pad00[4]; u16 m_size; void* Construct(bool freeBlock); };
DECOMP_OFFSET_ASSERT(W30_FlagCtor_7ded30, m_size, 0x04);
void* W30_FlagCtor_7ded30::Construct(bool freeBlock) {
    W30_Callee_7de970(this);
    if (freeBlock & 1) {
        W30_FreeTlsFlag28(this);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007dfb90 ?Grow@W30_GrowVec_7dfb90@exe_ae@@QAEHPAXH@Z size=49
// RELOC: 0x22 REL32 _W30_Callee_5973d0
struct W30_GrowVec_7dfb90 { u8 m_pad[8]; u32 m_cap; int Grow(void* alloc, int desired); };
DECOMP_OFFSET_ASSERT(W30_GrowVec_7dfb90, m_cap, 0x08);
int W30_GrowVec_7dfb90::Grow(void* alloc, int desired) {
    int cap = (int)(m_cap & 0x3fffffffu);
    if (cap < desired) {
        int next = cap * 2;
        if (desired >= next) {
            next = desired;
        }
        return W30_Callee_5973d0(alloc, this, next, 4);
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x007dfcb0 ?ResizeWith@W30_ResizeVec_7dfcb0@exe_ae@@QAEXPAXH@Z size=53
// RELOC: 0x26 REL32 _W30_Callee_5973d0
struct W30_ResizeVec_7dfcb0 { u8 m_pad[4]; int m_size; u32 m_cap; void ResizeWith(void* alloc, int newSize); };
DECOMP_OFFSET_ASSERT(W30_ResizeVec_7dfcb0, m_size, 0x04);
DECOMP_OFFSET_ASSERT(W30_ResizeVec_7dfcb0, m_cap, 0x08);
void W30_ResizeVec_7dfcb0::ResizeWith(void* alloc, int newSize) {
    int cap = (int)(m_cap & 0x3fffffffu);
    if (cap < newSize) {
        int next = cap * 2;
        if (newSize >= next) {
            next = newSize;
        }
        W30_Callee_5973d0(alloc, this, next, 4);
    }
    m_size = newSize;
}

// FUNCTION: SpinTires.exe 0x007dfd60 @W30_7dfd60@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d02c
// RELOC: 0x28 DIR32 _g_exe_00c9d02c
struct W30_WCont_7dfd60 { void* m_data; int m_count; int m_flags; };
extern "C" void __fastcall W30_7dfd60(W30_WCont_7dfd60* self) {
    self->m_count = 0;
    if (!(self->m_flags & 0x80000000)) {
        ((W30_BufAlloc*)&g_exe_00c9d02c)->Free(self->m_data, (self->m_flags & 0x3fffffff) * 4);
    }
    self->m_data = 0;
    self->m_flags = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x007dfe40 ?Resize@W30_ResizeVec_7dfe40@exe_ae@@QAEXH@Z size=53
// RELOC: 0x26 REL32 _W30_Callee_5973d0
struct W30_ResizeVec_7dfe40 { u8 m_pad[4]; int m_size; u32 m_cap; void Resize(int newSize); };
DECOMP_OFFSET_ASSERT(W30_ResizeVec_7dfe40, m_size, 0x04);
DECOMP_OFFSET_ASSERT(W30_ResizeVec_7dfe40, m_cap, 0x08);
void W30_ResizeVec_7dfe40::Resize(int newSize) {
    int cap = (int)(m_cap & 0x3fffffffu);
    if (cap < newSize) {
        int next = cap * 2;
        if (newSize >= next) {
            next = newSize;
        }
        W30_Callee_5973d0((void*)0x00c9d034, this, next, 4);
    }
    m_size = newSize;
}

// FUNCTION: SpinTires.exe 0x007dff70 @W30_7dff70@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d02c
// RELOC: 0x28 DIR32 _g_exe_00c9d02c
struct W30_WCont_7dff70 { void* m_data; int m_count; int m_flags; };
extern "C" void __fastcall W30_7dff70(W30_WCont_7dff70* self) {
    self->m_count = 0;
    if (!(self->m_flags & 0x80000000)) {
        ((W30_BufAlloc*)&g_exe_00c9d02c)->Free(self->m_data, (self->m_flags & 0x3fffffff) * 4);
    }
    self->m_data = 0;
    self->m_flags = 0x80000000;
}

// ---------------------------------------------------------------------------
// Wave 30 skipped candidates (no 100.0% MATCH source; wall class + first
// differing instruction against the twin template / compiled shape):
//   0x007c11d0 (105B, twin of 0x007e27f0) [inline/call-set (REL32 callee divergence)]: 0x007c121e: calll	0x5a25a0 <.text+0x1a15a0>
//   0x007c1240 (143B, twin of 0x007e2860) [inline/call-set (REL32 callee divergence)]: 0x007c128e: calll	0x5a27d0 <.text+0x1a17d0>
//   0x007c5ee0 ( 48B, twin of 0x0090f860) [inline/call-set (REL32 callee divergence)]: 0x007c5ef8: calll	0x597460 <.text+0x196460>
//   0x007c6090 ( 23B, twin of 0x008dc1f0) [LTCG-ABI]: call _W30_Callee_7c5f10 (callee-clean stack with cdecl decoration; cl.exe emits add esp,0xc)
//   0x007c6290 (141B, twin of 0x00871280) [inline/call-set (REL32 callee divergence)]: 0x007c62dc: calll	0x5a27d0 <.text+0x1a17d0>
//   0x007c63c0 ( 71B, twin of 0x007ef890) [inline/call-set (REL32 callee divergence)]: no raw-byte difference from template (unrecovered template source)
//   0x007c9b00 ( 69B, twin of 0x00799040) [inline/call-set (REL32 callee divergence)]: 0x007c9b2c: calll	0x5973d0 <.text+0x1963d0>
//   0x007c9c30 ( 69B, twin of 0x00799300) [inline/call-set (REL32 callee divergence)]: 0x007c9c5c: calll	0x5973d0 <.text+0x1963d0>
//   0x007ce2b0 ( 50B, twin of 0x0077b970) [inline/call-set (REL32 callee divergence)]: 0x007ce2b3: calll	0x7ce230 <.text+0x3cd230>
//   0x007d03b0 ( 42B, twin of 0x0078ede0) [inline/call-set (REL32 callee divergence)]: 0x007d03ca: calll	0x5973d0 <.text+0x1963d0>
//   0x007d2320 ( 41B, twin of 0x0065f9c0) [inline/call-set (REL32 callee divergence)]: no raw-byte difference from template (unrecovered template source)
//   0x007d34d0 ( 24B, twin of 0x0059def0) [inline/call-set (REL32 callee divergence)]: 0x007d34d9: calll	0x7d33e0 <.text+0x3d23e0>
//   0x007d3d80 ( 49B, twin of 0x00709f60) [inline/call-set (REL32 callee divergence)]: no raw-byte difference from template (unrecovered template source)
//   0x007d8f00 ( 53B, twin of 0x0065a740) [inline/call-set (REL32 callee divergence)]: 0x007d8f25: calll	0x5973d0 <.text+0x1963d0>
//   0x007d8ff0 ( 53B, twin of 0x0065a8c0) [inline/call-set (REL32 callee divergence)]: 0x007d9015: calll	0x5973d0 <.text+0x1963d0>
//   0x007d9ba0 ( 56B, twin of 0x007e6ae0) [inline/call-set (REL32 callee divergence)]: 0x007d9bc8: calll	0x7d9a00 <.text+0x3d8a00>
//   0x007d9f80 (105B, twin of 0x007e27f0) [inline/call-set (REL32 callee divergence)]: 0x007d9fce: calll	0x5a25a0 <.text+0x1a15a0>
//   0x007d9ff0 (143B, twin of 0x007e2860) [inline/call-set (REL32 callee divergence)]: 0x007da03e: calll	0x5a27d0 <.text+0x1a17d0>
//   0x007db170 ( 38B, twin of 0x007e4b70) [register/schedule + LTCG-ABI]: lea eax, [ecx+0x8] (target) vs add ecx,0x8 / mov ecx,[esp+0x4] (cl.exe); callee-clean cdecl-decorated call to 0x00753430
//   0x007db1a0 ( 38B, twin of 0x007e4b70) [register/schedule + LTCG-ABI]: lea eax, [ecx+0x8] (target) vs add ecx,0x8 / mov ecx,[esp+0x4] (cl.exe); callee-clean cdecl-decorated call to 0x00753430
//   0x007dc4d0 ( 49B, twin of 0x007e87a0) [inline/call-set (REL32 callee divergence)]: no raw-byte difference from template (unrecovered template source)
//   0x007dcf30 ( 56B, twin of 0x007e1da0) [inline/call-set (REL32 callee divergence)]: 0x007dcf58: calll	0x7dce20 <.text+0x3dbe20>
//   0x007de6a0 ( 56B, twin of 0x007e4430) [inline/call-set (REL32 callee divergence)]: 0x007de6c8: calll	0x7ddfb0 <.text+0x3dcfb0>
//   0x007de860 ( 49B, twin of 0x007e0900) [inline/call-set (REL32 callee divergence)]: no raw-byte difference from template (unrecovered template source)
//   0x007de8a0 (  8B, twin of 0x007e0940) [LTCG-ABI (adjustor)]: add ecx,0xe0; jmp rel32 (positive this-adjustment cannot be expressed via standard MI base layout)
//   0x007dea00 ( 32B, twin of 0x007e1030) [inline/call-set (REL32 callee divergence)]: 0x007dea0b: calll	0x7ddc20 <.text+0x3dcc20>
//   0x007dec80 ( 63B, twin of 0x0078f730) [inline/call-set (REL32 callee divergence)]: no raw-byte difference from template (unrecovered template source)
//   0x007dedb0 ( 38B, twin of 0x007e4b70) [register/schedule + LTCG-ABI]: lea eax, [ecx+0x8] (target) vs add ecx,0x8 / mov ecx,[esp+0x4] (cl.exe); callee-clean cdecl-decorated call to 0x00753430
//   0x007dede0 ( 38B, twin of 0x007e4b70) [register/schedule + LTCG-ABI]: lea eax, [ecx+0x8] (target) vs add ecx,0x8 / mov ecx,[esp+0x4] (cl.exe); callee-clean cdecl-decorated call to 0x00753430
//   0x007df890 ( 56B, twin of 0x007e3990) [inline/call-set (REL32 callee divergence)]: 0x007df8b8: calll	0x7dee10 <.text+0x3dde10>
//   0x007dfb50 ( 49B, twin of 0x0065fc40) [inline/call-set (REL32 callee divergence)]: 0x007dfb71: calll	0x5973d0 <.text+0x1963d0>
//   0x007dfc70 ( 53B, twin of 0x00707120) [inline/call-set (REL32 callee divergence)]: 0x007dfc95: calll	0x5973d0 <.text+0x1963d0>
//   0x007dfe80 ( 53B, twin of 0x008f7940) [inline/call-set (REL32 callee divergence)]: 0x007dfea5: calll	0x5973d0 <.text+0x1963d0>
// ---------------------------------------------------------------------------
// === W30 HARVEST END ===

} // namespace exe_ae

// ---------------------------------------------------------------------------
// === WAVE 31 TWIN HARVEST (exe_ae) ===
// 0x007c6220 (106B) is a standalone twin of 0x00871210 (Span5::Init), with
// TLS index 0x00cba834 and backing-store allocator 0x005a25a0 pinned from the
// target instruction stream.
// ---------------------------------------------------------------------------

#include "exe/exe_aj.h"

namespace w31ae {

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

struct InitSpan5 {
    void* m_data; // +0x00
    u32 m_04;     // +0x04
    s32 m_size;   // +0x08
    void* m_0C;   // +0x0C
    u32 m_cap;    // +0x10

    InitSpan5* Init(u32 count);
};
DECOMP_SIZE_ASSERT(InitSpan5, 0x14);

struct Arena005a25a0 { void* Allocate(u32 size); };

// FUNCTION: SpinTires.exe 0x007c6220 ?Init@InitSpan5@w31ae@@QAEPAU12@I@Z size=106
// RELOC: 0x1e DIR32 _g_AJ_TlsIndex
// RELOC: 0x26 DIR32 __imp__TlsGetValue@4
// RELOC: 0x50 REL32 ?Allocate@Arena005a25a0@w31ae@@QAEPAXI@Z
InitSpan5* InitSpan5::Init(u32 count) {
    m_data = 0;
    m_04 = 0;
    m_size = 0x80000000;
    m_cap = count;
    void* p = 0;
    if (count != 0) {
        exe_aj::TlsHeap* h = (exe_aj::TlsHeap*) TlsGetValue(exe_aj::g_AJ_TlsIndex);
        u32 n = (count * 16 + 0x7f) & ~0x7f;
        u8* old = (u8*) h->m_bump;
        u8* end = old + n;
        if ((s32) n > h->m_limit || (u32) end > h->m_end) {
            p = ((Arena005a25a0*)h)->Allocate(n);
        } else {
            h->m_bump = (u32) end;
            p = old;
        }
    }
    m_size = count | 0x80000000;
    m_data = p;
    m_0C = p;
    return this;
}

} // namespace w31ae

// Wave 31: all other scan2 twin candidates in 0x007c..0x007d remain the W30-
// documented skips (LTCG-ABI / register-schedule / REL32 callee divergence);
// only 0x007c6220 was a new standalone 100.0% MATCH harvest.

// Tagged buffer release with vtable reset (69 B, twin of 0x005caee0).
// FUNCTION: SpinTires.exe 0x007c61d0 ?Release@?$TaggedBufVecVt@$00@exe_o@@QAEXXZ size=69
namespace exe_o {
template <> void TaggedBufVecVt<1>::Release() {
    u32 cap = m_cap;
    m_size = 0;
    if ((cap & 0x80000000u) == 0) {
        AllocVtblO* vt = *(AllocVtblO**)&g_O_alloc0;
        vt->m_free(&g_O_alloc0, m_data, (cap & 0x3fffffffu) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000u;
    m_vt = (void*)0x00bece58;
}
} // namespace exe_o

// Item-array destruction loop (38 B).
extern "C" void __fastcall FUN_00655f50(void*);
// FUNCTION: SpinTires.exe 0x007df980 _Destroy_7df980 size=38
// RELOC: 0x17 REL32 @FUN_00655f50@4
extern "C" void __cdecl Destroy_7df980(W38Item<0x80>* p, int n) { W38_DESTROY_ITEMS(FUN_00655f50); }

// Embedded subobject initialization (28 B).
namespace exe_ae { struct SubInitAE { SubInitAE* getA(int arg); }; }
// FUNCTION: SpinTires.exe 0x007caae0 _Destroy_7caae0 size=28
// RELOC: 0x17 REL32 ?getA@SubInitAE@exe_ae@@QAEPAU12@H@Z
extern "C" void __cdecl Destroy_7caae0(W38_CtorObj* p, int arg) { W38_DESTROY_OBJ_BODY(0x00c09500, 0x20, exe_ae::SubInitAE, getA); }

// TLS get + thiscall helper + 8-byte advance (56 B).
namespace w38ae {
extern "C" unsigned long g_TlsIdx_cba834;
struct TLSWord { u8 m_pad[4]; u16 m_word; };
DECOMP_OFFSET_ASSERT(TLSWord, m_word, 0x04);
struct TLSOwner { virtual void Pad0(); virtual TLSWord* Get(u16 v); };
struct TLSBlock { u8 m_pad[0x2c]; TLSOwner* m_owner; };
DECOMP_OFFSET_ASSERT(TLSBlock, m_owner, 0x2c);
template <int Size, typename C>
__forceinline void* __cdecl TlsGetCall(int arg) {
    TLSBlock* tls = (TLSBlock*)TlsGetValue(g_TlsIdx_cba834);
    TLSWord* p = tls->m_owner->Get((u16)Size);
    p->m_word = (u16)Size;
    void* q = ((C*)p)->F(arg);
    return q ? (char*)q + 8 : 0;
}
}
// FUNCTION: SpinTires.exe 0x007da390 ?TlsGetCall_7da390@@YAPAXH@Z size=56
// RELOC: 0x01 DIR32 _g_TlsIdx_cba834
// RELOC: 0x08 DIR32 __imp__TlsGetValue@4
// RELOC: 0x29 REL32 ?F@S_Call_7da110@exe_ae@@QAEPAXH@Z
void* __cdecl TlsGetCall_7da390(int arg) { return w38ae::TlsGetCall<0x30, S_Call_7da110>(arg); }
// FUNCTION: SpinTires.exe 0x007db2a0 ?TlsGetCall_7db2a0@@YAPAXH@Z size=56
// RELOC: 0x01 DIR32 _g_TlsIdx_cba834
// RELOC: 0x08 DIR32 __imp__TlsGetValue@4
// RELOC: 0x29 REL32 ?F@S_Call_7db1d0@exe_ae@@QAEPAXH@Z
void* __cdecl TlsGetCall_7db2a0(int arg) { return w38ae::TlsGetCall<0x2c, S_Call_7db1d0>(arg); }

// Wave 39 skip: 0x007b81e0 (34 B, tpl 0x004c35f0) -- register/schedule wall;
// first differing instruction at +0x0c: target `movl 0x2c(%eax),%ecx` vs
// base `movl 0x2c(%eax),%edx`, and the `flags << 3` lowering is
// `add eax,eax` x3 (target) vs `leal (,%eax,8)+<vtable>` (base).
