#include "exe/exe_m.h"
#include "exe/wave38_tls2.h"

#include <math.h>
#include <intrin.h>
#include <windows.h>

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
    Vec4* alias = &m_translation;
    alias->w = 0.0f;
    m_translation.w = 1.0f;
}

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
    Vec4* alias = &m_translation;
    alias->w = 0.0f;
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
// Single-word field getters.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00596fa0 ?get@Field28@exe_m@@QBEHXZ size=4
int Field28::get() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x00596fb0 ?get@Field30@exe_m@@QBEHXZ size=4
int Field30::get() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x0059d560 ?get@Field04A@exe_m@@QBEHXZ size=4
int Field04A::get() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x0059d5e0 ?get@Field10@exe_m@@QBEHXZ size=4
int Field10::get() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x0059d630 ?get@Field04B@exe_m@@QBEHXZ size=4
int Field04B::get() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x0059d650 ?get@Field04C@exe_m@@QBEHXZ size=4
int Field04C::get() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x0059d670 ?get@Field04D@exe_m@@QBEHXZ size=4
int Field04D::get() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x0059c290 ?get@Field60Arg@exe_m@@QBEHH@Z size=6
int Field60Arg::get(int arg) const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x00599db0 ?get@FieldAddr10@exe_m@@QAEPAHXZ size=4
int* FieldAddr10::get() {
    return &m_value;
}

// ---------------------------------------------------------------------------
// Byte / float cells.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0059d4d0 ?get@ByteCell@exe_m@@QBEHXZ size=4
int ByteCell::get() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x0059bd30 ?clear@FloatCell@exe_m@@QAEXXZ size=5
void FloatCell::clear() {
    m_value = 0.0f;
}

// ---------------------------------------------------------------------------
// Chained getters.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0059c160 ?get30@ChainA@exe_m@@QBEHXZ size=7
int ChainA::get30() const {
    return m_inner->m_30;
}

// FUNCTION: SpinTires.exe 0x0059c170 ?get2c@ChainB@exe_m@@QBEHXZ size=7
int ChainB::get2c() const {
    return m_inner->m_2c;
}

// ---------------------------------------------------------------------------
// Constant getters.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0059c100 ?get@ConstantOne@exe_m@@QAEHXZ size=6
int ConstantOne::get() {
    return 1;
}

// ---------------------------------------------------------------------------
// Manager singleton getter.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00595740 ?getMemMgr@exe_m@@YAPAUMemMgr@1@XZ size=6
// RELOC: 0x01 DIR32 g_memMgr
MemMgr* __cdecl getMemMgr() {
    return g_memMgr;
}

// ---------------------------------------------------------------------------
// Address-of-global getters.  The data objects themselves live in .data and
// are only ever referenced by address here, so they stay opaque words.
// ---------------------------------------------------------------------------

extern "C" int g_EM_Data_bece58;   // 0x00bece58
extern "C" int g_EM_Data_bece60;   // 0x00bece60
extern "C" int g_EM_Data_cc02cc;   // 0x00cc02cc
extern "C" int g_EM_Data_cc032c;   // 0x00cc032c
extern "C" int g_EM_Data_cc086c;   // 0x00cc086c
extern "C" int g_EM_Data_cc089c;   // 0x00cc089c
extern "C" int g_EM_Data_cc08e4;   // 0x00cc08e4
extern "C" int g_EM_Data_cc092c;   // 0x00cc092c
extern "C" int g_EM_Data_cc095c;   // 0x00cc095c
extern "C" int g_EM_Data_cc098c;   // 0x00cc098c
extern "C" int g_EM_Data_cc09bc;   // 0x00cc09bc
extern "C" int g_EM_Data_cc09ec;   // 0x00cc09ec
extern "C" int g_EM_Data_cc0a1c;   // 0x00cc0a1c
extern "C" int g_EM_Data_cc0a7c;   // 0x00cc0a7c
extern "C" int g_EM_Data_cc0ac4;   // 0x00cc0ac4
extern "C" int g_EM_Data_cc0af4;   // 0x00cc0af4
extern "C" int g_EM_Data_cc0b24;   // 0x00cc0b24
extern "C" int g_EM_Data_cc0b54;   // 0x00cc0b54
extern "C" int g_EM_Data_cc0b84;   // 0x00cc0b84
extern "C" int g_EM_Data_befa54;   // 0x00befa54

// FUNCTION: SpinTires.exe 0x00595200 ?getData_bece58@exe_m@@YAPAHXZ size=6
// RELOC: 0x01 DIR32 g_EM_Data_bece58
int* __cdecl getData_bece58() {
    return &g_EM_Data_bece58;
}

// FUNCTION: SpinTires.exe 0x0059edd0 ?getData_cc02cc@exe_m@@YAPAHXZ size=6
// RELOC: 0x01 DIR32 g_EM_Data_cc02cc
int* __cdecl getData_cc02cc() {
    return &g_EM_Data_cc02cc;
}

// FUNCTION: SpinTires.exe 0x0059ee10 ?getData_cc032c@exe_m@@YAPAHXZ size=6
// RELOC: 0x01 DIR32 g_EM_Data_cc032c
int* __cdecl getData_cc032c() {
    return &g_EM_Data_cc032c;
}

// FUNCTION: SpinTires.exe 0x0059f180 ?getData_cc086c@exe_m@@YAPAHXZ size=6
// RELOC: 0x01 DIR32 g_EM_Data_cc086c
int* __cdecl getData_cc086c() {
    return &g_EM_Data_cc086c;
}

// FUNCTION: SpinTires.exe 0x0059f1f0 ?getData_cc089c@exe_m@@YAPAHXZ size=6
// RELOC: 0x01 DIR32 g_EM_Data_cc089c
int* __cdecl getData_cc089c() {
    return &g_EM_Data_cc089c;
}

// FUNCTION: SpinTires.exe 0x0059f210 ?getData_cc08e4@exe_m@@YAPAHXZ size=6
// RELOC: 0x01 DIR32 g_EM_Data_cc08e4
int* __cdecl getData_cc08e4() {
    return &g_EM_Data_cc08e4;
}

// FUNCTION: SpinTires.exe 0x0059f230 ?getData_cc092c@exe_m@@YAPAHXZ size=6
// RELOC: 0x01 DIR32 g_EM_Data_cc092c
int* __cdecl getData_cc092c() {
    return &g_EM_Data_cc092c;
}

// FUNCTION: SpinTires.exe 0x0059f250 ?getData_cc095c@exe_m@@YAPAHXZ size=6
// RELOC: 0x01 DIR32 g_EM_Data_cc095c
int* __cdecl getData_cc095c() {
    return &g_EM_Data_cc095c;
}

// FUNCTION: SpinTires.exe 0x0059f260 ?getData_cc098c@exe_m@@YAPAHXZ size=6
// RELOC: 0x01 DIR32 g_EM_Data_cc098c
int* __cdecl getData_cc098c() {
    return &g_EM_Data_cc098c;
}

// FUNCTION: SpinTires.exe 0x0059f280 ?getData_cc09bc@exe_m@@YAPAHXZ size=6
// RELOC: 0x01 DIR32 g_EM_Data_cc09bc
int* __cdecl getData_cc09bc() {
    return &g_EM_Data_cc09bc;
}

// FUNCTION: SpinTires.exe 0x0059f2a0 ?getData_cc09ec@exe_m@@YAPAHXZ size=6
// RELOC: 0x01 DIR32 g_EM_Data_cc09ec
int* __cdecl getData_cc09ec() {
    return &g_EM_Data_cc09ec;
}

// FUNCTION: SpinTires.exe 0x0059f2c0 ?getData_cc0a1c@exe_m@@YAPAHXZ size=6
// RELOC: 0x01 DIR32 g_EM_Data_cc0a1c
int* __cdecl getData_cc0a1c() {
    return &g_EM_Data_cc0a1c;
}

// FUNCTION: SpinTires.exe 0x0059fb90 ?getData_bece60@exe_m@@YAPAHXZ size=6
// RELOC: 0x01 DIR32 g_EM_Data_bece60
int* __cdecl getData_bece60() {
    return &g_EM_Data_bece60;
}

// FUNCTION: SpinTires.exe 0x0059fba0 ?getData_cc0a7c@exe_m@@YAPAHXZ size=6
// RELOC: 0x01 DIR32 g_EM_Data_cc0a7c
int* __cdecl getData_cc0a7c() {
    return &g_EM_Data_cc0a7c;
}

// FUNCTION: SpinTires.exe 0x0059fc20 ?getData_cc0ac4@exe_m@@YAPAHXZ size=6
// RELOC: 0x01 DIR32 g_EM_Data_cc0ac4
int* __cdecl getData_cc0ac4() {
    return &g_EM_Data_cc0ac4;
}

// FUNCTION: SpinTires.exe 0x0059fc50 ?getData_cc0af4@exe_m@@YAPAHXZ size=6
// RELOC: 0x01 DIR32 g_EM_Data_cc0af4
int* __cdecl getData_cc0af4() {
    return &g_EM_Data_cc0af4;
}

// FUNCTION: SpinTires.exe 0x0059fc60 ?getData_cc0b24@exe_m@@YAPAHXZ size=6
// RELOC: 0x01 DIR32 g_EM_Data_cc0b24
int* __cdecl getData_cc0b24() {
    return &g_EM_Data_cc0b24;
}

// FUNCTION: SpinTires.exe 0x0059fc70 ?getData_cc0b54@exe_m@@YAPAHXZ size=6
// RELOC: 0x01 DIR32 g_EM_Data_cc0b54
int* __cdecl getData_cc0b54() {
    return &g_EM_Data_cc0b54;
}

// FUNCTION: SpinTires.exe 0x0059fc90 ?getData_cc0b84@exe_m@@YAPAHXZ size=6
// RELOC: 0x01 DIR32 g_EM_Data_cc0b84
int* __cdecl getData_cc0b84() {
    return &g_EM_Data_cc0b84;
}

// FUNCTION: SpinTires.exe 0x0059fd20 ?getData_befa54@exe_m@@YAPAHXZ size=6
// RELOC: 0x01 DIR32 g_EM_Data_befa54
int* __cdecl getData_befa54() {
    return &g_EM_Data_befa54;
}

// ---------------------------------------------------------------------------
// Store of a global address into the object.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0059ed40 ?init@PtrHolderA@exe_m@@QAEXXZ size=7
// RELOC: 0x02 DIR32 g_EM_Data_bece58
void PtrHolderA::init() {
    m_ptr = &g_EM_Data_bece58;
}

// ---------------------------------------------------------------------------
// More address-of-global getters (0x30-byte-strided table).
// ---------------------------------------------------------------------------

extern "C" int g_EM_Data_cc02fc;   // 0x00cc02fc
extern "C" int g_EM_Data_cc035c;   // 0x00cc035c
extern "C" int g_EM_Data_cc038c;   // 0x00cc038c
extern "C" int g_EM_Data_cc03bc;   // 0x00cc03bc
extern "C" int g_EM_Data_cc03ec;   // 0x00cc03ec
extern "C" int g_EM_Data_cc041c;   // 0x00cc041c
extern "C" int g_EM_Data_cc044c;   // 0x00cc044c
extern "C" int g_EM_Data_cc047c;   // 0x00cc047c
extern "C" int g_EM_Data_cc04ac;   // 0x00cc04ac
extern "C" int g_EM_Data_cc04dc;   // 0x00cc04dc
extern "C" int g_EM_Data_cc050c;   // 0x00cc050c
extern "C" int g_EM_Data_cc053c;   // 0x00cc053c
extern "C" int g_EM_Data_cc056c;   // 0x00cc056c
extern "C" int g_EM_Data_cc059c;   // 0x00cc059c
extern "C" int g_EM_Data_cc05cc;   // 0x00cc05cc
extern "C" int g_EM_Data_cc05fc;   // 0x00cc05fc
extern "C" int g_EM_Data_cc062c;   // 0x00cc062c
extern "C" int g_EM_Data_cc065c;   // 0x00cc065c
extern "C" int g_EM_Data_cc068c;   // 0x00cc068c
extern "C" int g_EM_Data_cc06bc;   // 0x00cc06bc
extern "C" int g_EM_Data_cc06ec;   // 0x00cc06ec
extern "C" int g_EM_Data_cc071c;   // 0x00cc071c
extern "C" int g_EM_Data_cc074c;   // 0x00cc074c
extern "C" int g_EM_Data_cc077c;   // 0x00cc077c
extern "C" int g_EM_Data_cc07ac;   // 0x00cc07ac
extern "C" int g_EM_Data_cc07dc;   // 0x00cc07dc
extern "C" int g_EM_Data_cc080c;   // 0x00cc080c
extern "C" int g_EM_Data_cc083c;   // 0x00cc083c

