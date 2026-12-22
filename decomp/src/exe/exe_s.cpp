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
    m_v[4] = src[4];
    m_v[5] = src[5];
    m_v[6] = src[6];
    m_v[7] = src[7];
    return this;
}

// Residue: target `add ecx, 0x10` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x0065ff40 ?CopyFrom@S65ff40@exe_s@@QAEPAU12@PBH@Z size=57
S65ff40* S65ff40::CopyFrom(const int* src) {
    m_v[0] = src[0];
    m_v[1] = src[1];
    m_v[2] = src[2];
    m_v[3] = src[3];
    m_v[4] = src[4];
    m_v[5] = src[5];
    m_v[6] = src[6];
    m_v[7] = src[7];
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
