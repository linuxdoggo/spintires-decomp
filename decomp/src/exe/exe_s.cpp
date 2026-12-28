#include "exe/exe_s.h"
#include <math.h>

// ---------------------------------------------------------------------------
// SpinTires.exe 0x00640000..0x0065ffff leaf helpers (unit exe/exe_s).
// Data references are pinned with explicit // RELOC: lines (the exe has no
// .reloc section).
// ---------------------------------------------------------------------------

// Float scale applied when converting a byte lane to float (0xc56e78).
extern "C" double g_S_FloatScale;  // SpinTires.exe 0x00c56e78

namespace exe_s {

// ---------------------------------------------------------------------------
// (first, count) containers.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00644d70 ?Remove@S44d70@exe_s@@QAEXH@Z size=10
void S44d70::Remove(int n) {
    m_count -= n;
}

// FUNCTION: SpinTires.exe 0x00644640 ?At@S44640@exe_s@@QBEPAHH@Z size=12
int* S44640::At(int index) const {
    return &m_first[index];
}

// FUNCTION: SpinTires.exe 0x00644690 ?Back@S44690@exe_s@@QBEPAHXZ size=10
int* S44690::Back() const {
    return &m_first[m_count - 1];
}

// FUNCTION: SpinTires.exe 0x00649d60 ?At@S49d60@exe_s@@QBEPAHH@Z size=12
int* S49d60::At(int index) const {
    return &m_first[index];
}

// FUNCTION: SpinTires.exe 0x00649d80 ?Find@S49d80@exe_s@@QBEHPBHHH@Z size=51
int S49d80::Find(const int* value, int start, int end) const {
    if (end < 0) {
        end = m_count;
    }
    int i = start;
    if (i < end) {
        int v = *value;
        const int* p = &m_first[i];
        do {
            if (*p == v) {
                return i;
            }
            ++i;
            ++p;
        } while (i < end);
    }
    return -1;
}

// FUNCTION: SpinTires.exe 0x00649e60 ?RemoveAt@S49e60@exe_s@@QAEXH@Z size=25
void S49e60::RemoveAt(int index) {
    --m_count;
    if (m_count != index) {
        m_first[index] = m_first[m_count];
    }
}

// ---------------------------------------------------------------------------
// Count resets.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00644780 ?Clear@S44780@exe_s@@QAEXXZ size=8
void S44780::Clear() {
    m_count = 0;
}

// FUNCTION: SpinTires.exe 0x006447b0 ?Clear@S447b0@exe_s@@QAEXXZ size=8
void S447b0::Clear() {
    m_count = 0;
}

// FUNCTION: SpinTires.exe 0x00647110 ?Clear@S47110@exe_s@@QAEXXZ size=8
void S47110::Clear() {
    m_count = 0;
}

// FUNCTION: SpinTires.exe 0x00649e50 ?Clear@S49e50@exe_s@@QAEXXZ size=8
void S49e50::Clear() {
    m_count = 0;
}

// FUNCTION: SpinTires.exe 0x0064bbe0 ?Clear@S4bbe0@exe_s@@QAEXXZ size=8
void S4bbe0::Clear() {
    m_count = 0;
}

// FUNCTION: SpinTires.exe 0x0064fb80 ?Clear@S4fb80@exe_s@@QAEXXZ size=8
void S4fb80::Clear() {
    m_count = 0;
}

// FUNCTION: SpinTires.exe 0x00651a70 ?Clear@S51a70@exe_s@@QAEXXZ size=8
void S51a70::Clear() {
    m_count = 0;
}

// FUNCTION: SpinTires.exe 0x006528c0 ?Clear@S528c0@exe_s@@QAEXXZ size=8
void S528c0::Clear() {
    m_count = 0;
}

// FUNCTION: SpinTires.exe 0x00652f70 ?Clear@S52f70@exe_s@@QAEXXZ size=8
void S52f70::Clear() {
    m_count = 0;
}

// FUNCTION: SpinTires.exe 0x006593a0 ?Clear@S593a0@exe_s@@QAEXXZ size=8
void S593a0::Clear() {
    m_count = 0;
}

// FUNCTION: SpinTires.exe 0x0065a3e0 ?Clear@S5a3e0@exe_s@@QAEXXZ size=8
void S5a3e0::Clear() {
    m_count = 0;
}

// FUNCTION: SpinTires.exe 0x0065a3f0 ?Clear@S5a3f0@exe_s@@QAEXXZ size=8
void S5a3f0::Clear() {
    m_count = 0;
}

// FUNCTION: SpinTires.exe 0x0065a400 ?Clear@S5a400@exe_s@@QAEXXZ size=8
void S5a400::Clear() {
    m_count = 0;
}

// FUNCTION: SpinTires.exe 0x0065a410 ?Clear@S5a410@exe_s@@QAEXXZ size=8
void S5a410::Clear() {
    m_count = 0;
}

// FUNCTION: SpinTires.exe 0x0064d810 ?Clear@S4d810@exe_s@@QAEXXZ size=8
void S4d810::Clear() {
    m_count = 0;
}

// ---------------------------------------------------------------------------
// Capacity getters (strip the 0x80000000 flag bit).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00644720 ?Capacity@S44720@exe_s@@QBEHXZ size=9
int S44720::Capacity() const {
    return m_cap & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x00644770 ?Capacity@S44770@exe_s@@QBEHXZ size=9
int S44770::Capacity() const {
    return m_cap & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x00649dc0 ?Capacity@S49dc0@exe_s@@QBEHXZ size=9
int S49dc0::Capacity() const {
    return m_cap & 0x3fffffff;
}

// ---------------------------------------------------------------------------
// (first, last, capacity) constructors.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00640570 ??0S40570@exe_s@@QAE@XZ size=20
S40570::S40570()
    : m_a(0), m_b(0), m_c(0x80000000), m_d(0) {}

// FUNCTION: SpinTires.exe 0x00640630 ??0S40630@exe_s@@QAE@XZ size=20
S40630::S40630()
    : m_a(0), m_b(0), m_c(0x80000000), m_d(0) {}

// FUNCTION: SpinTires.exe 0x006446b0 ??0S446b0@exe_s@@QAE@PAH0H@Z size=31
S446b0::S446b0(int* first, int* last, int cap)
    : m_first(first), m_last(last), m_cap(cap | 0x80000000) {}

// FUNCTION: SpinTires.exe 0x00644dc0 ??0S44dc0@exe_s@@QAE@PAH0H@Z size=31
S44dc0::S44dc0(int* first, int* last, int cap)
    : m_first(first), m_last(last), m_cap(cap | 0x80000000) {}

// FUNCTION: SpinTires.exe 0x00645190 ?Get@S45190@exe_s@@QBEPA_NPA_N@Z size=12
bool* S45190::Get(bool* out) const {
    *out = m_flag;
    return out;
}

// FUNCTION: SpinTires.exe 0x006450f0 ??0S450f0@exe_s@@QAE@H@Z size=24
S450f0::S450f0(int n)
    : m_first(m_buf), m_last(n), m_cap(0x80000008) {}

// FUNCTION: SpinTires.exe 0x006451a0 ?Get@S451a0@exe_s@@QAEPAHXZ size=4
int* S451a0::Get() {
    return &m_field;
}

// FUNCTION: SpinTires.exe 0x006451b0 ?Get@S451b0@exe_s@@QAEPAHXZ size=4
int* S451b0::Get() {
    return &m_field;
}

// FUNCTION: SpinTires.exe 0x006451d0 ?Set@S451d0@exe_s@@QAEX_N@Z size=10
void S451d0::Set(bool v) {
    m_flag = v;
}

// FUNCTION: SpinTires.exe 0x00649d30 ??0S49d30@exe_s@@QAE@XZ size=23
S49d30::S49d30()
    : m_first(0), m_last(0), m_cap(0x80000000) {}

// FUNCTION: SpinTires.exe 0x00649e30 ??0S49e30@exe_s@@QAE@XZ size=23
S49e30::S49e30()
    : m_first(0), m_last(0), m_cap(0x80000000) {}

// FUNCTION: SpinTires.exe 0x00644660 ??0S644660@exe_s@@QAE@XZ size=23
S644660::S644660()
    : m_first(0), m_last(0), m_cap(0x80000000) {}

// FUNCTION: SpinTires.exe 0x00644d50 ??0S644d50@exe_s@@QAE@XZ size=23
S644d50::S644d50()
    : m_first(0), m_last(0), m_cap(0x80000000) {}

// FUNCTION: SpinTires.exe 0x00646670 ??0S646670@exe_s@@QAE@XZ size=23
S646670::S646670()
    : m_first(0), m_last(0), m_cap(0x80000000) {}

// FUNCTION: SpinTires.exe 0x00646700 ??0S646700@exe_s@@QAE@XZ size=23
S646700::S646700()
    : m_first(0), m_last(0), m_cap(0x80000000) {}

// FUNCTION: SpinTires.exe 0x00646750 ??0S646750@exe_s@@QAE@XZ size=23
S646750::S646750()
    : m_first(0), m_last(0), m_cap(0x80000000) {}

// FUNCTION: SpinTires.exe 0x006467e0 ??0S6467e0@exe_s@@QAE@XZ size=23
S6467e0::S6467e0()
    : m_first(0), m_last(0), m_cap(0x80000000) {}

// FUNCTION: SpinTires.exe 0x00646810 ??0S646810@exe_s@@QAE@XZ size=23
S646810::S646810()
    : m_first(0), m_last(0), m_cap(0x80000000) {}

// FUNCTION: SpinTires.exe 0x00646c90 ??0S646c90@exe_s@@QAE@XZ size=23
S646c90::S646c90()
    : m_first(0), m_last(0), m_cap(0x80000000) {}

// FUNCTION: SpinTires.exe 0x00646cb0 ??0S646cb0@exe_s@@QAE@XZ size=23
S646cb0::S646cb0()
    : m_first(0), m_last(0), m_cap(0x80000000) {}

// FUNCTION: SpinTires.exe 0x00646cd0 ??0S646cd0@exe_s@@QAE@XZ size=23
S646cd0::S646cd0()
    : m_first(0), m_last(0), m_cap(0x80000000) {}

// FUNCTION: SpinTires.exe 0x00646cf0 ??0S646cf0@exe_s@@QAE@XZ size=23
S646cf0::S646cf0()
    : m_first(0), m_last(0), m_cap(0x80000000) {}

// FUNCTION: SpinTires.exe 0x00646d10 ??0S646d10@exe_s@@QAE@XZ size=23
S646d10::S646d10()
    : m_first(0), m_last(0), m_cap(0x80000000) {}

// FUNCTION: SpinTires.exe 0x00646d30 ??0S646d30@exe_s@@QAE@XZ size=23
S646d30::S646d30()
    : m_first(0), m_last(0), m_cap(0x80000000) {}

// FUNCTION: SpinTires.exe 0x0064a1b0 ??0S64a1b0@exe_s@@QAE@XZ size=23
S64a1b0::S64a1b0()
    : m_first(0), m_last(0), m_cap(0x80000000) {}

// FUNCTION: SpinTires.exe 0x0064a680 ??0S64a680@exe_s@@QAE@XZ size=23
S64a680::S64a680()
    : m_first(0), m_last(0), m_cap(0x80000000) {}

// FUNCTION: SpinTires.exe 0x0064fa50 ??0S64fa50@exe_s@@QAE@XZ size=23
S64fa50::S64fa50()
    : m_first(0), m_last(0), m_cap(0x80000000) {}

// FUNCTION: SpinTires.exe 0x0064fab0 ??0S64fab0@exe_s@@QAE@XZ size=23
S64fab0::S64fab0()
    : m_first(0), m_last(0), m_cap(0x80000000) {}

// FUNCTION: SpinTires.exe 0x0064fbe0 ??0S64fbe0@exe_s@@QAE@XZ size=23
S64fbe0::S64fbe0()
    : m_first(0), m_last(0), m_cap(0x80000000) {}

// FUNCTION: SpinTires.exe 0x0064fc50 ??0S64fc50@exe_s@@QAE@XZ size=23
S64fc50::S64fc50()
    : m_first(0), m_last(0), m_cap(0x80000000) {}

// FUNCTION: SpinTires.exe 0x00652780 ??0S652780@exe_s@@QAE@XZ size=23
S652780::S652780()
    : m_first(0), m_last(0), m_cap(0x80000000) {}

// FUNCTION: SpinTires.exe 0x00652800 ??0S652800@exe_s@@QAE@XZ size=23
S652800::S652800()
    : m_first(0), m_last(0), m_cap(0x80000000) {}

// FUNCTION: SpinTires.exe 0x00652970 ??0S652970@exe_s@@QAE@XZ size=23
S652970::S652970()
    : m_first(0), m_last(0), m_cap(0x80000000) {}

// FUNCTION: SpinTires.exe 0x00652cb0 ??0S652cb0@exe_s@@QAE@XZ size=23
S652cb0::S652cb0()
    : m_first(0), m_last(0), m_cap(0x80000000) {}

// FUNCTION: SpinTires.exe 0x00652e10 ??0S652e10@exe_s@@QAE@XZ size=23
S652e10::S652e10()
    : m_first(0), m_last(0), m_cap(0x80000000) {}

// FUNCTION: SpinTires.exe 0x00652e70 ??0S652e70@exe_s@@QAE@XZ size=23
S652e70::S652e70()
    : m_first(0), m_last(0), m_cap(0x80000000) {}

// FUNCTION: SpinTires.exe 0x006590c0 ??0S6590c0@exe_s@@QAE@XZ size=23
S6590c0::S6590c0()
    : m_first(0), m_last(0), m_cap(0x80000000) {}

// FUNCTION: SpinTires.exe 0x00659110 ??0S659110@exe_s@@QAE@XZ size=23
S659110::S659110()
    : m_first(0), m_last(0), m_cap(0x80000000) {}

// FUNCTION: SpinTires.exe 0x00659170 ??0S659170@exe_s@@QAE@XZ size=23
S659170::S659170()
    : m_first(0), m_last(0), m_cap(0x80000000) {}

// FUNCTION: SpinTires.exe 0x006591a0 ??0S6591a0@exe_s@@QAE@XZ size=23
S6591a0::S6591a0()
    : m_first(0), m_last(0), m_cap(0x80000000) {}

// FUNCTION: SpinTires.exe 0x006591d0 ??0S6591d0@exe_s@@QAE@XZ size=23
S6591d0::S6591d0()
    : m_first(0), m_last(0), m_cap(0x80000000) {}

// FUNCTION: SpinTires.exe 0x0065a340 ??0S65a340@exe_s@@QAE@XZ size=23
S65a340::S65a340()
    : m_first(0), m_last(0), m_cap(0x80000000) {}

// FUNCTION: SpinTires.exe 0x0065a360 ??0S65a360@exe_s@@QAE@XZ size=23
S65a360::S65a360()
    : m_first(0), m_last(0), m_cap(0x80000000) {}

// FUNCTION: SpinTires.exe 0x0065a380 ??0S65a380@exe_s@@QAE@XZ size=23
S65a380::S65a380()
    : m_first(0), m_last(0), m_cap(0x80000000) {}

// FUNCTION: SpinTires.exe 0x0065a3a0 ??0S65a3a0@exe_s@@QAE@XZ size=23
S65a3a0::S65a3a0()
    : m_first(0), m_last(0), m_cap(0x80000000) {}

// FUNCTION: SpinTires.exe 0x0065a3c0 ??0S65a3c0@exe_s@@QAE@XZ size=23
S65a3c0::S65a3c0()
    : m_first(0), m_last(0), m_cap(0x80000000) {}

// FUNCTION: SpinTires.exe 0x0065f8f0 ??0S65f8f0@exe_s@@QAE@XZ size=23
S65f8f0::S65f8f0()
    : m_first(0), m_last(0), m_cap(0x80000000) {}

// FUNCTION: SpinTires.exe 0x0065f940 ??0S65f940@exe_s@@QAE@XZ size=23
S65f940::S65f940()
    : m_first(0), m_last(0), m_cap(0x80000000) {}

// FUNCTION: SpinTires.exe 0x0065f9f0 ??0S65f9f0@exe_s@@QAE@XZ size=23
S65f9f0::S65f9f0()
    : m_first(0), m_last(0), m_cap(0x80000000) {}

// FUNCTION: SpinTires.exe 0x0065fa50 ??0S65fa50@exe_s@@QAE@XZ size=23
S65fa50::S65fa50()
    : m_first(0), m_last(0), m_cap(0x80000000) {}

// FUNCTION: SpinTires.exe 0x0065fd10 ??0S65fd10@exe_s@@QAE@XZ size=23
S65fd10::S65fd10()
    : m_first(0), m_last(0), m_cap(0x80000000) {}

// FUNCTION: SpinTires.exe 0x0065fd70 ??0S65fd70@exe_s@@QAE@XZ size=23
S65fd70::S65fd70()
    : m_first(0), m_last(0), m_cap(0x80000000) {}

// FUNCTION: SpinTires.exe 0x0064fdb0 ??0S64fdb0@exe_s@@QAE@XZ size=23
S64fdb0::S64fdb0()
    : m_first(0), m_last(0), m_cap(-1) {}

// FUNCTION: SpinTires.exe 0x00652b30 ??0S652b30@exe_s@@QAE@XZ size=23
S652b30::S652b30()
    : m_first(0), m_last(0), m_cap(-1) {}

// FUNCTION: SpinTires.exe 0x00652fc0 ??0S652fc0@exe_s@@QAE@XZ size=23
S652fc0::S652fc0()
    : m_first(0), m_last(0), m_cap(-1) {}

// FUNCTION: SpinTires.exe 0x00646890 ?Capacity@S646890@exe_s@@QBEHXZ size=9
int S646890::Capacity() const {
    return m_cap & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x006468e0 ?Capacity@S6468e0@exe_s@@QBEHXZ size=9
int S6468e0::Capacity() const {
    return m_cap & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x00646960 ?Capacity@S646960@exe_s@@QBEHXZ size=9
int S646960::Capacity() const {
    return m_cap & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x00646a70 ?Capacity@S646a70@exe_s@@QBEHXZ size=9
int S646a70::Capacity() const {
    return m_cap & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x0064a210 ?Capacity@S64a210@exe_s@@QBEHXZ size=9
int S64a210::Capacity() const {
    return m_cap & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x0064bbd0 ?Capacity@S64bbd0@exe_s@@QBEHXZ size=9
int S64bbd0::Capacity() const {
    return m_cap & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x0064fae0 ?Capacity@S64fae0@exe_s@@QBEHXZ size=9
int S64fae0::Capacity() const {
    return m_cap & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x00651a20 ?Capacity@S651a20@exe_s@@QBEHXZ size=9
int S651a20::Capacity() const {
    return m_cap & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x006527d0 ?Capacity@S6527d0@exe_s@@QBEHXZ size=9
int S6527d0::Capacity() const {
    return m_cap & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x00652d80 ?Capacity@S652d80@exe_s@@QBEHXZ size=9
int S652d80::Capacity() const {
    return m_cap & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x00659260 ?Capacity@S659260@exe_s@@QBEHXZ size=9
int S659260::Capacity() const {
    return m_cap & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x00659280 ?Capacity@S659280@exe_s@@QBEHXZ size=9
int S659280::Capacity() const {
    return m_cap & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x006592a0 ?Capacity@S6592a0@exe_s@@QBEHXZ size=9
int S6592a0::Capacity() const {
    return m_cap & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x00659360 ?Capacity@S659360@exe_s@@QBEHXZ size=9
int S659360::Capacity() const {
    return m_cap & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x00659390 ?Capacity@S659390@exe_s@@QBEHXZ size=9
int S659390::Capacity() const {
    return m_cap & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x0065faa0 ?Capacity@S65faa0@exe_s@@QBEHXZ size=9
int S65faa0::Capacity() const {
    return m_cap & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x0065fc30 ?Capacity@S65fc30@exe_s@@QBEHXZ size=9
int S65fc30::Capacity() const {
    return m_cap & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x0065fdb0 ?Capacity@S65fdb0@exe_s@@QBEHXZ size=9
int S65fdb0::Capacity() const {
    return m_cap & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x0065fe60 ?Capacity@S65fe60@exe_s@@QBEHXZ size=9
int S65fe60::Capacity() const {
    return m_cap & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x0065fff0 ?Capacity@S65fff0@exe_s@@QBEHXZ size=9
int S65fff0::Capacity() const {
    return m_cap & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x00646a10 ?Clear@S646a10@exe_s@@QAEXXZ size=8
void S646a10::Clear() {
    m_count = 0;
}

// FUNCTION: SpinTires.exe 0x00646a40 ?Clear@S646a40@exe_s@@QAEXXZ size=8
void S646a40::Clear() {
    m_count = 0;
}

// FUNCTION: SpinTires.exe 0x00646780 ?At@S646780@exe_s@@QBEPAHH@Z size=12
int* S646780::At(int index) const {
    return &m_first[index];
}

// FUNCTION: SpinTires.exe 0x00646840 ?At@S646840@exe_s@@QBEPAHH@Z size=12
int* S646840::At(int index) const {
    return &m_first[index];
}

// FUNCTION: SpinTires.exe 0x0064baa0 ?At@S64baa0@exe_s@@QBEPAHH@Z size=12
int* S64baa0::At(int index) const {
    return &m_first[index];
}

// FUNCTION: SpinTires.exe 0x0064fad0 ?At@S64fad0@exe_s@@QBEPAHH@Z size=12
int* S64fad0::At(int index) const {
    return &m_first[index];
}

// FUNCTION: SpinTires.exe 0x006519c0 ?At@S6519c0@exe_s@@QBEPAHH@Z size=12
int* S6519c0::At(int index) const {
    return &m_first[index];
}

// FUNCTION: SpinTires.exe 0x00652760 ?At@S652760@exe_s@@QBEPAHH@Z size=12
int* S652760::At(int index) const {
    return &m_first[index];
}

// FUNCTION: SpinTires.exe 0x0065fa80 ?At@S65fa80@exe_s@@QBEPAHH@Z size=12
int* S65fa80::At(int index) const {
    return &m_first[index];
}

// FUNCTION: SpinTires.exe 0x0065fd40 ?At@S65fd40@exe_s@@QBEPAHH@Z size=12
int* S65fd40::At(int index) const {
    return &m_first[index];
}

// FUNCTION: SpinTires.exe 0x006466a0 ?At@S6466a0@exe_s@@QBEPANH@Z size=12
double* S6466a0::At(int index) const {
    return &m_first[index];
}

// FUNCTION: SpinTires.exe 0x006466b0 ?At@S6466b0@exe_s@@QBEPANH@Z size=12
double* S6466b0::At(int index) const {
    return &m_first[index];
}

// FUNCTION: SpinTires.exe 0x0065fd50 ?Back@S65fd50@exe_s@@QBEPAHXZ size=10
int* S65fd50::Back() const {
    return &m_first[m_count - 1];
}

// FUNCTION: SpinTires.exe 0x006466c0 ?Back@S6466c0@exe_s@@QBEPANXZ size=10
double* S6466c0::Back() const {
    return &m_first[m_count - 1];
}

// FUNCTION: SpinTires.exe 0x00646e10 ?RemoveAt@S646e10@exe_s@@QAEXH@Z size=25
void S646e10::RemoveAt(int index) {
    --m_count;
    if (m_count != index) {
        m_first[index] = m_first[m_count];
    }
}

// FUNCTION: SpinTires.exe 0x00646e70 ?RemoveAt@S646e70@exe_s@@QAEXH@Z size=25
void S646e70::RemoveAt(int index) {
    --m_count;
    if (m_count != index) {
        m_first[index] = m_first[m_count];
    }
}

// FUNCTION: SpinTires.exe 0x0064b360 ?RemoveAt@S64b360@exe_s@@QAEXH@Z size=25
void S64b360::RemoveAt(int index) {
    --m_count;
    if (m_count != index) {
        m_first[index] = m_first[m_count];
    }
}

// FUNCTION: SpinTires.exe 0x0064d050 ?RemoveAt@S64d050@exe_s@@QAEXH@Z size=25
void S64d050::RemoveAt(int index) {
    --m_count;
    if (m_count != index) {
        m_first[index] = m_first[m_count];
    }
}

// FUNCTION: SpinTires.exe 0x00651ae0 ?RemoveAt@S651ae0@exe_s@@QAEXH@Z size=25
void S651ae0::RemoveAt(int index) {
    --m_count;
    if (m_count != index) {
        m_first[index] = m_first[m_count];
    }
}

// FUNCTION: SpinTires.exe 0x00646900 _FUN_00646900 size=33
extern "C" void __cdecl FUN_00646900(int* dst, int count, int* value) {
    for (int i = 0; i < count; ++i) {
        dst[i] = *value;
    }
}

// FUNCTION: SpinTires.exe 0x0064b290 _FUN_0064b290 size=33
extern "C" void __cdecl FUN_0064b290(int* dst, int count, int* value) {
    for (int i = 0; i < count; ++i) {
        dst[i] = *value;
    }
}

// FUNCTION: SpinTires.exe 0x0064bba0 _FUN_0064bba0 size=33
extern "C" void __cdecl FUN_0064bba0(int* dst, int count, int* value) {
    for (int i = 0; i < count; ++i) {
        dst[i] = *value;
    }
}

// FUNCTION: SpinTires.exe 0x00651a40 _FUN_00651a40 size=33
extern "C" void __cdecl FUN_00651a40(int* dst, int count, int* value) {
    for (int i = 0; i < count; ++i) {
        dst[i] = *value;
    }
}

// FUNCTION: SpinTires.exe 0x0065fed0 _FUN_0065fed0 size=33
extern "C" void __cdecl FUN_0065fed0(int* dst, int count, int* value) {
    for (int i = 0; i < count; ++i) {
        dst[i] = *value;
    }
}

// FUNCTION: SpinTires.exe 0x0064bae0 ?Set@S64bae0@exe_s@@QAEXH@Z size=9
void S64bae0::Set(int v) {
    m_value = v;
}

// FUNCTION: SpinTires.exe 0x0064bb10 ?Set@S64bb10@exe_s@@QAEXH@Z size=9
void S64bb10::Set(int v) {
    m_value = v;
}

// FUNCTION: SpinTires.exe 0x00652ca0 ?Set@S652ca0@exe_s@@QAEXH@Z size=9
void S652ca0::Set(int v) {
    m_value = v;
}

// FUNCTION: SpinTires.exe 0x006469a0 _FUN_006469a0 size=34
extern "C" void __cdecl FUN_006469a0(int* dst, int* src, int count) {
    for (int i = 0; i < count; ++i) {
        dst[i] = src[i];
    }
}

// FUNCTION: SpinTires.exe 0x00646af0 _FUN_00646af0 size=34
extern "C" void __cdecl FUN_00646af0(int* dst, int count, int* src) {
    for (int i = 0; i < count; ++i) {
        dst[i] = src[i];
    }
}

// FUNCTION: SpinTires.exe 0x00652d10 _FUN_00652d10 size=34
extern "C" void __cdecl FUN_00652d10(int* dst, int* src, int count) {
    for (int i = 0; i < count; ++i) {
        dst[i] = src[i];
    }
}

// FUNCTION: SpinTires.exe 0x00651160 ?Set@S651160@exe_s@@QAEPAU12@H@Z size=11
S651160* S651160::Set(int v) {
    m_value = v;
    return this;
}

// FUNCTION: SpinTires.exe 0x00651970 ?Set@S651970@exe_s@@QAEPAU12@H@Z size=11
S651970* S651970::Set(int v) {
    m_value = v;
    return this;
}

// FUNCTION: SpinTires.exe 0x00651980 ?Set@S651980@exe_s@@QAEPAU12@H@Z size=11
S651980* S651980::Set(int v) {
    m_value = v;
    return this;
}

// FUNCTION: SpinTires.exe 0x006590a0 ?Set@S6590a0@exe_s@@QAEPAU12@H@Z size=11
S6590a0* S6590a0::Set(int v) {
    m_value = v;
    return this;
}

// FUNCTION: SpinTires.exe 0x006593d0 ?Set@S6593d0@exe_s@@QAEPAU12@H@Z size=11
S6593d0* S6593d0::Set(int v) {
    m_value = v;
    return this;
}

// FUNCTION: SpinTires.exe 0x0065fb70 ?Set@S65fb70@exe_s@@QAEPAU12@H@Z size=11
S65fb70* S65fb70::Set(int v) {
    m_value = v;
    return this;
}

// FUNCTION: SpinTires.exe 0x0065fbb0 ?Set@S65fbb0@exe_s@@QAEPAU12@H@Z size=11
S65fbb0* S65fbb0::Set(int v) {
    m_value = v;
    return this;
}

// FUNCTION: SpinTires.exe 0x0065fbc0 ?Set@S65fbc0@exe_s@@QAEPAU12@H@Z size=11
S65fbc0* S65fbc0::Set(int v) {
    m_value = v;
    return this;
}

// FUNCTION: SpinTires.exe 0x0065fbd0 ?Set@S65fbd0@exe_s@@QAEPAU12@H@Z size=11
S65fbd0* S65fbd0::Set(int v) {
    m_value = v;
    return this;
}

// FUNCTION: SpinTires.exe 0x0065fbe0 ?Set@S65fbe0@exe_s@@QAEPAU12@H@Z size=11
S65fbe0* S65fbe0::Set(int v) {
    m_value = v;
    return this;
}

// FUNCTION: SpinTires.exe 0x0065fbf0 ?Set@S65fbf0@exe_s@@QAEPAU12@H@Z size=11
S65fbf0* S65fbf0::Set(int v) {
    m_value = v;
    return this;
}

// FUNCTION: SpinTires.exe 0x0065fc00 ?Set@S65fc00@exe_s@@QAEPAU12@H@Z size=11
S65fc00* S65fc00::Set(int v) {
    m_value = v;
    return this;
}

// FUNCTION: SpinTires.exe 0x0065fc10 ?Set@S65fc10@exe_s@@QAEPAU12@H@Z size=11
S65fc10* S65fc10::Set(int v) {
    m_value = v;
    return this;
}

// FUNCTION: SpinTires.exe 0x0065f790 ?Set@S65f790@exe_s@@QAEPAU12@H@Z size=11
S65f790* S65f790::Set(int v) {
    m_value = v;
    return this;
}

// FUNCTION: SpinTires.exe 0x0065ffb0 ?Set@S65ffb0@exe_s@@QAEPAU12@H@Z size=11
S65ffb0* S65ffb0::Set(int v) {
    m_value = v;
    return this;
}

// FUNCTION: SpinTires.exe 0x0065f7c0 ?Reset@S65f7c0@exe_s@@QAEPAU12@XZ size=9
S65f7c0* S65f7c0::Reset() {
    m_value = 0;
    return this;
}

// FUNCTION: SpinTires.exe 0x0065f7d0 ?Reset@S65f7d0@exe_s@@QAEPAU12@XZ size=9
S65f7d0* S65f7d0::Reset() {
    m_value = 0;
    return this;
}

// FUNCTION: SpinTires.exe 0x0065f7e0 ?Reset@S65f7e0@exe_s@@QAEPAU12@XZ size=9
S65f7e0* S65f7e0::Reset() {
    m_value = 0;
    return this;
}

// FUNCTION: SpinTires.exe 0x0065f7f0 ?Reset@S65f7f0@exe_s@@QAEPAU12@XZ size=9
S65f7f0* S65f7f0::Reset() {
    m_value = 0;
    return this;
}

// FUNCTION: SpinTires.exe 0x0065f800 ?Reset@S65f800@exe_s@@QAEPAU12@XZ size=9
S65f800* S65f800::Reset() {
    m_value = 0;
    return this;
}

// FUNCTION: SpinTires.exe 0x0065f810 ?Reset@S65f810@exe_s@@QAEPAU12@XZ size=9
S65f810* S65f810::Reset() {
    m_value = 0;
    return this;
}

// FUNCTION: SpinTires.exe 0x0065f820 ?Reset@S65f820@exe_s@@QAEPAU12@XZ size=9
S65f820* S65f820::Reset() {
    m_value = 0;
    return this;
}

// FUNCTION: SpinTires.exe 0x0065f6d0 ??0S65f6d0@exe_s@@QAE@XZ size=16
S65f6d0::S65f6d0()
    : m_a(0), m_b(0) {}

// FUNCTION: SpinTires.exe 0x00652e30 ?GetA@S652e30@exe_s@@QBEHH@Z size=12
int S652e30::GetA(int index) const {
    return m_first[index].m_a;
}

// FUNCTION: SpinTires.exe 0x00652e40 ?GetB@S652e40@exe_s@@QBEHH@Z size=13
int S652e40::GetB(int index) const {
    return m_first[index].m_b;
}

// FUNCTION: SpinTires.exe 0x0064dbf0 ?GetB@S64dbf0@exe_s@@QBEHH@Z size=13
int S64dbf0::GetB(int index) const {
    return m_first[index].m_b;
}

// FUNCTION: SpinTires.exe 0x0064d860 ?Check@S64d860@exe_s@@QBEPA_NPA_NH@Z size=19
bool* S64d860::Check(bool* out, int v) const {
    *out = v <= m_limit;
    return out;
}

// FUNCTION: SpinTires.exe 0x0064dc00 ?Check@S64dc00@exe_s@@QBEPA_NPA_NH@Z size=19
bool* S64dc00::Check(bool* out, int v) const {
    *out = v <= m_limit;
    return out;
}

// FUNCTION: SpinTires.exe 0x00652e50 ?Check@S652e50@exe_s@@QBEPA_NPA_NH@Z size=19
bool* S652e50::Check(bool* out, int v) const {
    *out = v <= m_limit;
    return out;
}

// FUNCTION: SpinTires.exe 0x00650680 ?At@S650680@exe_s@@QAEPAHH@Z size=10
int* S650680::At(int index) {
    return &m_array[index];
}

// FUNCTION: SpinTires.exe 0x00650690 ?CopyFrom@S650690@exe_s@@QAEPAU12@PBH@Z size=31
S650690* S650690::CopyFrom(const int* src) {
    m_v0 = src[0];
    m_v1 = src[1];
    m_v2 = src[2];
    m_v3 = src[3];
    return this;
}

// FUNCTION: SpinTires.exe 0x006506e0 ?Get@S6506e0@exe_s@@QBEXPAH@Z size=30
void S6506e0::Get(int* out) const {
    out[0] = m_v0;
    out[1] = m_v1;
    out[2] = m_v2;
    out[3] = m_v3;
}

// FUNCTION: SpinTires.exe 0x00651150 ?Set@S651150@exe_s@@QAEXM@Z size=15
void S651150::Set(float v) {
    m_x = v;
    m_y = v;
    m_z = v;
}

// Residue: target `mov edx, [ecx+0x8]` vs base `mov ecx, [ecx+0x8]` (register/schedule).
// FUNCTION: SpinTires.exe 0x00651320 ?Set@S651320@exe_s@@QAEPAU12@PBHM@Z size=32
S651320* S651320::Set(const int* src, float w) {
    m_a = src[0];
    m_b = src[1];
    m_c = src[2];
    m_w = w;
    return this;
}

// FUNCTION: SpinTires.exe 0x00652820 ?Set@S652820@exe_s@@QAEXHHH@Z size=23
void S652820::Set(int a, int b, int c) {
    m_a = a;
    m_b = b;
    m_c = c;
}

// FUNCTION: SpinTires.exe 0x00652870 ?Set@S652870@exe_s@@QAEXHHH@Z size=23
void S652870::Set(int a, int b, int c) {
    m_a = a;
    m_b = b;
    m_c = c;
}

// FUNCTION: SpinTires.exe 0x0065fdc0 ?Set@S65fdc0@exe_s@@QAEXHHH@Z size=23
void S65fdc0::Set(int a, int b, int c) {
    m_a = a;
    m_b = b;
    m_c = c;
}

// FUNCTION: SpinTires.exe 0x0065f730 ?Or@S65f730@exe_s@@QAEXPBH0@Z size=17
void S65f730::Or(const int* a, const int* b) {
    m_value = *a | *b;
}

// FUNCTION: SpinTires.exe 0x0065f830 ?Add@S65f830@exe_s@@QAEXPBM0@Z size=44
void S65f830::Add(const float* a, const float* b) {
    m_v[0] = a[0] + b[0];
    m_v[1] = a[1] + b[1];
    m_v[2] = a[2] + b[2];
    m_v[3] = a[3] + b[3];
}

// FUNCTION: SpinTires.exe 0x0065f6e0 _FUN_0065f6e0@4 size=12
extern "C" u32 __stdcall FUN_0065f6e0(const u32* p) {
    return *p >> 31;
}

// FUNCTION: SpinTires.exe 0x0065f6f0 ?Get@S65f6f0@exe_s@@QAEPAUE12@2@H@Z size=22
E12* S65f6f0::Get(int kind) {
    return &m_entries[(kind == 4) ? 17 : 16];
}

// FUNCTION: SpinTires.exe 0x0065f710 ?Get@S65f710@exe_s@@QAEPAUE12@2@H@Z size=22
E12* S65f710::Get(int kind) {
    return &m_entries[(kind == 4) ? 17 : 16];
}

// FUNCTION: SpinTires.exe 0x0065fdf0 _FUN_0065fdf0 size=34
extern "C" void __cdecl FUN_0065fdf0(int* p, int count) {
    if (count > 0) {
        do {
            if (p != 0) {
                p[0] = 0;
                p[1] = 0;
            }
            p += 2;
        } while (--count);
    }
}

// FUNCTION: SpinTires.exe 0x0064d880 _FUN_0064d880 size=11
extern "C" bool __cdecl FUN_0064d880(int v) {
    return v != -1;
}

// FUNCTION: SpinTires.exe 0x0064d890 _FUN_0064d890 size=14
extern "C" bool __cdecl FUN_0064d890(int a, int b) {
    return a == b;
}

// FUNCTION: SpinTires.exe 0x0065fb80 ??0S65fb80@exe_s@@QAE@HH@Z size=18
S65fb80::S65fb80(int a, int b)
    : m_a(a), m_b(b) {}

// FUNCTION: SpinTires.exe 0x006446f0 _FUN_006446f0 size=33
extern "C" void __cdecl FUN_006446f0(int* dst, int count, int* value) {
    for (int i = 0; i < count; ++i) {
        dst[i] = *value;
    }
}

// FUNCTION: SpinTires.exe 0x00644740 _FUN_00644740 size=33
extern "C" void __cdecl FUN_00644740(int* dst, int count, int* value) {
    for (int i = 0; i < count; ++i) {
        dst[i] = *value;
    }
}

// FUNCTION: SpinTires.exe 0x00649de0 _FUN_00649de0 size=33
extern "C" void __cdecl FUN_00649de0(int* dst, int count, int* value) {
    for (int i = 0; i < count; ++i) {
        dst[i] = *value;
    }
}

// FUNCTION: SpinTires.exe 0x006451c0 _FUN_006451c0 size=15
extern "C" float __cdecl FUN_006451c0(float x) {
    return fabsf(x);
}

// FUNCTION: SpinTires.exe 0x0064bc50 _FUN_0064bc50 size=15
extern "C" float __cdecl FUN_0064bc50(float x) {
    return fabsf(x);
}

// FUNCTION: SpinTires.exe 0x006556f0 _FUN_006556f0 size=15
extern "C" float __cdecl FUN_006556f0(float x) {
    return fabsf(x);
}

// FUNCTION: SpinTires.exe 0x00657540 _FUN_00657540 size=15
extern "C" float __cdecl FUN_00657540(float x) {
    return fabsf(x);
}

// FUNCTION: SpinTires.exe 0x006466e0 ?At@S6466e0@exe_s@@QBEPAHH@Z size=12
int* S6466e0::At(int index) const {
    return &m_first[index];
}

// FUNCTION: SpinTires.exe 0x006590f0 ?At@S6590f0@exe_s@@QBEPAUE8@2@H@Z size=12
E8* S6590f0::At(int index) const {
    return &m_first[index];
}

// FUNCTION: SpinTires.exe 0x0065f970 ?At@S65f970@exe_s@@QBEPAUE8@2@H@Z size=12
E8* S65f970::At(int index) const {
    return &m_first[index];
}

// FUNCTION: SpinTires.exe 0x0065f980 ?At@S65f980@exe_s@@QBEPAUE8@2@H@Z size=12
E8* S65f980::At(int index) const {
    return &m_first[index];
}

// FUNCTION: SpinTires.exe 0x0065fa20 ?At@S65fa20@exe_s@@QBEPAUE8@2@H@Z size=12
E8* S65fa20::At(int index) const {
    return &m_first[index];
}

// FUNCTION: SpinTires.exe 0x006527b0 ?At@S6527b0@exe_s@@QBEPAUE8@2@H@Z size=12
E8* S6527b0::At(int index) const {
    return &m_first[index];
}

// FUNCTION: SpinTires.exe 0x0064a1e0 ?At@S64a1e0@exe_s@@QBEPAUE12@2@H@Z size=15
E12* S64a1e0::At(int index) const {
    return &m_first[index];
}

// FUNCTION: SpinTires.exe 0x0064b280 ?At@S64b280@exe_s@@QBEPAUE12@2@H@Z size=15
E12* S64b280::At(int index) const {
    return &m_first[index];
}

// FUNCTION: SpinTires.exe 0x00652770 ?At@S652770@exe_s@@QBEPAUE12@2@H@Z size=15
E12* S652770::At(int index) const {
    return &m_first[index];
}

// FUNCTION: SpinTires.exe 0x00659210 ?At@S659210@exe_s@@QBEPAUE24@2@H@Z size=15
E24* S659210::At(int index) const {
    return &m_first[index];
}

// FUNCTION: SpinTires.exe 0x0064fa80 ?At@S64fa80@exe_s@@QBEPAUE16@2@H@Z size=12
E16* S64fa80::At(int index) const {
    return &m_first[index];
}

// FUNCTION: SpinTires.exe 0x0064fa90 ?At@S64fa90@exe_s@@QBEPAUE16@2@H@Z size=12
E16* S64fa90::At(int index) const {
    return &m_first[index];
}

// FUNCTION: SpinTires.exe 0x00659140 ?At@S659140@exe_s@@QBEPAUE16@2@H@Z size=12
E16* S659140::At(int index) const {
    return &m_first[index];
}

// FUNCTION: SpinTires.exe 0x00659150 ?At@S659150@exe_s@@QBEPAUE16@2@H@Z size=12
E16* S659150::At(int index) const {
    return &m_first[index];
}

// FUNCTION: SpinTires.exe 0x0065fc20 ?At@S65fc20@exe_s@@QBEPAUE32@2@H@Z size=12
E32* S65fc20::At(int index) const {
    return &m_first[index];
}

// FUNCTION: SpinTires.exe 0x0065fda0 ?At@S65fda0@exe_s@@QBEPAUE64@2@H@Z size=12
E64* S65fda0::At(int index) const {
    return &m_first[index];
}

// FUNCTION: SpinTires.exe 0x0064d090 ?At@S64d090@exe_s@@QBEPAUE64@2@H@Z size=12
E64* S64d090::At(int index) const {
    return &m_first[index];
}

// FUNCTION: SpinTires.exe 0x0064d0b0 ?At@S64d0b0@exe_s@@QBEPAUE48@2@H@Z size=15
E48* S64d0b0::At(int index) const {
    return &m_first[index];
}

// FUNCTION: SpinTires.exe 0x00651990 ??0S651990@exe_s@@QAE@XZ size=23
S651990::S651990()
    : m_first(0), m_last(0), m_cap(0x80000000) {}

// FUNCTION: SpinTires.exe 0x00651ac0 ??0S651ac0@exe_s@@QAE@XZ size=23
S651ac0::S651ac0()
    : m_first(0), m_last(0), m_cap(0x80000000) {}

// FUNCTION: SpinTires.exe 0x0064b670 ??0S64b670@exe_s@@QAE@H@Z size=24
S64b670::S64b670(int n)
    : m_first(m_buf), m_last(n), m_cap(0x80001000) {}

// FUNCTION: SpinTires.exe 0x00655e80 ??0S655e80@exe_s@@QAE@H@Z size=24
S655e80::S655e80(int n)
    : m_first(m_buf), m_last(n), m_cap(0x80000100) {}

// FUNCTION: SpinTires.exe 0x0064d710 ??0S64d710@exe_s@@QAE@H@Z size=24
S64d710::S64d710(int n)
    : m_first(m_buf), m_last(n), m_cap(0x80000001) {}

// FUNCTION: SpinTires.exe 0x0064d730 ??0S64d730@exe_s@@QAE@H@Z size=24
S64d730::S64d730(int n)
    : m_first(m_buf), m_last(n), m_cap(0x80000008) {}

// Residue: not yet classified
// FUNCTION: SpinTires.exe 0x0065ffc0 ?Reset@S65ffc0@exe_s@@QAEPAU12@Z size=13
S65ffc0* S65ffc0::Reset() {
    m_value = 0;
    return this;
}

// Residue: not yet classified
// FUNCTION: SpinTires.exe 0x0065f760 ?Init@S65f760@exe_s@@QAEPAU12@Z size=9
S65f760* S65f760::Init() {
    m_value = 0;
    return this;
}

// FUNCTION: SpinTires.exe 0x00653f60 ??0S653f60@exe_s@@QAE@XZ size=14
S653f60::S653f60()
    : m_a(false), m_b(true), m_c(false) {}

// FUNCTION: SpinTires.exe 0x006519e0 ?Find@S6519e0@exe_s@@QBEHPBHHH@Z size=51
int S6519e0::Find(const int* value, int start, int end) const {
    if (end < 0) {
        end = m_count;
    }
    int i = start;
    if (i < end) {
        int v = *value;
        const int* p = &m_first[i];
        do {
            if (*p == v) {
                return i;
            }
            ++i;
            ++p;
        } while (i < end);
    }
    return -1;
}

// Residue: target `lea eax, [edx+eax*0x4]` vs base `push esi` (register/schedule).
// FUNCTION: SpinTires.exe 0x0064d070 ?PushBack@S64d070@exe_s@@QAEXPBH@Z size=22
void S64d070::PushBack(const int* v) {
    int* p = &m_first[m_count];
    *p = *v;
    ++m_count;
}

// FUNCTION: SpinTires.exe 0x0064fc20 ?GetWord2@S64fc20@exe_s@@QBEHH@Z size=16
int S64fc20::GetWord2(int index) const {
    return m_first[index].m_w[2];
}

// Residue: target `mov ecx, [ecx]` vs base `mov edx, [ecx]` (register/schedule).
// FUNCTION: SpinTires.exe 0x0064fc30 ?SetWord2@S64fc30@exe_s@@QAEXHH@Z size=20
void S64fc30::SetWord2(int index, int v) {
    m_first[index].m_w[2] = v;
    m_first[index].m_w[3] = 0;
}

// FUNCTION: SpinTires.exe 0x00651d30 ?IsNonEmpty@S651d30@exe_s@@QBEPA_NPA_N@Z size=16
bool* S651d30::IsNonEmpty(bool* out) const {
    *out = m_count != 0;
    return out;
}

// FUNCTION: SpinTires.exe 0x00650120 _FUN_00650120 size=21
extern "C" int __cdecl FUN_00650120(const void* self) {
    const int* p = (const int*)self;
    return (p[4] + p[1]) * 12 + 8;
}

// FUNCTION: SpinTires.exe 0x00646730 ?At@S646730@exe_s@@QBEPAUE12@2@H@Z size=15
E12* S646730::At(int index) const {
    return &m_first[index];
}

// FUNCTION: SpinTires.exe 0x00659200 ?At@S659200@exe_s@@QBEPAUE8@2@H@Z size=12
E8* S659200::At(int index) const {
    return &m_first[index];
}

// FUNCTION: SpinTires.exe 0x006467a0 ?Find@S6467a0@exe_s@@QBEHPBHHH@Z size=51
int S6467a0::Find(const int* value, int start, int end) const {
    if (end < 0) {
        end = m_count;
    }
    int i = start;
    if (i < end) {
        int v = *value;
        const int* p = &m_first[i];
        do {
            if (*p == v) {
                return i;
            }
            ++i;
            ++p;
        } while (i < end);
    }
    return -1;
}

// FUNCTION: SpinTires.exe 0x0064bb60 ??0S64bb60@exe_s@@QAE@PAH0H@Z size=31
S64bb60::S64bb60(int* first, int* last, int cap)
    : m_first(first), m_last(last), m_cap(cap | 0x80000000) {}

// FUNCTION: SpinTires.exe 0x0064d0d0 ??0S64d0d0@exe_s@@QAE@PAH0H@Z size=31
S64d0d0::S64d0d0(int* first, int* last, int cap)
    : m_first(first), m_last(last), m_cap(cap | 0x80000000) {}

// FUNCTION: SpinTires.exe 0x00654ea0 ?Set@S654ea0@exe_s@@QAEXHHHH@Z size=30
void S654ea0::Set(int a, int b, int c, int d) {
    m_a = a;
    m_b = b;
    m_c = c;
    m_d = d;
}

// Residue: target `mov eax, [esp+0x4]` vs base `mov edx, [ecx+0x60]` (register/schedule).
// FUNCTION: SpinTires.exe 0x00654f40 ?Get@S654f40@exe_s@@QBEPAHPAH@Z size=30
int* S654f40::Get(int* out) const {
    out[0] = m_v0;
    out[1] = m_v1;
    out[2] = m_v2;
    out[3] = m_v3;
    return out;
}

// Residue: target `mov eax, [esp+0x4]` vs base `mov edx, [ecx+0x70]` (register/schedule).
// FUNCTION: SpinTires.exe 0x00654f60 ?Get@S654f60@exe_s@@QBEPAHPAH@Z size=30
int* S654f60::Get(int* out) const {
    out[0] = m_v0;
    out[1] = m_v1;
    out[2] = m_v2;
    out[3] = m_v3;
    return out;
}

// Residue: target `mov eax, [esp+0x4]` vs base `mov edx, [ecx+0x80]` (register/schedule).
// FUNCTION: SpinTires.exe 0x00654fc0 ?Get@S654fc0@exe_s@@QBEPAHPAH@Z size=42
int* S654fc0::Get(int* out) const {
    out[0] = m_v0;
    out[1] = m_v1;
    out[2] = m_v2;
    out[3] = m_v3;
    return out;
}

// Residue: target `mov eax, [esp+0x4]` vs base `mov edx, [ecx+0x60]` (register/schedule).
// FUNCTION: SpinTires.exe 0x00655640 ?Get@S655640@exe_s@@QBEPAHPAH@Z size=30
int* S655640::Get(int* out) const {
    out[0] = m_v0;
    out[1] = m_v1;
    out[2] = m_v2;
    out[3] = m_v3;
    return out;
}

// Residue: target `mov eax, [esp+0x4]` vs base `mov edx, [ecx+0x70]` (register/schedule).
// FUNCTION: SpinTires.exe 0x00655660 ?Get@S655660@exe_s@@QBEPAHPAH@Z size=30
int* S655660::Get(int* out) const {
    out[0] = m_v0;
    out[1] = m_v1;
    out[2] = m_v2;
    out[3] = m_v3;
    return out;
}

// FUNCTION: SpinTires.exe 0x00655ec0 ?Set@S655ec0@exe_s@@QAEXPBH0@Z size=57
void S655ec0::Set(const int* a, const int* b) {
    m_v0 = a[0];
    m_v1 = a[1];
    m_v2 = a[2];
    m_v3 = a[3];
    m_v4 = b[0];
    m_v5 = b[1];
    m_v6 = b[2];
    m_v7 = b[3];
}

// Residue: target `<nop>` vs base `fild st, dword ptr [ecx]` (FP/frame/EH).
// FUNCTION: SpinTires.exe 0x0065f7a0 ?Get@S65f7a0@exe_s@@QBEPAMPAM@Z size=29
float* S65f7a0::Get(float* out) const {
    out[0] = m_i0;
    out[1] = m_i1;
    out[2] = m_i2;
    out[3] = m_i3;
    return out;
}

// Residue: target `add ecx, 0x10` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x0065fb10 ?CopyFrom@S65fb10@exe_s@@QAEPAU12@PBH@Z size=57
S65fb10* S65fb10::CopyFrom(const int* src) {
    m_v[0] = src[0];
    m_v[1] = src[1];
    m_v[2] = src[2];
    m_v[3] = src[3];
    src += 4;
    m_v[4] = src[0];
    m_v[5] = src[1];
    m_v[6] = src[2];
    m_v[7] = src[3];
    return this;
}

// Residue: target `add ecx, 0x10` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x0065ff40 ?CopyFrom@S65ff40@exe_s@@QAEPAU12@PBH@Z size=57
S65ff40* S65ff40::CopyFrom(const int* src) {
    m_v[0] = src[0];
    m_v[1] = src[1];
    m_v[2] = src[2];
    m_v[3] = src[3];
    src += 4;
    m_v[4] = src[0];
    m_v[5] = src[1];
    m_v[6] = src[2];
    m_v[7] = src[3];
    return this;
}

// FUNCTION: SpinTires.exe 0x0065fb50 ?Pop@S65fb50@exe_s@@QAEHXZ size=22
int S65fb50::Pop() {
    int old = m_index;
    m_index = m_entries[old].m_next;
    return old;
}

// FUNCTION: SpinTires.exe 0x0065aa40 ??0S65aa40@exe_s@@QAE@XZ size=48
S65aa40::S65aa40()
    : m_tail(0) {}

// Residue: target `<nop>` vs base `mov edx, ecx` (register/schedule).
// FUNCTION: SpinTires.exe 0x0064fc70 ?RemoveAt@S64fc70@exe_s@@QAEXH@Z size=60
void S64fc70::RemoveAt(int index) {
    --m_count;
    if (m_count != index) {
        m_first[index] = m_first[m_count];
    }
}

// Vtable objects (addresses pinned by RELOC; the exe has no .reloc section).
extern "C" int g_S_Vtbl_bf54a0[];  // SpinTires.exe 0x00bf54a0
extern "C" int g_S_Vtbl_bf54c4[];  // SpinTires.exe 0x00bf54c4
extern "C" int g_S_Vtbl_bf5644[];  // SpinTires.exe 0x00bf5644
extern "C" int g_S_Vtbl_bece58[];  // SpinTires.exe 0x00bece58
extern "C" int g_S_Vtbl_bf5810[];  // SpinTires.exe 0x00bf5810
extern "C" int g_S_Vtbl_bf5974[];  // SpinTires.exe 0x00bf5974
extern "C" int g_S_Vtbl_bf5984[];  // SpinTires.exe 0x00bf5984

// FUNCTION: SpinTires.exe 0x0064aa70 ??0S64aa70@exe_s@@QAE@_N@Z size=18
// RELOC: 0x8 DIR32 _g_S_Vtbl_bf54a0
S64aa70::S64aa70(bool flag) {
    m_vtbl = g_S_Vtbl_bf54a0;
    m_flag = flag;
}

// FUNCTION: SpinTires.exe 0x0064ab50 ??0S64ab50@exe_s@@QAE@XZ size=9
// RELOC: 0x4 DIR32 _g_S_Vtbl_bf54c4
S64ab50::S64ab50() {
    m_vtbl = g_S_Vtbl_bf54c4;
}

// FUNCTION: SpinTires.exe 0x0064dfd0 ??0S64dfd0@exe_s@@QAE@XZ size=9
// RELOC: 0x4 DIR32 _g_S_Vtbl_bf5644
S64dfd0::S64dfd0() {
    m_vtbl = g_S_Vtbl_bf5644;
}

// FUNCTION: SpinTires.exe 0x006515b0 ?Init@S6515b0@exe_s@@QAEXXZ size=14
// RELOC: 0x3 DIR32 _g_S_Vtbl_bf54a0
// RELOC: 0x9 DIR32 _g_S_Vtbl_bece58
void S6515b0::Init() {
    m_vtbl8 = g_S_Vtbl_bf54a0;
    m_vtbl0 = g_S_Vtbl_bece58;
}

// FUNCTION: SpinTires.exe 0x00654240 ??0S654240@exe_s@@QAE@XZ size=18
// RELOC: 0xd DIR32 _g_S_Vtbl_bf5974
S654240::S654240() {
    m_w6 = 1;
    m_vtbl = g_S_Vtbl_bf5974;
}

// FUNCTION: SpinTires.exe 0x00654320 ??0S654320@exe_s@@QAE@XZ size=18
// RELOC: 0xd DIR32 _g_S_Vtbl_bf5984
S654320::S654320() {
    m_w6 = 1;
    m_vtbl = g_S_Vtbl_bf5984;
}

// Table lookup at a fixed .rdata address.
extern "C" E16 g_S_Table_becf80[];  // SpinTires.exe 0x00becf80

// FUNCTION: SpinTires.exe 0x00657fb0 _FUN_00657fb0 size=13
// RELOC: 0x8 DIR32 _g_S_Table_becf80
extern "C" E16* __cdecl FUN_00657fb0(int index) {
    return &g_S_Table_becf80[index];
}

// Global handler registration (function pointers stored in .data).
extern "C" void FUN_0065ed00();
extern "C" void FUN_0065f690();
extern "C" void* g_S_HandlerA;  // SpinTires.exe 0x00cc2ed8
extern "C" void* g_S_HandlerB;  // SpinTires.exe 0x00cc2edc

// FUNCTION: SpinTires.exe 0x0065f6b0 _FUN_0065f6b0 size=21
// RELOC: 0x2 DIR32 _g_S_HandlerA
// RELOC: 0x6 DIR32 _FUN_0065ed00
// RELOC: 0xc DIR32 _g_S_HandlerB
// RELOC: 0x10 DIR32 _FUN_0065f690
extern "C" void __cdecl FUN_0065f6b0() {
    g_S_HandlerA = (void*)FUN_0065ed00;
    g_S_HandlerB = (void*)FUN_0065f690;
}

} // namespace exe_s

// ---------------------------------------------------------------------------
// Free helpers.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x006476a0 _FUN_006476a0 size=8
extern "C" u32 __cdecl FUN_006476a0(u32 v) {
    return v >> 24;
}

// FUNCTION: SpinTires.exe 0x006476d0 _FUN_006476d0 size=8
extern "C" u32 __cdecl FUN_006476d0(u32 v) {
    return v >> 16;
}

// FUNCTION: SpinTires.exe 0x00647710 _FUN_00647710 size=8
extern "C" u32 __cdecl FUN_00647710(u32 v) {
    return v >> 8;
}



// FUNCTION: SpinTires.exe 0x006476b0 _FUN_006476b0 size=30
// RELOC: 0x11 DIR32 _g_S_FloatScale
extern "C" float __cdecl FUN_006476b0(u32 v) {
    int bits = v >> 24;
    return bits * g_S_FloatScale;
}

// FUNCTION: SpinTires.exe 0x006476e0 _FUN_006476e0 size=33
// RELOC: 0x14 DIR32 _g_S_FloatScale
extern "C" float __cdecl FUN_006476e0(u32 v) {
    return (u8)(v >> 16) * g_S_FloatScale;
}

// FUNCTION: SpinTires.exe 0x00647720 _FUN_00647720 size=33
// RELOC: 0x14 DIR32 _g_S_FloatScale
extern "C" float __cdecl FUN_00647720(u32 v) {
    return (u8)(v >> 8) * g_S_FloatScale;
}

// FUNCTION: SpinTires.exe 0x00647750 _FUN_00647750 size=5
extern "C" char __cdecl FUN_00647750(char c) {
    return c;
}

// FUNCTION: SpinTires.exe 0x00647760 _FUN_00647760 size=28
// RELOC: 0x0f DIR32 _g_S_FloatScale
extern "C" float __cdecl FUN_00647760(u32 v) {
    return (u8)v * g_S_FloatScale;
}

// FUNCTION: SpinTires.exe 0x006477c0 _FUN_006477c0 size=18
// RELOC: 0x5 REL32 __CIsqrt
extern "C" float __cdecl FUN_006477c0(float x) {
    return sqrtf(x);
}

// FUNCTION: SpinTires.exe 0x006477e0 _FUN_006477e0 size=30
// RELOC: 0x5 REL32 __CIsqrt
extern "C" float __cdecl FUN_006477e0(float x) {
    return 1.0f / sqrtf(x);
}

// FUNCTION: SpinTires.exe 0x00647800 _FUN_00647800 size=15
extern "C" float __cdecl FUN_00647800(float x) {
    return fabsf(x);
}

// ---------------------------------------------------------------------------
// Lock-guarded multicast listener dispatch family (0x00647810..0x006485e0).
// Every broadcast keeps an array of listener pointers, its length, and a
// critical section pointer; each method locks, walks the array and calls one
// handler (virtual slot or thiscall helper) on every listener.
// ---------------------------------------------------------------------------

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);

struct S_MCListener {
    virtual void H0(int, int, int, int, int, int, int) {}  // +0x00
    virtual void H1(int, int, int, int) {}                 // +0x04
    virtual void H2(int, int, int, int, int) {}            // +0x08
    virtual void H3(int, int, int, int, int) {}            // +0x0c
    virtual void H4(int, int, int) {}                      // +0x10
    virtual void H5(int, int, int, int, int, int, int) {}  // +0x14
    virtual void H6(int, int, int) {}                      // +0x18
    virtual void H7(int, int, int) {}                      // +0x1c
    virtual void H8(int, int, int, int, int, int) {}       // +0x20
    virtual void H9(int, int, int) {}                      // +0x24
    virtual void H10(int, int, int, float, float, float, int) {} // +0x28
    virtual void H11(int, int, int, int) {}                // +0x2c
    virtual void H12(int, int, int, int, int) {}           // +0x30
    virtual void H13(int, int, int, int, int, int) {}      // +0x34
    virtual void H14(int, int, int, int) {}                // +0x38
    virtual void H15(int, int, int, int, int) {}           // +0x3c
    virtual void H16(int, int, int, int, int, int, int) {} // +0x40
    virtual void H17(int, int, int, int, int, int, int) {} // +0x44
    virtual void H18(int, int, int, int) {}                // +0x48
    virtual void H19(int, int, int, int, int) {}           // +0x4c
};

struct S_MCBroadcast {
    int m_pad0[2];          // +0x00
    S_MCListener** m_items; // +0x08
    int m_count;            // +0x0c
    int m_pad1;             // +0x10
    void* m_lock;           // +0x14
};
DECOMP_OFFSET_ASSERT(S_MCBroadcast, m_items, 0x08);
DECOMP_OFFSET_ASSERT(S_MCBroadcast, m_count, 0x0c);
DECOMP_OFFSET_ASSERT(S_MCBroadcast, m_lock, 0x14);

template<int Slot> struct MCInvoke3;
template<int Slot> struct MCInvoke4;
template<int Slot> struct MCInvoke5;
template<int Slot> struct MCInvoke6;
template<int Slot> struct MCInvoke7;

template<> struct MCInvoke3<4> {
    static __forceinline void Call(S_MCListener* p, int a, int b, int c) { p->H4(a, b, c); }
};
template<> struct MCInvoke3<6> {
    static __forceinline void Call(S_MCListener* p, int a, int b, int c) { p->H6(a, b, c); }
};
template<> struct MCInvoke3<7> {
    static __forceinline void Call(S_MCListener* p, int a, int b, int c) { p->H7(a, b, c); }
};
template<> struct MCInvoke3<9> {
    static __forceinline void Call(S_MCListener* p, int a, int b, int c) { p->H9(a, b, c); }
};
template<> struct MCInvoke4<1> {
    static __forceinline void Call(S_MCListener* p, int a, int b, int c, int d) { p->H1(a, b, c, d); }
};
template<> struct MCInvoke4<11> {
    static __forceinline void Call(S_MCListener* p, int a, int b, int c, int d) { p->H11(a, b, c, d); }
};
template<> struct MCInvoke4<14> {
    static __forceinline void Call(S_MCListener* p, int a, int b, int c, int d) { p->H14(a, b, c, d); }
};
template<> struct MCInvoke4<18> {
    static __forceinline void Call(S_MCListener* p, int a, int b, int c, int d) { p->H18(a, b, c, d); }
};
template<> struct MCInvoke5<2> {
    static __forceinline void Call(S_MCListener* p, int a, int b, int c, int d, int e) { p->H2(a, b, c, d, e); }
};
template<> struct MCInvoke5<3> {
    static __forceinline void Call(S_MCListener* p, int a, int b, int c, int d, int e) { p->H3(a, b, c, d, e); }
};
template<> struct MCInvoke5<12> {
    static __forceinline void Call(S_MCListener* p, int a, int b, int c, int d, int e) { p->H12(a, b, c, d, e); }
};
template<> struct MCInvoke5<15> {
    static __forceinline void Call(S_MCListener* p, int a, int b, int c, int d, int e) { p->H15(a, b, c, d, e); }
};
template<> struct MCInvoke5<19> {
    static __forceinline void Call(S_MCListener* p, int a, int b, int c, int d, int e) { p->H19(a, b, c, d, e); }
};
template<> struct MCInvoke6<8> {
    static __forceinline void Call(S_MCListener* p, int a, int b, int c, int d, int e, int f) { p->H8(a, b, c, d, e, f); }
};
template<> struct MCInvoke6<13> {
    static __forceinline void Call(S_MCListener* p, int a, int b, int c, int d, int e, int f) { p->H13(a, b, c, d, e, f); }
};
template<> struct MCInvoke7<10> {
    static __forceinline void Call(S_MCListener* p, int a, int b, int c, float d, float e, float f, int g) { p->H10(a, b, c, d, e, f, g); }
};

template<int Slot> struct S_MC3 : S_MCBroadcast {
    __forceinline void Dispatch(int a, int b, int c) {
        EnterCriticalSection(m_lock);
        for (int i = 0; i < m_count; ++i) {
            MCInvoke3<Slot>::Call(m_items[i], a, b, c);
        }
        LeaveCriticalSection(m_lock);
    }
};
template<int Slot> struct S_MC4 : S_MCBroadcast {
    __forceinline void Dispatch(int a, int b, int c, int d) {
        EnterCriticalSection(m_lock);
        for (int i = 0; i < m_count; ++i) {
            MCInvoke4<Slot>::Call(m_items[i], a, b, c, d);
        }
        LeaveCriticalSection(m_lock);
    }
};
template<int Slot> struct S_MC5 : S_MCBroadcast {
    __forceinline void Dispatch(int a, int b, int c, int d, int e) {
        EnterCriticalSection(m_lock);
        for (int i = 0; i < m_count; ++i) {
            MCInvoke5<Slot>::Call(m_items[i], a, b, c, d, e);
        }
        LeaveCriticalSection(m_lock);
    }
};
template<int Slot> struct S_MC6 : S_MCBroadcast {
    __forceinline void Dispatch(int a, int b, int c, int d, int e, int f) {
        EnterCriticalSection(m_lock);
        for (int i = 0; i < m_count; ++i) {
            MCInvoke6<Slot>::Call(m_items[i], a, b, c, d, e, f);
        }
        LeaveCriticalSection(m_lock);
    }
};
template<int Slot> struct S_MC7 : S_MCBroadcast {
    __forceinline void Dispatch(int a, int b, int c, float d, float e, float f, int g) {
        EnterCriticalSection(m_lock);
        for (int i = 0; i < m_count; ++i) {
            MCInvoke7<Slot>::Call(m_items[i], a, b, c, d, e, f, g);
        }
        LeaveCriticalSection(m_lock);
    }
};

// Direct-call broadcast variants: the loop invokes a thiscall handler on each
// listener instead of a virtual slot.
struct S64bc60 { void Call(int, int, int); };
struct S64c310 { void Call(int, int, int, int, int, int); };
struct S64bd70 { void Call(int, int, int, int, int, int, int); };
struct S64c890 { void Call(int, int, int, int, int, int, int); };

template<typename H> struct S_MCDirect3 : S_MCBroadcast {
    __forceinline void Dispatch(int a, int b, int c) {
        EnterCriticalSection(m_lock);
        for (int i = 0; i < m_count; ++i) {
            ((H*)m_items[i])->Call(a, b, c);
        }
        LeaveCriticalSection(m_lock);
    }
};
template<typename H> struct S_MCDirect6 : S_MCBroadcast {
    __forceinline void Dispatch(int a, int b, int c, int d, int e, int f) {
        EnterCriticalSection(m_lock);
        for (int i = 0; i < m_count; ++i) {
            ((H*)m_items[i])->Call(a, b, c, d, e, f);
        }
        LeaveCriticalSection(m_lock);
    }
};
template<typename H> struct S_MCDirect7 : S_MCBroadcast {
    __forceinline void Dispatch(int a, int b, int c, int d, int e, int f, int g) {
        EnterCriticalSection(m_lock);
        for (int i = 0; i < m_count; ++i) {
            ((H*)m_items[i])->Call(a, b, c, d, g, e, f);
        }
        LeaveCriticalSection(m_lock);
    }
};

// FUNCTION: SpinTires.exe 0x00647810 ?F@S647810@@QAEXHHHHH@Z size=85
// RELOC: 0xa DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x4c DIR32 __imp__LeaveCriticalSection@4
struct S647810 : S_MC5<2> { void F(int a, int b, int c, int d, int e); };
void S647810::F(int a, int b, int c, int d, int e) { Dispatch(a, b, c, d, e); }

// FUNCTION: SpinTires.exe 0x00647870 ?F@S647870@@QAEXHHHH@Z size=80
// RELOC: 0xa DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x47 DIR32 __imp__LeaveCriticalSection@4
struct S647870 : S_MC4<1> { void F(int a, int b, int c, int d); };
void S647870::F(int a, int b, int c, int d) { Dispatch(a, b, c, d); }

// FUNCTION: SpinTires.exe 0x006478c0 ?F@S6478c0@@QAEXHHHHH@Z size=85
// RELOC: 0xa DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x4c DIR32 __imp__LeaveCriticalSection@4
struct S6478c0 : S_MC5<3> { void F(int a, int b, int c, int d, int e); };
void S6478c0::F(int a, int b, int c, int d, int e) { Dispatch(a, b, c, d, e); }

// FUNCTION: SpinTires.exe 0x00647920 ?F@S647920@@QAEXHHH@Z size=75
// RELOC: 0xa DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x42 DIR32 __imp__LeaveCriticalSection@4
struct S647920 : S_MC3<4> { void F(int a, int b, int c); };
void S647920::F(int a, int b, int c) { Dispatch(a, b, c); }

// FUNCTION: SpinTires.exe 0x00647970 ?F@S647970@@QAEXHHH@Z size=75
// RELOC: 0xa DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x42 DIR32 __imp__LeaveCriticalSection@4
struct S647970 : S_MC3<7> { void F(int a, int b, int c); };
void S647970::F(int a, int b, int c) { Dispatch(a, b, c); }

// FUNCTION: SpinTires.exe 0x006479c0 ?F@S6479c0@@QAEXHHH@Z size=75
// RELOC: 0xa DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x42 DIR32 __imp__LeaveCriticalSection@4
struct S6479c0 : S_MC3<6> { void F(int a, int b, int c); };
void S6479c0::F(int a, int b, int c) { Dispatch(a, b, c); }

// FUNCTION: SpinTires.exe 0x00647a10 ?F@S647a10@@QAEXHHH@Z size=73
// RELOC: 0xa DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x2e REL32 ?Call@S64bc60@@QAEXHHH@Z
// RELOC: 0x40 DIR32 __imp__LeaveCriticalSection@4
struct S647a10 : S_MCDirect3<S64bc60> { void F(int a, int b, int c); };
void S647a10::F(int a, int b, int c) { Dispatch(a, b, c); }

// FUNCTION: SpinTires.exe 0x00647a60 ?F@S647a60@@QAEXHHHHHH@Z size=90
// RELOC: 0xa DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x51 DIR32 __imp__LeaveCriticalSection@4
struct S647a60 : S_MC6<8> { void F(int a, int b, int c, int d, int e, int f); };
void S647a60::F(int a, int b, int c, int d, int e, int f) { Dispatch(a, b, c, d, e, f); }

// FUNCTION: SpinTires.exe 0x00647ac0 ?F@S647ac0@@QAEXHHHHHH@Z size=88
// RELOC: 0xa DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x3d REL32 ?Call@S64c310@@QAEXHHHHHH@Z
// RELOC: 0x4f DIR32 __imp__LeaveCriticalSection@4
struct S647ac0 : S_MCDirect6<S64c310> { void F(int a, int b, int c, int d, int e, int f); };
void S647ac0::F(int a, int b, int c, int d, int e, int f) { Dispatch(a, b, c, d, e, f); }

// FUNCTION: SpinTires.exe 0x00647b20 ?F@S647b20@@QAEXHHH@Z size=75
// RELOC: 0xa DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x42 DIR32 __imp__LeaveCriticalSection@4
struct S647b20 : S_MC3<9> { void F(int a, int b, int c); };
void S647b20::F(int a, int b, int c) { Dispatch(a, b, c); }

// FUNCTION: SpinTires.exe 0x00647b70 ?F@S647b70@@QAEXHHHMMMH@Z size=106
// RELOC: 0xa DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x61 DIR32 __imp__LeaveCriticalSection@4
struct S647b70 : S_MC7<10> { void F(int a, int b, int c, float d, float e, float f, int g); };
void S647b70::F(int a, int b, int c, float d, float e, float f, int g) { Dispatch(a, b, c, d, e, f, g); }

// FUNCTION: SpinTires.exe 0x00647be0 ?F@S647be0@@QAEXHHHH@Z size=80
// RELOC: 0xa DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x47 DIR32 __imp__LeaveCriticalSection@4
struct S647be0 : S_MC4<11> { void F(int a, int b, int c, int d); };
void S647be0::F(int a, int b, int c, int d) { Dispatch(a, b, c, d); }

// FUNCTION: SpinTires.exe 0x00647c30 ?F@S647c30@@QAEXHHHHH@Z size=85
// RELOC: 0xa DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x4c DIR32 __imp__LeaveCriticalSection@4
struct S647c30 : S_MC5<12> { void F(int a, int b, int c, int d, int e); };
void S647c30::F(int a, int b, int c, int d, int e) { Dispatch(a, b, c, d, e); }

// FUNCTION: SpinTires.exe 0x00647c90 ?F@S647c90@@QAEXHHHHHH@Z size=90
// RELOC: 0xa DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x51 DIR32 __imp__LeaveCriticalSection@4
struct S647c90 : S_MC6<13> { void F(int a, int b, int c, int d, int e, int f); };
void S647c90::F(int a, int b, int c, int d, int e, int f) { Dispatch(a, b, c, d, e, f); }

// FUNCTION: SpinTires.exe 0x00648360 ?F@S648360@@QAEXHHHHHHH@Z size=93
// RELOC: 0xa DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x42 REL32 ?Call@S64bd70@@QAEXHHHHHHH@Z
// RELOC: 0x54 DIR32 __imp__LeaveCriticalSection@4
struct S648360 : S_MCDirect7<S64bd70> { void F(int a, int b, int c, int d, int e, int f, int g); };
void S648360::F(int a, int b, int c, int d, int e, int f, int g) { Dispatch(a, b, c, d, e, f, g); }

// FUNCTION: SpinTires.exe 0x006483c0 ?F@S6483c0@@QAEXHHHHHHH@Z size=93
// RELOC: 0xa DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x42 REL32 ?Call@S64c890@@QAEXHHHHHHH@Z
// RELOC: 0x54 DIR32 __imp__LeaveCriticalSection@4
struct S6483c0 : S_MCDirect7<S64c890> { void F(int a, int b, int c, int d, int e, int f, int g); };
void S6483c0::F(int a, int b, int c, int d, int e, int f, int g) { Dispatch(a, b, c, d, e, f, g); }

// FUNCTION: SpinTires.exe 0x00648420 ?F@S648420@@QAEXHHHH@Z size=80
// RELOC: 0xa DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x47 DIR32 __imp__LeaveCriticalSection@4
struct S648420 : S_MC4<14> { void F(int a, int b, int c, int d); };
void S648420::F(int a, int b, int c, int d) { Dispatch(a, b, c, d); }

// FUNCTION: SpinTires.exe 0x00648470 ?F@S648470@@QAEXHHHHH@Z size=85
// RELOC: 0xa DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x4c DIR32 __imp__LeaveCriticalSection@4
struct S648470 : S_MC5<15> { void F(int a, int b, int c, int d, int e); };
void S648470::F(int a, int b, int c, int d, int e) { Dispatch(a, b, c, d, e); }

// FUNCTION: SpinTires.exe 0x006484d0 ?F@S6484d0@@QAEXHHHHH@Z size=85
// RELOC: 0xa DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x4c DIR32 __imp__LeaveCriticalSection@4
struct S6484d0 : S_MC5<19> { void F(int a, int b, int c, int d, int e); };
void S6484d0::F(int a, int b, int c, int d, int e) { Dispatch(a, b, c, d, e); }

// FUNCTION: SpinTires.exe 0x00648530 ?F@S648530@@QAEXHHHH@Z size=80
// RELOC: 0xa DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x47 DIR32 __imp__LeaveCriticalSection@4
struct S648530 : S_MC4<18> { void F(int a, int b, int c, int d); };
void S648530::F(int a, int b, int c, int d) { Dispatch(a, b, c, d); }

// FUNCTION: SpinTires.exe 0x00648580 ?Remove@S648580@@QAEXH@Z size=84
// RELOC: 0x9 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x50 DIR32 __imp__LeaveCriticalSection@4
struct S648580 : S_MCBroadcast {
    void Remove(int item);
};
void S648580::Remove(int item) {
    EnterCriticalSection(m_lock);
    int n = m_count;
    int i = 0;
    if (n > 0) {
        S_MCListener** p = m_items;
        do {
            if (*p == (S_MCListener*)item) {
                --m_count;
                int last = m_count;
                if (last != i) {
                    m_items[i] = m_items[last];
                }
                break;
            }
            ++i;
            ++p;
        } while (i < n);
    }
    LeaveCriticalSection(m_lock);
}

// FUNCTION: SpinTires.exe 0x006485e0 ?Clear@S6485e0@@QAEXXZ size=32
// RELOC: 0x9 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x1a DIR32 __imp__LeaveCriticalSection@4
struct S6485e0 : S_MCBroadcast {
    void Clear();
};
void S6485e0::Clear() {
    void* lock = m_lock;
    EnterCriticalSection(lock);
    m_count = 0;
    LeaveCriticalSection(m_lock);
}

// Template families for compact leaf getters/accessors.
template<int Tag, int Off> u32 __fastcall GetU32(void* p) {
    return *(u32*)((char*)p + Off);
}
template<int Tag, int Off> float __fastcall GetF32(void* p) {
    return *(float*)((char*)p + Off);
}
template<int Tag, int Off> u32 __fastcall AddOff(void* p) {
    return (u32)((char*)p + Off);
}
template<int Tag> u32 __fastcall Identity(void* p) {
    return (u32)p;
}
template<int Tag> void __cdecl Empty() {}

template u32 __fastcall GetU32<0x644650, 4>(void*);
template u32 __fastcall AddOff<0x646630, 0x3c>(void*);
template u32 __fastcall Identity<0x649d20>(void*);
template void __cdecl Empty<0x644680>();

template<int Tag, int Val> int __cdecl Const() { return Val; }

// FUNCTION: SpinTires.exe 0x00644650 ??$GetU32@$0GEEGFA@$03@@YIIPAX@Z size=4
template u32 __fastcall GetU32<0x644650, 0x4>(void*);
// FUNCTION: SpinTires.exe 0x006446a0 ??$GetU32@$0GEEGKA@$03@@YIIPAX@Z size=4
template u32 __fastcall GetU32<0x6446a0, 0x4>(void*);
// FUNCTION: SpinTires.exe 0x006466d0 ??$GetU32@$0GEGGNA@$03@@YIIPAX@Z size=4
template u32 __fastcall GetU32<0x6466d0, 0x4>(void*);
// FUNCTION: SpinTires.exe 0x006466f0 ??$GetU32@$0GEGGPA@$03@@YIIPAX@Z size=4
template u32 __fastcall GetU32<0x6466f0, 0x4>(void*);
// FUNCTION: SpinTires.exe 0x00646740 ??$GetU32@$0GEGHEA@$03@@YIIPAX@Z size=4
template u32 __fastcall GetU32<0x646740, 0x4>(void*);
// FUNCTION: SpinTires.exe 0x00646790 ??$GetU32@$0GEGHJA@$03@@YIIPAX@Z size=4
template u32 __fastcall GetU32<0x646790, 0x4>(void*);
// FUNCTION: SpinTires.exe 0x00646800 ??$GetU32@$0GEGIAA@$03@@YIIPAX@Z size=4
template u32 __fastcall GetU32<0x646800, 0x4>(void*);
// FUNCTION: SpinTires.exe 0x00646850 ??$GetU32@$0GEGIFA@$03@@YIIPAX@Z size=4
template u32 __fastcall GetU32<0x646850, 0x4>(void*);
// FUNCTION: SpinTires.exe 0x00649d70 ??$GetU32@$0GEJNHA@$03@@YIIPAX@Z size=4
template u32 __fastcall GetU32<0x649d70, 0x4>(void*);
// FUNCTION: SpinTires.exe 0x0064a1f0 ??$GetU32@$0GEKBPA@$03@@YIIPAX@Z size=4
template u32 __fastcall GetU32<0x64a1f0, 0x4>(void*);
// FUNCTION: SpinTires.exe 0x0064ba70 ??$GetU32@$0GELKHA@$07@@YIIPAX@Z size=4
template u32 __fastcall GetU32<0x64ba70, 0x8>(void*);
// FUNCTION: SpinTires.exe 0x0064ba90 ??$GetU32@$0GELKJA@$0FA@@@YIIPAX@Z size=4
template u32 __fastcall GetU32<0x64ba90, 0x50>(void*);
// FUNCTION: SpinTires.exe 0x0064bab0 ??$GetU32@$0GELKLA@$03@@YIIPAX@Z size=4
template u32 __fastcall GetU32<0x64bab0, 0x4>(void*);
// FUNCTION: SpinTires.exe 0x0064faa0 ??$GetU32@$0GEPKKA@$03@@YIIPAX@Z size=4
template u32 __fastcall GetU32<0x64faa0, 0x4>(void*);
// FUNCTION: SpinTires.exe 0x0064ff00 ??$GetU32@$0GEPPAA@$0HA@@@YIIPAX@Z size=4
template u32 __fastcall GetU32<0x64ff00, 0x70>(void*);
// FUNCTION: SpinTires.exe 0x0064ff10 ??$GetU32@$0GEPPBA@$0HE@@@YIIPAX@Z size=4
template u32 __fastcall GetU32<0x64ff10, 0x74>(void*);
// FUNCTION: SpinTires.exe 0x0064ff60 ??$GetU32@$0GEPPGA@$0II@@@YIIPAX@Z size=7
template u32 __fastcall GetU32<0x64ff60, 0x88>(void*);
// FUNCTION: SpinTires.exe 0x0064ff70 ??$GetU32@$0GEPPHA@$0IE@@@YIIPAX@Z size=7
template u32 __fastcall GetU32<0x64ff70, 0x84>(void*);
// FUNCTION: SpinTires.exe 0x0064ffb0 ??$GetU32@$0GEPPLA@$0II@@@YIIPAX@Z size=7
template u32 __fastcall GetU32<0x64ffb0, 0x88>(void*);
// FUNCTION: SpinTires.exe 0x0064ffc0 ??$GetU32@$0GEPPMA@$0IE@@@YIIPAX@Z size=7
template u32 __fastcall GetU32<0x64ffc0, 0x84>(void*);
// FUNCTION: SpinTires.exe 0x00650010 ??$GetU32@$0GFAABA@$0IM@@@YIIPAX@Z size=7
template u32 __fastcall GetU32<0x650010, 0x8c>(void*);
// FUNCTION: SpinTires.exe 0x00650020 ??$GetU32@$0GFAACA@$0II@@@YIIPAX@Z size=7
template u32 __fastcall GetU32<0x650020, 0x88>(void*);
// FUNCTION: SpinTires.exe 0x006519d0 ??$GetU32@$0GFBJNA@$03@@YIIPAX@Z size=4
template u32 __fastcall GetU32<0x6519d0, 0x4>(void*);
// FUNCTION: SpinTires.exe 0x00651d10 ??$GetU32@$0GFBNBA@$0EM@@@YIIPAX@Z size=4
template u32 __fastcall GetU32<0x651d10, 0x4c>(void*);
// FUNCTION: SpinTires.exe 0x006527c0 ??$GetU32@$0GFCHMA@$03@@YIIPAX@Z size=4
template u32 __fastcall GetU32<0x6527c0, 0x4>(void*);
// FUNCTION: SpinTires.exe 0x00653f00 ??$GetU32@$0GFDPAA@$07@@YIIPAX@Z size=4
template u32 __fastcall GetU32<0x653f00, 0x8>(void*);
// FUNCTION: SpinTires.exe 0x00653f90 ??$GetU32@$0GFDPJA@$0GI@@@YIIPAX@Z size=4
template u32 __fastcall GetU32<0x653f90, 0x68>(void*);
// FUNCTION: SpinTires.exe 0x00653fa0 ??$GetU32@$0GFDPKA@$0GE@@@YIIPAX@Z size=4
template u32 __fastcall GetU32<0x653fa0, 0x64>(void*);
// FUNCTION: SpinTires.exe 0x00653fb0 ??$GetU32@$0GFDPLA@$0GA@@@YIIPAX@Z size=4
template u32 __fastcall GetU32<0x653fb0, 0x60>(void*);
// FUNCTION: SpinTires.exe 0x00654fb0 ??$GetU32@$0GFEPLA@$0JM@@@YIIPAX@Z size=7
template u32 __fastcall GetU32<0x654fb0, 0x9c>(void*);
// FUNCTION: SpinTires.exe 0x006556a0 ??$GetU32@$0GFFGKA@$0IA@@@YIIPAX@Z size=7
template u32 __fastcall GetU32<0x6556a0, 0x80>(void*);
// FUNCTION: SpinTires.exe 0x00659100 ??$GetU32@$0GFJBAA@$03@@YIIPAX@Z size=4
template u32 __fastcall GetU32<0x659100, 0x4>(void*);
// FUNCTION: SpinTires.exe 0x00659160 ??$GetU32@$0GFJBGA@$03@@YIIPAX@Z size=4
template u32 __fastcall GetU32<0x659160, 0x4>(void*);
// FUNCTION: SpinTires.exe 0x00659220 ??$GetU32@$0GFJCCA@$03@@YIIPAX@Z size=4
template u32 __fastcall GetU32<0x659220, 0x4>(void*);
// FUNCTION: SpinTires.exe 0x0065f8a0 ??$GetU32@$0GFPIKA@$0DA@@@YIIPAX@Z size=4
template u32 __fastcall GetU32<0x65f8a0, 0x30>(void*);
// FUNCTION: SpinTires.exe 0x0065f8b0 ??$GetU32@$0GFPILA@$0DA@@@YIIPAX@Z size=4
template u32 __fastcall GetU32<0x65f8b0, 0x30>(void*);
// FUNCTION: SpinTires.exe 0x0065f920 ??$GetU32@$0GFPJCA@$03@@YIIPAX@Z size=4
template u32 __fastcall GetU32<0x65f920, 0x4>(void*);
// FUNCTION: SpinTires.exe 0x0065f990 ??$GetU32@$0GFPJJA@$03@@YIIPAX@Z size=4
template u32 __fastcall GetU32<0x65f990, 0x4>(void*);
// FUNCTION: SpinTires.exe 0x0065fa30 ??$GetU32@$0GFPKDA@$03@@YIIPAX@Z size=4
template u32 __fastcall GetU32<0x65fa30, 0x4>(void*);
// FUNCTION: SpinTires.exe 0x0065fa90 ??$GetU32@$0GFPKJA@$03@@YIIPAX@Z size=4
template u32 __fastcall GetU32<0x65fa90, 0x4>(void*);
// FUNCTION: SpinTires.exe 0x0065faf0 ??$GetU32@$0GFPKPA@$03@@YIIPAX@Z size=4
template u32 __fastcall GetU32<0x65faf0, 0x4>(void*);
// FUNCTION: SpinTires.exe 0x0065fd60 ??$GetU32@$0GFPNGA@$03@@YIIPAX@Z size=4
template u32 __fastcall GetU32<0x65fd60, 0x4>(void*);
// FUNCTION: SpinTires.exe 0x00644680 ??$Empty@$0GEEGIA@@@YAXXZ size=1
template void __cdecl Empty<0x644680>();
// FUNCTION: SpinTires.exe 0x006446d0 ??$Empty@$0GEEGNA@@@YAXXZ size=1
template void __cdecl Empty<0x6446d0>();
// FUNCTION: SpinTires.exe 0x006446e0 ??$Empty@$0GEEGOA@@@YAXXZ size=1
template void __cdecl Empty<0x6446e0>();
// FUNCTION: SpinTires.exe 0x00644730 ??$Empty@$0GEEHDA@@@YAXXZ size=1
template void __cdecl Empty<0x644730>();
// FUNCTION: SpinTires.exe 0x00646690 ??$Empty@$0GEGGJA@@@YAXXZ size=1
template void __cdecl Empty<0x646690>();
// FUNCTION: SpinTires.exe 0x00646720 ??$Empty@$0GEGHCA@@@YAXXZ size=1
template void __cdecl Empty<0x646720>();
// FUNCTION: SpinTires.exe 0x00646770 ??$Empty@$0GEGHHA@@@YAXXZ size=1
template void __cdecl Empty<0x646770>();
// FUNCTION: SpinTires.exe 0x00646830 ??$Empty@$0GEGIDA@@@YAXXZ size=1
template void __cdecl Empty<0x646830>();
// FUNCTION: SpinTires.exe 0x00646870 ??$Empty@$0GEGIHA@@@YAXXZ size=1
template void __cdecl Empty<0x646870>();
// FUNCTION: SpinTires.exe 0x00646880 ??$Empty@$0GEGIIA@@@YAXXZ size=1
template void __cdecl Empty<0x646880>();
// FUNCTION: SpinTires.exe 0x006468a0 ??$Empty@$0GEGIKA@@@YAXXZ size=1
template void __cdecl Empty<0x6468a0>();
// FUNCTION: SpinTires.exe 0x006468d0 ??$Empty@$0GEGINA@@@YAXXZ size=1
template void __cdecl Empty<0x6468d0>();
// FUNCTION: SpinTires.exe 0x006468f0 ??$Empty@$0GEGIPA@@@YAXXZ size=1
template void __cdecl Empty<0x6468f0>();
// FUNCTION: SpinTires.exe 0x00646ae0 ??$Empty@$0GEGKOA@@@YAXXZ size=1
template void __cdecl Empty<0x646ae0>();
// FUNCTION: SpinTires.exe 0x00649d50 ??$Empty@$0GEJNFA@@@YAXXZ size=1
template void __cdecl Empty<0x649d50>();
// FUNCTION: SpinTires.exe 0x00649dd0 ??$Empty@$0GEJNNA@@@YAXXZ size=1
template void __cdecl Empty<0x649dd0>();
// FUNCTION: SpinTires.exe 0x0064a1d0 ??$Empty@$0GEKBNA@@@YAXXZ size=1
template void __cdecl Empty<0x64a1d0>();
// FUNCTION: SpinTires.exe 0x0064aae0 ??$Empty@$0GEKKOA@@@YAXXZ size=1
template void __cdecl Empty<0x64aae0>();
// FUNCTION: SpinTires.exe 0x0064bb80 ??$Empty@$0GELLIA@@@YAXXZ size=1
template void __cdecl Empty<0x64bb80>();
// FUNCTION: SpinTires.exe 0x0064bb90 ??$Empty@$0GELLJA@@@YAXXZ size=1
template void __cdecl Empty<0x64bb90>();
// FUNCTION: SpinTires.exe 0x0064df60 ??$Empty@$0GENPGA@@@YAXXZ size=1
template void __cdecl Empty<0x64df60>();
// FUNCTION: SpinTires.exe 0x0064df70 ??$Empty@$0GENPHA@@@YAXXZ size=1
template void __cdecl Empty<0x64df70>();
// FUNCTION: SpinTires.exe 0x0064fa70 ??$Empty@$0GEPKHA@@@YAXXZ size=1
template void __cdecl Empty<0x64fa70>();
// FUNCTION: SpinTires.exe 0x0064faf0 ??$Empty@$0GEPKPA@@@YAXXZ size=1
template void __cdecl Empty<0x64faf0>();
// FUNCTION: SpinTires.exe 0x0064fb70 ??$Empty@$0GEPLHA@@@YAXXZ size=1
template void __cdecl Empty<0x64fb70>();
// FUNCTION: SpinTires.exe 0x006519b0 ??$Empty@$0GFBJLA@@@YAXXZ size=1
template void __cdecl Empty<0x6519b0>();
// FUNCTION: SpinTires.exe 0x00651a30 ??$Empty@$0GFBKDA@@@YAXXZ size=1
template void __cdecl Empty<0x651a30>();
// FUNCTION: SpinTires.exe 0x006527a0 ??$Empty@$0GFCHKA@@@YAXXZ size=1
template void __cdecl Empty<0x6527a0>();
// FUNCTION: SpinTires.exe 0x006527e0 ??$Empty@$0GFCHOA@@@YAXXZ size=1
template void __cdecl Empty<0x6527e0>();
// FUNCTION: SpinTires.exe 0x006527f0 ??$Empty@$0GFCHPA@@@YAXXZ size=1
template void __cdecl Empty<0x6527f0>();
// FUNCTION: SpinTires.exe 0x00652cd0 ??$Empty@$0GFCMNA@@@YAXXZ size=1
template void __cdecl Empty<0x652cd0>();
// FUNCTION: SpinTires.exe 0x00652db0 ??$Empty@$0GFCNLA@@@YAXXZ size=1
template void __cdecl Empty<0x652db0>();
// FUNCTION: SpinTires.exe 0x00653f70 ??$Empty@$0GFDPHA@@@YAXXZ size=1
template void __cdecl Empty<0x653f70>();
// FUNCTION: SpinTires.exe 0x00658d80 ??$Empty@$0GFINIA@@@YAXXZ size=1
template void __cdecl Empty<0x658d80>();
// FUNCTION: SpinTires.exe 0x006590e0 ??$Empty@$0GFJAOA@@@YAXXZ size=1
template void __cdecl Empty<0x6590e0>();
// FUNCTION: SpinTires.exe 0x00659130 ??$Empty@$0GFJBDA@@@YAXXZ size=1
template void __cdecl Empty<0x659130>();
// FUNCTION: SpinTires.exe 0x00659190 ??$Empty@$0GFJBJA@@@YAXXZ size=1
template void __cdecl Empty<0x659190>();
// FUNCTION: SpinTires.exe 0x006591c0 ??$Empty@$0GFJBMA@@@YAXXZ size=1
template void __cdecl Empty<0x6591c0>();
// FUNCTION: SpinTires.exe 0x006591f0 ??$Empty@$0GFJBPA@@@YAXXZ size=1
template void __cdecl Empty<0x6591f0>();
// FUNCTION: SpinTires.exe 0x00659270 ??$Empty@$0GFJCHA@@@YAXXZ size=1
template void __cdecl Empty<0x659270>();
// FUNCTION: SpinTires.exe 0x00659290 ??$Empty@$0GFJCJA@@@YAXXZ size=1
template void __cdecl Empty<0x659290>();
// FUNCTION: SpinTires.exe 0x006592b0 ??$Empty@$0GFJCLA@@@YAXXZ size=1
template void __cdecl Empty<0x6592b0>();
// FUNCTION: SpinTires.exe 0x006592c0 ??$Empty@$0GFJCMA@@@YAXXZ size=1
template void __cdecl Empty<0x6592c0>();
// FUNCTION: SpinTires.exe 0x006592d0 ??$Empty@$0GFJCNA@@@YAXXZ size=1
template void __cdecl Empty<0x6592d0>();
// FUNCTION: SpinTires.exe 0x006592e0 ??$Empty@$0GFJCOA@@@YAXXZ size=1
template void __cdecl Empty<0x6592e0>();
// FUNCTION: SpinTires.exe 0x006592f0 ??$Empty@$0GFJCPA@@@YAXXZ size=1
template void __cdecl Empty<0x6592f0>();
// FUNCTION: SpinTires.exe 0x0065f910 ??$Empty@$0GFPJBA@@@YAXXZ size=1
template void __cdecl Empty<0x65f910>();
// FUNCTION: SpinTires.exe 0x0065f960 ??$Empty@$0GFPJGA@@@YAXXZ size=1
template void __cdecl Empty<0x65f960>();
// FUNCTION: SpinTires.exe 0x0065fa10 ??$Empty@$0GFPKBA@@@YAXXZ size=1
template void __cdecl Empty<0x65fa10>();
// FUNCTION: SpinTires.exe 0x0065fa70 ??$Empty@$0GFPKHA@@@YAXXZ size=1
template void __cdecl Empty<0x65fa70>();
// FUNCTION: SpinTires.exe 0x0065fd30 ??$Empty@$0GFPNDA@@@YAXXZ size=1
template void __cdecl Empty<0x65fd30>();
// FUNCTION: SpinTires.exe 0x0065fd90 ??$Empty@$0GFPNJA@@@YAXXZ size=1
template void __cdecl Empty<0x65fd90>();
// FUNCTION: SpinTires.exe 0x0065fde0 ??$Empty@$0GFPNOA@@@YAXXZ size=1
template void __cdecl Empty<0x65fde0>();
// FUNCTION: SpinTires.exe 0x0065fe70 ??$Empty@$0GFPOHA@@@YAXXZ size=1
template void __cdecl Empty<0x65fe70>();
// FUNCTION: SpinTires.exe 0x0065fec0 ??$Empty@$0GFPOMA@@@YAXXZ size=1
template void __cdecl Empty<0x65fec0>();
// FUNCTION: SpinTires.exe 0x0065ff00 ??$Empty@$0GFPPAA@@@YAXXZ size=1
template void __cdecl Empty<0x65ff00>();
// FUNCTION: SpinTires.exe 0x0065ff30 ??$Empty@$0GFPPDA@@@YAXXZ size=1
template void __cdecl Empty<0x65ff30>();
// FUNCTION: SpinTires.exe 0x0065ffd0 ??$Empty@$0GFPPNA@@@YAXXZ size=1
template void __cdecl Empty<0x65ffd0>();
// FUNCTION: SpinTires.exe 0x0065ffe0 ??$Empty@$0GFPPOA@@@YAXXZ size=1
template void __cdecl Empty<0x65ffe0>();
// FUNCTION: SpinTires.exe 0x00646630 ??$AddOff@$0GEGGDA@$0DM@@@YIIPAX@Z size=4
template u32 __fastcall AddOff<0x646630, 0x3c>(void*);
// FUNCTION: SpinTires.exe 0x0064ba80 ??$AddOff@$0GELKIA@$0BA@@@YIIPAX@Z size=4
template u32 __fastcall AddOff<0x64ba80, 0x10>(void*);
// FUNCTION: SpinTires.exe 0x0064d030 ??$AddOff@$0GENADA@$0BA@@@YIIPAX@Z size=4
template u32 __fastcall AddOff<0x64d030, 0x10>(void*);
// FUNCTION: SpinTires.exe 0x0064ff20 ??$AddOff@$0GEPPCA@$0GA@@@YIIPAX@Z size=4
template u32 __fastcall AddOff<0x64ff20, 0x60>(void*);
// FUNCTION: SpinTires.exe 0x0064ff30 ??$AddOff@$0GEPPDA@$0GA@@@YIIPAX@Z size=4
template u32 __fastcall AddOff<0x64ff30, 0x60>(void*);
// FUNCTION: SpinTires.exe 0x0064ff40 ??$AddOff@$0GEPPEA@$0HA@@@YIIPAX@Z size=4
template u32 __fastcall AddOff<0x64ff40, 0x70>(void*);
// FUNCTION: SpinTires.exe 0x0064ff80 ??$AddOff@$0GEPPIA@$0GA@@@YIIPAX@Z size=4
template u32 __fastcall AddOff<0x64ff80, 0x60>(void*);
// FUNCTION: SpinTires.exe 0x0064ff90 ??$AddOff@$0GEPPJA@$0HA@@@YIIPAX@Z size=4
template u32 __fastcall AddOff<0x64ff90, 0x70>(void*);
// FUNCTION: SpinTires.exe 0x0064ffd0 ??$AddOff@$0GEPPNA@$0GA@@@YIIPAX@Z size=4
template u32 __fastcall AddOff<0x64ffd0, 0x60>(void*);
// FUNCTION: SpinTires.exe 0x0064ffe0 ??$AddOff@$0GEPPOA@$0HA@@@YIIPAX@Z size=4
template u32 __fastcall AddOff<0x64ffe0, 0x70>(void*);
// FUNCTION: SpinTires.exe 0x00651d00 ??$AddOff@$0GFBNAA@$0CI@@@YIIPAX@Z size=4
template u32 __fastcall AddOff<0x651d00, 0x28>(void*);
// FUNCTION: SpinTires.exe 0x00654670 ??$AddOff@$0GFEGHA@$0GA@@@YIIPAX@Z size=4
template u32 __fastcall AddOff<0x654670, 0x60>(void*);
// FUNCTION: SpinTires.exe 0x00654680 ??$AddOff@$0GFEGIA@$0HA@@@YIIPAX@Z size=4
template u32 __fastcall AddOff<0x654680, 0x70>(void*);
// FUNCTION: SpinTires.exe 0x00654690 ??$AddOff@$0GFEGJA@$0IA@@@YIIPAX@Z size=7
template u32 __fastcall AddOff<0x654690, 0x80>(void*);
// FUNCTION: SpinTires.exe 0x006546a0 ??$AddOff@$0GFEGKA@$0JA@@@YIIPAX@Z size=7
template u32 __fastcall AddOff<0x6546a0, 0x90>(void*);
// FUNCTION: SpinTires.exe 0x00655ea0 ??$AddOff@$0GFFOKA@$0GA@@@YIIPAX@Z size=4
template u32 __fastcall AddOff<0x655ea0, 0x60>(void*);
// FUNCTION: SpinTires.exe 0x00655eb0 ??$AddOff@$0GFFOLA@$0HA@@@YIIPAX@Z size=4
template u32 __fastcall AddOff<0x655eb0, 0x70>(void*);
// FUNCTION: SpinTires.exe 0x0065fa40 ??$AddOff@$0GFPKEA@$0CI@@@YIIPAX@Z size=4
template u32 __fastcall AddOff<0x65fa40, 0x28>(void*);
// FUNCTION: SpinTires.exe 0x00649d20 ??$Identity@$0GEJNCA@@@YIIPAX@Z size=3
template u32 __fastcall Identity<0x649d20>(void*);
// FUNCTION: SpinTires.exe 0x0064a1a0 ??$Identity@$0GEKBKA@@@YIIPAX@Z size=3
template u32 __fastcall Identity<0x64a1a0>(void*);
// FUNCTION: SpinTires.exe 0x0064bb40 ??$Identity@$0GELLEA@@@YIIPAX@Z size=3
template u32 __fastcall Identity<0x64bb40>(void*);
// FUNCTION: SpinTires.exe 0x0064bb50 ??$Identity@$0GELLFA@@@YIIPAX@Z size=3
template u32 __fastcall Identity<0x64bb50>(void*);
// FUNCTION: SpinTires.exe 0x0064d020 ??$Identity@$0GENACA@@@YIIPAX@Z size=3
template u32 __fastcall Identity<0x64d020>(void*);
// FUNCTION: SpinTires.exe 0x0064d0f0 ??$Identity@$0GENAPA@@@YIIPAX@Z size=3
template u32 __fastcall Identity<0x64d0f0>(void*);
// FUNCTION: SpinTires.exe 0x0064d100 ??$Identity@$0GENBAA@@@YIIPAX@Z size=3
template u32 __fastcall Identity<0x64d100>(void*);
// FUNCTION: SpinTires.exe 0x0064fef0 ??$Identity@$0GEPOPA@@@YIIPAX@Z size=3
template u32 __fastcall Identity<0x64fef0>(void*);
// FUNCTION: SpinTires.exe 0x00659060 ??$Identity@$0GFJAGA@@@YIIPAX@Z size=3
template u32 __fastcall Identity<0x659060>(void*);
// FUNCTION: SpinTires.exe 0x0065fba0 ??$Identity@$0GFPLKA@@@YIIPAX@Z size=3
template u32 __fastcall Identity<0x65fba0>(void*);
// FUNCTION: SpinTires.exe 0x0065ff80 ??$Identity@$0GFPPIA@@@YIIPAX@Z size=3
template u32 __fastcall Identity<0x65ff80>(void*);
// FUNCTION: SpinTires.exe 0x0065ff90 ??$Identity@$0GFPPJA@@@YIIPAX@Z size=3
template u32 __fastcall Identity<0x65ff90>(void*);
// FUNCTION: SpinTires.exe 0x0065ffa0 ??$Identity@$0GFPPKA@@@YIIPAX@Z size=3
template u32 __fastcall Identity<0x65ffa0>(void*);
// FUNCTION: SpinTires.exe 0x0064ff50 ??$GetF32@$0GEPPFA@$0IA@@@YIMPAX@Z size=7
template float __fastcall GetF32<0x64ff50, 0x80>(void*);
// FUNCTION: SpinTires.exe 0x0064ffa0 ??$GetF32@$0GEPPKA@$0IA@@@YIMPAX@Z size=7
template float __fastcall GetF32<0x64ffa0, 0x80>(void*);
// FUNCTION: SpinTires.exe 0x0064fff0 ??$GetF32@$0GEPPPA@$0IA@@@YIMPAX@Z size=7
template float __fastcall GetF32<0x64fff0, 0x80>(void*);
// FUNCTION: SpinTires.exe 0x00650000 ??$GetF32@$0GFAAAA@$0IE@@@YIMPAX@Z size=7
template float __fastcall GetF32<0x650000, 0x84>(void*);
// FUNCTION: SpinTires.exe 0x00654f80 ??$GetF32@$0GFEPIA@$0JA@@@YIMPAX@Z size=7
template float __fastcall GetF32<0x654f80, 0x90>(void*);
// FUNCTION: SpinTires.exe 0x00654f90 ??$GetF32@$0GFEPJA@$0JE@@@YIMPAX@Z size=7
template float __fastcall GetF32<0x654f90, 0x94>(void*);
// FUNCTION: SpinTires.exe 0x00654fa0 ??$GetF32@$0GFEPKA@$0JI@@@YIMPAX@Z size=7
template float __fastcall GetF32<0x654fa0, 0x98>(void*);
// FUNCTION: SpinTires.exe 0x00655680 ??$GetF32@$0GFFGIA@$0II@@@YIMPAX@Z size=7
template float __fastcall GetF32<0x655680, 0x88>(void*);
// FUNCTION: SpinTires.exe 0x00655690 ??$GetF32@$0GFFGJA@$0IE@@@YIMPAX@Z size=7
template float __fastcall GetF32<0x655690, 0x84>(void*);
// FUNCTION: SpinTires.exe 0x0064aaa0 ??$Const@$0GEKKKA@$0?0@@YAHXZ size=4
template int __cdecl Const<0x64aaa0, (-1)>();
// FUNCTION: SpinTires.exe 0x0064fe50 ??$Const@$0GEPOFA@$0?0@@YAHXZ size=4
template int __cdecl Const<0x64fe50, (-1)>();

// TLS slot dispatch helpers (0x00cba834 index, TlsGetValue -> +0x2c owner).
extern "C" u32 g_S_TlsIndex;   // SpinTires.exe 0x00cba834
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(u32 index);

struct S_TLSBlock { int m_pad[11]; void* m_owner; }; // +0x2c
DECOMP_OFFSET_ASSERT(S_TLSBlock, m_owner, 0x2c);

struct S_TLSWordHolder { int m_pad; u16 m_word; }; // m_word at +0x04
DECOMP_OFFSET_ASSERT(S_TLSWordHolder, m_word, 0x04);
struct S_TLSOwner34 { virtual void Pad0() {} virtual S_TLSWordHolder* Get(u16 v) = 0; };  // +0x04

template<int Tag> void __cdecl TLS_SetWord34(u16 v) {
    S_TLSBlock* tls = (S_TLSBlock*)TlsGetValue(g_S_TlsIndex);
    S_TLSOwner34* owner = (S_TLSOwner34*)tls->m_owner;
    owner->Get(v)->m_word = v;
}
// FUNCTION: SpinTires.exe 0x00646c30 ??$TLS_SetWord34@$0GEGMDA@@@YAXG@Z size=34
// RELOC: 0x1 DIR32 _g_S_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void __cdecl TLS_SetWord34<0x646c30>(u16);

struct S_TLSArg { int m_pad; u16 m_w4; }; // +0x04
DECOMP_OFFSET_ASSERT(S_TLSArg, m_w4, 0x04);
struct S_TLSOwner35 { virtual void Pad0() {} virtual void Pad1() {} virtual void Forward(S_TLSArg*, u16) = 0; }; // +0x08

template<int Tag> void __cdecl TLS_Forward35(S_TLSArg* arg) {
    S_TLSBlock* tls = (S_TLSBlock*)TlsGetValue(g_S_TlsIndex);
    S_TLSOwner35* owner = (S_TLSOwner35*)tls->m_owner;
    owner->Forward(arg, arg->m_w4);
}
// FUNCTION: SpinTires.exe 0x00641e30 ??$TLS_Forward35@$0GEBODA@@@YAXPAUS_TLSArg@@@Z size=35
// RELOC: 0x1 DIR32 _g_S_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void __cdecl TLS_Forward35<0x641e30>(S_TLSArg*);
// FUNCTION: SpinTires.exe 0x00646c60 ??$TLS_SetWord34@$0GEGMGA@@@YAXG@Z size=34
// RELOC: 0x1 DIR32 _g_S_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void __cdecl TLS_SetWord34<0x646c60>(u16);
// FUNCTION: SpinTires.exe 0x00649f40 ??$TLS_SetWord34@$0GEJPEA@@@YAXG@Z size=34
// RELOC: 0x1 DIR32 _g_S_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void __cdecl TLS_SetWord34<0x649f40>(u16);
// FUNCTION: SpinTires.exe 0x0064a2d0 ??$TLS_SetWord34@$0GEKCNA@@@YAXG@Z size=34
// RELOC: 0x1 DIR32 _g_S_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void __cdecl TLS_SetWord34<0x64a2d0>(u16);
// FUNCTION: SpinTires.exe 0x0064b2f0 ??$TLS_SetWord34@$0GELCPA@@@YAXG@Z size=34
// RELOC: 0x1 DIR32 _g_S_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void __cdecl TLS_SetWord34<0x64b2f0>(u16);
// FUNCTION: SpinTires.exe 0x0064b3c0 ??$TLS_SetWord34@$0GELDMA@@@YAXG@Z size=34
// RELOC: 0x1 DIR32 _g_S_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void __cdecl TLS_SetWord34<0x64b3c0>(u16);
// FUNCTION: SpinTires.exe 0x0064b480 ??$TLS_SetWord34@$0GELEIA@@@YAXG@Z size=34
// RELOC: 0x1 DIR32 _g_S_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void __cdecl TLS_SetWord34<0x64b480>(u16);
// FUNCTION: SpinTires.exe 0x0064d8a0 ??$TLS_SetWord34@$0GENIKA@@@YAXG@Z size=34
// RELOC: 0x1 DIR32 _g_S_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void __cdecl TLS_SetWord34<0x64d8a0>(u16);
// FUNCTION: SpinTires.exe 0x00651170 ??$TLS_SetWord34@$0GFBBHA@@@YAXG@Z size=34
// RELOC: 0x1 DIR32 _g_S_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void __cdecl TLS_SetWord34<0x651170>(u16);
// FUNCTION: SpinTires.exe 0x006511a0 ??$TLS_SetWord34@$0GFBBKA@@@YAXG@Z size=34
// RELOC: 0x1 DIR32 _g_S_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void __cdecl TLS_SetWord34<0x6511a0>(u16);
// FUNCTION: SpinTires.exe 0x006511d0 ??$TLS_SetWord34@$0GFBBNA@@@YAXG@Z size=34
// RELOC: 0x1 DIR32 _g_S_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void __cdecl TLS_SetWord34<0x6511d0>(u16);
// FUNCTION: SpinTires.exe 0x00651200 ??$TLS_SetWord34@$0GFBCAA@@@YAXG@Z size=34
// RELOC: 0x1 DIR32 _g_S_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void __cdecl TLS_SetWord34<0x651200>(u16);
// FUNCTION: SpinTires.exe 0x00651230 ??$TLS_SetWord34@$0GFBCDA@@@YAXG@Z size=34
// RELOC: 0x1 DIR32 _g_S_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void __cdecl TLS_SetWord34<0x651230>(u16);
// FUNCTION: SpinTires.exe 0x00651260 ??$TLS_SetWord34@$0GFBCGA@@@YAXG@Z size=34
// RELOC: 0x1 DIR32 _g_S_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void __cdecl TLS_SetWord34<0x651260>(u16);
// FUNCTION: SpinTires.exe 0x00651290 ??$TLS_SetWord34@$0GFBCJA@@@YAXG@Z size=34
// RELOC: 0x1 DIR32 _g_S_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void __cdecl TLS_SetWord34<0x651290>(u16);
// FUNCTION: SpinTires.exe 0x006512c0 ??$TLS_SetWord34@$0GFBCMA@@@YAXG@Z size=34
// RELOC: 0x1 DIR32 _g_S_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void __cdecl TLS_SetWord34<0x6512c0>(u16);
// FUNCTION: SpinTires.exe 0x006512f0 ??$TLS_SetWord34@$0GFBCPA@@@YAXG@Z size=34
// RELOC: 0x1 DIR32 _g_S_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void __cdecl TLS_SetWord34<0x6512f0>(u16);
// FUNCTION: SpinTires.exe 0x00651340 ??$TLS_SetWord34@$0GFBDEA@@@YAXG@Z size=34
// RELOC: 0x1 DIR32 _g_S_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void __cdecl TLS_SetWord34<0x651340>(u16);
// FUNCTION: SpinTires.exe 0x00651370 ??$TLS_SetWord34@$0GFBDHA@@@YAXG@Z size=34
// RELOC: 0x1 DIR32 _g_S_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void __cdecl TLS_SetWord34<0x651370>(u16);
// FUNCTION: SpinTires.exe 0x006515d0 ??$TLS_SetWord34@$0GFBFNA@@@YAXG@Z size=34
// RELOC: 0x1 DIR32 _g_S_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void __cdecl TLS_SetWord34<0x6515d0>(u16);
// FUNCTION: SpinTires.exe 0x00651b80 ??$TLS_SetWord34@$0GFBLIA@@@YAXG@Z size=34
// RELOC: 0x1 DIR32 _g_S_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void __cdecl TLS_SetWord34<0x651b80>(u16);
// FUNCTION: SpinTires.exe 0x00652910 ??$TLS_SetWord34@$0GFCJBA@@@YAXG@Z size=34
// RELOC: 0x1 DIR32 _g_S_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void __cdecl TLS_SetWord34<0x652910>(u16);
// FUNCTION: SpinTires.exe 0x00652940 ??$TLS_SetWord34@$0GFCJEA@@@YAXG@Z size=34
// RELOC: 0x1 DIR32 _g_S_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void __cdecl TLS_SetWord34<0x652940>(u16);
// FUNCTION: SpinTires.exe 0x00652dc0 ??$TLS_SetWord34@$0GFCNMA@@@YAXG@Z size=34
// RELOC: 0x1 DIR32 _g_S_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void __cdecl TLS_SetWord34<0x652dc0>(u16);
// FUNCTION: SpinTires.exe 0x00653e60 ??$TLS_SetWord34@$0GFDOGA@@@YAXG@Z size=34
// RELOC: 0x1 DIR32 _g_S_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void __cdecl TLS_SetWord34<0x653e60>(u16);
// FUNCTION: SpinTires.exe 0x0064a130 ??$TLS_Forward35@$0GEKBDA@@@YAXPAUS_TLSArg@@@Z size=35
// RELOC: 0x1 DIR32 _g_S_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void __cdecl TLS_Forward35<0x64a130>(S_TLSArg*);
// FUNCTION: SpinTires.exe 0x0064aa00 ??$TLS_Forward35@$0GEKKAA@@@YAXPAUS_TLSArg@@@Z size=35
// RELOC: 0x1 DIR32 _g_S_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void __cdecl TLS_Forward35<0x64aa00>(S_TLSArg*);
// FUNCTION: SpinTires.exe 0x0064b450 ??$TLS_Forward35@$0GELEFA@@@YAXPAUS_TLSArg@@@Z size=35
// RELOC: 0x1 DIR32 _g_S_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void __cdecl TLS_Forward35<0x64b450>(S_TLSArg*);
// FUNCTION: SpinTires.exe 0x0064b560 ??$TLS_Forward35@$0GELFGA@@@YAXPAUS_TLSArg@@@Z size=35
// RELOC: 0x1 DIR32 _g_S_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void __cdecl TLS_Forward35<0x64b560>(S_TLSArg*);
// FUNCTION: SpinTires.exe 0x0064dd10 ??$TLS_Forward35@$0GENNBA@@@YAXPAUS_TLSArg@@@Z size=35
// RELOC: 0x1 DIR32 _g_S_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void __cdecl TLS_Forward35<0x64dd10>(S_TLSArg*);
// FUNCTION: SpinTires.exe 0x0064fe80 ??$TLS_Forward35@$0GEPOIA@@@YAXPAUS_TLSArg@@@Z size=35
// RELOC: 0x1 DIR32 _g_S_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void __cdecl TLS_Forward35<0x64fe80>(S_TLSArg*);
// FUNCTION: SpinTires.exe 0x006506b0 ??$TLS_Forward35@$0GFAGLA@@@YAXPAUS_TLSArg@@@Z size=35
// RELOC: 0x1 DIR32 _g_S_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void __cdecl TLS_Forward35<0x6506b0>(S_TLSArg*);
// FUNCTION: SpinTires.exe 0x006513f0 ??$TLS_Forward35@$0GFBDPA@@@YAXPAUS_TLSArg@@@Z size=35
// RELOC: 0x1 DIR32 _g_S_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void __cdecl TLS_Forward35<0x6513f0>(S_TLSArg*);
// FUNCTION: SpinTires.exe 0x00651600 ??$TLS_Forward35@$0GFBGAA@@@YAXPAUS_TLSArg@@@Z size=35
// RELOC: 0x1 DIR32 _g_S_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void __cdecl TLS_Forward35<0x651600>(S_TLSArg*);
// FUNCTION: SpinTires.exe 0x00651c90 ??$TLS_Forward35@$0GFBMJA@@@YAXPAUS_TLSArg@@@Z size=35
// RELOC: 0x1 DIR32 _g_S_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void __cdecl TLS_Forward35<0x651c90>(S_TLSArg*);
// FUNCTION: SpinTires.exe 0x00652c20 ??$TLS_Forward35@$0GFCMCA@@@YAXPAUS_TLSArg@@@Z size=35
// RELOC: 0x1 DIR32 _g_S_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void __cdecl TLS_Forward35<0x652c20>(S_TLSArg*);
// FUNCTION: SpinTires.exe 0x00653b40 ??$TLS_Forward35@$0GFDLEA@@@YAXPAUS_TLSArg@@@Z size=35
// RELOC: 0x1 DIR32 _g_S_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void __cdecl TLS_Forward35<0x653b40>(S_TLSArg*);
// FUNCTION: SpinTires.exe 0x00653e90 ??$TLS_Forward35@$0GFDOJA@@@YAXPAUS_TLSArg@@@Z size=35
// RELOC: 0x1 DIR32 _g_S_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void __cdecl TLS_Forward35<0x653e90>(S_TLSArg*);
// FUNCTION: SpinTires.exe 0x006542f0 ??$TLS_Forward35@$0GFECPA@@@YAXPAUS_TLSArg@@@Z size=35
// RELOC: 0x1 DIR32 _g_S_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void __cdecl TLS_Forward35<0x6542f0>(S_TLSArg*);
// FUNCTION: SpinTires.exe 0x00654340 ??$TLS_Forward35@$0GFEDEA@@@YAXPAUS_TLSArg@@@Z size=35
// RELOC: 0x1 DIR32 _g_S_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void __cdecl TLS_Forward35<0x654340>(S_TLSArg*);
// FUNCTION: SpinTires.exe 0x006544f0 ??$TLS_Forward35@$0GFEEPA@@@YAXPAUS_TLSArg@@@Z size=35
// RELOC: 0x1 DIR32 _g_S_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void __cdecl TLS_Forward35<0x6544f0>(S_TLSArg*);
// FUNCTION: SpinTires.exe 0x006545a0 ??$TLS_Forward35@$0GFEFKA@@@YAXPAUS_TLSArg@@@Z size=35
// RELOC: 0x1 DIR32 _g_S_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void __cdecl TLS_Forward35<0x6545a0>(S_TLSArg*);
// FUNCTION: SpinTires.exe 0x00654ed0 ??$TLS_Forward35@$0GFEONA@@@YAXPAUS_TLSArg@@@Z size=35
// RELOC: 0x1 DIR32 _g_S_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void __cdecl TLS_Forward35<0x654ed0>(S_TLSArg*);
// FUNCTION: SpinTires.exe 0x006555d0 ??$TLS_Forward35@$0GFFFNA@@@YAXPAUS_TLSArg@@@Z size=35
// RELOC: 0x1 DIR32 _g_S_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void __cdecl TLS_Forward35<0x6555d0>(S_TLSArg*);
// FUNCTION: SpinTires.exe 0x00655d50 ??$TLS_Forward35@$0GFFNFA@@@YAXPAUS_TLSArg@@@Z size=35
// RELOC: 0x1 DIR32 _g_S_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void __cdecl TLS_Forward35<0x655d50>(S_TLSArg*);
// FUNCTION: SpinTires.exe 0x00656ae0 ??$TLS_Forward35@$0GFGKOA@@@YAXPAUS_TLSArg@@@Z size=35
// RELOC: 0x1 DIR32 _g_S_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void __cdecl TLS_Forward35<0x656ae0>(S_TLSArg*);
// FUNCTION: SpinTires.exe 0x00657480 ??$TLS_Forward35@$0GFHEIA@@@YAXPAUS_TLSArg@@@Z size=35
// RELOC: 0x1 DIR32 _g_S_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void __cdecl TLS_Forward35<0x657480>(S_TLSArg*);
// FUNCTION: SpinTires.exe 0x00657fd0 ??$TLS_Forward35@$0GFHPNA@@@YAXPAUS_TLSArg@@@Z size=35
// RELOC: 0x1 DIR32 _g_S_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void __cdecl TLS_Forward35<0x657fd0>(S_TLSArg*);
// FUNCTION: SpinTires.exe 0x00658160 ??$TLS_Forward35@$0GFIBGA@@@YAXPAUS_TLSArg@@@Z size=35
// RELOC: 0x1 DIR32 _g_S_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void __cdecl TLS_Forward35<0x658160>(S_TLSArg*);
// FUNCTION: SpinTires.exe 0x006582d0 ??$TLS_Forward35@$0GFICNA@@@YAXPAUS_TLSArg@@@Z size=35
// RELOC: 0x1 DIR32 _g_S_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void __cdecl TLS_Forward35<0x6582d0>(S_TLSArg*);
// FUNCTION: SpinTires.exe 0x00658d10 ??$TLS_Forward35@$0GFINBA@@@YAXPAUS_TLSArg@@@Z size=35
// RELOC: 0x1 DIR32 _g_S_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void __cdecl TLS_Forward35<0x658d10>(S_TLSArg*);
// FUNCTION: SpinTires.exe 0x00658ff0 ??$TLS_Forward35@$0GFIPPA@@@YAXPAUS_TLSArg@@@Z size=35
// RELOC: 0x1 DIR32 _g_S_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void __cdecl TLS_Forward35<0x658ff0>(S_TLSArg*);

struct S_TLSOwner36 { virtual void Pad0() {} virtual void Pad1() {} virtual void Forward(void*, int) = 0; };
template<int Tag, int Imm> void __cdecl TLS_CheckForward36(void* arg) {
    if (arg) {
        S_TLSBlock* tls = (S_TLSBlock*)TlsGetValue(g_S_TlsIndex);
        ((S_TLSOwner36*)tls->m_owner)->Forward(arg, Imm);
    }
}
struct S_TLSOwner28 { virtual void Pad0() {} virtual void Forward(void*) = 0; };
template<int Tag> void __cdecl TLS_Forward28(void* arg) {
    S_TLSBlock* tls = (S_TLSBlock*)TlsGetValue(g_S_TlsIndex);
    ((S_TLSOwner28*)tls->m_owner)->Forward(arg);
}
// FUNCTION: SpinTires.exe 0x00644ec0 ??$TLS_CheckForward36@$0GEEOMA@$0BA@@@YAXPAX@Z size=36
// RELOC: 0xa DIR32 _g_S_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
template void __cdecl TLS_CheckForward36<0x644ec0, 0x10>(void*);
// FUNCTION: SpinTires.exe 0x00644ea0 ??$TLS_Forward28@$0GEEOKA@@@YAXPAX@Z size=28
// RELOC: 0x1 DIR32 _g_S_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
template void __cdecl TLS_Forward28<0x644ea0>(void*);
// FUNCTION: SpinTires.exe 0x0064a300 ??$TLS_CheckForward36@$0GEKDAA@$0M@@@@YAXPAX@Z size=36
// RELOC: 0xa DIR32 _g_S_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
template void __cdecl TLS_CheckForward36<0x64a300, 0xc>(void*);
// FUNCTION: SpinTires.exe 0x0064b3f0 ??$TLS_CheckForward36@$0GELDPA@$0BI@@@@YAXPAX@Z size=36
// RELOC: 0xa DIR32 _g_S_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
template void __cdecl TLS_CheckForward36<0x64b3f0, 0x18>(void*);
// FUNCTION: SpinTires.exe 0x006513d0 ??$TLS_Forward28@$0GFBDNA@@@@YAXPAX@Z size=28
// RELOC: 0x1 DIR32 _g_S_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
template void __cdecl TLS_Forward28<0x6513d0>(void*);

// Flagged TLS dispatch with an upfront thiscall helper.
struct S_TLS49Val { int m_pad; u16 m_w4; }; // +0x04
DECOMP_OFFSET_ASSERT(S_TLS49Val, m_w4, 0x04);
struct S_TLSOwner49 { virtual void Pad0() {} virtual void Pad1() {} virtual void Forward(S_TLS49Val*, u16) = 0; }; // +0x08

struct S646480 { void Check(); };
template<int Tag, typename H> struct S_TLS49 {
    S_TLS49Val* F(int flags);
};
template<int Tag, typename H> S_TLS49Val* S_TLS49<Tag, H>::F(int flags) {
    S_TLS49Val* self = (S_TLS49Val*)this;
    ((H*)self)->Check();
    if (flags & 1) {
        S_TLSBlock* tls = (S_TLSBlock*)TlsGetValue(g_S_TlsIndex);
        ((S_TLSOwner49*)tls->m_owner)->Forward(self, self->m_w4);
    }
    return self;
}
// FUNCTION: SpinTires.exe 0x00647660 ?F@?$S_TLS49@$0GEHGGA@US646480@@@@QAEPAUS_TLS49Val@@H@Z size=49
// RELOC: 0x4 REL32 ?Check@S646480@@QAEXXZ
// RELOC: 0x10 DIR32 _g_S_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
template struct S_TLS49<0x647660, S646480>;
struct S5be260 { void Check(); };
struct S6493a0 { void Check(); };
struct S64a5b0 { void Check(); };
struct S64b160 { void Check(); };
struct S64dde0 { void Check(); };
struct S64f330 { void Check(); };
struct S6518a0 { void Check(); };
struct S6522a0 { void Check(); };
struct S653400 { void Check(); };
struct S653d90 { void Check(); };
struct S6545d0 { void Check(); };
struct S65aa70 { void Check(); };
struct S8bcfa0 { void Check(); };
// FUNCTION: SpinTires.exe 0x0064a160 ?F@?$S_TLS49@$0GEKBGA@US6493a0@@@@QAEPAUS_TLS49Val@@H@Z size=49
// RELOC: 0x4 REL32 ?Check@S6493a0@@QAEXXZ
// RELOC: 0x10 DIR32 _g_S_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
template struct S_TLS49<0x64a160, S6493a0>;
// FUNCTION: SpinTires.exe 0x0064aa30 ?F@?$S_TLS49@$0GEKKDA@US64a5b0@@@@QAEPAUS_TLS49Val@@H@Z size=49
// RELOC: 0x4 REL32 ?Check@S64a5b0@@QAEXXZ
// RELOC: 0x10 DIR32 _g_S_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
template struct S_TLS49<0x64aa30, S64a5b0>;
// FUNCTION: SpinTires.exe 0x0064b5b0 ?F@?$S_TLS49@$0GELFLA@US64b160@@@@QAEPAUS_TLS49Val@@H@Z size=49
// RELOC: 0x4 REL32 ?Check@S64b160@@QAEXXZ
// RELOC: 0x10 DIR32 _g_S_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
template struct S_TLS49<0x64b5b0, S64b160>;
// FUNCTION: SpinTires.exe 0x0064def0 ?F@?$S_TLS49@$0GENOPA@US64dde0@@@@QAEPAUS_TLS49Val@@H@Z size=49
// RELOC: 0x4 REL32 ?Check@S64dde0@@QAEXXZ
// RELOC: 0x10 DIR32 _g_S_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
template struct S_TLS49<0x64def0, S64dde0>;
// FUNCTION: SpinTires.exe 0x0064feb0 ?F@?$S_TLS49@$0GEPOLA@US64f330@@@@QAEPAUS_TLS49Val@@H@Z size=49
// RELOC: 0x4 REL32 ?Check@S64f330@@QAEXXZ
// RELOC: 0x10 DIR32 _g_S_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
template struct S_TLS49<0x64feb0, S64f330>;
// FUNCTION: SpinTires.exe 0x00650700 ?F@?$S_TLS49@$0GFAHAA@US5be260@@@@QAEPAUS_TLS49Val@@H@Z size=49
// RELOC: 0x4 REL32 ?Check@S5be260@@QAEXXZ
// RELOC: 0x10 DIR32 _g_S_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
template struct S_TLS49<0x650700, S5be260>;
// FUNCTION: SpinTires.exe 0x00651420 ?F@?$S_TLS49@$0GFBECA@US8bcfa0@@@@QAEPAUS_TLS49Val@@H@Z size=49
// RELOC: 0x4 REL32 ?Check@S8bcfa0@@QAEXXZ
// RELOC: 0x10 DIR32 _g_S_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
template struct S_TLS49<0x651420, S8bcfa0>;
// FUNCTION: SpinTires.exe 0x00651cc0 ?F@?$S_TLS49@$0GFBMMA@US6518a0@@@@QAEPAUS_TLS49Val@@H@Z size=49
// RELOC: 0x4 REL32 ?Check@S6518a0@@QAEXXZ
// RELOC: 0x10 DIR32 _g_S_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
template struct S_TLS49<0x651cc0, S6518a0>;
// FUNCTION: SpinTires.exe 0x00652c50 ?F@?$S_TLS49@$0GFCMFA@US6522a0@@@@QAEPAUS_TLS49Val@@H@Z size=49
// RELOC: 0x4 REL32 ?Check@S6522a0@@QAEXXZ
// RELOC: 0x10 DIR32 _g_S_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
template struct S_TLS49<0x652c50, S6522a0>;
// FUNCTION: SpinTires.exe 0x00653b70 ?F@?$S_TLS49@$0GFDLHA@US653400@@@@QAEPAUS_TLS49Val@@H@Z size=49
// RELOC: 0x4 REL32 ?Check@S653400@@QAEXXZ
// RELOC: 0x10 DIR32 _g_S_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
template struct S_TLS49<0x653b70, S653400>;
// FUNCTION: SpinTires.exe 0x00653ec0 ?F@?$S_TLS49@$0GFDOMA@US653d90@@@@QAEPAUS_TLS49Val@@H@Z size=49
// RELOC: 0x4 REL32 ?Check@S653d90@@QAEXXZ
// RELOC: 0x10 DIR32 _g_S_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
template struct S_TLS49<0x653ec0, S653d90>;
// FUNCTION: SpinTires.exe 0x00654520 ?F@?$S_TLS49@$0GFEFCA@US65aa70@@@@QAEPAUS_TLS49Val@@H@Z size=49
// RELOC: 0x4 REL32 ?Check@S65aa70@@QAEXXZ
// RELOC: 0x10 DIR32 _g_S_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
template struct S_TLS49<0x654520, S65aa70>;
// FUNCTION: SpinTires.exe 0x00654630 ?F@?$S_TLS49@$0GFEGDA@US6545d0@@@@QAEPAUS_TLS49Val@@H@Z size=49
// RELOC: 0x4 REL32 ?Check@S6545d0@@QAEXXZ
// RELOC: 0x10 DIR32 _g_S_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
template struct S_TLS49<0x654630, S6545d0>;
// FUNCTION: SpinTires.exe 0x00654f00 ?F@?$S_TLS49@$0GFEPAA@US65aa70@@@@QAEPAUS_TLS49Val@@H@Z size=49
// RELOC: 0x4 REL32 ?Check@S65aa70@@QAEXXZ
// RELOC: 0x10 DIR32 _g_S_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
template struct S_TLS49<0x654f00, S65aa70>;
// FUNCTION: SpinTires.exe 0x00655600 ?F@?$S_TLS49@$0GFFGAA@US65aa70@@@@QAEPAUS_TLS49Val@@H@Z size=49
// RELOC: 0x4 REL32 ?Check@S65aa70@@QAEXXZ
// RELOC: 0x10 DIR32 _g_S_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
template struct S_TLS49<0x655600, S65aa70>;
// FUNCTION: SpinTires.exe 0x00655d80 ?F@?$S_TLS49@$0GFFNIA@US65aa70@@@@QAEPAUS_TLS49Val@@H@Z size=49
// RELOC: 0x4 REL32 ?Check@S65aa70@@QAEXXZ
// RELOC: 0x10 DIR32 _g_S_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
template struct S_TLS49<0x655d80, S65aa70>;
// FUNCTION: SpinTires.exe 0x00656b10 ?F@?$S_TLS49@$0GFGLBA@US65aa70@@@@QAEPAUS_TLS49Val@@H@Z size=49
// RELOC: 0x4 REL32 ?Check@S65aa70@@QAEXXZ
// RELOC: 0x10 DIR32 _g_S_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
template struct S_TLS49<0x656b10, S65aa70>;
// FUNCTION: SpinTires.exe 0x006574b0 ?F@?$S_TLS49@$0GFHELA@US65aa70@@@@QAEPAUS_TLS49Val@@H@Z size=49
// RELOC: 0x4 REL32 ?Check@S65aa70@@QAEXXZ
// RELOC: 0x10 DIR32 _g_S_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
template struct S_TLS49<0x6574b0, S65aa70>;
// FUNCTION: SpinTires.exe 0x00658000 ?F@?$S_TLS49@$0GFIAAA@US65aa70@@@@QAEPAUS_TLS49Val@@H@Z size=49
// RELOC: 0x4 REL32 ?Check@S65aa70@@QAEXXZ
// RELOC: 0x10 DIR32 _g_S_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
template struct S_TLS49<0x658000, S65aa70>;
// FUNCTION: SpinTires.exe 0x00658190 ?F@?$S_TLS49@$0GFIBJA@US65aa70@@@@QAEPAUS_TLS49Val@@H@Z size=49
// RELOC: 0x4 REL32 ?Check@S65aa70@@QAEXXZ
// RELOC: 0x10 DIR32 _g_S_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
template struct S_TLS49<0x658190, S65aa70>;
// FUNCTION: SpinTires.exe 0x00658300 ?F@?$S_TLS49@$0GFIDAA@US65aa70@@@@QAEPAUS_TLS49Val@@H@Z size=49
// RELOC: 0x4 REL32 ?Check@S65aa70@@QAEXXZ
// RELOC: 0x10 DIR32 _g_S_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
template struct S_TLS49<0x658300, S65aa70>;
// FUNCTION: SpinTires.exe 0x00658d40 ?F@?$S_TLS49@$0GFINEA@US65aa70@@@@QAEPAUS_TLS49Val@@H@Z size=49
// RELOC: 0x4 REL32 ?Check@S65aa70@@QAEXXZ
// RELOC: 0x10 DIR32 _g_S_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
template struct S_TLS49<0x658d40, S65aa70>;
// FUNCTION: SpinTires.exe 0x00659020 ?F@?$S_TLS49@$0GFJACA@US65aa70@@@@QAEPAUS_TLS49Val@@H@Z size=49
// RELOC: 0x4 REL32 ?Check@S65aa70@@QAEXXZ
// RELOC: 0x10 DIR32 _g_S_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
template struct S_TLS49<0x659020, S65aa70>;

// Buffer release family (0x00644de0..0x0065a5e0).
struct S_BufAlloc {
    virtual void Pad0() {} virtual void Pad1() {} virtual void Pad2() {}
    virtual void* Alloc(int* bytes) = 0;        // vtable +0x0c
    virtual void Free(void* ptr, u32 bytes) = 0; // vtable +0x10
};
struct S_BufAllocObj { void* m_vtbl; }; // +0x00 (S_BufAlloc instance)
extern "C" S_BufAllocObj g_S_Allocator_c9d034; // SpinTires.exe 0x00c9d034

struct S_BufBlock {
    void* m_ptr;    // +0x00
    int m_unused;   // +0x04
    u32 m_size;     // +0x08
};
DECOMP_OFFSET_ASSERT(S_BufBlock, m_ptr, 0x00);
DECOMP_OFFSET_ASSERT(S_BufBlock, m_unused, 0x04);
DECOMP_OFFSET_ASSERT(S_BufBlock, m_size, 0x08);

template<int Tag, int Scale> struct S_BufReleaseG {
    void* m_ptr;
    int m_unused;
    u32 m_size;
    void Release();
};
template<int Tag, int Scale> void S_BufReleaseG<Tag, Scale>::Release() {
    m_unused = 0;
    if ((m_size & 0x80000000u) == 0) {
        ((S_BufAlloc*)&g_S_Allocator_c9d034)->Free(m_ptr, (m_size & 0x3fffffff) * Scale);
    }
    m_ptr = 0;
    m_size = 0x80000000;
}
template<int Tag, int Scale> struct S_BufReleaseA {
    void* m_ptr;
    int m_unused;
    u32 m_size;
    void Release(S_BufAlloc* alloc);
};
template<int Tag, int Scale> void S_BufReleaseA<Tag, Scale>::Release(S_BufAlloc* alloc) {
    m_unused = 0;
    if ((m_size & 0x80000000u) == 0) {
        alloc->Free(m_ptr, (m_size & 0x3fffffff) * Scale);
    }
    m_ptr = 0;
    m_size = 0x80000000;
}
// FUNCTION: SpinTires.exe 0x00644fd0 ?Release@?$S_BufReleaseG@$0GEEPNA@$03@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x28 DIR32 _g_S_Allocator_c9d034
template struct S_BufReleaseG<0x644fd0, 4>;
// FUNCTION: SpinTires.exe 0x00644de0 ?Release@?$S_BufReleaseA@$0GEENOA@$03@@QAEXPAUS_BufAlloc@@@Z size=58
template struct S_BufReleaseA<0x644de0, 4>;
// FUNCTION: SpinTires.exe 0x0064b690 ?Release@?$S_BufReleaseG@$0GELGJA@$00@@QAEXXZ size=57
// RELOC: 0x13 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x24 DIR32 _g_S_Allocator_c9d034
template struct S_BufReleaseG<0x64b690, 1>;
// FUNCTION: SpinTires.exe 0x006472e0 ?Release@?$S_BufReleaseG@$0GEHCOA@$07@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x2a DIR32 _g_S_Allocator_c9d034
template struct S_BufReleaseG<0x6472e0, 8>;
// FUNCTION: SpinTires.exe 0x00647320 ?Release@?$S_BufReleaseG@$0GEHDCA@$0M@@@QAEXXZ size=64
// RELOC: 0x15 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x2b DIR32 _g_S_Allocator_c9d034
template struct S_BufReleaseG<0x647320, 12>;
// FUNCTION: SpinTires.exe 0x0064fdd0 ?Release@?$S_BufReleaseG@$0GEPNNA@$0BA@@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x27 DIR32 _g_S_Allocator_c9d034
template struct S_BufReleaseG<0x64fdd0, 16>;
// FUNCTION: SpinTires.exe 0x00653140 ?Release@?$S_BufReleaseG@$0GFDBEA@$0BI@@@QAEXXZ size=66
// RELOC: 0x15 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x2d DIR32 _g_S_Allocator_c9d034
template struct S_BufReleaseG<0x653140, 24>;
// FUNCTION: SpinTires.exe 0x00646ee0 ?Release@?$S_BufReleaseA@$0GEGOOA@$07@@QAEXPAUS_BufAlloc@@@Z size=60
template struct S_BufReleaseA<0x646ee0, 8>;
// FUNCTION: SpinTires.exe 0x0064fd40 ?Release@?$S_BufReleaseA@$0GEPNEA@$0BA@@@QAEXPAUS_BufAlloc@@@Z size=57
template struct S_BufReleaseA<0x64fd40, 16>;
// FUNCTION: SpinTires.exe 0x00646ff0 ?Release@?$S_BufReleaseA@$0GEGPPA@$0M@@@QAEXPAUS_BufAlloc@@@Z size=61
template struct S_BufReleaseA<0x646ff0, 12>;
// FUNCTION: SpinTires.exe 0x006530c0 ?Release@?$S_BufReleaseA@$0GFDAMA@$0BI@@@QAEXPAUS_BufAlloc@@@Z size=63
template struct S_BufReleaseA<0x6530c0, 24>;
// FUNCTION: SpinTires.exe 0x00644e60 ?Release@?$S_BufReleaseA@$0GEEOGA@$03@@QAEXPAUS_BufAlloc@@@Z size=58
template struct S_BufReleaseA<0x644e60, 4>;
// FUNCTION: SpinTires.exe 0x00645010 ?Release@?$S_BufReleaseG@$0GEFABA@$03@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x28 DIR32 _g_S_Allocator_c9d034
template struct S_BufReleaseG<0x645010, 4>;
// FUNCTION: SpinTires.exe 0x006450b0 ?Release@?$S_BufReleaseG@$0GEFALA@$03@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x28 DIR32 _g_S_Allocator_c9d034
template struct S_BufReleaseG<0x6450b0, 4>;
// FUNCTION: SpinTires.exe 0x00645110 ?Release@?$S_BufReleaseG@$0GEFBBA@$03@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x28 DIR32 _g_S_Allocator_c9d034
template struct S_BufReleaseG<0x645110, 4>;
// FUNCTION: SpinTires.exe 0x00645150 ?Release@?$S_BufReleaseG@$0GEFBFA@$03@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x28 DIR32 _g_S_Allocator_c9d034
template struct S_BufReleaseG<0x645150, 4>;
// FUNCTION: SpinTires.exe 0x00647030 ?Release@?$S_BufReleaseA@$0GEHADA@$03@@QAEXPAUS_BufAlloc@@@Z size=58
template struct S_BufReleaseA<0x647030, 4>;
// FUNCTION: SpinTires.exe 0x00647360 ?Release@?$S_BufReleaseG@$0GEHDGA@$03@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x28 DIR32 _g_S_Allocator_c9d034
template struct S_BufReleaseG<0x647360, 4>;
// FUNCTION: SpinTires.exe 0x006473a0 ?Release@?$S_BufReleaseG@$0GEHDKA@$03@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x28 DIR32 _g_S_Allocator_c9d034
template struct S_BufReleaseG<0x6473a0, 4>;
// FUNCTION: SpinTires.exe 0x006473e0 ?Release@?$S_BufReleaseA@$0GEHDOA@$03@@QAEXPAUS_BufAlloc@@@Z size=58
template struct S_BufReleaseA<0x6473e0, 4>;
// FUNCTION: SpinTires.exe 0x00647490 ?Release@?$S_BufReleaseG@$0GEHEJA@$07@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x2a DIR32 _g_S_Allocator_c9d034
template struct S_BufReleaseG<0x647490, 8>;
// FUNCTION: SpinTires.exe 0x006474d0 ?Release@?$S_BufReleaseG@$0GEHENA@$0M@@@QAEXXZ size=64
// RELOC: 0x15 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x2b DIR32 _g_S_Allocator_c9d034
template struct S_BufReleaseG<0x6474d0, 12>;
// FUNCTION: SpinTires.exe 0x00647510 ?Release@?$S_BufReleaseG@$0GEHFBA@$03@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x28 DIR32 _g_S_Allocator_c9d034
template struct S_BufReleaseG<0x647510, 4>;
// FUNCTION: SpinTires.exe 0x00647550 ?Release@?$S_BufReleaseG@$0GEHFFA@$03@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x28 DIR32 _g_S_Allocator_c9d034
template struct S_BufReleaseG<0x647550, 4>;
// FUNCTION: SpinTires.exe 0x00647590 ?Release@?$S_BufReleaseG@$0GEHFJA@$03@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x28 DIR32 _g_S_Allocator_c9d034
template struct S_BufReleaseG<0x647590, 4>;
// FUNCTION: SpinTires.exe 0x00647620 ?Release@?$S_BufReleaseG@$0GEHGCA@$03@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x28 DIR32 _g_S_Allocator_c9d034
template struct S_BufReleaseG<0x647620, 4>;
// FUNCTION: SpinTires.exe 0x00649ec0 ?Release@?$S_BufReleaseA@$0GEJOMA@$03@@QAEXPAUS_BufAlloc@@@Z size=58
template struct S_BufReleaseA<0x649ec0, 4>;
// FUNCTION: SpinTires.exe 0x00649fb0 ?Release@?$S_BufReleaseG@$0GEJPLA@$03@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x28 DIR32 _g_S_Allocator_c9d034
template struct S_BufReleaseG<0x649fb0, 4>;
// FUNCTION: SpinTires.exe 0x0064a060 ?Release@?$S_BufReleaseG@$0GEKAGA@$03@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x28 DIR32 _g_S_Allocator_c9d034
template struct S_BufReleaseG<0x64a060, 4>;
// FUNCTION: SpinTires.exe 0x0064d110 ?Release@?$S_BufReleaseA@$0GENBBA@$03@@QAEXPAUS_BufAlloc@@@Z size=58
template struct S_BufReleaseA<0x64d110, 4>;
// FUNCTION: SpinTires.exe 0x0064d3d0 ?Release@?$S_BufReleaseG@$0GENDNA@$03@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x28 DIR32 _g_S_Allocator_c9d034
template struct S_BufReleaseG<0x64d3d0, 4>;
// FUNCTION: SpinTires.exe 0x0064d6d0 ?Release@?$S_BufReleaseG@$0GENGNA@$03@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x28 DIR32 _g_S_Allocator_c9d034
template struct S_BufReleaseG<0x64d6d0, 4>;
// FUNCTION: SpinTires.exe 0x0064d750 ?Release@?$S_BufReleaseG@$0GENHFA@$03@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x28 DIR32 _g_S_Allocator_c9d034
template struct S_BufReleaseG<0x64d750, 4>;
// FUNCTION: SpinTires.exe 0x0064d790 ?Release@?$S_BufReleaseG@$0GENHJA@$03@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x28 DIR32 _g_S_Allocator_c9d034
template struct S_BufReleaseG<0x64d790, 4>;
// FUNCTION: SpinTires.exe 0x0064fe10 ?Release@?$S_BufReleaseG@$0GEPOBA@$0BA@@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x27 DIR32 _g_S_Allocator_c9d034
template struct S_BufReleaseG<0x64fe10, 16>;
// FUNCTION: SpinTires.exe 0x00651b40 ?Release@?$S_BufReleaseA@$0GFBLEA@$03@@QAEXPAUS_BufAlloc@@@Z size=58
template struct S_BufReleaseA<0x651b40, 4>;
// FUNCTION: SpinTires.exe 0x00651bf0 ?Release@?$S_BufReleaseG@$0GFBLPA@$03@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x28 DIR32 _g_S_Allocator_c9d034
template struct S_BufReleaseG<0x651bf0, 4>;
// FUNCTION: SpinTires.exe 0x00651c30 ?Release@?$S_BufReleaseG@$0GFBMDA@$03@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x28 DIR32 _g_S_Allocator_c9d034
template struct S_BufReleaseG<0x651c30, 4>;
// FUNCTION: SpinTires.exe 0x00652af0 ?Release@?$S_BufReleaseA@$0GFCKPA@$07@@QAEXPAUS_BufAlloc@@@Z size=60
template struct S_BufReleaseA<0x652af0, 8>;
// FUNCTION: SpinTires.exe 0x00652b80 ?Release@?$S_BufReleaseG@$0GFCLIA@$07@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x2a DIR32 _g_S_Allocator_c9d034
template struct S_BufReleaseG<0x652b80, 8>;
// FUNCTION: SpinTires.exe 0x00652bc0 ?Release@?$S_BufReleaseG@$0GFCLMA@$07@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x2a DIR32 _g_S_Allocator_c9d034
template struct S_BufReleaseG<0x652bc0, 8>;
// FUNCTION: SpinTires.exe 0x00653100 ?Release@?$S_BufReleaseG@$0GFDBAA@$03@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x28 DIR32 _g_S_Allocator_c9d034
template struct S_BufReleaseG<0x653100, 4>;
// FUNCTION: SpinTires.exe 0x00653190 ?Release@?$S_BufReleaseG@$0GFDBJA@$03@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x28 DIR32 _g_S_Allocator_c9d034
template struct S_BufReleaseG<0x653190, 4>;
// FUNCTION: SpinTires.exe 0x006531d0 ?Release@?$S_BufReleaseG@$0GFDBNA@$0BI@@@QAEXXZ size=66
// RELOC: 0x15 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x2d DIR32 _g_S_Allocator_c9d034
template struct S_BufReleaseG<0x6531d0, 24>;
// FUNCTION: SpinTires.exe 0x00655e40 ?Release@?$S_BufReleaseG@$0GFFOEA@$0BA@@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x27 DIR32 _g_S_Allocator_c9d034
template struct S_BufReleaseG<0x655e40, 16>;
// FUNCTION: SpinTires.exe 0x0065a4e0 ?Release@?$S_BufReleaseA@$0GFKEOA@$07@@QAEXPAUS_BufAlloc@@@Z size=60
template struct S_BufReleaseA<0x65a4e0, 8>;
// FUNCTION: SpinTires.exe 0x0065a520 ?Release@?$S_BufReleaseA@$0GFKFCA@$0BA@@@QAEXPAUS_BufAlloc@@@Z size=57
template struct S_BufReleaseA<0x65a520, 16>;
// FUNCTION: SpinTires.exe 0x0065a560 ?Release@?$S_BufReleaseA@$0GFKFGA@$07@@QAEXPAUS_BufAlloc@@@Z size=60
template struct S_BufReleaseA<0x65a560, 8>;
// FUNCTION: SpinTires.exe 0x0065a5a0 ?Release@?$S_BufReleaseA@$0GFKFKA@$07@@QAEXPAUS_BufAlloc@@@Z size=60
template struct S_BufReleaseA<0x65a5a0, 8>;
// FUNCTION: SpinTires.exe 0x0065a5e0 ?Release@?$S_BufReleaseA@$0GFKFOA@$07@@QAEXPAUS_BufAlloc@@@Z size=60
template struct S_BufReleaseA<0x65a5e0, 8>;
// FUNCTION: SpinTires.exe 0x0065a780 ?Release@?$S_BufReleaseG@$0GFKHIA@$07@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x2a DIR32 _g_S_Allocator_c9d034
template struct S_BufReleaseG<0x65a780, 8>;
// FUNCTION: SpinTires.exe 0x0065a7c0 ?Release@?$S_BufReleaseG@$0GFKHMA@$0BA@@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x27 DIR32 _g_S_Allocator_c9d034
template struct S_BufReleaseG<0x65a7c0, 16>;
// FUNCTION: SpinTires.exe 0x0065a800 ?Release@?$S_BufReleaseG@$0GFKIAA@$07@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x2a DIR32 _g_S_Allocator_c9d034
template struct S_BufReleaseG<0x65a800, 8>;
// FUNCTION: SpinTires.exe 0x0065a840 ?Release@?$S_BufReleaseG@$0GFKIEA@$07@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x2a DIR32 _g_S_Allocator_c9d034
template struct S_BufReleaseG<0x65a840, 8>;
// FUNCTION: SpinTires.exe 0x0065a880 ?Release@?$S_BufReleaseG@$0GFKIIA@$07@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x2a DIR32 _g_S_Allocator_c9d034
template struct S_BufReleaseG<0x65a880, 8>;
// FUNCTION: SpinTires.exe 0x0065a900 ?Release@?$S_BufReleaseG@$0GFKJAA@$07@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x2a DIR32 _g_S_Allocator_c9d034
template struct S_BufReleaseG<0x65a900, 8>;
// FUNCTION: SpinTires.exe 0x0065a940 ?Release@?$S_BufReleaseG@$0GFKJEA@$0BA@@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x27 DIR32 _g_S_Allocator_c9d034
template struct S_BufReleaseG<0x65a940, 16>;
// FUNCTION: SpinTires.exe 0x0065a980 ?Release@?$S_BufReleaseG@$0GFKJIA@$07@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x2a DIR32 _g_S_Allocator_c9d034
template struct S_BufReleaseG<0x65a980, 8>;
// FUNCTION: SpinTires.exe 0x0065a9c0 ?Release@?$S_BufReleaseG@$0GFKJMA@$07@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x2a DIR32 _g_S_Allocator_c9d034
template struct S_BufReleaseG<0x65a9c0, 8>;
// FUNCTION: SpinTires.exe 0x0065aa00 ?Release@?$S_BufReleaseG@$0GFKKAA@$07@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x2a DIR32 _g_S_Allocator_c9d034
template struct S_BufReleaseG<0x65aa00, 8>;

template<int Tag> void __stdcall EmptyStd4(int) {}
template<int Tag> void __stdcall EmptyStd8(int, int) {}
template void __stdcall EmptyStd8<0x653f80>(int, int);
// FUNCTION: SpinTires.exe 0x00646860 ??$GetU32@$0GEGIGA@$0A@@@YIIPAX@Z size=3
template u32 __fastcall GetU32<0x646860, 0>(void*);
// FUNCTION: SpinTires.exe 0x0064bac0 ??$GetU32@$0GELKMA@$0A@@@YIIPAX@Z size=3
template u32 __fastcall GetU32<0x64bac0, 0>(void*);
// FUNCTION: SpinTires.exe 0x0064baf0 ??$GetU32@$0GELKPA@$0A@@@YIIPAX@Z size=3
template u32 __fastcall GetU32<0x64baf0, 0>(void*);
// FUNCTION: SpinTires.exe 0x0064bb00 ??$GetU32@$0GELLAA@$0A@@@YIIPAX@Z size=3
template u32 __fastcall GetU32<0x64bb00, 0>(void*);
// FUNCTION: SpinTires.exe 0x0064bb20 ??$GetU32@$0GELLCA@$0A@@@YIIPAX@Z size=3
template u32 __fastcall GetU32<0x64bb20, 0>(void*);
// FUNCTION: SpinTires.exe 0x0064bb30 ??$GetU32@$0GELLDA@$0A@@@YIIPAX@Z size=3
template u32 __fastcall GetU32<0x64bb30, 0>(void*);
// FUNCTION: SpinTires.exe 0x0064d0a0 ??$GetU32@$0GENAKA@$0A@@@YIIPAX@Z size=3
template u32 __fastcall GetU32<0x64d0a0, 0>(void*);
// FUNCTION: SpinTires.exe 0x0064d0c0 ??$GetU32@$0GENAMA@$0A@@@YIIPAX@Z size=3
template u32 __fastcall GetU32<0x64d0c0, 0>(void*);
// FUNCTION: SpinTires.exe 0x006542b0 ??$GetU32@$0GFECLA@$0A@@@YIIPAX@Z size=3
template u32 __fastcall GetU32<0x6542b0, 0>(void*);
// FUNCTION: SpinTires.exe 0x00654400 ??$GetU32@$0GFEEAA@$0A@@@YIIPAX@Z size=3
template u32 __fastcall GetU32<0x654400, 0>(void*);
// FUNCTION: SpinTires.exe 0x0065f930 ??$GetU32@$0GFPJDA@$0A@@@YIIPAX@Z size=3
template u32 __fastcall GetU32<0x65f930, 0>(void*);
// FUNCTION: SpinTires.exe 0x0065f9a0 ??$GetU32@$0GFPJKA@$0A@@@YIIPAX@Z size=3
template u32 __fastcall GetU32<0x65f9a0, 0>(void*);
// FUNCTION: SpinTires.exe 0x0065f9b0 ??$GetU32@$0GFPJLA@$0A@@@YIIPAX@Z size=3
template u32 __fastcall GetU32<0x65f9b0, 0>(void*);
// FUNCTION: SpinTires.exe 0x0065fae0 ??$GetU32@$0GFPKOA@$0A@@@YIIPAX@Z size=3
template u32 __fastcall GetU32<0x65fae0, 0>(void*);
// FUNCTION: SpinTires.exe 0x0065fb00 ??$GetU32@$0GFPLAA@$0A@@@YIIPAX@Z size=3
template u32 __fastcall GetU32<0x65fb00, 0>(void*);
// FUNCTION: SpinTires.exe 0x0065fcb0 ??$GetU32@$0GFPMLA@$0A@@@YIIPAX@Z size=3
template u32 __fastcall GetU32<0x65fcb0, 0>(void*);
// FUNCTION: SpinTires.exe 0x0064aad0 ??$EmptyStd4@$0GEKKNA@@@YGXH@Z size=3
template void __stdcall EmptyStd4<0x64aad0>(int);
// FUNCTION: SpinTires.exe 0x0064aaf0 ??$EmptyStd4@$0GEKKPA@@@YGXH@Z size=3
template void __stdcall EmptyStd4<0x64aaf0>(int);
// FUNCTION: SpinTires.exe 0x00653f80 ??$EmptyStd8@$0GFDPIA@@@YGXHH@Z size=3
template void __stdcall EmptyStd8<0x653f80>(int, int);
// FUNCTION: SpinTires.exe 0x006574f0 ??$EmptyStd8@$0GFHEPA@@@YGXHH@Z size=3
template void __stdcall EmptyStd8<0x6574f0>(int, int);
// FUNCTION: SpinTires.exe 0x00658040 ??$EmptyStd8@$0GFIAEA@@@YGXHH@Z size=3
template void __stdcall EmptyStd8<0x658040>(int, int);
// FUNCTION: SpinTires.exe 0x006581d0 ??$EmptyStd8@$0GFIBNA@@@YGXHH@Z size=3
template void __stdcall EmptyStd8<0x6581d0>(int, int);
// FUNCTION: SpinTires.exe 0x00658340 ??$EmptyStd8@$0GFIDEA@@@YGXHH@Z size=3
template void __stdcall EmptyStd8<0x658340>(int, int);

// Scaled-index virtual forwarders (tail-call thunks).
struct S_ThunkBase {
    virtual void P0() {} virtual void P1() {} virtual void P2() {} virtual void P3() {}
    virtual void Slot(int, int) = 0; // vtable +0x10
};
template<int Tag, int Scale> struct S_TailThunk : S_ThunkBase {
    void Fwd(int a, int index);
};
template<int Tag, int Scale> void S_TailThunk<Tag, Scale>::Fwd(int a, int index) {
    Slot(a, index * Scale);
}
// FUNCTION: SpinTires.exe 0x00644790 ?Fwd@?$S_TailThunk@$0GEEHJA@$03@@QAEXHH@Z size=19
template struct S_TailThunk<0x644790, 4>;
// FUNCTION: SpinTires.exe 0x006447c0 ?Fwd@?$S_TailThunk@$0GEEHMA@$03@@QAEXHH@Z size=19
template struct S_TailThunk<0x6447c0, 4>;
// FUNCTION: SpinTires.exe 0x00646980 ?Fwd@?$S_TailThunk@$0GEGJIA@$07@@QAEXHH@Z size=21
template struct S_TailThunk<0x646980, 8>;
// FUNCTION: SpinTires.exe 0x00646a20 ?Fwd@?$S_TailThunk@$0GEGKCA@$0M@@@QAEXHH@Z size=22
template struct S_TailThunk<0x646a20, 12>;
// FUNCTION: SpinTires.exe 0x00646a50 ?Fwd@?$S_TailThunk@$0GEGKFA@$03@@QAEXHH@Z size=19
template struct S_TailThunk<0x646a50, 4>;
// FUNCTION: SpinTires.exe 0x00646ac0 ?Fwd@?$S_TailThunk@$0GEGKMA@$03@@QAEXHH@Z size=19
template struct S_TailThunk<0x646ac0, 4>;
// FUNCTION: SpinTires.exe 0x00649e10 ?Fwd@?$S_TailThunk@$0GEJOBA@$03@@QAEXHH@Z size=19
template struct S_TailThunk<0x649e10, 4>;
// FUNCTION: SpinTires.exe 0x0064a220 ?Fwd@?$S_TailThunk@$0GEKCCA@$0M@@@QAEXHH@Z size=22
template struct S_TailThunk<0x64a220, 12>;
// FUNCTION: SpinTires.exe 0x0064bbf0 ?Fwd@?$S_TailThunk@$0GELLPA@$03@@QAEXHH@Z size=19
template struct S_TailThunk<0x64bbf0, 4>;
// FUNCTION: SpinTires.exe 0x0064fb90 ?Fwd@?$S_TailThunk@$0GEPLJA@$0BA@@@QAEXHH@Z size=18
template struct S_TailThunk<0x64fb90, 16>;
// FUNCTION: SpinTires.exe 0x00651a80 ?Fwd@?$S_TailThunk@$0GFBKIA@$03@@QAEXHH@Z size=19
template struct S_TailThunk<0x651a80, 4>;
// FUNCTION: SpinTires.exe 0x006528d0 ?Fwd@?$S_TailThunk@$0GFCINA@$07@@QAEXHH@Z size=21
template struct S_TailThunk<0x6528d0, 8>;
// FUNCTION: SpinTires.exe 0x00652d90 ?Fwd@?$S_TailThunk@$0GFCNJA@$0BI@@@QAEXHH@Z size=24
template struct S_TailThunk<0x652d90, 24>;
// FUNCTION: SpinTires.exe 0x00659300 ?Fwd@?$S_TailThunk@$0GFJDAA@$07@@QAEXHH@Z size=21
template struct S_TailThunk<0x659300, 8>;
// FUNCTION: SpinTires.exe 0x00659320 ?Fwd@?$S_TailThunk@$0GFJDCA@$0BA@@@QAEXHH@Z size=18
template struct S_TailThunk<0x659320, 16>;
// FUNCTION: SpinTires.exe 0x00659340 ?Fwd@?$S_TailThunk@$0GFJDEA@$07@@QAEXHH@Z size=21
template struct S_TailThunk<0x659340, 8>;
// FUNCTION: SpinTires.exe 0x00659370 ?Fwd@?$S_TailThunk@$0GFJDHA@$07@@QAEXHH@Z size=21
template struct S_TailThunk<0x659370, 8>;
// FUNCTION: SpinTires.exe 0x006593b0 ?Fwd@?$S_TailThunk@$0GFJDLA@$07@@QAEXHH@Z size=21
template struct S_TailThunk<0x6593b0, 8>;
// FUNCTION: SpinTires.exe 0x0065fcc0 ?Fwd@?$S_TailThunk@$0GFPMMA@$0CA@@@QAEXHH@Z size=18
template struct S_TailThunk<0x65fcc0, 32>;

extern "C" u32 g_S_Vtbl_bece58[];
extern "C" u32 g_S_Vtbl_bf54a0[];
extern "C" u32 g_S_Vtbl_bf54c4[];
extern "C" u32 g_S_Vtbl_bf5644[];
extern "C" u32 g_S_cc1b04;
extern "C" u32 g_S_cc1b08;
extern "C" u32 g_S_cc1b0c;
extern "C" u32 g_S_cc1b10;
extern "C" u32 g_S_cc1b14;
extern "C" u32 g_S_cc1b18;
extern "C" u32 g_S_cc1b1c;
extern "C" u32 g_S_ccabbc;
extern "C" u32 g_S_ccac10;
// FUNCTION: SpinTires.exe 0x0064aa90 ?SetVtbl_64aa90@@YIXPAX@Z size=7
// RELOC: 0x2 DIR32 _g_S_Vtbl_bf54a0
void __fastcall SetVtbl_64aa90(void* p) { *(u32*)p = (u32)g_S_Vtbl_bf54a0; }
// FUNCTION: SpinTires.exe 0x0064ab00 ?SetVtbl_64ab00@@YIXPAX@Z size=7
// RELOC: 0x2 DIR32 _g_S_Vtbl_bf54c4
void __fastcall SetVtbl_64ab00(void* p) { *(u32*)p = (u32)g_S_Vtbl_bf54c4; }
// FUNCTION: SpinTires.exe 0x0064df30 ?SetVtbl_64df30@@YIXPAX@Z size=7
// RELOC: 0x2 DIR32 _g_S_Vtbl_bf5644
void __fastcall SetVtbl_64df30(void* p) { *(u32*)p = (u32)g_S_Vtbl_bf5644; }
// FUNCTION: SpinTires.exe 0x00654260 ?SetVtbl_654260@@YIXPAX@Z size=7
// RELOC: 0x2 DIR32 _g_S_Vtbl_bece58
void __fastcall SetVtbl_654260(void* p) { *(u32*)p = (u32)g_S_Vtbl_bece58; }
// FUNCTION: SpinTires.exe 0x00654370 ?SetVtbl_654370@@YIXPAX@Z size=7
// RELOC: 0x2 DIR32 _g_S_Vtbl_bece58
void __fastcall SetVtbl_654370(void* p) { *(u32*)p = (u32)g_S_Vtbl_bece58; }
// FUNCTION: SpinTires.exe 0x00646660 ?ReadG_646660@@YAIXZ size=6
// RELOC: 0x1 DIR32 _g_S_cc1b04
u32 __cdecl ReadG_646660() { return g_S_cc1b04; }
// FUNCTION: SpinTires.exe 0x0064b530 ?ReadG_64b530@@YAIXZ size=6
// RELOC: 0x1 DIR32 _g_S_cc1b08
u32 __cdecl ReadG_64b530() { return g_S_cc1b08; }
// FUNCTION: SpinTires.exe 0x00651140 ?ReadG_651140@@YAIXZ size=6
// RELOC: 0x1 DIR32 _g_S_ccac10
u32 __cdecl ReadG_651140() { return g_S_ccac10; }
// FUNCTION: SpinTires.exe 0x006515a0 ?ReadG_6515a0@@YAIXZ size=6
// RELOC: 0x1 DIR32 _g_S_cc1b0c
u32 __cdecl ReadG_6515a0() { return g_S_cc1b0c; }
// FUNCTION: SpinTires.exe 0x00651c70 ?ReadG_651c70@@YAIXZ size=6
// RELOC: 0x1 DIR32 _g_S_cc1b10
u32 __cdecl ReadG_651c70() { return g_S_cc1b10; }
// FUNCTION: SpinTires.exe 0x00652c00 ?ReadG_652c00@@YAIXZ size=6
// RELOC: 0x1 DIR32 _g_S_cc1b14
u32 __cdecl ReadG_652c00() { return g_S_cc1b14; }
// FUNCTION: SpinTires.exe 0x00653b20 ?ReadG_653b20@@YAIXZ size=6
// RELOC: 0x1 DIR32 _g_S_cc1b18
u32 __cdecl ReadG_653b20() { return g_S_cc1b18; }
// FUNCTION: SpinTires.exe 0x00653e30 ?ReadG_653e30@@YAIXZ size=6
// RELOC: 0x1 DIR32 _g_S_cc1b1c
u32 __cdecl ReadG_653e30() { return g_S_cc1b1c; }
// FUNCTION: SpinTires.exe 0x006590b0 ?ReadG_6590b0@@YAIXZ size=6
// RELOC: 0x1 DIR32 _g_S_ccabbc
u32 __cdecl ReadG_6590b0() { return g_S_ccabbc; }

// MI adjustor thunks: the object pointer is stored 8 bytes below `this`.
// BLOCKED (register/schedule, 97.5%): target uses `mov eax,[eax+0xNN]; jmp eax`,
// MSVC 9 single-TU emits `mov edx,[eax+0xNN]; jmp edx` for all 15 instances.
struct S_AdjObj {
    virtual void P0() {} virtual void P1() {} virtual void V8() = 0;
    virtual void Vc() = 0; virtual void V10() = 0; virtual void V14() = 0;
    virtual void V18() = 0; virtual void V1c() = 0; virtual void V20() = 0;
    virtual void V24() = 0; virtual void V28() = 0; virtual void V2c() = 0;
    virtual void V30() = 0; virtual void V34() = 0; virtual void V38() = 0;
    virtual void V3c() = 0; virtual void V40() = 0; virtual void V44() = 0;
    virtual void V48() = 0; virtual void V4c() = 0; virtual void V50() = 0;
};
template<int SlotOff> struct AdjInvoke;
template<> struct AdjInvoke<0x8> {
    static __forceinline void Call(S_AdjObj* p) { p->V8(); }
};
template<> struct AdjInvoke<0xc> {
    static __forceinline void Call(S_AdjObj* p) { p->Vc(); }
};
template<> struct AdjInvoke<0x10> {
    static __forceinline void Call(S_AdjObj* p) { p->V10(); }
};
template<> struct AdjInvoke<0x18> {
    static __forceinline void Call(S_AdjObj* p) { p->V18(); }
};
template<> struct AdjInvoke<0x1c> {
    static __forceinline void Call(S_AdjObj* p) { p->V1c(); }
};
template<> struct AdjInvoke<0x20> {
    static __forceinline void Call(S_AdjObj* p) { p->V20(); }
};
template<> struct AdjInvoke<0x2c> {
    static __forceinline void Call(S_AdjObj* p) { p->V2c(); }
};
template<> struct AdjInvoke<0x30> {
    static __forceinline void Call(S_AdjObj* p) { p->V30(); }
};
template<> struct AdjInvoke<0x34> {
    static __forceinline void Call(S_AdjObj* p) { p->V34(); }
};
template<> struct AdjInvoke<0x38> {
    static __forceinline void Call(S_AdjObj* p) { p->V38(); }
};
template<> struct AdjInvoke<0x3c> {
    static __forceinline void Call(S_AdjObj* p) { p->V3c(); }
};
template<> struct AdjInvoke<0x40> {
    static __forceinline void Call(S_AdjObj* p) { p->V40(); }
};
template<> struct AdjInvoke<0x48> {
    static __forceinline void Call(S_AdjObj* p) { p->V48(); }
};
template<> struct AdjInvoke<0x4c> {
    static __forceinline void Call(S_AdjObj* p) { p->V4c(); }
};
template<> struct AdjInvoke<0x50> {
    static __forceinline void Call(S_AdjObj* p) { p->V50(); }
};
template<int Tag, int SlotOff> struct S_AdjThunk {
    void Fwd();
};
template<int Tag, int SlotOff> void S_AdjThunk<Tag, SlotOff>::Fwd() {
    AdjInvoke<SlotOff>::Call(*(S_AdjObj**)((char*)this - 8));
}
// FUNCTION: SpinTires.exe 0x00653bb0 ?Fwd@?$S_AdjThunk@$0GFDLLA@$07@@QAEXXZ size=10
template struct S_AdjThunk<0x653bb0, 0x8>;
// FUNCTION: SpinTires.exe 0x00653bc0 ?Fwd@?$S_AdjThunk@$0GFDLMA@$0M@@@QAEXXZ size=10
template struct S_AdjThunk<0x653bc0, 0xc>;
// FUNCTION: SpinTires.exe 0x00653bd0 ?Fwd@?$S_AdjThunk@$0GFDLNA@$0EM@@@QAEXXZ size=10
template struct S_AdjThunk<0x653bd0, 0x4c>;
// FUNCTION: SpinTires.exe 0x00653be0 ?Fwd@?$S_AdjThunk@$0GFDLOA@$0EI@@@QAEXXZ size=10
template struct S_AdjThunk<0x653be0, 0x48>;
// FUNCTION: SpinTires.exe 0x00653bf0 ?Fwd@?$S_AdjThunk@$0GFDLPA@$0BA@@@QAEXXZ size=10
template struct S_AdjThunk<0x653bf0, 0x10>;
// FUNCTION: SpinTires.exe 0x00653c20 ?Fwd@?$S_AdjThunk@$0GFDMCA@$0BM@@@QAEXXZ size=10
template struct S_AdjThunk<0x653c20, 0x1c>;
// FUNCTION: SpinTires.exe 0x00653c30 ?Fwd@?$S_AdjThunk@$0GFDMDA@$0BI@@@QAEXXZ size=10
template struct S_AdjThunk<0x653c30, 0x18>;
// FUNCTION: SpinTires.exe 0x00653c40 ?Fwd@?$S_AdjThunk@$0GFDMEA@$0CA@@@QAEXXZ size=10
template struct S_AdjThunk<0x653c40, 0x20>;
// FUNCTION: SpinTires.exe 0x00653cb0 ?Fwd@?$S_AdjThunk@$0GFDMLA@$0CM@@@QAEXXZ size=10
template struct S_AdjThunk<0x653cb0, 0x2c>;
// FUNCTION: SpinTires.exe 0x00653cc0 ?Fwd@?$S_AdjThunk@$0GFDMMA@$0DA@@@QAEXXZ size=10
template struct S_AdjThunk<0x653cc0, 0x30>;
// FUNCTION: SpinTires.exe 0x00653cd0 ?Fwd@?$S_AdjThunk@$0GFDMNA@$0DE@@@QAEXXZ size=10
template struct S_AdjThunk<0x653cd0, 0x34>;
// FUNCTION: SpinTires.exe 0x00653ce0 ?Fwd@?$S_AdjThunk@$0GFDMOA@$0DI@@@QAEXXZ size=10
template struct S_AdjThunk<0x653ce0, 0x38>;
// FUNCTION: SpinTires.exe 0x00653cf0 ?Fwd@?$S_AdjThunk@$0GFDMPA@$0DM@@@QAEXXZ size=10
template struct S_AdjThunk<0x653cf0, 0x3c>;
// FUNCTION: SpinTires.exe 0x00653d00 ?Fwd@?$S_AdjThunk@$0GFDNAA@$0EA@@@QAEXXZ size=10
template struct S_AdjThunk<0x653d00, 0x40>;
// FUNCTION: SpinTires.exe 0x00653d10 ?Fwd@?$S_AdjThunk@$0GFDNBA@$0FA@@@QAEXXZ size=10
template struct S_AdjThunk<0x653d10, 0x50>;
// Three-word struct swap (thiscall, one stack argument).
template<int Tag> struct S_Swap3 {
    u32 m_a, m_b, m_c;
    void Swap(S_Swap3* other);
};
template<int Tag> void S_Swap3<Tag>::Swap(S_Swap3* other) {
    u32 t = m_a; m_a = other->m_a; other->m_a = t;
    t = m_b; m_b = other->m_b; other->m_b = t;
    t = m_c; m_c = other->m_c; other->m_c = t;
}
// FUNCTION: SpinTires.exe 0x0065f9c0 ?Swap@?$S_Swap3@$0GFPJMA@@@QAEXPAU1@@Z size=41
template struct S_Swap3<0x65f9c0>;
// FUNCTION: SpinTires.exe 0x0065fab0 ?Swap@?$S_Swap3@$0GFPKLA@@@QAEXPAU1@@Z size=41
template struct S_Swap3<0x65fab0>;
// FUNCTION: SpinTires.exe 0x0065fce0 ?Swap@?$S_Swap3@$0GFPMOA@@@QAEXPAU1@@Z size=41
template struct S_Swap3<0x65fce0>;

// Enclosing-object tail-call thunks (0x00651c80 family).
// BLOCKED (codegen residue, 70%): target emits `sub ecx,0x8; jmp`, MSVC 9
// single-TU emits `add ecx,-0x8; jmp` for all three instances.
// Enclosing-object tail-call thunks (sub ecx,8; jmp callee).
struct S_Call651cc0 { int m_pad[2]; S_TLS49Val* F(int); };
template<int Tag> struct S_Sub8Thunk {
    int m_pad[2];
    S_TLS49Val* Fwd(int flags);
};
template<int Tag> S_TLS49Val* S_Sub8Thunk<Tag>::Fwd(int flags) {
    return ((S_Call651cc0*)this)[-1].F(flags);
}
// FUNCTION: SpinTires.exe 0x00651c80 ?Fwd@?$S_Sub8Thunk@$0GFBMIA@@@QAEPAUS_TLS49Val@@H@Z size=8
// RELOC: 0x4 REL32 ?F@S_Call651cc0@@QAEPAUS_TLS49Val@@H@Z
template struct S_Sub8Thunk<0x651c80>;

// Swap-remove of N-word elements (0x00646d50 family): 79.2% near-match,
// register/schedule residue (target computes a byte delta and runs a Words
// dword-copy loop; single-TU MSVC 9 computes an element delta instead).
template<int Tag, int Words> struct S_RemoveAt {
    int* m_data;
    int m_count;
    void RemoveAt(int index);
};
template<int Tag, int Words> void S_RemoveAt<Tag, Words>::RemoveAt(int index) {
    --m_count;
    if (m_count != index) {
        int* dst = m_data + index * Words;
        int* src = m_data + m_count * Words;
        int n = (m_count - index) * Words;
        for (int i = 0; i < n; ++i) {
            dst[i] = src[i];
        }
    }
}
// FUNCTION: SpinTires.exe 0x00646d50 ?RemoveAt@?$S_RemoveAt@$0GEGNFA@$01@@QAEXH@Z size=49
template struct S_RemoveAt<0x646d50, 2>;

// Capacity reservation via allocator virtual slot +0x0c.
struct S_ResAlloc {
    virtual void P0() {} virtual void P1() {} virtual void P2() {}
    virtual u32 Reserve(int* bytes) = 0; // vtable +0x0c
};
struct S_ResReq { u32 m_count; };
template<int Tag> struct S_Reserve : S_ResAlloc {
    u32 F(S_ResReq* req);
};
template<int Tag> u32 S_Reserve<Tag>::F(S_ResReq* req) {
    int bytes = req->m_count * 4;
    u32 ret = Reserve(&bytes);
    req->m_count = bytes / 4;
    return ret;
}
// FUNCTION: SpinTires.exe 0x006469d0 ?F@?$S_Reserve@$0GEGJNA@@@QAEIPAUS_ResReq@@@Z size=50
template u32 S_Reserve<0x6469d0>::F(S_ResReq*);
// FUNCTION: SpinTires.exe 0x00652d40 ?F@?$S_Reserve@$0GFCNEA@@@QAEIPAUS_ResReq@@@Z size=50
template u32 S_Reserve<0x652d40>::F(S_ResReq*);

struct S_Call652c50 { S_TLS49Val* F(int); };
struct S_Call653b70 { S_TLS49Val* F(int); };
// FUNCTION: SpinTires.exe 0x00652c10 ?Fwd@?$S_Sub8Thunk@$0GFCMBA@@@QAEPAUS_TLS49Val@@H@Z size=8
// RELOC: 0x4 REL32 ?F@S_Call652c50@@QAEPAUS_TLS49Val@@H@Z
template S_TLS49Val* S_Sub8Thunk<0x652c10>::Fwd(int);
// FUNCTION: SpinTires.exe 0x00653b30 ?Fwd@?$S_Sub8Thunk@$0GFDLDA@@@QAEPAUS_TLS49Val@@H@Z size=8
// RELOC: 0x4 REL32 ?F@S_Call653b70@@QAEPAUS_TLS49Val@@H@Z
template S_TLS49Val* S_Sub8Thunk<0x653b30>::Fwd(int);

// ---------------------------------------------------------------------------
// Documented walls in this unit's newly excavated stratum:
//   * 0x00647870..0x006485e0 multicast family: 21 MATCH; 0x00648580 Remove is
//     79.9% (register/schedule: `mov edi,[esp+0xc]` vs `mov ebx,[esp+0xc]`).
//   * 0x00653bb0..0x00653d10 MI adjustor thunks (15 x 10B): 97.5%, register
//     residue `mov edx,[eax+0xNN]; jmp edx` vs `mov eax,[eax+0xNN]; jmp eax`.
//   * 0x00646d50 swap-remove (49B): 79.2%, register/schedule residue (target
//     computes a byte delta with a Words dword-copy loop).
//   * 0x00651c80/0x00652c10/0x00653b30 enclosing-object thunks (3 x 8B):
//     70.0%, codegen residue `sub ecx,0x8` vs `add ecx,-0x8`.
//   * 0x00647780/0x006477a0/0x0065aac0/0x0065aae0 (23B): FUCOMI+FCMOV selects,
//     unwallable with MSVC 9.0 SP1 (PROJECT.md §5.8 item 8).
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Third-pass coverage: sqrt/rsqrt clones (same shape as 0x006477c0/0x006477e0).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0064bc10 _FUN_0064bc10 size=18
// RELOC: 0x5 REL32 __CIsqrt
extern "C" float __cdecl FUN_0064bc10(float x) { return sqrtf(x); }
// FUNCTION: SpinTires.exe 0x0064bc30 _FUN_0064bc30 size=30
// RELOC: 0x5 REL32 __CIsqrt
extern "C" float __cdecl FUN_0064bc30(float x) { return 1.0f / sqrtf(x); }
// FUNCTION: SpinTires.exe 0x006556b0 _FUN_006556b0 size=18
// RELOC: 0x5 REL32 __CIsqrt
extern "C" float __cdecl FUN_006556b0(float x) { return sqrtf(x); }
// FUNCTION: SpinTires.exe 0x006556d0 _FUN_006556d0 size=30
// RELOC: 0x5 REL32 __CIsqrt
extern "C" float __cdecl FUN_006556d0(float x) { return 1.0f / sqrtf(x); }
// FUNCTION: SpinTires.exe 0x00657500 _FUN_00657500 size=18
// RELOC: 0x5 REL32 __CIsqrt
extern "C" float __cdecl FUN_00657500(float x) { return sqrtf(x); }
// FUNCTION: SpinTires.exe 0x00657520 _FUN_00657520 size=30
// RELOC: 0x5 REL32 __CIsqrt
extern "C" float __cdecl FUN_00657520(float x) { return 1.0f / sqrtf(x); }
// FUNCTION: SpinTires.exe 0x00658350 _FUN_00658350 size=18
// RELOC: 0x5 REL32 __CIsqrt
extern "C" float __cdecl FUN_00658350(float x) { return sqrtf(x); }
// FUNCTION: SpinTires.exe 0x00658370 _FUN_00658370 size=30
// RELOC: 0x5 REL32 __CIsqrt
extern "C" float __cdecl FUN_00658370(float x) { return 1.0f / sqrtf(x); }

// ---------------------------------------------------------------------------
// 5-byte pure tail-call forwarders (jmp target).
// ---------------------------------------------------------------------------

extern "C" void __cdecl FUN_00595ad0();
extern "C" void __cdecl FUN_008bdcf0();
extern "C" void __cdecl FUN_005be260();
extern "C" void __cdecl FUN_008bcfa0();
extern "C" void __cdecl FUN_00595590();
extern "C" void __cdecl FUN_005bf630();
extern "C" void __cdecl FUN_005bf2b0();
extern "C" void __cdecl FUN_0065aa70();

// FUNCTION: SpinTires.exe 0x0064a240 _FUN_0064a240 size=5
// RELOC: 0x1 REL32 _FUN_00595ad0
extern "C" void __cdecl FUN_0064a240() { FUN_00595ad0(); }
// FUNCTION: SpinTires.exe 0x0064ab60 _FUN_0064ab60 size=5
// RELOC: 0x1 REL32 _FUN_008bdcf0
extern "C" void __cdecl FUN_0064ab60() { FUN_008bdcf0(); }
// FUNCTION: SpinTires.exe 0x0064b610 _FUN_0064b610 size=5
// RELOC: 0x1 REL32 _FUN_005be260
extern "C" void __cdecl FUN_0064b610() { FUN_005be260(); }
// FUNCTION: SpinTires.exe 0x0064b620 _FUN_0064b620 size=5
// RELOC: 0x1 REL32 _FUN_008bcfa0
extern "C" void __cdecl FUN_0064b620() { FUN_008bcfa0(); }
// FUNCTION: SpinTires.exe 0x0064bad0 _FUN_0064bad0 size=5
// RELOC: 0x1 REL32 _FUN_00595590
extern "C" void __cdecl FUN_0064bad0() { FUN_00595590(); }
// FUNCTION: SpinTires.exe 0x0064fa40 _FUN_0064fa40 size=5
// RELOC: 0x1 REL32 _FUN_005bf630
extern "C" void __cdecl FUN_0064fa40() { FUN_005bf630(); }
// FUNCTION: SpinTires.exe 0x00652750 _FUN_00652750 size=5
// RELOC: 0x1 REL32 _FUN_005bf2b0
extern "C" void __cdecl FUN_00652750() { FUN_005bf2b0(); }
// FUNCTION: SpinTires.exe 0x00654ec0 _FUN_00654ec0 size=5
// RELOC: 0x1 REL32 _FUN_0065aa70
extern "C" void __cdecl FUN_00654ec0() { FUN_0065aa70(); }
// FUNCTION: SpinTires.exe 0x006555c0 _FUN_006555c0 size=5
// RELOC: 0x1 REL32 _FUN_0065aa70
extern "C" void __cdecl FUN_006555c0() { FUN_0065aa70(); }
// FUNCTION: SpinTires.exe 0x00655d40 _FUN_00655d40 size=5
// RELOC: 0x1 REL32 _FUN_0065aa70
extern "C" void __cdecl FUN_00655d40() { FUN_0065aa70(); }
// FUNCTION: SpinTires.exe 0x00656ad0 _FUN_00656ad0 size=5
// RELOC: 0x1 REL32 _FUN_0065aa70
extern "C" void __cdecl FUN_00656ad0() { FUN_0065aa70(); }
// FUNCTION: SpinTires.exe 0x00657470 _FUN_00657470 size=5
// RELOC: 0x1 REL32 _FUN_0065aa70
extern "C" void __cdecl FUN_00657470() { FUN_0065aa70(); }
// FUNCTION: SpinTires.exe 0x00657fc0 _FUN_00657fc0 size=5
// RELOC: 0x1 REL32 _FUN_0065aa70
extern "C" void __cdecl FUN_00657fc0() { FUN_0065aa70(); }
// FUNCTION: SpinTires.exe 0x00658150 _FUN_00658150 size=5
// RELOC: 0x1 REL32 _FUN_0065aa70
extern "C" void __cdecl FUN_00658150() { FUN_0065aa70(); }
// FUNCTION: SpinTires.exe 0x006582c0 _FUN_006582c0 size=5
// RELOC: 0x1 REL32 _FUN_0065aa70
extern "C" void __cdecl FUN_006582c0() { FUN_0065aa70(); }
// FUNCTION: SpinTires.exe 0x00658d00 _FUN_00658d00 size=5
// RELOC: 0x1 REL32 _FUN_0065aa70
extern "C" void __cdecl FUN_00658d00() { FUN_0065aa70(); }
// FUNCTION: SpinTires.exe 0x00658fe0 _FUN_00658fe0 size=5
// RELOC: 0x1 REL32 _FUN_0065aa70
extern "C" void __cdecl FUN_00658fe0() { FUN_0065aa70(); }

// ---------------------------------------------------------------------------
// Literal / global address getters (mov eax, imm32; ret).
// ---------------------------------------------------------------------------

extern "C" char g_S_Str_bf502c[];
extern "C" char g_S_Str_bf503c[];
extern "C" char g_S_Str_bf57d0[];
extern "C" char g_S_Str_bf584c[];
extern "C" char g_S_Str_bf5890[];
extern "C" u32 g_S_Obj_c9d040;

// FUNCTION: SpinTires.exe 0x00646640 ?Str_bf502c@@YAPADXZ size=6
// RELOC: 0x1 DIR32 _g_S_Str_bf502c
char* __cdecl Str_bf502c() { return g_S_Str_bf502c; }
// FUNCTION: SpinTires.exe 0x00646650 ?Str_bf503c@@YAPADXZ size=6
// RELOC: 0x1 DIR32 _g_S_Str_bf503c
char* __cdecl Str_bf503c() { return g_S_Str_bf503c; }
// FUNCTION: SpinTires.exe 0x0064d040 ?Obj_c9d040@@YAPAXXZ size=6
// RELOC: 0x1 DIR32 _g_S_Obj_c9d040
void* __cdecl Obj_c9d040() { return &g_S_Obj_c9d040; }
// FUNCTION: SpinTires.exe 0x00651470 ?Str_bf57d0@@YAPADXZ size=6
// RELOC: 0x1 DIR32 _g_S_Str_bf57d0
char* __cdecl Str_bf57d0() { return g_S_Str_bf57d0; }
// FUNCTION: SpinTires.exe 0x00651d20 ?Str_bf584c@@YAPADXZ size=6
// RELOC: 0x1 DIR32 _g_S_Str_bf584c
char* __cdecl Str_bf584c() { return g_S_Str_bf584c; }
// FUNCTION: SpinTires.exe 0x00652c90 ?Str_bf5890@@YAPADXZ size=6
// RELOC: 0x1 DIR32 _g_S_Str_bf5890
char* __cdecl Str_bf5890() { return g_S_Str_bf5890; }

// ---------------------------------------------------------------------------
// Global-snapshot registration family (ECX = g_S_cc1b04, call S64a470::F).
// ---------------------------------------------------------------------------

extern "C" void* g_S_Fn_651540;   // SpinTires.exe 0x00651540
extern "C" void* g_S_Fn_651900;   // SpinTires.exe 0x00651900
extern "C" void* g_S_Fn_6526f0;   // SpinTires.exe 0x006526f0
extern "C" void* g_S_Fn_6534c0;   // SpinTires.exe 0x006534c0
extern "C" void* g_S_Fn_653dd0;   // SpinTires.exe 0x00653dd0

struct S64a470 {
    u8 m_pad[0x18];
    int F(const char* name, void* fn);
};

// FUNCTION: SpinTires.exe 0x00651580 ?Reg_651580@@YAXXZ size=27
// RELOC: 0x2 DIR32 _g_S_cc1b04
// RELOC: 0x7 DIR32 _g_S_Fn_651540
// RELOC: 0xc DIR32 _g_S_Str_bf57d0
// RELOC: 0x11 REL32 ?F@S64a470@@QAEHPBDPAX@Z
// RELOC: 0x16 DIR32 _g_S_cc1b0c
void __cdecl Reg_651580() {
    g_S_cc1b0c = ((S64a470*)g_S_cc1b04)->F(g_S_Str_bf57d0, &g_S_Fn_651540);
}
// FUNCTION: SpinTires.exe 0x00651940 ?Reg_651940@@YAXXZ size=27
// RELOC: 0x2 DIR32 _g_S_cc1b04
// RELOC: 0x7 DIR32 _g_S_Fn_651900
// RELOC: 0xc DIR32 _g_S_Str_bf503c
// RELOC: 0x11 REL32 ?F@S64a470@@QAEHPBDPAX@Z
// RELOC: 0x16 DIR32 _g_S_cc1b10
void __cdecl Reg_651940();
void __cdecl Reg_651940() {
    g_S_cc1b10 = ((S64a470*)g_S_cc1b04)->F(g_S_Str_bf503c, &g_S_Fn_651900);
}
// FUNCTION: SpinTires.exe 0x00652730 ?Reg_652730@@YAXXZ size=27
// RELOC: 0x2 DIR32 _g_S_cc1b04
// RELOC: 0x7 DIR32 _g_S_Fn_6526f0
// RELOC: 0xc DIR32 _g_S_Str_bf584c
// RELOC: 0x11 REL32 ?F@S64a470@@QAEHPBDPAX@Z
// RELOC: 0x16 DIR32 _g_S_cc1b14
void __cdecl Reg_652730();
void __cdecl Reg_652730() {
    g_S_cc1b14 = ((S64a470*)g_S_cc1b04)->F(g_S_Str_bf584c, &g_S_Fn_6526f0);
}
// FUNCTION: SpinTires.exe 0x00653500 ?Reg_653500@@YAXXZ size=27
// RELOC: 0x2 DIR32 _g_S_cc1b04
// RELOC: 0x7 DIR32 _g_S_Fn_6534c0
// RELOC: 0xc DIR32 _g_S_Str_bf5890
// RELOC: 0x11 REL32 ?F@S64a470@@QAEHPBDPAX@Z
// RELOC: 0x16 DIR32 _g_S_cc1b18
void __cdecl Reg_653500();
void __cdecl Reg_653500() {
    g_S_cc1b18 = ((S64a470*)g_S_cc1b04)->F(g_S_Str_bf5890, &g_S_Fn_6534c0);
}
// FUNCTION: SpinTires.exe 0x00653e10 ?Reg_653e10@@YAXXZ size=27
// RELOC: 0x2 DIR32 _g_S_cc1b04
// RELOC: 0x7 DIR32 _g_S_Fn_653dd0
// RELOC: 0xc DIR32 _g_S_Str_bf502c
// RELOC: 0x11 REL32 ?F@S64a470@@QAEHPBDPAX@Z
// RELOC: 0x16 DIR32 _g_S_cc1b1c
void __cdecl Reg_653e10();
void __cdecl Reg_653e10() {
    g_S_cc1b1c = ((S64a470*)g_S_cc1b04)->F(g_S_Str_bf502c, &g_S_Fn_653dd0);
}

// ---------------------------------------------------------------------------
// PushBack templates with grow-on-full (FUN_00597460).
// Resolved (Wave 34): 12/12 MATCH via a non-CSE pointer-to-pointer view of the
// element slot (`int* slot = ...; int* const* slotView = &slot; **slotView = *v;`),
// which materialises `lea eax, [base+index*4]; mov edx, [value]; mov [eax], edx`
// in single-TU MSVC 9 without a placement-new null check.
// ---------------------------------------------------------------------------

extern "C" void __cdecl FUN_00597460(S_BufAlloc* alloc, void* self, int elemSize);

template<int Tag> struct S_PushBackA {
    u8* m_first;    // +0x00
    int m_count;    // +0x04
    u32 m_cap;      // +0x08
    void PushBack(S_BufAlloc* alloc, const int* v);
};
DECOMP_OFFSET_ASSERT(S_PushBackA<0>, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S_PushBackA<0>, m_count, 0x04);
DECOMP_OFFSET_ASSERT(S_PushBackA<0>, m_cap, 0x08);

template<int Tag> void S_PushBackA<Tag>::PushBack(S_BufAlloc* alloc, const int* v) {
    if (m_count == (int)(m_cap & 0x3fffffffu)) {
        FUN_00597460(alloc, this, 4);
    }
    int* slot = (int*)m_first + m_count;
    int* const* slotView = &slot;
    **slotView = *v;
    ++m_count;
}

// FUNCTION: SpinTires.exe 0x00644d80 ?PushBack@?$S_PushBackA@$0GEENIA@@@QAEXPAUS_BufAlloc@@PBH@Z size=55
// RELOC: 0x19 REL32 _FUN_00597460
template void S_PushBackA<0x644d80>::PushBack(S_BufAlloc*, const int*);

template<int Tag> struct S_PushBackG {
    u8* m_first;    // +0x00
    int m_count;    // +0x04
    u32 m_cap;      // +0x08
    void PushBack(const int* v);
};
DECOMP_OFFSET_ASSERT(S_PushBackG<0>, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S_PushBackG<0>, m_count, 0x04);
DECOMP_OFFSET_ASSERT(S_PushBackG<0>, m_cap, 0x08);

template<int Tag> void S_PushBackG<Tag>::PushBack(const int* v) {
    if (m_count == (int)(m_cap & 0x3fffffffu)) {
        FUN_00597460((S_BufAlloc*)&g_S_Allocator_c9d034, this, 4);
    }
    int* slot = (int*)m_first + m_count;
    int* const* slotView = &slot;
    **slotView = *v;
    ++m_count;
}

// FUNCTION: SpinTires.exe 0x00644f30 ?PushBack@?$S_PushBackG@$0GEEPDA@@@QAEXPBH@Z size=55
// RELOC: 0x14 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x19 REL32 _FUN_00597460
template void S_PushBackG<0x644f30>::PushBack(const int*);
// FUNCTION: SpinTires.exe 0x00646e30 ?PushBack@?$S_PushBackA@$0GEGODA@@@QAEXPAUS_BufAlloc@@PBH@Z size=55
// RELOC: 0x19 REL32 _FUN_00597460
template void S_PushBackA<0x646e30>::PushBack(S_BufAlloc*, const int*);
// FUNCTION: SpinTires.exe 0x00649e80 ?PushBack@?$S_PushBackA@$0GEJOIA@@@QAEXPAUS_BufAlloc@@PBH@Z size=55
// RELOC: 0x19 REL32 _FUN_00597460
template void S_PushBackA<0x649e80>::PushBack(S_BufAlloc*, const int*);
// FUNCTION: SpinTires.exe 0x0064b380 ?PushBack@?$S_PushBackA@$0GELDIA@@@QAEXPAUS_BufAlloc@@PBH@Z size=55
// RELOC: 0x19 REL32 _FUN_00597460
template void S_PushBackA<0x64b380>::PushBack(S_BufAlloc*, const int*);
// FUNCTION: SpinTires.exe 0x00651b00 ?PushBack@?$S_PushBackA@$0GFBLAA@@@QAEXPAUS_BufAlloc@@PBH@Z size=55
// RELOC: 0x19 REL32 _FUN_00597460
template void S_PushBackA<0x651b00>::PushBack(S_BufAlloc*, const int*);
// FUNCTION: SpinTires.exe 0x00654410 ?PushBack@?$S_PushBackA@$0GFEEBA@@@QAEXPAUS_BufAlloc@@PBH@Z size=55
// RELOC: 0x19 REL32 _FUN_00597460
template void S_PushBackA<0x654410>::PushBack(S_BufAlloc*, const int*);
// FUNCTION: SpinTires.exe 0x00647160 ?PushBack@?$S_PushBackG@$0GEHBGA@@@QAEXPBH@Z size=55
// RELOC: 0x14 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x19 REL32 _FUN_00597460
template void S_PushBackG<0x647160>::PushBack(const int*);
// FUNCTION: SpinTires.exe 0x00649f70 ?PushBack@?$S_PushBackG@$0GEJPHA@@@QAEXPBH@Z size=55
// RELOC: 0x14 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x19 REL32 _FUN_00597460
template void S_PushBackG<0x649f70>::PushBack(const int*);
// FUNCTION: SpinTires.exe 0x0064b4f0 ?PushBack@?$S_PushBackG@$0GELEPA@@@QAEXPBH@Z size=55
// RELOC: 0x14 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x19 REL32 _FUN_00597460
template void S_PushBackG<0x64b4f0>::PushBack(const int*);
// FUNCTION: SpinTires.exe 0x00651bb0 ?PushBack@?$S_PushBackG@$0GFBLLA@@@QAEXPBH@Z size=55
// RELOC: 0x14 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x19 REL32 _FUN_00597460
template void S_PushBackG<0x651bb0>::PushBack(const int*);
// FUNCTION: SpinTires.exe 0x00654560 ?PushBack@?$S_PushBackG@$0GFEFGA@@@QAEXPBH@Z size=55
// RELOC: 0x14 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x19 REL32 _FUN_00597460
template void S_PushBackG<0x654560>::PushBack(const int*);


// ---------------------------------------------------------------------------
// Capacity-doubling reserve template (FUN_005973d0).
// ---------------------------------------------------------------------------

extern "C" int __cdecl FUN_005973d0(S_BufAlloc* alloc, void* self, int count, int elemSize);

template<int Tag, int Elem> struct S_ReserveGrow {
    u8* m_first;    // +0x00
    int m_count;    // +0x04
    u32 m_cap;      // +0x08
    int F(S_BufAlloc* alloc, int count);
};
typedef S_ReserveGrow<0, 0> S_ReserveGrowCheck;
DECOMP_OFFSET_ASSERT(S_ReserveGrowCheck, m_first, 0x00);
DECOMP_OFFSET_ASSERT(S_ReserveGrowCheck, m_count, 0x04);
DECOMP_OFFSET_ASSERT(S_ReserveGrowCheck, m_cap, 0x08);

template<int Tag, int Elem> int S_ReserveGrow<Tag, Elem>::F(S_BufAlloc* alloc, int count) {
    int cap = (int)(m_cap & 0x3fffffffu);
    if (cap < count) {
        int n = cap * 2;
        if (count >= n) {
            n = count;
        }
        return FUN_005973d0(alloc, this, n, Elem);
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x00646a80 ?F@?$S_ReserveGrow@$0GEGKIA@$03@@QAEHPAUS_BufAlloc@@H@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
template int S_ReserveGrow<0x646a80, 4>::F(S_BufAlloc*, int);
// FUNCTION: SpinTires.exe 0x00644e20 ?F@?$S_ReserveGrow@$0GEEOCA@$03@@QAEHPAUS_BufAlloc@@H@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
template int S_ReserveGrow<0x644e20, 4>::F(S_BufAlloc*, int);
// FUNCTION: SpinTires.exe 0x0065fe80 ?F@?$S_ReserveGrow@$0GFPOIA@$03@@QAEHPAUS_BufAlloc@@H@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
template int S_ReserveGrow<0x65fe80, 4>::F(S_BufAlloc*, int);
// FUNCTION: SpinTires.exe 0x00646f20 ?F@?$S_ReserveGrow@$0GEGPCA@$07@@QAEHPAUS_BufAlloc@@H@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
template int S_ReserveGrow<0x646f20, 8>::F(S_BufAlloc*, int);
// FUNCTION: SpinTires.exe 0x0065a620 ?F@?$S_ReserveGrow@$0GFKGCA@$07@@QAEHPAUS_BufAlloc@@H@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
template int S_ReserveGrow<0x65a620, 8>::F(S_BufAlloc*, int);
// FUNCTION: SpinTires.exe 0x0064a6a0 ?F@?$S_ReserveGrow@$0GEKGKA@$0M@@@QAEHPAUS_BufAlloc@@H@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
template int S_ReserveGrow<0x64a6a0, 12>::F(S_BufAlloc*, int);

// ---------------------------------------------------------------------------
// Third-pass small standard-ABI leaves (pairs and triples).
// ---------------------------------------------------------------------------

extern "C" void __cdecl FUN_00595920();
extern "C" void __cdecl FUN_008beb70();

struct S_RetSelfA { int m_pad; S_RetSelfA* F(); };
// FUNCTION: SpinTires.exe 0x0064a200 ?F@S_RetSelfA@@QAEPAU1@XZ size=12
// RELOC: 0x4 REL32 _FUN_00595920
S_RetSelfA* S_RetSelfA::F() { FUN_00595920(); return this; }

struct S_RetSelfB { int m_pad; S_RetSelfB* F(); };
// FUNCTION: SpinTires.exe 0x0064b270 ?F@S_RetSelfB@@QAEPAU1@XZ size=12
// RELOC: 0x4 REL32 _FUN_008beb70
S_RetSelfB* S_RetSelfB::F() { FUN_008beb70(); return this; }

// Stack-slot scratch read after FUN_008bcfd0 (u32 and u8 variants).
extern "C" void __stdcall FUN_008bcfd0(void* out, int size, int count);

// FUNCTION: SpinTires.exe 0x0064ab30 ?ReadU32_ab30@@YAIXZ size=20
// RELOC: 0xb REL32 _FUN_008bcfd0
u32 __cdecl ReadU32_ab30() { u32 v; FUN_008bcfd0(&v, 4, 1); return v; }
// FUNCTION: SpinTires.exe 0x0064dfb0 ?ReadU32_dfb0@@YAIXZ size=20
// RELOC: 0xb REL32 _FUN_008bcfd0
u32 __cdecl ReadU32_dfb0() { u32 v; FUN_008bcfd0(&v, 4, 1); return v; }
// FUNCTION: SpinTires.exe 0x0064d7d0 ?ReadU8_d7d0@@YAEXZ size=21
// RELOC: 0xb REL32 _FUN_008bcfd0
u8 __cdecl ReadU8_d7d0() { u8 v; FUN_008bcfd0(&v, 1, 1); return v; }
// FUNCTION: SpinTires.exe 0x00650740 ?ReadU8_0740@@YAEXZ size=21
// RELOC: 0xb REL32 _FUN_008bcfd0
u8 __cdecl ReadU8_0740() { u8 v; FUN_008bcfd0(&v, 1, 1); return v; }

// stdcall constants (E_NOTIMPL / S_OK style COM stubs).
// FUNCTION: SpinTires.exe 0x0064df40 ?StubZero_df40@@YGHHHH@Z size=5
int __stdcall StubZero_df40(int, int, int) { return 0; }
// FUNCTION: SpinTires.exe 0x0064df50 ?StubZero_df50@@YGHHHHHH@Z size=5
int __stdcall StubZero_df50(int, int, int, int, int) { return 0; }
// FUNCTION: SpinTires.exe 0x0064df80 ?StubOne_df80@@YGHHHHHHHHH@Z size=8
int __stdcall StubOne_df80(int, int, int, int, int, int, int, int) { return 1; }

// Two-field initialiser and flag accessor.
extern "C" u32 g_S_Obj_c9f574;  // SpinTires.exe 0x00c9f574
// FUNCTION: SpinTires.exe 0x0064e540 ?InitPair_e540@@YGXPAIPAH@Z size=23
// RELOC: 0x9 DIR32 _g_S_Obj_c9f574
void __stdcall InitPair_e540(void* a, int* b) { *(u32*)a = (u32)&g_S_Obj_c9f574; *b = 3; }
struct S_Flag38 { u8 m_pad[0x38]; u8 m_flag; void Get(u8* out); };
DECOMP_OFFSET_ASSERT(S_Flag38, m_flag, 0x38);
// 95.0% (register/schedule): target `mov cl,[ecx+0x38]; mov eax,[esp+4];
// mov [eax],cl` vs base `mov al,[ecx+0x38]; mov ecx,[esp+4]; mov [ecx],al`.
// FUNCTION: SpinTires.exe 0x0064e560 ?Get@S_Flag38@@QAEXPAE@Z size=12
void S_Flag38::Get(u8* out) { *out = m_flag; }
// FUNCTION: SpinTires.exe 0x0064fbb0 ?ClearBool_fbb0@@YGXPA_N@Z size=10
void __stdcall ClearBool_fbb0(bool* out) { *out = false; }

// ---------------------------------------------------------------------------
// Vtable install + conditional delete (0x0064ab10 / 0x0064df90).
// ---------------------------------------------------------------------------

extern "C" void __cdecl FUN_00593f9a(void* p);  // MSVCR90 operator_delete thunk

struct S_FlagDtorA {
    void* m_vtbl;
    S_FlagDtorA* F(u8 flags);
};
DECOMP_OFFSET_ASSERT(S_FlagDtorA, m_vtbl, 0x00);
// FUNCTION: SpinTires.exe 0x0064ab10 ?F@S_FlagDtorA@@QAEPAU1@E@Z size=31
// RELOC: 0xa DIR32 _g_S_Vtbl_bf54c4
// RELOC: 0x12 REL32 _FUN_00593f9a
S_FlagDtorA* S_FlagDtorA::F(u8 flags) {
    m_vtbl = g_S_Vtbl_bf54c4;
    if (flags & 1) {
        FUN_00593f9a(this);
    }
    return this;
}

struct S_FlagDtorB {
    void* m_vtbl;
    S_FlagDtorB* F(u8 flags);
};
DECOMP_OFFSET_ASSERT(S_FlagDtorB, m_vtbl, 0x00);
// FUNCTION: SpinTires.exe 0x0064df90 ?F@S_FlagDtorB@@QAEPAU1@E@Z size=31
// RELOC: 0xa DIR32 _g_S_Vtbl_bf5644
// RELOC: 0x12 REL32 _FUN_00593f9a
S_FlagDtorB* S_FlagDtorB::F(u8 flags) {
    m_vtbl = g_S_Vtbl_bf5644;
    if (flags & 1) {
        FUN_00593f9a(this);
    }
    return this;
}

// ---------------------------------------------------------------------------
// Global-this tail forwarders (LTCG this-in-ECX convention recovered as a
// thiscall member on a view rooted at the global).
// ---------------------------------------------------------------------------

struct S_Call64a360 { void F(); };
template<int Tag> struct S_GlobalThisThunk360 { void Fwd(); };
template<int Tag> void S_GlobalThisThunk360<Tag>::Fwd() {
    ((S_Call64a360*)g_S_cc1b04)->F();
}
// FUNCTION: SpinTires.exe 0x0064b590 ?Fwd@?$S_GlobalThisThunk360@$0GELFJA@@@QAEXXZ size=11
// RELOC: 0x2 DIR32 _g_S_cc1b04
// RELOC: 0x7 REL32 ?F@S_Call64a360@@QAEXXZ
template struct S_GlobalThisThunk360<0x64b590>;

struct S_Call64a330 { void F(); };
template<int Tag> struct S_GlobalThisThunk330 { void Fwd(); };
template<int Tag> void S_GlobalThisThunk330<Tag>::Fwd() {
    ((S_Call64a330*)g_S_cc1b04)->F();
}
// FUNCTION: SpinTires.exe 0x0064b5a0 ?Fwd@?$S_GlobalThisThunk330@$0GELFKA@@@QAEXXZ size=11
// RELOC: 0x2 DIR32 _g_S_cc1b04
// RELOC: 0x7 REL32 ?F@S_Call64a330@@QAEXXZ
template struct S_GlobalThisThunk330<0x64b5a0>;

// ---------------------------------------------------------------------------
// Two-call forwarders and global-this tail thunks.
// ---------------------------------------------------------------------------

struct S_Call6500a0 { void F(void* p); };
struct S_TwoA { int m_pad; void F(void* p); };
// FUNCTION: SpinTires.exe 0x006501e0 ?F@S_TwoA@@QAEXPAX@Z size=30
// RELOC: 0xa REL32 ?F@S_Call6500a0@@QAEXPAX@Z
// RELOC: 0x15 REL32 ?F@S_Call6500a0@@QAEXPAX@Z
void S_TwoA::F(void* p) {
    ((S_Call6500a0*)this)->F(p);
    ((S_Call6500a0*)this)->F((char*)p + 0x10);
}

struct S_Call650860 { void F(void* p); };
struct S_TwoB { int m_pad; void F(void* p); };
// FUNCTION: SpinTires.exe 0x006508e0 ?F@S_TwoB@@QAEXPAX@Z size=30
// RELOC: 0xa REL32 ?F@S_Call650860@@QAEXPAX@Z
// RELOC: 0x15 REL32 ?F@S_Call650860@@QAEXPAX@Z
void S_TwoB::F(void* p) {
    ((S_Call650860*)this)->F(p);
    ((S_Call650860*)this)->F((char*)p + 0x10);
}

// ---------------------------------------------------------------------------
// Adjustor thunks with large positive offsets (add ecx, imm; jmp).
// ---------------------------------------------------------------------------

struct S_Target3ecb0 { void F(); };
template<int Tag> struct S_Adj23c_3ecb0 { u8 m_pad[0x23c]; void Fwd(); };
template<int Tag> void S_Adj23c_3ecb0<Tag>::Fwd() {
    ((S_Target3ecb0*)((char*)this + 0x23c))->F();
}
// FUNCTION: SpinTires.exe 0x00640560 ?Fwd@?$S_Adj23c_3ecb0@$0GEAFGA@@@QAEXXZ size=11
// RELOC: 0x7 REL32 ?F@S_Target3ecb0@@QAEXXZ
template struct S_Adj23c_3ecb0<0x640560>;

struct S_Target41ae0 { void F(); };
template<int Tag> struct S_Adj23c_41ae0 { u8 m_pad[0x23c]; void Fwd(); };
template<int Tag> void S_Adj23c_41ae0<Tag>::Fwd() {
    ((S_Target41ae0*)((char*)this + 0x23c))->F();
}
// FUNCTION: SpinTires.exe 0x00641d10 ?Fwd@?$S_Adj23c_41ae0@$0GEBNBA@@@QAEXXZ size=11
// RELOC: 0x7 REL32 ?F@S_Target41ae0@@QAEXXZ
template struct S_Adj23c_41ae0<0x641d10>;

// ---------------------------------------------------------------------------
// Adjustor thunks with negative offset (sub ecx, 0x20; jmp).
// ---------------------------------------------------------------------------

struct S_Target64feb0 { void F(); };
template<int Tag> struct S_AdjM20_feb0 { u8 m_pad[0x20]; void Fwd(); };
template<int Tag> void S_AdjM20_feb0<Tag>::Fwd() {
    ((S_Target64feb0*)((char*)this - 0x20))->F();
}
// FUNCTION: SpinTires.exe 0x0064fe70 ?Fwd@?$S_AdjM20_feb0@$0GEPOHA@@@QAEXXZ size=8
// RELOC: 0x4 REL32 ?F@S_Target64feb0@@QAEXXZ
template struct S_AdjM20_feb0<0x64fe70>;

struct S_Target653ec0 { void F(); };
template<int Tag> struct S_AdjM20_3ec0 { u8 m_pad[0x20]; void Fwd(); };
template<int Tag> void S_AdjM20_3ec0<Tag>::Fwd() {
    ((S_Target653ec0*)((char*)this - 0x20))->F();
}
// FUNCTION: SpinTires.exe 0x00653e40 ?Fwd@?$S_AdjM20_3ec0@$0GFDOEA@@@QAEXXZ size=8
// RELOC: 0x4 REL32 ?F@S_Target653ec0@@QAEXXZ
template struct S_AdjM20_3ec0<0x653e40>;

// ---------------------------------------------------------------------------
// Bounded comparison into out-bool.
// ---------------------------------------------------------------------------

extern "C" int __stdcall FUN_008bde60(int a);
extern "C" int __stdcall FUN_005bf0f0(int a);

struct S_Cmp8A { int m_pad[2]; int m_bound; void F(bool* out, int value); };
DECOMP_OFFSET_ASSERT(S_Cmp8A, m_bound, 0x08);
// 99.1% (register/schedule, invariant): target reloads the out pointer into
// EAX (`mov eax,[esp+0x8]`) after the compare; single-TU cl.exe uses EDX.
// FUNCTION: SpinTires.exe 0x0064dc20 ?F@S_Cmp8A@@QAEXPA_NH@Z size=29
// RELOC: 0x9 REL32 _FUN_008bde60@4
void S_Cmp8A::F(bool* out, int value) { *out = FUN_008bde60(value) <= m_bound; }

struct S_Cmp8B { int m_pad[2]; int m_bound; void F(bool* out, int value); };
DECOMP_OFFSET_ASSERT(S_Cmp8B, m_bound, 0x08);
// 99.1% (same EAX/EDX out-pointer reload residue as S_Cmp8A).
// FUNCTION: SpinTires.exe 0x0065a660 ?F@S_Cmp8B@@QAEXPA_NH@Z size=29
// RELOC: 0x9 REL32 _FUN_005bf0f0@4
void S_Cmp8B::F(bool* out, int value) { *out = FUN_005bf0f0(value) <= m_bound; }

// ---------------------------------------------------------------------------
// Buffer teardown forwarders (FUN_005bf7d0/FUN_005bf2e0 then tail call).
// ---------------------------------------------------------------------------

extern "C" void __stdcall FUN_005bf7d0(S_BufAllocObj* alloc);
extern "C" void __stdcall FUN_005bf2e0(S_BufAllocObj* alloc);

struct S_TailBee50 { void F(); };
struct S_BufDtorA { int m_pad; void F(); };
// FUNCTION: SpinTires.exe 0x0064fbc0 ?F@S_BufDtorA@@QAEXXZ size=21
// RELOC: 0x2 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x9 REL32 _FUN_005bf7d0@4
// RELOC: 0x11 REL32 ?F@S_TailBee50@@QAEXXZ
void S_BufDtorA::F() {
    FUN_005bf7d0(&g_S_Allocator_c9d034);
    ((S_TailBee50*)this)->F();
}

struct S_TailBed80 { void F(); };
template<int Tag> struct S_BufDtorB { int m_pad; void F(); };
template<int Tag> void S_BufDtorB<Tag>::F() {
    FUN_005bf2e0(&g_S_Allocator_c9d034);
    ((S_TailBed80*)this)->F();
}
// FUNCTION: SpinTires.exe 0x006528f0 ?F@?$S_BufDtorB@$0GFCIPA@@@QAEXXZ size=21
// RELOC: 0x2 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x9 REL32 _FUN_005bf2e0@4
// RELOC: 0x11 REL32 ?F@S_TailBed80@@QAEXXZ
template struct S_BufDtorB<0x6528f0>;
// FUNCTION: SpinTires.exe 0x00652df0 ?F@?$S_BufDtorB@$0GFCNPA@@@QAEXXZ size=21
// RELOC: 0x2 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x9 REL32 _FUN_005bf2e0@4
// RELOC: 0x11 REL32 ?F@S_TailBed80@@QAEXXZ
template struct S_BufDtorB<0x652df0>;

// ---------------------------------------------------------------------------
// Init-with-temp-byte + vtable install, returning this.
// ---------------------------------------------------------------------------

struct S_Call5be820 { void Init(int a, u8 b); };
struct S_Call8bd120 { void Init(int a, u8 b); };
extern "C" u32 g_S_Vtbl_bf57bc[];
extern "C" u32 g_S_Vtbl_bf57c8[];

struct S_Init30A { u32 m_vtbl; S_Init30A* F(int a); };
DECOMP_OFFSET_ASSERT(S_Init30A, m_vtbl, 0x00);
// FUNCTION: SpinTires.exe 0x00650030 ?F@S_Init30A@@QAEPAU1@H@Z size=31
// RELOC: 0xf REL32 ?Init@S_Call5be820@@QAEXHE@Z
// RELOC: 0x15 DIR32 _g_S_Vtbl_bf57bc
S_Init30A* S_Init30A::F(int a) {
    u8 dummy;
    dummy = 0;
    ((S_Call5be820*)this)->Init(a, dummy);
    m_vtbl = (u32)g_S_Vtbl_bf57bc;
    return this;
}

struct S_Init30B { u32 m_vtbl; S_Init30B* F(int a); };
DECOMP_OFFSET_ASSERT(S_Init30B, m_vtbl, 0x00);
// FUNCTION: SpinTires.exe 0x006507b0 ?F@S_Init30B@@QAEPAU1@H@Z size=31
// RELOC: 0xf REL32 ?Init@S_Call8bd120@@QAEXHE@Z
// RELOC: 0x15 DIR32 _g_S_Vtbl_bf57c8
S_Init30B* S_Init30B::F(int a) {
    u8 dummy = 0;
    ((S_Call8bd120*)this)->Init(a, dummy);
    m_vtbl = (u32)g_S_Vtbl_bf57c8;
    return this;
}

// ---------------------------------------------------------------------------
// TLS-backed double virtual dispatch (0x006513a0 / 0x00659230).
// BLOCKED (register/schedule, 53.2%): the LTCG target pushes `v` 20 bytes
// before the final `call eax` (reusing that stack slot as the first argument of
// Slot14), while single-TU MSVC 9 keeps `v` in ebx and emits `push ebx` last.
// ---------------------------------------------------------------------------

extern "C" u32 g_S_ccac10;
extern "C" void* __cdecl FUN_00925e70(u32 v);
extern "C" void* __cdecl FUN_0059fba0(u32 v);

struct S_VirtSlot8 {
    virtual void Pad0() {}
    virtual void Pad1() {}
    virtual u32 Slot8() = 0;
};

struct S_BufFirst { void* m_first; void* GetFirst(); };

struct S_VirtSlot14 {
    virtual void P0() {}
    virtual void P1() {}
    virtual void P2() {}
    virtual void P3() {}
    virtual void P4() {}
    virtual void Slot14(u32 v, void* p) = 0;
};

extern "C" S_VirtSlot8* g_S_Virt_ccac10;

struct S_Dispatch43A {
    S_VirtSlot14* m_obj;    // +0x00
    void F();
};
DECOMP_OFFSET_ASSERT(S_Dispatch43A, m_obj, 0x00);
// FUNCTION: SpinTires.exe 0x006513a0 ?F@S_Dispatch43A@@QAEXXZ size=43
// RELOC: 0x5 DIR32 _g_S_Virt_ccac10
// RELOC: 0x15 REL32 _FUN_00925e70
// RELOC: 0x1c REL32 ?GetFirst@S_BufFirst@@QAEPAXXZ
void S_Dispatch43A::F() {
    u32 v = g_S_Virt_ccac10->Slot8();
    m_obj->Slot14(v, ((S_BufFirst*)FUN_00925e70(v))->GetFirst());
}

struct S_Dispatch43B {
    S_VirtSlot14* m_obj;    // +0x00
    void F();
};
DECOMP_OFFSET_ASSERT(S_Dispatch43B, m_obj, 0x00);
// FUNCTION: SpinTires.exe 0x00659230 ?F@S_Dispatch43B@@QAEXXZ size=43
// RELOC: 0x5 DIR32 _g_S_Virt_ccac10
// RELOC: 0x15 REL32 _FUN_0059fba0
// RELOC: 0x1c REL32 ?GetFirst@S_BufFirst@@QAEPAXXZ
void S_Dispatch43B::F() {
    u32 v = g_S_Virt_ccac10->Slot8();
    m_obj->Slot14(v, ((S_BufFirst*)FUN_0059fba0(v))->GetFirst());
}

// ---------------------------------------------------------------------------
// Third-pass compact leaves and forwarders (0x00641a00..0x0065f750).
// ---------------------------------------------------------------------------

extern "C" int __stdcall FUN_008bde00(int a, int b);
// 96.7% (register/schedule): target `movzx edx,byte ptr [esp+0x4]` vs
// base `movzx ecx,byte ptr [esp+0x4]` in the stdcall byte-promotion tail.
// FUNCTION: SpinTires.exe 0x0064d820 ?WidenA_d820@@YGHEH@Z size=14
// RELOC: 0xa REL32 _FUN_008bde00@8
int __stdcall WidenA_d820(u8 a, int b) { return FUN_008bde00(a, b); }

struct S_Call64dc40 { void F(int a, int b); };
struct S_WidenB_dca0 { int m_pad; void F(int a, u8 b); };
// FUNCTION: SpinTires.exe 0x0064dca0 ?F@S_WidenB_dca0@@QAEXHE@Z size=14
// RELOC: 0xa REL32 ?F@S_Call64dc40@@QAEXHH@Z
void S_WidenB_dca0::F(int a, u8 b) { ((S_Call64dc40*)this)->F(a, b); }

struct S_B340Inner { u32 m_a, m_b; void F(); };
struct S_B340 {
    u32 m_vtbl;         // +0x00
    u32 m_pad;          // +0x04
    S_B340Inner m_in;   // +0x08
    void F();
};
DECOMP_SIZE_ASSERT(S_B340, 0x10);
// FUNCTION: SpinTires.exe 0x0064b340 ?F@S_B340@@QAEXXZ size=19
// RELOC: 0x7 REL32 ?F@S_B340Inner@@QAEXXZ
// RELOC: 0xd DIR32 _g_S_Vtbl_bece58
void S_B340::F() {
    m_in.F();
    m_vtbl = (u32)g_S_Vtbl_bece58;
}

extern "C" void __stdcall FUN_005be7a0(int a, int flag);
struct S_ForwardA0 { int m_pad; void F(int a); };
// FUNCTION: SpinTires.exe 0x006500a0 ?F@S_ForwardA0@@QAEXH@Z size=15
// RELOC: 0x8 REL32 _FUN_005be7a0@8
void S_ForwardA0::F(int a) { FUN_005be7a0(a, 3); }

struct S_PairPtr { void* m_a; void* m_b; };
struct S_Call5be640 { void F(void* a, void* b); };
struct S_Forward80 { int m_pad; void F(S_PairPtr* p); };
// FUNCTION: SpinTires.exe 0x00650080 ?F@S_Forward80@@QAEXPAUS_PairPtr@@@Z size=19
// RELOC: 0xc REL32 ?F@S_Call5be640@@QAEXPAX0@Z
void S_Forward80::F(S_PairPtr* p) { ((S_Call5be640*)this)->F(p->m_a, p->m_b); }

// FUNCTION: SpinTires.exe 0x00650760 ?ReadF32_0760@@YAMXZ size=20
// RELOC: 0xb REL32 _FUN_008bcfd0@12
float __cdecl ReadF32_0760() { u32 v; FUN_008bcfd0(&v, 4, 1); return *(float*)&v; }

// 98.6% (register/schedule): target `mov edx,[esp+0x4]` vs base
// `mov ecx,[esp+0x4]` for the first forwarded stdcall argument.
// FUNCTION: SpinTires.exe 0x00650780 ?Fill4_0780@@YGXPAXH@Z size=20
// RELOC: 0xd REL32 _FUN_008bcfd0@12
void __stdcall Fill4_0780(void* out, int v) { FUN_008bcfd0(out, 4, v); }


extern "C" void __stdcall FUN_0065ec30(int a, int b, int c);
// 98.6% (same register/schedule residue as Fill4_0780).
// FUNCTION: SpinTires.exe 0x0065f080 ?Fwd_f080@@YGXHH@Z size=20
// RELOC: 0xd REL32 _FUN_0065ec30@12
void __stdcall Fwd_f080(int a, int b) { FUN_0065ec30(a, 0, b); }

// FUNCTION: SpinTires.exe 0x0065f750 ?Second_f750@@YAHHH@Z size=5
int __cdecl Second_f750(int, int b) { return b; }

// MI adjustor thunks dereferencing an embedded pointer.
struct S_Target6410c0 { void F(); };
struct S_MI_a00 { void* m_p0; void* m_p4; void Fwd(); };
DECOMP_OFFSET_ASSERT(S_MI_a00, m_p4, 0x04);
// FUNCTION: SpinTires.exe 0x00641a00 ?Fwd@S_MI_a00@@QAEXXZ size=7
// RELOC: 0x3 REL32 ?F@S_Target6410c0@@QAEXXZ
void S_MI_a00::Fwd() { ((S_Target6410c0*)m_p0)->F(); }

struct S_MI_a10 { void* m_p0; void* m_p4; void Fwd(); };
DECOMP_OFFSET_ASSERT(S_MI_a10, m_p4, 0x04);
// FUNCTION: SpinTires.exe 0x00641a10 ?Fwd@S_MI_a10@@QAEXXZ size=8
// RELOC: 0x4 REL32 ?F@S_Target6410c0@@QAEXXZ
void S_MI_a10::Fwd() { ((S_Target6410c0*)m_p4)->F(); }

// Adjustor thunks with positive offsets (MSVC emits `add ecx, imm`).
struct S_Target44e790 { void F(); };
template<int Tag> struct S_AdjP10_44e790 { u8 m_pad[0x10]; void Fwd(); };
template<int Tag> void S_AdjP10_44e790<Tag>::Fwd() {
    ((S_Target44e790*)((char*)this + 0x10))->F();
}
// FUNCTION: SpinTires.exe 0x00651460 ?Fwd@?$S_AdjP10_44e790@$0GFBEGA@@@QAEXXZ size=8
// RELOC: 0x4 REL32 ?F@S_Target44e790@@QAEXXZ
template struct S_AdjP10_44e790<0x651460>;

struct S_Target595ad0 { void F(); };
template<int Tag> struct S_AdjP4_595ad0 { u8 m_pad[0x04]; void Fwd(); };
template<int Tag> void S_AdjP4_595ad0<Tag>::Fwd() {
    ((S_Target595ad0*)((char*)this + 0x04))->F();
}
// FUNCTION: SpinTires.exe 0x00651960 ?Fwd@?$S_AdjP4_595ad0@$0GFBJGA@@@QAEXXZ size=8
// RELOC: 0x4 REL32 ?F@S_Target595ad0@@QAEXXZ
template struct S_AdjP4_595ad0<0x651960>;

// ---------------------------------------------------------------------------
// Vtable install + conditional TLS virtual dispatch (0x00654380 / 0x006543c0).
// ---------------------------------------------------------------------------

struct S_TlsDelete {
    void* m_vtbl;   // +0x00
    u16 m_w4;       // +0x04
    S_TlsDelete* F(u8 flags);
};
DECOMP_OFFSET_ASSERT(S_TlsDelete, m_w4, 0x04);
// FUNCTION: SpinTires.exe 0x00654380 ?F@S_TlsDelete@@QAEPAU1@E@Z size=50
// RELOC: 0xa DIR32 _g_S_Vtbl_bece58
// RELOC: 0x11 DIR32 _g_S_TlsIndex
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
S_TlsDelete* S_TlsDelete::F(u8 flags) {
    m_vtbl = g_S_Vtbl_bece58;
    if (flags & 1) {
        S_TLSBlock* tls = (S_TLSBlock*)TlsGetValue(g_S_TlsIndex);
        S_TLSOwner35* owner = (S_TLSOwner35*)tls->m_owner;
        owner->Forward((S_TLSArg*)this, m_w4);
    }
    return this;
}

struct S_TlsDeleteB {
    void* m_vtbl;   // +0x00
    u16 m_w4;       // +0x04
    S_TlsDeleteB* F(u8 flags);
};
DECOMP_OFFSET_ASSERT(S_TlsDeleteB, m_w4, 0x04);
// FUNCTION: SpinTires.exe 0x006543c0 ?F@S_TlsDeleteB@@QAEPAU1@E@Z size=50
// RELOC: 0xa DIR32 _g_S_Vtbl_bece58
// RELOC: 0x11 DIR32 _g_S_TlsIndex
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
S_TlsDeleteB* S_TlsDeleteB::F(u8 flags) {
    m_vtbl = g_S_Vtbl_bece58;
    if (flags & 1) {
        S_TLSBlock* tls = (S_TLSBlock*)TlsGetValue(g_S_TlsIndex);
        S_TLSOwner35* owner = (S_TLSOwner35*)tls->m_owner;
        owner->Forward((S_TLSArg*)this, m_w4);
    }
    return this;
}

// ---------------------------------------------------------------------------
// Five-argument stdcall forwarder unpacking two field pairs.
// ---------------------------------------------------------------------------

struct S_FieldPair { u32 m_pad[2]; u32 m_8, m_c; };
DECOMP_OFFSET_ASSERT(S_FieldPair, m_8, 0x08);
DECOMP_OFFSET_ASSERT(S_FieldPair, m_c, 0x0c);
extern "C" int __stdcall FUN_006431b0(void* p1, int f2_8, int f2_c, int f3_8, int f3_c, int p4, int p5);

// FUNCTION: SpinTires.exe 0x00644570 ?Fwd_4570@@YGHPAXPAUS_FieldPair@@1HH@Z size=51
// RELOC: 0x29 REL32 _FUN_006431b0@28
int __stdcall Fwd_4570(void* p1, S_FieldPair* p2, S_FieldPair* p3, int p4, int p5) {
    FUN_006431b0(p1, p2->m_8, p2->m_c, p3->m_8, p3->m_c, p4, p5);
    return (int)p1;
}

// FUNCTION: SpinTires.exe 0x00644600 ?Fwd_4600@@YGHPAXPAUS_FieldPair@@1HH@Z size=51
// RELOC: 0x29 REL32 _FUN_006431b0@28
int __stdcall Fwd_4600(void* p1, S_FieldPair* p2, S_FieldPair* p3, int p4, int p5) {
    FUN_006431b0(p1, p2->m_8, p2->m_c, p3->m_8, p3->m_c, p4, p5);
    return (int)p1;
}

// ---------------------------------------------------------------------------
// Push-slot template: grow-on-full, optional non-null check, return pointer to
// the newly appended element (element strides 4/8/12/16/24).
// ---------------------------------------------------------------------------

extern "C" void __cdecl FUN_005ace00();

template<int Tag, int Stride, int Check> struct S_PushSlotA {
    u8* m_first;    // +0x00
    int m_count;    // +0x04
    u32 m_cap;      // +0x08
    u8* F(S_BufAlloc* alloc);
};
typedef S_PushSlotA<0, 0, 0> S_PushSlotCheck;
DECOMP_OFFSET_ASSERT(S_PushSlotCheck, m_first, 0x00);

// Two independent pointer-to-pointer views prevent CSE of the field reloads
// across the optional check call (PROJECT.md §5.7).
__forceinline static u8* SlotPtrView(const int* count, u8** first, int stride) {
    return *first + *count * stride;
}

template<int Tag, int Stride, int Check> u8* S_PushSlotA<Tag, Stride, Check>::F(S_BufAlloc* alloc) {
    if (m_count == (int)(m_cap & 0x3fffffffu)) {
        FUN_00597460(alloc, this, Stride);
    }
    if (Check == 1) {
        u8* checkPtr = SlotPtrView(&m_count, &m_first, Stride);
        if (checkPtr) FUN_00595920();
    }
    if (Check == 2) {
        u8* checkPtr = SlotPtrView(&m_count, &m_first, Stride);
        if (checkPtr) FUN_005ace00();
    }
    u8* p = m_first + m_count * Stride;
    ++m_count;
    return p;
}

template<int Tag, int Stride, int Check> struct S_PushSlotG {
    u8* m_first;    // +0x00
    int m_count;    // +0x04
    u32 m_cap;      // +0x08
    u8* F();
};

template<int Tag, int Stride, int Check> u8* S_PushSlotG<Tag, Stride, Check>::F() {
    if (m_count == (int)(m_cap & 0x3fffffffu)) {
        FUN_00597460((S_BufAlloc*)&g_S_Allocator_c9d034, this, Stride);
    }
    if (Check == 1) {
        u8* checkPtr = SlotPtrView(&m_count, &m_first, Stride);
        if (checkPtr) FUN_00595920();
    }
    if (Check == 2) {
        u8* checkPtr = SlotPtrView(&m_count, &m_first, Stride);
        if (checkPtr) FUN_005ace00();
    }
    u8* p = m_first + m_count * Stride;
    ++m_count;
    return p;
}

// FUNCTION: SpinTires.exe 0x0064fd00 ?F@?$S_PushSlotA@$0GEPNAA@$0BA@$0A@@@QAEPAEPAUS_BufAlloc@@@Z size=50
// RELOC: 0x19 REL32 _FUN_00597460
template u8* S_PushSlotA<0x64fd00, 16, 0>::F(S_BufAlloc*);

// FUNCTION: SpinTires.exe 0x00647120 ?F@?$S_PushSlotG@$0GEHBCA@$0M@$0A@@@QAEPAEXZ size=49
// RELOC: 0x14 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x19 REL32 _FUN_00597460
template u8* S_PushSlotG<0x647120, 12, 0>::F();

// FUNCTION: SpinTires.exe 0x00646e90 ?F@?$S_PushSlotA@$0GEGOJA@$03$00@@QAEPAEPAUS_BufAlloc@@@Z size=65
// RELOC: 0x19 REL32 _FUN_00597460
// RELOC: 0x2d REL32 _FUN_00595920
template u8* S_PushSlotA<0x646e90, 4, 1>::F(S_BufAlloc*);

// Remaining verified instantiations of the same push-slot template.
// FUNCTION: SpinTires.exe 0x00646dd0 ?F@?$S_PushSlotA@$0GEGNNA@$0M@$0A@@@QAEPAEPAUS_BufAlloc@@@Z size=51
// RELOC: 0x19 REL32 _FUN_00597460
template u8* S_PushSlotA<0x646dd0, 12, 0>::F(S_BufAlloc*);
// FUNCTION: SpinTires.exe 0x006471a0 ?F@?$S_PushSlotG@$0GEHBKA@$03$00@@QAEPAEXZ size=63
// RELOC: 0x14 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x19 REL32 _FUN_00597460
// RELOC: 0x2d REL32 _FUN_00595920
template u8* S_PushSlotG<0x6471a0, 4, 1>::F();
// FUNCTION: SpinTires.exe 0x0064fd80 ?F@?$S_PushSlotG@$0GEPNIA@$0BA@$0A@@@QAEPAEXZ size=48
// RELOC: 0x14 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x19 REL32 _FUN_00597460
template u8* S_PushSlotG<0x64fd80, 16, 0>::F();
// FUNCTION: SpinTires.exe 0x006529d0 ?F@?$S_PushSlotA@$0GFCJNA@$07$0A@@@QAEPAEPAUS_BufAlloc@@@Z size=48
// RELOC: 0x19 REL32 _FUN_00597460
template u8* S_PushSlotA<0x6529d0, 8, 0>::F(S_BufAlloc*);
// FUNCTION: SpinTires.exe 0x00652b50 ?F@?$S_PushSlotG@$0GFCLFA@$07$0A@@@QAEPAEXZ size=46
// RELOC: 0x14 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x19 REL32 _FUN_00597460
template u8* S_PushSlotG<0x652b50, 8, 0>::F();
// 99.4% (register/schedule, invariant): first differing instruction is the
// optional check pointer, target `mov ecx,[esi+0x4]; shl ecx,0x4; add ecx,[esi]`
// vs base `mov edx,[esi+0x4]; shl edx,0x4; add edx,[esi]`. Loading `alloc`
// into ECX right before FUN_00597460 forces EDX; sibling S_PushSlotG<16,2>
// (0x00652f80) has no stack-loaded alloc and matches at 100% with ECX.
// FUNCTION: SpinTires.exe 0x00652e90 ?F@?$S_PushSlotA@$0GFCOJA@$0BA@$01@@QAEPAEPAUS_BufAlloc@@@Z size=65
// RELOC: 0x19 REL32 _FUN_00597460
// RELOC: 0x2b REL32 _FUN_005ace00
template u8* S_PushSlotA<0x652e90, 16, 2>::F(S_BufAlloc*);
// FUNCTION: SpinTires.exe 0x00652f80 ?F@?$S_PushSlotG@$0GFCPIA@$0BA@$01@@QAEPAEXZ size=63
// RELOC: 0x14 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x19 REL32 _FUN_00597460
// RELOC: 0x2b REL32 _FUN_005ace00
template u8* S_PushSlotG<0x652f80, 16, 2>::F();
// FUNCTION: SpinTires.exe 0x0065a4a0 ?F@?$S_PushSlotA@$0GFKEKA@$0BI@$0A@@@QAEPAEPAUS_BufAlloc@@@Z size=51
// RELOC: 0x19 REL32 _FUN_00597460
template u8* S_PushSlotA<0x65a4a0, 24, 0>::F(S_BufAlloc*);
// FUNCTION: SpinTires.exe 0x0065a700 ?F@?$S_PushSlotG@$0GFKHAA@$0BI@$0A@@@QAEPAEXZ size=49
// RELOC: 0x14 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x19 REL32 _FUN_00597460
template u8* S_PushSlotG<0x65a700, 24, 0>::F();

// ---------------------------------------------------------------------------
// Two-store stdcall initialisers (23B family).
// ---------------------------------------------------------------------------

extern "C" u32 g_S_Obj_c9f4c4;
extern "C" u32 g_S_Obj_c9f65a;
extern "C" u32 g_S_Obj_c9f690;

// FUNCTION: SpinTires.exe 0x0064aab0 ?StoreZero_aab0@@YGXPAIPAH@Z size=23
void __stdcall StoreZero_aab0(u32* a, int* b) { *a = 0; *b = 0; }
// FUNCTION: SpinTires.exe 0x0064ab70 ?StorePair_ab70@@YGXPAIPAH@Z size=23
// RELOC: 0xa DIR32 _g_S_Obj_c9f4c4
void __stdcall StorePair_ab70(u32* a, int* b) { *a = (u32)&g_S_Obj_c9f4c4; *b = 2; }
// FUNCTION: SpinTires.exe 0x006516f0 ?StorePair_16f0@@YGXPAIPAH@Z size=23
// RELOC: 0xa DIR32 _g_S_Obj_c9f65a
void __stdcall StorePair_16f0(u32* a, int* b) { *a = (u32)&g_S_Obj_c9f65a; *b = 1; }
// FUNCTION: SpinTires.exe 0x00651d40 ?StorePair_1d40@@YGXPAIPAH@Z size=23
// RELOC: 0xa DIR32 _g_S_Obj_c9f690
void __stdcall StorePair_1d40(u32* a, int* b) { *a = (u32)&g_S_Obj_c9f690; *b = 5; }

// ---------------------------------------------------------------------------
// Compact leaves: conditional destroy, virtual pass-through, 64-bit scratch.
// ---------------------------------------------------------------------------

extern "C" void __fastcall FUN_005953e0(void* p);
struct S_CondDelete { void* m_p; void F(); };
DECOMP_OFFSET_ASSERT(S_CondDelete, m_p, 0x00);
// FUNCTION: SpinTires.exe 0x00654290 ?F@S_CondDelete@@QAEXXZ size=22
// RELOC: 0xa REL32 _FUN_005953e0
void S_CondDelete::F() { if (m_p) FUN_005953e0(m_p); m_p = 0; }

struct S_Call595920 { void F(); };
struct S_ClearThenCall { u32 m_first; S_ClearThenCall* F(); };
DECOMP_OFFSET_ASSERT(S_ClearThenCall, m_first, 0x00);
// FUNCTION: SpinTires.exe 0x00651aa0 ?F@S_ClearThenCall@@QAEPAU1@XZ size=21
// RELOC: 0xd REL32 ?F@S_Call595920@@QAEXXZ
S_ClearThenCall* S_ClearThenCall::F() {
    m_first = 0;
    ((S_Call595920*)((char*)this + 4))->F();
    return this;
}

struct S_Virt8Pass {
    virtual void P0() {}
    virtual void P1() {}
    virtual int Slot8(int x) = 0;
};
struct S_PassThrough8 {
    u32 m_pad[2];       // +0x00..+0x07
    S_Virt8Pass* m_obj; // +0x08
    int F(int x);
};
DECOMP_OFFSET_ASSERT(S_PassThrough8, m_obj, 0x08);
// FUNCTION: SpinTires.exe 0x0064dcf0 ?F@S_PassThrough8@@QAEHH@Z size=22
int S_PassThrough8::F(int x) { m_obj->Slot8(x); return x; }

// FUNCTION: SpinTires.exe 0x00650860 ?F@S_Fill3_0860@@QAEXPAX@Z size=24
// RELOC: 0xb REL32 _FUN_008bcfd0@12
struct S_Fill3_0860 { int m_pad; void F(void* p); };
void S_Fill3_0860::F(void* p) {
    FUN_008bcfd0(p, 4, 3);
    *(float*)((char*)p + 0xc) = 0.0f;
}

struct S_OutPair { u32 m_a, m_b; };
// FUNCTION: SpinTires.exe 0x00650830 ?F@S_ReadPair_0830@@QAEXPAUS_OutPair@@@Z size=39
// RELOC: 0xd REL32 _FUN_008bcfd0@12
struct S_ReadPair_0830 { int m_pad; void F(S_OutPair* out); };
void S_ReadPair_0830::F(S_OutPair* out) {
    unsigned __int64 v;
    FUN_008bcfd0(&v, 8, 1);
    *out = *(S_OutPair*)&v;
}

// FUNCTION: SpinTires.exe 0x0064d7f0 ?ReadU64_d7f0@@YA_KXZ size=28
// RELOC: 0xd REL32 _FUN_008bcfd0@12
unsigned __int64 __cdecl ReadU64_d7f0() { unsigned __int64 v; FUN_008bcfd0(&v, 8, 1); return v; }

// ---------------------------------------------------------------------------
// Vtable/field initters and guarded virtual dispatchers.
// ---------------------------------------------------------------------------

extern "C" u32 g_S_Vtbl_bf54ec[];
extern "C" u32 g_S_Vtbl_bf5810[];
extern "C" u32 g_S_Vtbl_bf57ec[];
extern "C" u32 g_S_Vtbl_bf5840[];
extern "C" u32 g_S_Vtbl_bf581c[];

struct S_Call8beb70 { u32 m_a, m_b; void F(); };
struct S_InitB320 {
    u32 m_vtbl;             // +0x00
    u16 m_pad4;             // +0x04
    u16 m_w6;               // +0x06
    S_Call8beb70 m_inner;   // +0x08
    S_InitB320* F();
};
DECOMP_OFFSET_ASSERT(S_InitB320, m_w6, 0x06);
DECOMP_OFFSET_ASSERT(S_InitB320, m_inner, 0x08);
// FUNCTION: SpinTires.exe 0x0064b320 ?F@S_InitB320@@QAEPAU1@XZ size=30
// RELOC: 0x11 DIR32 _g_S_Vtbl_bf54ec
// RELOC: 0x16 REL32 ?F@S_Call8beb70@@QAEXXZ
S_InitB320* S_InitB320::F() {
    m_w6 = 1;
    m_vtbl = (u32)g_S_Vtbl_bf54ec;
    m_inner.F();
    return this;
}

struct S_Init1480 {
    u32 m_vtbl;     // +0x00
    u16 m_pad4;     // +0x04
    u16 m_w6;       // +0x06
    u32 m_8;        // +0x08
    u8 m_c;         // +0x0c
    void F(int);
};
DECOMP_OFFSET_ASSERT(S_Init1480, m_w6, 0x06);
DECOMP_OFFSET_ASSERT(S_Init1480, m_c, 0x0c);
// FUNCTION: SpinTires.exe 0x00651480 ?F@S_Init1480@@QAEXH@Z size=37
// RELOC: 0xe DIR32 _g_S_Vtbl_bf54a0
// RELOC: 0x17 DIR32 _g_S_Vtbl_bf5810
// RELOC: 0x1e DIR32 _g_S_Vtbl_bf57ec
void S_Init1480::F(int) {
    m_w6 = 1;
    m_8 = (u32)g_S_Vtbl_bf54a0;
    m_c = 1;
    m_vtbl = (u32)g_S_Vtbl_bf5810;
    m_8 = (u32)g_S_Vtbl_bf57ec;
}

struct S_Init1860 {
    u32 m_vtbl;     // +0x00
    u16 m_pad4;     // +0x04
    u16 m_w6;       // +0x06
    u32 m_8;        // +0x08
    u8 m_c;         // +0x0c
    u32 m_pad10[4]; // +0x10..+0x1f
    u32 m_20, m_24, m_28;
    void F();
};
DECOMP_OFFSET_ASSERT(S_Init1860, m_28, 0x28);
// FUNCTION: SpinTires.exe 0x00651860 ?F@S_Init1860@@QAEXXZ size=50
// RELOC: 0x11 DIR32 _g_S_Vtbl_bf54a0
// RELOC: 0x17 DIR32 _g_S_Vtbl_bf5840
// RELOC: 0x1e DIR32 _g_S_Vtbl_bf581c
void S_Init1860::F() {
    m_w6 = 1;
    m_c = 1;
    m_8 = (u32)g_S_Vtbl_bf54a0;
    m_vtbl = (u32)g_S_Vtbl_bf5840;
    m_8 = (u32)g_S_Vtbl_bf581c;
    m_20 = 0;
    m_24 = 0;
    m_28 = 0x80000000;
}

struct S_Virt130A {
    virtual void P0() {}
    virtual void P1() {}
    virtual void P2() {}
    virtual void P3() {}
    virtual void P4() {}
    virtual void P5() {}
    virtual void P6() {}
    virtual void P7() {}
    virtual void P8() {}
    virtual void P9() {}
    virtual void PA() {}
    virtual void PB() {}
    virtual void Q0() {}
    virtual void Q1() {}
    virtual void Q2() {}
    virtual void Q3() {}
    virtual void Q4() {}
    virtual void Q5() {}
    virtual void Q6() {}
    virtual void Q7() {}
    virtual void Q8() {}
    virtual void Q9() {}
    virtual void Q10() {}
    virtual void Q11() {}
    virtual void Q12() {}
    virtual int Slot64() = 0;   // +0x64
};
struct S_Virt130B {
    virtual void P0() {}
    virtual void P1() {}
    virtual void P2() {}
    virtual void P3() {}
    virtual void P4() {}
    virtual void P5() {}
    virtual void P6() {}
    virtual void P7() {}
    virtual void P8() {}
    virtual void P9() {}
    virtual void PA() {}
    virtual void PB() {}
    virtual void PC() {}
    virtual void PD() {}
    virtual void PE() {}
    virtual void PF() {}
    virtual void PG() {}
    virtual void PH() {}
    virtual void PI() {}
    virtual void PJ() {}
    virtual void PK() {}
    virtual void PL() {}
    virtual void PM() {}
    virtual void PN() {}
    virtual void PO() {}
    virtual void PP() {}
    virtual void Slot68(int, int) = 0;  // +0x68
    virtual void Slot6c(int, int) = 0;  // +0x6c
};
struct S_Guard130A {
    u8 m_pad[0x130];
    S_Virt130A* m_obj;  // +0x130
    int F();
};
DECOMP_OFFSET_ASSERT(S_Guard130A, m_obj, 0x130);
// FUNCTION: SpinTires.exe 0x0065abc0 ?F@S_Guard130A@@QAEHXZ size=25
int S_Guard130A::F() { return m_obj ? m_obj->Slot64() : 0; }

struct S_Guard130B {
    u8 m_pad[0x130];
    S_Virt130B* m_obj;  // +0x130
    void F(int a, int b);
};
DECOMP_OFFSET_ASSERT(S_Guard130B, m_obj, 0x130);
// FUNCTION: SpinTires.exe 0x0065abe0 ?F@S_Guard130B@@QAEXHH@Z size=25
void S_Guard130B::F(int a, int b) { if (m_obj) m_obj->Slot6c(a, b); }
struct S_Guard130C {
    u8 m_pad[0x130];
    S_Virt130B* m_obj;  // +0x130
    void F(int a, int b);
};
DECOMP_OFFSET_ASSERT(S_Guard130C, m_obj, 0x130);
// FUNCTION: SpinTires.exe 0x0065ac00 ?F@S_Guard130C@@QAEXHH@Z size=25
void S_Guard130C::F(int a, int b) { if (m_obj) m_obj->Slot68(a, b); }

// ---------------------------------------------------------------------------
// TLS-backed conditional release/dispatch family (0x00644ef0..0x0065aa70).
// ---------------------------------------------------------------------------

extern "C" void __fastcall FUN_005b5a10();

struct S_TlsOwnerDisp {
    virtual void P0() {}
    virtual void P1() {}
    virtual void Dispatch(void* p, u32 code) = 0;   // vtable +0x08
};

struct S_TlsRelease16 {
    void* m_pad;
    void* F(u8 flags);
};
// FUNCTION: SpinTires.exe 0x00644ef0 ?F@S_TlsRelease16@@QAEPAXE@Z size=50
// RELOC: 0x4 REL32 _FUN_005b5a10
// RELOC: 0x14 DIR32 _g_S_TlsIndex
// RELOC: 0x1b DIR32 __imp__TlsGetValue@4
void* S_TlsRelease16::F(u8 flags) {
    FUN_005b5a10();
    if ((flags & 1) && this) {
        S_TLSBlock* tls = (S_TLSBlock*)TlsGetValue(g_S_TlsIndex);
        ((S_TlsOwnerDisp*)tls->m_owner)->Dispatch(this, 0x10);
    }
    return this;
}

struct S_TlsRelease12 {
    void* m_pad;
    void* F(u8 flags);
};
// FUNCTION: SpinTires.exe 0x0064a710 ?F@S_TlsRelease12@@QAEPAXE@Z size=50
// RELOC: 0x4 REL32 _FUN_00595ad0
// RELOC: 0x14 DIR32 _g_S_TlsIndex
// RELOC: 0x1b DIR32 __imp__TlsGetValue@4
void* S_TlsRelease12::F(u8 flags) {
    FUN_00595ad0();
    if ((flags & 1) && this) {
        S_TLSBlock* tls = (S_TLSBlock*)TlsGetValue(g_S_TlsIndex);
        ((S_TlsOwnerDisp*)tls->m_owner)->Dispatch(this, 0x0c);
    }
    return this;
}

extern "C" u32 g_S_Vtbl_bf54a0[];
struct S_TlsDelete24 {
    u32 m_vtbl;
    void* F(u8 flags);
};
DECOMP_OFFSET_ASSERT(S_TlsDelete24, m_vtbl, 0x00);
// FUNCTION: SpinTires.exe 0x0064b420 ?F@S_TlsDelete24@@QAEPAXE@Z size=47
// RELOC: 0xa DIR32 _g_S_Vtbl_bf54a0
// RELOC: 0x11 DIR32 _g_S_TlsIndex
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
void* S_TlsDelete24::F(u8 flags) {
    m_vtbl = (u32)g_S_Vtbl_bf54a0;
    if (flags & 1) {
        S_TLSBlock* tls = (S_TLSBlock*)TlsGetValue(g_S_TlsIndex);
        ((S_TlsOwnerDisp*)tls->m_owner)->Dispatch(this, 0x18);
    }
    return this;
}

struct S_Call8bdcf0 { u32 m_a, m_b; void F(); };
struct S_TlsOwnerU16 {
    virtual void P0() {}
    virtual void P1() {}
    virtual void Dispatch(void* p, u16 w) = 0;   // vtable +0x08
};
struct S_TlsDeleteB4b0 {
    u32 m_vtbl;     // +0x00
    u16 m_w4;       // +0x04
    S_Call8bdcf0 m_inner;  // +0x08
    void* F(u8 flags);
};
DECOMP_OFFSET_ASSERT(S_TlsDeleteB4b0, m_w4, 0x04);
DECOMP_OFFSET_ASSERT(S_TlsDeleteB4b0, m_inner, 0x08);
// FUNCTION: SpinTires.exe 0x0064b4b0 ?F@S_TlsDeleteB4b0@@QAEPAXE@Z size=58
// RELOC: 0x7 REL32 ?F@S_Call8bdcf0@@QAEXXZ
// RELOC: 0x12 DIR32 _g_S_Vtbl_bece58
// RELOC: 0x19 DIR32 _g_S_TlsIndex
// RELOC: 0x20 DIR32 __imp__TlsGetValue@4
void* S_TlsDeleteB4b0::F(u8 flags) {
    m_inner.F();
    m_vtbl = (u32)g_S_Vtbl_bece58;
    if (flags & 1) {
        S_TLSBlock* tls = (S_TLSBlock*)TlsGetValue(g_S_TlsIndex);
        ((S_TlsOwnerU16*)tls->m_owner)->Dispatch(this, m_w4);
    }
    return this;
}

extern "C" u32 g_S_Vtbl_bf5994[];
extern "C" void __fastcall FUN_0059f890(void* p);  // thiscall release

struct S_TlsRelease65 {
    u32 m_vtbl;     // +0x00
    u32 m_pad4;     // +0x04
    void* m_ptr;    // +0x08
    void F();
};
DECOMP_OFFSET_ASSERT(S_TlsRelease65, m_ptr, 0x08);
// FUNCTION: SpinTires.exe 0x0065aa70 ?F@S_TlsRelease65@@QAEXXZ size=65
// RELOC: 0x9 DIR32 _g_S_Vtbl_bf5994
// RELOC: 0x14 REL32 _FUN_0059f890
// RELOC: 0x19 DIR32 _g_S_TlsIndex
// RELOC: 0x20 DIR32 __imp__TlsGetValue@4
// RELOC: 0x3b DIR32 _g_S_Vtbl_bece58
void S_TlsRelease65::F() {
    void* p = m_ptr;
    m_vtbl = (u32)g_S_Vtbl_bf5994;
    if (p) {
        FUN_0059f890(p);
        S_TLSBlock* tls = (S_TLSBlock*)TlsGetValue(g_S_TlsIndex);
        ((S_TlsOwnerDisp*)tls->m_owner)->Dispatch(p, 0x18);
        m_ptr = 0;
    }
    m_vtbl = (u32)g_S_Vtbl_bece58;
}

// ---------------------------------------------------------------------------
// FUN_00654450 ctor family (vtable + zeroed float lanes).
// ---------------------------------------------------------------------------

extern "C" void __stdcall FUN_00654450(int n);
extern "C" u32 g_S_Vtbl_bf5a0c[];
extern "C" u32 g_S_Vtbl_bf59f8[];
extern "C" u32 g_S_Vtbl_bf59e4[];
extern "C" u32 g_S_Vtbl_bf5a84[];

struct S_CtorBa0 {
    u32 m_vtbl;             // +0x00
    u8 m_pad[0x60 - 0x04];
    float m_f[4];           // +0x60..+0x6f
    S_CtorBa0* F();
};
DECOMP_OFFSET_ASSERT(S_CtorBa0, m_f, 0x60);
// FUNCTION: SpinTires.exe 0x00656ba0 ?F@S_CtorBa0@@QAEPAU1@XZ size=34
// RELOC: 0x6 REL32 _FUN_00654450@4
// RELOC: 0xe DIR32 _g_S_Vtbl_bf5a0c
S_CtorBa0* S_CtorBa0::F() {
    FUN_00654450(2);
    m_vtbl = (u32)g_S_Vtbl_bf5a0c;
    for (int i = 0; i < 4; ++i) m_f[i] = 0.0f;
    return this;
}

struct S_CtorF50 {
    u32 m_vtbl;             // +0x00
    u8 m_pad[0x60 - 0x04];
    float m_f[8];           // +0x60..+0x7f
    S_CtorF50* F();
};
DECOMP_OFFSET_ASSERT(S_CtorF50, m_f, 0x60);
// FUNCTION: SpinTires.exe 0x00655f50 ?F@S_CtorF50@@QAEPAU1@XZ size=46
// RELOC: 0x6 REL32 _FUN_00654450@4
// RELOC: 0xe DIR32 _g_S_Vtbl_bf59f8
S_CtorF50* S_CtorF50::F() {
    FUN_00654450(3);
    m_vtbl = (u32)g_S_Vtbl_bf59f8;
    for (int i = 0; i < 8; ++i) m_f[i] = 0.0f;
    return this;
}

struct S_Ctor7D0 {
    u32 m_vtbl;             // +0x00
    u8 m_pad[0x60 - 0x04];
    float m_f[8];           // +0x60..+0x7f
    u32 m_80;               // +0x80
    float m_g[2];           // +0x84..+0x8b
    S_Ctor7D0* F();
};
DECOMP_OFFSET_ASSERT(S_Ctor7D0, m_g, 0x84);
// FUNCTION: SpinTires.exe 0x006557d0 ?F@S_Ctor7D0@@QAEPAU1@XZ size=68
// RELOC: 0x6 REL32 _FUN_00654450@4
// RELOC: 0x14 DIR32 _g_S_Vtbl_bf59e4
S_Ctor7D0* S_Ctor7D0::F() {
    FUN_00654450(4);
    m_g[0] = 0.0f;
    m_vtbl = (u32)g_S_Vtbl_bf59e4;
    m_g[1] = 0.0f;
    m_80 = 0;
    for (int i = 0; i < 8; ++i) m_f[i] = 0.0f;
    return this;
}

struct S_CtorD90 {
    u32 m_vtbl;             // +0x00
    u32 m_4;                // +0x04
    u32 m_8;                // +0x08
    S_CtorD90* F(int a);
};
DECOMP_OFFSET_ASSERT(S_CtorD90, m_8, 0x08);
// FUNCTION: SpinTires.exe 0x00658d90 ?F@S_CtorD90@@QAEPAU1@H@Z size=29
// RELOC: 0x6 REL32 _FUN_00654450@4
// RELOC: 0x13 DIR32 _g_S_Vtbl_bf5a84
S_CtorD90* S_CtorD90::F(int a) {
    FUN_00654450(6);
    m_8 = (u32)a;
    m_vtbl = (u32)g_S_Vtbl_bf5a84;
    return this;
}

// ---------------------------------------------------------------------------
// Zero-init + helper + field clears (0x00659070).
// ---------------------------------------------------------------------------

struct S_Call8db900 { void F(); };
struct S_Init9070 {
    u32 m_0;            // +0x00
    u8 m_pad4[4];       // +0x04 (S_Call8db900 view)
    u8 m_8, m_9;        // +0x08, +0x09
    u8 m_padA[2];       // +0x0a
    u32 m_c;            // +0x0c
    S_Init9070* F();
};
DECOMP_OFFSET_ASSERT(S_Init9070, m_8, 0x08);
DECOMP_OFFSET_ASSERT(S_Init9070, m_c, 0x0c);
// FUNCTION: SpinTires.exe 0x00659070 ?F@S_Init9070@@QAEPAU1@XZ size=36
// RELOC: 0xd REL32 ?F@S_Call8db900@@QAEXXZ
S_Init9070* S_Init9070::F() {
    m_0 = 0;
    ((S_Call8db900*)((char*)this + 4))->F();
    m_8 = 0;
    m_9 = 0;
    m_c = 0;
    return this;
}

// ---------------------------------------------------------------------------
// Buffer release + pair search + string probe.
// ---------------------------------------------------------------------------

struct S_BufferHolder {
    u8 m_pad[0x64];
    void* m_ptr;    // +0x64
    u32 m_68;       // +0x68
    u32 m_6c;       // +0x6c
    void F();
};
DECOMP_OFFSET_ASSERT(S_BufferHolder, m_ptr, 0x64);
DECOMP_OFFSET_ASSERT(S_BufferHolder, m_6c, 0x6c);
// Wave 33 MATCH: unsigned `u32 bytes = m_6c; if (!(bytes & 0x80000000u))`
// emits `test eax,eax; js`, and trailing `m_ptr = 0; m_6c = 0x80000000;`
// matches the retail store order.
// FUNCTION: SpinTires.exe 0x00654160 ?F@S_BufferHolder@@QAEXXZ size=59
// RELOC: 0x13 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x25 DIR32 _g_S_Allocator_c9d034
void S_BufferHolder::F() {
    u32 bytes = m_6c;
    m_68 = 0;
    if (!(bytes & 0x80000000u)) {
        ((S_BufAlloc*)&g_S_Allocator_c9d034)->Free(m_ptr, (bytes & 0x3fffffffu));
    }
    m_ptr = 0;
    m_6c = 0x80000000;
}

struct S_Entry16 { int m_a, m_b, m_c, m_d; };
struct S_PairSearch {
    u8 m_pad[0x28];
    S_Entry16* m_data;  // +0x28
    int m_count;        // +0x2c
    int Find(const int* key);
};
DECOMP_OFFSET_ASSERT(S_PairSearch, m_data, 0x28);
DECOMP_OFFSET_ASSERT(S_PairSearch, m_count, 0x2c);
// 80.8% (register/schedule): target uses esi/edi for the key and no ebx;
// single-TU MSVC 9 uses ebx/esi/edi with `push ebx`.
// FUNCTION: SpinTires.exe 0x0064eec0 ?Find@S_PairSearch@@QAEHPBH@Z size=48
int S_PairSearch::Find(const int* key) {
    for (int i = 0; i < m_count; ++i) {
        if (key[0] == m_data[i].m_a && key[1] == m_data[i].m_b) {
            return i;
        }
    }
    return -1;
}



// ---------------------------------------------------------------------------
// Third-pass blockers (documented, exact first differing instruction):
//   * 0x0064fa20 (18B): target `mov eax,[esp+8]; mov edx,[esp+4]; push ...;
//     call ...; ret 8` vs single-TU tail `jmp` (LTCG call/ret residue).
//   * 0x00651480 (37B), 0x00651860 (50B): target `mov eax,ecx; mov ecx,1`
//     vs base `mov eax,1` (register/schedule; DSE removes one store).
//   * 0x006514c8/0x0064ee etc.: EAX/ECX-input LTCG helpers not claimed.
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Fourth pass: coverage of further standard-ABI helpers.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x006468b0 _FUN_006468b0 size=31
extern "C" void __cdecl FUN_006468b0(int* dst, int* src) {
    for (int i = 0; i != 3; ++i) {
        dst[i] = src[i];
    }
}

struct Q2 { int v[2]; };
DECOMP_SIZE_ASSERT(Q2, 8);

// FUNCTION: SpinTires.exe 0x0064fb00 _FUN_0064fb00 size=38
extern "C" void __cdecl FUN_0064fb00(Q2* dst, Q2* src) {
    for (int i = 0; i != 2; ++i) {
        dst[i] = src[i];
    }
}

// FUNCTION: SpinTires.exe 0x0064fb30 _FUN_0064fb30 size=54
extern "C" void __cdecl FUN_0064fb30(Q2* dst, Q2* src, int bytes) {
    if (bytes > 0) {
        int n = (int)(((u32)bytes - 1) >> 3) + 1;
        int i = 0;
        do {
            dst[i] = src[i];
            ++i;
        } while (--n);
    }
}

struct S646b20 {
    u32 m_00[8];        // +0x00..+0x1f
    u8 m_20;            // +0x20
    u8 m_pad21[3];      // +0x21
    u32 m_24;           // +0x24
    void F();
};
DECOMP_OFFSET_ASSERT(S646b20, m_20, 0x20);
DECOMP_OFFSET_ASSERT(S646b20, m_24, 0x24);
DECOMP_SIZE_ASSERT(S646b20, 0x28);

// FUNCTION: SpinTires.exe 0x00646b20 ?F@S646b20@@QAEXXZ size=32
void S646b20::F() {
    for (int i = 0; i < 8; ++i) m_00[i] = 0;
    m_20 = 0;
    m_24 = 0;
}

struct S646b40 {
    u32 m_00[8];        // +0x00..+0x1f
    u8 m_20;            // +0x20
    u8 m_pad21[3];      // +0x21
    u32 m_24;           // +0x24
    u32 m_28;           // +0x28
    S646b40* F(int v);
};
DECOMP_OFFSET_ASSERT(S646b40, m_28, 0x28);

// FUNCTION: SpinTires.exe 0x00646b40 ?F@S646b40@@QAEPAU1@H@Z size=43
S646b40* S646b40::F(int v) {
    m_28 = v;
    for (int i = 0; i < 8; ++i) m_00[i] = 0;
    m_20 = 0;
    m_24 = 0;
    return this;
}

struct S646d90 {
    int* m_first;       // +0x00
    int m_count;        // +0x04
    void RemoveAt(int index);
};
DECOMP_OFFSET_ASSERT(S646d90, m_count, 0x04);

// FUNCTION: SpinTires.exe 0x00646d90 ?RemoveAt@S646d90@@QAEXH@Z size=53
void S646d90::RemoveAt(int index) {
    --m_count;
    if (m_count != index) {
        int* q = m_first + m_count * 3;
        int* p = m_first + index * 3;
        for (int i = 0; i != 3; ++i) p[i] = q[i];
    }
}

struct S652990 {
    int* m_first;       // +0x00
    int m_count;        // +0x04
    void RemoveAt(int index);
};
DECOMP_OFFSET_ASSERT(S652990, m_count, 0x04);

// FUNCTION: SpinTires.exe 0x00652990 ?RemoveAt@S652990@@QAEXH@Z size=49
void S652990::RemoveAt(int index) {
    --m_count;
    if (m_count != index) {
        int* q = m_first + m_count * 2;
        int* p = m_first + index * 2;
        for (int i = 0; i != 2; ++i) p[i] = q[i];
    }
}

struct S651670 {
    u32 m_00;           // +0x00
    void (*m_cb)(int);  // +0x04
    void F(int arg);
};
DECOMP_OFFSET_ASSERT(S651670, m_cb, 0x04);

// FUNCTION: SpinTires.exe 0x00651670 ?F@S651670@@QAEXH@Z size=18
void S651670::F(int arg) {
    if (m_cb) m_cb(arg);
}

// FUNCTION: SpinTires.exe 0x0065ff10 _FUN_0065ff10 size=23
extern "C" void __cdecl FUN_0065ff10(u16* a, u16* b) {
    u16 t = *a;
    *a = *b;
    *b = t;
}

struct S65f8c0 {
    int m_w[0xd0];      // +0x00..+0x33f
    void F();
};
DECOMP_SIZE_ASSERT(S65f8c0, 0x340);

// FUNCTION: SpinTires.exe 0x0065f8c0 ?F@S65f8c0@@QAEXXZ size=40
void S65f8c0::F() {
    int i = 1;
    int* p = &m_w[0x0c];
    do {
        ++i;
        *p = i;
        p += 0x0c;
    } while (i < 15);
    m_w[0xc0] = 1;
    m_w[0xb4] = 0;
}

// Further instantiations of the verified S_ReserveGrow template.
// FUNCTION: SpinTires.exe 0x0065a420 ?F@?$S_ReserveGrow@$0GFKECA@$0BI@@@QAEHPAUS_BufAlloc@@H@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
template int S_ReserveGrow<0x65a420, 24>::F(S_BufAlloc*, int);
// FUNCTION: SpinTires.exe 0x0065fc40 ?F@?$S_ReserveGrow@$0GFPMEA@$0CA@@@QAEHPAUS_BufAlloc@@H@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
template int S_ReserveGrow<0x65fc40, 32>::F(S_BufAlloc*, int);

// Negative-offset adjustor tail thunks (sub ecx, N; jmp).
struct S_Target64b5b0 { void F(); };

struct S64b540 { u8 m_pad[0xc]; void Fwd(); };
// FUNCTION: SpinTires.exe 0x0064b540 ?Fwd@S64b540@@QAEXXZ size=8
// RELOC: 0x4 REL32 ?F@S_Target64b5b0@@QAEXXZ
void S64b540::Fwd() {
    ((S_Target64b5b0*)((char*)this - 0xc))->F();
}

struct S64b550 { u8 m_pad[0x8]; void Fwd(); };
// FUNCTION: SpinTires.exe 0x0064b550 ?Fwd@S64b550@@QAEXXZ size=8
// RELOC: 0x4 REL32 ?F@S_Target64b5b0@@QAEXXZ
void S64b550::Fwd() {
    ((S_Target64b5b0*)((char*)this - 0x8))->F();
}

struct S64fe60 { u8 m_pad[0x8]; void Fwd(); };
// FUNCTION: SpinTires.exe 0x0064fe60 ?Fwd@S64fe60@@QAEXXZ size=8
// RELOC: 0x4 REL32 ?F@S_Target64feb0@@QAEXXZ
void S64fe60::Fwd() {
    ((S_Target64feb0*)((char*)this - 0x8))->F();
}

struct S653e50 { u8 m_pad[0x8]; void Fwd(); };
// FUNCTION: SpinTires.exe 0x00653e50 ?Fwd@S653e50@@QAEXXZ size=8
// RELOC: 0x4 REL32 ?F@S_Target653ec0@@QAEXXZ
void S653e50::Fwd() {
    ((S_Target653ec0*)((char*)this - 0x8))->F();
}
// Residue (70.0%, register/schedule): target `sub ecx, N` vs base `add ecx, -N`,
// the same wall already documented at 0x0064fe70 and 0x00653e40.

// Scaled S_Reserve instantiations (vtable slot +0x0c, byte scaling).
template<int Tag, int Scale> struct S_ReserveScaled : S_ResAlloc {
    u32 F(S_ResReq* req);
};
template<int Tag, int Scale> u32 S_ReserveScaled<Tag, Scale>::F(S_ResReq* req) {
    int bytes = req->m_count * Scale;
    u32 ret = Reserve(&bytes);
    req->m_count = bytes / Scale;
    return ret;
}
// FUNCTION: SpinTires.exe 0x00652840 ?F@?$S_ReserveScaled@$0GFCIEA@$01@@QAEIPAUS_ResReq@@@Z size=44
template u32 S_ReserveScaled<0x652840, 2>::F(S_ResReq*);
// FUNCTION: SpinTires.exe 0x00652890 ?F@?$S_ReserveScaled@$0GFCIJA@$00@@QAEIPAUS_ResReq@@@Z size=33
template u32 S_ReserveScaled<0x652890, 1>::F(S_ResReq*);
// FUNCTION: SpinTires.exe 0x0065fe20 ?F@?$S_ReserveScaled@$0GFPOCA@$07@@QAEIPAUS_ResReq@@@Z size=52
template u32 S_ReserveScaled<0x65fe20, 8>::F(S_ResReq*);

// Stack-slot scratch read (u16 variant of ReadU32_*).
// FUNCTION: SpinTires.exe 0x0064b5f0 ?ReadU16_b5f0@@YAGXZ size=21
// RELOC: 0xb REL32 _FUN_008bcfd0
u16 __cdecl ReadU16_b5f0() { u16 v; FUN_008bcfd0(&v, 2, 1); return v; }

// Global-allocator capacity-doubling reserve (0x00c9d034 immediate).
template<int Tag, int Elem> struct S_ReserveGrowG {
    u8* m_first;        // +0x00
    int m_count;        // +0x04
    u32 m_cap;          // +0x08
    int F(int count);
};
typedef S_ReserveGrowG<0, 0> S_ReserveGrowGCheck;
DECOMP_OFFSET_ASSERT(S_ReserveGrowGCheck, m_cap, 0x08);

template<int Tag, int Elem> int S_ReserveGrowG<Tag, Elem>::F(int count) {
    int cap = (int)(m_cap & 0x3fffffffu);
    if (cap < count) {
        int n = cap * 2;
        if (count >= n) {
            n = count;
        }
        return FUN_005973d0((S_BufAlloc*)&g_S_Allocator_c9d034, this, n, Elem);
    }
    return 0;
}
// FUNCTION: SpinTires.exe 0x0065a680 ?F@?$S_ReserveGrowG@$0GFKGIA@$0BI@@@QAEHH@Z size=49
// RELOC: 0x1d DIR32 _g_S_Allocator_c9d034
// RELOC: 0x22 REL32 _FUN_005973d0
template int S_ReserveGrowG<0x65a680, 24>::F(int);

// Exact reserve (no capacity doubling).
template<int Tag, int Elem> struct S_ReserveExact {
    u8* m_first;        // +0x00
    int m_count;        // +0x04
    u32 m_cap;          // +0x08
    int F(S_BufAlloc* alloc, int count);
};
typedef S_ReserveExact<0, 0> S_ReserveExactCheck;
DECOMP_OFFSET_ASSERT(S_ReserveExactCheck, m_cap, 0x08);

template<int Tag, int Elem> int S_ReserveExact<Tag, Elem>::F(S_BufAlloc* alloc, int count) {
    int cap = (int)(m_cap & 0x3fffffffu);
    if (cap < count) {
        return FUN_005973d0(alloc, this, count, Elem);
    }
    return 0;
}
// FUNCTION: SpinTires.exe 0x0065fc80 ?F@?$S_ReserveExact@$0GFPMIA@$0CA@@@QAEHPAUS_BufAlloc@@H@Z size=42
// RELOC: 0x1b REL32 _FUN_005973d0
template int S_ReserveExact<0x65fc80, 32>::F(S_BufAlloc*, int);

// ---------------------------------------------------------------------------
// Fourth pass: vector reserve (global/parameter allocator), range destroy,
// and TLS get + tail-call/constructor families.
// ---------------------------------------------------------------------------

template<int Tag, int Elem> struct S_ReserveVecG {
    u8* m_first;        // +0x00
    int m_count;        // +0x04
    u32 m_cap;          // +0x08
    void F(int count);
};
typedef S_ReserveVecG<0, 0> S_ReserveVecGCheck;
DECOMP_OFFSET_ASSERT(S_ReserveVecGCheck, m_count, 0x04);
DECOMP_OFFSET_ASSERT(S_ReserveVecGCheck, m_cap, 0x08);

template<int Tag, int Elem> void S_ReserveVecG<Tag, Elem>::F(int count) {
    int cap = (int)(m_cap & 0x3fffffffu);
    if (cap < count) {
        int n = cap * 2;
        if (count >= n) n = count;
        FUN_005973d0((S_BufAlloc*)&g_S_Allocator_c9d034, this, n, Elem);
    }
    m_count = count;
}
// FUNCTION: SpinTires.exe 0x0064b630 ?F@?$S_ReserveVecG@$0GELGDA@$00@@QAEXH@Z size=53
// RELOC: 0x21 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x26 REL32 _FUN_005973d0
template void S_ReserveVecG<0x64b630, 1>::F(int);
// FUNCTION: SpinTires.exe 0x00655e00 ?F@?$S_ReserveVecG@$0GFFOAA@$0BA@@@QAEXH@Z size=53
// RELOC: 0x21 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x26 REL32 _FUN_005973d0
template void S_ReserveVecG<0x655e00, 16>::F(int);
// FUNCTION: SpinTires.exe 0x0065a6c0 ?F@?$S_ReserveVecG@$0GFKGMA@$0BI@@@QAEXH@Z size=53
// RELOC: 0x21 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x26 REL32 _FUN_005973d0
template void S_ReserveVecG<0x65a6c0, 24>::F(int);
// FUNCTION: SpinTires.exe 0x0065a8c0 ?F@?$S_ReserveVecG@$0GFKIMA@$07@@QAEXH@Z size=53
// RELOC: 0x21 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x26 REL32 _FUN_005973d0
template void S_ReserveVecG<0x65a8c0, 8>::F(int);

template<int Tag, int Elem> struct S_ReserveVecA {
    u8* m_first;        // +0x00
    int m_count;        // +0x04
    u32 m_cap;          // +0x08
    void F(S_BufAlloc* alloc, int count);
};
typedef S_ReserveVecA<0, 0> S_ReserveVecACheck;
DECOMP_OFFSET_ASSERT(S_ReserveVecACheck, m_count, 0x04);
DECOMP_OFFSET_ASSERT(S_ReserveVecACheck, m_cap, 0x08);

template<int Tag, int Elem> void S_ReserveVecA<Tag, Elem>::F(S_BufAlloc* alloc, int count) {
    int cap = (int)(m_cap & 0x3fffffffu);
    if (cap < count) {
        int n = cap * 2;
        if (count >= n) n = count;
        FUN_005973d0(alloc, this, n, Elem);
    }
    m_count = count;
}
// FUNCTION: SpinTires.exe 0x00655dc0 ?F@?$S_ReserveVecA@$0GFFNMA@$0BA@@@QAEXPAUS_BufAlloc@@H@Z size=53
// RELOC: 0x26 REL32 _FUN_005973d0
template void S_ReserveVecA<0x655dc0, 16>::F(S_BufAlloc*, int);
// FUNCTION: SpinTires.exe 0x0065a460 ?F@?$S_ReserveVecA@$0GFKEGA@$0BI@@@QAEXPAUS_BufAlloc@@H@Z size=53
// RELOC: 0x26 REL32 _FUN_005973d0
template void S_ReserveVecA<0x65a460, 24>::F(S_BufAlloc*, int);
// FUNCTION: SpinTires.exe 0x0065a740 ?F@?$S_ReserveVecA@$0GFKHEA@$07@@QAEXPAUS_BufAlloc@@H@Z size=53
// RELOC: 0x26 REL32 _FUN_005973d0
template void S_ReserveVecA<0x65a740, 8>::F(S_BufAlloc*, int);

// Range destructors (guarded per-element fastcall callee).
// FUNCTION: SpinTires.exe 0x00646930 _FUN_00646930 size=38
// RELOC: 0x17 REL32 _FUN_00595920
extern "C" void __fastcall Call595920(void* p);
extern "C" void __cdecl FUN_00646930(void* first, int count) {
    if (count > 0) {
        u8* p = (u8*)first;
        int n = count;
        do {
            if (p) Call595920(p);
            p += 4;
        } while (--n);
    }
}
// FUNCTION: SpinTires.exe 0x0064a6e0 _FUN_0064a6e0 size=38
// RELOC: 0x17 REL32 _FUN_00595920
extern "C" void __cdecl FUN_0064a6e0(void* first, int count) {
    if (count > 0) {
        u8* p = (u8*)first;
        int n = count;
        do {
            if (p) Call595920(p);
            p += 12;
        } while (--n);
    }
}
// FUNCTION: SpinTires.exe 0x00652ce0 _FUN_00652ce0 size=38
// RELOC: 0x17 REL32 _FUN_005ace00
extern "C" void __fastcall Call5ace00(void* p);
extern "C" void __cdecl FUN_00652ce0(void* first, int count) {
    if (count > 0) {
        u8* p = (u8*)first;
        int n = count;
        do {
            if (p) Call5ace00(p);
            p += 16;
        } while (--n);
    }
}

// TLS get + constructor tail call.
struct S_Ctor649340 { void F(); };
struct S_Ctor64a550 { void F(); };
template<int Tag, int Size, typename Ctor> void __cdecl TLS_GetInit() {
    S_TLSBlock* tls = (S_TLSBlock*)TlsGetValue(g_S_TlsIndex);
    S_TLSOwner34* owner = (S_TLSOwner34*)tls->m_owner;
    S_TLSWordHolder* p = owner->Get((u16)Size);
    p->m_word = (u16)Size;
    ((Ctor*)p)->F();
}
// FUNCTION: SpinTires.exe 0x00649cf0 ??$TLS_GetInit@$0GEJMPA@$0BI@US_Ctor649340@@@@YAXXZ size=40
// RELOC: 0x1 DIR32 _g_S_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
// RELOC: 0x24 REL32 ?F@S_Ctor649340@@QAEXXZ
template void __cdecl TLS_GetInit<0x649cf0, 0x18, S_Ctor649340>();
// FUNCTION: SpinTires.exe 0x0064a650 ??$TLS_GetInit@$0GEKGFA@$0BM@US_Ctor64a550@@@@YAXXZ size=40
// RELOC: 0x1 DIR32 _g_S_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
// RELOC: 0x24 REL32 ?F@S_Ctor64a550@@QAEXXZ
template void __cdecl TLS_GetInit<0x64a650, 0x1c, S_Ctor64a550>();

// TLS get + thiscall helper + 8-byte advance.
struct S_Call651480 { void* F(int); };
struct S_Call652200 { void* F(int); };
struct S_Call653220 { void* F(int); };
template<int Tag, int Size, typename C> void* __cdecl TLS_GetCall(int arg) {
    S_TLSBlock* tls = (S_TLSBlock*)TlsGetValue(g_S_TlsIndex);
    S_TLSOwner34* owner = (S_TLSOwner34*)tls->m_owner;
    S_TLSWordHolder* p = owner->Get((u16)Size);
    p->m_word = (u16)Size;
    void* q = ((C*)p)->F(arg);
    return q ? (char*)q + 8 : 0;
}
// FUNCTION: SpinTires.exe 0x00651540 ??$TLS_GetCall@$0GFBFEA@$0CA@US_Call651480@@@@YAPAXH@Z size=56
// RELOC: 0x1 DIR32 _g_S_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
// RELOC: 0x29 REL32 ?F@S_Call651480@@QAEPAXH@Z
template void* __cdecl TLS_GetCall<0x651540, 0x20, S_Call651480>(int);
// FUNCTION: SpinTires.exe 0x006526f0 ??$TLS_GetCall@$0GFCGPA@$0DE@US_Call652200@@@@YAPAXH@Z size=56
// RELOC: 0x1 DIR32 _g_S_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
// RELOC: 0x29 REL32 ?F@S_Call652200@@QAEPAXH@Z
template void* __cdecl TLS_GetCall<0x6526f0, 0x34, S_Call652200>(int);
// FUNCTION: SpinTires.exe 0x006534c0 ??$TLS_GetCall@$0GFDEMA@$0EE@US_Call653220@@@@YAPAXH@Z size=56
// RELOC: 0x1 DIR32 _g_S_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
// RELOC: 0x29 REL32 ?F@S_Call653220@@QAEPAXH@Z
template void* __cdecl TLS_GetCall<0x6534c0, 0x44, S_Call653220>(int);

// TLS get + thiscall helper with no stack argument.
struct S_Call651860 { void* F(); };
struct S_Call653d30 { void* F(); };
template<int Tag, int Size, typename C> void* __cdecl TLS_GetCall0() {
    S_TLSBlock* tls = (S_TLSBlock*)TlsGetValue(g_S_TlsIndex);
    S_TLSOwner34* owner = (S_TLSOwner34*)tls->m_owner;
    S_TLSWordHolder* p = owner->Get((u16)Size);
    p->m_word = (u16)Size;
    void* q = ((C*)p)->F();
    return q ? (char*)q + 8 : 0;
}
// FUNCTION: SpinTires.exe 0x00651900 ??$TLS_GetCall0@$0GFBJAA@$0CM@US_Call651860@@@@YAPAXXZ size=51
// RELOC: 0x1 DIR32 _g_S_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
// RELOC: 0x24 REL32 ?F@S_Call651860@@QAEPAXXZ
template void* __cdecl TLS_GetCall0<0x651900, 0x2c, S_Call651860>();
// FUNCTION: SpinTires.exe 0x00653dd0 ??$TLS_GetCall0@$0GFDNNA@$0CE@US_Call653d30@@@@YAPAXXZ size=51
// RELOC: 0x1 DIR32 _g_S_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
// RELOC: 0x24 REL32 ?F@S_Call653d30@@QAEPAXXZ
template void* __cdecl TLS_GetCall0<0x653dd0, 0x24, S_Call653d30>();

// Negative-8 adjustor virtual forwarders (MI base-pointer recovery).
struct S_Virt14 {
    virtual void P0() {} virtual void P1() {} virtual void P2() {}
    virtual void P3() {} virtual void P4() {} virtual void F14(float, int, int) = 0;
};
struct S_BackPtr14 { S_Virt14* m_owner; };
struct S_Adj8C00 { u8 m_pad[8]; void F(float, int, int); };
// FUNCTION: SpinTires.exe 0x00653c00 ?F@S_Adj8C00@@QAEXMHH@Z size=31
void S_Adj8C00::F(float a, int b, int c) {
    ((S_BackPtr14*)((char*)this - 8))->m_owner->F14(a, b, c);
}

struct S_Virt28 {
    virtual void P0() {} virtual void P1() {} virtual void P2() {}
    virtual void P3() {} virtual void P4() {} virtual void P5() {}
    virtual void P6() {} virtual void P7() {} virtual void P8() {}
    virtual void P9() {} virtual void F28(int, int, int, float, float, float, int) = 0;
};
struct S_BackPtr28 { S_Virt28* m_owner; };
struct S_Adj8C70 { u8 m_pad[8]; void F(int, int, int, float, float, float, int); };
// FUNCTION: SpinTires.exe 0x00653c70 ?F@S_Adj8C70@@QAEXHHHMMMH@Z size=59
void S_Adj8C70::F(int a, int b, int c, float d, float e, float f, int g) {
    ((S_BackPtr28*)((char*)this - 8))->m_owner->F28(a, b, c, d, e, f, g);
}

struct S_Virt54 {
    virtual void P0() {}  virtual void P1() {}  virtual void P2() {}  virtual void P3() {}
    virtual void P4() {}  virtual void P5() {}  virtual void P6() {}  virtual void P7() {}
    virtual void P8() {}  virtual void P9() {}  virtual void P10() {} virtual void P11() {}
    virtual void P12() {} virtual void P13() {} virtual void P14() {} virtual void P15() {}
    virtual void P16() {} virtual void P17() {} virtual void P18() {} virtual void P19() {}
    virtual void P20() {} virtual void F54() = 0;
};
struct S_BackPtr54 { S_Virt54* m_owner; };
struct S_Adj8D20 { u8 m_pad[8]; void F(); };
// FUNCTION: SpinTires.exe 0x00653d20 ?F@S_Adj8D20@@QAEXXZ size=10
void S_Adj8D20::F() {
    ((S_BackPtr54*)((char*)this - 8))->m_owner->F54();
}

// 0x00653c50 (20B, 90% near-match, register/schedule): target loads
// `mov eax,[eax+0x24]` before `mov [esp+8],edx`; single-TU MSVC 9 emits
// them in the opposite order.

// Aligned-frame 48-byte local passed to a helper, then to an thiscall method.
struct S_Local48 { int m_w[12]; };
DECOMP_SIZE_ASSERT(S_Local48, 48);
struct S_Call599230 { void F(int); };

struct S47d50 {
    void F(int, int, int, int, int, int);
    void G(void*, int, int, int, int, int);
};
// FUNCTION: SpinTires.exe 0x00647d50 ?F@S47d50@@QAEXHHHHHH@Z size=64
// RELOC: 0x15 REL32 ?F@S_Call599230@@QAEXH@Z
// RELOC: 0x35 REL32 ?G@S47d50@@QAEXPAXHHHHH@Z
void S47d50::F(int a1, int a2, int a3, int a4, int a5, int a6) {
    __declspec(align(16)) S_Local48 local;
    ((S_Call599230*)&local)->F(a1);
    G(&local, a2, a3, a4, a5, a6);
}

struct S47e60 {
    void F(int, int, int, int, int, int);
    void G(void*, int, int, int, int, int);
};
// FUNCTION: SpinTires.exe 0x00647e60 ?F@S47e60@@QAEXHHHHHH@Z size=64
// RELOC: 0x15 REL32 ?F@S_Call599230@@QAEXH@Z
// RELOC: 0x35 REL32 ?G@S47e60@@QAEXPAXHHHHH@Z
void S47e60::F(int a1, int a2, int a3, int a4, int a5, int a6) {
    __declspec(align(16)) S_Local48 local;
    ((S_Call599230*)&local)->F(a1);
    G(&local, a2, a3, a4, a5, a6);
}

// Aligned-frame 8-byte local, two-arg helper then thiscall method with float.
struct S_Local8 { int m_w[2]; };
DECOMP_SIZE_ASSERT(S_Local8, 8);
struct S_Call59a5a0 { void F(int, int); };
struct S_Call59a430 { void F(int, int); };

struct S47f60 {
    void F(int, int, int, int, int, int);
    void G(void*, float, int, int, int);
};
// FUNCTION: SpinTires.exe 0x00647f60 ?F@S47f60@@QAEXHHHHHH@Z size=67
// RELOC: 0x19 REL32 ?F@S_Call59a5a0@@QAEXHH@Z
// RELOC: 0x38 REL32 ?G@S47f60@@QAEXPAXMHHH@Z
void S47f60::F(int a1, int a2, int a3, int a4, int a5, int a6) {
    __declspec(align(16)) S_Local8 local;
    ((S_Call59a5a0*)&local)->F(a1, a2);
    G(&local, *(float*)&a3, a4, a5, a6);
}

struct S47fb0 {
    void F(int, int, int, int, int, int);
    void G(void*, float, int, int, int);
};
// FUNCTION: SpinTires.exe 0x00647fb0 ?F@S47fb0@@QAEXHHHHHH@Z size=67
// RELOC: 0x19 REL32 ?F@S_Call59a430@@QAEXHH@Z
// RELOC: 0x38 REL32 ?G@S47fb0@@QAEXPAXMHHH@Z
void S47fb0::F(int a1, int a2, int a3, int a4, int a5, int a6) {
    __declspec(align(16)) S_Local8 local;
    ((S_Call59a430*)&local)->F(a1, a2);
    G(&local, *(float*)&a3, a4, a5, a6);
}

// Reverse destroy of 12-byte records followed by buffer release.
typedef void (__fastcall *Destroy12Fn)(void*);
template<int Tag> struct S_DestroyRelease12 {
    u8* m_first;        // +0x00
    int m_count;        // +0x04
    u32 m_cap;          // +0x08
    void F();
};
DECOMP_OFFSET_ASSERT(S_DestroyRelease12<0>, m_count, 0x04);
DECOMP_OFFSET_ASSERT(S_DestroyRelease12<0>, m_cap, 0x08);

template<int Tag> void S_DestroyRelease12<Tag>::F() {
    u8* first = m_first;
    int i = m_count - 1;
    if (i >= 0) {
        for (;;) {
            ((Destroy12Fn)FUN_00595ad0)(first + i * 12);
            --i;
            if (i < 0) break;
        }
    }
    m_count = 0;
    u32 cap = m_cap;
    if ((cap & 0x80000000u) == 0) {
        ((S_BufAlloc*)&g_S_Allocator_c9d034)->Free(m_first, (cap & 0x3fffffffu) * 12);
    }
    m_cap = 0x80000000u;
    m_first = 0;
}
// FUNCTION: SpinTires.exe 0x0064a920 ?F@?$S_DestroyRelease12@$0GEKJCA@@@QAEXXZ size=100
// RELOC: 0x18 REL32 _FUN_00595ad0
// RELOC: 0x49 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x52 DIR32 _g_S_Allocator_c9d034
template void S_DestroyRelease12<0x64a920>::F();
// FUNCTION: SpinTires.exe 0x0064a990 ?F@?$S_DestroyRelease12@$0GEKJJA@@@QAEXXZ size=100
// RELOC: 0x18 REL32 _FUN_00595ad0
// RELOC: 0x49 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x52 DIR32 _g_S_Allocator_c9d034
template void S_DestroyRelease12<0x64a990>::F();

// Two 16-byte field copies plus float/int field stores.
struct S655700 {
    u8 m_pad[0x60];
    u32 m_60[4];        // +0x60
    u32 m_70[4];        // +0x70
    u32 m_80;           // +0x80
    float m_84, m_88;   // +0x84, +0x88
    void F(float d, float e, u32 c, const u32* b, const u32* a);
};
DECOMP_OFFSET_ASSERT(S655700, m_60, 0x60);
DECOMP_OFFSET_ASSERT(S655700, m_70, 0x70);
DECOMP_OFFSET_ASSERT(S655700, m_88, 0x88);
// FUNCTION: SpinTires.exe 0x00655700 ?F@S655700@@QAEXMMIPBI0@Z size=87
void S655700::F(float d, float e, u32 c, const u32* b, const u32* a) {
    m_84 = d;
    for (int i = 0; i < 4; ++i) m_60[i] = a[i];
    for (int i = 0; i < 4; ++i) m_70[i] = b[i];
    m_80 = c;
    m_88 = e;
}

// Vec4 fused multiply-add.
struct S65f860 {
    float m[4];
    void F(const float* add, const float* a, const float* b);
};
// FUNCTION: SpinTires.exe 0x0065f860 ?F@S65f860@@QAEXPBM00@Z size=61
void S65f860::F(const float* add, const float* a, const float* b) {
    for (int i = 0; i < 4; ++i) m[i] = a[i] * b[i] + add[i];
}

// Conditional release then pointer assignment, returning this.
extern "C" void __fastcall FUN_00595340(void* p);
struct S654270 {
    void* m_ptr;        // +0x00
    S654270* F(void* p);
};
// FUNCTION: SpinTires.exe 0x00654270 ?F@S654270@@QAEPAU1@PAX@Z size=28
// RELOC: 0xf REL32 @FUN_00595340@4
S654270* S654270::F(void* p) {
    if (p) FUN_00595340(p);
    m_ptr = p;
    return this;
}

// Conditional vtable slot +0x24 dispatch, else sum of scattered fields.
struct S_Virt24Call {
    virtual void P0() {} virtual void P1() {} virtual void P2() {}
    virtual void P3() {} virtual void P4() {} virtual void P5() {}
    virtual void P6() {} virtual void P7() {} virtual void P8() {}
    virtual int F24() = 0;
};
struct S65ab10 {
    u8 m_pad0[0x30];
    u32 m_30; u8 p1[0x1c];  // +0x30
    u32 m_50; u8 p2[0x1c];  // +0x50
    u32 m_70; u8 p3[0x1c];  // +0x70
    u32 m_90; u8 p4[0x1c];  // +0x90
    u32 m_b0; u8 p5[0x7c];  // +0xb0
    S_Virt24Call* m_130;    // +0x130
    int F();
};
DECOMP_OFFSET_ASSERT(S65ab10, m_30, 0x30);
DECOMP_OFFSET_ASSERT(S65ab10, m_b0, 0xb0);
DECOMP_OFFSET_ASSERT(S65ab10, m_130, 0x130);
// FUNCTION: SpinTires.exe 0x0065ab10 ?F@S65ab10@@QAEHXZ size=44
int S65ab10::F() {
    if (m_130) return m_130->F24();
    return m_b0 + m_90 + m_70 + m_50 + m_30;
}

// Range assign from another (first, count, cap) vector via global allocator.
// 94.4% (register/schedule): first difference target `js short 0x33` vs base
// `jl short 0x33` at 0x19; tail copy swaps count/src registers
// (`mov edx,[edi+4]` / `mov ecx,[edi]` vs base `mov ecx,[edi+4]` / `mov edx,[edi]`).
template<int Tag> struct S_AssignVec {
    int* m_first;       // +0x00
    int m_count;        // +0x04
    u32 m_cap;          // +0x08
    S_AssignVec* F(const S_AssignVec* src);
};
DECOMP_OFFSET_ASSERT(S_AssignVec<0>, m_cap, 0x08);

// Wave 33: `!(m_cap & 0x80000000u)` fixes `js` vs `jl` (94.4% -> 96.2% x2);
// remaining first difference is retail `mov ecx, [edi]` before `test edx,edx`
// vs base `mov ecx, [edi]` inside the copy loop (register/schedule).
template<int Tag> S_AssignVec<Tag>* S_AssignVec<Tag>::F(const S_AssignVec* src) {
    int cap = (int)(m_cap & 0x3fffffffu);
    if (cap < src->m_count) {
        if (!(m_cap & 0x80000000u)) {
            ((S_BufAlloc*)&g_S_Allocator_c9d034)->Free(m_first, (u32)(cap * 4));
        }
        int bytes = src->m_count * 4;
        m_first = (int*)((S_BufAlloc*)&g_S_Allocator_c9d034)->Alloc(&bytes);
        m_cap = bytes / 4;
    }
    int* dst = m_first;
    m_count = src->m_count;
    int n = m_count;
    if (n > 0) {
        int delta = (char*)src->m_first - (char*)dst;
        do {
            *dst = *(int*)((char*)dst + delta);
            ++dst;
        } while (--n);
    }
    return this;
}
// FUNCTION: SpinTires.exe 0x00647230 ?F@?$S_AssignVec@$0GEHCDA@@@QAEPAU1@PBU1@@Z size=136
// RELOC: 0x1f DIR32 _g_S_Allocator_c9d034
// RELOC: 0x2d DIR32 _g_S_Allocator_c9d034
// RELOC: 0x37 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x4c DIR32 _g_S_Allocator_c9d034
template S_AssignVec<0x647230>* S_AssignVec<0x647230>::F(const S_AssignVec*);
// FUNCTION: SpinTires.exe 0x00653030 ?F@?$S_AssignVec@$0GFDADA@@@QAEPAU1@PBU1@@Z size=136
// RELOC: 0x1f DIR32 _g_S_Allocator_c9d034
// RELOC: 0x2d DIR32 _g_S_Allocator_c9d034
// RELOC: 0x37 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x4c DIR32 _g_S_Allocator_c9d034
template S_AssignVec<0x653030>* S_AssignVec<0x653030>::F(const S_AssignVec*);

// Byte-stream fill driven by vtable slot +0x0c.
struct S_GetBytes {
    virtual void P0() {} virtual void P1() {} virtual void P2() {}
    virtual void Get(int** outPtr, int* outCount) = 0; // +0x0c
};
struct S_Call8bde00Method { void F(u32, void*); };
struct S_Call8bed00Method { void F(u32, void*); };
extern "C" int __stdcall FUN_008bed00(int a, int b);
template<int Tag, typename C> struct S_FillBytesFrom {
    u8 m_pad[8];
    u8 m_dest;          // +0x08
    void F(S_GetBytes* getter);
};
typedef S_FillBytesFrom<0, S_Call8bde00Method> S_FillBytesCheck;
DECOMP_OFFSET_ASSERT(S_FillBytesCheck, m_dest, 0x08);

template<int Tag, typename C> void S_FillBytesFrom<Tag, C>::F(S_GetBytes* getter) {
    u8* dst = &m_dest;
    int* ptr = 0;
    int count = 0;
    getter->Get(&ptr, &count);
    if (count > 0) {
        int i = 0;
        do {
            u32 b = ((u8*)ptr)[i];
            ((C*)dst)->F(b, getter);
            ++i;
        } while (i < count);
    }
}
// 96.4% (register/schedule): target `mov ebx,ecx` then `add ebx,8` after the
// virtual call; base emits `lea ebx,[ecx+8]` before it.
// FUNCTION: SpinTires.exe 0x0064d8d0 ?F@?$S_FillBytesFrom@$0GENINA@US_Call8bde00Method@@@@QAEXPAUS_GetBytes@@@Z size=83
// RELOC: 0x3f REL32 _FUN_008bde00@8
template void S_FillBytesFrom<0x64d8d0, S_Call8bde00Method>::F(S_GetBytes*);
// FUNCTION: SpinTires.exe 0x0064d930 ?F@?$S_FillBytesFrom@$0GENJDA@US_Call8bed00Method@@@@QAEXPAUS_GetBytes@@@Z size=83
// RELOC: 0x3f REL32 _FUN_008bed00@8
template void S_FillBytesFrom<0x64d930, S_Call8bed00Method>::F(S_GetBytes*);


// === WAVE 31 EXACT-TWIN HARVEST (exe_s) ===
extern "C" char g_exe_r_alloc[];
extern "C" char g_W31_AK_Alloc_00c9d034[];
namespace w31_s {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern "C" char g_exe_r_alloc[];
extern "C" unsigned long g_exe_r_tls_index;

struct Rec8 { int m_key; int m_value; };
struct AkAllocVtbl {
    u8 m_pad[0x10];
    void (__thiscall *m_free)(void*, void*, unsigned);
};
DECOMP_OFFSET_ASSERT(AkAllocVtbl, m_free, 0x10);
struct AkAlloc { AkAllocVtbl* m_vtbl; };
extern "C" AkAlloc g_AK_Alloc_00c9d034;

struct AkSub { void* m_data; s32 m_count; u32 m_cap; };
DECOMP_OFFSET_ASSERT(AkSub, m_cap, 0x08);
template <unsigned InnerScale, bool RevInner, typename Tag>
struct AkVecVec {
    AkSub* m_base;
    s32 m_count;
    u32 m_cap;
    void Clear();
};
template <unsigned InnerScale, bool RevInner, typename Tag>
void AkVecVec<InnerScale, RevInner, Tag>::Clear() {
    AkSub* base = m_base;
    s32 n = m_count - 1;
    s32 zero = 0;
    for (s32 i = n; i >= zero; --i) {
        AkSub* s = &base[i];
        s->m_count = zero;
        if (!(s->m_cap & 0x80000000u)) {
            u32 cap = s->m_cap & 0x3fffffffu;
            g_AK_Alloc_00c9d034.m_vtbl->m_free(&g_AK_Alloc_00c9d034,
                                               s->m_data, RevInner ? InnerScale * cap : cap * InnerScale);
        }
        s->m_data = (void*)zero;
        s->m_cap = 0x80000000u;
    }
    m_count = zero;
    if (!(m_cap & 0x80000000u)) {
        g_AK_Alloc_00c9d034.m_vtbl->m_free(&g_AK_Alloc_00c9d034,
                                           m_base, (m_cap & 0x3fffffffu) * 12);
    }
    m_base = 0;
    m_cap = 0x80000000u;
}

template<int ELEM, int TAG>
struct ResizeFill {
    u32* m_first; u32 m_count; u32 m_cap;
    void Resize(int n, const u32* value);
};
template<int ELEM, int TAG>
void ResizeFill<ELEM, TAG>::Resize(int n, const u32* value) {
    int cap = m_cap & 0x3fffffff;
    if (cap < n) {
        cap += cap;
        if (n >= cap) cap = n;
        FUN_005973d0((S_BufAlloc*)g_exe_r_alloc, this, cap, ELEM);
    }
    int old = m_count;
    int add = n - old;
    u32* dst = m_first + old * (ELEM / 4);
    for (int i = 0; i < add; ++i) dst[i] = *value;
    m_count = n;
}

template<int ELEM, int TAG>
struct ResizeFillAlloc {
    u32* m_first; u32 m_count; u32 m_cap;
    void Resize(void* alloc, int n, const u32* value);
};
template<int ELEM, int TAG>
void ResizeFillAlloc<ELEM, TAG>::Resize(void* alloc, int n, const u32* value) {
    int cap = m_cap & 0x3fffffff;
    if (cap < n) {
        cap += cap;
        if (n >= cap) cap = n;
        FUN_005973d0((S_BufAlloc*)alloc, this, cap, ELEM);
    }
    int old = m_count;
    int add = n - old;
    u32* dst = m_first + old * (ELEM / 4);
    for (int i = 0; i < add; ++i) dst[i] = *value;
    m_count = n;
}

template<int ElemSize, int Tag>
struct GrowT {
    u8* m_data;
    int m_size;
    int m_capacity;
    u8* GrowCtx(int* ctx, int n);
    u8* GrowGlobal(int n);
private:
    __forceinline u8* Impl(int* ctx, int n) {
        int old = m_size;
        int want = old + n;
        if ((m_capacity & 0x3fffffff) < want) {
            int cap = (m_capacity & 0x3fffffff) * 2;
            if (want >= cap) cap = want;
            FUN_005973d0((S_BufAlloc*)ctx, this, cap, ElemSize);
        }
        u8* base = m_data;
        m_size += n;
        return base + old * ElemSize;
    }
};
template<int ElemSize, int Tag>
u8* GrowT<ElemSize, Tag>::GrowCtx(int* ctx, int n) { return Impl(ctx, n); }
template<int ElemSize, int Tag>
u8* GrowT<ElemSize, Tag>::GrowGlobal(int n) { return Impl((int*)0x00c9d034, n); }

struct W31_AkTag0 {};
struct KeyList_00653000 {
    Rec8* m_data; int m_pad04; int m_limit;
    int Next(int index) const;
};
struct Grow_005bf070 { void Grow(void* alloc, u32 a, u32 b); };
struct WrapA0065a320 { void Call(u32 a, u32 b); };
} // namespace w31_s

// FUNCTION: SpinTires.exe 0x00640650 ?Clear@?$AkVecVec@$07$0A@UW31_AkTag0@w31_s@@@w31_s@@QAEXXZ size=145
// RELOC: 0x39 DIR32 _g_AK_Alloc_00c9d034
// RELOC: 0x42 DIR32 _g_AK_Alloc_00c9d034
// RELOC: 0x68 DIR32 _g_AK_Alloc_00c9d034
// RELOC: 0x7e DIR32 _g_AK_Alloc_00c9d034
template void w31_s::AkVecVec<8, false, w31_s::W31_AkTag0>::Clear();

// FUNCTION: SpinTires.exe 0x00644f70 ?Resize@?$ResizeFillAlloc@$03$0A@@w31_s@@QAEXPAXHPBI@Z size=89
// RELOC: 0x26 REL32 _FUN_005973d0
template void w31_s::ResizeFillAlloc<4, 0>::Resize(void*, int, const u32*);

// FUNCTION: SpinTires.exe 0x00645050 ?Resize@?$ResizeFill@$03$0A@@w31_s@@QAEXHPBI@Z size=89
// RELOC: 0x21 DIR32 _g_exe_r_alloc
// RELOC: 0x26 REL32 _FUN_005973d0
template void w31_s::ResizeFill<4, 0>::Resize(int, const u32*);

// FUNCTION: SpinTires.exe 0x006471e0 ?GrowCtx@?$GrowT@$07$00@w31_s@@QAEPAEPAHH@Z size=66
// RELOC: 0x2d REL32 _FUN_005973d0
template u8* w31_s::GrowT<8, 1>::GrowCtx(int*, int);

// FUNCTION: SpinTires.exe 0x00647420 ?GrowGlobal@?$GrowT@$07$01@w31_s@@QAEPAEH@Z size=66
// RELOC: 0x2d REL32 _FUN_005973d0
template u8* w31_s::GrowT<8, 2>::GrowGlobal(int);

// FUNCTION: SpinTires.exe 0x00653000 ?Next@KeyList_00653000@w31_s@@QBEHH@Z size=33
int w31_s::KeyList_00653000::Next(int index) const {
    ++index;
    while (index <= m_limit && m_data[index].m_key == -1) ++index;
    return index;
}

// FUNCTION: SpinTires.exe 0x0065a320 ?Call@WrapA0065a320@w31_s@@QAEXII@Z size=23
// RELOC: 0xb DIR32 _g_exe_r_alloc
// RELOC: 0x10 REL32 ?Grow@Grow_005bf070@w31_s@@QAEXPAXII@Z
void w31_s::WrapA0065a320::Call(u32 a, u32 b) {
    ((Grow_005bf070*)this)->Grow(&g_exe_r_alloc, a, b);
}

// Wave 39: 32-byte-scale buffer release with a trailing 16-bit field (66 B).
struct S_BufReleaseGW {
    void* m_ptr;    // +0x00
    int m_unused;   // +0x04
    u32 m_size;     // +0x08
    u16 m_flag;     // +0x0C
    void Release();
};
DECOMP_OFFSET_ASSERT(S_BufReleaseGW, m_flag, 0x0C);
// FUNCTION: SpinTires.exe 0x00675cd0 ?Release@S_BufReleaseGW@@QAEXXZ size=66
// RELOC: 0x13 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x27 DIR32 _g_S_Allocator_c9d034
void S_BufReleaseGW::Release() {
    m_unused = 0;
    if ((m_size & 0x80000000u) == 0) {
        ((S_BufAlloc*)&g_S_Allocator_c9d034)->Free(m_ptr, (m_size & 0x3fffffff) * 32);
    }
    int zero = 0;
    m_ptr = 0;
    m_size = 0x80000000u;
    m_flag = (u16)zero;
}

// Wave 39: TLS fetch + two-argument thiscall helper (51 B).
struct S_Call77a840 { void* F(u32 a, u32 b); };
// FUNCTION: SpinTires.exe 0x0077a8e0 _FUN_0077a8e0 size=51
// RELOC: 0x01 DIR32 _g_S_TlsIndex
// RELOC: 0x08 DIR32 __imp__TlsGetValue@4
// RELOC: 0x2e REL32 ?F@S_Call77a840@@QAEPAXHH@Z
extern "C" void* __cdecl FUN_0077a8e0(u32 a, u32 b) {
    S_TLSBlock* tls = (S_TLSBlock*)TlsGetValue(g_S_TlsIndex);
    S_TLSOwner34* owner = (S_TLSOwner34*)tls->m_owner;
    S_TLSWordHolder* p = owner->Get((u16)0x24);
    p->m_word = (u16)0x24;
    return ((S_Call77a840*)p)->F(a, b);
}