// FUNCTION: SpinTires.exe 0x59edf0 ?getData_cc02fc@exe_m@@YAPAHXZ size=6
// RELOC: 0x01 DIR32 g_EM_Data_cc02fc
int* __cdecl getData_cc02fc() {
    return &g_EM_Data_cc02fc;
}

// FUNCTION: SpinTires.exe 0x59ee30 ?getData_cc035c@exe_m@@YAPAHXZ size=6
// RELOC: 0x01 DIR32 g_EM_Data_cc035c
int* __cdecl getData_cc035c() {
    return &g_EM_Data_cc035c;
}

// FUNCTION: SpinTires.exe 0x59ee50 ?getData_cc038c@exe_m@@YAPAHXZ size=6
// RELOC: 0x01 DIR32 g_EM_Data_cc038c
int* __cdecl getData_cc038c() {
    return &g_EM_Data_cc038c;
}

// FUNCTION: SpinTires.exe 0x59ee70 ?getData_cc03bc@exe_m@@YAPAHXZ size=6
// RELOC: 0x01 DIR32 g_EM_Data_cc03bc
int* __cdecl getData_cc03bc() {
    return &g_EM_Data_cc03bc;
}

// FUNCTION: SpinTires.exe 0x59ee90 ?getData_cc03ec@exe_m@@YAPAHXZ size=6
// RELOC: 0x01 DIR32 g_EM_Data_cc03ec
int* __cdecl getData_cc03ec() {
    return &g_EM_Data_cc03ec;
}

// FUNCTION: SpinTires.exe 0x59eeb0 ?getData_cc041c@exe_m@@YAPAHXZ size=6
// RELOC: 0x01 DIR32 g_EM_Data_cc041c
int* __cdecl getData_cc041c() {
    return &g_EM_Data_cc041c;
}

// FUNCTION: SpinTires.exe 0x59eed0 ?getData_cc044c@exe_m@@YAPAHXZ size=6
// RELOC: 0x01 DIR32 g_EM_Data_cc044c
int* __cdecl getData_cc044c() {
    return &g_EM_Data_cc044c;
}

// FUNCTION: SpinTires.exe 0x59eef0 ?getData_cc047c@exe_m@@YAPAHXZ size=6
// RELOC: 0x01 DIR32 g_EM_Data_cc047c
int* __cdecl getData_cc047c() {
    return &g_EM_Data_cc047c;
}

// FUNCTION: SpinTires.exe 0x59ef10 ?getData_cc04ac@exe_m@@YAPAHXZ size=6
// RELOC: 0x01 DIR32 g_EM_Data_cc04ac
int* __cdecl getData_cc04ac() {
    return &g_EM_Data_cc04ac;
}

// FUNCTION: SpinTires.exe 0x59ef30 ?getData_cc04dc@exe_m@@YAPAHXZ size=6
// RELOC: 0x01 DIR32 g_EM_Data_cc04dc
int* __cdecl getData_cc04dc() {
    return &g_EM_Data_cc04dc;
}

// FUNCTION: SpinTires.exe 0x59ef50 ?getData_cc050c@exe_m@@YAPAHXZ size=6
// RELOC: 0x01 DIR32 g_EM_Data_cc050c
int* __cdecl getData_cc050c() {
    return &g_EM_Data_cc050c;
}

// FUNCTION: SpinTires.exe 0x59ef70 ?getData_cc053c@exe_m@@YAPAHXZ size=6
// RELOC: 0x01 DIR32 g_EM_Data_cc053c
int* __cdecl getData_cc053c() {
    return &g_EM_Data_cc053c;
}

// FUNCTION: SpinTires.exe 0x59ef90 ?getData_cc056c@exe_m@@YAPAHXZ size=6
// RELOC: 0x01 DIR32 g_EM_Data_cc056c
int* __cdecl getData_cc056c() {
    return &g_EM_Data_cc056c;
}

// FUNCTION: SpinTires.exe 0x59efb0 ?getData_cc059c@exe_m@@YAPAHXZ size=6
// RELOC: 0x01 DIR32 g_EM_Data_cc059c
int* __cdecl getData_cc059c() {
    return &g_EM_Data_cc059c;
}

// FUNCTION: SpinTires.exe 0x59efd0 ?getData_cc05cc@exe_m@@YAPAHXZ size=6
// RELOC: 0x01 DIR32 g_EM_Data_cc05cc
int* __cdecl getData_cc05cc() {
    return &g_EM_Data_cc05cc;
}

// FUNCTION: SpinTires.exe 0x59eff0 ?getData_cc05fc@exe_m@@YAPAHXZ size=6
// RELOC: 0x01 DIR32 g_EM_Data_cc05fc
int* __cdecl getData_cc05fc() {
    return &g_EM_Data_cc05fc;
}

// FUNCTION: SpinTires.exe 0x59f010 ?getData_cc062c@exe_m@@YAPAHXZ size=6
// RELOC: 0x01 DIR32 g_EM_Data_cc062c
int* __cdecl getData_cc062c() {
    return &g_EM_Data_cc062c;
}

// FUNCTION: SpinTires.exe 0x59f030 ?getData_cc065c@exe_m@@YAPAHXZ size=6
// RELOC: 0x01 DIR32 g_EM_Data_cc065c
int* __cdecl getData_cc065c() {
    return &g_EM_Data_cc065c;
}

// FUNCTION: SpinTires.exe 0x59f050 ?getData_cc068c@exe_m@@YAPAHXZ size=6
// RELOC: 0x01 DIR32 g_EM_Data_cc068c
int* __cdecl getData_cc068c() {
    return &g_EM_Data_cc068c;
}

// FUNCTION: SpinTires.exe 0x59f070 ?getData_cc06bc@exe_m@@YAPAHXZ size=6
// RELOC: 0x01 DIR32 g_EM_Data_cc06bc
int* __cdecl getData_cc06bc() {
    return &g_EM_Data_cc06bc;
}

// FUNCTION: SpinTires.exe 0x59f090 ?getData_cc06ec@exe_m@@YAPAHXZ size=6
// RELOC: 0x01 DIR32 g_EM_Data_cc06ec
int* __cdecl getData_cc06ec() {
    return &g_EM_Data_cc06ec;
}

// FUNCTION: SpinTires.exe 0x59f0b0 ?getData_cc071c@exe_m@@YAPAHXZ size=6
// RELOC: 0x01 DIR32 g_EM_Data_cc071c
int* __cdecl getData_cc071c() {
    return &g_EM_Data_cc071c;
}

// FUNCTION: SpinTires.exe 0x59f0d0 ?getData_cc074c@exe_m@@YAPAHXZ size=6
// RELOC: 0x01 DIR32 g_EM_Data_cc074c
int* __cdecl getData_cc074c() {
    return &g_EM_Data_cc074c;
}

// FUNCTION: SpinTires.exe 0x59f0f0 ?getData_cc077c@exe_m@@YAPAHXZ size=6
// RELOC: 0x01 DIR32 g_EM_Data_cc077c
int* __cdecl getData_cc077c() {
    return &g_EM_Data_cc077c;
}

// FUNCTION: SpinTires.exe 0x59f110 ?getData_cc07ac@exe_m@@YAPAHXZ size=6
// RELOC: 0x01 DIR32 g_EM_Data_cc07ac
int* __cdecl getData_cc07ac() {
    return &g_EM_Data_cc07ac;
}

// FUNCTION: SpinTires.exe 0x59f130 ?getData_cc07dc@exe_m@@YAPAHXZ size=6
// RELOC: 0x01 DIR32 g_EM_Data_cc07dc
int* __cdecl getData_cc07dc() {
    return &g_EM_Data_cc07dc;
}

// FUNCTION: SpinTires.exe 0x59f150 ?getData_cc080c@exe_m@@YAPAHXZ size=6
// RELOC: 0x01 DIR32 g_EM_Data_cc080c
int* __cdecl getData_cc080c() {
    return &g_EM_Data_cc080c;
}

// FUNCTION: SpinTires.exe 0x59f170 ?getData_cc083c@exe_m@@YAPAHXZ size=6
// RELOC: 0x01 DIR32 g_EM_Data_cc083c
int* __cdecl getData_cc083c() {
    return &g_EM_Data_cc083c;
}


// ---------------------------------------------------------------------------
// Second-argument forwarders.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0059bf00 ?secondA@exe_m@@YAHHH@Z size=5
int __cdecl secondA(int a, int b) {
    return b;
}

// FUNCTION: SpinTires.exe 0x0059bf10 ?secondB@exe_m@@YAHHH@Z size=5
int __cdecl secondB(int a, int b) {
    return b;
}

// FUNCTION: SpinTires.exe 0x0059bf20 ?secondC@exe_m@@YAHHH@Z size=5
int __cdecl secondC(int a, int b) {
    return b;
}

// FUNCTION: SpinTires.exe 0x0059c0e0 ?secondD@exe_m@@YAHHH@Z size=5
int __cdecl secondD(int a, int b) {
    return b;
}

// FUNCTION: SpinTires.exe 0x0059ed10 ?secondE@exe_m@@YAHHH@Z size=5
int __cdecl secondE(int a, int b) {
    return b;
}

// FUNCTION: SpinTires.exe 0x0059ed20 ?secondF@exe_m@@YAHHH@Z size=5
int __cdecl secondF(int a, int b) {
    return b;
}

// FUNCTION: SpinTires.exe 0x0059ed50 ?secondG@exe_m@@YAHHH@Z size=5
int __cdecl secondG(int a, int b) {
    return b;
}

// FUNCTION: SpinTires.exe 0x0059eda0 ?secondH@exe_m@@YAHHH@Z size=5
int __cdecl secondH(int a, int b) {
    return b;
}

// FUNCTION: SpinTires.exe 0x0059fb60 ?secondI@exe_m@@YAHHH@Z size=5
int __cdecl secondI(int a, int b) {
    return b;
}

// FUNCTION: SpinTires.exe 0x0059fbb0 ?secondJ@exe_m@@YAHHH@Z size=5
int __cdecl secondJ(int a, int b) {
    return b;
}

// FUNCTION: SpinTires.exe 0x0059fbc0 ?secondK@exe_m@@YAHHH@Z size=5
int __cdecl secondK(int a, int b) {
    return b;
}

// FUNCTION: SpinTires.exe 0x0059fbd0 ?secondL@exe_m@@YAHHH@Z size=5
int __cdecl secondL(int a, int b) {
    return b;
}

// FUNCTION: SpinTires.exe 0x0059fbe0 ?secondM@exe_m@@YAHHH@Z size=5
int __cdecl secondM(int a, int b) {
    return b;
}

// FUNCTION: SpinTires.exe 0x0059fbf0 ?secondN@exe_m@@YAHHH@Z size=5
int __cdecl secondN(int a, int b) {
    return b;
}

// FUNCTION: SpinTires.exe 0x0059edb0 ?secondO@exe_m@@YAHHH@Z size=5
int __cdecl secondO(int a, int b) {
    return b;
}

// FUNCTION: SpinTires.exe 0x0059edc0 ?secondP@exe_m@@YAHHH@Z size=5
int __cdecl secondP(int a, int b) {
    return b;
}

// ---------------------------------------------------------------------------
// `return this` methods (one ignored stack argument).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00595930 ?getA@RetSelf@exe_m@@QAEPAU12@H@Z size=5
RetSelf* RetSelf::getA(int arg) {
    return this;
}

// FUNCTION: SpinTires.exe 0x0059f3b0 ?getB@RetSelf@exe_m@@QAEPAU12@H@Z size=5
RetSelf* RetSelf::getB(int arg) {
    return this;
}

// FUNCTION: SpinTires.exe 0x0059f3c0 ?getC@RetSelf@exe_m@@QAEPAU12@H@Z size=5
RetSelf* RetSelf::getC(int arg) {
    return this;
}

