#include "exe/exe_m.h"

#include <math.h>

namespace exe_m {

// ---------------------------------------------------------------------------
// Allocator header helpers (see AllocHeader in the header).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00595070 ?allocGetSize@exe_m@@YAHPAX0@Z size=8
int __cdecl allocGetSize(void* allocator, void* payload) {
    return reinterpret_cast<AllocHeader*>(payload)[-1].m_size;
}

// FUNCTION: SpinTires.exe 0x00595080 ?allocGetHeader@exe_m@@YAPAUAllocHeader@1@PAX0@Z size=8
AllocHeader* __cdecl allocGetHeader(void* allocator, void* payload) {
    return reinterpret_cast<AllocHeader*>(payload) - 1;
}

// ---------------------------------------------------------------------------
// Manager singleton field accessors (g_memMgr at 0x00cba838).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00595240 ?memMgrSetField08@exe_m@@YAXH@Z size=14
// RELOC: 0x06 DIR32 g_memMgr
void __cdecl memMgrSetField08(int value) {
    g_memMgr->m_field08 = value;
}

// FUNCTION: SpinTires.exe 0x005952b0 ?memMgrGetField08@exe_m@@YAHXZ size=9
// RELOC: 0x01 DIR32 g_memMgr
int __cdecl memMgrGetField08() {
    return g_memMgr->m_field08;
}

// FUNCTION: SpinTires.exe 0x00595670 ?memMgrField1cAddr@exe_m@@YAPAEXZ size=9
// RELOC: 0x01 DIR32 g_memMgr
u8* __cdecl memMgrField1cAddr() {
    return &g_memMgr->m_field1c;
}

// ---------------------------------------------------------------------------
// Trivial constructors.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00595680 ??0ClearWordA@exe_m@@QAE@XZ size=9
ClearWordA::ClearWordA() {
    m_value = 0;
}

// FUNCTION: SpinTires.exe 0x00595920 ??0ClearWordB@exe_m@@QAE@XZ size=9
ClearWordB::ClearWordB() {
    m_value = 0;
}

// ---------------------------------------------------------------------------
// Plain integer add.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00595790 ?addInts@exe_m@@YAHHH@Z size=11
int __cdecl addInts(int a, int b) {
    return a + b;
}

// ---------------------------------------------------------------------------
// Small counter.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x005951d0 ?tick@Counter@exe_m@@QAEXXZ size=12
void Counter::tick() {
    if (m_flags != 0) {
        ++m_count;
    }
}

// ---------------------------------------------------------------------------
// Type-tagged object constructor.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00595690 ??0TaggedFlags@exe_m@@QAE@XZ size=18
TaggedFlags::TaggedFlags() {
    m_type = -15;
    m_flags = 0x8000;
}

// ---------------------------------------------------------------------------
// Intrusive list node constructor.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x005956c0 ??0ListNode@exe_m@@QAE@PAX00@Z size=39
// RELOC: 0x18 DIR32 g_listHead
// RELOC: 0x20 DIR32 g_listHead
ListNode::ListNode(void* a, void* b, void* c) {
    m_a = a;
    m_b = b;
    m_c = c;
    m_next = g_listHead;
    g_listHead = this;
}

// ---------------------------------------------------------------------------
// Dynamic array.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00595c40 ?getCapacity@DynArray@exe_m@@QBEHXZ size=9
int DynArray::getCapacity() const {
    return m_capacityAndFlags & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x00595ca0 ??0DynArray@exe_m@@QAE@PAXHH@Z size=31
DynArray::DynArray(void* data, int size, int capacity) {
    m_data = data;
    m_size = size;
    m_capacityAndFlags = capacity | 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00595d30 ??0DynArrayAlt@exe_m@@QAE@PAXHH@Z size=31
DynArrayAlt::DynArrayAlt(void* data, int size, int capacity) {
    m_data = data;
    m_size = size;
    m_capacityAndFlags = capacity | 0x80000000;
}

// ---------------------------------------------------------------------------
// Field4.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00595d50 ?clear@Field4@exe_m@@QAEXXZ size=8
void Field4::clear() {
    m_value = 0;
}

// ---------------------------------------------------------------------------
// In-place array constructor.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00595e60 ??0InplaceArray@exe_m@@QAE@H@Z size=24
InplaceArray::InplaceArray(int size) {
    m_data = m_storage;
    m_size = size;
    m_capacityAndFlags = 0x800000ff;
}

// ---------------------------------------------------------------------------
// Flag word test.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00596870 ?hasFlag@FlagWord@exe_m@@QBEHI@Z size=20
int FlagWord::hasFlag(u32 mask) const {
    return (m_flags & mask) == mask;
}

// ---------------------------------------------------------------------------
// Vtable-storing constructors.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x005956b0 ??0VtblCtorA@exe_m@@QAE@H@Z size=11
// RELOC: 0x04 DIR32 ??_7VtblCtorA@exe_m@@6B@
VtblCtorA::VtblCtorA(int arg) {
}

// FUNCTION: SpinTires.exe 0x00596f30 ??0VtblA@exe_m@@QAE@XZ size=9
// RELOC: 0x04 DIR32 ??_7VtblA@exe_m@@6B@
VtblA::VtblA() {
}

// FUNCTION: SpinTires.exe 0x00596f40 ??0VtblB@exe_m@@QAE@XZ size=9
// RELOC: 0x04 DIR32 ??_7VtblB@exe_m@@6B@
VtblB::VtblB() {
}

// FUNCTION: SpinTires.exe 0x00596f60 ??0VtblC@exe_m@@QAE@XZ size=9
// RELOC: 0x04 DIR32 ??_7VtblC@exe_m@@6B@
VtblC::VtblC() {
}

// FUNCTION: SpinTires.exe 0x00596fc0 ??0VtblD@exe_m@@QAE@XZ size=9
// RELOC: 0x04 DIR32 ??_7VtblD@exe_m@@6B@
VtblD::VtblD() {
}

// ---------------------------------------------------------------------------
// Bit extraction.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00598770 ?getTopBit@BitWord@exe_m@@QBEIXZ size=9
u32 BitWord::getTopBit() const {
    // The u8 truncation stops MSVC from folding the (redundant) mask away.
    u8 top = (u8)(m_value >> 31);
    return top & 1;
}

// ---------------------------------------------------------------------------
// Tagged value.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00599ca0 ?isTag15@TaggedValue@exe_m@@QBE_NXZ size=9
bool TaggedValue::isTag15() const {
    return m_tag == 15;
}

// ---------------------------------------------------------------------------
// Float vector helpers.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00595ef0 ?absFloat@exe_m@@YAMM@Z size=15
float __cdecl absFloat(float x) {
    return fabs(x);
}

// FUNCTION: SpinTires.exe 0x00596890 ?setX@Vec4@exe_m@@QAEXPBM@Z size=11
void Vec4::setX(const float* p) {
    x = *p;
}

// FUNCTION: SpinTires.exe 0x00596950 ?setAll@Vec4@exe_m@@QAEXPBM@Z size=28
void Vec4::setAll(const float* p) {
    float v = *p;
    x = v;
    y = v;
    z = v;
    w = v;
}

// FUNCTION: SpinTires.exe 0x00596820 ?setAbs@Vec4@exe_m@@QAEXPBU12@@Z size=69
void Vec4::setAbs(const Vec4* v) {
    x = fabs(v->x);
    y = fabs(v->y);
    z = fabs(v->z);
    w = fabs(v->w);
}

// ---------------------------------------------------------------------------
// Transform storage / transpose.
// ---------------------------------------------------------------------------

// Residue: target `<nop>` vs base `fld st, dword ptr [ecx]` (FP/frame/EH).
// FUNCTION: SpinTires.exe 0x00595f00 ?get4x4@HkTransform@exe_m@@QBEXPAM@Z size=99
void HkTransform::get4x4(float* out) const {
    out[0] = m_col0.x;
    out[1] = m_col0.y;
    out[2] = m_col0.z;
    out[3] = 0.0f;
    out[4] = m_col1.x;
    out[5] = m_col1.y;
    out[6] = m_col1.z;
    out[7] = 0.0f;
    out[8] = m_col2.x;
    out[9] = m_col2.y;
    out[10] = m_col2.z;
    out[11] = 0.0f;
    out[12] = m_translation.x;
    out[13] = m_translation.y;
    out[14] = m_translation.z;
    out[15] = 1.0f;
}

// Residue: target `<nop>` vs base `fld st, dword ptr [ecx]` (FP/frame/EH).
// FUNCTION: SpinTires.exe 0x00595f70 ?get4x4Double@HkTransform@exe_m@@QBEXPAN@Z size=99
void HkTransform::get4x4Double(double* out) const {
    out[0] = m_col0.x;
    out[1] = m_col0.y;
    out[2] = m_col0.z;
    out[3] = 0.0;
    out[4] = m_col1.x;
    out[5] = m_col1.y;
    out[6] = m_col1.z;
    out[7] = 0.0;
    out[8] = m_col2.x;
    out[9] = m_col2.y;
    out[10] = m_col2.z;
    out[11] = 0.0;
    out[12] = m_translation.x;
    out[13] = m_translation.y;
    out[14] = m_translation.z;
    out[15] = 1.0;
}

// FUNCTION: SpinTires.exe 0x005968a0 ?setTranspose@HkTransform@exe_m@@QAEXABU12@@Z size=70
void HkTransform::setTranspose(const HkTransform& t) {
    // Copy the diagonal, clear the w terms, then swap each off-diagonal pair.
    m_col0.x = t.m_col0.x;
    m_col1.y = t.m_col1.y;
    m_col2.z = t.m_col2.z;
    m_col0.w = 0.0f;
    m_col1.w = 0.0f;
    m_col2.w = 0.0f;
    m_col0.y = t.m_col1.x;
    m_col1.x = t.m_col0.y;
    m_col0.z = t.m_col2.x;
    m_col2.x = t.m_col0.z;
    m_col1.z = t.m_col2.y;
    m_col2.y = t.m_col1.z;
}

// ---------------------------------------------------------------------------
// Six-word aggregate.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00595170 ??0SixInts@exe_m@@QAE@HHHHHH@Z size=46
SixInts::SixInts(int a, int b, int c, int d, int e, int f) {
    m0 = a;
    m1 = b;
    m2 = c;
    m3 = d;
    m4 = e;
    m5 = f;
}

// ---------------------------------------------------------------------------
// Float absolute value, two more instantiations.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x005975f0 ?absFloatB@exe_m@@YAMM@Z size=15
float __cdecl absFloatB(float x) {
    return fabs(x);
}

// FUNCTION: SpinTires.exe 0x00599060 ?absFloatC@exe_m@@YAMM@Z size=15
float __cdecl absFloatC(float x) {
    return fabs(x);
}

// ---------------------------------------------------------------------------
// Swapped halves + ones vector.
// ---------------------------------------------------------------------------

// Residue: target `mov [ecx+0xc], eax` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x005990f0 ?setSwapped@HalfPair@exe_m@@QAEXABU12@@Z size=67
void HalfPair::setSwapped(const HalfPair& in) {
    m_hi = in.m_lo;
    m_lo = in.m_hi;
    m_ones.x = 1.0f;
    m_ones.y = 1.0f;
    m_ones.z = 1.0f;
    m_ones.w = 1.0f;
}

// ---------------------------------------------------------------------------
// 12-float zero fill.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00599cb0 ?zero@Mat12@exe_m@@QAEXXZ size=38
void Mat12::zero() {
    m[0] = 0.0f;
    m[1] = 0.0f;
    m[2] = 0.0f;
    m[3] = 0.0f;
    m[4] = 0.0f;
    m[5] = 0.0f;
    m[6] = 0.0f;
    m[7] = 0.0f;
    m[8] = 0.0f;
    m[9] = 0.0f;
    m[10] = 0.0f;
    m[11] = 0.0f;
}

// ---------------------------------------------------------------------------
// Column-first 4x4 accessor.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00599ce0 ?GetAt@Float4x4Grid@exe_m@@QAEPAMHH@Z size=17
float* Float4x4Grid::GetAt(int col, int row) {
    return &m[row][col];
}

// ---------------------------------------------------------------------------
// Three-vector copy.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00599d50 ?set@Triple4@exe_m@@QAEXABUVec4@2@00@Z size=83
void Triple4::set(const Vec4& a, const Vec4& b, const Vec4& c) {
    m0 = a;
    m1 = b;
    m2 = c;
}

// ---------------------------------------------------------------------------
// Byte table accessor.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0059d440 ?GetAt@CharTable@exe_m@@QBEHH@Z size=15
int CharTable::GetAt(int i) const {
    return m_data[i];
}

// ---------------------------------------------------------------------------
// Int holder.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0059d450 ?set@IntHolder@exe_m@@QAEXH@Z size=9
void IntHolder::set(int v) {
    m_value = v;
}

// ---------------------------------------------------------------------------
// Byte comparison through an out pointer.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0059d4e0 ?isEqual@ByteEq@exe_m@@QBEPA_NPA_NE@Z size=18
bool* ByteEq::isEqual(bool* out, u8 other) const {
    *out = (m_value == other);
    return out;
}

// ---------------------------------------------------------------------------
// Default array constructors.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0059d530 ??0DynArray@exe_m@@QAE@XZ size=23
DynArray::DynArray() {
    m_data = 0;
    m_size = 0;
    m_capacityAndFlags = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0059d5f0 ??0DynArrayAlt@exe_m@@QAE@XZ size=23
DynArrayAlt::DynArrayAlt() {
    m_data = 0;
    m_size = 0;
    m_capacityAndFlags = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0059d710 ??0DynArrayC@exe_m@@QAE@XZ size=23
DynArrayC::DynArrayC() {
    m_data = 0;
    m_size = 0;
    m_capacityAndFlags = 0x80000000;
}

// ---------------------------------------------------------------------------
// Capacity accessors.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0059d680 ?getCapacity@DynArrayAlt@exe_m@@QBEHXZ size=9
int DynArrayAlt::getCapacity() const {
    return m_capacityAndFlags & 0x3fffffff;
}

// ---------------------------------------------------------------------------
// 12-byte element array accessors.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0059d550 ?GetAt@Arr12@exe_m@@QAEPAUElem12@2@H@Z size=15
Elem12* Arr12::GetAt(int i) {
    return &m_data[i];
}

// FUNCTION: SpinTires.exe 0x0059d620 ?GetAt@Arr12Alt@exe_m@@QAEPAUElem12@2@H@Z size=15
Elem12* Arr12Alt::GetAt(int i) {
    return &m_data[i];
}

// ---------------------------------------------------------------------------
// 4-byte element array accessors.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0059d640 ?GetAt@Arr4I@exe_m@@QAEPAHH@Z size=12
int* Arr4I::GetAt(int i) {
    return &m_data[i];
}

// FUNCTION: SpinTires.exe 0x0059d660 ?GetAt@Arr4J@exe_m@@QAEPAHH@Z size=12
int* Arr4J::GetAt(int i) {
    return &m_data[i];
}

// ---------------------------------------------------------------------------
// Five-int zeroing constructor.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0059d570 ??0FiveInts@exe_m@@QAE@XZ size=19
FiveInts::FiveInts() {
    m0 = 0;
    m1 = 0;
    m2 = 0;
    m3 = 0;
    m4 = 0;
}

// ---------------------------------------------------------------------------
// Count test.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0059d5d0 ?isEmpty@Counted@exe_m@@QBEPA_NPA_N@Z size=16
bool* Counted::isEmpty(bool* out) const {
    *out = (m_count == 0);
    return out;
}

// ---------------------------------------------------------------------------
// Three-int constructor.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0059d730 ?set@ThreeInts@exe_m@@QAEXHHH@Z size=23
void ThreeInts::set(int a, int b, int c) {
    m0 = a;
    m1 = b;
    m2 = c;
}

// ---------------------------------------------------------------------------
// Word-copy loops.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0059d790 ?copyWords@exe_m@@YAXPAHHPBH@Z size=34
void __cdecl copyWords(int* dst, int count, const int* src) {
    for (int i = 0; i < count; ++i) {
        dst[i] = src[i];
    }
}

// FUNCTION: SpinTires.exe 0x0059d7c0 ?copyWords2@exe_m@@YAXPAHPBHH@Z size=34
void __cdecl copyWords2(int* dst, const int* src, int count) {
    for (int i = 0; i < count; ++i) {
        dst[i] = src[i];
    }
}

// ---------------------------------------------------------------------------
// Plain record accessors.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0059d7f0 ?getField4@exe_m@@YAHPAUPlainFields@1@@Z size=8
int __cdecl getField4(PlainFields* p) {
    return p->m4;
}

// FUNCTION: SpinTires.exe 0x0059d800 ?getFieldC@exe_m@@YAHPAUPlainFields@1@@Z size=8
int __cdecl getFieldC(PlainFields* p) {
    return p->mc;
}

// FUNCTION: SpinTires.exe 0x0059d810 ?lessThan@exe_m@@YAXPAUPlainFields@1@PA_N@Z size=20
void __cdecl lessThan(PlainFields* p, bool* out) {
    *out = (u32)p->m4 < (u32)p->mc;
}

// FUNCTION: SpinTires.exe 0x0059d830 ?setField4@exe_m@@YAPAUPlainFields@1@PAU21@H@Z size=12
PlainFields* __cdecl setField4(PlainFields* p, int v) {
    p->m4 = v;
    return p;
}

// ---------------------------------------------------------------------------
// Two more default array constructors.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0059d990 ??0DynArrayD@exe_m@@QAE@XZ size=23
DynArrayD::DynArrayD() {
    m_data = 0;
    m_size = 0;
    m_capacityAndFlags = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0059d9b0 ??0DynArrayE@exe_m@@QAE@XZ size=23
DynArrayE::DynArrayE() {
    m_data = 0;
    m_size = 0;
    m_capacityAndFlags = 0x80000000;
}

// ---------------------------------------------------------------------------
// Single-word clear.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0059da60 ?clear@Field4B@exe_m@@QAEXXZ size=8
void Field4B::clear() {
    m_value = 0;
}

// ---------------------------------------------------------------------------
// Vtable-storing constructors.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0059ed00 ??0VtblCtorB@exe_m@@QAE@H@Z size=11
// RELOC: 0x04 DIR32 ??_7VtblCtorB@exe_m@@6B@
VtblCtorB::VtblCtorB(int arg) {
}

// FUNCTION: SpinTires.exe 0x0059ed30 ??0VtblCtorC@exe_m@@QAE@H@Z size=11
// RELOC: 0x04 DIR32 ??_7VtblCtorC@exe_m@@6B@
VtblCtorC::VtblCtorC(int arg) {
}

// ---------------------------------------------------------------------------
// Capacity getters.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0059f430 ?getCapacity@CapA@exe_m@@QBEHXZ size=9
int CapA::getCapacity() const {
    return m_capacityAndFlags & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x0059f460 ?getCapacity@CapB@exe_m@@QBEHXZ size=9
int CapB::getCapacity() const {
    return m_capacityAndFlags & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x0059f490 ?getCapacity@CapC@exe_m@@QBEHXZ size=9
int CapC::getCapacity() const {
    return m_capacityAndFlags & 0x3fffffff;
}

// ---------------------------------------------------------------------------
// Single-word clears.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0059f680 ?clear@Field4C@exe_m@@QAEXXZ size=8
void Field4C::clear() {
    m_value = 0;
}

// FUNCTION: SpinTires.exe 0x0059f6d0 ?clear@Field4D@exe_m@@QAEXXZ size=8
void Field4D::clear() {
    m_value = 0;
}

// FUNCTION: SpinTires.exe 0x0059f6e0 ?clear@Field4E@exe_m@@QAEXXZ size=8
void Field4E::clear() {
    m_value = 0;
}

// ---------------------------------------------------------------------------
// Conditional destructor calls.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0059fb70 ?destroyA@exe_m@@YAXPAUDtorBaseA@1@@Z size=15
// RELOC: 0x0a DIR32 ??_7DtorBaseA@exe_m@@6B@
void __cdecl destroyA(DtorBaseA* p) {
    if (p != 0) {
        p->~DtorBaseA();
    }
}

// FUNCTION: SpinTires.exe 0x0059fd10 ?destroyB@exe_m@@YAXPAUDtorBaseB@1@@Z size=15
// RELOC: 0x0a DIR32 ??_7DtorBaseB@exe_m@@6B@
void __cdecl destroyB(DtorBaseB* p) {
    if (p != 0) {
        p->~DtorBaseB();
    }
}

// ---------------------------------------------------------------------------
// Two more capacity getters.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0059fdc0 ?getCapacity@CapD@exe_m@@QBEHXZ size=9
int CapD::getCapacity() const {
    return m_capacityAndFlags & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x0059fdf0 ?getCapacity@CapE@exe_m@@QBEHXZ size=9
int CapE::getCapacity() const {
    return m_capacityAndFlags & 0x3fffffff;
}

// ---------------------------------------------------------------------------
// One more float absolute value.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0059b8a0 ?absFloatD@exe_m@@YAMM@Z size=15
float __cdecl absFloatD(float x) {
    return fabs(x);
}

// ---------------------------------------------------------------------------
// One-argument constructor.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0059c0c0 ??0CtorOne@exe_m@@QAE@H@Z size=11
CtorOne::CtorOne(int v) {
    m_value = v;
}

// ---------------------------------------------------------------------------
// Setter for a word at +0x288.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0059c120 ?set@BigField@exe_m@@QAEXH@Z size=13
void BigField::set(int v) {
    m_value = v;
}

// ---------------------------------------------------------------------------
// Vector element accessors.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00599dd0 ?getX@Vec4@exe_m@@QBEXPAM@Z size=11
void Vec4::getX(float* out) const {
    *out = x;
}

// FUNCTION: SpinTires.exe 0x00599de0 ?setX2@Vec4@exe_m@@QAEXPBM@Z size=11
void Vec4::setX2(const float* p) {
    x = *p;
}

// FUNCTION: SpinTires.exe 0x00599df0 ?setY@Vec4@exe_m@@QAEXPBM@Z size=12
void Vec4::setY(const float* p) {
    y = *p;
}

// FUNCTION: SpinTires.exe 0x00599e00 ?setZ@Vec4@exe_m@@QAEXPBM@Z size=12
void Vec4::setZ(const float* p) {
    z = *p;
}

// FUNCTION: SpinTires.exe 0x00599e10 ?getY@Vec4@exe_m@@QBEXPAM@Z size=12
void Vec4::getY(float* out) const {
    *out = y;
}

// FUNCTION: SpinTires.exe 0x00599e20 ?getZ@Vec4@exe_m@@QBEXPAM@Z size=12
void Vec4::getZ(float* out) const {
    *out = z;
}

// FUNCTION: SpinTires.exe 0x00599e30 ?setX3@Vec4@exe_m@@QAEXPBM@Z size=11
void Vec4::setX3(const float* p) {
    x = *p;
}

// FUNCTION: SpinTires.exe 0x00599e40 ?setCol1Y@Mat3@exe_m@@QAEXPBM@Z size=12
void Mat3::setCol1Y(const float* p) {
    m_col1.y = *p;
}

// FUNCTION: SpinTires.exe 0x00599e50 ?setCol2Z@Mat3@exe_m@@QAEXPBM@Z size=12
void Mat3::setCol2Z(const float* p) {
    m_col2.z = *p;
}

// ---------------------------------------------------------------------------
// Diagonal 3x3 matrix.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0059a0c0 ?setDiagonal@Mat3@exe_m@@QAEXPBM00@Z size=66
void Mat3::setDiagonal(const float* a, const float* b, const float* c) {
    m_col0.x = 0.0f;
    m_col0.y = 0.0f;
    m_col0.z = 0.0f;
    m_col0.w = 0.0f;
    m_col1.x = 0.0f;
    m_col1.y = 0.0f;
    m_col1.z = 0.0f;
    m_col1.w = 0.0f;
    m_col2.x = 0.0f;
    m_col2.y = 0.0f;
    m_col2.z = 0.0f;
    m_col2.w = 0.0f;
    m_col0.x = *a;
    m_col1.y = *b;
    m_col2.z = *c;
}

// ---------------------------------------------------------------------------
// Reciprocal vectors.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0059a140 ?setReciprocal@RecA@exe_m@@QAEXABUVec4@2@@Z size=41
void RecA::setReciprocal(const Vec4& v) {
    x = 1.0f / v.x;
    y = 1.0f / v.y;
    z = 1.0f / v.z;
    w = 1.0f / v.w;
}

// FUNCTION: SpinTires.exe 0x0059a170 ?setReciprocal@RecB@exe_m@@QAEXABUVec4@2@@Z size=41
void RecB::setReciprocal(const Vec4& v) {
    x = 1.0f / v.x;
    y = 1.0f / v.y;
    z = 1.0f / v.z;
    w = 1.0f / v.w;
}

// ---------------------------------------------------------------------------
// Entry table setter.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0059c1f0 ?set@EntryTable@exe_m@@QAEXHHHHH@Z size=44
void EntryTable::set(int i, int a, int b, int c, int d) {
    Entry* e = &m_entries[i];
    e->f0 = a;
    e->f4 = b;
    e->f8 = c;
    e->fc = d;
}

// ---------------------------------------------------------------------------
// Matrix * direction-vector (4x3 dot rows; v.w and the 4th matrix column are
// ignored). `this` is the destination vector.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0059a310 ?setMul@Vec4@exe_m@@QAEXABUMat4@2@ABU12@@Z size=143
void Vec4::setMul(const Mat4& m, const Vec4& v) {
    float vx = v.x, vy = v.y, vz = v.z;
    x = m.m_col0.x * vx + m.m_col1.x * vy + m.m_col2.x * vz;
    y = m.m_col0.y * vx + m.m_col1.y * vy + m.m_col2.y * vz;
    z = m.m_col0.z * vx + m.m_col1.z * vy + m.m_col2.z * vz;
    w = m.m_col0.w * vx + m.m_col1.w * vy + m.m_col2.w * vz;
}

// FUNCTION: SpinTires.exe 0x0059a3a0 ?setMulTranspose@Vec4@exe_m@@QAEXABUMat4@2@ABU12@@Z size=143
void Vec4::setMulTranspose(const Mat4& m, const Vec4& v) {
    float vx = v.x, vy = v.y, vz = v.z;
    x = m.m_col0.x * vx + m.m_col0.y * vy + m.m_col0.z * vz;
    y = m.m_col1.x * vx + m.m_col1.y * vy + m.m_col1.z * vz;
    z = m.m_col2.x * vx + m.m_col2.y * vy + m.m_col2.z * vz;
    w = m.m_col3.x * vx + m.m_col3.y * vy + m.m_col3.z * vz;
}

// ---------------------------------------------------------------------------
// Matrix * direction-vector, then add the translation column. `this` is the
// destination vector.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0059a1a0 ?setMulAdd@Vec4@exe_m@@QAEXABUMat4@2@ABU12@@Z size=193
void Vec4::setMulAdd(const Mat4& m, const Vec4& v) {
    float vx = v.x, vy = v.y, vz = v.z;
    Vec4 r;
    r.x = m.m_col0.x * vx + m.m_col1.x * vy + m.m_col2.x * vz;
    r.y = m.m_col0.y * vx + m.m_col1.y * vy + m.m_col2.y * vz;
    r.z = m.m_col0.z * vx + m.m_col1.z * vy + m.m_col2.z * vz;
    r.w = m.m_col0.w * vx + m.m_col1.w * vy + m.m_col2.w * vz;
    x = r.x + m.m_col3.x;
    y = r.y + m.m_col3.y;
    z = r.z + m.m_col3.z;
    w = r.w + m.m_col3.w;
}

// FUNCTION: SpinTires.exe 0x0059a430 ?setMulAdd2@Vec4@exe_m@@QAEXABUMat4@2@ABU12@@Z size=193
void Vec4::setMulAdd2(const Mat4& m, const Vec4& v) {
    float vx = v.x, vy = v.y, vz = v.z;
    Vec4 r;
    r.x = m.m_col0.x * vx + m.m_col1.x * vy + m.m_col2.x * vz;
    r.y = m.m_col0.y * vx + m.m_col1.y * vy + m.m_col2.y * vz;
    r.z = m.m_col0.z * vx + m.m_col1.z * vy + m.m_col2.z * vz;
    r.w = m.m_col0.w * vx + m.m_col1.w * vy + m.m_col2.w * vz;
    x = r.x + m.m_col3.x;
    y = r.y + m.m_col3.y;
    z = r.z + m.m_col3.z;
    w = r.w + m.m_col3.w;
}

// FUNCTION: SpinTires.exe 0x00596970 ?setMulTranspose2@Vec4@exe_m@@QAEXABUMat4@2@ABU12@@Z size=143
void Vec4::setMulTranspose2(const Mat4& m, const Vec4& v) {
    float vx = v.x, vy = v.y, vz = v.z;
    x = m.m_col0.x * vx + m.m_col0.y * vy + m.m_col0.z * vz;
    y = m.m_col1.x * vx + m.m_col1.y * vy + m.m_col1.z * vz;
    z = m.m_col2.x * vx + m.m_col2.y * vy + m.m_col2.z * vz;
    w = m.m_col3.x * vx + m.m_col3.y * vy + m.m_col3.z * vz;
}

// ---------------------------------------------------------------------------
// Transform stores.
// ---------------------------------------------------------------------------

// Residue: target `fst dword ptr [ecx+0x2c], st` vs base `<nop>` (FP/frame/EH).
// FUNCTION: SpinTires.exe 0x00595fe0 ?set4x4@HkTransform@exe_m@@QAEXPBM@Z size=96
void HkTransform::set4x4(const float* m) {
    m_col0.x = m[0];
    m_col0.y = m[1];
    m_col0.z = m[2];
    m_col0.w = 0.0f;
    m_col1.x = m[4];
    m_col1.y = m[5];
    m_col1.z = m[6];
    m_col1.w = 0.0f;
    m_col2.x = m[8];
    m_col2.y = m[9];
    m_col2.z = m[10];
    m_col2.w = 0.0f;
    m_translation.x = m[12];
    m_translation.y = m[13];
    m_translation.z = m[14];
    m_translation.w = 1.0f;
}

// Residue: target `fst dword ptr [ecx+0x2c], st` vs base `<nop>` (FP/frame/EH).
// FUNCTION: SpinTires.exe 0x00596040 ?set4x4Double@HkTransform@exe_m@@QAEXPBN@Z size=96
void HkTransform::set4x4Double(const double* m) {
    m_col0.x = (float)m[0];
    m_col0.y = (float)m[1];
    m_col0.z = (float)m[2];
    m_col0.w = 0.0f;
    m_col1.x = (float)m[4];
    m_col1.y = (float)m[5];
    m_col1.z = (float)m[6];
    m_col1.w = 0.0f;
    m_col2.x = (float)m[8];
    m_col2.y = (float)m[9];
    m_col2.z = (float)m[10];
    m_col2.w = 0.0f;
    m_translation.x = (float)m[12];
    m_translation.y = (float)m[13];
    m_translation.z = (float)m[14];
    m_translation.w = 1.0f;
}

// ---------------------------------------------------------------------------
// Second 4x4 grid instantiation.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00599d00 ?GetAt@Float4x4GridB@exe_m@@QAEPAMHH@Z size=17
float* Float4x4GridB::GetAt(int col, int row) {
    return &m[row][col];
}

// ---------------------------------------------------------------------------
// Vector from four float pointers.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00599e70 ?set4@Vec4FromPtrs@exe_m@@QAEXPBM000@Z size=38
void Vec4FromPtrs::set4(const float* px, const float* py, const float* pz, const float* pw) {
    x = *px;
    y = *py;
    z = *pz;
    w = *pw;
}

// ---------------------------------------------------------------------------
// Negated vector (second instantiation).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x005988c0 ?setNeg@Vec4Neg@exe_m@@QAEXABUVec4@2@@Z size=35
void Vec4Neg::setNeg(const Vec4& v) {
    x = -v.x;
    y = -v.y;
    z = -v.z;
    w = v.w;
}

// ---------------------------------------------------------------------------
// First-component arithmetic / comparison helpers.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x005986d0 ?addTo@Vec4Ops@exe_m@@QBEPAMPAMPBM@Z size=17
float* Vec4Ops::addTo(float* out, const float* b) const {
    *out = *b + x;
    return out;
}

// Residue: target `mov eax, [esp+0x8]` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x005986f0 ?subFrom@Vec4Ops@exe_m@@QBEPAMPAMPBM@Z size=17
float* Vec4Ops::subFrom(float* out, const float* b) const {
    *out = x - *b;
    return out;
}

// FUNCTION: SpinTires.exe 0x00598710 ?mulBy@Vec4Ops@exe_m@@QBEPAMPAMPBM@Z size=17
float* Vec4Ops::mulBy(float* out, const float* b) const {
    *out = *b * x;
    return out;
}

// FUNCTION: SpinTires.exe 0x00598730 ?lessF@Vec4Ops@exe_m@@QBEHPBM@Z size=30
int Vec4Ops::lessF(const float* b) const {
    return x < *b;
}

// FUNCTION: SpinTires.exe 0x00598750 ?greaterF@Vec4Ops@exe_m@@QBEHPBM@Z size=30
int Vec4Ops::greaterF(const float* b) const {
    return x > *b;
}

// FUNCTION: SpinTires.exe 0x00598980 ?scale@Vec4Ops@exe_m@@QAEXPBM0@Z size=53
void Vec4Ops::scale(const float* s, const float* v) {
    float f = *s;
    x = v[0] * f;
    y = v[1] * f;
    z = v[2] * f;
    w = v[3] * f;
}

// FUNCTION: SpinTires.exe 0x005989c0 ?getW@Vec4Ops@exe_m@@QBEXPAM@Z size=12
void Vec4Ops::getW(float* out) const {
    *out = w;
}

// FUNCTION: SpinTires.exe 0x00598b00 ?setNeg@Vec4NegB@exe_m@@QAEXABUVec4@2@@Z size=35
void Vec4NegB::setNeg(const Vec4& v) {
    x = -v.x;
    y = -v.y;
    z = -v.z;
    w = v.w;
}

// ---------------------------------------------------------------------------
// Global float constant.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x005988a0 ?getConstFloat@exe_m@@YAXPAM@Z size=13
// RELOC: 0x02 DIR32 g_EM_ConstFloat
void __cdecl getConstFloat(float* out) {
    *out = g_EM_ConstFloat;
}

// ---------------------------------------------------------------------------
// Unclaimed leaves in 0x00580000..0x0059ffff (documented blockers):
//
//  0x005948b9  __SEH_epilog4 (20B)  - CRT exception epilogue written in asm
//                                    (fs:[0] access); not expressible in C++.
//  0x00595ec0  fxam NaN test (42B)  - `fld; fxam; fnstsw; ...`; fxam has no
//  0x00597580  fxam NaN test (42B)    C++ spelling in MSVC 9.
//  0x00598ff0  fxam NaN test (42B)
//  0x005960a0  transform inverse (207B) - 79.7%-class x87 scheduling; the
//  0x00596ba0  transform inverse (207B)   transposed-rotation half matches,
//                                        the negated-translation dot products
//                                        reorder (52% best).
//  0x0059a270  M^T*(v-t) (156B)    - 83.3% best; the y/w rows load their two
//  0x0059a500  M^T*(v-t) (156B)      products in the opposite order.
//
// Everything else in the range is either annotated above or belongs to a
// function outside this unit's leaf set.
// ---------------------------------------------------------------------------

}  // namespace exe_m