// FUNCTION: SpinTires.exe 0x0059f3d0 ?getD@RetSelf@exe_m@@QAEPAU12@H@Z size=5
RetSelf* RetSelf::getD(int arg) {
    return this;
}

// FUNCTION: SpinTires.exe 0x0059f3e0 ?getE@RetSelf@exe_m@@QAEPAU12@H@Z size=5
RetSelf* RetSelf::getE(int arg) {
    return this;
}

// FUNCTION: SpinTires.exe 0x0059f4e0 ?getF@RetSelf@exe_m@@QAEPAU12@H@Z size=5
RetSelf* RetSelf::getF(int arg) {
    return this;
}

// FUNCTION: SpinTires.exe 0x0059f640 ?getG@RetSelf@exe_m@@QAEPAU12@H@Z size=5
RetSelf* RetSelf::getG(int arg) {
    return this;
}

// FUNCTION: SpinTires.exe 0x0059f650 ?getH@RetSelf@exe_m@@QAEPAU12@H@Z size=5
RetSelf* RetSelf::getH(int arg) {
    return this;
}

// FUNCTION: SpinTires.exe 0x0059f660 ?getI@RetSelf@exe_m@@QAEPAU12@H@Z size=5
RetSelf* RetSelf::getI(int arg) {
    return this;
}

// FUNCTION: SpinTires.exe 0x0059f670 ?getJ@RetSelf@exe_m@@QAEPAU12@H@Z size=5
RetSelf* RetSelf::getJ(int arg) {
    return this;
}

// FUNCTION: SpinTires.exe 0x0059f6f0 ?getK@RetSelf@exe_m@@QAEPAU12@H@Z size=5
RetSelf* RetSelf::getK(int arg) {
    return this;
}

// FUNCTION: SpinTires.exe 0x0059f880 ?getL@RetSelf@exe_m@@QAEPAU12@H@Z size=5
RetSelf* RetSelf::getL(int arg) {
    return this;
}

// FUNCTION: SpinTires.exe 0x0059f9d0 ?getM@RetSelf@exe_m@@QAEPAU12@H@Z size=5
RetSelf* RetSelf::getM(int arg) {
    return this;
}

// FUNCTION: SpinTires.exe 0x0059fd90 ?getN@RetSelf@exe_m@@QAEPAU12@H@Z size=5
RetSelf* RetSelf::getN(int arg) {
    return this;
}

// FUNCTION: SpinTires.exe 0x0059ffe0 ?getO@RetSelf@exe_m@@QAEPAU12@H@Z size=5
RetSelf* RetSelf::getO(int arg) {
    return this;
}

// ---------------------------------------------------------------------------
// Null-checked call wrappers.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0059fca0 ?releaseA@exe_m@@YAXPAUOpaqueCall@1@H@Z size=19
// RELOC: 0x0e REL32 ?invoke@OpaqueCall@exe_m@@QAEXH@Z
void __cdecl releaseA(OpaqueCall* p, int arg) {
    if (p != 0) {
        p->invoke(arg);
    }
}

// FUNCTION: SpinTires.exe 0x0059fcc0 ?releaseB@exe_m@@YAXPAUOpaqueCall@1@H@Z size=19
// RELOC: 0x0e REL32 ?invoke@OpaqueCall@exe_m@@QAEXH@Z
void __cdecl releaseB(OpaqueCall* p, int arg) {
    if (p != 0) {
        p->invoke(arg);
    }
}

// FUNCTION: SpinTires.exe 0x0059feb0 ?methodA@RetSelf2@exe_m@@QAEPAU12@H@Z size=19
// RELOC: 0x09 REL32 ?call@OpaqueTarget@exe_m@@QAEXH@Z
RetSelf2* RetSelf2::methodA(int arg) {
    ((OpaqueTarget*)this)->call(arg);
    return this;
}

// FUNCTION: SpinTires.exe 0x0059ff00 ?methodB@RetSelf2@exe_m@@QAEPAU12@H@Z size=19
// RELOC: 0x09 REL32 ?call@OpaqueTarget@exe_m@@QAEXH@Z
RetSelf2* RetSelf2::methodB(int arg) {
    ((OpaqueTarget*)this)->call(arg);
    return this;
}

// ---------------------------------------------------------------------------
// Words at +0x5C / +0x60 / +0x64.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0059fa00 ?get@Field5C@exe_m@@QBEHXZ size=4
int Field5C::get() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x0059fa10 ?set@Field5C@exe_m@@QAEXH@Z size=10
void Field5C::set(int v) {
    m_value = v;
}

// FUNCTION: SpinTires.exe 0x0059fa20 ?get@Field60@exe_m@@QBEHXZ size=4
int Field60::get() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x0059fa60 ?get@Field64@exe_m@@QBEHXZ size=7
int Field64::get() const {
    return m_value & ~1;
}

// ---------------------------------------------------------------------------
// Virtual call with a constant argument.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0059f1b0 ?callVirtualA@exe_m@@YAXPAUVtblBase@1@@Z size=13
void __cdecl callVirtualA(VtblBase* p) {
    p->vf(0);
}

// FUNCTION: SpinTires.exe 0x0059f200 ?callVirtualB@exe_m@@YAXPAUVtblBase@1@@Z size=13
void __cdecl callVirtualB(VtblBase* p) {
    p->vf(0);
}

// FUNCTION: SpinTires.exe 0x0059fb80 ?callVirtualC@exe_m@@YAXPAUVtblBase@1@@Z size=13
void __cdecl callVirtualC(VtblBase* p) {
    p->vf(0);
}

// FUNCTION: SpinTires.exe 0x0059fc80 ?callVirtualD@exe_m@@YAXPAUVtblBase@1@@Z size=13
void __cdecl callVirtualD(VtblBase* p) {
    p->vf(0);
}

// ---------------------------------------------------------------------------
// TLS slot wrappers.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00595140 ?freeA@TlsSlot@exe_m@@QAEXXZ size=10
// RELOC: 0x05 DIR32 __imp__TlsFree@4
void TlsSlot::freeA() {
    TlsFree(m_index);
}

// FUNCTION: SpinTires.exe 0x00595700 ?freeB@TlsSlot@exe_m@@QAEXXZ size=10
// RELOC: 0x05 DIR32 __imp__TlsFree@4
void TlsSlot::freeB() {
    TlsFree(m_index);
}

// FUNCTION: SpinTires.exe 0x0059d480 ?freeC@TlsSlot@exe_m@@QAEXXZ size=10
// RELOC: 0x05 DIR32 __imp__TlsFree@4
void TlsSlot::freeC() {
    TlsFree(m_index);
}

// FUNCTION: SpinTires.exe 0x00595710 ?getA@TlsSlot@exe_m@@QBEPAXXZ size=10
// RELOC: 0x05 DIR32 __imp__TlsGetValue@4
void* TlsSlot::getA() const {
    return TlsGetValue(m_index);
}

// FUNCTION: SpinTires.exe 0x0059d490 ?getB@TlsSlot@exe_m@@QBEPAXXZ size=10
// RELOC: 0x05 DIR32 __imp__TlsGetValue@4
void* TlsSlot::getB() const {
    return TlsGetValue(m_index);
}

// FUNCTION: SpinTires.exe 0x00595130 ?initA@TlsSlot@exe_m@@QAEPAU12@XZ size=15
// RELOC: 0x05 DIR32 __imp__TlsAlloc@0
TlsSlot* TlsSlot::initA() {
    m_index = TlsAlloc();
    return this;
}

// FUNCTION: SpinTires.exe 0x005956f0 ?initB@TlsSlot@exe_m@@QAEPAU12@XZ size=15
// RELOC: 0x05 DIR32 __imp__TlsAlloc@0
TlsSlot* TlsSlot::initB() {
    m_index = TlsAlloc();
    return this;
}

// FUNCTION: SpinTires.exe 0x0059d470 ?initC@TlsSlot@exe_m@@QAEPAU12@XZ size=15
// RELOC: 0x05 DIR32 __imp__TlsAlloc@0
TlsSlot* TlsSlot::initC() {
    m_index = TlsAlloc();
    return this;
}

// ---------------------------------------------------------------------------
// Return-`this` around an opaque no-argument call.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00596fd0 ?method@RetSelf3@exe_m@@QAEPAU12@H@Z size=14
// RELOC: 0x04 REL32 ?call@OpaqueTarget2@exe_m@@QAEXXZ
RetSelf3* RetSelf3::method(int arg) {
    ((OpaqueTarget2*)this)->call();
    return this;
}

// ---------------------------------------------------------------------------
// TLS value setters.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00595150 ?setA@TlsSlot@exe_m@@QAEXPAX@Z size=17
// RELOC: 0x0a DIR32 __imp__TlsSetValue@8
void TlsSlot::setA(void* value) {
    TlsSetValue(m_index, value);
}

// FUNCTION: SpinTires.exe 0x00595720 ?setB@TlsSlot@exe_m@@QAEXPAX@Z size=17
// RELOC: 0x0a DIR32 __imp__TlsSetValue@8
void TlsSlot::setB(void* value) {
    TlsSetValue(m_index, value);
}

// FUNCTION: SpinTires.exe 0x0059d4a0 ?setC@TlsSlot@exe_m@@QAEXPAX@Z size=17
// RELOC: 0x0a DIR32 __imp__TlsSetValue@8
void TlsSlot::setC(void* value) {
    TlsSetValue(m_index, value);
}

// FUNCTION: SpinTires.exe 0x005950f0 ?setGlobalTls@exe_m@@YAXPAX@Z size=19
// RELOC: 0x06 DIR32 g_EM_TlsIndex
// RELOC: 0x0e DIR32 __imp__TlsSetValue@8
void __cdecl setGlobalTls(void* value) {
    TlsSetValue(g_EM_TlsIndex, value);
}

// ---------------------------------------------------------------------------
// Lock-guarded getter.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0059c130 ?get@CritLock@exe_m@@QAEHH@Z size=17
// RELOC: 0x06 DIR32 __imp__EnterCriticalSection@4
int CritLock::get(int arg) {
    EnterCriticalSection(&m_cs);
    return m_value;
}

// ---------------------------------------------------------------------------
// Flag-word release.
// ---------------------------------------------------------------------------

extern "C" int __cdecl sub_005a37e0(int value);

// FUNCTION: SpinTires.exe 0x00595940 ?release@FlagRelease@exe_m@@QAEHXZ size=20
// RELOC: 0x09 REL32 _sub_005a37e0
int FlagRelease::release() {
    int value = m_flags & ~1;
    if (value != 0) {
        return sub_005a37e0(value);
    }
    return 0;
}

// ---------------------------------------------------------------------------
// Two-argument stdcall forwarder.
// ---------------------------------------------------------------------------

extern "C" void __stdcall sub_0059cc70(int first, int second, int third);

// FUNCTION: SpinTires.exe 0x0059cf80 ?forwardTwo@exe_m@@YGXHH@Z size=20
// RELOC: 0x0d REL32 _sub_0059cc70@12
void __stdcall forwardTwo(int a, int b) {
    sub_0059cc70(0, a, b);
}

// ---------------------------------------------------------------------------
// Float wrappers over the CRT x87 helpers.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x005975b0 ?sqrtA@exe_m@@YAMM@Z size=18
// RELOC: 0x05 REL32 _CIsqrt
float __cdecl sqrtA(float x) {
    return sqrt(x);
}

// FUNCTION: SpinTires.exe 0x00599020 ?sqrtB@exe_m@@YAMM@Z size=18
// RELOC: 0x05 REL32 _CIsqrt
float __cdecl sqrtB(float x) {
    return sqrt(x);
}

// FUNCTION: SpinTires.exe 0x00597600 ?sinA@exe_m@@YAMM@Z size=18
// RELOC: 0x05 REL32 _CIsin
float __cdecl sinA(float x) {
    return sin(x);
}

// FUNCTION: SpinTires.exe 0x00597620 ?cosA@exe_m@@YAMM@Z size=18
// RELOC: 0x05 REL32 _CIcos
float __cdecl cosA(float x) {
    return cos(x);
}

// ---------------------------------------------------------------------------
// Null-checked call wrappers with external callees.
// ---------------------------------------------------------------------------

struct OpaqueCallA {
    void invoke(int arg);
};
struct OpaqueCallB {
    void invoke(int arg);
};

// FUNCTION: SpinTires.exe 0x0059fc00 ?guardCallA@exe_m@@YAXPAUOpaqueCallA@1@H@Z size=19
// RELOC: 0x0e REL32 ?invoke@OpaqueCallA@exe_m@@QAEXH@Z
void __cdecl guardCallA(OpaqueCallA* p, int arg) {
    if (p != 0) {
        p->invoke(arg);
    }
}

// FUNCTION: SpinTires.exe 0x0059fc30 ?guardCallB@exe_m@@YAXPAUOpaqueCallB@1@H@Z size=19
// RELOC: 0x0e REL32 ?invoke@OpaqueCallB@exe_m@@QAEXH@Z
void __cdecl guardCallB(OpaqueCallB* p, int arg) {
    if (p != 0) {
        p->invoke(arg);
    }
}

// ---------------------------------------------------------------------------
// TLS dispatch through the pointer at +0x2C.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0059d880 ?tlsCallA@exe_m@@YAXH@Z size=28
// RELOC: 0x01 DIR32 g_EM_TlsIndex
// RELOC: 0x08 DIR32 __imp__TlsGetValue@4
void __cdecl tlsCallA(int arg) {
    TlsDispatch* obj = (TlsDispatch*)TlsGetValue(g_EM_TlsIndex);
    obj->m_dispatch->slot1(arg);
}

// FUNCTION: SpinTires.exe 0x0059d8f0 ?tlsCallB@exe_m@@YAXH@Z size=28
// RELOC: 0x01 DIR32 g_EM_TlsIndex
// RELOC: 0x08 DIR32 __imp__TlsGetValue@4
void __cdecl tlsCallB(int arg) {
    TlsDispatch* obj = (TlsDispatch*)TlsGetValue(g_EM_TlsIndex);
    obj->m_dispatch->slot1(arg);
}

// ---------------------------------------------------------------------------
// Doubling getter.
// ---------------------------------------------------------------------------

extern "C" int __stdcall sub_0059ddd0(int value);

// FUNCTION: SpinTires.exe 0x0059def0 ?get@ScaledValue@exe_m@@QBEHXZ size=24
// RELOC: 0x0a REL32 _sub_0059ddd0@4
// RELOC: 0x13 REL32 _sub_0059ddd0@4
int ScaledValue::get() const {
    int value = m_value;
    if (value == 0) {
        return sub_0059ddd0(8);
    }
    return sub_0059ddd0(value * 2);
}

// ---------------------------------------------------------------------------
// Reciprocal square root.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x005975d0 ?rsqrtA@exe_m@@YAMM@Z size=30
// RELOC: 0x05 REL32 _CIsqrt
float __cdecl rsqrtA(float x) {
    return 1.0f / sqrt(x);
}

// FUNCTION: SpinTires.exe 0x00599040 ?rsqrtB@exe_m@@YAMM@Z size=30
// RELOC: 0x05 REL32 _CIsqrt
float __cdecl rsqrtB(float x) {
    return 1.0f / sqrt(x);
}

// ---------------------------------------------------------------------------
// Reference-counted release.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x005951e0 ?release@RefCounted@exe_m@@QAEXXZ size=29
void RefCounted::release() {
    if (m_flag != 0) {
        --m_count;
        if (m_count == 0) {
            destroy(1);
        }
    }
}

// ---------------------------------------------------------------------------
// Embedded-subobject init / destroy.
// ---------------------------------------------------------------------------

extern "C" int g_EM_Data_bef208;   // 0x00bef208
extern "C" int g_EM_Data_bef214;   // 0x00bef214

// FUNCTION: SpinTires.exe 0x0059ed60 ?init@CtorObj8@exe_m@@QAEPAU12@H@Z size=28
// RELOC: 0x0d DIR32 g_EM_Data_bef208
// RELOC: 0x12 REL32 ?getA@SubInit@exe_m@@QAEPAU12@H@Z
CtorObj8* CtorObj8::init(int arg) {
    m_ptr = &g_EM_Data_bef208;
    m_sub.getA(arg);
    return this;
}

// FUNCTION: SpinTires.exe 0x0059f9e0 ?init@CtorObj64@exe_m@@QAEPAU12@H@Z size=28
// RELOC: 0x0d DIR32 g_EM_Data_bef214
// RELOC: 0x12 REL32 ?getA@SubInit@exe_m@@QAEPAU12@H@Z
CtorObj64* CtorObj64::init(int arg) {
    m_ptr = &g_EM_Data_bef214;
    m_sub.getA(arg);
    return this;
}

// FUNCTION: SpinTires.exe 0x0059f190 ?destroyObj8@exe_m@@YAXPAUCtorObj8@1@H@Z size=28
// RELOC: 0x12 DIR32 g_EM_Data_bef208
// RELOC: 0x17 REL32 ?getA@SubInit@exe_m@@QAEPAU12@H@Z
void __cdecl destroyObj8(CtorObj8* p, int arg) {
    if (p != 0) {
        p->m_ptr = &g_EM_Data_bef208;
        p->m_sub.getA(arg);
    }
}

// FUNCTION: SpinTires.exe 0x0059f310 ?destroyObj64@exe_m@@YAXPAUCtorObj64@1@H@Z size=28
// RELOC: 0x12 DIR32 g_EM_Data_bef214
// RELOC: 0x17 REL32 ?getA@SubInit@exe_m@@QAEPAU12@H@Z
void __cdecl destroyObj64(CtorObj64* p, int arg) {
    if (p != 0) {
        p->m_ptr = &g_EM_Data_bef214;
        p->m_sub.getA(arg);
    }
}

// ---------------------------------------------------------------------------
// Opaque base init plus four cleared words.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00595110 ?ctor@BigObj@exe_m@@QAEPAU12@XZ size=31
// RELOC: 0x09 REL32 ?init@OpaqueInit@exe_m@@QAEXH@Z
BigObj* BigObj::ctor() {
    ((OpaqueInit*)this)->init(0x4000);
    m_28 = 0;
    m_2c = 0;
    m_30 = 0;
    m_34 = 0;
    return this;
}

// ---------------------------------------------------------------------------
// TLS dispatch, richer shapes.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x005957a0 ?tlsStoreA@exe_m@@YAXH@Z size=34
// RELOC: 0x01 DIR32 g_EM_TlsIndex
// RELOC: 0x09 DIR32 __imp__TlsGetValue@4
void __cdecl tlsStoreA(int v) {
    TlsDispatch2* obj = (TlsDispatch2*)TlsGetValue(g_EM_TlsIndex);
    obj->m_dispatch->slot1(v)->m_flag = (u16)v;
}

// FUNCTION: SpinTires.exe 0x00595840 ?tlsCallC@exe_m@@YAXPAUSomeObj@1@@Z size=35
// RELOC: 0x01 DIR32 g_EM_TlsIndex
// RELOC: 0x09 DIR32 __imp__TlsGetValue@4
void __cdecl tlsCallC(SomeObj* p) {
    TlsDispatch2* obj = (TlsDispatch2*)TlsGetValue(g_EM_TlsIndex);
    obj->m_dispatch->slot2(p, p->m_flag);
}

// FUNCTION: SpinTires.exe 0x0059f530 ?tlsCallD@exe_m@@YAXPAUSomeObj@1@@Z size=35
// RELOC: 0x01 DIR32 g_EM_TlsIndex
// RELOC: 0x09 DIR32 __imp__TlsGetValue@4
void __cdecl tlsCallD(SomeObj* p) {
    TlsDispatch2* obj = (TlsDispatch2*)TlsGetValue(g_EM_TlsIndex);
    obj->m_dispatch->slot2(p, p->m_flag);
}

// FUNCTION: SpinTires.exe 0x0059f5a0 ?tlsCallE@exe_m@@YAXPAUSomeObj@1@@Z size=35
// RELOC: 0x01 DIR32 g_EM_TlsIndex
// RELOC: 0x09 DIR32 __imp__TlsGetValue@4
void __cdecl tlsCallE(SomeObj* p) {
    TlsDispatch2* obj = (TlsDispatch2*)TlsGetValue(g_EM_TlsIndex);
    obj->m_dispatch->slot2(p, p->m_flag);
}

// FUNCTION: SpinTires.exe 0x0059fa30 ?tlsCallF@exe_m@@YAXPAUSomeObj@1@@Z size=35
// RELOC: 0x01 DIR32 g_EM_TlsIndex
// RELOC: 0x09 DIR32 __imp__TlsGetValue@4
void __cdecl tlsCallF(SomeObj* p) {
    TlsDispatch2* obj = (TlsDispatch2*)TlsGetValue(g_EM_TlsIndex);
    obj->m_dispatch->slot2(p, p->m_flag);
}

// FUNCTION: SpinTires.exe 0x00596fe0 ?tlsCallG@exe_m@@YAXPAUSomeObj@1@@Z size=36
// RELOC: 0x0a DIR32 g_EM_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
void __cdecl tlsCallG(SomeObj* p) {
    if (p != 0) {
        TlsDispatch2* obj = (TlsDispatch2*)TlsGetValue(g_EM_TlsIndex);
        obj->m_dispatch->slot2(p, 4);
    }
}

// FUNCTION: SpinTires.exe 0x597010 ?tlsCallH@exe_m@@YAXPAUSomeObj@1@@Z size=36
// RELOC: 0x0a DIR32 g_EM_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
void __cdecl tlsCallH(SomeObj* p) {
    if (p != 0) {
        TlsDispatch2* obj = (TlsDispatch2*)TlsGetValue(g_EM_TlsIndex);
        obj->m_dispatch->slot2(p, 0x4);
    }
}

// FUNCTION: SpinTires.exe 0x597040 ?tlsCallI@exe_m@@YAXPAUSomeObj@1@@Z size=36
// RELOC: 0x0a DIR32 g_EM_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
void __cdecl tlsCallI(SomeObj* p) {
    if (p != 0) {
        TlsDispatch2* obj = (TlsDispatch2*)TlsGetValue(g_EM_TlsIndex);
        obj->m_dispatch->slot2(p, 0x4);
    }
}

// FUNCTION: SpinTires.exe 0x59d8a0 ?tlsCallJ@exe_m@@YAXPAUSomeObj@1@@Z size=36
// RELOC: 0x0a DIR32 g_EM_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
void __cdecl tlsCallJ(SomeObj* p) {
    if (p != 0) {
        TlsDispatch2* obj = (TlsDispatch2*)TlsGetValue(g_EM_TlsIndex);
        obj->m_dispatch->slot2(p, 0x4);
    }
}

// FUNCTION: SpinTires.exe 0x59f4f0 ?tlsCallK@exe_m@@YAXPAUSomeObj@1@@Z size=36
// RELOC: 0x0a DIR32 g_EM_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
void __cdecl tlsCallK(SomeObj* p) {
    if (p != 0) {
        TlsDispatch2* obj = (TlsDispatch2*)TlsGetValue(g_EM_TlsIndex);
        obj->m_dispatch->slot2(p, 0x10);
    }
}

// FUNCTION: SpinTires.exe 0x59f610 ?tlsCallL@exe_m@@YAXPAUSomeObj@1@@Z size=36
// RELOC: 0x0a DIR32 g_EM_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
void __cdecl tlsCallL(SomeObj* p) {
    if (p != 0) {
        TlsDispatch2* obj = (TlsDispatch2*)TlsGetValue(g_EM_TlsIndex);
        obj->m_dispatch->slot2(p, 0x18);
    }
}

// FUNCTION: SpinTires.exe 0x59fe20 ?tlsCallM@exe_m@@YAXPAUSomeObj@1@@Z size=36
// RELOC: 0x0a DIR32 g_EM_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
void __cdecl tlsCallM(SomeObj* p) {
    if (p != 0) {
        TlsDispatch2* obj = (TlsDispatch2*)TlsGetValue(g_EM_TlsIndex);
        obj->m_dispatch->slot2(p, 0xc);
    }
}

// FUNCTION: SpinTires.exe 0x59fe50 ?tlsCallN@exe_m@@YAXPAUSomeObj@1@@Z size=36
// RELOC: 0x0a DIR32 g_EM_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
void __cdecl tlsCallN(SomeObj* p) {
    if (p != 0) {
        TlsDispatch2* obj = (TlsDispatch2*)TlsGetValue(g_EM_TlsIndex);
        obj->m_dispatch->slot2(p, 0x10);
    }
}

// FUNCTION: SpinTires.exe 0x59fe80 ?tlsCallO@exe_m@@YAXPAUSomeObj@1@@Z size=36
// RELOC: 0x0a DIR32 g_EM_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
void __cdecl tlsCallO(SomeObj* p) {
    if (p != 0) {
        TlsDispatch2* obj = (TlsDispatch2*)TlsGetValue(g_EM_TlsIndex);
        obj->m_dispatch->slot2(p, 0x24);
    }
}

// FUNCTION: SpinTires.exe 0x59fed0 ?tlsCallP@exe_m@@YAXPAUSomeObj@1@@Z size=36
// RELOC: 0x0a DIR32 g_EM_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
void __cdecl tlsCallP(SomeObj* p) {
    if (p != 0) {
        TlsDispatch2* obj = (TlsDispatch2*)TlsGetValue(g_EM_TlsIndex);
        obj->m_dispatch->slot2(p, 0x8);
    }
}

// FUNCTION: SpinTires.exe 0x0059da30 ?tlsShiftA@exe_m@@YAXPAUSomeObj@1@H@Z size=36
// RELOC: 0x01 DIR32 g_EM_TlsIndex
// RELOC: 0x08 DIR32 __imp__TlsGetValue@4
void __cdecl tlsShiftA(SomeObj* obj, int flags) {
    TlsDispatch2* tls = (TlsDispatch2*)TlsGetValue(g_EM_TlsIndex);
    tls->m_dispatch->slot2(obj, flags << 7);
}

// FUNCTION: SpinTires.exe 0x006fc800 ?tlsShift9@exe_m@@YAXPAUSomeObj@1@H@Z size=36
// RELOC: 0x01 DIR32 g_EM_TlsIndex
// RELOC: 0x08 DIR32 __imp__TlsGetValue@4
void __cdecl tlsShift9(SomeObj* obj, int flags) {
    TlsDispatch2* tls = (TlsDispatch2*)TlsGetValue(g_EM_TlsIndex);
    tls->m_dispatch->slot2(obj, flags << 9);
}

// FUNCTION: SpinTires.exe 0x0059d910 ?tlsCallQ@exe_m@@YAXPAUSomeObj@1@@Z size=39
// RELOC: 0x0a DIR32 g_EM_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
void __cdecl tlsCallQ(SomeObj* p) {
    if (p != 0) {
        TlsDispatch2* obj = (TlsDispatch2*)TlsGetValue(g_EM_TlsIndex);
        obj->m_dispatch->slot2(p, 0x250);
    }
}

// FUNCTION: SpinTires.exe 0x0059dbd0 ?dispatchA@DispatchHolder@exe_m@@QAEXXZ size=41
// RELOC: 0x09 DIR32 g_EM_TlsIndex
// RELOC: 0x13 DIR32 __imp__TlsGetValue@4
void DispatchHolder::dispatchA() {
    int flags = m_flags;
    if (flags != 0) {
        SomeObj* obj = m_obj;
        TlsDispatch2* tls = (TlsDispatch2*)TlsGetValue(g_EM_TlsIndex);
        tls->m_dispatch->slot2(obj, flags << 7);
    }
}

// FUNCTION: SpinTires.exe 0x0059dda0 ?dispatchB@DispatchHolder@exe_m@@QAEXXZ size=41
// RELOC: 0x09 DIR32 g_EM_TlsIndex
// RELOC: 0x13 DIR32 __imp__TlsGetValue@4
void DispatchHolder::dispatchB() {
    int flags = m_flags;
    if (flags != 0) {
        SomeObj* obj = m_obj;
        TlsDispatch2* tls = (TlsDispatch2*)TlsGetValue(g_EM_TlsIndex);
        tls->m_dispatch->slot2(obj, flags << 7);
    }
}

// FUNCTION: SpinTires.exe 0x005958b0 ?unlock@LockGuard@exe_m@@QAEXXZ size=39
// RELOC: 0x0e DIR32 g_EM_TlsIndex2
// RELOC: 0x17 DIR32 __imp__TlsSetValue@8
// RELOC: 0x21 DIR32 __imp__LeaveCriticalSection@4
void LockGuard::unlock() {
    if (--m_count <= 0) {
        TlsSetValue(g_EM_TlsIndex2, 0);
        LeaveCriticalSection(&m_cs);
    }
}

// ---------------------------------------------------------------------------
// Aligned local construction returning the stamped pointer.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0059f1c0 ?getAlignedA@exe_m@@YAPAXXZ size=36
// RELOC: 0x14 DIR32 g_EM_Data_bef208
// RELOC: 0x19 REL32 ?getA@SubInit@exe_m@@QAEPAU12@H@Z
void* __cdecl getAlignedA() {
    __declspec(align(16)) CtorObj8 local;
    Z4 z = { 0 };
    local.m_ptr = &g_EM_Data_bef208;
    local.m_sub.getA(z);
    return local.m_ptr;
}

// FUNCTION: SpinTires.exe 0x0059f330 ?getAlignedB@exe_m@@YAPAXXZ size=36
// RELOC: 0x14 DIR32 g_EM_Data_bef214
// RELOC: 0x19 REL32 ?getA@SubInit@exe_m@@QAEPAU12@H@Z
void* __cdecl getAlignedB() {
    __declspec(align(16)) CtorObj64 local;
    Z4 z = { 0 };
    local.m_ptr = &g_EM_Data_bef214;
    local.m_sub.getA(z);
    return local.m_ptr;
}

// ---------------------------------------------------------------------------
// Global holder release.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0059bf30 ?releaseHolders@exe_m@@YAXXZ size=57
// RELOC: 0x02 DIR32 g_EM_HolderA
// RELOC: 0x14 DIR32 g_EM_HolderA
// RELOC: 0x1e DIR32 g_EM_HolderB
// RELOC: 0x30 DIR32 g_EM_HolderB
void __cdecl releaseHolders() {
    if (g_EM_HolderA != 0) {
        ((VtblBase*)g_EM_HolderA)->vf(0);
        g_EM_HolderA = 0;
    }
    if (g_EM_HolderB != 0) {
        ((VtblBase*)g_EM_HolderB)->vf(0);
        g_EM_HolderB = 0;
    }
}

// ---------------------------------------------------------------------------
// 12-byte vector push.
// ---------------------------------------------------------------------------

extern "C" void __cdecl sub_00597460(const Elem12* value, Vec12* self, int size);

// FUNCTION: SpinTires.exe 0x0059d9d0 ?push@Vec12@exe_m@@QAEPAUElem12@2@ABU32@@Z size=51
// RELOC: 0x19 REL32 _sub_00597460
Elem12* Vec12::push(const Elem12& value) {
    if (m_size == (m_capacityAndFlags & 0x3fffffff)) {
        sub_00597460(&value, this, 0xc);
    }
    Elem12* result = &m_data[m_size];
    ++m_size;
    return result;
}

// ---------------------------------------------------------------------------
// Array destroy.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00595da0 ?destroy@DynArrX@exe_m@@QAEXPAUAllocator@2@@Z size=54
void DynArrX::destroy(Allocator* alloc) {
    int capacity = m_capacityAndFlags;
    m_size = 0;
    if ((capacity & 0x80000000) == 0) {
        alloc->free(m_data, capacity & 0x3fffffff);
    }
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00595de0 ?destroy@DynArrY@exe_m@@QAEXXZ size=57
// RELOC: 0x13 DIR32 g_Alloc
// RELOC: 0x24 DIR32 g_Alloc
void DynArrY::destroy() {
    int capacity = m_capacityAndFlags;
    m_size = 0;
    if ((capacity & 0x80000000) == 0) {
        Allocator* alloc = &g_Alloc;
        alloc->free(m_data, capacity & 0x3fffffff);
    }
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}

// ---------------------------------------------------------------------------
// Self-returning methods after an opaque base call.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00597310 ?methodA@SelfDispatch@exe_m@@QAEPAU12@H@Z size=50
// RELOC: 0x04 REL32 ?base@OpaqueBase@exe_m@@QAEXXZ
// RELOC: 0x14 DIR32 g_EM_TlsIndex
// RELOC: 0x1b DIR32 __imp__TlsGetValue@4
SelfDispatch* SelfDispatch::methodA(int flags) {
    ((OpaqueBase*)this)->base();
    if ((flags & 1) != 0 && this != 0) {
        TlsDispatch2* tls = (TlsDispatch2*)TlsGetValue(g_EM_TlsIndex);
        tls->m_dispatch->slot2((SomeObj*)this, 4);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00597350 ?methodB@SelfDispatch@exe_m@@QAEPAU12@H@Z size=50
// RELOC: 0x04 REL32 ?base@OpaqueBase@exe_m@@QAEXXZ
// RELOC: 0x14 DIR32 g_EM_TlsIndex
// RELOC: 0x1b DIR32 __imp__TlsGetValue@4
SelfDispatch* SelfDispatch::methodB(int flags) {
    ((OpaqueBase*)this)->base();
    if ((flags & 1) != 0 && this != 0) {
        TlsDispatch2* tls = (TlsDispatch2*)TlsGetValue(g_EM_TlsIndex);
        tls->m_dispatch->slot2((SomeObj*)this, 4);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x0059f560 ?methodC@SelfDispatch@exe_m@@QAEPAU12@H@Z size=50
// RELOC: 0x0a DIR32 g_EM_Data_bece58
// RELOC: 0x11 DIR32 g_EM_TlsIndex
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
SelfDispatch* SelfDispatch::methodC(int flags) {
    int doIt = flags & 1;
    m_ptr = &g_EM_Data_bece58;
    if (doIt != 0) {
        TlsDispatch2* tls = (TlsDispatch2*)TlsGetValue(g_EM_TlsIndex);
        tls->m_dispatch->slot2((SomeObj*)this, m_flag);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x0059ff20 ?methodD@SelfDispatch@exe_m@@QAEPAU12@H@Z size=53
// RELOC: 0x07 REL32 ?init@OpaqueBase2@exe_m@@QAEXXZ
// RELOC: 0x17 DIR32 g_EM_TlsIndex
// RELOC: 0x1e DIR32 __imp__TlsGetValue@4
SelfDispatch* SelfDispatch::methodD(int flags) {
    ((OpaqueBase2*)((u8*)this + 8))->init();
    if ((flags & 1) != 0 && this != 0) {
        TlsDispatch2* tls = (TlsDispatch2*)TlsGetValue(g_EM_TlsIndex);
        tls->m_dispatch->slot2((SomeObj*)this, 0x10);
    }
    return this;
}

// ---------------------------------------------------------------------------
// Critical-section holder destructor.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00595820 ??1CritObj@exe_m@@QAE@XZ size=21
// RELOC: 0x09 DIR32 __imp__DeleteCriticalSection@4
// RELOC: 0x0f DIR32 g_EM_Data_bece58
CritObj::~CritObj() {
    DeleteCriticalSection(&m_cs);
    m_vtbl = &g_EM_Data_bece58;
}

// ---------------------------------------------------------------------------
// Payload free helpers.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00595090 ?freePayloadA@exe_m@@YAXPAUAllocVtblA@1@PAX@Z size=39
void __cdecl freePayloadA(AllocVtblA* alloc, void* payload) {
    if (payload != 0) {
        FreeHeader* header = (FreeHeader*)payload - 1;
        int size = header->m_4 + 0x10;
        header->m_pool = 0;
        alloc->free2(header, size);
    }
}

// FUNCTION: SpinTires.exe 0x00595010 ?freePayloadB@exe_m@@YAXPAUAllocVtblB@1@PAX@Z size=42
void __cdecl freePayloadB(AllocVtblB* alloc, void* payload) {
    if (payload != 0) {
        int* p = (int*)payload;
        int a = p[-3] + 0x10;
        int b = (int)payload - p[-2];
        p[-4] = 0;
        alloc->free2(b, a);
    }
}

// FUNCTION: SpinTires.exe 0x0059da10 ?tlsShiftB@exe_m@@YAXH@Z size=31
// RELOC: 0x01 DIR32 g_EM_TlsIndex
// RELOC: 0x08 DIR32 __imp__TlsGetValue@4
void __cdecl tlsShiftB(int flags) {
    TlsDispatch2* tls = (TlsDispatch2*)TlsGetValue(g_EM_TlsIndex);
    tls->m_dispatch->slot1(flags << 7);
}

// ---------------------------------------------------------------------------
// Backwards element destruction.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0059dff0 ?destroyAll@ElementContainer@exe_m@@QAEXXZ size=34
// RELOC: 0x16 REL32 ?destroy@Element20@exe_m@@QAEXXZ
void ElementContainer::destroyAll() {
    Element20* p = &m_elements[26];
    for (int i = 25; i >= 0; --i) {
        (--p)->destroy();
    }
}

// ---------------------------------------------------------------------------
// Manager singleton store.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00595750 ?setMemMgr@exe_m@@YAXPAUMemMgr@1@@Z size=36
// RELOC: 0x02 DIR32 g_memMgr
// RELOC: 0x0b REL32 ?release@OpaqueRef@exe_m@@QAEXXZ
// RELOC: 0x14 DIR32 g_memMgr
// RELOC: 0x1f DIR32 g_memMgr
void __cdecl setMemMgr(MemMgr* p) {
    if (g_memMgr != 0) {
        ((OpaqueRef*)g_memMgr)->release();
    }
    g_memMgr = p;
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
extern "C" void __fastcall FUN_005bf2e0(void* self);
extern "C" void __stdcall FUN_005bfc20(void* a, int n);
extern "C" void* __fastcall FUN_00595ad0(void* self);
extern "C" void* __fastcall FUN_005991a0(void* self);
extern "C" void* __fastcall FUN_0059dda0(void* self);
extern "C" void* __fastcall FUN_005a2170(void* self);
extern "C" void* __fastcall FUN_005a3df0(void* self);
extern "C" void* __fastcall FUN_005abdb0(void* self);
namespace w30 { extern "C" unsigned long g_ExeQ_CBA834; }
namespace w30 { struct AdjBaseA_4 { virtual void Method(); };
struct AdjBaseB_4 { virtual void Method(); }; }
namespace w30 { struct AllocR { virtual void m0(); virtual void m1(); virtual void m2(void*, u32);
    virtual void m3(); virtual void Deallocate(void*, u32); }; }
namespace w30 { struct AllocY { virtual void m0(); virtual void m1(); virtual void m2();
    virtual void m3(); virtual void free2(void* p, u32 bytes); }; }
namespace w30 { struct DispatchVtbl2 { virtual void slot0(); virtual void* slot1(int); virtual void slot2(void*, int); };
struct TlsDispatch2 { u8 m_pad[0x2c]; DispatchVtbl2* m_dispatch; }; }
namespace w30 { struct Rec8 { int m_key; int m_pad; }; }
namespace w30 { struct TailObj00595ad0 { void g_00595ad0(); }; }
namespace w30 { struct TailObj0059f890 { void g_0059f890(); }; }
namespace w30 { struct TailObj005a03d0 { void g_005a03d0(); }; }
namespace w30 { struct TlsB2 { u32 m_pad[2]; u32 m_limit; u32 m_cur; u32 m_pad10; u32 m_guard; };
struct Shrink005a27d0 { void Alloc(void* p, u32 bytes); }; }

// FUNCTION: SpinTires.exe 0x005951a0 _FUN_005951a0 size=1
extern "C" void FUN_005951a0(void) {}

// FUNCTION: SpinTires.exe 0x005951b0 _FUN_005951b0 size=1
extern "C" void FUN_005951b0(void) {}

// FUNCTION: SpinTires.exe 0x005951c0 _FUN_005951c0 size=3
extern "C" s32 __cdecl FUN_005951c0(void) { return 0; }

// FUNCTION: SpinTires.exe 0x00595780 @FUN_00595780@4 size=3
extern "C" void* __fastcall FUN_00595780(void* self) { return self; }

// FUNCTION: SpinTires.exe 0x00595c50 ?Grow@GrowV00595c50@w30@@QAEHPAXH@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
namespace w30 { struct GrowV00595c50 {
    void* m_pad[2]; u32 m_cap;
    int Grow(void* alloc, int desired);
}; }
int w30::GrowV00595c50::Grow(void* alloc, int desired) {
    int cap = (int)(m_cap & 0x3fffffffu);
    if (cap < desired) {
        int next = cap * 2;
        if (desired >= next) next = desired;
        return FUN_005973d0(alloc, this, next, 1);
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x00595c90 @FUN_00595c90@4 size=3
extern "C" void* __fastcall FUN_00595c90(void* self) { return *(void**)self; }

// FUNCTION: SpinTires.exe 0x00595cc0 _FUN_00595cc0 size=1
extern "C" void FUN_00595cc0(void) {}

// FUNCTION: SpinTires.exe 0x00595ce0 _FUN_00595ce0 size=1
extern "C" void FUN_00595ce0(void) {}

// FUNCTION: SpinTires.exe 0x00595cf0 ?GrowGlobal@GrowV00595cf0@w30@@QAEHH@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
namespace w30 { struct GrowV00595cf0 {
    void* m_pad[2]; u32 m_cap;
    int GrowGlobal(int desired);
}; }
int w30::GrowV00595cf0::GrowGlobal(int desired) {
    int cap = (int)(m_cap & 0x3fffffffu);
    if (cap < desired) {
        int next = cap * 2;
        if (desired >= next) next = desired;
        return FUN_005973d0((void*)0x00c9d034, this, next, 1);
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x00595e20 ?destroy@DynY_00595e20@w30@@QAEXXZ size=57
// RELOC: 0x13 DIR32 g_Alloc
// RELOC: 0x24 DIR32 g_Alloc
namespace w30 { struct DynY_00595e20 { void* m_data; int m_size; u32 m_capacityAndFlags;
    void destroy(); }; }
void w30::DynY_00595e20::destroy() {
    int capacity = m_capacityAndFlags;
    m_size = 0;
    if ((capacity & 0x80000000) == 0)
        ((AllocY*)&g_Alloc)->free2(m_data, capacity & 0x3fffffff);
    m_data = 0; m_capacityAndFlags = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00595e80 ?destroy@DynY_00595e80@w30@@QAEXXZ size=57
// RELOC: 0x13 DIR32 g_Alloc
// RELOC: 0x24 DIR32 g_Alloc
namespace w30 { struct DynY_00595e80 { void* m_data; int m_size; u32 m_capacityAndFlags;
    void destroy(); }; }
void w30::DynY_00595e80::destroy() {
    int capacity = m_capacityAndFlags;
    m_size = 0;
    if ((capacity & 0x80000000) == 0)
        ((AllocY*)&g_Alloc)->free2(m_data, capacity & 0x3fffffff);
    m_data = 0; m_capacityAndFlags = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00596f20 @FUN_00596f20@4 size=5
// RELOC: 0x1 REL32 @FUN_005a2170@4
extern "C" void* __fastcall FUN_00596f20(void* self) { return FUN_005a2170(self); }

// FUNCTION: SpinTires.exe 0x00596f50 @FUN_00596f50@4 size=5
// RELOC: 0x1 REL32 @FUN_005a2170@4
extern "C" void* __fastcall FUN_00596f50(void* self) { return FUN_005a2170(self); }

// FUNCTION: SpinTires.exe 0x00596f70 @FUN_00596f70@4 size=5
// RELOC: 0x1 REL32 @FUN_005a2170@4
extern "C" void* __fastcall FUN_00596f70(void* self) { return FUN_005a2170(self); }

// FUNCTION: SpinTires.exe 0x00596f80 _FUN_00596f80 size=1
extern "C" void FUN_00596f80(void) {}

// FUNCTION: SpinTires.exe 0x00596f90 _FUN_00596f90 size=1
extern "C" void FUN_00596f90(void) {}

// FUNCTION: SpinTires.exe 0x00597390 ?methodA@SelfDisp_00597390@w30@@QAEPAU12@H@Z size=50
// RELOC: 0x14 DIR32 g_EM_TlsIndex
// RELOC: 0x1b DIR32 __imp__TlsGetValue@4
// RELOC: 0x4 REL32 ?base@Base_005a2170@w30@@QAEXXZ
namespace w30 { struct Base_005a2170 { void base(); };
struct SelfDisp_00597390 { SelfDisp_00597390* methodA(int flags); }; }
w30::SelfDisp_00597390* w30::SelfDisp_00597390::methodA(int flags) {
    ((w30::Base_005a2170*)this)->base();
    if ((flags & 1) != 0 && this != 0) {
        w30::TlsDispatch2* tls = (w30::TlsDispatch2*)TlsGetValue(g_EM_TlsIndex);
        tls->m_dispatch->slot2((void*)this, 4);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00598820 @FUN_00598820@4 size=4
extern "C" float __fastcall FUN_00598820(void* self) { return *(float*)((char*)self + 0xc); }

// FUNCTION: SpinTires.exe 0x00599230 @FUN_00599230@4 size=5
// RELOC: 0x1 REL32 @FUN_005991a0@4
extern "C" void* __fastcall FUN_00599230(void* self) { return FUN_005991a0(self); }

// FUNCTION: SpinTires.exe 0x005996b0 _FUN_005996b0 size=5
// RELOC: 0x1 REL32 _FUN_005995f0
extern "C" void __cdecl FUN_005995f0(void);
extern "C" void __cdecl FUN_005996b0(void) { FUN_005995f0(); }

// FUNCTION: SpinTires.exe 0x00599bb0 @FUN_00599bb0@4 size=3
extern "C" void* __fastcall FUN_00599bb0(void* self) { return self; }

// FUNCTION: SpinTires.exe 0x00599dc0 @FUN_00599dc0@4 size=3
extern "C" void* __fastcall FUN_00599dc0(void* self) { return self; }

// FUNCTION: SpinTires.exe 0x00599e60 @FUN_00599e60@4 size=3
extern "C" void* __fastcall FUN_00599e60(void* self) { return self; }

// FUNCTION: SpinTires.exe 0x0059b890 @FUN_0059b890@4 size=5
// RELOC: 0x1 REL32 @FUN_005a3df0@4
extern "C" void* __fastcall FUN_0059b890(void* self) { return FUN_005a3df0(self); }

// FUNCTION: SpinTires.exe 0x0059c0f0 _FUN_0059c0f0 size=3
extern "C" s32 __cdecl FUN_0059c0f0(void) { return 0; }

// FUNCTION: SpinTires.exe 0x0059c110 _FUN_0059c110@4 size=3
extern "C" void __stdcall FUN_0059c110(void* a) {}

// FUNCTION: SpinTires.exe 0x0059c280 _FUN_0059c280@4 size=3
extern "C" void __stdcall FUN_0059c280(void* a) {}

// FUNCTION: SpinTires.exe 0x0059d460 @FUN_0059d460@4 size=3
extern "C" void* __fastcall FUN_0059d460(void* self) { return *(void**)self; }

// FUNCTION: SpinTires.exe 0x0059d4c0 @FUN_0059d4c0@4 size=3
extern "C" void* __fastcall FUN_0059d4c0(void* self) { return self; }

// FUNCTION: SpinTires.exe 0x0059d500 @FUN_0059d500@4 size=3
extern "C" void* __fastcall FUN_0059d500(void* self) { return self; }

// FUNCTION: SpinTires.exe 0x0059d510 @FUN_0059d510@4 size=3
extern "C" void* __fastcall FUN_0059d510(void* self) { return self; }

// FUNCTION: SpinTires.exe 0x0059d520 @FUN_0059d520@4 size=3
extern "C" void* __fastcall FUN_0059d520(void* self) { return *(void**)self; }

// FUNCTION: SpinTires.exe 0x0059d610 _FUN_0059d610 size=1
extern "C" void FUN_0059d610(void) {}

// FUNCTION: SpinTires.exe 0x0059d690 _FUN_0059d690 size=1
extern "C" void FUN_0059d690(void) {}

// FUNCTION: SpinTires.exe 0x0059d6a0 ?Reserve_0059d6a0@Grow12_0059d6a0@w30@@QAEPAHPAHH@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
namespace w30 { struct Grow12_0059d6a0 {
    u8 m_pad[8]; u32 m_cap;
    s32* Reserve_0059d6a0(s32* dst, int n);
}; }
s32* w30::Grow12_0059d6a0::Reserve_0059d6a0(s32* dst, int n) {
    u32 cap = m_cap & 0x3fffffff;
    if ((int)cap < n) {
        u32 newCap = cap + cap;
        if (n >= (int)newCap) newCap = n;
        return (s32*)FUN_005973d0(dst, this, newCap, 12);
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x0059d6e0 ?Go@TailSlot1_0059d6e0@w30@@QAEXPAXI@Z size=22
namespace w30 { struct TailSlot1_0059d6e0 {
    void* m_vt;
    void Go(void* p, u32 count);
}; }
void w30::TailSlot1_0059d6e0::Go(void* p, u32 count) {
    void (__thiscall* dealloc)(void*, void*, u32) = *(void (__thiscall**)(void*, void*, u32))((char*)m_vt + 0x10);
    dealloc(this, p, count * 12);
}

// FUNCTION: SpinTires.exe 0x0059d700 _FUN_0059d700 size=1
extern "C" void FUN_0059d700(void) {}

// FUNCTION: SpinTires.exe 0x0059d8d0 @FUN_0059d8d0@4 size=3
extern "C" void* __fastcall FUN_0059d8d0(void* self) { return self; }

// FUNCTION: SpinTires.exe 0x0059d8e0 @FUN_0059d8e0@4 size=3
extern "C" void* __fastcall FUN_0059d8e0(void* self) { return self; }

// FUNCTION: SpinTires.exe 0x0059d940 ?methodA@SelfDisp_0059d940@w30@@QAEPAU12@H@Z size=50
// RELOC: 0x14 DIR32 g_EM_TlsIndex
// RELOC: 0x1b DIR32 __imp__TlsGetValue@4
// RELOC: 0x4 REL32 ?base@Base_005aba20@w30@@QAEXXZ
namespace w30 { struct Base_005aba20 { void base(); };
struct SelfDisp_0059d940 { SelfDisp_0059d940* methodA(int flags); }; }
w30::SelfDisp_0059d940* w30::SelfDisp_0059d940::methodA(int flags) {
    ((w30::Base_005aba20*)this)->base();
    if ((flags & 1) != 0 && this != 0) {
        w30::TlsDispatch2* tls = (w30::TlsDispatch2*)TlsGetValue(g_EM_TlsIndex);
        tls->m_dispatch->slot2((void*)this, 4);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x0059d980 @FUN_0059d980@4 size=3
extern "C" void* __fastcall FUN_0059d980(void* self) { return self; }

// FUNCTION: SpinTires.exe 0x0059dc00 ?Release@BufRelA_0059dc00@w30@@QAEXPAUAlloc_0059dc00@2@@Z size=61
namespace w30 { struct Alloc_0059dc00 {
    virtual void m0(); virtual void m1(); virtual void m2();
    virtual void m3(); virtual void Free(void* p, u32 bytes);
};
struct BufRelA_0059dc00 { void* m_ptr; int m_count; u32 m_size;
    void Release(Alloc_0059dc00* a); }; }
void w30::BufRelA_0059dc00::Release(Alloc_0059dc00* a) {
    m_count = 0;
    if (!(m_size & 0x80000000u)) a->Free(m_ptr, (m_size & 0x3fffffffu) * 12);
    m_ptr = 0; m_size = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x0059deb0 @FUN_0059deb0@4 size=64
// RELOC: 0x15 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x2b DIR32 _g_S_Allocator_c9d034
extern "C" void __fastcall FUN_0059deb0(w30::WCont* self) {
    self->m_count = 0;
    if (!(self->m_flags & 0x80000000)) {
        reinterpret_cast<w30::WAlloc2*>(&w30::g_S_Allocator_c9d034)->m4(self->m_data, (self->m_flags & 0x3fffffff) * 12);
    }
    self->m_data = 0; self->m_flags = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0059dfd0 @FUN_0059dfd0@4 size=12
// RELOC: 0x4 REL32 @FUN_0059d570@4
extern "C" void* __fastcall FUN_0059d570(void* self);
extern "C" void* __fastcall FUN_0059dfd0(void* self) { FUN_0059d570(self); return self; }

// FUNCTION: SpinTires.exe 0x0059dfe0 @FUN_0059dfe0@4 size=5
// RELOC: 0x1 REL32 @FUN_0059dda0@4
extern "C" void* __fastcall FUN_0059dfe0(void* self) { return FUN_0059dda0(self); }

// FUNCTION: SpinTires.exe 0x0059e0c0 @FUN_0059e0c0@4 size=64
// RELOC: 0x15 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x2b DIR32 _g_S_Allocator_c9d034
extern "C" void __fastcall FUN_0059e0c0(w30::WCont* self) {
    self->m_count = 0;
    if (!(self->m_flags & 0x80000000)) {
        reinterpret_cast<w30::WAlloc2*>(&w30::g_S_Allocator_c9d034)->m4(self->m_data, (self->m_flags & 0x3fffffff) * 12);
    }
    self->m_data = 0; self->m_flags = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0059ecf0 @FUN_0059ecf0@4 size=3
extern "C" void* __fastcall FUN_0059ecf0(void* self) { return self; }

// FUNCTION: SpinTires.exe 0x0059ede0 _FUN_0059ede0 size=1
extern "C" void FUN_0059ede0(void) {}

// FUNCTION: SpinTires.exe 0x0059ee00 _FUN_0059ee00 size=1
extern "C" void FUN_0059ee00(void) {}

// FUNCTION: SpinTires.exe 0x0059ee20 _FUN_0059ee20 size=1
extern "C" void FUN_0059ee20(void) {}

// FUNCTION: SpinTires.exe 0x0059ee40 _FUN_0059ee40 size=1
extern "C" void FUN_0059ee40(void) {}

// FUNCTION: SpinTires.exe 0x0059ee60 _FUN_0059ee60 size=1
extern "C" void FUN_0059ee60(void) {}

// FUNCTION: SpinTires.exe 0x0059ee80 _FUN_0059ee80 size=1
extern "C" void FUN_0059ee80(void) {}

// FUNCTION: SpinTires.exe 0x0059eea0 _FUN_0059eea0 size=1
extern "C" void FUN_0059eea0(void) {}

// FUNCTION: SpinTires.exe 0x0059eec0 _FUN_0059eec0 size=1
extern "C" void FUN_0059eec0(void) {}

// FUNCTION: SpinTires.exe 0x0059eee0 _FUN_0059eee0 size=1
extern "C" void FUN_0059eee0(void) {}

// FUNCTION: SpinTires.exe 0x0059ef00 _FUN_0059ef00 size=1
extern "C" void FUN_0059ef00(void) {}

// FUNCTION: SpinTires.exe 0x0059ef20 _FUN_0059ef20 size=1
extern "C" void FUN_0059ef20(void) {}

// FUNCTION: SpinTires.exe 0x0059ef40 _FUN_0059ef40 size=1
extern "C" void FUN_0059ef40(void) {}

// FUNCTION: SpinTires.exe 0x0059ef60 _FUN_0059ef60 size=1
extern "C" void FUN_0059ef60(void) {}

// FUNCTION: SpinTires.exe 0x0059ef80 _FUN_0059ef80 size=1
extern "C" void FUN_0059ef80(void) {}

// FUNCTION: SpinTires.exe 0x0059efa0 _FUN_0059efa0 size=1
extern "C" void FUN_0059efa0(void) {}

// FUNCTION: SpinTires.exe 0x0059efc0 _FUN_0059efc0 size=1
extern "C" void FUN_0059efc0(void) {}

// FUNCTION: SpinTires.exe 0x0059efe0 _FUN_0059efe0 size=1
extern "C" void FUN_0059efe0(void) {}

// FUNCTION: SpinTires.exe 0x0059f000 _FUN_0059f000 size=1
extern "C" void FUN_0059f000(void) {}

// FUNCTION: SpinTires.exe 0x0059f020 _FUN_0059f020 size=1
extern "C" void FUN_0059f020(void) {}

// FUNCTION: SpinTires.exe 0x0059f040 _FUN_0059f040 size=1
extern "C" void FUN_0059f040(void) {}

// FUNCTION: SpinTires.exe 0x0059f060 _FUN_0059f060 size=1
extern "C" void FUN_0059f060(void) {}

// FUNCTION: SpinTires.exe 0x0059f080 _FUN_0059f080 size=1
extern "C" void FUN_0059f080(void) {}

// FUNCTION: SpinTires.exe 0x0059f0a0 _FUN_0059f0a0 size=1
extern "C" void FUN_0059f0a0(void) {}

// FUNCTION: SpinTires.exe 0x0059f0c0 _FUN_0059f0c0 size=1
extern "C" void FUN_0059f0c0(void) {}

// FUNCTION: SpinTires.exe 0x0059f0e0 _FUN_0059f0e0 size=1
extern "C" void FUN_0059f0e0(void) {}

// FUNCTION: SpinTires.exe 0x0059f100 _FUN_0059f100 size=1
extern "C" void FUN_0059f100(void) {}

// FUNCTION: SpinTires.exe 0x0059f120 _FUN_0059f120 size=1
extern "C" void FUN_0059f120(void) {}

// FUNCTION: SpinTires.exe 0x0059f140 _FUN_0059f140 size=1
extern "C" void FUN_0059f140(void) {}

// FUNCTION: SpinTires.exe 0x0059f160 _FUN_0059f160 size=1
extern "C" void FUN_0059f160(void) {}

// FUNCTION: SpinTires.exe 0x0059f220 _FUN_0059f220 size=1
extern "C" void FUN_0059f220(void) {}

// FUNCTION: SpinTires.exe 0x0059f240 _FUN_0059f240 size=1
extern "C" void FUN_0059f240(void) {}

// FUNCTION: SpinTires.exe 0x0059f270 _FUN_0059f270 size=1
extern "C" void FUN_0059f270(void) {}

// FUNCTION: SpinTires.exe 0x0059f290 _FUN_0059f290 size=1
extern "C" void FUN_0059f290(void) {}

// FUNCTION: SpinTires.exe 0x0059f2b0 _FUN_0059f2b0 size=1
extern "C" void FUN_0059f2b0(void) {}

// FUNCTION: SpinTires.exe 0x0059f2d0 _FUN_0059f2d0 size=1
extern "C" void FUN_0059f2d0(void) {}

// FUNCTION: SpinTires.exe 0x0059f2e0 _FUN_0059f2e0 size=1
extern "C" void FUN_0059f2e0(void) {}

// FUNCTION: SpinTires.exe 0x0059f2f0 _FUN_0059f2f0 size=1
extern "C" void FUN_0059f2f0(void) {}

// FUNCTION: SpinTires.exe 0x0059f300 _FUN_0059f300 size=1
extern "C" void FUN_0059f300(void) {}

// FUNCTION: SpinTires.exe 0x0059f3a0 ?call_0059f3a0@w30@@YAXPAUTailObj0059f890@1@@Z size=9
// RELOC: 0x5 REL32 ?g_0059f890@TailObj0059f890@w30@@QAEXXZ
namespace w30 { void call_0059f3a0(TailObj0059f890* p); }
void w30::call_0059f3a0(TailObj0059f890* p) { p->g_0059f890(); }

// FUNCTION: SpinTires.exe 0x0059f3f0 _FUN_0059f3f0 size=1
extern "C" void FUN_0059f3f0(void) {}

// FUNCTION: SpinTires.exe 0x0059f400 _FUN_0059f400 size=1
extern "C" void FUN_0059f400(void) {}

// FUNCTION: SpinTires.exe 0x0059f410 _FUN_0059f410 size=1
extern "C" void FUN_0059f410(void) {}

// FUNCTION: SpinTires.exe 0x0059f420 _FUN_0059f420 size=1
extern "C" void FUN_0059f420(void) {}

// FUNCTION: SpinTires.exe 0x0059f440 ?Dispatch@Disp0059f440@w30@@QAEXHH@Z size=19
namespace w30 { struct Disp0059f440;
struct DispInner0059f440 {
    void* m_pad[4];
    void (__thiscall* m_fn)(Disp0059f440*, int, int);
};
struct Disp0059f440 {
    DispInner0059f440* m_p;
    void* m_pad[2];
    void Dispatch(int a, int b);
}; }
void w30::Disp0059f440::Dispatch(int a, int b) {
    void (__thiscall* fn)(Disp0059f440*, int, int) = m_p->m_fn;
    fn(this, a, b * 4);
}

// FUNCTION: SpinTires.exe 0x0059f470 ?Dispatch@Disp0059f470@w30@@QAEXHH@Z size=19
namespace w30 { struct Disp0059f470;
struct DispInner0059f470 {
    void* m_pad[4];
    void (__thiscall* m_fn)(Disp0059f470*, int, int);
};
struct Disp0059f470 {
    DispInner0059f470* m_p;
    void* m_pad[2];
    void Dispatch(int a, int b);
}; }
void w30::Disp0059f470::Dispatch(int a, int b) {
    void (__thiscall* fn)(Disp0059f470*, int, int) = m_p->m_fn;
    fn(this, a, b * 4);
}

// FUNCTION: SpinTires.exe 0x0059f4a0 ?Go@TailSlot1_0059f4a0@w30@@QAEXPAXI@Z size=18
namespace w30 { struct TailSlot1_0059f4a0 {
    void* m_vt;
    void Go(void* p, u32 count);
}; }
void w30::TailSlot1_0059f4a0::Go(void* p, u32 count) {
    void (__thiscall* dealloc)(void*, void*, u32) = *(void (__thiscall**)(void*, void*, u32))((char*)m_vt + 0x10);
    dealloc(this, p, count * 16);
}

// FUNCTION: SpinTires.exe 0x0059f4c0 _FUN_0059f4c0 size=1
extern "C" void FUN_0059f4c0(void) {}

// FUNCTION: SpinTires.exe 0x0059f4d0 _FUN_0059f4d0 size=1
extern "C" void FUN_0059f4d0(void) {}

// FUNCTION: SpinTires.exe 0x0059f520 @FUN_0059f520@4 size=3
extern "C" void* __fastcall FUN_0059f520(void* self) { return self; }

// FUNCTION: SpinTires.exe 0x0059f700 ?Release@RelV_0059f700@w30@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_exe_r_alloc
// RELOC: 0x27 DIR32 _g_exe_r_alloc
namespace w30 { struct RelV_0059f700 { void* m_first; int m_count; u32 m_cap; void Release(); }; }
void w30::RelV_0059f700::Release() {
    m_count = 0;
    u32 cap = m_cap;
    if ((cap & 0x80000000u) == 0)
        ((w30::AllocR*)&g_exe_r_alloc)->Deallocate(m_first, (cap & 0x3fffffffu) * 16);
    m_first = 0; m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x0059f740 ?ReleaseWithAlloc@BV0059f740@w30@@QAEXPAX@Z size=58
namespace w30 { struct BV0059f740 {
    void* m_data; u32 m_size; u32 m_cap;
    void ReleaseWithAlloc(void* alloc);
}; }
void w30::BV0059f740::ReleaseWithAlloc(void* alloc) {
    u32 cap = m_cap; m_size = 0;
    if ((cap & 0x80000000u) == 0) {
        DeallocVtbl28* vt = *(DeallocVtbl28**)alloc;
        vt->m_dealloc(alloc, m_data, (cap & 0x3fffffffu) * 4);
    }
    m_data = 0; m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x0059f780 ?ReleaseWithAlloc@BV0059f780@w30@@QAEXPAX@Z size=58
namespace w30 { struct BV0059f780 {
    void* m_data; u32 m_size; u32 m_cap;
    void ReleaseWithAlloc(void* alloc);
}; }
void w30::BV0059f780::ReleaseWithAlloc(void* alloc) {
    u32 cap = m_cap; m_size = 0;
    if ((cap & 0x80000000u) == 0) {
        DeallocVtbl28* vt = *(DeallocVtbl28**)alloc;
        vt->m_dealloc(alloc, m_data, (cap & 0x3fffffffu) * 4);
    }
    m_data = 0; m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x0059f7c0 ?Release@RelV_0059f7c0@w30@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_exe_r_alloc
// RELOC: 0x27 DIR32 _g_exe_r_alloc
namespace w30 { struct RelV_0059f7c0 { void* m_first; int m_count; u32 m_cap; void Release(); }; }
void w30::RelV_0059f7c0::Release() {
    m_count = 0;
    u32 cap = m_cap;
    if ((cap & 0x80000000u) == 0)
        ((w30::AllocR*)&g_exe_r_alloc)->Deallocate(m_first, (cap & 0x3fffffffu) * 16);
    m_first = 0; m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x0059f800 @FUN_0059f800@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_0059f800(w30::GlobVec28* self) { w30::ReleaseGlob4(self); }

// FUNCTION: SpinTires.exe 0x0059f840 @FUN_0059f840@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_0059f840(w30::GlobVec28* self) { w30::ReleaseGlob4(self); }

// FUNCTION: SpinTires.exe 0x0059f910 @FUN_0059f910@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_0059f910(w30::GlobVec28* self) { w30::ReleaseGlob4(self); }

// FUNCTION: SpinTires.exe 0x0059f950 @FUN_0059f950@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_0059f950(w30::GlobVec28* self) { w30::ReleaseGlob4(self); }

// FUNCTION: SpinTires.exe 0x0059f990 @FUN_0059f990@4 size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
extern "C" void __fastcall FUN_0059f990(w30::GlobVec28* self) { w30::ReleaseGlob4(self); }

// FUNCTION: SpinTires.exe 0x0059fa70 ?Construct@Ftor0059fa70@w30@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_005abdb0@4
// RELOC: 0x10 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
namespace w30 { struct Ftor0059fa70 { void* Construct(bool freeBlock); }; }
void* w30::Ftor0059fa70::Construct(bool freeBlock) {
    FUN_005abdb0(this);
    if (freeBlock & 1) w30::FreeTlsFlag28(this);
    return this;
}

// FUNCTION: SpinTires.exe 0x0059fcf0 ?call_0059fcf0@w30@@YAXPAUTailObj00595ad0@1@@Z size=9
// RELOC: 0x5 REL32 ?g_00595ad0@TailObj00595ad0@w30@@QAEXXZ
namespace w30 { void call_0059fcf0(TailObj00595ad0* p); }
void w30::call_0059fcf0(TailObj00595ad0* p) { p->g_00595ad0(); }

// FUNCTION: SpinTires.exe 0x0059fd00 ?call_0059fd00@w30@@YAXPAUTailObj00595ad0@1@@Z size=9
// RELOC: 0x5 REL32 ?g_00595ad0@TailObj00595ad0@w30@@QAEXXZ
namespace w30 { void call_0059fd00(TailObj00595ad0* p); }
void w30::call_0059fd00(TailObj00595ad0* p) { p->g_00595ad0(); }

// FUNCTION: SpinTires.exe 0x0059fd30 ?call_0059fd30@w30@@YAXPAUTailObj005a03d0@1@@Z size=9
// RELOC: 0x5 REL32 ?g_005a03d0@TailObj005a03d0@w30@@QAEXXZ
namespace w30 { void call_0059fd30(TailObj005a03d0* p); }
void w30::call_0059fd30(TailObj005a03d0* p) { p->g_005a03d0(); }

// FUNCTION: SpinTires.exe 0x0059fd40 ?Go@TailAdj_0059fd40@w30@@QAEXXZ size=8
namespace w30 { struct AdjCallee_0059fd40 { void Method(); };
struct TailAdj_0059fd40 { u8 m_pad[8]; void Go(); }; }
void w30::TailAdj_0059fd40::Go() { ((w30::AdjCallee_0059fd40*)((u8*)this + 8))->Method(); }

// FUNCTION: SpinTires.exe 0x0059fd50 @FUN_0059fd50@4 size=5
// RELOC: 0x1 REL32 @FUN_00595ad0@4
extern "C" void* __fastcall FUN_0059fd50(void* self) { return FUN_00595ad0(self); }

// FUNCTION: SpinTires.exe 0x0059fd60 @FUN_0059fd60@4 size=5
// RELOC: 0x1 REL32 @FUN_00595ad0@4
extern "C" void* __fastcall FUN_0059fd60(void* self) { return FUN_00595ad0(self); }

// FUNCTION: SpinTires.exe 0x0059fd70 @FUN_0059fd70@4 size=3
extern "C" void* __fastcall FUN_0059fd70(void* self) { return self; }

// FUNCTION: SpinTires.exe 0x0059fd80 @FUN_0059fd80@4 size=3
extern "C" void* __fastcall FUN_0059fd80(void* self) { return self; }

// FUNCTION: SpinTires.exe 0x0059fda0 _FUN_0059fda0 size=1
extern "C" void FUN_0059fda0(void) {}

// FUNCTION: SpinTires.exe 0x0059fdb0 _FUN_0059fdb0 size=1
extern "C" void FUN_0059fdb0(void) {}

// FUNCTION: SpinTires.exe 0x0059fdd0 ?Go@TailSlot1_0059fdd0@w30@@QAEXPAXI@Z size=18
namespace w30 { struct TailSlot1_0059fdd0 {
    void* m_vt;
    void Go(void* p, u32 count);
}; }
void w30::TailSlot1_0059fdd0::Go(void* p, u32 count) {
    void (__thiscall* dealloc)(void*, void*, u32) = *(void (__thiscall**)(void*, void*, u32))((char*)m_vt + 0x10);
    dealloc(this, p, count * 16);
}

// FUNCTION: SpinTires.exe 0x0059fe00 ?Go@TailSlot_0059fe00@w30@@QAEXPAXI@Z size=21
namespace w30 { struct TailSlotVt_0059fe00 {
    void* m_pad[4];
    void (__thiscall* m_dealloc)(void*, void*, u32);
};
struct TailSlot_0059fe00 {
    TailSlotVt_0059fe00* m_vt;
    void Go(void* p, u32 count);
}; }
void w30::TailSlot_0059fe00::Go(void* p, u32 count) {
    void (__thiscall* dealloc)(void*, void*, u32) = m_vt->m_dealloc;
    dealloc(this, p, count * 8);
}

// === WAVE 30 TWIN HARVEST END ===
// === WAVE 30 SKIPPED CANDIDATES ===
// Wave 30 skipped twin candidates (wall class, first differing instruction vs template).
// 0x0059d750 (50B, template 0x006469d0) -- inline/call-set (macro/template twin: normalized instruction stream identical; REL32 displacement to sibling callee differs); first diff: no differing instruction after REL32 masking
// 0x0059db90 (49B, template 0x005e65c0) -- inline/call-set (macro/template twin: normalized instruction stream identical; REL32 displacement to sibling callee differs); first diff: 0x0e: jne 0x59dbb0
// 0x0059ed80 (19B, template 0x0064b340) -- inline/call-set (macro/template twin: normalized instruction stream identical; REL32 displacement to sibling callee differs); first diff: 0x06: calll 0x595ad0
// 0x0059f360 (63B, template 0x0080a060) -- inline/call-set (macro/template twin: normalized instruction stream identical; REL32 displacement to sibling callee differs); first diff: 0x11: js 0x59f390
// 0x0059f5d0 (58B, template 0x0064b4b0) -- inline/call-set (macro/template twin: normalized instruction stream identical; REL32 displacement to sibling callee differs); first diff: 0x06: calll 0x595ad0
// 0x0059f690 (57B, template 0x005c6570) -- inline/call-set (macro/template twin: normalized instruction stream identical; REL32 displacement to sibling callee differs); first diff: 0x0f: js 0x59f6b8

// Fixed-count 8-byte record copy (38 B).
// FUNCTION: SpinTires.exe 0x005db010 _FUN_005db010 size=38
extern "C" void __cdecl FUN_005db010(W38_Q2* dst, const W38_Q2* src) { W38_COPY_Q2(8); }

// Descending clear loop over Stride-sized records (36 B / 44 B).
namespace w38m {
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
// FUNCTION: SpinTires.exe 0x005a0020 ??$ClearStride@$07@w38m@@YAXPAXH@Z size=36
// RELOC: 0x15 REL32 @FUN_00595ad0@4
template void __cdecl w38m::ClearStride<8>(void*, int);
// FUNCTION: SpinTires.exe 0x005a0090 ?Clear@?$ClearStrideMember@$07@w38m@@QAEXXZ size=44
// RELOC: 0x15 REL32 @FUN_00595ad0@4
template struct w38m::ClearStrideMember<8>;

