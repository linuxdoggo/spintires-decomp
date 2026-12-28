#include "exe/exe_af.h"
#include "exe/exe_o.h"
#include "exe/exe_y.h"
#include "exe/wave38_shrink.h"
#include "exe/wave38_destroy.h"

#include <math.h>

extern "C" unsigned long g_exe_00cba834;  // SpinTires.exe 0x00cba834 (TLS index)

namespace exe_af {


// FUNCTION: SpinTires.exe 0x007e0080 ?Clear@Field8A@exe_af@@QAEXXZ size=8
void Field8A::Clear() {
    m_value = 0;
}

// FUNCTION: SpinTires.exe 0x007e1120 ?Clear@Field4A@exe_af@@QAEXXZ size=8
void Field4A::Clear() {
    m_value = 0;
}

// FUNCTION: SpinTires.exe 0x007e17b0 ?Clear@Field4B@exe_af@@QAEXXZ size=8
void Field4B::Clear() {
    m_value = 0;
}

// FUNCTION: SpinTires.exe 0x007e2450 ?Clear@Field4C@exe_af@@QAEXXZ size=8
void Field4C::Clear() {
    m_value = 0;
}

// FUNCTION: SpinTires.exe 0x007e5eb0 ?Clear@Field4D@exe_af@@QAEXXZ size=8
void Field4D::Clear() {
    m_value = 0;
}

// FUNCTION: SpinTires.exe 0x007ec120 ?Clear@Field4E@exe_af@@QAEXXZ size=8
void Field4E::Clear() {
    m_value = 0;
}

// FUNCTION: SpinTires.exe 0x007ee220 ?Clear@Field4F@exe_af@@QAEXXZ size=8
void Field4F::Clear() {
    m_value = 0;
}

// FUNCTION: SpinTires.exe 0x007ef6c0 ?Clear@Field4G@exe_af@@QAEXXZ size=8
void Field4G::Clear() {
    m_value = 0;
}

// FUNCTION: SpinTires.exe 0x007f04b0 ?Clear@Field12A@exe_af@@QAEXXZ size=8
void Field12A::Clear() {
    m_value = 0;
}

// FUNCTION: SpinTires.exe 0x007f27c0 ?Clear@Field4H@exe_af@@QAEXXZ size=8
void Field4H::Clear() {
    m_value = 0;
}

// FUNCTION: SpinTires.exe 0x007f9670 ?Clear@Field4I@exe_af@@QAEXXZ size=8
void Field4I::Clear() {
    m_value = 0;
}

// FUNCTION: SpinTires.exe 0x007f9680 ?Clear@Field4J@exe_af@@QAEXXZ size=8
void Field4J::Clear() {
    m_value = 0;
}

// FUNCTION: SpinTires.exe 0x007f9690 ?Clear@Field4K@exe_af@@QAEXXZ size=8
void Field4K::Clear() {
    m_value = 0;
}

// FUNCTION: SpinTires.exe 0x007f9b20 ?Clear@Field4L@exe_af@@QAEXXZ size=8
void Field4L::Clear() {
    m_value = 0;
}

// FUNCTION: SpinTires.exe 0x007f9b30 ?Clear@Field4M@exe_af@@QAEXXZ size=8
void Field4M::Clear() {
    m_value = 0;
}

// FUNCTION: SpinTires.exe 0x007f9b40 ?Clear@Field4N@exe_af@@QAEXXZ size=8
void Field4N::Clear() {
    m_value = 0;
}

// FUNCTION: SpinTires.exe 0x007f9b50 ?Clear@Field4O@exe_af@@QAEXXZ size=8
void Field4O::Clear() {
    m_value = 0;
}

// FUNCTION: SpinTires.exe 0x007f9b60 ?Clear@Field4P@exe_af@@QAEXXZ size=8
void Field4P::Clear() {
    m_value = 0;
}

// FUNCTION: SpinTires.exe 0x007f9b70 ?Clear@Field4Q@exe_af@@QAEXXZ size=8
void Field4Q::Clear() {
    m_value = 0;
}

// FUNCTION: SpinTires.exe 0x007fb850 ?Clear@Field4R@exe_af@@QAEXXZ size=8
void Field4R::Clear() {
    m_value = 0;
}

// FUNCTION: SpinTires.exe 0x007e10d0 ?GetMasked@Flags8A@exe_af@@QBEIXZ size=9
u32 Flags8A::GetMasked() const {
    return m_flags & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x007e1750 ?GetMasked@Flags8B@exe_af@@QBEIXZ size=9
u32 Flags8B::GetMasked() const {
    return m_flags & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x007e17a0 ?GetMasked@Flags8C@exe_af@@QBEIXZ size=9
u32 Flags8C::GetMasked() const {
    return m_flags & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x007e3ab0 ?GetMasked@Flags8D@exe_af@@QBEIXZ size=9
u32 Flags8D::GetMasked() const {
    return m_flags & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x007e5e60 ?GetMasked@Flags8E@exe_af@@QBEIXZ size=9
u32 Flags8E::GetMasked() const {
    return m_flags & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x007ec110 ?GetMasked@Flags8F@exe_af@@QBEIXZ size=9
u32 Flags8F::GetMasked() const {
    return m_flags & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x007edfe0 ?GetMasked@Flags8G@exe_af@@QBEIXZ size=9
u32 Flags8G::GetMasked() const {
    return m_flags & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x007ef5f0 ?GetMasked@Flags8H@exe_af@@QBEIXZ size=9
u32 Flags8H::GetMasked() const {
    return m_flags & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x007f25f0 ?GetMasked@Flags8I@exe_af@@QBEIXZ size=9
u32 Flags8I::GetMasked() const {
    return m_flags & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x007f8f20 ?GetMasked@Flags8J@exe_af@@QBEIXZ size=9
u32 Flags8J::GetMasked() const {
    return m_flags & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x007f8f50 ?GetMasked@Flags8K@exe_af@@QBEIXZ size=9
u32 Flags8K::GetMasked() const {
    return m_flags & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x007f8f80 ?GetMasked@Flags8L@exe_af@@QBEIXZ size=9
u32 Flags8L::GetMasked() const {
    return m_flags & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x007f9250 ?GetMasked@Flags8M@exe_af@@QBEIXZ size=9
u32 Flags8M::GetMasked() const {
    return m_flags & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x007f9280 ?GetMasked@Flags8N@exe_af@@QBEIXZ size=9
u32 Flags8N::GetMasked() const {
    return m_flags & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x007f92b0 ?GetMasked@Flags8O@exe_af@@QBEIXZ size=9
u32 Flags8O::GetMasked() const {
    return m_flags & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x007f92e0 ?GetMasked@Flags8P@exe_af@@QBEIXZ size=9
u32 Flags8P::GetMasked() const {
    return m_flags & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x007f9310 ?GetMasked@Flags8Q@exe_af@@QBEIXZ size=9
u32 Flags8Q::GetMasked() const {
    return m_flags & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x007f9330 ?GetMasked@Flags8R@exe_af@@QBEIXZ size=9
u32 Flags8R::GetMasked() const {
    return m_flags & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x007fb090 ?GetMasked@Flags8S@exe_af@@QBEIXZ size=9
u32 Flags8S::GetMasked() const {
    return m_flags & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x007e10b0 ?GetAt@Elem4PtrA@exe_af@@QAEPAHH@Z size=12
s32* Elem4PtrA::GetAt(int index) {
    return m_data + index;
}

// FUNCTION: SpinTires.exe 0x007e1680 ?GetAt@Elem4PtrB@exe_af@@QAEPAHH@Z size=12
s32* Elem4PtrB::GetAt(int index) {
    return m_data + index;
}

// FUNCTION: SpinTires.exe 0x007e5e40 ?GetAt@Elem4PtrC@exe_af@@QAEPAHH@Z size=12
s32* Elem4PtrC::GetAt(int index) {
    return m_data + index;
}

// FUNCTION: SpinTires.exe 0x007e9d20 ?GetAt@Elem4PtrD@exe_af@@QAEPAHH@Z size=12
s32* Elem4PtrD::GetAt(int index) {
    return m_data + index;
}

// FUNCTION: SpinTires.exe 0x007e9d60 ?GetAt@Elem4PtrE@exe_af@@QAEPAHH@Z size=12
s32* Elem4PtrE::GetAt(int index) {
    return m_data + index;
}

// FUNCTION: SpinTires.exe 0x007edfa0 ?GetAt@Elem4PtrF@exe_af@@QAEPAHH@Z size=12
s32* Elem4PtrF::GetAt(int index) {
    return m_data + index;
}

// FUNCTION: SpinTires.exe 0x007f0250 ?GetAt@Elem4PtrG@exe_af@@QAEPAHH@Z size=12
s32* Elem4PtrG::GetAt(int index) {
    return m_data + index;
}

// FUNCTION: SpinTires.exe 0x007fb020 ?GetAt@Elem4PtrH@exe_af@@QAEPAHH@Z size=12
s32* Elem4PtrH::GetAt(int index) {
    return m_data + index;
}

// FUNCTION: SpinTires.exe 0x007e0090 ?Set61@ByteFields@exe_af@@QAEXE@Z size=10
void ByteFields::Set61(u8 value) {
    m_field61 = value;
}

// FUNCTION: SpinTires.exe 0x007e00a0 ?Set65@ByteFields@exe_af@@QAEXE@Z size=10
void ByteFields::Set65(u8 value) {
    m_field65 = value;
}

// FUNCTION: SpinTires.exe 0x007e00b0 ?Set62@ByteFields@exe_af@@QAEXE@Z size=10
void ByteFields::Set62(u8 value) {
    m_field62 = value;
}

// FUNCTION: SpinTires.exe 0x007e00c0 ?Set63@ByteFields@exe_af@@QAEXE@Z size=10
void ByteFields::Set63(u8 value) {
    m_field63 = value;
}

// FUNCTION: SpinTires.exe 0x007e00d0 ?Set64@ByteFields@exe_af@@QAEXE@Z size=10
void ByteFields::Set64(u8 value) {
    m_field64 = value;
}

// FUNCTION: SpinTires.exe 0x007e1800 ?AddA@exe_af@@YAHHH@Z size=11
int AddA(int a, int b) {
    return a + b;
}

// FUNCTION: SpinTires.exe 0x007e9dd0 ?AddB@exe_af@@YAHHH@Z size=11
int AddB(int a, int b) {
    return a + b;
}

// FUNCTION: SpinTires.exe 0x007ef620 ?AddC@exe_af@@YAHHH@Z size=11
int AddC(int a, int b) {
    return a + b;
}

// FUNCTION: SpinTires.exe 0x007f2620 ?AddD@exe_af@@YAHHH@Z size=11
int AddD(int a, int b) {
    return a + b;
}

// FUNCTION: SpinTires.exe 0x007f72a0 ?AddE@exe_af@@YAHHH@Z size=11
int AddE(int a, int b) {
    return a + b;
}

// FUNCTION: SpinTires.exe 0x007f2b40 ?Set04@FloatVec@exe_af@@QAEXM@Z size=10
void FloatVec::Set04(float value) {
    m_field04 = value;
}

// FUNCTION: SpinTires.exe 0x007f2b60 ?Set08@FloatVec@exe_af@@QAEXM@Z size=10
void FloatVec::Set08(float value) {
    m_field08 = value;
}

// FUNCTION: SpinTires.exe 0x007f2b70 ?Set0C@FloatVec@exe_af@@QAEXM@Z size=10
void FloatVec::Set0C(float value) {
    m_field0C = value;
}

// FUNCTION: SpinTires.exe 0x007f2b80 ?Set1C@FloatVec@exe_af@@QAEXM@Z size=10
void FloatVec::Set1C(float value) {
    m_field1C = value;
}

// FUNCTION: SpinTires.exe 0x007e5560 ?Set@Float8A@exe_af@@QAEXM@Z size=10
void Float8A::Set(float value) {
    m_value = value;
}

// FUNCTION: SpinTires.exe 0x007f2a50 ?Mul@Scaled0CA@exe_af@@QBEMXZ size=15
float Scaled0CA::Mul() const {
    return m_scale * m_component;
}

// FUNCTION: SpinTires.exe 0x007f2a60 ?Mul@Scaled08A@exe_af@@QBEMXZ size=15
float Scaled08A::Mul() const {
    return m_scale * m_component;
}

// FUNCTION: SpinTires.exe 0x007f3630 ?Mul@Scaled10A@exe_af@@QBEMXZ size=15
float Scaled10A::Mul() const {
    return m_scale * m_component;
}

// FUNCTION: SpinTires.exe 0x007f3640 ?Mul@Scaled14A@exe_af@@QBEMXZ size=15
float Scaled14A::Mul() const {
    return m_scale * m_component;
}

// FUNCTION: SpinTires.exe 0x007f3b90 ?Mul@Scaled04A@exe_af@@QBEMXZ size=15
float Scaled04A::Mul() const {
    return m_scale * m_component;
}

// FUNCTION: SpinTires.exe 0x007e3ee0 ?AbsA@exe_af@@YAMM@Z size=15
float AbsA(float x) {
    x = fabsf(x);
    return x;
}

// FUNCTION: SpinTires.exe 0x007e4b50 ?AbsB@exe_af@@YAMM@Z size=15
float AbsB(float x) {
    x = fabsf(x);
    return x;
}

// FUNCTION: SpinTires.exe 0x007ea6a0 ?AbsC@exe_af@@YAMM@Z size=15
float AbsC(float x) {
    x = fabsf(x);
    return x;
}

// FUNCTION: SpinTires.exe 0x007ef990 ?AbsD@exe_af@@YAMM@Z size=15
float AbsD(float x) {
    x = fabsf(x);
    return x;
}

// FUNCTION: SpinTires.exe 0x007f2fe0 ?AbsE@exe_af@@YAMM@Z size=15
float AbsE(float x) {
    x = fabsf(x);
    return x;
}

// FUNCTION: SpinTires.exe 0x007f4d90 ?AbsF@exe_af@@YAMM@Z size=15
float AbsF(float x) {
    x = fabsf(x);
    return x;
}

// FUNCTION: SpinTires.exe 0x007fbe40 ?AbsG@exe_af@@YAMM@Z size=15
float AbsG(float x) {
    x = fabsf(x);
    return x;
}

// FUNCTION: SpinTires.exe 0x007fc300 ?AbsH@exe_af@@YAMM@Z size=15
float AbsH(float x) {
    x = fabsf(x);
    return x;
}

// FUNCTION: SpinTires.exe 0x007fd9d0 ?AbsI@exe_af@@YAMM@Z size=15
float AbsI(float x) {
    x = fabsf(x);
    return x;
}

// FUNCTION: SpinTires.exe 0x007ff630 ?AbsJ@exe_af@@YAMM@Z size=15
float AbsJ(float x) {
    x = fabsf(x);
    return x;
}

// Schedule residue: the target stores the table pointer before
// xor ecx,ecx; cl always hoists the xor ahead of the table store.
// FUNCTION: SpinTires.exe 0x007e1080 ??0PolyObjA@exe_af@@QAE@XZ size=23
// RELOC: 0x4 DIR32 ??_7PolyObjA@exe_af@@6B@
PolyObjA::PolyObjA() {
    m_field04 = 0;
    m_field08 = 0x80000000;
}

// Schedule residue: the target stores the table pointer before
// xor ecx,ecx; cl always hoists the xor ahead of the table store.
// FUNCTION: SpinTires.exe 0x007e1240 ??0PolyObjB@exe_af@@QAE@XZ size=23
// RELOC: 0x4 DIR32 ??_7PolyObjB@exe_af@@6B@
PolyObjB::PolyObjB() {
    m_field04 = 0;
    m_field08 = 0x80000000;
}

// Schedule residue: the target stores the table pointer before
// xor ecx,ecx; cl always hoists the xor ahead of the table store.
// FUNCTION: SpinTires.exe 0x007e13b0 ??0PolyObjC@exe_af@@QAE@XZ size=23
// RELOC: 0x4 DIR32 ??_7PolyObjC@exe_af@@6B@
PolyObjC::PolyObjC() {
    m_field04 = 0;
    m_field08 = -1;
}

// Schedule residue: the target stores the table pointer before
// xor ecx,ecx; cl always hoists the xor ahead of the table store.
// FUNCTION: SpinTires.exe 0x007e1650 ??0PolyObjD@exe_af@@QAE@XZ size=23
// RELOC: 0x4 DIR32 ??_7PolyObjD@exe_af@@6B@
PolyObjD::PolyObjD() {
    m_field04 = 0;
    m_field08 = 0x80000000;
}

// Schedule residue: the target stores the table pointer before
// xor ecx,ecx; cl always hoists the xor ahead of the table store.
// FUNCTION: SpinTires.exe 0x007e16e0 ??0PolyObjE@exe_af@@QAE@XZ size=23
// RELOC: 0x4 DIR32 ??_7PolyObjE@exe_af@@6B@
PolyObjE::PolyObjE() {
    m_field04 = 0;
    m_field08 = 0x80000000;
}

// Schedule residue: the target stores the table pointer before
// xor ecx,ecx; cl always hoists the xor ahead of the table store.
// FUNCTION: SpinTires.exe 0x007e2220 ??0PolyObjF@exe_af@@QAE@XZ size=23
// RELOC: 0x4 DIR32 ??_7PolyObjF@exe_af@@6B@
PolyObjF::PolyObjF() {
    m_field04 = 0;
    m_field08 = 0x80000000;
}

// Schedule residue: the target stores the table pointer before
// xor ecx,ecx; cl always hoists the xor ahead of the table store.
// FUNCTION: SpinTires.exe 0x007e2240 ??0PolyObjG@exe_af@@QAE@XZ size=23
// RELOC: 0x4 DIR32 ??_7PolyObjG@exe_af@@6B@
PolyObjG::PolyObjG() {
    m_field04 = 0;
    m_field08 = 0x80000000;
}

// Schedule residue: the target stores the table pointer before
// xor ecx,ecx; cl always hoists the xor ahead of the table store.
// FUNCTION: SpinTires.exe 0x007e3a00 ??0PolyObjH@exe_af@@QAE@XZ size=23
// RELOC: 0x4 DIR32 ??_7PolyObjH@exe_af@@6B@
PolyObjH::PolyObjH() {
    m_field04 = 0;
    m_field08 = 0x80000000;
}

// Schedule residue: the target stores the table pointer before
// xor ecx,ecx; cl always hoists the xor ahead of the table store.
// FUNCTION: SpinTires.exe 0x007e3b50 ??0PolyObjI@exe_af@@QAE@XZ size=23
// RELOC: 0x4 DIR32 ??_7PolyObjI@exe_af@@6B@
PolyObjI::PolyObjI() {
    m_field04 = 0;
    m_field08 = 0x80000000;
}

// Schedule residue: the target stores the table pointer before
// xor ecx,ecx; cl always hoists the xor ahead of the table store.
// FUNCTION: SpinTires.exe 0x007e49e0 ??0PolyObjJ@exe_af@@QAE@XZ size=23
// RELOC: 0x4 DIR32 ??_7PolyObjJ@exe_af@@6B@
PolyObjJ::PolyObjJ() {
    m_field04 = 0;
    m_field08 = -1;
}

// Schedule residue: the target stores the table pointer before
// xor ecx,ecx; cl always hoists the xor ahead of the table store.
// FUNCTION: SpinTires.exe 0x007e5e10 ??0PolyObjK@exe_af@@QAE@XZ size=23
// RELOC: 0x4 DIR32 ??_7PolyObjK@exe_af@@6B@
PolyObjK::PolyObjK() {
    m_field04 = 0;
    m_field08 = 0x80000000;
}

// Schedule residue: the target stores the table pointer before
// xor ecx,ecx; cl always hoists the xor ahead of the table store.
// FUNCTION: SpinTires.exe 0x007e5f90 ??0PolyObjL@exe_af@@QAE@XZ size=23
// RELOC: 0x4 DIR32 ??_7PolyObjL@exe_af@@6B@
PolyObjL::PolyObjL() {
    m_field04 = 0;
    m_field08 = 0x80000000;
}

// Schedule residue: the target stores the table pointer before
// xor ecx,ecx; cl always hoists the xor ahead of the table store.
// FUNCTION: SpinTires.exe 0x007e9d40 ??0PolyObjM@exe_af@@QAE@XZ size=23
// RELOC: 0x4 DIR32 ??_7PolyObjM@exe_af@@6B@
PolyObjM::PolyObjM() {
    m_field04 = 0;
    m_field08 = 0x80000000;
}

// Schedule residue: the target stores the table pointer before
// xor ecx,ecx; cl always hoists the xor ahead of the table store.
// FUNCTION: SpinTires.exe 0x007e9d70 ??0PolyObjN@exe_af@@QAE@XZ size=23
// RELOC: 0x4 DIR32 ??_7PolyObjN@exe_af@@6B@
PolyObjN::PolyObjN() {
    m_field04 = 0;
    m_field08 = 0x80000000;
}

// Schedule residue: the target stores the table pointer before
// xor ecx,ecx; cl always hoists the xor ahead of the table store.
// FUNCTION: SpinTires.exe 0x007e9fb0 ??0PolyObjO@exe_af@@QAE@XZ size=23
// RELOC: 0x4 DIR32 ??_7PolyObjO@exe_af@@6B@
PolyObjO::PolyObjO() {
    m_field04 = 0;
    m_field08 = 0x80000000;
}

// Schedule residue: the target stores the table pointer before
// xor ecx,ecx; cl always hoists the xor ahead of the table store.
// FUNCTION: SpinTires.exe 0x007e9fd0 ??0PolyObjP@exe_af@@QAE@XZ size=23
// RELOC: 0x4 DIR32 ??_7PolyObjP@exe_af@@6B@
PolyObjP::PolyObjP() {
    m_field04 = 0;
    m_field08 = 0x80000000;
}

// Schedule residue: the target stores the table pointer before
// xor ecx,ecx; cl always hoists the xor ahead of the table store.
// FUNCTION: SpinTires.exe 0x007ec020 ??0PolyObjQ@exe_af@@QAE@XZ size=23
// RELOC: 0x4 DIR32 ??_7PolyObjQ@exe_af@@6B@
PolyObjQ::PolyObjQ() {
    m_field04 = 0;
    m_field08 = -1;
}

// Schedule residue: the target stores the table pointer before
// xor ecx,ecx; cl always hoists the xor ahead of the table store.
// FUNCTION: SpinTires.exe 0x007ed870 ??0PolyObjR@exe_af@@QAE@XZ size=23
// RELOC: 0x4 DIR32 ??_7PolyObjR@exe_af@@6B@
PolyObjR::PolyObjR() {
    m_field04 = 0;
    m_field08 = -1;
}

// Schedule residue: the target stores the table pointer before
// xor ecx,ecx; cl always hoists the xor ahead of the table store.
// FUNCTION: SpinTires.exe 0x007edf70 ??0PolyObjS@exe_af@@QAE@XZ size=23
// RELOC: 0x4 DIR32 ??_7PolyObjS@exe_af@@6B@
PolyObjS::PolyObjS() {
    m_field04 = 0;
    m_field08 = 0x80000000;
}

// Schedule residue: the target stores the table pointer before
// xor ecx,ecx; cl always hoists the xor ahead of the table store.
// FUNCTION: SpinTires.exe 0x007edfc0 ??0PolyObjT@exe_af@@QAE@XZ size=23
// RELOC: 0x4 DIR32 ??_7PolyObjT@exe_af@@6B@
PolyObjT::PolyObjT() {
    m_field04 = 0;
    m_field08 = 0x80000000;
}

// Schedule residue: the target stores the table pointer before
// xor ecx,ecx; cl always hoists the xor ahead of the table store.
// FUNCTION: SpinTires.exe 0x007ee170 ??0PolyObjU@exe_af@@QAE@XZ size=23
// RELOC: 0x4 DIR32 ??_7PolyObjU@exe_af@@6B@
PolyObjU::PolyObjU() {
    m_field04 = 0;
    m_field08 = 0x80000000;
}

// Schedule residue: the target stores the table pointer before
// xor ecx,ecx; cl always hoists the xor ahead of the table store.
// FUNCTION: SpinTires.exe 0x007ee190 ??0PolyObjV@exe_af@@QAE@XZ size=23
// RELOC: 0x4 DIR32 ??_7PolyObjV@exe_af@@6B@
PolyObjV::PolyObjV() {
    m_field04 = 0;
    m_field08 = 0x80000000;
}

// Schedule residue: the target stores the table pointer before
// xor ecx,ecx; cl always hoists the xor ahead of the table store.
// FUNCTION: SpinTires.exe 0x007eeb00 ??0PolyObjW@exe_af@@QAE@XZ size=23
// RELOC: 0x4 DIR32 ??_7PolyObjW@exe_af@@6B@
PolyObjW::PolyObjW() {
    m_field04 = 0;
    m_field08 = 0x80000000;
}

// Schedule residue: the target stores the table pointer before
// xor ecx,ecx; cl always hoists the xor ahead of the table store.
// FUNCTION: SpinTires.exe 0x007ef5a0 ??0PolyObjX@exe_af@@QAE@XZ size=23
// RELOC: 0x4 DIR32 ??_7PolyObjX@exe_af@@6B@
PolyObjX::PolyObjX() {
    m_field04 = 0;
    m_field08 = 0x80000000;
}

// Schedule residue: the target stores the table pointer before
// xor ecx,ecx; cl always hoists the xor ahead of the table store.
// FUNCTION: SpinTires.exe 0x007ef670 ??0PolyObjY@exe_af@@QAE@XZ size=23
// RELOC: 0x4 DIR32 ??_7PolyObjY@exe_af@@6B@
PolyObjY::PolyObjY() {
    m_field04 = 0;
    m_field08 = 0x80000000;
}

// Schedule residue: the target stores the table pointer before
// xor ecx,ecx; cl always hoists the xor ahead of the table store.
// FUNCTION: SpinTires.exe 0x007f2580 ??0PolyObjZ@exe_af@@QAE@XZ size=23
// RELOC: 0x4 DIR32 ??_7PolyObjZ@exe_af@@6B@
PolyObjZ::PolyObjZ() {
    m_field04 = 0;
    m_field08 = 0x80000000;
}

// Schedule residue: the target stores the table pointer before
// xor ecx,ecx; cl always hoists the xor ahead of the table store.
// FUNCTION: SpinTires.exe 0x007f26f0 ??0PolyObjAA@exe_af@@QAE@XZ size=23
// RELOC: 0x4 DIR32 ??_7PolyObjAA@exe_af@@6B@
PolyObjAA::PolyObjAA() {
    m_field04 = 0;
    m_field08 = 0x80000000;
}

// Schedule residue: the target stores the table pointer before
// xor ecx,ecx; cl always hoists the xor ahead of the table store.
// FUNCTION: SpinTires.exe 0x007fb030 ??0PolyObjAB@exe_af@@QAE@XZ size=23
// RELOC: 0x4 DIR32 ??_7PolyObjAB@exe_af@@6B@
PolyObjAB::PolyObjAB() {
    m_field04 = 0;
    m_field08 = 0x80000000;
}

// Schedule residue: the target stores the table pointer before
// xor ecx,ecx; cl always hoists the xor ahead of the table store.
// FUNCTION: SpinTires.exe 0x007fb830 ??0PolyObjAC@exe_af@@QAE@XZ size=23
// RELOC: 0x4 DIR32 ??_7PolyObjAC@exe_af@@6B@
PolyObjAC::PolyObjAC() {
    m_field04 = 0;
    m_field08 = 0x80000000;
}

// Schedule residue: the target stores the table pointer before
// xor ecx,ecx; cl always hoists the xor ahead of the table store.
// FUNCTION: SpinTires.exe 0x007fd9a0 ??0PolyObjAD@exe_af@@QAE@XZ size=23
// RELOC: 0x4 DIR32 ??_7PolyObjAD@exe_af@@6B@
PolyObjAD::PolyObjAD() {
    m_field04 = 0;
    m_field08 = 0x80000000;
}

// Schedule residue: the target stores the table pointer before
// xor ecx,ecx; cl always hoists the xor ahead of the table store.
// FUNCTION: SpinTires.exe 0x007fdc00 ??0PolyObjAE@exe_af@@QAE@XZ size=23
// RELOC: 0x4 DIR32 ??_7PolyObjAE@exe_af@@6B@
PolyObjAE::PolyObjAE() {
    m_field04 = 0;
    m_field08 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x007f8ff0 ??0PolyArgA@exe_af@@QAE@H@Z size=11
// RELOC: 0x4 DIR32 ??_7PolyArgA@exe_af@@6B@
PolyArgA::PolyArgA(int) {
}

// FUNCTION: SpinTires.exe 0x007f9000 ??0PolyArgB@exe_af@@QAE@H@Z size=11
// RELOC: 0x4 DIR32 ??_7PolyArgB@exe_af@@6B@
PolyArgB::PolyArgB(int) {
}

// FUNCTION: SpinTires.exe 0x007f9020 ??0PolyArgC@exe_af@@QAE@H@Z size=11
// RELOC: 0x4 DIR32 ??_7PolyArgC@exe_af@@6B@
PolyArgC::PolyArgC(int) {
}

// FUNCTION: SpinTires.exe 0x007f9040 ??0PolyArgD@exe_af@@QAE@H@Z size=11
// RELOC: 0x4 DIR32 ??_7PolyArgD@exe_af@@6B@
PolyArgD::PolyArgD(int) {
}

// FUNCTION: SpinTires.exe 0x007f9060 ??0PolyArgE@exe_af@@QAE@H@Z size=11
// RELOC: 0x4 DIR32 ??_7PolyArgE@exe_af@@6B@
PolyArgE::PolyArgE(int) {
}

// FUNCTION: SpinTires.exe 0x007f90c0 ??0PolyArgF@exe_af@@QAE@H@Z size=11
// RELOC: 0x4 DIR32 ??_7PolyArgF@exe_af@@6B@
PolyArgF::PolyArgF(int) {
}

// FUNCTION: SpinTires.exe 0x007f90f0 ??0PolyArgG@exe_af@@QAE@H@Z size=11
// RELOC: 0x4 DIR32 ??_7PolyArgG@exe_af@@6B@
PolyArgG::PolyArgG(int) {
}

// FUNCTION: SpinTires.exe 0x007f9110 ??0PolyArgH@exe_af@@QAE@H@Z size=11
// RELOC: 0x4 DIR32 ??_7PolyArgH@exe_af@@6B@
PolyArgH::PolyArgH(int) {
}

// FUNCTION: SpinTires.exe 0x007f93c0 ??0PolyArgI@exe_af@@QAE@H@Z size=11
// RELOC: 0x4 DIR32 ??_7PolyArgI@exe_af@@6B@
PolyArgI::PolyArgI(int) {
}

// FUNCTION: SpinTires.exe 0x007f9410 ??0PolyArgJ@exe_af@@QAE@H@Z size=11
// RELOC: 0x4 DIR32 ??_7PolyArgJ@exe_af@@6B@
PolyArgJ::PolyArgJ(int) {
}

// FUNCTION: SpinTires.exe 0x007f94a0 ??0PolyArgK@exe_af@@QAE@H@Z size=11
// RELOC: 0x4 DIR32 ??_7PolyArgK@exe_af@@6B@
PolyArgK::PolyArgK(int) {
}

// FUNCTION: SpinTires.exe 0x007f94f0 ??0PolyArgL@exe_af@@QAE@H@Z size=11
// RELOC: 0x4 DIR32 ??_7PolyArgL@exe_af@@6B@
PolyArgL::PolyArgL(int) {
}

// FUNCTION: SpinTires.exe 0x007f9540 ??0PolyArgM@exe_af@@QAE@H@Z size=11
// RELOC: 0x4 DIR32 ??_7PolyArgM@exe_af@@6B@
PolyArgM::PolyArgM(int) {
}

// FUNCTION: SpinTires.exe 0x007fa410 ??0PolyArgN@exe_af@@QAE@H@Z size=11
// RELOC: 0x4 DIR32 ??_7PolyArgN@exe_af@@6B@
PolyArgN::PolyArgN(int) {
}

// FUNCTION: SpinTires.exe 0x007fa4a0 ??0PolyArgO@exe_af@@QAE@H@Z size=11
// RELOC: 0x4 DIR32 ??_7PolyArgO@exe_af@@6B@
PolyArgO::PolyArgO(int) {
}

// FUNCTION: SpinTires.exe 0x007fa520 ??0PolyArgP@exe_af@@QAE@H@Z size=11
// RELOC: 0x4 DIR32 ??_7PolyArgP@exe_af@@6B@
PolyArgP::PolyArgP(int) {
}

// FUNCTION: SpinTires.exe 0x007fa5a0 ??0PolyArgQ@exe_af@@QAE@H@Z size=11
// RELOC: 0x4 DIR32 ??_7PolyArgQ@exe_af@@6B@
PolyArgQ::PolyArgQ(int) {
}

// FUNCTION: SpinTires.exe 0x007fa630 ??0PolyArgR@exe_af@@QAE@H@Z size=11
// RELOC: 0x4 DIR32 ??_7PolyArgR@exe_af@@6B@
PolyArgR::PolyArgR(int) {
}

// FUNCTION: SpinTires.exe 0x007fa6c0 ??0PolyArgS@exe_af@@QAE@H@Z size=11
// RELOC: 0x4 DIR32 ??_7PolyArgS@exe_af@@6B@
PolyArgS::PolyArgS(int) {
}

// FUNCTION: SpinTires.exe 0x007fa750 ??0PolyArgT@exe_af@@QAE@H@Z size=11
// RELOC: 0x4 DIR32 ??_7PolyArgT@exe_af@@6B@
PolyArgT::PolyArgT(int) {
}

// FUNCTION: SpinTires.exe 0x007fa7e0 ??0PolyArgU@exe_af@@QAE@H@Z size=11
// RELOC: 0x4 DIR32 ??_7PolyArgU@exe_af@@6B@
PolyArgU::PolyArgU(int) {
}

// FUNCTION: SpinTires.exe 0x007fa950 ??0PolyArgV@exe_af@@QAE@H@Z size=11
// RELOC: 0x4 DIR32 ??_7PolyArgV@exe_af@@6B@
PolyArgV::PolyArgV(int) {
}

// FUNCTION: SpinTires.exe 0x007faa60 ??0PolyArgW@exe_af@@QAE@H@Z size=11
// RELOC: 0x4 DIR32 ??_7PolyArgW@exe_af@@6B@
PolyArgW::PolyArgW(int) {
}

// FUNCTION: SpinTires.exe 0x007faae0 ??0PolyArgX@exe_af@@QAE@H@Z size=11
// RELOC: 0x4 DIR32 ??_7PolyArgX@exe_af@@6B@
PolyArgX::PolyArgX(int) {
}

// FUNCTION: SpinTires.exe 0x007fab70 ??0PolyArgY@exe_af@@QAE@H@Z size=11
// RELOC: 0x4 DIR32 ??_7PolyArgY@exe_af@@6B@
PolyArgY::PolyArgY(int) {
}

// FUNCTION: SpinTires.exe 0x007fadd0 ??0PolyArgZ@exe_af@@QAE@H@Z size=11
// RELOC: 0x4 DIR32 ??_7PolyArgZ@exe_af@@6B@
PolyArgZ::PolyArgZ(int) {
}

// Schedule residue: the target stores the table pointer before
// xor ecx,ecx; cl always hoists the xor ahead of the table store.
// FUNCTION: SpinTires.exe 0x007e8890 ??0PolyDefA@exe_af@@QAE@XZ size=9
// RELOC: 0x4 DIR32 ??_7PolyDefA@exe_af@@6B@
PolyDefA::PolyDefA() {
}

// Schedule residue: the target stores the table pointer before
// xor ecx,ecx; cl always hoists the xor ahead of the table store.
// FUNCTION: SpinTires.exe 0x007e88a0 ??0PolyDefB@exe_af@@QAE@XZ size=9
// RELOC: 0x4 DIR32 ??_7PolyDefB@exe_af@@6B@
PolyDefB::PolyDefB() {
}

// Schedule residue: the target stores the table pointer before
// xor ecx,ecx; cl always hoists the xor ahead of the table store.
// FUNCTION: SpinTires.exe 0x007edcf0 ??0PolyDefC@exe_af@@QAE@XZ size=9
// RELOC: 0x4 DIR32 ??_7PolyDefC@exe_af@@6B@
PolyDefC::PolyDefC() {
}

// FUNCTION: SpinTires.exe 0x007f8b60 ?SetTableA@exe_af@@YAXPAPAX@Z size=15
void SetTableA(void** out) {
    if (out != 0) {
        *out = (void*)0x00c0da24;
    }
}

// FUNCTION: SpinTires.exe 0x007f8b80 ?SetTableB@exe_af@@YAXPAPAX@Z size=15
void SetTableB(void** out) {
    if (out != 0) {
        *out = (void*)0x00c0da3c;
    }
}

// FUNCTION: SpinTires.exe 0x007f8ba0 ?SetTableC@exe_af@@YAXPAPAX@Z size=15
void SetTableC(void** out) {
    if (out != 0) {
        *out = (void*)0x00c0da4c;
    }
}

// FUNCTION: SpinTires.exe 0x007f8bc0 ?SetTableD@exe_af@@YAXPAPAX@Z size=15
void SetTableD(void** out) {
    if (out != 0) {
        *out = (void*)0x00c0da6c;
    }
}

// FUNCTION: SpinTires.exe 0x007f8c00 ?SetTableE@exe_af@@YAXPAPAX@Z size=15
void SetTableE(void** out) {
    if (out != 0) {
        *out = (void*)0x00c0da7c;
    }
}

// FUNCTION: SpinTires.exe 0x007f8ca0 ?SetTableF@exe_af@@YAXPAPAX@Z size=15
void SetTableF(void** out) {
    if (out != 0) {
        *out = (void*)0x00c0db20;
    }
}

// FUNCTION: SpinTires.exe 0x007f8cc0 ?SetTableG@exe_af@@YAXPAPAX@Z size=15
void SetTableG(void** out) {
    if (out != 0) {
        *out = (void*)0x00c0db74;
    }
}

// FUNCTION: SpinTires.exe 0x007f8ce0 ?SetTableH@exe_af@@YAXPAPAX@Z size=15
void SetTableH(void** out) {
    if (out != 0) {
        *out = (void*)0x00c0dba0;
    }
}

// FUNCTION: SpinTires.exe 0x007f8d00 ?SetTableI@exe_af@@YAXPAPAX@Z size=15
void SetTableI(void** out) {
    if (out != 0) {
        *out = (void*)0x00c0dbbc;
    }
}

// FUNCTION: SpinTires.exe 0x007f8d20 ?SetTableJ@exe_af@@YAXPAPAX@Z size=15
void SetTableJ(void** out) {
    if (out != 0) {
        *out = (void*)0x00c0db30;
    }
}

// FUNCTION: SpinTires.exe 0x007f8d40 ?SetTableK@exe_af@@YAXPAPAX@Z size=15
void SetTableK(void** out) {
    if (out != 0) {
        *out = (void*)0x00c0dbe8;
    }
}

// FUNCTION: SpinTires.exe 0x007f8d60 ?SetTableL@exe_af@@YAXPAPAX@Z size=15
void SetTableL(void** out) {
    if (out != 0) {
        *out = (void*)0x00c0dbfc;
    }
}

// FUNCTION: SpinTires.exe 0x007f8dd0 ?SetTableM@exe_af@@YAXPAPAX@Z size=15
void SetTableM(void** out) {
    if (out != 0) {
        *out = (void*)0x00c0dcf4;
    }
}

// FUNCTION: SpinTires.exe 0x007f8df0 ?SetTableN@exe_af@@YAXPAPAX@Z size=15
void SetTableN(void** out) {
    if (out != 0) {
        *out = (void*)0x00c0dc70;
    }
}

// FUNCTION: SpinTires.exe 0x007f8e10 ?SetTableO@exe_af@@YAXPAPAX@Z size=15
void SetTableO(void** out) {
    if (out != 0) {
        *out = (void*)0x00c0dc7c;
    }
}

// FUNCTION: SpinTires.exe 0x007f8e30 ?SetTableP@exe_af@@YAXPAPAX@Z size=15
void SetTableP(void** out) {
    if (out != 0) {
        *out = (void*)0x00c0dca0;
    }
}

// FUNCTION: SpinTires.exe 0x007edef0 ??0TableObjA@exe_af@@QAE@XZ size=18
TableObjA::TableObjA() : m_flag06(1) {
    m_table = (void*)0x00c0b42c;
}

// FUNCTION: SpinTires.exe 0x007fc150 ??0TableObjB@exe_af@@QAE@XZ size=18
TableObjB::TableObjB() : m_flag06(1) {
    m_table = (void*)0x00c0da04;
}

// FUNCTION: SpinTires.exe 0x007fc7e0 ??0TableObjC@exe_af@@QAE@XZ size=18
TableObjC::TableObjC() : m_flag06(1) {
    m_table = (void*)0x00c0d9a4;
}

// FUNCTION: SpinTires.exe 0x007fc800 ??0TableObjD@exe_af@@QAE@XZ size=18
TableObjD::TableObjD() : m_flag06(1) {
    m_table = (void*)0x00c0d9b4;
}

// FUNCTION: SpinTires.exe 0x007fc820 ??0TableObjE@exe_af@@QAE@XZ size=18
TableObjE::TableObjE() : m_flag06(1) {
    m_table = (void*)0x00c0da3c;
}

// FUNCTION: SpinTires.exe 0x007fcb30 ??0TableObjF@exe_af@@QAE@XZ size=18
TableObjF::TableObjF() : m_flag06(1) {
    m_table = (void*)0x00c0d9e4;
}

// FUNCTION: SpinTires.exe 0x007fccc0 ??0TableObjG@exe_af@@QAE@XZ size=18
TableObjG::TableObjG() : m_flag06(1) {
    m_table = (void*)0x00c0da14;
}

// FUNCTION: SpinTires.exe 0x007fdbe0 ??0TableObjH@exe_af@@QAE@XZ size=18
TableObjH::TableObjH() : m_flag06(1) {
    m_table = (void*)0x00c0d9c4;
}

// FUNCTION: SpinTires.exe 0x007ff0c0 ??0TableObjI@exe_af@@QAE@XZ size=18
TableObjI::TableObjI() : m_flag06(1) {
    m_table = (void*)0x00c0d9f4;
}

// FUNCTION: SpinTires.exe 0x007ff610 ??0TableObjJ@exe_af@@QAE@XZ size=18
TableObjJ::TableObjJ() : m_flag06(1) {
    m_table = (void*)0x00c0d9d4;
}

// Residue: target `mov dword ptr [eax], 0xc0ab00` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x007e2930 ??0WideObjA@exe_af@@QAE@XZ size=33
WideObjA::WideObjA() : m_flag06(1) {
    m_table = (void*)0x00c0ab00;
    m_field08 = 0;
    m_field0C = 0;
    m_field10 = 0x80000000;
}

// Residue: target `mov dword ptr [eax], 0xc0b44c` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x007eead0 ??0WideObjB@exe_af@@QAE@XZ size=33
WideObjB::WideObjB() : m_flag06(1) {
    m_table = (void*)0x00c0b44c;
    m_field08 = 0;
    m_field0C = 0;
    m_field10 = 0x80000000;
}

// Residue: target `mov dword ptr [eax], 0xc0bc5c` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x007ef830 ??0WideObjC@exe_af@@QAE@XZ size=33
WideObjC::WideObjC() : m_flag06(1) {
    m_table = (void*)0x00c0bc5c;
    m_field08 = 0;
    m_field0C = 0;
    m_field10 = 0x80000000;
}

// Residue: target `mov dword ptr [eax], 0xc0bd80` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x007f2930 ??0WideObjD@exe_af@@QAE@XZ size=33
WideObjD::WideObjD() : m_flag06(1) {
    m_table = (void*)0x00c0bd80;
    m_field08 = 0;
    m_field0C = 0;
    m_field10 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x007f79d0 ?Init@InitPtr@exe_af@@QAEPAU12@XZ size=9
InitPtr* InitPtr::Init() {
    m_ptr = 0;
    return this;
}

// FUNCTION: SpinTires.exe 0x007edf50 ?Or@Flag32A@exe_af@@QAEXI@Z size=9
void Flag32A::Or(u32 value) {
    m_flags |= value;
}

// FUNCTION: SpinTires.exe 0x007edf60 ?And@Flag32B@exe_af@@QAEXI@Z size=9
void Flag32B::And(u32 value) {
    m_flags &= value;
}

// FUNCTION: SpinTires.exe 0x007edf10 ?TestMask@Flag32C@exe_af@@QBE_NI@Z size=20
bool Flag32C::TestMask(u32 mask) const {
    return (m_flags & mask) == mask;
}

// FUNCTION: SpinTires.exe 0x007ee110 ?SetBit0@Flag32D@exe_af@@QAEPAU12@H@Z size=21
Flag32D* Flag32D::SetBit0(int value) {
    if (value != 0) {
        m_flags &= ~1u;
    } else {
        m_flags |= 1u;
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007ee250 ?SetBit0@Flag32E@exe_af@@QAEPAU12@H@Z size=21
Flag32E* Flag32E::SetBit0(int value) {
    if (value == 0) {
        m_flags &= ~1u;
    } else {
        m_flags |= 1u;
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007e4980 ?GetX@Arr8A@exe_af@@QBEHH@Z size=12
int Arr8A::GetX(int index) const {
    return m_data[index].m_x;
}

// FUNCTION: SpinTires.exe 0x007ef5d0 ?GetAt@Arr8B@exe_af@@QAEPAUElem8@2@H@Z size=12
Elem8* Arr8B::GetAt(int index) {
    return m_data + index;
}

// FUNCTION: SpinTires.exe 0x007f25b0 ?GetAt@Arr8C@exe_af@@QAEPAUElem8@2@H@Z size=12
Elem8* Arr8C::GetAt(int index) {
    return m_data + index;
}

// FUNCTION: SpinTires.exe 0x007e12a0 ?GetY@Arr8D@exe_af@@QBEHH@Z size=13
int Arr8D::GetY(int index) const {
    return m_data[index].m_y;
}

// FUNCTION: SpinTires.exe 0x007e4990 ?GetY@Arr8E@exe_af@@QBEHH@Z size=13
int Arr8E::GetY(int index) const {
    return m_data[index].m_y;
}

// FUNCTION: SpinTires.exe 0x007ed750 ?GetY@Arr8F@exe_af@@QBEHH@Z size=13
int Arr8F::GetY(int index) const {
    return m_data[index].m_y;
}

// FUNCTION: SpinTires.exe 0x007e3a30 ?GetAt@StrideA@exe_af@@QAEPAUElem112@2@H@Z size=12
Elem112* StrideA::GetAt(int index) {
    return m_data + index;
}

// FUNCTION: SpinTires.exe 0x007ec0a0 ?GetAt@StrideB@exe_af@@QAEPAUElem16@2@H@Z size=12
Elem16* StrideB::GetAt(int index) {
    return m_data + index;
}

// FUNCTION: SpinTires.exe 0x007f57b0 ?GetAt@StrideC@exe_af@@QAEPAUElem64@2@H@Z size=14
Elem64* StrideC::GetAt(int index) {
    return m_data + index;
}

// FUNCTION: SpinTires.exe 0x007fd9c0 ?GetAt@StrideD@exe_af@@QAEPAUElem12@2@H@Z size=15
Elem12* StrideD::GetAt(int index) {
    return m_data + index;
}

// FUNCTION: SpinTires.exe 0x007fb0e0 ?Get@StrideE@exe_af@@QBEHH@Z size=13
int StrideE::Get(int index) const {
    return m_data[index];
}

// FUNCTION: SpinTires.exe 0x007ec080 ?GetLast@Last1@exe_af@@QAEPAHXZ size=10
int* Last1::GetLast() {
    return m_data + m_count - 1;
}

// FUNCTION: SpinTires.exe 0x007ec090 ?GetLast@Last80@exe_af@@QAEPAUElem80@2@XZ size=16
Elem80* Last80::GetLast() {
    return m_data + m_count - 1;
}

// FUNCTION: SpinTires.exe 0x007f3b80 ?Mul@Scaled00A@exe_af@@QBEMXZ size=14
float Scaled00A::Mul() const {
    return m_scale * m_component;
}

// FUNCTION: SpinTires.exe 0x007f79e0 ?Set@SetInt0@exe_af@@QAEXH@Z size=9
void SetInt0::Set(int value) {
    m_value = value;
}

// FUNCTION: SpinTires.exe 0x007f2b50 ?Set@SetInt18@exe_af@@QAEXH@Z size=10
void SetInt18::Set(int value) {
    m_value = value;
}

// FUNCTION: SpinTires.exe 0x007f2b30 ?Set@SetFloat0@exe_af@@QAEXM@Z size=9
void SetFloat0::Set(float value) {
    m_value = value;
}

// FUNCTION: SpinTires.exe 0x007e55a0 ?Set@SetFloatPtr@exe_af@@QAEXM@Z size=13
void SetFloatPtr::Set(float value) {
    m_ptr[2] = value;
}

// FUNCTION: SpinTires.exe 0x007edc80 ?Reset@SmallVec@exe_af@@QAEXXZ size=20
void SmallVec::Reset() {
    m_begin = m_buf;
    m_size = 0;
    m_capacity = 0x80000020;
}

// FUNCTION: SpinTires.exe 0x007f7260 ?GetEnd@Count8@exe_af@@QAEPAUElem8@2@XZ size=9
Elem8* Count8::GetEnd() {
    return &m_items[m_count];
}

// Register/schedule residue: the target loads p[1] before p[0]
// (mov dl,[eax+1]; mov cl,[eax]); cl always schedules the p[0] load first.
// FUNCTION: SpinTires.exe 0x007f72f0 ?Swap16@exe_af@@YAXPAE@Z size=15
void Swap16(u8* p) {
    u8 t1 = p[1];
    u8 t0 = p[0];
    p[0] = t1;
    p[1] = t0;
}

// Schedule residue: the target keeps each pair swap adjacent; cl sinks
// the p[j] store past the next pair load.
// Residue: target `<nop>` vs base `movzx edx, byte ptr [eax+0x2]` (register/schedule).
// FUNCTION: SpinTires.exe 0x007f7300 ?Swap32A@exe_af@@YAXPAE@Z size=29
void Swap32A(u8* p) {
    u8 t3 = p[3];
    u8 t0 = p[0];
    p[0] = t3;
    p[3] = t0;
    u8 t2 = p[2];
    u8 t1 = p[1];
    p[1] = t2;
    p[2] = t1;
}

// Schedule residue: the target keeps each pair swap adjacent; cl sinks
// the p[j] store past the next pair load.
// Residue: target `<nop>` vs base `movzx edx, byte ptr [eax+0x2]` (register/schedule).
// FUNCTION: SpinTires.exe 0x007f7320 ?Swap32B@exe_af@@YAXPAE@Z size=29
void Swap32B(u8* p) {
    u8 t3 = p[3];
    u8 t0 = p[0];
    p[0] = t3;
    p[3] = t0;
    u8 t2 = p[2];
    u8 t1 = p[1];
    p[1] = t2;
    p[2] = t1;
}

// FUNCTION: SpinTires.exe 0x007e48c0 ?IsNonPositive@CmpA@exe_af@@QBEPA_NPA_N@Z size=16
bool* CmpA::IsNonPositive(bool* out) const {
    bool result = m_value <= 0;
    *out = result;
    return out;
}

// FUNCTION: SpinTires.exe 0x007e49c0 ?LessEqual@CmpB@exe_af@@QBEPA_NPA_NH@Z size=19
bool* CmpB::LessEqual(bool* out, int v) const {
    bool result = v <= m_value;
    *out = result;
    return out;
}

// FUNCTION: SpinTires.exe 0x007ed760 ?LessEqual@CmpC@exe_af@@QBEPA_NPA_NH@Z size=19
bool* CmpC::LessEqual(bool* out, int v) const {
    bool result = v <= m_value;
    *out = result;
    return out;
}

// FUNCTION: SpinTires.exe 0x007e9d30 ?IsZero@ZeroA@exe_af@@QBEPA_NPA_N@Z size=16
bool* ZeroA::IsZero(bool* out) const {
    bool result = m_value == 0;
    *out = result;
    return out;
}

// FUNCTION: SpinTires.exe 0x007e9f20 ?IsZero@ZeroB@exe_af@@QBEPA_NPA_N@Z size=16
bool* ZeroB::IsZero(bool* out) const {
    bool result = m_value == 0;
    *out = result;
    return out;
}

// FUNCTION: SpinTires.exe 0x007edf30 ?Equals@ByteEq@exe_af@@QBEPA_NPA_NE@Z size=18
bool* ByteEq::Equals(bool* out, u8 v) const {
    bool result = m_value == v;
    *out = result;
    return out;
}

// FUNCTION: SpinTires.exe 0x007e7d40 ?Set@TripleA@exe_af@@QAEXHHH@Z size=23
void TripleA::Set(int a, int b, int c) {
    m_field00 = a;
    m_field04 = b;
    m_field08 = c;
}

// FUNCTION: SpinTires.exe 0x007e8620 ?Set@TripleB@exe_af@@QAEXHHH@Z size=23
void TripleB::Set(int a, int b, int c) {
    m_field00 = a;
    m_field04 = b;
    m_field08 = c;
}

// FUNCTION: SpinTires.exe 0x007f25d0 ?Set@TripleC@exe_af@@QAEXHHH@Z size=23
void TripleC::Set(int a, int b, int c) {
    m_field00 = a;
    m_field04 = b;
    m_field08 = c;
}

// FUNCTION: SpinTires.exe 0x007ec0c0 ?Set@CappedA@exe_af@@QAEPAU12@HHI@Z size=31
CappedA* CappedA::Set(int a, int b, u32 c) {
    m_field00 = a;
    m_field04 = b;
    m_field08 = c | 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x007ed780 ?Set@CappedB@exe_af@@QAEPAU12@HHI@Z size=31
CappedB* CappedB::Set(int a, int b, u32 c) {
    m_field00 = a;
    m_field04 = b;
    m_field08 = c | 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x007eda10 ??0SmallVecArgA@exe_af@@QAE@H@Z size=24
SmallVecArgA::SmallVecArgA(int n) {
    m_begin = m_buf;
    m_size = n;
    m_capacity = 0x80000020;
}

// FUNCTION: SpinTires.exe 0x007eda30 ??0SmallVecArgB@exe_af@@QAE@H@Z size=24
SmallVecArgB::SmallVecArgB(int n) {
    m_begin = m_buf;
    m_size = n;
    m_capacity = 0x80000020;
}

// FUNCTION: SpinTires.exe 0x007eda50 ??0SmallVecArgC@exe_af@@QAE@H@Z size=24
SmallVecArgC::SmallVecArgC(int n) {
    m_begin = m_buf;
    m_size = n;
    m_capacity = 0x80000020;
}

// FUNCTION: SpinTires.exe 0x007f0440 ?Init@FloatFromGlobal@exe_af@@QAEPAU12@XZ size=11
// RELOC: 0x2 DIR32 _g_AF_F0440
FloatFromGlobal* FloatFromGlobal::Init() {
    m_value = g_AF_F0440;
    return this;
}

// FUNCTION: SpinTires.exe 0x007f9940 ??0PolyFlag09@exe_af@@QAE@H@Z size=22
// RELOC: 0x9 DIR32 ??_7PolyFlag09@exe_af@@6B@
PolyFlag09::PolyFlag09(int set) {
    if (set != 0) {
        m_flag09 = 0;
    }
}

// FUNCTION: SpinTires.exe 0x007e1610 ?IsNotEmpty@NotEmptyA@exe_af@@QBEPA_NPA_N@Z size=17
bool* NotEmptyA::IsNotEmpty(bool* out) const {
    bool result = m_last != m_first;
    *out = result;
    return out;
}

// FUNCTION: SpinTires.exe 0x007e1630 ?IsNotEmpty@NotEmptyB@exe_af@@QBEPA_NPA_N@Z size=17
bool* NotEmptyB::IsNotEmpty(bool* out) const {
    bool result = m_last != m_first;
    *out = result;
    return out;
}

// FUNCTION: SpinTires.exe 0x007f0230 ?IsNotEmpty@NotEmptyC@exe_af@@QBEPA_NPA_N@Z size=17
bool* NotEmptyC::IsNotEmpty(bool* out) const {
    bool result = m_last != m_first;
    *out = result;
    return out;
}

// FUNCTION: SpinTires.exe 0x007fafc0 ?IsNotEmpty@NotEmptyD@exe_af@@QBEPA_NPA_N@Z size=17
bool* NotEmptyD::IsNotEmpty(bool* out) const {
    bool result = m_last != m_first;
    *out = result;
    return out;
}

// FUNCTION: SpinTires.exe 0x007fafe0 ?IsNotEmpty@NotEmptyE@exe_af@@QBEPA_NPA_N@Z size=17
bool* NotEmptyE::IsNotEmpty(bool* out) const {
    bool result = m_last != m_first;
    *out = result;
    return out;
}

// FUNCTION: SpinTires.exe 0x007fb000 ?IsNotEmpty@NotEmptyF@exe_af@@QBEPA_NPA_N@Z size=17
bool* NotEmptyF::IsNotEmpty(bool* out) const {
    bool result = m_last != m_first;
    *out = result;
    return out;
}

// FUNCTION: SpinTires.exe 0x007e10f0 ?FillA@exe_af@@YAXPAHHPBH@Z size=33
void FillA(int* dst, int count, const int* src) {
    for (int i = 0; i < count; ++i) {
        dst[i] = *src;
    }
}

// FUNCTION: SpinTires.exe 0x007e1770 ?FillB@exe_af@@YAXPAHHPBH@Z size=33
void FillB(int* dst, int count, const int* src) {
    for (int i = 0; i < count; ++i) {
        dst[i] = *src;
    }
}

// FUNCTION: SpinTires.exe 0x007e5e80 ?FillC@exe_af@@YAXPAHHPBH@Z size=33
void FillC(int* dst, int count, const int* src) {
    for (int i = 0; i < count; ++i) {
        dst[i] = *src;
    }
}

// FUNCTION: SpinTires.exe 0x007e9de0 ?FillD@exe_af@@YAXPAHHPBH@Z size=33
void FillD(int* dst, int count, const int* src) {
    for (int i = 0; i < count; ++i) {
        dst[i] = *src;
    }
}

// FUNCTION: SpinTires.exe 0x007edff0 ?FillE@exe_af@@YAXPAHHPBH@Z size=33
void FillE(int* dst, int count, const int* src) {
    for (int i = 0; i < count; ++i) {
        dst[i] = *src;
    }
}

// FUNCTION: SpinTires.exe 0x007e12b0 ?SetY@PairSetA@exe_af@@QAEXHH@Z size=17
void PairSetA::SetY(int index, int value) {
    m_data[index].m_y = value;
}

// FUNCTION: SpinTires.exe 0x007e49a0 ?SetY@PairSetB@exe_af@@QAEXHH@Z size=17
void PairSetB::SetY(int index, int value) {
    m_data[index].m_y = value;
}

// FUNCTION: SpinTires.exe 0x007e14d0 ?Init@InitA@exe_af@@QAEPAU12@XZ size=18
InitA* InitA::Init() {
    m_field04 = 0;
    m_field08 = 0;
    m_field0C = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x007e6190 ?Init@InitB@exe_af@@QAEPAU12@XZ size=18
InitB* InitB::Init() {
    m_field04 = 0;
    m_field08 = 0;
    m_field0C = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x007e9d10 ?Set@Byte0A@exe_af@@QAEXE@Z size=9
void Byte0A::Set(u8 v) {
    m_value = v;
}

// FUNCTION: SpinTires.exe 0x007f9180 ?Set@Byte0B@exe_af@@QAEXE@Z size=9
void Byte0B::Set(u8 v) {
    m_value = v;
}

// FUNCTION: SpinTires.exe 0x007fdf30 ?GetAt@Stride96A@exe_af@@QAEPAUElem96@2@H@Z size=15
Elem96* Stride96A::GetAt(int index) {
    return m_data + index;
}

// FUNCTION: SpinTires.exe 0x007fe510 ?GetAt@Stride96B@exe_af@@QAEPAUElem96@2@H@Z size=15
Elem96* Stride96B::GetAt(int index) {
    return m_data + index;
}

// FUNCTION: SpinTires.exe 0x007fccf0 ?Init@TwoTables@exe_af@@QAEXXZ size=14
void TwoTables::Init() {
    m_table08 = (void*)0xc0585c;
    m_table00 = (void*)0xbece58;
}

// FUNCTION: SpinTires.exe 0x007fc840 ?CopyFrom@ShortPairA@exe_af@@QAEPAU12@PBU12@@Z size=25
ShortPairA* ShortPairA::CopyFrom(const ShortPairA* src) {
    m_field04 = src->m_field04;
    m_field06 = src->m_field06;
    return this;
}

// FUNCTION: SpinTires.exe 0x007fc890 ?CopyFrom@ShortPairB@exe_af@@QAEPAU12@PBU12@@Z size=25
ShortPairB* ShortPairB::CopyFrom(const ShortPairB* src) {
    m_field04 = src->m_field04;
    m_field06 = src->m_field06;
    return this;
}

// FUNCTION: SpinTires.exe 0x007e12d0 ?RemoveAt@RemoveA@exe_af@@QAEXH@Z size=25
void RemoveA::RemoveAt(int index) {
    m_count += -1;
    if (m_count != index) {
        m_data[index] = m_data[m_count];
    }
}

// FUNCTION: SpinTires.exe 0x007e2260 ?RemoveAt@RemoveB@exe_af@@QAEXH@Z size=25
void RemoveB::RemoveAt(int index) {
    m_count += -1;
    if (m_count != index) {
        m_data[index] = m_data[m_count];
    }
}

// FUNCTION: SpinTires.exe 0x007e5fb0 ?RemoveAt@RemoveC@exe_af@@QAEXH@Z size=25
void RemoveC::RemoveAt(int index) {
    m_count += -1;
    if (m_count != index) {
        m_data[index] = m_data[m_count];
    }
}

// FUNCTION: SpinTires.exe 0x007fdc20 ?Equals@PtrEq@exe_af@@QBEPA_NPA_NPAH@Z size=18
bool* PtrEq::Equals(bool* out, int* v) const {
    bool result = m_ptr == v;
    *out = result;
    return out;
}

// FUNCTION: SpinTires.exe 0x007ea400 ?Init@WideInitA@exe_af@@QAEPAU12@XZ size=27
WideInitA* WideInitA::Init() {
    m_field00 = 0;
    m_field04 = 0;
    m_field08 = 0x80000000;
    m_field0C = 0;
    m_field10 = 0;
    m_field14 = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x007ea420 ?Init@WideInitB@exe_af@@QAEPAU12@XZ size=34
WideInitB* WideInitB::Init() {
    m_field00 = 0;
    m_field04 = 0;
    m_field08 = 0x80000000;
    m_field0C = 0;
    m_field10 = 0;
    m_field14 = 0x80000000;
    m_field18 = -1;
    return this;
}



// FUNCTION: SpinTires.exe 0x007e10a0 ?EmptyA@exe_af@@YAXXZ size=1
void EmptyA() {
}

// FUNCTION: SpinTires.exe 0x007e10e0 ?EmptyB@exe_af@@YAXXZ size=1
void EmptyB() {
}

// FUNCTION: SpinTires.exe 0x007e1670 ?EmptyC@exe_af@@YAXXZ size=1
void EmptyC() {
}

// FUNCTION: SpinTires.exe 0x007e1700 ?EmptyD@exe_af@@YAXXZ size=1
void EmptyD() {
}

// FUNCTION: SpinTires.exe 0x007e1760 ?EmptyE@exe_af@@YAXXZ size=1
void EmptyE() {
}

// FUNCTION: SpinTires.exe 0x007e1810 ?EmptyF@exe_af@@YAXXZ size=1
void EmptyF() {
}

// FUNCTION: SpinTires.exe 0x007e3a20 ?EmptyG@exe_af@@YAXXZ size=1
void EmptyG() {
}

// FUNCTION: SpinTires.exe 0x007e5e30 ?EmptyH@exe_af@@YAXXZ size=1
void EmptyH() {
}

// FUNCTION: SpinTires.exe 0x007e5e70 ?EmptyI@exe_af@@YAXXZ size=1
void EmptyI() {
}

// FUNCTION: SpinTires.exe 0x007e9e10 ?EmptyJ@exe_af@@YAXXZ size=1
void EmptyJ() {
}

// FUNCTION: SpinTires.exe 0x007ec0e0 ?EmptyK@exe_af@@YAXXZ size=1
void EmptyK() {
}

// FUNCTION: SpinTires.exe 0x007ec0f0 ?EmptyL@exe_af@@YAXXZ size=1
void EmptyL() {
}

// FUNCTION: SpinTires.exe 0x007ec100 ?EmptyM@exe_af@@YAXXZ size=1
void EmptyM() {
}

// FUNCTION: SpinTires.exe 0x007edf90 ?EmptyN@exe_af@@YAXXZ size=1
void EmptyN() {
}

// FUNCTION: SpinTires.exe 0x007ee040 ?EmptyO@exe_af@@YAXXZ size=1
void EmptyO() {
}

// FUNCTION: SpinTires.exe 0x007ef5c0 ?EmptyP@exe_af@@YAXXZ size=1
void EmptyP() {
}

// FUNCTION: SpinTires.exe 0x007ef630 ?EmptyQ@exe_af@@YAXXZ size=1
void EmptyQ() {
}

// FUNCTION: SpinTires.exe 0x007f25a0 ?EmptyR@exe_af@@YAXXZ size=1
void EmptyR() {
}

// FUNCTION: SpinTires.exe 0x007f2630 ?EmptyS@exe_af@@YAXXZ size=1
void EmptyS() {
}

// FUNCTION: SpinTires.exe 0x007f7270 ?EmptyT@exe_af@@YAXXZ size=1
void EmptyT() {
}

// FUNCTION: SpinTires.exe 0x007f8700 ?EmptyU@exe_af@@YAXXZ size=1
void EmptyU() {
}

// FUNCTION: SpinTires.exe 0x007f87e0 ?EmptyV@exe_af@@YAXXZ size=1
void EmptyV() {
}

// FUNCTION: SpinTires.exe 0x007f8800 ?EmptyW@exe_af@@YAXXZ size=1
void EmptyW() {
}

// FUNCTION: SpinTires.exe 0x007f8820 ?EmptyX@exe_af@@YAXXZ size=1
void EmptyX() {
}

// FUNCTION: SpinTires.exe 0x007f8840 ?EmptyY@exe_af@@YAXXZ size=1
void EmptyY() {
}

// FUNCTION: SpinTires.exe 0x007f8920 ?EmptyZ@exe_af@@YAXXZ size=1
void EmptyZ() {
}

// FUNCTION: SpinTires.exe 0x007f8960 ?EmptyAA@exe_af@@YAXXZ size=1
void EmptyAA() {
}

// FUNCTION: SpinTires.exe 0x007f89c0 ?EmptyAB@exe_af@@YAXXZ size=1
void EmptyAB() {
}

// FUNCTION: SpinTires.exe 0x007f8a50 ?EmptyAC@exe_af@@YAXXZ size=1
void EmptyAC() {
}

// FUNCTION: SpinTires.exe 0x007f8ae0 ?EmptyAD@exe_af@@YAXXZ size=1
void EmptyAD() {
}

// FUNCTION: SpinTires.exe 0x007f8b20 ?EmptyAE@exe_af@@YAXXZ size=1
void EmptyAE() {
}

// FUNCTION: SpinTires.exe 0x007f8be0 ?EmptyAF@exe_af@@YAXXZ size=1
void EmptyAF() {
}

// FUNCTION: SpinTires.exe 0x007f8bf0 ?EmptyAG@exe_af@@YAXXZ size=1
void EmptyAG() {
}

// FUNCTION: SpinTires.exe 0x007f8ef0 ?EmptyAH@exe_af@@YAXXZ size=1
void EmptyAH() {
}

// FUNCTION: SpinTires.exe 0x007f8f00 ?EmptyAI@exe_af@@YAXXZ size=1
void EmptyAI() {
}

// FUNCTION: SpinTires.exe 0x007f8f10 ?EmptyAJ@exe_af@@YAXXZ size=1
void EmptyAJ() {
}

// FUNCTION: SpinTires.exe 0x007f8fb0 ?EmptyAK@exe_af@@YAXXZ size=1
void EmptyAK() {
}

// FUNCTION: SpinTires.exe 0x007f8fc0 ?EmptyAL@exe_af@@YAXXZ size=1
void EmptyAL() {
}

// FUNCTION: SpinTires.exe 0x007f8fd0 ?EmptyAM@exe_af@@YAXXZ size=1
void EmptyAM() {
}

// FUNCTION: SpinTires.exe 0x007f91f0 ?EmptyAN@exe_af@@YAXXZ size=1
void EmptyAN() {
}

// FUNCTION: SpinTires.exe 0x007f9200 ?EmptyAO@exe_af@@YAXXZ size=1
void EmptyAO() {
}

// FUNCTION: SpinTires.exe 0x007f9210 ?EmptyAP@exe_af@@YAXXZ size=1
void EmptyAP() {
}

// FUNCTION: SpinTires.exe 0x007f9220 ?EmptyAQ@exe_af@@YAXXZ size=1
void EmptyAQ() {
}

// FUNCTION: SpinTires.exe 0x007f9230 ?EmptyAR@exe_af@@YAXXZ size=1
void EmptyAR() {
}

// FUNCTION: SpinTires.exe 0x007f9240 ?EmptyAS@exe_af@@YAXXZ size=1
void EmptyAS() {
}

// FUNCTION: SpinTires.exe 0x007f9360 ?EmptyAT@exe_af@@YAXXZ size=1
void EmptyAT() {
}

// FUNCTION: SpinTires.exe 0x007f9370 ?EmptyAU@exe_af@@YAXXZ size=1
void EmptyAU() {
}

// FUNCTION: SpinTires.exe 0x007f9380 ?EmptyAV@exe_af@@YAXXZ size=1
void EmptyAV() {
}

// FUNCTION: SpinTires.exe 0x007f9390 ?EmptyAW@exe_af@@YAXXZ size=1
void EmptyAW() {
}

// FUNCTION: SpinTires.exe 0x007f93a0 ?EmptyAX@exe_af@@YAXXZ size=1
void EmptyAX() {
}

// FUNCTION: SpinTires.exe 0x007f93b0 ?EmptyAY@exe_af@@YAXXZ size=1
void EmptyAY() {
}

// FUNCTION: SpinTires.exe 0x007fb050 ?EmptyAZ@exe_af@@YAXXZ size=1
void EmptyAZ() {
}

// FUNCTION: SpinTires.exe 0x007fb070 ?EmptyBA@exe_af@@YAXXZ size=1
void EmptyBA() {
}

// FUNCTION: SpinTires.exe 0x007fb080 ?EmptyBB@exe_af@@YAXXZ size=1
void EmptyBB() {
}

// FUNCTION: SpinTires.exe 0x007e0060 ?GetA@IntAt00@exe_af@@QBEHXZ size=3
s32 IntAt00::GetA() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x007e9d90 ?GetB@IntAt00@exe_af@@QBEHXZ size=3
s32 IntAt00::GetB() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x007e9da0 ?GetC@IntAt00@exe_af@@QBEHXZ size=3
s32 IntAt00::GetC() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x007fb060 ?GetD@IntAt00@exe_af@@QBEHXZ size=3
s32 IntAt00::GetD() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x007fd920 ?GetE@IntAt00@exe_af@@QBEHXZ size=3
s32 IntAt00::GetE() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x007fdc40 ?GetF@IntAt00@exe_af@@QBEHXZ size=3
s32 IntAt00::GetF() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x007fdc50 ?GetG@IntAt00@exe_af@@QBEHXZ size=3
s32 IntAt00::GetG() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x007e10c0 ?GetA@IntAt04@exe_af@@QBEHXZ size=4
s32 IntAt04::GetA() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x007e1690 ?GetB@IntAt04@exe_af@@QBEHXZ size=4
s32 IntAt04::GetB() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x007e3a40 ?GetC@IntAt04@exe_af@@QBEHXZ size=4
s32 IntAt04::GetC() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x007e5e50 ?GetD@IntAt04@exe_af@@QBEHXZ size=4
s32 IntAt04::GetD() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x007ec0b0 ?GetE@IntAt04@exe_af@@QBEHXZ size=4
s32 IntAt04::GetE() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x007edfb0 ?GetF@IntAt04@exe_af@@QBEHXZ size=4
s32 IntAt04::GetF() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x007ef5e0 ?GetG@IntAt04@exe_af@@QBEHXZ size=4
s32 IntAt04::GetG() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x007f25c0 ?GetH@IntAt04@exe_af@@QBEHXZ size=4
s32 IntAt04::GetH() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x007fe520 ?GetI@IntAt04@exe_af@@QBEHXZ size=4
s32 IntAt04::GetI() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x007ff0b0 ?GetJ@IntAt04@exe_af@@QBEHXZ size=4
s32 IntAt04::GetJ() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x007f3650 ?GetA@IntAt18@exe_af@@QBEHXZ size=4
s32 IntAt18::GetA() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x007fb0c0 ?GetB@IntAt18@exe_af@@QBEHXZ size=4
s32 IntAt18::GetB() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x007fb0f0 ?GetA@IntAt0C@exe_af@@QBEHXZ size=4
s32 IntAt0C::GetA() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x007e9d00 ?GetA@SByteAt00@exe_af@@QBEHXZ size=4
int SByteAt00::GetA() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x007fe530 ?GetA@UByteAt00@exe_af@@QBEHXZ size=4
int UByteAt00::GetA() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x007fead0 ?GetA@UByteAt09@exe_af@@QBEHXZ size=5
int UByteAt09::GetA() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x007f62f0 ?GetA@FloatAt44@exe_af@@QBEMXZ size=4
float FloatAt44::GetA() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x007f5430 ?GetA@FloatAt12C@exe_af@@QBEMXZ size=7
float FloatAt12C::GetA() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x007f3bb0 ?GetA@FloatAt84@exe_af@@QBEMXZ size=7
float FloatAt84::GetA() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x007f3ba0 ?GetA@FloatAt88@exe_af@@QBEMXZ size=7
float FloatAt88::GetA() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x007f3660 ?GetA@FloatAtA0@exe_af@@QBEMXZ size=7
float FloatAtA0::GetA() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x007f6310 ?GetA@FloatAtC8@exe_af@@QBEMXZ size=7
float FloatAtC8::GetA() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x007f6300 ?GetA@FloatAtCC@exe_af@@QBEMXZ size=7
float FloatAtCC::GetA() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x007f6fb0 ?GetA@FloatAtD4@exe_af@@QBEMXZ size=7
float FloatAtD4::GetA() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x007f6fa0 ?GetA@FloatAtD8@exe_af@@QBEMXZ size=7
float FloatAtD8::GetA() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x007e8880 ?GetA@PtrAt44@exe_af@@QAEPAHXZ size=4
s32* PtrAt44::GetA() {
    return &m_value;
}

// FUNCTION: SpinTires.exe 0x007e8840 ?GetA@PtrAt12C@exe_af@@QAEPAHXZ size=7
s32* PtrAt12C::GetA() {
    return &m_value;
}

// FUNCTION: SpinTires.exe 0x007e1600 ?SelfA@SelfAt00@exe_af@@QAEPAU12@XZ size=3
SelfAt00* SelfAt00::SelfA() {
    return this;
}

// FUNCTION: SpinTires.exe 0x007ec060 ?SelfB@SelfAt00@exe_af@@QAEPAU12@XZ size=3
SelfAt00* SelfAt00::SelfB() {
    return this;
}

// FUNCTION: SpinTires.exe 0x007ef590 ?SelfC@SelfAt00@exe_af@@QAEPAU12@XZ size=3
SelfAt00* SelfAt00::SelfC() {
    return this;
}

// FUNCTION: SpinTires.exe 0x007f2570 ?SelfD@SelfAt00@exe_af@@QAEPAU12@XZ size=3
SelfAt00* SelfAt00::SelfD() {
    return this;
}

// FUNCTION: SpinTires.exe 0x007f9170 ?SelfE@SelfAt00@exe_af@@QAEPAU12@XZ size=3
SelfAt00* SelfAt00::SelfE() {
    return this;
}

// FUNCTION: SpinTires.exe 0x007f85c0 ?Arg2A@exe_af@@YAHHH@Z size=5
int Arg2A(int a, int b) {
    return b;
}

// FUNCTION: SpinTires.exe 0x007f85d0 ?Arg2B@exe_af@@YAHHH@Z size=5
int Arg2B(int a, int b) {
    return b;
}

// FUNCTION: SpinTires.exe 0x007f85e0 ?Arg2C@exe_af@@YAHHH@Z size=5
int Arg2C(int a, int b) {
    return b;
}

// FUNCTION: SpinTires.exe 0x007f85f0 ?Arg2D@exe_af@@YAHHH@Z size=5
int Arg2D(int a, int b) {
    return b;
}

// FUNCTION: SpinTires.exe 0x007f8600 ?Arg2E@exe_af@@YAHHH@Z size=5
int Arg2E(int a, int b) {
    return b;
}

// FUNCTION: SpinTires.exe 0x007f8610 ?Arg2F@exe_af@@YAHHH@Z size=5
int Arg2F(int a, int b) {
    return b;
}

// FUNCTION: SpinTires.exe 0x007f8630 ?Arg2G@exe_af@@YAHHH@Z size=5
int Arg2G(int a, int b) {
    return b;
}

// FUNCTION: SpinTires.exe 0x007f8640 ?Arg2H@exe_af@@YAHHH@Z size=5
int Arg2H(int a, int b) {
    return b;
}

// FUNCTION: SpinTires.exe 0x007f8650 ?Arg2I@exe_af@@YAHHH@Z size=5
int Arg2I(int a, int b) {
    return b;
}

// FUNCTION: SpinTires.exe 0x007f8660 ?Arg2J@exe_af@@YAHHH@Z size=5
int Arg2J(int a, int b) {
    return b;
}

// FUNCTION: SpinTires.exe 0x007f8670 ?Arg2K@exe_af@@YAHHH@Z size=5
int Arg2K(int a, int b) {
    return b;
}

// FUNCTION: SpinTires.exe 0x007f8680 ?Arg2L@exe_af@@YAHHH@Z size=5
int Arg2L(int a, int b) {
    return b;
}

// FUNCTION: SpinTires.exe 0x007f8690 ?Arg2M@exe_af@@YAHHH@Z size=5
int Arg2M(int a, int b) {
    return b;
}

// FUNCTION: SpinTires.exe 0x007f86a0 ?Arg2N@exe_af@@YAHHH@Z size=5
int Arg2N(int a, int b) {
    return b;
}

// FUNCTION: SpinTires.exe 0x007f86b0 ?Arg2O@exe_af@@YAHHH@Z size=5
int Arg2O(int a, int b) {
    return b;
}

// FUNCTION: SpinTires.exe 0x007f86c0 ?Arg2P@exe_af@@YAHHH@Z size=5
int Arg2P(int a, int b) {
    return b;
}

// FUNCTION: SpinTires.exe 0x007f9080 ?Arg2Q@exe_af@@YAHHH@Z size=5
int Arg2Q(int a, int b) {
    return b;
}

// FUNCTION: SpinTires.exe 0x007f90a0 ?Arg2R@exe_af@@YAHHH@Z size=5
int Arg2R(int a, int b) {
    return b;
}

// FUNCTION: SpinTires.exe 0x007f90b0 ?Arg2S@exe_af@@YAHHH@Z size=5
int Arg2S(int a, int b) {
    return b;
}

// FUNCTION: SpinTires.exe 0x007f9130 ?Arg2T@exe_af@@YAHHH@Z size=5
int Arg2T(int a, int b) {
    return b;
}

// FUNCTION: SpinTires.exe 0x007f9150 ?Arg2U@exe_af@@YAHHH@Z size=5
int Arg2U(int a, int b) {
    return b;
}

// FUNCTION: SpinTires.exe 0x007f9160 ?Arg2V@exe_af@@YAHHH@Z size=5
int Arg2V(int a, int b) {
    return b;
}

// FUNCTION: SpinTires.exe 0x007f8eb0 ?TakeA@ThisArg00@exe_af@@QAEPAU12@H@Z size=5
ThisArg00* ThisArg00::TakeA(int value) {
    return this;
}

// FUNCTION: SpinTires.exe 0x007f8ec0 ?TakeB@ThisArg00@exe_af@@QAEPAU12@H@Z size=5
ThisArg00* ThisArg00::TakeB(int value) {
    return this;
}

// FUNCTION: SpinTires.exe 0x007f8ed0 ?TakeC@ThisArg00@exe_af@@QAEPAU12@H@Z size=5
ThisArg00* ThisArg00::TakeC(int value) {
    return this;
}

// FUNCTION: SpinTires.exe 0x007f8ee0 ?TakeD@ThisArg00@exe_af@@QAEPAU12@H@Z size=5
ThisArg00* ThisArg00::TakeD(int value) {
    return this;
}

// FUNCTION: SpinTires.exe 0x007f9090 ?TakeE@ThisArg00@exe_af@@QAEPAU12@H@Z size=5
ThisArg00* ThisArg00::TakeE(int value) {
    return this;
}

// FUNCTION: SpinTires.exe 0x007f9140 ?TakeF@ThisArg00@exe_af@@QAEPAU12@H@Z size=5
ThisArg00* ThisArg00::TakeF(int value) {
    return this;
}

// FUNCTION: SpinTires.exe 0x007f9190 ?TakeG@ThisArg00@exe_af@@QAEPAU12@H@Z size=5
ThisArg00* ThisArg00::TakeG(int value) {
    return this;
}

// FUNCTION: SpinTires.exe 0x007f91a0 ?TakeH@ThisArg00@exe_af@@QAEPAU12@H@Z size=5
ThisArg00* ThisArg00::TakeH(int value) {
    return this;
}

// FUNCTION: SpinTires.exe 0x007f91b0 ?TakeI@ThisArg00@exe_af@@QAEPAU12@H@Z size=5
ThisArg00* ThisArg00::TakeI(int value) {
    return this;
}

// FUNCTION: SpinTires.exe 0x007f91c0 ?TakeJ@ThisArg00@exe_af@@QAEPAU12@H@Z size=5
ThisArg00* ThisArg00::TakeJ(int value) {
    return this;
}

// FUNCTION: SpinTires.exe 0x007f91d0 ?TakeK@ThisArg00@exe_af@@QAEPAU12@H@Z size=5
ThisArg00* ThisArg00::TakeK(int value) {
    return this;
}

// FUNCTION: SpinTires.exe 0x007f91e0 ?TakeL@ThisArg00@exe_af@@QAEPAU12@H@Z size=5
ThisArg00* ThisArg00::TakeL(int value) {
    return this;
}

// FUNCTION: SpinTires.exe 0x007f9630 ?TakeM@ThisArg00@exe_af@@QAEPAU12@H@Z size=5
ThisArg00* ThisArg00::TakeM(int value) {
    return this;
}

// FUNCTION: SpinTires.exe 0x007f9640 ?TakeN@ThisArg00@exe_af@@QAEPAU12@H@Z size=5
ThisArg00* ThisArg00::TakeN(int value) {
    return this;
}

// FUNCTION: SpinTires.exe 0x007f9650 ?TakeO@ThisArg00@exe_af@@QAEPAU12@H@Z size=5
ThisArg00* ThisArg00::TakeO(int value) {
    return this;
}

// FUNCTION: SpinTires.exe 0x007f9660 ?TakeP@ThisArg00@exe_af@@QAEPAU12@H@Z size=5
ThisArg00* ThisArg00::TakeP(int value) {
    return this;
}

// FUNCTION: SpinTires.exe 0x007f9ac0 ?TakeQ@ThisArg00@exe_af@@QAEPAU12@H@Z size=5
ThisArg00* ThisArg00::TakeQ(int value) {
    return this;
}

// FUNCTION: SpinTires.exe 0x007f9ad0 ?TakeR@ThisArg00@exe_af@@QAEPAU12@H@Z size=5
ThisArg00* ThisArg00::TakeR(int value) {
    return this;
}

// FUNCTION: SpinTires.exe 0x007f9ae0 ?TakeS@ThisArg00@exe_af@@QAEPAU12@H@Z size=5
ThisArg00* ThisArg00::TakeS(int value) {
    return this;
}

// FUNCTION: SpinTires.exe 0x007f9af0 ?TakeT@ThisArg00@exe_af@@QAEPAU12@H@Z size=5
ThisArg00* ThisArg00::TakeT(int value) {
    return this;
}

// FUNCTION: SpinTires.exe 0x007f9b00 ?TakeU@ThisArg00@exe_af@@QAEPAU12@H@Z size=5
ThisArg00* ThisArg00::TakeU(int value) {
    return this;
}

// FUNCTION: SpinTires.exe 0x007f9b10 ?TakeV@ThisArg00@exe_af@@QAEPAU12@H@Z size=5
ThisArg00* ThisArg00::TakeV(int value) {
    return this;
}

// FUNCTION: SpinTires.exe 0x007fc170 ?TakeW@ThisArg00@exe_af@@QAEPAU12@H@Z size=5
ThisArg00* ThisArg00::TakeW(int value) {
    return this;
}

// FUNCTION: SpinTires.exe 0x007f9960 ?Ret12A@exe_af@@YGXHHH@Z size=3
void __stdcall Ret12A(int a, int b, int c) {
}

// FUNCTION: SpinTires.exe 0x007fcce0 ?Ret4A@exe_af@@YGXH@Z size=3
void __stdcall Ret4A(int a) {
}

// FUNCTION: SpinTires.exe 0x007f86d0 ?CallA@exe_af@@YAXPAUVCall@1@@Z size=13
void CallA(VCall* object) {
    object->Method(0);
}

// FUNCTION: SpinTires.exe 0x007f8720 ?CallB@exe_af@@YAXPAUVCall@1@@Z size=13
void CallB(VCall* object) {
    object->Method(0);
}

// FUNCTION: SpinTires.exe 0x007f8750 ?CallC@exe_af@@YAXPAUVCall@1@@Z size=13
void CallC(VCall* object) {
    object->Method(0);
}

// FUNCTION: SpinTires.exe 0x007f8770 ?CallD@exe_af@@YAXPAUVCall@1@@Z size=13
void CallD(VCall* object) {
    object->Method(0);
}

// FUNCTION: SpinTires.exe 0x007f87b0 ?CallE@exe_af@@YAXPAUVCall@1@@Z size=13
void CallE(VCall* object) {
    object->Method(0);
}

// FUNCTION: SpinTires.exe 0x007f8860 ?CallF@exe_af@@YAXPAUVCall@1@@Z size=13
void CallF(VCall* object) {
    object->Method(0);
}

// FUNCTION: SpinTires.exe 0x007f8880 ?CallG@exe_af@@YAXPAUVCall@1@@Z size=13
void CallG(VCall* object) {
    object->Method(0);
}

// FUNCTION: SpinTires.exe 0x007f88a0 ?CallH@exe_af@@YAXPAUVCall@1@@Z size=13
void CallH(VCall* object) {
    object->Method(0);
}

// FUNCTION: SpinTires.exe 0x007f88d0 ?CallI@exe_af@@YAXPAUVCall@1@@Z size=13
void CallI(VCall* object) {
    object->Method(0);
}

// FUNCTION: SpinTires.exe 0x007f88f0 ?CallJ@exe_af@@YAXPAUVCall@1@@Z size=13
void CallJ(VCall* object) {
    object->Method(0);
}

// FUNCTION: SpinTires.exe 0x007f8940 ?CallK@exe_af@@YAXPAUVCall@1@@Z size=13
void CallK(VCall* object) {
    object->Method(0);
}

// FUNCTION: SpinTires.exe 0x007f8990 ?CallL@exe_af@@YAXPAUVCall@1@@Z size=13
void CallL(VCall* object) {
    object->Method(0);
}

// FUNCTION: SpinTires.exe 0x007f89e0 ?CallM@exe_af@@YAXPAUVCall@1@@Z size=13
void CallM(VCall* object) {
    object->Method(0);
}

// FUNCTION: SpinTires.exe 0x007f8a00 ?CallN@exe_af@@YAXPAUVCall@1@@Z size=13
void CallN(VCall* object) {
    object->Method(0);
}

// FUNCTION: SpinTires.exe 0x007f8a20 ?CallO@exe_af@@YAXPAUVCall@1@@Z size=13
void CallO(VCall* object) {
    object->Method(0);
}

// FUNCTION: SpinTires.exe 0x007f8a70 ?CallP@exe_af@@YAXPAUVCall@1@@Z size=13
void CallP(VCall* object) {
    object->Method(0);
}

// FUNCTION: SpinTires.exe 0x007f8a90 ?CallQ@exe_af@@YAXPAUVCall@1@@Z size=13
void CallQ(VCall* object) {
    object->Method(0);
}

// FUNCTION: SpinTires.exe 0x007f8ab0 ?CallR@exe_af@@YAXPAUVCall@1@@Z size=13
void CallR(VCall* object) {
    object->Method(0);
}

// FUNCTION: SpinTires.exe 0x007f8b00 ?CallS@exe_af@@YAXPAUVCall@1@@Z size=13
void CallS(VCall* object) {
    object->Method(0);
}

// FUNCTION: SpinTires.exe 0x007f8b40 ?CallT@exe_af@@YAXPAUVCall@1@@Z size=13
void CallT(VCall* object) {
    object->Method(0);
}

// FUNCTION: SpinTires.exe 0x007e5240 ?Add34A@exe_af@@YGHH@Z size=10
int __stdcall Add34A(int value) {
    return value + 0x34;
}

// FUNCTION: SpinTires.exe 0x007e53f0 ?Add28A@exe_af@@YGHH@Z size=10
int __stdcall Add28A(int value) {
    return value + 0x28;
}

// FUNCTION: SpinTires.exe 0x007e8850 ?InitA@StoreAt00@exe_af@@QAEXXZ size=7
void StoreAt00::InitA() {
    m_value = 0x00C0B0E8;
}

// FUNCTION: SpinTires.exe 0x007e88c0 ?InitB@StoreAt00@exe_af@@QAEXXZ size=7
void StoreAt00::InitB() {
    m_value = 0x00C0B0E8;
}

// FUNCTION: SpinTires.exe 0x007edce0 ?InitC@StoreAt00@exe_af@@QAEXXZ size=7
void StoreAt00::InitC() {
    m_value = 0x00C0B3DC;
}

// FUNCTION: SpinTires.exe 0x007edee0 ?InitD@StoreAt00@exe_af@@QAEXXZ size=7
void StoreAt00::InitD() {
    m_value = 0x00BECE58;
}

// FUNCTION: SpinTires.exe 0x007f2670 ?InitE@StoreAt00@exe_af@@QAEXXZ size=7
void StoreAt00::InitE() {
    m_value = 0x00BECE58;
}

// FUNCTION: SpinTires.exe 0x007f8fe0 ?InitF@StoreAt00@exe_af@@QAEXXZ size=7
void StoreAt00::InitF() {
    m_value = 0x00BECE58;
}

// FUNCTION: SpinTires.exe 0x007f9010 ?InitG@StoreAt00@exe_af@@QAEXXZ size=7
void StoreAt00::InitG() {
    m_value = 0x00BECE58;
}

// FUNCTION: SpinTires.exe 0x007f9030 ?InitH@StoreAt00@exe_af@@QAEXXZ size=7
void StoreAt00::InitH() {
    m_value = 0x00BECE58;
}

// FUNCTION: SpinTires.exe 0x007f9050 ?InitI@StoreAt00@exe_af@@QAEXXZ size=7
void StoreAt00::InitI() {
    m_value = 0x00BECE58;
}

// FUNCTION: SpinTires.exe 0x007f9070 ?InitJ@StoreAt00@exe_af@@QAEXXZ size=7
void StoreAt00::InitJ() {
    m_value = 0x00BECE58;
}

// FUNCTION: SpinTires.exe 0x007f90d0 ?InitK@StoreAt00@exe_af@@QAEXXZ size=7
void StoreAt00::InitK() {
    m_value = 0x00BECE58;
}

// FUNCTION: SpinTires.exe 0x007f90e0 ?InitL@StoreAt00@exe_af@@QAEXXZ size=7
void StoreAt00::InitL() {
    m_value = 0x00BECE58;
}

// FUNCTION: SpinTires.exe 0x007f9100 ?InitM@StoreAt00@exe_af@@QAEXXZ size=7
void StoreAt00::InitM() {
    m_value = 0x00BECE58;
}

// FUNCTION: SpinTires.exe 0x007f9120 ?InitN@StoreAt00@exe_af@@QAEXXZ size=7
void StoreAt00::InitN() {
    m_value = 0x00BECE58;
}

// FUNCTION: SpinTires.exe 0x007f9400 ?InitO@StoreAt00@exe_af@@QAEXXZ size=7
void StoreAt00::InitO() {
    m_value = 0x00BECE58;
}

// FUNCTION: SpinTires.exe 0x007f9450 ?InitP@StoreAt00@exe_af@@QAEXXZ size=7
void StoreAt00::InitP() {
    m_value = 0x00BECE58;
}

// FUNCTION: SpinTires.exe 0x007f94e0 ?InitQ@StoreAt00@exe_af@@QAEXXZ size=7
void StoreAt00::InitQ() {
    m_value = 0x00BECE58;
}

// FUNCTION: SpinTires.exe 0x007f9530 ?InitR@StoreAt00@exe_af@@QAEXXZ size=7
void StoreAt00::InitR() {
    m_value = 0x00BECE58;
}

// FUNCTION: SpinTires.exe 0x007f9580 ?InitS@StoreAt00@exe_af@@QAEXXZ size=7
void StoreAt00::InitS() {
    m_value = 0x00BECE58;
}

// FUNCTION: SpinTires.exe 0x007e0070 ?ConstA@exe_af@@YAHXZ size=6
int ConstA() {
    return 0x00BF53F0;
}

// FUNCTION: SpinTires.exe 0x007e15e0 ?ConstB@exe_af@@YAHXZ size=6
int ConstB() {
    return 0x00C09E04;
}

// FUNCTION: SpinTires.exe 0x007e2a90 ?ConstC@exe_af@@YAHXZ size=6
int ConstC() {
    return 0x00BF53E0;
}

// FUNCTION: SpinTires.exe 0x007e39f0 ?ConstD@exe_af@@YAHXZ size=6
int ConstD() {
    return 0x00C0AB88;
}

// FUNCTION: SpinTires.exe 0x007e48d0 ?ConstE@exe_af@@YAHXZ size=6
int ConstE() {
    return 0x00C0AC38;
}

// FUNCTION: SpinTires.exe 0x007e5110 ?ConstF@exe_af@@YAHXZ size=6
int ConstF() {
    return 0x00C0ACDC;
}

// FUNCTION: SpinTires.exe 0x007e51f0 ?ConstG@exe_af@@YAHXZ size=6
int ConstG() {
    return 0x00C0AD68;
}

// FUNCTION: SpinTires.exe 0x007e53a0 ?ConstH@exe_af@@YAHXZ size=6
int ConstH() {
    return 0x00C0ADD8;
}

// FUNCTION: SpinTires.exe 0x007e5550 ?ConstI@exe_af@@YAHXZ size=6
int ConstI() {
    return 0x00C0AE44;
}

// FUNCTION: SpinTires.exe 0x007e62a0 ?ConstJ@exe_af@@YAHXZ size=6
int ConstJ() {
    return 0x00C09E10;
}

// FUNCTION: SpinTires.exe 0x007e6e80 ?ConstK@exe_af@@YAHXZ size=6
int ConstK() {
    return 0x00C0AF48;
}

// FUNCTION: SpinTires.exe 0x007e76a0 ?ConstL@exe_af@@YAHXZ size=6
int ConstL() {
    return 0x00C0B00C;
}

// FUNCTION: SpinTires.exe 0x007e8180 ?ConstM@exe_af@@YAHXZ size=6
int ConstM() {
    return 0x00BF0B1C;
}

// FUNCTION: SpinTires.exe 0x007f86e0 ?ConstN@exe_af@@YAHXZ size=6
int ConstN() {
    return 0x00CC6AE4;
}

// FUNCTION: SpinTires.exe 0x007f86f0 ?ConstO@exe_af@@YAHXZ size=6
int ConstO() {
    return 0x00CC6B2C;
}

// FUNCTION: SpinTires.exe 0x007f8710 ?ConstP@exe_af@@YAHXZ size=6
int ConstP() {
    return 0x00CC6B5C;
}

// FUNCTION: SpinTires.exe 0x007f8730 ?ConstQ@exe_af@@YAHXZ size=6
int ConstQ() {
    return 0x00CC6B8C;
}

// FUNCTION: SpinTires.exe 0x007f8740 ?ConstR@exe_af@@YAHXZ size=6
int ConstR() {
    return 0x00CC6BD4;
}

// FUNCTION: SpinTires.exe 0x007f8760 ?ConstS@exe_af@@YAHXZ size=6
int ConstS() {
    return 0x00CC6C04;
}

// FUNCTION: SpinTires.exe 0x007f8780 ?ConstT@exe_af@@YAHXZ size=6
int ConstT() {
    return 0x00CC6C4C;
}

// FUNCTION: SpinTires.exe 0x007f8790 ?ConstU@exe_af@@YAHXZ size=6
int ConstU() {
    return 0x00CC6C94;
}

// FUNCTION: SpinTires.exe 0x007f87a0 ?ConstV@exe_af@@YAHXZ size=6
int ConstV() {
    return 0x00CC6CC4;
}

// FUNCTION: SpinTires.exe 0x007f87c0 ?ConstW@exe_af@@YAHXZ size=6
int ConstW() {
    return 0x00CC6CF4;
}

// FUNCTION: SpinTires.exe 0x007f87d0 ?ConstX@exe_af@@YAHXZ size=6
int ConstX() {
    return 0x00CC6D3C;
}

// FUNCTION: SpinTires.exe 0x007f87f0 ?ConstY@exe_af@@YAHXZ size=6
int ConstY() {
    return 0x00CC6D6C;
}

// FUNCTION: SpinTires.exe 0x007f8810 ?ConstZ@exe_af@@YAHXZ size=6
int ConstZ() {
    return 0x00CC6D9C;
}

// FUNCTION: SpinTires.exe 0x007f8830 ?ConstAA@exe_af@@YAHXZ size=6
int ConstAA() {
    return 0x00CC6DCC;
}

// FUNCTION: SpinTires.exe 0x007f8850 ?ConstAB@exe_af@@YAHXZ size=6
int ConstAB() {
    return 0x00CC6DFC;
}

// FUNCTION: SpinTires.exe 0x007f8870 ?ConstAC@exe_af@@YAHXZ size=6
int ConstAC() {
    return 0x00CC6E2C;
}

// FUNCTION: SpinTires.exe 0x007f8890 ?ConstAD@exe_af@@YAHXZ size=6
int ConstAD() {
    return 0x00CC6E74;
}

// FUNCTION: SpinTires.exe 0x007f88b0 ?ConstAE@exe_af@@YAHXZ size=6
int ConstAE() {
    return 0x00CC6EBC;
}

// FUNCTION: SpinTires.exe 0x007f88c0 ?ConstAF@exe_af@@YAHXZ size=6
int ConstAF() {
    return 0x00CC6F04;
}

// FUNCTION: SpinTires.exe 0x007f88e0 ?ConstAG@exe_af@@YAHXZ size=6
int ConstAG() {
    return 0x00CC6F34;
}

// FUNCTION: SpinTires.exe 0x007f8900 ?ConstAH@exe_af@@YAHXZ size=6
int ConstAH() {
    return 0x00CC6F7C;
}

// FUNCTION: SpinTires.exe 0x007f8910 ?ConstAI@exe_af@@YAHXZ size=6
int ConstAI() {
    return 0x00CC6FC4;
}

// FUNCTION: SpinTires.exe 0x007f8930 ?ConstAJ@exe_af@@YAHXZ size=6
int ConstAJ() {
    return 0x00CC6FF4;
}

// FUNCTION: SpinTires.exe 0x007f8950 ?ConstAK@exe_af@@YAHXZ size=6
int ConstAK() {
    return 0x00CC7024;
}

// FUNCTION: SpinTires.exe 0x007f8970 ?ConstAL@exe_af@@YAHXZ size=6
int ConstAL() {
    return 0x00CC706C;
}

// FUNCTION: SpinTires.exe 0x007f8980 ?ConstAM@exe_af@@YAHXZ size=6
int ConstAM() {
    return 0x00CC709C;
}

// FUNCTION: SpinTires.exe 0x007f89a0 ?ConstAN@exe_af@@YAHXZ size=6
int ConstAN() {
    return 0x00CC70CC;
}

// FUNCTION: SpinTires.exe 0x007f89b0 ?ConstAO@exe_af@@YAHXZ size=6
int ConstAO() {
    return 0x00CC7114;
}

// FUNCTION: SpinTires.exe 0x007f89d0 ?ConstAP@exe_af@@YAHXZ size=6
int ConstAP() {
    return 0x00CC7144;
}

// FUNCTION: SpinTires.exe 0x007f89f0 ?ConstAQ@exe_af@@YAHXZ size=6
int ConstAQ() {
    return 0x00CC7174;
}

// FUNCTION: SpinTires.exe 0x007f8a10 ?ConstAR@exe_af@@YAHXZ size=6
int ConstAR() {
    return 0x00CC71BC;
}

// FUNCTION: SpinTires.exe 0x007f8a30 ?ConstAS@exe_af@@YAHXZ size=6
int ConstAS() {
    return 0x00CC7204;
}

// FUNCTION: SpinTires.exe 0x007f8a40 ?ConstAT@exe_af@@YAHXZ size=6
int ConstAT() {
    return 0x00CC724C;
}

// FUNCTION: SpinTires.exe 0x007f8a60 ?ConstAU@exe_af@@YAHXZ size=6
int ConstAU() {
    return 0x00CC727C;
}

// FUNCTION: SpinTires.exe 0x007f8a80 ?ConstAV@exe_af@@YAHXZ size=6
int ConstAV() {
    return 0x00CC72AC;
}

// FUNCTION: SpinTires.exe 0x007f8aa0 ?ConstAW@exe_af@@YAHXZ size=6
int ConstAW() {
    return 0x00CC72F4;
}

// FUNCTION: SpinTires.exe 0x007f8ac0 ?ConstAX@exe_af@@YAHXZ size=6
int ConstAX() {
    return 0x00CC733C;
}

// FUNCTION: SpinTires.exe 0x007f8ad0 ?ConstAY@exe_af@@YAHXZ size=6
int ConstAY() {
    return 0x00CC7384;
}

// FUNCTION: SpinTires.exe 0x007f8af0 ?ConstAZ@exe_af@@YAHXZ size=6
int ConstAZ() {
    return 0x00CC73B4;
}

// FUNCTION: SpinTires.exe 0x007f8b10 ?ConstBA@exe_af@@YAHXZ size=6
int ConstBA() {
    return 0x00CC73E4;
}

// FUNCTION: SpinTires.exe 0x007f8b30 ?ConstBB@exe_af@@YAHXZ size=6
int ConstBB() {
    return 0x00CC742C;
}

// FUNCTION: SpinTires.exe 0x007f8b50 ?ConstBC@exe_af@@YAHXZ size=6
int ConstBC() {
    return 0x00CC745C;
}

// FUNCTION: SpinTires.exe 0x007f8b70 ?ConstBD@exe_af@@YAHXZ size=6
int ConstBD() {
    return 0x00C0DA24;
}

// FUNCTION: SpinTires.exe 0x007f8b90 ?ConstBE@exe_af@@YAHXZ size=6
int ConstBE() {
    return 0x00C0DA3C;
}

// FUNCTION: SpinTires.exe 0x007f8bb0 ?ConstBF@exe_af@@YAHXZ size=6
int ConstBF() {
    return 0x00C0DA4C;
}

// FUNCTION: SpinTires.exe 0x007f8bd0 ?ConstBG@exe_af@@YAHXZ size=6
int ConstBG() {
    return 0x00C0DA6C;
}

// FUNCTION: SpinTires.exe 0x007f8c10 ?ConstBH@exe_af@@YAHXZ size=6
int ConstBH() {
    return 0x00C0DA7C;
}

// FUNCTION: SpinTires.exe 0x007f8c40 ?ConstBI@exe_af@@YAHXZ size=6
int ConstBI() {
    return 0x00C0DA9C;
}

// FUNCTION: SpinTires.exe 0x007f8c90 ?ConstBJ@exe_af@@YAHXZ size=6
int ConstBJ() {
    return 0x00C0DADC;
}

// FUNCTION: SpinTires.exe 0x007f8cb0 ?ConstBK@exe_af@@YAHXZ size=6
int ConstBK() {
    return 0x00C0DB20;
}

// FUNCTION: SpinTires.exe 0x007f8cd0 ?ConstBL@exe_af@@YAHXZ size=6
int ConstBL() {
    return 0x00C0DB74;
}

// FUNCTION: SpinTires.exe 0x007f8cf0 ?ConstBM@exe_af@@YAHXZ size=6
int ConstBM() {
    return 0x00C0DBA0;
}

// FUNCTION: SpinTires.exe 0x007f8d10 ?ConstBN@exe_af@@YAHXZ size=6
int ConstBN() {
    return 0x00C0DBBC;
}

// FUNCTION: SpinTires.exe 0x007f8d30 ?ConstBO@exe_af@@YAHXZ size=6
int ConstBO() {
    return 0x00C0DB30;
}

// FUNCTION: SpinTires.exe 0x007f8d50 ?ConstBP@exe_af@@YAHXZ size=6
int ConstBP() {
    return 0x00C0DBE8;
}

// FUNCTION: SpinTires.exe 0x007f8d70 ?ConstBQ@exe_af@@YAHXZ size=6
int ConstBQ() {
    return 0x00C0DBFC;
}

// FUNCTION: SpinTires.exe 0x007f8dc0 ?ConstBR@exe_af@@YAHXZ size=6
int ConstBR() {
    return 0x00C0DC24;
}

// FUNCTION: SpinTires.exe 0x007f8de0 ?ConstBS@exe_af@@YAHXZ size=6
int ConstBS() {
    return 0x00C0DCF4;
}

// FUNCTION: SpinTires.exe 0x007f8e00 ?ConstBT@exe_af@@YAHXZ size=6
int ConstBT() {
    return 0x00C0DC70;
}

// FUNCTION: SpinTires.exe 0x007f8e20 ?ConstBU@exe_af@@YAHXZ size=6
int ConstBU() {
    return 0x00C0DC7C;
}

// FUNCTION: SpinTires.exe 0x007f8e40 ?ConstBV@exe_af@@YAHXZ size=6
int ConstBV() {
    return 0x00C0DCA0;
}

// FUNCTION: SpinTires.exe 0x007e1450 ?GlobalA@exe_af@@YAHXZ size=6
int GlobalA() {
    return *reinterpret_cast<int*>(0x00CC6A90);
}

// FUNCTION: SpinTires.exe 0x007e15f0 ?GlobalB@exe_af@@YAHXZ size=6
int GlobalB() {
    return *reinterpret_cast<int*>(0x00CC6A9C);
}

// FUNCTION: SpinTires.exe 0x007e2620 ?GlobalC@exe_af@@YAHXZ size=6
int GlobalC() {
    return *reinterpret_cast<int*>(0x00CC6AA0);
}

// FUNCTION: SpinTires.exe 0x007e2de0 ?GlobalD@exe_af@@YAHXZ size=6
int GlobalD() {
    return *reinterpret_cast<int*>(0x00CC6AA8);
}

// FUNCTION: SpinTires.exe 0x007e3e20 ?GlobalE@exe_af@@YAHXZ size=6
int GlobalE() {
    return *reinterpret_cast<int*>(0x00CC6AAC);
}

// FUNCTION: SpinTires.exe 0x007e3ef0 ?GlobalF@exe_af@@YAHXZ size=6
int GlobalF() {
    return *reinterpret_cast<int*>(0x00CC6AB0);
}

// FUNCTION: SpinTires.exe 0x007e4b60 ?GlobalG@exe_af@@YAHXZ size=6
int GlobalG() {
    return *reinterpret_cast<int*>(0x00CC6AB4);
}

// FUNCTION: SpinTires.exe 0x007e52b0 ?GlobalH@exe_af@@YAHXZ size=6
int GlobalH() {
    return *reinterpret_cast<int*>(0x00CC6AB8);
}

// FUNCTION: SpinTires.exe 0x007e5460 ?GlobalI@exe_af@@YAHXZ size=6
int GlobalI() {
    return *reinterpret_cast<int*>(0x00CC6ABC);
}

// FUNCTION: SpinTires.exe 0x007e6110 ?GlobalJ@exe_af@@YAHXZ size=6
int GlobalJ() {
    return *reinterpret_cast<int*>(0x00CC6AC0);
}

// FUNCTION: SpinTires.exe 0x007e6dd0 ?GlobalK@exe_af@@YAHXZ size=6
int GlobalK() {
    return *reinterpret_cast<int*>(0x00CC6ACC);
}

// FUNCTION: SpinTires.exe 0x007e75e0 ?GlobalL@exe_af@@YAHXZ size=6
int GlobalL() {
    return *reinterpret_cast<int*>(0x00CC6AD0);
}

// FUNCTION: SpinTires.exe 0x007e80d0 ?GlobalM@exe_af@@YAHXZ size=6
int GlobalM() {
    return *reinterpret_cast<int*>(0x00CC6AD4);
}

// FUNCTION: SpinTires.exe 0x007e8730 ?GlobalN@exe_af@@YAHXZ size=6
int GlobalN() {
    return *reinterpret_cast<int*>(0x00CC6AD8);
}

// FUNCTION: SpinTires.exe 0x007f2560 ?GlobalO@exe_af@@YAHXZ size=6
int GlobalO() {
    return *reinterpret_cast<int*>(0x00CC6AE0);
}

// FUNCTION: SpinTires.exe 0x007f9320 ?CallA@VTable5@exe_af@@QAEHXZ size=7
int VTable5::CallA() {
    typedef int (__thiscall *Fn)(VTable5*);
    void** const vt = *reinterpret_cast<void***>(this);
    Fn fn = (Fn)vt[4];
    return fn(this);
}

// FUNCTION: SpinTires.exe 0x007eeb20 ?CallA@VCallArg@exe_af@@QAEXH@Z size=17
void VCallArg::CallA(int x) {
    M3(&x, 4);
}

// FUNCTION: SpinTires.exe 0x007eeb40 ?CallB@VCallArg@exe_af@@QAEXH@Z size=17
void VCallArg::CallB(int x) {
    M3(&x, 4);
}

// FUNCTION: SpinTires.exe 0x007e1130 ?F4A@VCallMul@exe_af@@QAEXHH@Z size=19
void VCallMul::F4A(int a, int b) {
    M4(a, b * 4);
}

// FUNCTION: SpinTires.exe 0x007e17c0 ?F4B@VCallMul@exe_af@@QAEXHH@Z size=19
void VCallMul::F4B(int a, int b) {
    M4(a, b * 4);
}

// FUNCTION: SpinTires.exe 0x007e17e0 ?F4C@VCallMul@exe_af@@QAEXHH@Z size=19
void VCallMul::F4C(int a, int b) {
    M4(a, b * 4);
}

// FUNCTION: SpinTires.exe 0x007e5ec0 ?F4D@VCallMul@exe_af@@QAEXHH@Z size=19
void VCallMul::F4D(int a, int b) {
    M4(a, b * 4);
}

// FUNCTION: SpinTires.exe 0x007ee020 ?F4E@VCallMul@exe_af@@QAEXHH@Z size=19
void VCallMul::F4E(int a, int b) {
    M4(a, b * 4);
}

// FUNCTION: SpinTires.exe 0x007f9290 ?F4F@VCallMul@exe_af@@QAEXHH@Z size=19
void VCallMul::F4F(int a, int b) {
    M4(a, b * 4);
}

// FUNCTION: SpinTires.exe 0x007ef600 ?F8A@VCallMul@exe_af@@QAEXHH@Z size=21
void VCallMul::F8A(int a, int b) {
    M4(a, b * 8);
}

// FUNCTION: SpinTires.exe 0x007f2600 ?F8B@VCallMul@exe_af@@QAEXHH@Z size=21
void VCallMul::F8B(int a, int b) {
    M4(a, b * 8);
}

// FUNCTION: SpinTires.exe 0x007f8f30 ?F12A@VCallMul@exe_af@@QAEXHH@Z size=22
void VCallMul::F12A(int a, int b) {
    M4(a, b * 12);
}

// FUNCTION: SpinTires.exe 0x007f8f60 ?F12B@VCallMul@exe_af@@QAEXHH@Z size=22
void VCallMul::F12B(int a, int b) {
    M4(a, b * 12);
}

// FUNCTION: SpinTires.exe 0x007f8f90 ?F96A@VCallMul@exe_af@@QAEXHH@Z size=21
void VCallMul::F96A(int a, int b) {
    M4(a, b * 96);
}

// FUNCTION: SpinTires.exe 0x007fb0a0 ?F96B@VCallMul@exe_af@@QAEXHH@Z size=21
void VCallMul::F96B(int a, int b) {
    M4(a, b * 96);
}

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// FUNCTION: SpinTires.exe 0x007e14a0 ?Tls35A@exe_af@@YAXPAUTls35Arg@1@@Z size=35
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls35A(Tls35Arg* a) {
    Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
    b->m_holder->M2(a, a->m_word);
}

// FUNCTION: SpinTires.exe 0x007e2960 ?Tls35B@exe_af@@YAXPAUTls35Arg@1@@Z size=35
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls35B(Tls35Arg* a) {
    Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
    b->m_holder->M2(a, a->m_word);
}

// FUNCTION: SpinTires.exe 0x007e2e40 ?Tls35C@exe_af@@YAXPAUTls35Arg@1@@Z size=35
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls35C(Tls35Arg* a) {
    Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
    b->m_holder->M2(a, a->m_word);
}

// FUNCTION: SpinTires.exe 0x007e3e70 ?Tls35D@exe_af@@YAXPAUTls35Arg@1@@Z size=35
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls35D(Tls35Arg* a) {
    Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
    b->m_holder->M2(a, a->m_word);
}

// FUNCTION: SpinTires.exe 0x007e4aa0 ?Tls35E@exe_af@@YAXPAUTls35Arg@1@@Z size=35
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls35E(Tls35Arg* a) {
    Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
    b->m_holder->M2(a, a->m_word);
}

// FUNCTION: SpinTires.exe 0x007e5180 ?Tls35F@exe_af@@YAXPAUTls35Arg@1@@Z size=35
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls35F(Tls35Arg* a) {
    Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
    b->m_holder->M2(a, a->m_word);
}

// FUNCTION: SpinTires.exe 0x007e5330 ?Tls35G@exe_af@@YAXPAUTls35Arg@1@@Z size=35
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls35G(Tls35Arg* a) {
    Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
    b->m_holder->M2(a, a->m_word);
}

// FUNCTION: SpinTires.exe 0x007e54e0 ?Tls35H@exe_af@@YAXPAUTls35Arg@1@@Z size=35
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls35H(Tls35Arg* a) {
    Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
    b->m_holder->M2(a, a->m_word);
}

// FUNCTION: SpinTires.exe 0x007e6160 ?Tls35I@exe_af@@YAXPAUTls35Arg@1@@Z size=35
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls35I(Tls35Arg* a) {
    Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
    b->m_holder->M2(a, a->m_word);
}

// FUNCTION: SpinTires.exe 0x007e6e10 ?Tls35J@exe_af@@YAXPAUTls35Arg@1@@Z size=35
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls35J(Tls35Arg* a) {
    Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
    b->m_holder->M2(a, a->m_word);
}

// FUNCTION: SpinTires.exe 0x007e7630 ?Tls35K@exe_af@@YAXPAUTls35Arg@1@@Z size=35
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls35K(Tls35Arg* a) {
    Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
    b->m_holder->M2(a, a->m_word);
}

// FUNCTION: SpinTires.exe 0x007e8110 ?Tls35L@exe_af@@YAXPAUTls35Arg@1@@Z size=35
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls35L(Tls35Arg* a) {
    Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
    b->m_holder->M2(a, a->m_word);
}

// FUNCTION: SpinTires.exe 0x007e8770 ?Tls35M@exe_af@@YAXPAUTls35Arg@1@@Z size=35
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls35M(Tls35Arg* a) {
    Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
    b->m_holder->M2(a, a->m_word);
}

// FUNCTION: SpinTires.exe 0x007ede70 ?Tls35N@exe_af@@YAXPAUTls35Arg@1@@Z size=35
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls35N(Tls35Arg* a) {
    Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
    b->m_holder->M2(a, a->m_word);
}

// FUNCTION: SpinTires.exe 0x007ee050 ?Tls35O@exe_af@@YAXPAUTls35Arg@1@@Z size=35
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls35O(Tls35Arg* a) {
    Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
    b->m_holder->M2(a, a->m_word);
}

// FUNCTION: SpinTires.exe 0x007eea60 ?Tls35P@exe_af@@YAXPAUTls35Arg@1@@Z size=35
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls35P(Tls35Arg* a) {
    Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
    b->m_holder->M2(a, a->m_word);
}

// FUNCTION: SpinTires.exe 0x007ef860 ?Tls35Q@exe_af@@YAXPAUTls35Arg@1@@Z size=35
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls35Q(Tls35Arg* a) {
    Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
    b->m_holder->M2(a, a->m_word);
}

// FUNCTION: SpinTires.exe 0x007f0290 ?Tls35R@exe_af@@YAXPAUTls35Arg@1@@Z size=35
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls35R(Tls35Arg* a) {
    Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
    b->m_holder->M2(a, a->m_word);
}

// FUNCTION: SpinTires.exe 0x007f2680 ?Tls35S@exe_af@@YAXPAUTls35Arg@1@@Z size=35
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls35S(Tls35Arg* a) {
    Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
    b->m_holder->M2(a, a->m_word);
}

// FUNCTION: SpinTires.exe 0x007f2960 ?Tls35T@exe_af@@YAXPAUTls35Arg@1@@Z size=35
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls35T(Tls35Arg* a) {
    Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
    b->m_holder->M2(a, a->m_word);
}

// FUNCTION: SpinTires.exe 0x007f93d0 ?Tls35U@exe_af@@YAXPAUTls35Arg@1@@Z size=35
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls35U(Tls35Arg* a) {
    Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
    b->m_holder->M2(a, a->m_word);
}

// FUNCTION: SpinTires.exe 0x007f9420 ?Tls35V@exe_af@@YAXPAUTls35Arg@1@@Z size=35
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls35V(Tls35Arg* a) {
    Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
    b->m_holder->M2(a, a->m_word);
}

// FUNCTION: SpinTires.exe 0x007f94b0 ?Tls35W@exe_af@@YAXPAUTls35Arg@1@@Z size=35
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls35W(Tls35Arg* a) {
    Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
    b->m_holder->M2(a, a->m_word);
}

// FUNCTION: SpinTires.exe 0x007f9500 ?Tls35X@exe_af@@YAXPAUTls35Arg@1@@Z size=35
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls35X(Tls35Arg* a) {
    Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
    b->m_holder->M2(a, a->m_word);
}

// FUNCTION: SpinTires.exe 0x007f9550 ?Tls35Y@exe_af@@YAXPAUTls35Arg@1@@Z size=35
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls35Y(Tls35Arg* a) {
    Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
    b->m_holder->M2(a, a->m_word);
}

// FUNCTION: SpinTires.exe 0x007f95c0 ?Tls35Z@exe_af@@YAXPAUTls35Arg@1@@Z size=35
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls35Z(Tls35Arg* a) {
    Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
    b->m_holder->M2(a, a->m_word);
}

// FUNCTION: SpinTires.exe 0x007f96a0 ?Tls35AA@exe_af@@YAXPAUTls35Arg@1@@Z size=35
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls35AA(Tls35Arg* a) {
    Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
    b->m_holder->M2(a, a->m_word);
}

// FUNCTION: SpinTires.exe 0x007f9710 ?Tls35AB@exe_af@@YAXPAUTls35Arg@1@@Z size=35
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls35AB(Tls35Arg* a) {
    Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
    b->m_holder->M2(a, a->m_word);
}

// FUNCTION: SpinTires.exe 0x007f9780 ?Tls35AC@exe_af@@YAXPAUTls35Arg@1@@Z size=35
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls35AC(Tls35Arg* a) {
    Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
    b->m_holder->M2(a, a->m_word);
}

// FUNCTION: SpinTires.exe 0x007f97f0 ?Tls35AD@exe_af@@YAXPAUTls35Arg@1@@Z size=35
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls35AD(Tls35Arg* a) {
    Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
    b->m_holder->M2(a, a->m_word);
}

// FUNCTION: SpinTires.exe 0x007f9860 ?Tls35AE@exe_af@@YAXPAUTls35Arg@1@@Z size=35
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls35AE(Tls35Arg* a) {
    Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
    b->m_holder->M2(a, a->m_word);
}

// FUNCTION: SpinTires.exe 0x007f98d0 ?Tls35AF@exe_af@@YAXPAUTls35Arg@1@@Z size=35
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls35AF(Tls35Arg* a) {
    Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
    b->m_holder->M2(a, a->m_word);
}

// FUNCTION: SpinTires.exe 0x007f9970 ?Tls35AG@exe_af@@YAXPAUTls35Arg@1@@Z size=35
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls35AG(Tls35Arg* a) {
    Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
    b->m_holder->M2(a, a->m_word);
}

// FUNCTION: SpinTires.exe 0x007f99e0 ?Tls35AH@exe_af@@YAXPAUTls35Arg@1@@Z size=35
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls35AH(Tls35Arg* a) {
    Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
    b->m_holder->M2(a, a->m_word);
}

// FUNCTION: SpinTires.exe 0x007f9a50 ?Tls35AI@exe_af@@YAXPAUTls35Arg@1@@Z size=35
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls35AI(Tls35Arg* a) {
    Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
    b->m_holder->M2(a, a->m_word);
}

// FUNCTION: SpinTires.exe 0x007f9cc0 ?Tls35AJ@exe_af@@YAXPAUTls35Arg@1@@Z size=35
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls35AJ(Tls35Arg* a) {
    Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
    b->m_holder->M2(a, a->m_word);
}

// FUNCTION: SpinTires.exe 0x007fa420 ?Tls35AK@exe_af@@YAXPAUTls35Arg@1@@Z size=35
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls35AK(Tls35Arg* a) {
    Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
    b->m_holder->M2(a, a->m_word);
}

// FUNCTION: SpinTires.exe 0x007fa4b0 ?Tls35AL@exe_af@@YAXPAUTls35Arg@1@@Z size=35
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls35AL(Tls35Arg* a) {
    Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
    b->m_holder->M2(a, a->m_word);
}

// FUNCTION: SpinTires.exe 0x007fa530 ?Tls35AM@exe_af@@YAXPAUTls35Arg@1@@Z size=35
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls35AM(Tls35Arg* a) {
    Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
    b->m_holder->M2(a, a->m_word);
}

// FUNCTION: SpinTires.exe 0x007fa5c0 ?Tls35AN@exe_af@@YAXPAUTls35Arg@1@@Z size=35
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls35AN(Tls35Arg* a) {
    Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
    b->m_holder->M2(a, a->m_word);
}

// FUNCTION: SpinTires.exe 0x007fa650 ?Tls35AO@exe_af@@YAXPAUTls35Arg@1@@Z size=35
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls35AO(Tls35Arg* a) {
    Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
    b->m_holder->M2(a, a->m_word);
}

// FUNCTION: SpinTires.exe 0x007fa6e0 ?Tls35AP@exe_af@@YAXPAUTls35Arg@1@@Z size=35
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls35AP(Tls35Arg* a) {
    Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
    b->m_holder->M2(a, a->m_word);
}

// FUNCTION: SpinTires.exe 0x007fa760 ?Tls35AQ@exe_af@@YAXPAUTls35Arg@1@@Z size=35
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls35AQ(Tls35Arg* a) {
    Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
    b->m_holder->M2(a, a->m_word);
}

// FUNCTION: SpinTires.exe 0x007fa7f0 ?Tls35AR@exe_af@@YAXPAUTls35Arg@1@@Z size=35
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls35AR(Tls35Arg* a) {
    Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
    b->m_holder->M2(a, a->m_word);
}

// FUNCTION: SpinTires.exe 0x007fa8e0 ?Tls35AS@exe_af@@YAXPAUTls35Arg@1@@Z size=35
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls35AS(Tls35Arg* a) {
    Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
    b->m_holder->M2(a, a->m_word);
}

// FUNCTION: SpinTires.exe 0x007fa960 ?Tls35AT@exe_af@@YAXPAUTls35Arg@1@@Z size=35
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls35AT(Tls35Arg* a) {
    Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
    b->m_holder->M2(a, a->m_word);
}

// FUNCTION: SpinTires.exe 0x007faa70 ?Tls35AU@exe_af@@YAXPAUTls35Arg@1@@Z size=35
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls35AU(Tls35Arg* a) {
    Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
    b->m_holder->M2(a, a->m_word);
}

// FUNCTION: SpinTires.exe 0x007faaf0 ?Tls35AV@exe_af@@YAXPAUTls35Arg@1@@Z size=35
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls35AV(Tls35Arg* a) {
    Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
    b->m_holder->M2(a, a->m_word);
}

// FUNCTION: SpinTires.exe 0x007fab80 ?Tls35AW@exe_af@@YAXPAUTls35Arg@1@@Z size=35
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls35AW(Tls35Arg* a) {
    Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
    b->m_holder->M2(a, a->m_word);
}

// FUNCTION: SpinTires.exe 0x007fac80 ?Tls35AX@exe_af@@YAXPAUTls35Arg@1@@Z size=35
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls35AX(Tls35Arg* a) {
    Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
    b->m_holder->M2(a, a->m_word);
}

// FUNCTION: SpinTires.exe 0x007fade0 ?Tls35AY@exe_af@@YAXPAUTls35Arg@1@@Z size=35
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls35AY(Tls35Arg* a) {
    Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
    b->m_holder->M2(a, a->m_word);
}

// FUNCTION: SpinTires.exe 0x007e2670 ?Tls35AZ@exe_af@@YAXPAUTls35Arg@1@@Z size=35
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls35AZ(Tls35Arg* a) {
    Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
    b->m_holder->M2(a, a->m_word);
}

// FUNCTION: SpinTires.exe 0x007e1150 ?Tls34A@exe_af@@YAXI@Z size=34
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls34A(u32 p) {
    Tls34Block* b = (Tls34Block*)TlsGetValue(g_ExeAf_TlsIndex);
    u8* r = b->m_holder->m_vt->m_slot1(p);
    *(u16*)(r + 4) = (u16)p;
}

// FUNCTION: SpinTires.exe 0x007e1820 ?Tls34B@exe_af@@YAXI@Z size=34
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls34B(u32 p) {
    Tls34Block* b = (Tls34Block*)TlsGetValue(g_ExeAf_TlsIndex);
    u8* r = b->m_holder->m_vt->m_slot1(p);
    *(u16*)(r + 4) = (u16)p;
}

// FUNCTION: SpinTires.exe 0x007e1850 ?Tls34C@exe_af@@YAXI@Z size=34
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls34C(u32 p) {
    Tls34Block* b = (Tls34Block*)TlsGetValue(g_ExeAf_TlsIndex);
    u8* r = b->m_holder->m_vt->m_slot1(p);
    *(u16*)(r + 4) = (u16)p;
}

// FUNCTION: SpinTires.exe 0x007e2e10 ?Tls34D@exe_af@@YAXI@Z size=34
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls34D(u32 p) {
    Tls34Block* b = (Tls34Block*)TlsGetValue(g_ExeAf_TlsIndex);
    u8* r = b->m_holder->m_vt->m_slot1(p);
    *(u16*)(r + 4) = (u16)p;
}

// FUNCTION: SpinTires.exe 0x007e3b20 ?Tls34E@exe_af@@YAXI@Z size=34
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls34E(u32 p) {
    Tls34Block* b = (Tls34Block*)TlsGetValue(g_ExeAf_TlsIndex);
    u8* r = b->m_holder->m_vt->m_slot1(p);
    *(u16*)(r + 4) = (u16)p;
}

// FUNCTION: SpinTires.exe 0x007e4910 ?Tls34F@exe_af@@YAXI@Z size=34
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls34F(u32 p) {
    Tls34Block* b = (Tls34Block*)TlsGetValue(g_ExeAf_TlsIndex);
    u8* r = b->m_holder->m_vt->m_slot1(p);
    *(u16*)(r + 4) = (u16)p;
}

// FUNCTION: SpinTires.exe 0x007e5120 ?Tls34G@exe_af@@YAXI@Z size=34
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls34G(u32 p) {
    Tls34Block* b = (Tls34Block*)TlsGetValue(g_ExeAf_TlsIndex);
    u8* r = b->m_holder->m_vt->m_slot1(p);
    *(u16*)(r + 4) = (u16)p;
}

// FUNCTION: SpinTires.exe 0x007e5300 ?Tls34H@exe_af@@YAXI@Z size=34
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls34H(u32 p) {
    Tls34Block* b = (Tls34Block*)TlsGetValue(g_ExeAf_TlsIndex);
    u8* r = b->m_holder->m_vt->m_slot1(p);
    *(u16*)(r + 4) = (u16)p;
}

// FUNCTION: SpinTires.exe 0x007e54b0 ?Tls34I@exe_af@@YAXI@Z size=34
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls34I(u32 p) {
    Tls34Block* b = (Tls34Block*)TlsGetValue(g_ExeAf_TlsIndex);
    u8* r = b->m_holder->m_vt->m_slot1(p);
    *(u16*)(r + 4) = (u16)p;
}

// FUNCTION: SpinTires.exe 0x007e5ee0 ?Tls34J@exe_af@@YAXI@Z size=34
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls34J(u32 p) {
    Tls34Block* b = (Tls34Block*)TlsGetValue(g_ExeAf_TlsIndex);
    u8* r = b->m_holder->m_vt->m_slot1(p);
    *(u16*)(r + 4) = (u16)p;
}

// FUNCTION: SpinTires.exe 0x007e5f60 ?Tls34K@exe_af@@YAXI@Z size=34
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls34K(u32 p) {
    Tls34Block* b = (Tls34Block*)TlsGetValue(g_ExeAf_TlsIndex);
    u8* r = b->m_holder->m_vt->m_slot1(p);
    *(u16*)(r + 4) = (u16)p;
}

// FUNCTION: SpinTires.exe 0x007e6bd0 ?Tls34L@exe_af@@YAXI@Z size=34
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls34L(u32 p) {
    Tls34Block* b = (Tls34Block*)TlsGetValue(g_ExeAf_TlsIndex);
    u8* r = b->m_holder->m_vt->m_slot1(p);
    *(u16*)(r + 4) = (u16)p;
}

// FUNCTION: SpinTires.exe 0x007e6e90 ?Tls34M@exe_af@@YAXI@Z size=34
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls34M(u32 p) {
    Tls34Block* b = (Tls34Block*)TlsGetValue(g_ExeAf_TlsIndex);
    u8* r = b->m_holder->m_vt->m_slot1(p);
    *(u16*)(r + 4) = (u16)p;
}

// FUNCTION: SpinTires.exe 0x007e7f20 ?Tls34N@exe_af@@YAXI@Z size=34
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls34N(u32 p) {
    Tls34Block* b = (Tls34Block*)TlsGetValue(g_ExeAf_TlsIndex);
    u8* r = b->m_holder->m_vt->m_slot1(p);
    *(u16*)(r + 4) = (u16)p;
}

// FUNCTION: SpinTires.exe 0x007e8680 ?Tls34O@exe_af@@YAXI@Z size=34
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls34O(u32 p) {
    Tls34Block* b = (Tls34Block*)TlsGetValue(g_ExeAf_TlsIndex);
    u8* r = b->m_holder->m_vt->m_slot1(p);
    *(u16*)(r + 4) = (u16)p;
}

// FUNCTION: SpinTires.exe 0x007e9f50 ?Tls34P@exe_af@@YAXI@Z size=34
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls34P(u32 p) {
    Tls34Block* b = (Tls34Block*)TlsGetValue(g_ExeAf_TlsIndex);
    u8* r = b->m_holder->m_vt->m_slot1(p);
    *(u16*)(r + 4) = (u16)p;
}

// FUNCTION: SpinTires.exe 0x007ec190 ?Tls34Q@exe_af@@YAXI@Z size=34
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls34Q(u32 p) {
    Tls34Block* b = (Tls34Block*)TlsGetValue(g_ExeAf_TlsIndex);
    u8* r = b->m_holder->m_vt->m_slot1(p);
    *(u16*)(r + 4) = (u16)p;
}

// FUNCTION: SpinTires.exe 0x007ec1c0 ?Tls34R@exe_af@@YAXI@Z size=34
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls34R(u32 p) {
    Tls34Block* b = (Tls34Block*)TlsGetValue(g_ExeAf_TlsIndex);
    u8* r = b->m_holder->m_vt->m_slot1(p);
    *(u16*)(r + 4) = (u16)p;
}

// FUNCTION: SpinTires.exe 0x007ec1f0 ?Tls34S@exe_af@@YAXI@Z size=34
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls34S(u32 p) {
    Tls34Block* b = (Tls34Block*)TlsGetValue(g_ExeAf_TlsIndex);
    u8* r = b->m_holder->m_vt->m_slot1(p);
    *(u16*)(r + 4) = (u16)p;
}

// FUNCTION: SpinTires.exe 0x007ee080 ?Tls34T@exe_af@@YAXI@Z size=34
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls34T(u32 p) {
    Tls34Block* b = (Tls34Block*)TlsGetValue(g_ExeAf_TlsIndex);
    u8* r = b->m_holder->m_vt->m_slot1(p);
    *(u16*)(r + 4) = (u16)p;
}

// FUNCTION: SpinTires.exe 0x007ee0b0 ?Tls34U@exe_af@@YAXI@Z size=34
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls34U(u32 p) {
    Tls34Block* b = (Tls34Block*)TlsGetValue(g_ExeAf_TlsIndex);
    u8* r = b->m_holder->m_vt->m_slot1(p);
    *(u16*)(r + 4) = (u16)p;
}

// FUNCTION: SpinTires.exe 0x007ee0e0 ?Tls34V@exe_af@@YAXI@Z size=34
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls34V(u32 p) {
    Tls34Block* b = (Tls34Block*)TlsGetValue(g_ExeAf_TlsIndex);
    u8* r = b->m_holder->m_vt->m_slot1(p);
    *(u16*)(r + 4) = (u16)p;
}

// FUNCTION: SpinTires.exe 0x007ef640 ?Tls34W@exe_af@@YAXI@Z size=34
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls34W(u32 p) {
    Tls34Block* b = (Tls34Block*)TlsGetValue(g_ExeAf_TlsIndex);
    u8* r = b->m_holder->m_vt->m_slot1(p);
    *(u16*)(r + 4) = (u16)p;
}

// FUNCTION: SpinTires.exe 0x007f2640 ?Tls34X@exe_af@@YAXI@Z size=34
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls34X(u32 p) {
    Tls34Block* b = (Tls34Block*)TlsGetValue(g_ExeAf_TlsIndex);
    u8* r = b->m_holder->m_vt->m_slot1(p);
    *(u16*)(r + 4) = (u16)p;
}

// FUNCTION: SpinTires.exe 0x007fc860 ?Tls34Y@exe_af@@YAXI@Z size=34
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls34Y(u32 p) {
    Tls34Block* b = (Tls34Block*)TlsGetValue(g_ExeAf_TlsIndex);
    u8* r = b->m_holder->m_vt->m_slot1(p);
    *(u16*)(r + 4) = (u16)p;
}

// FUNCTION: SpinTires.exe 0x007fd970 ?Tls34Z@exe_af@@YAXI@Z size=34
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
void Tls34Z(u32 p) {
    Tls34Block* b = (Tls34Block*)TlsGetValue(g_ExeAf_TlsIndex);
    u8* r = b->m_holder->m_vt->m_slot1(p);
    *(u16*)(r + 4) = (u16)p;
}

#define AF_DEALLOC_CALL(p, sz) \
    do { \
        void (AfAllocObj::*fn)(void*, u32) = ((AfAllocVtbl*)*(void**)&g_ExeAf_00C9D034)->m_dealloc; \
        (((AfAllocObj*)&g_ExeAf_00C9D034)->*fn)(p, sz); \
    } while (0)

// FUNCTION: SpinTires.exe 0x007e13d0 ?ReleaseAll@Elem4Array@exe_af@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_ExeAf_00C9D034
// RELOC: 0x28 DIR32 _g_ExeAf_00C9D034
void Elem4Array::ReleaseAll() {
    m_count = 0;
    u32 cap = m_capacity;
    if (!(cap & 0x80000000u)) {
        AF_DEALLOC_CALL(m_data, (cap & 0x3fffffffu) * 4u);
    }
    m_data = 0;
    m_capacity = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x007e1410 ?Elem4RelB@Elem4Array@exe_af@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_ExeAf_00C9D034
// RELOC: 0x28 DIR32 _g_ExeAf_00C9D034
void Elem4Array::Elem4RelB() {
    m_count = 0;
    u32 cap = m_capacity;
    if (!(cap & 0x80000000u)) {
        AF_DEALLOC_CALL(m_data, (cap & 0x3fffffffu) * 4u);
    }
    m_data = 0;
    m_capacity = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x007e24e0 ?Elem4RelC@Elem4Array@exe_af@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_ExeAf_00C9D034
// RELOC: 0x28 DIR32 _g_ExeAf_00C9D034
void Elem4Array::Elem4RelC() {
    m_count = 0;
    u32 cap = m_capacity;
    if (!(cap & 0x80000000u)) {
        AF_DEALLOC_CALL(m_data, (cap & 0x3fffffffu) * 4u);
    }
    m_data = 0;
    m_capacity = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x007e25a0 ?Elem4RelD@Elem4Array@exe_af@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_ExeAf_00C9D034
// RELOC: 0x28 DIR32 _g_ExeAf_00C9D034
void Elem4Array::Elem4RelD() {
    m_count = 0;
    u32 cap = m_capacity;
    if (!(cap & 0x80000000u)) {
        AF_DEALLOC_CALL(m_data, (cap & 0x3fffffffu) * 4u);
    }
    m_data = 0;
    m_capacity = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x007e25e0 ?Elem4RelE@Elem4Array@exe_af@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_ExeAf_00C9D034
// RELOC: 0x28 DIR32 _g_ExeAf_00C9D034
void Elem4Array::Elem4RelE() {
    m_count = 0;
    u32 cap = m_capacity;
    if (!(cap & 0x80000000u)) {
        AF_DEALLOC_CALL(m_data, (cap & 0x3fffffffu) * 4u);
    }
    m_data = 0;
    m_capacity = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x007e28f0 ?Elem4RelF@Elem4Array@exe_af@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_ExeAf_00C9D034
// RELOC: 0x28 DIR32 _g_ExeAf_00C9D034
void Elem4Array::Elem4RelF() {
    m_count = 0;
    u32 cap = m_capacity;
    if (!(cap & 0x80000000u)) {
        AF_DEALLOC_CALL(m_data, (cap & 0x3fffffffu) * 4u);
    }
    m_data = 0;
    m_capacity = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x007e6090 ?Elem4RelG@Elem4Array@exe_af@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_ExeAf_00C9D034
// RELOC: 0x28 DIR32 _g_ExeAf_00C9D034
void Elem4Array::Elem4RelG() {
    m_count = 0;
    u32 cap = m_capacity;
    if (!(cap & 0x80000000u)) {
        AF_DEALLOC_CALL(m_data, (cap & 0x3fffffffu) * 4u);
    }
    m_data = 0;
    m_capacity = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x007e60d0 ?Elem4RelH@Elem4Array@exe_af@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_ExeAf_00C9D034
// RELOC: 0x28 DIR32 _g_ExeAf_00C9D034
void Elem4Array::Elem4RelH() {
    m_count = 0;
    u32 cap = m_capacity;
    if (!(cap & 0x80000000u)) {
        AF_DEALLOC_CALL(m_data, (cap & 0x3fffffffu) * 4u);
    }
    m_data = 0;
    m_capacity = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x007edbc0 ?Elem4RelI@Elem4Array@exe_af@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_ExeAf_00C9D034
// RELOC: 0x28 DIR32 _g_ExeAf_00C9D034
void Elem4Array::Elem4RelI() {
    m_count = 0;
    u32 cap = m_capacity;
    if (!(cap & 0x80000000u)) {
        AF_DEALLOC_CALL(m_data, (cap & 0x3fffffffu) * 4u);
    }
    m_data = 0;
    m_capacity = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x007edc00 ?Elem4RelJ@Elem4Array@exe_af@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_ExeAf_00C9D034
// RELOC: 0x28 DIR32 _g_ExeAf_00C9D034
void Elem4Array::Elem4RelJ() {
    m_count = 0;
    u32 cap = m_capacity;
    if (!(cap & 0x80000000u)) {
        AF_DEALLOC_CALL(m_data, (cap & 0x3fffffffu) * 4u);
    }
    m_data = 0;
    m_capacity = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x007ee980 ?Elem4RelK@Elem4Array@exe_af@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_ExeAf_00C9D034
// RELOC: 0x28 DIR32 _g_ExeAf_00C9D034
void Elem4Array::Elem4RelK() {
    m_count = 0;
    u32 cap = m_capacity;
    if (!(cap & 0x80000000u)) {
        AF_DEALLOC_CALL(m_data, (cap & 0x3fffffffu) * 4u);
    }
    m_data = 0;
    m_capacity = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x007eea20 ?Elem4RelL@Elem4Array@exe_af@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_ExeAf_00C9D034
// RELOC: 0x28 DIR32 _g_ExeAf_00C9D034
void Elem4Array::Elem4RelL() {
    m_count = 0;
    u32 cap = m_capacity;
    if (!(cap & 0x80000000u)) {
        AF_DEALLOC_CALL(m_data, (cap & 0x3fffffffu) * 4u);
    }
    m_data = 0;
    m_capacity = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x007fa070 ?Elem4RelM@Elem4Array@exe_af@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_ExeAf_00C9D034
// RELOC: 0x28 DIR32 _g_ExeAf_00C9D034
void Elem4Array::Elem4RelM() {
    m_count = 0;
    u32 cap = m_capacity;
    if (!(cap & 0x80000000u)) {
        AF_DEALLOC_CALL(m_data, (cap & 0x3fffffffu) * 4u);
    }
    m_data = 0;
    m_capacity = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x007fa2c0 ?Elem4RelN@Elem4Array@exe_af@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_ExeAf_00C9D034
// RELOC: 0x28 DIR32 _g_ExeAf_00C9D034
void Elem4Array::Elem4RelN() {
    m_count = 0;
    u32 cap = m_capacity;
    if (!(cap & 0x80000000u)) {
        AF_DEALLOC_CALL(m_data, (cap & 0x3fffffffu) * 4u);
    }
    m_data = 0;
    m_capacity = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x007ee130 ?InitA@Init50@exe_af@@QAEPAXE@Z size=50
// RELOC: 0x11 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
void* Init50::InitA(u8 flag) {
    m_vt = (void*)0xbece58;
    if (flag & 1) {
        Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
        b->m_holder->M2((Tls35Arg*)this, m_word);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007f26b0 ?InitB@Init50@exe_af@@QAEPAXE@Z size=50
// RELOC: 0x11 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
void* Init50::InitB(u8 flag) {
    m_vt = (void*)0xbece58;
    if (flag & 1) {
        Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
        b->m_holder->M2((Tls35Arg*)this, m_word);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007f9460 ?InitC@Init50@exe_af@@QAEPAXE@Z size=50
// RELOC: 0x11 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
void* Init50::InitC(u8 flag) {
    m_vt = (void*)0xbece58;
    if (flag & 1) {
        Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
        b->m_holder->M2((Tls35Arg*)this, m_word);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007f96d0 ?InitD@Init50@exe_af@@QAEPAXE@Z size=50
// RELOC: 0x11 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
void* Init50::InitD(u8 flag) {
    m_vt = (void*)0xbece58;
    if (flag & 1) {
        Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
        b->m_holder->M2((Tls35Arg*)this, m_word);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007f9740 ?InitE@Init50@exe_af@@QAEPAXE@Z size=50
// RELOC: 0x11 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
void* Init50::InitE(u8 flag) {
    m_vt = (void*)0xbece58;
    if (flag & 1) {
        Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
        b->m_holder->M2((Tls35Arg*)this, m_word);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007f97b0 ?InitF@Init50@exe_af@@QAEPAXE@Z size=50
// RELOC: 0x11 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
void* Init50::InitF(u8 flag) {
    m_vt = (void*)0xbece58;
    if (flag & 1) {
        Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
        b->m_holder->M2((Tls35Arg*)this, m_word);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007f9820 ?InitG@Init50@exe_af@@QAEPAXE@Z size=50
// RELOC: 0x11 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
void* Init50::InitG(u8 flag) {
    m_vt = (void*)0xbece58;
    if (flag & 1) {
        Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
        b->m_holder->M2((Tls35Arg*)this, m_word);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007f9890 ?InitH@Init50@exe_af@@QAEPAXE@Z size=50
// RELOC: 0x11 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
void* Init50::InitH(u8 flag) {
    m_vt = (void*)0xbece58;
    if (flag & 1) {
        Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
        b->m_holder->M2((Tls35Arg*)this, m_word);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007f9900 ?InitI@Init50@exe_af@@QAEPAXE@Z size=50
// RELOC: 0x11 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
void* Init50::InitI(u8 flag) {
    m_vt = (void*)0xbece58;
    if (flag & 1) {
        Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
        b->m_holder->M2((Tls35Arg*)this, m_word);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007f99a0 ?InitJ@Init50@exe_af@@QAEPAXE@Z size=50
// RELOC: 0x11 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
void* Init50::InitJ(u8 flag) {
    m_vt = (void*)0xbece58;
    if (flag & 1) {
        Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
        b->m_holder->M2((Tls35Arg*)this, m_word);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007f9a10 ?InitK@Init50@exe_af@@QAEPAXE@Z size=50
// RELOC: 0x11 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
void* Init50::InitK(u8 flag) {
    m_vt = (void*)0xbece58;
    if (flag & 1) {
        Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
        b->m_holder->M2((Tls35Arg*)this, m_word);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007f9a80 ?InitL@Init50@exe_af@@QAEPAXE@Z size=50
// RELOC: 0x11 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
void* Init50::InitL(u8 flag) {
    m_vt = (void*)0xbece58;
    if (flag & 1) {
        Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
        b->m_holder->M2((Tls35Arg*)this, m_word);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007f9b80 ?InitM@Init50@exe_af@@QAEPAXE@Z size=50
// RELOC: 0x11 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
void* Init50::InitM(u8 flag) {
    m_vt = (void*)0xbece58;
    if (flag & 1) {
        Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
        b->m_holder->M2((Tls35Arg*)this, m_word);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007f9bc0 ?InitN@Init50@exe_af@@QAEPAXE@Z size=50
// RELOC: 0x11 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
void* Init50::InitN(u8 flag) {
    m_vt = (void*)0xbece58;
    if (flag & 1) {
        Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
        b->m_holder->M2((Tls35Arg*)this, m_word);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007f9c00 ?InitO@Init50@exe_af@@QAEPAXE@Z size=50
// RELOC: 0x11 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
void* Init50::InitO(u8 flag) {
    m_vt = (void*)0xbece58;
    if (flag & 1) {
        Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
        b->m_holder->M2((Tls35Arg*)this, m_word);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007f9c40 ?InitP@Init50@exe_af@@QAEPAXE@Z size=50
// RELOC: 0x11 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
void* Init50::InitP(u8 flag) {
    m_vt = (void*)0xbece58;
    if (flag & 1) {
        Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
        b->m_holder->M2((Tls35Arg*)this, m_word);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007e0020 ?Init49A@Init50@exe_af@@QAEPAXE@Z size=49
// RELOC: 0x4 REL32 @FUN_007deea0@4
// RELOC: 0x10 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
void* Init50::Init49A(u8 flag) {
    FUN_7DEEA0(this);
    if (flag & 1) {
        Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
        b->m_holder->M2((Tls35Arg*)this, m_word);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007e15a0 ?Init49B@Init50@exe_af@@QAEPAXE@Z size=49
// RELOC: 0x4 REL32 @FUN_007deea0@4
// RELOC: 0x10 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
void* Init50::Init49B(u8 flag) {
    FUN_7E0F60(this);
    if (flag & 1) {
        Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
        b->m_holder->M2((Tls35Arg*)this, m_word);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007e29e0 ?Init49C@Init50@exe_af@@QAEPAXE@Z size=49
// RELOC: 0x4 REL32 @FUN_007deea0@4
// RELOC: 0x10 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
void* Init50::Init49C(u8 flag) {
    FUN_7E1A80(this);
    if (flag & 1) {
        Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
        b->m_holder->M2((Tls35Arg*)this, m_word);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007e2e70 ?Init49D@Init50@exe_af@@QAEPAXE@Z size=49
// RELOC: 0x4 REL32 @FUN_007deea0@4
// RELOC: 0x10 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
void* Init50::Init49D(u8 flag) {
    FUN_7E2BE0(this);
    if (flag & 1) {
        Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
        b->m_holder->M2((Tls35Arg*)this, m_word);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007e3ea0 ?Init49E@Init50@exe_af@@QAEPAXE@Z size=49
// RELOC: 0x4 REL32 @FUN_007deea0@4
// RELOC: 0x10 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
void* Init50::Init49E(u8 flag) {
    FUN_7E31F0(this);
    if (flag & 1) {
        Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
        b->m_holder->M2((Tls35Arg*)this, m_word);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007e4ad0 ?Init49F@Init50@exe_af@@QAEPAXE@Z size=49
// RELOC: 0x4 REL32 @FUN_007deea0@4
// RELOC: 0x10 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
void* Init50::Init49F(u8 flag) {
    FUN_7E4670(this);
    if (flag & 1) {
        Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
        b->m_holder->M2((Tls35Arg*)this, m_word);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007e51b0 ?Init49G@Init50@exe_af@@QAEPAXE@Z size=49
// RELOC: 0x4 REL32 @FUN_007deea0@4
// RELOC: 0x10 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
void* Init50::Init49G(u8 flag) {
    FUN_7E4C50(this);
    if (flag & 1) {
        Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
        b->m_holder->M2((Tls35Arg*)this, m_word);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007e5360 ?Init49H@Init50@exe_af@@QAEPAXE@Z size=49
// RELOC: 0x4 REL32 @FUN_007deea0@4
// RELOC: 0x10 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
void* Init50::Init49H(u8 flag) {
    FUN_7EFA90(this);
    if (flag & 1) {
        Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
        b->m_holder->M2((Tls35Arg*)this, m_word);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007e5510 ?Init49I@Init50@exe_af@@QAEPAXE@Z size=49
// RELOC: 0x4 REL32 @FUN_007deea0@4
// RELOC: 0x10 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
void* Init50::Init49I(u8 flag) {
    FUN_7EFA90(this);
    if (flag & 1) {
        Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
        b->m_holder->M2((Tls35Arg*)this, m_word);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007e6260 ?Init49J@Init50@exe_af@@QAEPAXE@Z size=49
// RELOC: 0x4 REL32 @FUN_007deea0@4
// RELOC: 0x10 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
void* Init50::Init49J(u8 flag) {
    FUN_7E5D60(this);
    if (flag & 1) {
        Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
        b->m_holder->M2((Tls35Arg*)this, m_word);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007e6e40 ?Init49K@Init50@exe_af@@QAEPAXE@Z size=49
// RELOC: 0x4 REL32 @FUN_007deea0@4
// RELOC: 0x10 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
void* Init50::Init49K(u8 flag) {
    FUN_7E6A40(this);
    if (flag & 1) {
        Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
        b->m_holder->M2((Tls35Arg*)this, m_word);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007e7660 ?Init49L@Init50@exe_af@@QAEPAXE@Z size=49
// RELOC: 0x4 REL32 @FUN_007deea0@4
// RELOC: 0x10 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
void* Init50::Init49L(u8 flag) {
    FUN_7E74E0(this);
    if (flag & 1) {
        Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
        b->m_holder->M2((Tls35Arg*)this, m_word);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007e8140 ?Init49M@Init50@exe_af@@QAEPAXE@Z size=49
// RELOC: 0x4 REL32 @FUN_007deea0@4
// RELOC: 0x10 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
void* Init50::Init49M(u8 flag) {
    FUN_7E7C20(this);
    if (flag & 1) {
        Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
        b->m_holder->M2((Tls35Arg*)this, m_word);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007e87a0 ?Init49N@Init50@exe_af@@QAEPAXE@Z size=49
// RELOC: 0x4 REL32 @FUN_007deea0@4
// RELOC: 0x10 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
void* Init50::Init49N(u8 flag) {
    FUN_7E8500(this);
    if (flag & 1) {
        Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
        b->m_holder->M2((Tls35Arg*)this, m_word);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007edea0 ?Init49O@Init50@exe_af@@QAEPAXE@Z size=49
// RELOC: 0x4 REL32 @FUN_007deea0@4
// RELOC: 0x10 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
void* Init50::Init49O(u8 flag) {
    FUN_7EDD00(this);
    if (flag & 1) {
        Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
        b->m_holder->M2((Tls35Arg*)this, m_word);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007eea90 ?Init49P@Init50@exe_af@@QAEPAXE@Z size=49
// RELOC: 0x4 REL32 @FUN_007deea0@4
// RELOC: 0x10 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
void* Init50::Init49P(u8 flag) {
    FUN_7EE510(this);
    if (flag & 1) {
        Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
        b->m_holder->M2((Tls35Arg*)this, m_word);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007f02c0 ?Init49Q@Init50@exe_af@@QAEPAXE@Z size=49
// RELOC: 0x4 REL32 @FUN_007deea0@4
// RELOC: 0x10 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
void* Init50::Init49Q(u8 flag) {
    FUN_7EFA90(this);
    if (flag & 1) {
        Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
        b->m_holder->M2((Tls35Arg*)this, m_word);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007f95f0 ?Init49R@Init50@exe_af@@QAEPAXE@Z size=49
// RELOC: 0x4 REL32 @FUN_007deea0@4
// RELOC: 0x10 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
void* Init50::Init49R(u8 flag) {
    FUN_7FCCF0(this);
    if (flag & 1) {
        Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
        b->m_holder->M2((Tls35Arg*)this, m_word);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007f9cf0 ?Init49S@Init50@exe_af@@QAEPAXE@Z size=49
// RELOC: 0x4 REL32 @FUN_007deea0@4
// RELOC: 0x10 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
void* Init50::Init49S(u8 flag) {
    FUN_7FCE80(this);
    if (flag & 1) {
        Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
        b->m_holder->M2((Tls35Arg*)this, m_word);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007fa4e0 ?Init49T@Init50@exe_af@@QAEPAXE@Z size=49
// RELOC: 0x4 REL32 @FUN_007deea0@4
// RELOC: 0x10 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
void* Init50::Init49T(u8 flag) {
    FUN_7FB250(this);
    if (flag & 1) {
        Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
        b->m_holder->M2((Tls35Arg*)this, m_word);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007fa560 ?Init49U@Init50@exe_af@@QAEPAXE@Z size=49
// RELOC: 0x4 REL32 @FUN_007deea0@4
// RELOC: 0x10 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
void* Init50::Init49U(u8 flag) {
    FUN_7FB250(this);
    if (flag & 1) {
        Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
        b->m_holder->M2((Tls35Arg*)this, m_word);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007fa5f0 ?Init49V@Init50@exe_af@@QAEPAXE@Z size=49
// RELOC: 0x4 REL32 @FUN_007deea0@4
// RELOC: 0x10 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
void* Init50::Init49V(u8 flag) {
    FUN_7FB250(this);
    if (flag & 1) {
        Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
        b->m_holder->M2((Tls35Arg*)this, m_word);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007fa710 ?Init49W@Init50@exe_af@@QAEPAXE@Z size=49
// RELOC: 0x4 REL32 @FUN_007deea0@4
// RELOC: 0x10 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
void* Init50::Init49W(u8 flag) {
    FUN_7FB250(this);
    if (flag & 1) {
        Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
        b->m_holder->M2((Tls35Arg*)this, m_word);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007fa910 ?Init49X@Init50@exe_af@@QAEPAXE@Z size=49
// RELOC: 0x4 REL32 @FUN_007deea0@4
// RELOC: 0x10 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
void* Init50::Init49X(u8 flag) {
    FUN_800760(this);
    if (flag & 1) {
        Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
        b->m_holder->M2((Tls35Arg*)this, m_word);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007faaa0 ?Init49Y@Init50@exe_af@@QAEPAXE@Z size=49
// RELOC: 0x4 REL32 @FUN_007deea0@4
// RELOC: 0x10 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
void* Init50::Init49Y(u8 flag) {
    FUN_801420(this);
    if (flag & 1) {
        Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
        b->m_holder->M2((Tls35Arg*)this, m_word);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007facb0 ?Init49Z@Init50@exe_af@@QAEPAXE@Z size=49
// RELOC: 0x4 REL32 @FUN_007deea0@4
// RELOC: 0x10 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
void* Init50::Init49Z(u8 flag) {
    FUN_805C60(this);
    if (flag & 1) {
        Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
        b->m_holder->M2((Tls35Arg*)this, m_word);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007fae90 ?Init49AA@Init50@exe_af@@QAEPAXE@Z size=49
// RELOC: 0x4 REL32 @FUN_007deea0@4
// RELOC: 0x10 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
void* Init50::Init49AA(u8 flag) {
    FUN_7FA820(this);
    if (flag & 1) {
        Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
        b->m_holder->M2((Tls35Arg*)this, m_word);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007faf40 ?Init49AB@Init50@exe_af@@QAEPAXE@Z size=49
// RELOC: 0x4 REL32 @FUN_007deea0@4
// RELOC: 0x10 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
void* Init50::Init49AB(u8 flag) {
    FUN_7FABB0(this);
    if (flag & 1) {
        Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
        b->m_holder->M2((Tls35Arg*)this, m_word);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007faf80 ?Init49AC@Init50@exe_af@@QAEPAXE@Z size=49
// RELOC: 0x4 REL32 @FUN_007deea0@4
// RELOC: 0x10 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
void* Init50::Init49AC(u8 flag) {
    FUN_7FAE10(this);
    if (flag & 1) {
        Tls35Block* b = (Tls35Block*)TlsGetValue(g_ExeAf_TlsIndex);
        b->m_holder->M2((Tls35Arg*)this, m_word);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x007e0740 ?Make56A@exe_af@@YAPAXPAX@Z size=56
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
// RELOC: 0x29 REL32 ?M0@AfCtor56@exe_af@@QAEPAXPAX@Z
void* Make56A(void* arg) {
    Tls34Block* b = (Tls34Block*)TlsGetValue(g_ExeAf_TlsIndex);
    u8* p = b->m_holder->m_vt->m_slot1(0x78);
    *(u16*)(p + 4) = 0x78;
    u8* q = (u8*)((AfCtor56*)p)->M0(arg);
    return q ? q + 8 : 0;
}

// FUNCTION: SpinTires.exe 0x007e1da0 ?Make56B@exe_af@@YAPAXPAX@Z size=56
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
// RELOC: 0x29 REL32 ?M1@AfCtor56@exe_af@@QAEPAXPAX@Z
void* Make56B(void* arg) {
    Tls34Block* b = (Tls34Block*)TlsGetValue(g_ExeAf_TlsIndex);
    u8* p = b->m_holder->m_vt->m_slot1(0x3c);
    *(u16*)(p + 4) = 0x3c;
    u8* q = (u8*)((AfCtor56*)p)->M0(arg);
    return q ? q + 8 : 0;
}

// FUNCTION: SpinTires.exe 0x007e2b60 ?Make56C@exe_af@@YAPAXPAX@Z size=56
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
// RELOC: 0x29 REL32 ?M2@AfCtor56@exe_af@@QAEPAXPAX@Z
void* Make56C(void* arg) {
    Tls34Block* b = (Tls34Block*)TlsGetValue(g_ExeAf_TlsIndex);
    u8* p = b->m_holder->m_vt->m_slot1(0x34);
    *(u16*)(p + 4) = 0x34;
    u8* q = (u8*)((AfCtor56*)p)->M0(arg);
    return q ? q + 8 : 0;
}

// FUNCTION: SpinTires.exe 0x007e3990 ?Make56D@exe_af@@YAPAXPAX@Z size=56
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
// RELOC: 0x29 REL32 ?M3@AfCtor56@exe_af@@QAEPAXPAX@Z
void* Make56D(void* arg) {
    Tls34Block* b = (Tls34Block*)TlsGetValue(g_ExeAf_TlsIndex);
    u8* p = b->m_holder->m_vt->m_slot1(0x48);
    *(u16*)(p + 4) = 0x48;
    u8* q = (u8*)((AfCtor56*)p)->M0(arg);
    return q ? q + 8 : 0;
}

// FUNCTION: SpinTires.exe 0x007e4430 ?Make56E@exe_af@@YAPAXPAX@Z size=56
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
// RELOC: 0x29 REL32 ?M4@AfCtor56@exe_af@@QAEPAXPAX@Z
void* Make56E(void* arg) {
    Tls34Block* b = (Tls34Block*)TlsGetValue(g_ExeAf_TlsIndex);
    u8* p = b->m_holder->m_vt->m_slot1(0x40);
    *(u16*)(p + 4) = 0x40;
    u8* q = (u8*)((AfCtor56*)p)->M0(arg);
    return q ? q + 8 : 0;
}

// FUNCTION: SpinTires.exe 0x007e5250 ?Make56F@exe_af@@YAPAXPAX@Z size=56
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
// RELOC: 0x29 REL32 ?M5@AfCtor56@exe_af@@QAEPAXPAX@Z
void* Make56F(void* arg) {
    Tls34Block* b = (Tls34Block*)TlsGetValue(g_ExeAf_TlsIndex);
    u8* p = b->m_holder->m_vt->m_slot1(0x34);
    *(u16*)(p + 4) = 0x34;
    u8* q = (u8*)((AfCtor56*)p)->M0(arg);
    return q ? q + 8 : 0;
}

// FUNCTION: SpinTires.exe 0x007e5400 ?Make56G@exe_af@@YAPAXPAX@Z size=56
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
// RELOC: 0x29 REL32 ?M6@AfCtor56@exe_af@@QAEPAXPAX@Z
void* Make56G(void* arg) {
    Tls34Block* b = (Tls34Block*)TlsGetValue(g_ExeAf_TlsIndex);
    u8* p = b->m_holder->m_vt->m_slot1(0x34);
    *(u16*)(p + 4) = 0x34;
    u8* q = (u8*)((AfCtor56*)p)->M0(arg);
    return q ? q + 8 : 0;
}

// FUNCTION: SpinTires.exe 0x007e5a90 ?Make56H@exe_af@@YAPAXPAX@Z size=56
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
// RELOC: 0x29 REL32 ?M7@AfCtor56@exe_af@@QAEPAXPAX@Z
void* Make56H(void* arg) {
    Tls34Block* b = (Tls34Block*)TlsGetValue(g_ExeAf_TlsIndex);
    u8* p = b->m_holder->m_vt->m_slot1(0x48);
    *(u16*)(p + 4) = 0x48;
    u8* q = (u8*)((AfCtor56*)p)->M0(arg);
    return q ? q + 8 : 0;
}

// FUNCTION: SpinTires.exe 0x007e6ae0 ?Make56I@exe_af@@YAPAXPAX@Z size=56
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
// RELOC: 0x29 REL32 ?M8@AfCtor56@exe_af@@QAEPAXPAX@Z
void* Make56I(void* arg) {
    Tls34Block* b = (Tls34Block*)TlsGetValue(g_ExeAf_TlsIndex);
    u8* p = b->m_holder->m_vt->m_slot1(0x38);
    *(u16*)(p + 4) = 0x38;
    u8* q = (u8*)((AfCtor56*)p)->M0(arg);
    return q ? q + 8 : 0;
}

template<int Code>
void ElemArrayT<Code>::ReleaseAll() {
    m_count = 0;
    u32 cap = m_capacity;
    if (!(cap & 0x80000000u)) {
        AF_DEALLOC_CALL(m_data, (cap & 0x3fffffffu) * (u32)(Code / 100));
    }
    m_data = 0;
    m_capacity = 0x80000000u;
}

template<int Code>
void ElemArrayT4<Code>::ReleaseAll() {
    m_count = 0;
    u32 cap = m_capacity;
    if (!(cap & 0x80000000u)) {
        AF_DEALLOC_CALL(m_data, (cap & 0x3fffffffu) * (u32)(Code / 100));
    }
    m_data = 0;
    m_capacity = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x007fa140 ?ReleaseAll@?$ElemArrayT@$0GE@@exe_af@@QAEXXZ size=57
// RELOC: 0x13 DIR32 _g_ExeAf_00C9D034
// RELOC: 0x24 DIR32 _g_ExeAf_00C9D034
template void ElemArrayT<100>::ReleaseAll();

// FUNCTION: SpinTires.exe 0x007fa390 ?ReleaseAll@?$ElemArrayT@$0GF@@exe_af@@QAEXXZ size=57
// RELOC: 0x13 DIR32 _g_ExeAf_00C9D034
// RELOC: 0x24 DIR32 _g_ExeAf_00C9D034
template void ElemArrayT<101>::ReleaseAll();

// FUNCTION: SpinTires.exe 0x007ef7f0 ?ReleaseAll@?$ElemArrayT@$0DCA@@exe_af@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_ExeAf_00C9D034
// RELOC: 0x2a DIR32 _g_ExeAf_00C9D034
template void ElemArrayT<800>::ReleaseAll();

// FUNCTION: SpinTires.exe 0x007f28b0 ?ReleaseAll@?$ElemArrayT@$0DCB@@exe_af@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_ExeAf_00C9D034
// RELOC: 0x2a DIR32 _g_ExeAf_00C9D034
template void ElemArrayT<801>::ReleaseAll();

// FUNCTION: SpinTires.exe 0x007f28f0 ?ReleaseAll@?$ElemArrayT@$0DCC@@exe_af@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_ExeAf_00C9D034
// RELOC: 0x2a DIR32 _g_ExeAf_00C9D034
template void ElemArrayT<802>::ReleaseAll();

// FUNCTION: SpinTires.exe 0x007f9fb0 ?ReleaseAll@?$ElemArrayT@$0ELA@@exe_af@@QAEXXZ size=64
// RELOC: 0x15 DIR32 _g_ExeAf_00C9D034
// RELOC: 0x2b DIR32 _g_ExeAf_00C9D034
template void ElemArrayT<1200>::ReleaseAll();

// FUNCTION: SpinTires.exe 0x007fa1c0 ?ReleaseAll@?$ElemArrayT@$0ELB@@exe_af@@QAEXXZ size=64
// RELOC: 0x15 DIR32 _g_ExeAf_00C9D034
// RELOC: 0x2b DIR32 _g_ExeAf_00C9D034
template void ElemArrayT<1201>::ReleaseAll();

// FUNCTION: SpinTires.exe 0x007fa200 ?ReleaseAll@?$ElemArrayT@$0ELC@@exe_af@@QAEXXZ size=64
// RELOC: 0x15 DIR32 _g_ExeAf_00C9D034
// RELOC: 0x2b DIR32 _g_ExeAf_00C9D034
template void ElemArrayT<1202>::ReleaseAll();

// FUNCTION: SpinTires.exe 0x007ed9d0 ?ReleaseAll@?$ElemArrayT@$0GEA@@exe_af@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_ExeAf_00C9D034
// RELOC: 0x27 DIR32 _g_ExeAf_00C9D034
template void ElemArrayT<1600>::ReleaseAll();

// FUNCTION: SpinTires.exe 0x007edb80 ?ReleaseAll@?$ElemArrayT@$0GEB@@exe_af@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_ExeAf_00C9D034
// RELOC: 0x27 DIR32 _g_ExeAf_00C9D034
template void ElemArrayT<1601>::ReleaseAll();

// FUNCTION: SpinTires.exe 0x007fa030 ?ReleaseAll@?$ElemArrayT@$0MIA@@exe_af@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_ExeAf_00C9D034
// RELOC: 0x27 DIR32 _g_ExeAf_00C9D034
template void ElemArrayT<3200>::ReleaseAll();

// FUNCTION: SpinTires.exe 0x007fa280 ?ReleaseAll@?$ElemArrayT@$0MIB@@exe_af@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_ExeAf_00C9D034
// RELOC: 0x27 DIR32 _g_ExeAf_00C9D034
template void ElemArrayT<3201>::ReleaseAll();

// FUNCTION: SpinTires.exe 0x007fa0f0 ?ReleaseAll@?$ElemArrayT@$0PKA@@exe_af@@QAEXXZ size=66
// RELOC: 0x15 DIR32 _g_ExeAf_00C9D034
// RELOC: 0x2d DIR32 _g_ExeAf_00C9D034
template void ElemArrayT<4000>::ReleaseAll();

// FUNCTION: SpinTires.exe 0x007fa340 ?ReleaseAll@?$ElemArrayT@$0PKB@@exe_af@@QAEXXZ size=66
// RELOC: 0x15 DIR32 _g_ExeAf_00C9D034
// RELOC: 0x2d DIR32 _g_ExeAf_00C9D034
template void ElemArrayT<4001>::ReleaseAll();

// FUNCTION: SpinTires.exe 0x007fa300 ?ReleaseAll@?$ElemArrayT@$0BCMA@@exe_af@@QAEXXZ size=63
// RELOC: 0x15 DIR32 _g_ExeAf_00C9D034
// RELOC: 0x2a DIR32 _g_ExeAf_00C9D034
template void ElemArrayT<4800>::ReleaseAll();

// FUNCTION: SpinTires.exe 0x007fa240 ?ReleaseAll@?$ElemArrayT@$0CFIA@@exe_af@@QAEXXZ size=63
// RELOC: 0x15 DIR32 _g_ExeAf_00C9D034
// RELOC: 0x2a DIR32 _g_ExeAf_00C9D034
template void ElemArrayT<9600>::ReleaseAll();

// FUNCTION: SpinTires.exe 0x007fba40 ?ReleaseAll@?$ElemArrayT@$0CFIB@@exe_af@@QAEXXZ size=63
// RELOC: 0x15 DIR32 _g_ExeAf_00C9D034
// RELOC: 0x2a DIR32 _g_ExeAf_00C9D034
template void ElemArrayT<9601>::ReleaseAll();

// FUNCTION: SpinTires.exe 0x007fbac0 ?ReleaseAll@?$ElemArrayT@$0CFIC@@exe_af@@QAEXXZ size=63
// RELOC: 0x15 DIR32 _g_ExeAf_00C9D034
// RELOC: 0x2a DIR32 _g_ExeAf_00C9D034
template void ElemArrayT<9602>::ReleaseAll();

// FUNCTION: SpinTires.exe 0x007fa180 ?ReleaseAll@?$ElemArrayT@$0FHIA@@exe_af@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_ExeAf_00C9D034
// RELOC: 0x2a DIR32 _g_ExeAf_00C9D034
template void ElemArrayT<22400>::ReleaseAll();

// FUNCTION: SpinTires.exe 0x007fa3d0 ?ReleaseAll@?$ElemArrayT@$0FHIB@@exe_af@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_ExeAf_00C9D034
// RELOC: 0x2a DIR32 _g_ExeAf_00C9D034
template void ElemArrayT<22401>::ReleaseAll();


// FUNCTION: SpinTires.exe 0x007e61b0 ?ReleaseAll@?$ElemArrayT4@$0BJB@@exe_af@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_ExeAf_00C9D034
// RELOC: 0x29 DIR32 _g_ExeAf_00C9D034
template void ElemArrayT4<401>::ReleaseAll();

// FUNCTION: SpinTires.exe 0x007e14f0 ?ReleaseAll@?$ElemArrayT4@$0BJC@@exe_af@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_ExeAf_00C9D034
// RELOC: 0x29 DIR32 _g_ExeAf_00C9D034
template void ElemArrayT4<402>::ReleaseAll();

// FUNCTION: SpinTires.exe 0x007ed8d0 ?ReleaseAll@?$ElemArrayT@$0GEC@@exe_af@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_ExeAf_00C9D034
// RELOC: 0x27 DIR32 _g_ExeAf_00C9D034
template void ElemArrayT<1602>::ReleaseAll();

// FUNCTION: SpinTires.exe 0x007ef7b0 ?ReleaseAll@?$ElemArrayT@$0DCD@@exe_af@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_ExeAf_00C9D034
// RELOC: 0x2a DIR32 _g_ExeAf_00C9D034
template void ElemArrayT<803>::ReleaseAll();

// FUNCTION: SpinTires.exe 0x007f9f70 ?ReleaseAll@?$ElemArrayT@$0ELD@@exe_af@@QAEXXZ size=64
// RELOC: 0x15 DIR32 _g_ExeAf_00C9D034
// RELOC: 0x2b DIR32 _g_ExeAf_00C9D034
template void ElemArrayT<1203>::ReleaseAll();

// FUNCTION: SpinTires.exe 0x007f9ff0 ?ReleaseAll@?$ElemArrayT@$0CFID@@exe_af@@QAEXXZ size=63
// RELOC: 0x15 DIR32 _g_ExeAf_00C9D034
// RELOC: 0x2a DIR32 _g_ExeAf_00C9D034
template void ElemArrayT<9603>::ReleaseAll();

// FUNCTION: SpinTires.exe 0x007fa0b0 ?ReleaseAll@?$ElemArrayT@$0BCMB@@exe_af@@QAEXXZ size=63
// RELOC: 0x15 DIR32 _g_ExeAf_00C9D034
// RELOC: 0x2a DIR32 _g_ExeAf_00C9D034
template void ElemArrayT<4801>::ReleaseAll();


template<int Code>
void ObjElemArray<Code>::ReleaseAll(ObjAllocObj* alloc) {
    m_count = 0;
    u32 cap = m_capacity;
    if (!(cap & 0x80000000u)) {
        alloc->Dealloc(m_data, (cap & 0x3fffffffu) * (u32)(Code / 100));
    }
    m_data = 0;
    m_capacity = 0x80000000u;
}


// FUNCTION: SpinTires.exe 0x007f9ef0 ?ReleaseAll@?$ObjElemArray@$0GE@@exe_af@@QAEXPAUObjAllocObj@2@@Z size=54
template void ObjElemArray<100>::ReleaseAll(ObjAllocObj*);

// FUNCTION: SpinTires.exe 0x007e1330 ?ReleaseAll@?$ObjElemArray@$0BJA@@exe_af@@QAEXPAUObjAllocObj@2@@Z size=58
template void ObjElemArray<400>::ReleaseAll(ObjAllocObj*);

// FUNCTION: SpinTires.exe 0x007e23e0 ?ReleaseAll@?$ObjElemArray@$0BJB@@exe_af@@QAEXPAUObjAllocObj@2@@Z size=58
template void ObjElemArray<401>::ReleaseAll(ObjAllocObj*);

// FUNCTION: SpinTires.exe 0x007e2520 ?ReleaseAll@?$ObjElemArray@$0BJC@@exe_af@@QAEXPAUObjAllocObj@2@@Z size=58
template void ObjElemArray<402>::ReleaseAll(ObjAllocObj*);

// FUNCTION: SpinTires.exe 0x007e6010 ?ReleaseAll@?$ObjElemArray@$0BJD@@exe_af@@QAEXPAUObjAllocObj@2@@Z size=58
template void ObjElemArray<403>::ReleaseAll(ObjAllocObj*);

// FUNCTION: SpinTires.exe 0x007ee8a0 ?ReleaseAll@?$ObjElemArray@$0BJE@@exe_af@@QAEXPAUObjAllocObj@2@@Z size=58
template void ObjElemArray<404>::ReleaseAll(ObjAllocObj*);

// FUNCTION: SpinTires.exe 0x007f9e30 ?ReleaseAll@?$ObjElemArray@$0BJF@@exe_af@@QAEXPAUObjAllocObj@2@@Z size=58
template void ObjElemArray<405>::ReleaseAll(ObjAllocObj*);

// FUNCTION: SpinTires.exe 0x007ef720 ?ReleaseAll@?$ObjElemArray@$0DCA@@exe_af@@QAEXPAUObjAllocObj@2@@Z size=60
template void ObjElemArray<800>::ReleaseAll(ObjAllocObj*);

// FUNCTION: SpinTires.exe 0x007f2820 ?ReleaseAll@?$ObjElemArray@$0DCB@@exe_af@@QAEXPAUObjAllocObj@2@@Z size=60
template void ObjElemArray<801>::ReleaseAll(ObjAllocObj*);

// FUNCTION: SpinTires.exe 0x007f9d30 ?ReleaseAll@?$ObjElemArray@$0ELA@@exe_af@@QAEXPAUObjAllocObj@2@@Z size=61
template void ObjElemArray<1200>::ReleaseAll(ObjAllocObj*);

// FUNCTION: SpinTires.exe 0x007f9d70 ?ReleaseAll@?$ObjElemArray@$0ELB@@exe_af@@QAEXPAUObjAllocObj@2@@Z size=61
template void ObjElemArray<1201>::ReleaseAll(ObjAllocObj*);

// FUNCTION: SpinTires.exe 0x007ed7a0 ?ReleaseAll@?$ObjElemArray@$0GEA@@exe_af@@QAEXPAUObjAllocObj@2@@Z size=57
template void ObjElemArray<1600>::ReleaseAll(ObjAllocObj*);

// FUNCTION: SpinTires.exe 0x007f9df0 ?ReleaseAll@?$ObjElemArray@$0MIA@@exe_af@@QAEXPAUObjAllocObj@2@@Z size=57
template void ObjElemArray<3200>::ReleaseAll(ObjAllocObj*);

// FUNCTION: SpinTires.exe 0x007f9eb0 ?ReleaseAll@?$ObjElemArray@$0PKA@@exe_af@@QAEXPAUObjAllocObj@2@@Z size=63
template void ObjElemArray<4000>::ReleaseAll(ObjAllocObj*);

// FUNCTION: SpinTires.exe 0x007f9e70 ?ReleaseAll@?$ObjElemArray@$0BCMA@@exe_af@@QAEXPAUObjAllocObj@2@@Z size=60
template void ObjElemArray<4800>::ReleaseAll(ObjAllocObj*);

// FUNCTION: SpinTires.exe 0x007f9db0 ?ReleaseAll@?$ObjElemArray@$0CFIA@@exe_af@@QAEXPAUObjAllocObj@2@@Z size=60
template void ObjElemArray<9600>::ReleaseAll(ObjAllocObj*);

// FUNCTION: SpinTires.exe 0x007fb980 ?ReleaseAll@?$ObjElemArray@$0CFIB@@exe_af@@QAEXPAUObjAllocObj@2@@Z size=60
template void ObjElemArray<9601>::ReleaseAll(ObjAllocObj*);

// FUNCTION: SpinTires.exe 0x007f9f30 ?ReleaseAll@?$ObjElemArray@$0FHIA@@exe_af@@QAEXPAUObjAllocObj@2@@Z size=60
template void ObjElemArray<22400>::ReleaseAll(ObjAllocObj*);




// FUNCTION: SpinTires.exe 0x007e0780 ?Reg27A@exe_af@@YAXXZ size=27
// RELOC: 0x11 REL32 ?Register@AfRegistrar@exe_af@@QAEPAXPAX0@Z
void Reg27A() {
    *(void**)0x00cc6a90 = (*(AfRegistrar**)0x00cc1b04)->Register((void*)0x00bf53f0, (void*)0x007e0740);
}

// FUNCTION: SpinTires.exe 0x007e2200 ?Reg27B@exe_af@@YAXXZ size=27
// RELOC: 0x11 REL32 ?Register@AfRegistrar@exe_af@@QAEPAXPAX0@Z
void Reg27B() {
    *(void**)0xcc6aa0 = (*(AfRegistrar**)0x00cc1b04)->Register((void*)0xc09e04, (void*)0x7e1da0);
}

// FUNCTION: SpinTires.exe 0x007e2ba0 ?Reg27C@exe_af@@YAXXZ size=27
// RELOC: 0x11 REL32 ?Register@AfRegistrar@exe_af@@QAEPAXPAX0@Z
void Reg27C() {
    *(void**)0xcc6aa8 = (*(AfRegistrar**)0x00cc1b04)->Register((void*)0xbf53e0, (void*)0x7e2b60);
}

// FUNCTION: SpinTires.exe 0x007e39d0 ?Reg27D@exe_af@@YAXXZ size=27
// RELOC: 0x11 REL32 ?Register@AfRegistrar@exe_af@@QAEPAXPAX0@Z
void Reg27D() {
    *(void**)0xcc6aac = (*(AfRegistrar**)0x00cc1b04)->Register((void*)0xc0ab88, (void*)0x7e3990);
}

// FUNCTION: SpinTires.exe 0x007e44e0 ?Reg27E@exe_af@@YAXXZ size=27
// RELOC: 0x11 REL32 ?Register@AfRegistrar@exe_af@@QAEPAXPAX0@Z
void Reg27E() {
    *(void**)0xcc6ab0 = (*(AfRegistrar**)0x00cc1b04)->Register((void*)0xc0ac38, (void*)0x7e4430);
}

// FUNCTION: SpinTires.exe 0x007e4cf0 ?Reg27F@exe_af@@YAXXZ size=27
// RELOC: 0x11 REL32 ?Register@AfRegistrar@exe_af@@QAEPAXPAX0@Z
void Reg27F() {
    *(void**)0xcc6ab4 = (*(AfRegistrar**)0x00cc1b04)->Register((void*)0xc0acdc, (void*)0x7e4cb0);
}

// FUNCTION: SpinTires.exe 0x007e5290 ?Reg27G@exe_af@@YAXXZ size=27
// RELOC: 0x11 REL32 ?Register@AfRegistrar@exe_af@@QAEPAXPAX0@Z
void Reg27G() {
    *(void**)0xcc6ab8 = (*(AfRegistrar**)0x00cc1b04)->Register((void*)0xc0ad68, (void*)0x7e5250);
}

// FUNCTION: SpinTires.exe 0x007e5440 ?Reg27H@exe_af@@YAXXZ size=27
// RELOC: 0x11 REL32 ?Register@AfRegistrar@exe_af@@QAEPAXPAX0@Z
void Reg27H() {
    *(void**)0xcc6abc = (*(AfRegistrar**)0x00cc1b04)->Register((void*)0xc0add8, (void*)0x7e5400);
}

// FUNCTION: SpinTires.exe 0x007e5ad0 ?Reg27I@exe_af@@YAXXZ size=27
// RELOC: 0x11 REL32 ?Register@AfRegistrar@exe_af@@QAEPAXPAX0@Z
void Reg27I() {
    *(void**)0xcc6ac0 = (*(AfRegistrar**)0x00cc1b04)->Register((void*)0xc0ae44, (void*)0x7e5a90);
}

// FUNCTION: SpinTires.exe 0x007e6b20 ?Reg27J@exe_af@@YAXXZ size=27
// RELOC: 0x11 REL32 ?Register@AfRegistrar@exe_af@@QAEPAXPAX0@Z
void Reg27J() {
    *(void**)0xcc6acc = (*(AfRegistrar**)0x00cc1b04)->Register((void*)0xc09e10, (void*)0x7e6ae0);
}

// FUNCTION: SpinTires.exe 0x007e75c0 ?Reg27K@exe_af@@YAXXZ size=27
// RELOC: 0x11 REL32 ?Register@AfRegistrar@exe_af@@QAEPAXPAX0@Z
void Reg27K() {
    *(void**)0xcc6ad0 = (*(AfRegistrar**)0x00cc1b04)->Register((void*)0xc0af48, (void*)0x7e7580);
}

// FUNCTION: SpinTires.exe 0x007e7d20 ?Reg27L@exe_af@@YAXXZ size=27
// RELOC: 0x11 REL32 ?Register@AfRegistrar@exe_af@@QAEPAXPAX0@Z
void Reg27L() {
    *(void**)0xcc6ad4 = (*(AfRegistrar**)0x00cc1b04)->Register((void*)0xc0b00c, (void*)0x7e7ce0);
}

// FUNCTION: SpinTires.exe 0x007e8600 ?Reg27M@exe_af@@YAXXZ size=27
// RELOC: 0x11 REL32 ?Register@AfRegistrar@exe_af@@QAEPAXPAX0@Z
void Reg27M() {
    *(void**)0xcc6ad8 = (*(AfRegistrar**)0x00cc1b04)->Register((void*)0xbf0b1c, (void*)0x7e85c0);
}

// FUNCTION: SpinTires.exe 0x007e4b30 ?InvSqrtA@exe_af@@YAMM@Z size=30
// RELOC: 0x5 REL32 __CIsqrt
float InvSqrtA(float x) {
    return 1.0f / sqrtf(x);
}

// FUNCTION: SpinTires.exe 0x007ef970 ?InvSqrtB@exe_af@@YAMM@Z size=30
// RELOC: 0x5 REL32 __CIsqrt
float InvSqrtB(float x) {
    return 1.0f / sqrtf(x);
}

// FUNCTION: SpinTires.exe 0x007f0420 ?InvSqrtC@exe_af@@YAMM@Z size=30
// RELOC: 0x5 REL32 __CIsqrt
float InvSqrtC(float x) {
    return 1.0f / sqrtf(x);
}

// FUNCTION: SpinTires.exe 0x007f2fc0 ?InvSqrtD@exe_af@@YAMM@Z size=30
// RELOC: 0x5 REL32 __CIsqrt
float InvSqrtD(float x) {
    return 1.0f / sqrtf(x);
}

// FUNCTION: SpinTires.exe 0x007f3690 ?InvSqrtE@exe_af@@YAMM@Z size=30
// RELOC: 0x5 REL32 __CIsqrt
float InvSqrtE(float x) {
    return 1.0f / sqrtf(x);
}

// FUNCTION: SpinTires.exe 0x007f46c0 ?InvSqrtF@exe_af@@YAMM@Z size=30
// RELOC: 0x5 REL32 __CIsqrt
float InvSqrtF(float x) {
    return 1.0f / sqrtf(x);
}

// FUNCTION: SpinTires.exe 0x007f4d70 ?InvSqrtG@exe_af@@YAMM@Z size=30
// RELOC: 0x5 REL32 __CIsqrt
float InvSqrtG(float x) {
    return 1.0f / sqrtf(x);
}

// FUNCTION: SpinTires.exe 0x007f60c0 ?InvSqrtH@exe_af@@YAMM@Z size=30
// RELOC: 0x5 REL32 __CIsqrt
float InvSqrtH(float x) {
    return 1.0f / sqrtf(x);
}

// FUNCTION: SpinTires.exe 0x007f6940 ?InvSqrtI@exe_af@@YAMM@Z size=30
// RELOC: 0x5 REL32 __CIsqrt
float InvSqrtI(float x) {
    return 1.0f / sqrtf(x);
}

// FUNCTION: SpinTires.exe 0x007f79b0 ?InvSqrtJ@exe_af@@YAMM@Z size=30
// RELOC: 0x5 REL32 __CIsqrt
float InvSqrtJ(float x) {
    return 1.0f / sqrtf(x);
}

// FUNCTION: SpinTires.exe 0x007fc2e0 ?InvSqrtK@exe_af@@YAMM@Z size=30
// RELOC: 0x5 REL32 __CIsqrt
float InvSqrtK(float x) {
    return 1.0f / sqrtf(x);
}

// FUNCTION: SpinTires.exe 0x007e2eb0 ?SqrtA@exe_af@@YAMM@Z size=18
// RELOC: 0x5 REL32 __CIsqrt
float SqrtA(float x) {
    return sqrtf(x);
}

// FUNCTION: SpinTires.exe 0x007e4b10 ?SqrtB@exe_af@@YAMM@Z size=18
// RELOC: 0x5 REL32 __CIsqrt
float SqrtB(float x) {
    return sqrtf(x);
}

// FUNCTION: SpinTires.exe 0x007ef950 ?SqrtC@exe_af@@YAMM@Z size=18
// RELOC: 0x5 REL32 __CIsqrt
float SqrtC(float x) {
    return sqrtf(x);
}

// FUNCTION: SpinTires.exe 0x007f0400 ?SqrtD@exe_af@@YAMM@Z size=18
// RELOC: 0x5 REL32 __CIsqrt
float SqrtD(float x) {
    return sqrtf(x);
}

// FUNCTION: SpinTires.exe 0x007f2fa0 ?SqrtE@exe_af@@YAMM@Z size=18
// RELOC: 0x5 REL32 __CIsqrt
float SqrtE(float x) {
    return sqrtf(x);
}

// FUNCTION: SpinTires.exe 0x007f3670 ?SqrtF@exe_af@@YAMM@Z size=18
// RELOC: 0x5 REL32 __CIsqrt
float SqrtF(float x) {
    return sqrtf(x);
}

// FUNCTION: SpinTires.exe 0x007f3fd0 ?SqrtG@exe_af@@YAMM@Z size=18
// RELOC: 0x5 REL32 __CIsqrt
float SqrtG(float x) {
    return sqrtf(x);
}

// FUNCTION: SpinTires.exe 0x007f46a0 ?SqrtH@exe_af@@YAMM@Z size=18
// RELOC: 0x5 REL32 __CIsqrt
float SqrtH(float x) {
    return sqrtf(x);
}

// FUNCTION: SpinTires.exe 0x007f4d50 ?SqrtI@exe_af@@YAMM@Z size=18
// RELOC: 0x5 REL32 __CIsqrt
float SqrtI(float x) {
    return sqrtf(x);
}

// FUNCTION: SpinTires.exe 0x007f60a0 ?SqrtJ@exe_af@@YAMM@Z size=18
// RELOC: 0x5 REL32 __CIsqrt
float SqrtJ(float x) {
    return sqrtf(x);
}

// FUNCTION: SpinTires.exe 0x007f6920 ?SqrtK@exe_af@@YAMM@Z size=18
// RELOC: 0x5 REL32 __CIsqrt
float SqrtK(float x) {
    return sqrtf(x);
}

// FUNCTION: SpinTires.exe 0x007f7990 ?SqrtL@exe_af@@YAMM@Z size=18
// RELOC: 0x5 REL32 __CIsqrt
float SqrtL(float x) {
    return sqrtf(x);
}

// FUNCTION: SpinTires.exe 0x007fc2c0 ?SqrtM@exe_af@@YAMM@Z size=18
// RELOC: 0x5 REL32 __CIsqrt
float SqrtM(float x) {
    return sqrtf(x);
}

// FUNCTION: SpinTires.exe 0x007e2860 ?Destroy@AfDestruct143@exe_af@@QAEXXZ size=143
// RELOC: 0x13 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x1e DIR32 __imp__TlsGetValue@4
// RELOC: 0x4f REL32 ?Alloc@AfTlsAlloc@exe_af@@QAEXPAXI@Z
// RELOC: 0x68 DIR32 _g_ExeAf_00C9D034
// RELOC: 0x7d DIR32 _g_ExeAf_00C9D034
void AfDestruct143::Destroy() {
    void* p = m_tail;
    if (p == m_data) {
        m_count = 0;
    }
    u32 n = m_n;
    AfTlsArena* a = (AfTlsArena*)TlsGetValue(g_ExeAf_TlsIndex);
    u32 bytes = (n * 4 + 0x7f) & ~0x7fu;
    u32 aligned = (bytes + 0xf) & ~0xfu;
    if ((s32)bytes <= (s32)a->m_limit && (u32)p + aligned == a->m_cur && a->m_guard != (u32)p) {
        a->m_cur = (u32)p;
    } else {
        ((AfTlsAlloc*)a)->Alloc(p, aligned);
    }
    m_count = 0;
    u32 cap = m_capacity;
    u32 own = 0x80000000u;
    if (!(cap & own)) {
        AF_DEALLOC_CALL(m_data, (cap & 0x3fffffffu) * 4u);
    }
    m_capacity = own;
    m_data = 0;
}

// FUNCTION: SpinTires.exe 0x007fbb70 ?DestroyB@AfDestruct143@exe_af@@QAEXXZ size=143
// RELOC: 0x13 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x1e DIR32 __imp__TlsGetValue@4
// RELOC: 0x4f REL32 ?Alloc@AfTlsAlloc@exe_af@@QAEXPAXI@Z
// RELOC: 0x68 DIR32 _g_ExeAf_00C9D034
// RELOC: 0x7d DIR32 _g_ExeAf_00C9D034
void AfDestruct143::DestroyB() {
    void* p = m_tail;
    if (p == m_data) {
        m_count = 0;
    }
    u32 n = m_n;
    AfTlsArena* a = (AfTlsArena*)TlsGetValue(g_ExeAf_TlsIndex);
    u32 bytes = (n * 4 + 0x7f) & ~0x7fu;
    u32 aligned = (bytes + 0xf) & ~0xfu;
    if ((s32)bytes <= (s32)a->m_limit && (u32)p + aligned == a->m_cur && a->m_guard != (u32)p) {
        a->m_cur = (u32)p;
    } else {
        ((AfTlsAlloc*)a)->Alloc(p, aligned);
    }
    m_count = 0;
    u32 cap = m_capacity;
    u32 own = 0x80000000u;
    if (!(cap & own)) {
        AF_DEALLOC_CALL(m_data, (cap & 0x3fffffffu) * 4u);
    }
    m_capacity = own;
    m_data = 0;
}

// FUNCTION: SpinTires.exe 0x007fbd80 ?DestroyC@AfDestruct143@exe_af@@QAEXXZ size=143
// RELOC: 0x13 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x1e DIR32 __imp__TlsGetValue@4
// RELOC: 0x4f REL32 ?Alloc@AfTlsAlloc@exe_af@@QAEXPAXI@Z
// RELOC: 0x68 DIR32 _g_ExeAf_00C9D034
// RELOC: 0x7d DIR32 _g_ExeAf_00C9D034
void AfDestruct143::DestroyC() {
    void* p = m_tail;
    if (p == m_data) {
        m_count = 0;
    }
    u32 n = m_n;
    AfTlsArena* a = (AfTlsArena*)TlsGetValue(g_ExeAf_TlsIndex);
    u32 bytes = (n * 4 + 0x7f) & ~0x7fu;
    u32 aligned = (bytes + 0xf) & ~0xfu;
    if ((s32)bytes <= (s32)a->m_limit && (u32)p + aligned == a->m_cur && a->m_guard != (u32)p) {
        a->m_cur = (u32)p;
    } else {
        ((AfTlsAlloc*)a)->Alloc(p, aligned);
    }
    m_count = 0;
    u32 cap = m_capacity;
    u32 own = 0x80000000u;
    if (!(cap & own)) {
        AF_DEALLOC_CALL(m_data, (cap & 0x3fffffffu) * 4u);
    }
    m_capacity = own;
    m_data = 0;
}


extern "C" void* __cdecl FUN_005973d0(void* a, void* b, u32 n, u32 sz);

template<int Code>
void* Ensure49<Code>::Ensure(void* p2, u32 want) {
    u32 cap = m_capacity & 0x3fffffffu;
    if ((s32)cap < (s32)want) {
        u32 n = cap * 2;
        if ((s32)want >= (s32)n) n = want;
        return FUN_005973d0(p2, this, n, (u32)(Code / 100));
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x007e3be0 ?Ensure@?$Ensure49@$0CLMA@@exe_af@@QAEPAXPAXI@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
template void* Ensure49<11200>::Ensure(void*, u32);

// FUNCTION: SpinTires.exe 0x007e9e20 ?Ensure@?$Ensure49@$0BJB@@exe_af@@QAEPAXPAXI@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
template void* Ensure49<401>::Ensure(void*, u32);

// FUNCTION: SpinTires.exe 0x007ea160 ?Ensure@?$Ensure49@$0MIC@@exe_af@@QAEPAXPAXI@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
template void* Ensure49<3202>::Ensure(void*, u32);

// FUNCTION: SpinTires.exe 0x007ec150 ?Ensure@?$Ensure49@$0MID@@exe_af@@QAEPAXPAXI@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
template void* Ensure49<3203>::Ensure(void*, u32);

// FUNCTION: SpinTires.exe 0x007ed7e0 ?Ensure@?$Ensure49@$0GEE@@exe_af@@QAEPAXPAXI@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
template void* Ensure49<1604>::Ensure(void*, u32);

// FUNCTION: SpinTires.exe 0x007fb9c0 ?Ensure@?$Ensure49@$0CFIF@@exe_af@@QAEPAXPAXI@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
template void* Ensure49<9605>::Ensure(void*, u32);


// FUNCTION: SpinTires.exe 0x007e0900 ?RunA@Loop49Host@exe_af@@QAEXXZ size=49
// RELOC: 0x20 REL32 ?CallA@Loop49Base@exe_af@@QAEXPAX@Z
void Loop49Host::RunA() {
    Loop49Group* g = m_group;
    if (g) {
        u32 i = 0;
        if ((s32)g->m_count > 0) {
            Loop49Base* base = (Loop49Base*)((u8*)this - 8);
            do {
                base->CallA(g->m_items[i]);
                g = m_group;
                ++i;
            } while ((s32)i < (s32)g->m_count);
        }
    }
}

// FUNCTION: SpinTires.exe 0x007e1960 ?RunB@Loop49Host@exe_af@@QAEXXZ size=49
// RELOC: 0x20 REL32 ?CallB@Loop49Base@exe_af@@QAEXPAX@Z
void Loop49Host::RunB() {
    Loop49Group* g = m_group;
    if (g) {
        u32 i = 0;
        if ((s32)g->m_count > 0) {
            Loop49Base* base = (Loop49Base*)((u8*)this - 8);
            do {
                base->CallB(g->m_items[i]);
                g = m_group;
                ++i;
            } while ((s32)i < (s32)g->m_count);
        }
    }
}

// FUNCTION: SpinTires.exe 0x007e5c50 ?RunC@Loop49Host@exe_af@@QAEXXZ size=49
// RELOC: 0x20 REL32 ?CallC@Loop49Base@exe_af@@QAEXPAX@Z
void Loop49Host::RunC() {
    Loop49Group* g = m_group;
    if (g) {
        u32 i = 0;
        if ((s32)g->m_count > 0) {
            Loop49Base* base = (Loop49Base*)((u8*)this - 8);
            do {
                base->CallC(g->m_items[i]);
                g = m_group;
                ++i;
            } while ((s32)i < (s32)g->m_count);
        }
    }
}

// FUNCTION: SpinTires.exe 0x007e73a0 ?RunD@Loop49Host@exe_af@@QAEXXZ size=49
// RELOC: 0x20 REL32 ?CallD@Loop49Base@exe_af@@QAEXPAX@Z
void Loop49Host::RunD() {
    Loop49Group* g = m_group;
    if (g) {
        u32 i = 0;
        if ((s32)g->m_count > 0) {
            Loop49Base* base = (Loop49Base*)((u8*)this - 8);
            do {
                base->CallD(g->m_items[i]);
                g = m_group;
                ++i;
            } while ((s32)i < (s32)g->m_count);
        }
    }
}

template<int Code>
void Reserve53<Code>::ReserveA(void* p2, u32 want) {
    u32 cap = m_capacity & 0x3fffffffu;
    if ((s32)cap < (s32)want) {
        u32 n = cap * 2;
        if ((s32)want >= (s32)n) n = want;
        FUN_005973d0(p2, this, n, (u32)(Code / 100));
    }
    m_count = want;
}

template<int Code>
void Reserve53<Code>::ReserveB(u32 want) {
    u32 cap = m_capacity & 0x3fffffffu;
    if ((s32)cap < (s32)want) {
        u32 n = cap * 2;
        if ((s32)want >= (s32)n) n = want;
        FUN_005973d0(&g_ExeAf_00C9D034, this, n, (u32)(Code / 100));
    }
    m_count = want;
}

// FUNCTION: SpinTires.exe 0x007ea360 ?ReserveA@?$Reserve53@$0MIA@@exe_af@@QAEXPAXI@Z size=53
// RELOC: 0x26 REL32 _FUN_005973d0
template void Reserve53<3200>::ReserveA(void*, u32);

// FUNCTION: SpinTires.exe 0x007ea3c0 ?ReserveB@?$Reserve53@$0MIA@@exe_af@@QAEXI@Z size=53
// RELOC: 0x21 DIR32 _g_ExeAf_00C9D034
// RELOC: 0x26 REL32 _FUN_005973d0
template void Reserve53<3200>::ReserveB(u32);
// FUNCTION: SpinTires.exe 0x007ed890 ?ReserveA@?$Reserve53@$0GEA@@exe_af@@QAEXPAXI@Z size=53
// RELOC: 0x26 REL32 _FUN_005973d0
template void Reserve53<1600>::ReserveA(void*, u32);

// FUNCTION: SpinTires.exe 0x007fba00 ?ReserveA@?$Reserve53@$0CFIA@@exe_af@@QAEXPAXI@Z size=53
// RELOC: 0x26 REL32 _FUN_005973d0
template void Reserve53<9600>::ReserveA(void*, u32);

// FUNCTION: SpinTires.exe 0x007ed990 ?ReserveB@?$Reserve53@$0GEB@@exe_af@@QAEXI@Z size=53
// RELOC: 0x21 DIR32 _g_ExeAf_00C9D034
// RELOC: 0x26 REL32 _FUN_005973d0
template void Reserve53<1601>::ReserveB(u32);

// FUNCTION: SpinTires.exe 0x007fba80 ?ReserveB@?$Reserve53@$0CFIB@@exe_af@@QAEXI@Z size=53
// RELOC: 0x21 DIR32 _g_ExeAf_00C9D034
// RELOC: 0x26 REL32 _FUN_005973d0
template void Reserve53<9601>::ReserveB(u32);

// FUNCTION: SpinTires.exe 0x007e4090 ?Run@Loop50Host@exe_af@@QAEXXZ size=50
void Loop50Host::Run() {
    for (u32 i = 0; m_group && (s32)i < (s32)m_group->m_count; ++i) {
        m_cb.M(m_group->m_items[i]);
    }
}

// FUNCTION: SpinTires.exe 0x007e4c10 ?RunB@Loop50Host@exe_af@@QAEXXZ size=50
void Loop50Host::RunB() {
    for (u32 i = 0; m_group && (s32)i < (s32)m_group->m_count; ++i) {
        m_cb.M(m_group->m_items[i]);
    }
}

// FUNCTION: SpinTires.exe 0x007efa50 ?RunC@Loop50Host@exe_af@@QAEXXZ size=50
void Loop50Host::RunC() {
    for (u32 i = 0; m_group && (s32)i < (s32)m_group->m_count; ++i) {
        m_cb.M(m_group->m_items[i]);
    }
}


// FUNCTION: SpinTires.exe 0x007e1180 ?Tls28A@exe_af@@YAXPAX@Z size=28
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
void Tls28A(void* p) {
    Tls28Block* b = (Tls28Block*)TlsGetValue(g_ExeAf_TlsIndex);
    b->m_holder->M(p);
}

// FUNCTION: SpinTires.exe 0x007e5f10 ?Tls28B@exe_af@@YAXPAX@Z size=28
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
void Tls28B(void* p) {
    Tls28Block* b = (Tls28Block*)TlsGetValue(g_ExeAf_TlsIndex);
    b->m_holder->M(p);
}

// FUNCTION: SpinTires.exe 0x007e9f30 ?Tls28C@exe_af@@YAXPAX@Z size=28
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
void Tls28C(void* p) {
    Tls28Block* b = (Tls28Block*)TlsGetValue(g_ExeAf_TlsIndex);
    b->m_holder->M(p);
}

struct Pair8 { u32 a; u32 b; };

// FUNCTION: SpinTires.exe 0x007ef690 ?Copy8A@exe_af@@YAXPAXHPBUPair8@1@@Z size=41
void Copy8A(void* dst, int n, const Pair8* src) {
    if (n <= 0) return;
    u8* d = (u8*)dst;
    do {
        if (d) {
            ((Pair8*)d)->a = src->a;
            ((Pair8*)d)->b = src->b;
        }
        d += 8;
        --n;
    } while (n != 0);
}

// FUNCTION: SpinTires.exe 0x007f2790 ?Copy8B@exe_af@@YAXPAXHPBUPair8@1@@Z size=41
void Copy8B(void* dst, int n, const Pair8* src) {
    if (n <= 0) return;
    u8* d = (u8*)dst;
    do {
        if (d) {
            ((Pair8*)d)->a = src->a;
            ((Pair8*)d)->b = src->b;
        }
        d += 8;
        --n;
    } while (n != 0);
}

struct Search40 {
    u8 m_pad00[0x30];
    int** m_ptrs;                              // +0x30
    s32 m_count;                               // +0x34
    s32 Find(s32 key);
    s32 FindB(s32 key);
};
DECOMP_OFFSET_ASSERT(Search40, m_ptrs, 0x30);
DECOMP_OFFSET_ASSERT(Search40, m_count, 0x34);

// FUNCTION: SpinTires.exe 0x007e0420 ?Find@Search40@exe_af@@QAEHH@Z size=40
s32 Search40::Find(s32 key) {
    s32 n = m_count;
    s32 i = 0;
    if (n > 0) {
        int** p = m_ptrs;
        do {
            if (**p == key) return i;
            ++i;
            ++p;
        } while (i < n);
    }
    return -1;
}

// FUNCTION: SpinTires.exe 0x007e56b0 ?FindB@Search40@exe_af@@QAEHH@Z size=40
s32 Search40::FindB(s32 key) {
    s32 n = m_count;
    s32 i = 0;
    if (n > 0) {
        int** p = m_ptrs;
        do {
            if (**p == key) return i;
            ++i;
            ++p;
        } while (i < n);
    }
    return -1;
}


struct Alloc50Obj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual u32 AllocBytes(s32* bytes);        // +0x0c
};

struct Alloc50 {
    Alloc50Obj* m_vt;                          // +0x00
    void* Get(s32* out);
    void* GetB(s32* out);
};

// FUNCTION: SpinTires.exe 0x007e7d60 ?Get@Alloc50@exe_af@@QAEPAXPAH@Z size=50
void* Alloc50::Get(s32* out) {
    s32 bytes = (*out) * 4;
    u32 p = ((Alloc50Obj*)this)->AllocBytes(&bytes);
    *out = (s32)bytes / 4;
    return (void*)p;
}

// FUNCTION: SpinTires.exe 0x007e9ec0 ?GetB@Alloc50@exe_af@@QAEPAXPAH@Z size=50
void* Alloc50::GetB(s32* out) {
    s32 bytes = (*out) * 4;
    u32 p = ((Alloc50Obj*)this)->AllocBytes(&bytes);
    *out = (s32)bytes / 4;
    return (void*)p;
}

struct Find51 {
    s32* m_data;                               // +0x00
    s32 m_limit;                               // +0x04
    s32 Find(const s32* key, s32 start, s32 limit);
    s32 FindB(const s32* key, s32 start, s32 limit);
};
DECOMP_OFFSET_ASSERT(Find51, m_limit, 4);

// FUNCTION: SpinTires.exe 0x007e16a0 ?Find@Find51@exe_af@@QAEHPBHHH@Z size=51
s32 Find51::Find(const s32* key, s32 start, s32 limit) {
    if (limit < 0) limit = m_limit;
    if (start < limit) {
        s32 v = *key;
        s32* p = m_data + start;
        for (s32 i = start; i < limit; ++i, ++p) {
            if (*p == v) return i;
        }
    }
    return -1;
}

// FUNCTION: SpinTires.exe 0x007e1710 ?FindB@Find51@exe_af@@QAEHPBHHH@Z size=51
s32 Find51::FindB(const s32* key, s32 start, s32 limit) {
    if (limit < 0) limit = m_limit;
    if (start < limit) {
        s32 v = *key;
        s32* p = m_data + start;
        for (s32 i = start; i < limit; ++i, ++p) {
            if (*p == v) return i;
        }
    }
    return -1;
}

struct Release71 {
    void* m_vt;                                // +0x00
    u8 m_pad04[4];
    void* m_data;                              // +0x08
    u32 m_count;                               // +0x0c
    u32 m_capacity;                            // +0x10
    void Release();
    void ReleaseB();
};
DECOMP_OFFSET_ASSERT(Release71, m_data, 8);
DECOMP_OFFSET_ASSERT(Release71, m_capacity, 0x10);

// FUNCTION: SpinTires.exe 0x007ef890 ?Release@Release71@exe_af@@QAEXXZ size=71
// RELOC: 0x13 DIR32 _g_ExeAf_00C9D034
// RELOC: 0x2b DIR32 _g_ExeAf_00C9D034
void Release71::Release() {
    m_count = 0;
    u32 cap = m_capacity;
    if (!(cap & 0x80000000u)) {
        AF_DEALLOC_CALL(m_data, (cap & 0x3fffffffu) * 8u);
    }
    m_data = 0;
    m_capacity = 0x80000000u;
    m_vt = (void*)0xbece58;
}

// FUNCTION: SpinTires.exe 0x007f2990 ?ReleaseB@Release71@exe_af@@QAEXXZ size=71
// RELOC: 0x13 DIR32 _g_ExeAf_00C9D034
// RELOC: 0x2b DIR32 _g_ExeAf_00C9D034
void Release71::ReleaseB() {
    m_count = 0;
    u32 cap = m_capacity;
    if (!(cap & 0x80000000u)) {
        AF_DEALLOC_CALL(m_data, (cap & 0x3fffffffu) * 8u);
    }
    m_data = 0;
    m_capacity = 0x80000000u;
    m_vt = (void*)0xbece58;
}

// Multiple-inheritance adjustor thunks: shift `this` to the secondary base
// subobject and tail-jump to the overridden method (compiler-generated).
template<u32 Off> struct AdjBaseA {
    char m_pad[Off - 4];
    virtual void Method();
};
template<u32 Off> struct AdjBaseB {
    virtual void Method();
};

extern "C" void __fastcall FUN_007e07a0(void* self);
extern "C" void __fastcall FUN_007e15a0(void* self);
extern "C" void __fastcall FUN_007e1880(void* self);
extern "C" void __fastcall FUN_007e18f0(void* self);
extern "C" void __fastcall FUN_007e29e0(void* self);
extern "C" void __fastcall FUN_007e2e70(void* self);
extern "C" void __fastcall FUN_007e2ed0(void* self);
extern "C" void __fastcall FUN_007e2fc0(void* self);
extern "C" void __fastcall FUN_007e3ea0(void* self);
extern "C" void __fastcall FUN_007e4ad0(void* self);
extern "C" void __fastcall FUN_007e51b0(void* self);
extern "C" void __fastcall FUN_007e5360(void* self);
extern "C" void __fastcall FUN_007e5510(void* self);
extern "C" void __fastcall FUN_007e5af0(void* self);
extern "C" void __fastcall FUN_007e6260(void* self);
extern "C" void __fastcall FUN_007e6e40(void* self);
extern "C" void __fastcall FUN_007e6ec0(void* self);
extern "C" void __fastcall FUN_007e6fb0(void* self);
extern "C" void __fastcall FUN_007e7660(void* self);
extern "C" void __fastcall FUN_007e8140(void* self);
extern "C" void __fastcall FUN_007e87a0(void* self);
extern "C" void __fastcall FUN_007edea0(void* self);
extern "C" void __fastcall FUN_007f02c0(void* self);
extern "C" void __fastcall FUN_007f95f0(void* self);

// FUNCTION: SpinTires.exe 0x7e0940 ?Adj007e0940@exe_af@@YIXPAX@Z size=8
void __fastcall Adj007e0940(void* self) {
    FUN_007e07a0((char*)self + (-0x20));
}

struct Adj_007e1460 : AdjBaseA<0x20>, AdjBaseB<0x20> {
    void Method();
};
void Adj_007e1460::Method() { FUN_007e15a0(this); }
Adj_007e1460 g_adj_007e1460;

// FUNCTION: SpinTires.exe 0x7e1460 ?Method@Adj_007e1460@exe_af@@WCA@AEXXZ size=8
// RELOC: 0x4 REL32 ?Method@Adj_007e1460@exe_af@@UAEXXZ

struct Adj_007e1470 : AdjBaseA<0x8>, AdjBaseB<0x8> {
    void Method();
};
void Adj_007e1470::Method() { FUN_007e15a0(this); }
Adj_007e1470 g_adj_007e1470;

// FUNCTION: SpinTires.exe 0x7e1470 ?Method@Adj_007e1470@exe_af@@W7AEXXZ size=8
// RELOC: 0x4 REL32 ?Method@Adj_007e1470@exe_af@@UAEXXZ

struct Adj_007e1480 : AdjBaseA<0x28>, AdjBaseB<0x28> {
    void Method();
};
void Adj_007e1480::Method() { FUN_007e15a0(this); }
Adj_007e1480 g_adj_007e1480;

// FUNCTION: SpinTires.exe 0x7e1480 ?Method@Adj_007e1480@exe_af@@WCI@AEXXZ size=8
// RELOC: 0x4 REL32 ?Method@Adj_007e1480@exe_af@@UAEXXZ

struct Adj_007e1490 : AdjBaseA<0x2c>, AdjBaseB<0x2c> {
    void Method();
};
void Adj_007e1490::Method() { FUN_007e15a0(this); }
Adj_007e1490 g_adj_007e1490;

// FUNCTION: SpinTires.exe 0x7e1490 ?Method@Adj_007e1490@exe_af@@WCM@AEXXZ size=8
// RELOC: 0x4 REL32 ?Method@Adj_007e1490@exe_af@@UAEXXZ

// FUNCTION: SpinTires.exe 0x7e19a0 ?Adj007e19a0@exe_af@@YIXPAX@Z size=8
void __fastcall Adj007e19a0(void* self) {
    FUN_007e1880((char*)self + (-0x20));
}

// FUNCTION: SpinTires.exe 0x7e19b0 ?Adj007e19b0@exe_af@@YIXPAX@Z size=8
void __fastcall Adj007e19b0(void* self) {
    FUN_007e18f0((char*)self + (-0x20));
}

struct Adj_007e2630 : AdjBaseA<0x20>, AdjBaseB<0x20> {
    void Method();
};
void Adj_007e2630::Method() { FUN_007e29e0(this); }
Adj_007e2630 g_adj_007e2630;

// FUNCTION: SpinTires.exe 0x7e2630 ?Method@Adj_007e2630@exe_af@@WCA@AEXXZ size=8
// RELOC: 0x4 REL32 ?Method@Adj_007e2630@exe_af@@UAEXXZ

struct Adj_007e2640 : AdjBaseA<0x8>, AdjBaseB<0x8> {
    void Method();
};
void Adj_007e2640::Method() { FUN_007e29e0(this); }
Adj_007e2640 g_adj_007e2640;

// FUNCTION: SpinTires.exe 0x7e2640 ?Method@Adj_007e2640@exe_af@@W7AEXXZ size=8
// RELOC: 0x4 REL32 ?Method@Adj_007e2640@exe_af@@UAEXXZ

struct Adj_007e2650 : AdjBaseA<0x28>, AdjBaseB<0x28> {
    void Method();
};
void Adj_007e2650::Method() { FUN_007e29e0(this); }
Adj_007e2650 g_adj_007e2650;

// FUNCTION: SpinTires.exe 0x7e2650 ?Method@Adj_007e2650@exe_af@@WCI@AEXXZ size=8
// RELOC: 0x4 REL32 ?Method@Adj_007e2650@exe_af@@UAEXXZ

struct Adj_007e2660 : AdjBaseA<0x2c>, AdjBaseB<0x2c> {
    void Method();
};
void Adj_007e2660::Method() { FUN_007e29e0(this); }
Adj_007e2660 g_adj_007e2660;

// FUNCTION: SpinTires.exe 0x7e2660 ?Method@Adj_007e2660@exe_af@@WCM@AEXXZ size=8
// RELOC: 0x4 REL32 ?Method@Adj_007e2660@exe_af@@UAEXXZ

struct Adj_007e2df0 : AdjBaseA<0x20>, AdjBaseB<0x20> {
    void Method();
};
void Adj_007e2df0::Method() { FUN_007e2e70(this); }
Adj_007e2df0 g_adj_007e2df0;

// FUNCTION: SpinTires.exe 0x7e2df0 ?Method@Adj_007e2df0@exe_af@@WCA@AEXXZ size=8
// RELOC: 0x4 REL32 ?Method@Adj_007e2df0@exe_af@@UAEXXZ

struct Adj_007e2e00 : AdjBaseA<0x8>, AdjBaseB<0x8> {
    void Method();
};
void Adj_007e2e00::Method() { FUN_007e2e70(this); }
Adj_007e2e00 g_adj_007e2e00;

// FUNCTION: SpinTires.exe 0x7e2e00 ?Method@Adj_007e2e00@exe_af@@W7AEXXZ size=8
// RELOC: 0x4 REL32 ?Method@Adj_007e2e00@exe_af@@UAEXXZ

// FUNCTION: SpinTires.exe 0x7e30f0 ?Adj007e30f0@exe_af@@YIXPAX@Z size=8
void __fastcall Adj007e30f0(void* self) {
    FUN_007e2ed0((char*)self + (-0x20));
}

// FUNCTION: SpinTires.exe 0x7e3100 ?Adj007e3100@exe_af@@YIXPAX@Z size=8
void __fastcall Adj007e3100(void* self) {
    FUN_007e2fc0((char*)self + (-0x20));
}

struct Adj_007e3e30 : AdjBaseA<0x2c>, AdjBaseB<0x2c> {
    void Method();
};
void Adj_007e3e30::Method() { FUN_007e3ea0(this); }
Adj_007e3e30 g_adj_007e3e30;

// FUNCTION: SpinTires.exe 0x7e3e30 ?Method@Adj_007e3e30@exe_af@@WCM@AEXXZ size=8
// RELOC: 0x4 REL32 ?Method@Adj_007e3e30@exe_af@@UAEXXZ

struct Adj_007e3e40 : AdjBaseA<0x20>, AdjBaseB<0x20> {
    void Method();
};
void Adj_007e3e40::Method() { FUN_007e3ea0(this); }
Adj_007e3e40 g_adj_007e3e40;

// FUNCTION: SpinTires.exe 0x7e3e40 ?Method@Adj_007e3e40@exe_af@@WCA@AEXXZ size=8
// RELOC: 0x4 REL32 ?Method@Adj_007e3e40@exe_af@@UAEXXZ

struct Adj_007e3e50 : AdjBaseA<0x8>, AdjBaseB<0x8> {
    void Method();
};
void Adj_007e3e50::Method() { FUN_007e3ea0(this); }
Adj_007e3e50 g_adj_007e3e50;

// FUNCTION: SpinTires.exe 0x7e3e50 ?Method@Adj_007e3e50@exe_af@@W7AEXXZ size=8
// RELOC: 0x4 REL32 ?Method@Adj_007e3e50@exe_af@@UAEXXZ

struct Adj_007e3e60 : AdjBaseA<0x28>, AdjBaseB<0x28> {
    void Method();
};
void Adj_007e3e60::Method() { FUN_007e3ea0(this); }
Adj_007e3e60 g_adj_007e3e60;

// FUNCTION: SpinTires.exe 0x7e3e60 ?Method@Adj_007e3e60@exe_af@@WCI@AEXXZ size=8
// RELOC: 0x4 REL32 ?Method@Adj_007e3e60@exe_af@@UAEXXZ

struct Adj_007e4a50 : AdjBaseA<0x20>, AdjBaseB<0x20> {
    void Method();
};
void Adj_007e4a50::Method() { FUN_007e4ad0(this); }
Adj_007e4a50 g_adj_007e4a50;

// FUNCTION: SpinTires.exe 0x7e4a50 ?Method@Adj_007e4a50@exe_af@@WCA@AEXXZ size=8
// RELOC: 0x4 REL32 ?Method@Adj_007e4a50@exe_af@@UAEXXZ

struct Adj_007e4a60 : AdjBaseA<0x8>, AdjBaseB<0x8> {
    void Method();
};
void Adj_007e4a60::Method() { FUN_007e4ad0(this); }
Adj_007e4a60 g_adj_007e4a60;

// FUNCTION: SpinTires.exe 0x7e4a60 ?Method@Adj_007e4a60@exe_af@@W7AEXXZ size=8
// RELOC: 0x4 REL32 ?Method@Adj_007e4a60@exe_af@@UAEXXZ

struct Adj_007e4a70 : AdjBaseA<0x28>, AdjBaseB<0x28> {
    void Method();
};
void Adj_007e4a70::Method() { FUN_007e4ad0(this); }
Adj_007e4a70 g_adj_007e4a70;

// FUNCTION: SpinTires.exe 0x7e4a70 ?Method@Adj_007e4a70@exe_af@@WCI@AEXXZ size=8
// RELOC: 0x4 REL32 ?Method@Adj_007e4a70@exe_af@@UAEXXZ

struct Adj_007e4a80 : AdjBaseA<0x2c>, AdjBaseB<0x2c> {
    void Method();
};
void Adj_007e4a80::Method() { FUN_007e4ad0(this); }
Adj_007e4a80 g_adj_007e4a80;

// FUNCTION: SpinTires.exe 0x7e4a80 ?Method@Adj_007e4a80@exe_af@@WCM@AEXXZ size=8
// RELOC: 0x4 REL32 ?Method@Adj_007e4a80@exe_af@@UAEXXZ

struct Adj_007e4a90 : AdjBaseA<0x30>, AdjBaseB<0x30> {
    void Method();
};
void Adj_007e4a90::Method() { FUN_007e4ad0(this); }
Adj_007e4a90 g_adj_007e4a90;

// FUNCTION: SpinTires.exe 0x7e4a90 ?Method@Adj_007e4a90@exe_af@@WDA@AEXXZ size=8
// RELOC: 0x4 REL32 ?Method@Adj_007e4a90@exe_af@@UAEXXZ

struct Adj_007e5150 : AdjBaseA<0x20>, AdjBaseB<0x20> {
    void Method();
};
void Adj_007e5150::Method() { FUN_007e51b0(this); }
Adj_007e5150 g_adj_007e5150;

// FUNCTION: SpinTires.exe 0x7e5150 ?Method@Adj_007e5150@exe_af@@WCA@AEXXZ size=8
// RELOC: 0x4 REL32 ?Method@Adj_007e5150@exe_af@@UAEXXZ

struct Adj_007e5160 : AdjBaseA<0x8>, AdjBaseB<0x8> {
    void Method();
};
void Adj_007e5160::Method() { FUN_007e51b0(this); }
Adj_007e5160 g_adj_007e5160;

// FUNCTION: SpinTires.exe 0x7e5160 ?Method@Adj_007e5160@exe_af@@W7AEXXZ size=8
// RELOC: 0x4 REL32 ?Method@Adj_007e5160@exe_af@@UAEXXZ

struct Adj_007e5170 : AdjBaseA<0x28>, AdjBaseB<0x28> {
    void Method();
};
void Adj_007e5170::Method() { FUN_007e51b0(this); }
Adj_007e5170 g_adj_007e5170;

// FUNCTION: SpinTires.exe 0x7e5170 ?Method@Adj_007e5170@exe_af@@WCI@AEXXZ size=8
// RELOC: 0x4 REL32 ?Method@Adj_007e5170@exe_af@@UAEXXZ

struct Adj_007e52d0 : AdjBaseA<0x8>, AdjBaseB<0x8> {
    void Method();
};
void Adj_007e52d0::Method() { FUN_007e5360(this); }
Adj_007e52d0 g_adj_007e52d0;

// FUNCTION: SpinTires.exe 0x7e52d0 ?Method@Adj_007e52d0@exe_af@@W7AEXXZ size=8
// RELOC: 0x4 REL32 ?Method@Adj_007e52d0@exe_af@@UAEXXZ

struct Adj_007e52e0 : AdjBaseA<0x28>, AdjBaseB<0x28> {
    void Method();
};
void Adj_007e52e0::Method() { FUN_007e5360(this); }
Adj_007e52e0 g_adj_007e52e0;

// FUNCTION: SpinTires.exe 0x7e52e0 ?Method@Adj_007e52e0@exe_af@@WCI@AEXXZ size=8
// RELOC: 0x4 REL32 ?Method@Adj_007e52e0@exe_af@@UAEXXZ

struct Adj_007e52f0 : AdjBaseA<0x20>, AdjBaseB<0x20> {
    void Method();
};
void Adj_007e52f0::Method() { FUN_007e5360(this); }
Adj_007e52f0 g_adj_007e52f0;

// FUNCTION: SpinTires.exe 0x7e52f0 ?Method@Adj_007e52f0@exe_af@@WCA@AEXXZ size=8
// RELOC: 0x4 REL32 ?Method@Adj_007e52f0@exe_af@@UAEXXZ

struct Adj_007e5480 : AdjBaseA<0x20>, AdjBaseB<0x20> {
    void Method();
};
void Adj_007e5480::Method() { FUN_007e5510(this); }
Adj_007e5480 g_adj_007e5480;

// FUNCTION: SpinTires.exe 0x7e5480 ?Method@Adj_007e5480@exe_af@@WCA@AEXXZ size=8
// RELOC: 0x4 REL32 ?Method@Adj_007e5480@exe_af@@UAEXXZ

struct Adj_007e5490 : AdjBaseA<0x8>, AdjBaseB<0x8> {
    void Method();
};
void Adj_007e5490::Method() { FUN_007e5510(this); }
Adj_007e5490 g_adj_007e5490;

// FUNCTION: SpinTires.exe 0x7e5490 ?Method@Adj_007e5490@exe_af@@W7AEXXZ size=8
// RELOC: 0x4 REL32 ?Method@Adj_007e5490@exe_af@@UAEXXZ

struct Adj_007e54a0 : AdjBaseA<0x28>, AdjBaseB<0x28> {
    void Method();
};
void Adj_007e54a0::Method() { FUN_007e5510(this); }
Adj_007e54a0 g_adj_007e54a0;

// FUNCTION: SpinTires.exe 0x7e54a0 ?Method@Adj_007e54a0@exe_af@@WCI@AEXXZ size=8
// RELOC: 0x4 REL32 ?Method@Adj_007e54a0@exe_af@@UAEXXZ

// FUNCTION: SpinTires.exe 0x7e5c90 ?Adj007e5c90@exe_af@@YIXPAX@Z size=8
void __fastcall Adj007e5c90(void* self) {
    FUN_007e5af0((char*)self + (-0x20));
}

struct Adj_007e6120 : AdjBaseA<0x20>, AdjBaseB<0x20> {
    void Method();
};
void Adj_007e6120::Method() { FUN_007e6260(this); }
Adj_007e6120 g_adj_007e6120;

// FUNCTION: SpinTires.exe 0x7e6120 ?Method@Adj_007e6120@exe_af@@WCA@AEXXZ size=8
// RELOC: 0x4 REL32 ?Method@Adj_007e6120@exe_af@@UAEXXZ

struct Adj_007e6130 : AdjBaseA<0x8>, AdjBaseB<0x8> {
    void Method();
};
void Adj_007e6130::Method() { FUN_007e6260(this); }
Adj_007e6130 g_adj_007e6130;

// FUNCTION: SpinTires.exe 0x7e6130 ?Method@Adj_007e6130@exe_af@@W7AEXXZ size=8
// RELOC: 0x4 REL32 ?Method@Adj_007e6130@exe_af@@UAEXXZ

struct Adj_007e6140 : AdjBaseA<0x28>, AdjBaseB<0x28> {
    void Method();
};
void Adj_007e6140::Method() { FUN_007e6260(this); }
Adj_007e6140 g_adj_007e6140;

// FUNCTION: SpinTires.exe 0x7e6140 ?Method@Adj_007e6140@exe_af@@WCI@AEXXZ size=8
// RELOC: 0x4 REL32 ?Method@Adj_007e6140@exe_af@@UAEXXZ

struct Adj_007e6150 : AdjBaseA<0x2c>, AdjBaseB<0x2c> {
    void Method();
};
void Adj_007e6150::Method() { FUN_007e6260(this); }
Adj_007e6150 g_adj_007e6150;

// FUNCTION: SpinTires.exe 0x7e6150 ?Method@Adj_007e6150@exe_af@@WCM@AEXXZ size=8
// RELOC: 0x4 REL32 ?Method@Adj_007e6150@exe_af@@UAEXXZ

struct Adj_007e6de0 : AdjBaseA<0x20>, AdjBaseB<0x20> {
    void Method();
};
void Adj_007e6de0::Method() { FUN_007e6e40(this); }
Adj_007e6de0 g_adj_007e6de0;

// FUNCTION: SpinTires.exe 0x7e6de0 ?Method@Adj_007e6de0@exe_af@@WCA@AEXXZ size=8
// RELOC: 0x4 REL32 ?Method@Adj_007e6de0@exe_af@@UAEXXZ

struct Adj_007e6df0 : AdjBaseA<0x8>, AdjBaseB<0x8> {
    void Method();
};
void Adj_007e6df0::Method() { FUN_007e6e40(this); }
Adj_007e6df0 g_adj_007e6df0;

// FUNCTION: SpinTires.exe 0x7e6df0 ?Method@Adj_007e6df0@exe_af@@W7AEXXZ size=8
// RELOC: 0x4 REL32 ?Method@Adj_007e6df0@exe_af@@UAEXXZ

struct Adj_007e6e00 : AdjBaseA<0x28>, AdjBaseB<0x28> {
    void Method();
};
void Adj_007e6e00::Method() { FUN_007e6e40(this); }
Adj_007e6e00 g_adj_007e6e00;

// FUNCTION: SpinTires.exe 0x7e6e00 ?Method@Adj_007e6e00@exe_af@@WCI@AEXXZ size=8
// RELOC: 0x4 REL32 ?Method@Adj_007e6e00@exe_af@@UAEXXZ

// FUNCTION: SpinTires.exe 0x7e73e0 ?Adj007e73e0@exe_af@@YIXPAX@Z size=8
void __fastcall Adj007e73e0(void* self) {
    FUN_007e6ec0((char*)self + (-0x20));
}

// FUNCTION: SpinTires.exe 0x7e73f0 ?Adj007e73f0@exe_af@@YIXPAX@Z size=8
void __fastcall Adj007e73f0(void* self) {
    FUN_007e6fb0((char*)self + (-0x20));
}

struct Adj_007e75f0 : AdjBaseA<0x8>, AdjBaseB<0x8> {
    void Method();
};
void Adj_007e75f0::Method() { FUN_007e7660(this); }
Adj_007e75f0 g_adj_007e75f0;

// FUNCTION: SpinTires.exe 0x7e75f0 ?Method@Adj_007e75f0@exe_af@@W7AEXXZ size=8
// RELOC: 0x4 REL32 ?Method@Adj_007e75f0@exe_af@@UAEXXZ

struct Adj_007e7600 : AdjBaseA<0x28>, AdjBaseB<0x28> {
    void Method();
};
void Adj_007e7600::Method() { FUN_007e7660(this); }
Adj_007e7600 g_adj_007e7600;

// FUNCTION: SpinTires.exe 0x7e7600 ?Method@Adj_007e7600@exe_af@@WCI@AEXXZ size=8
// RELOC: 0x4 REL32 ?Method@Adj_007e7600@exe_af@@UAEXXZ

struct Adj_007e7610 : AdjBaseA<0x2c>, AdjBaseB<0x2c> {
    void Method();
};
void Adj_007e7610::Method() { FUN_007e7660(this); }
Adj_007e7610 g_adj_007e7610;

// FUNCTION: SpinTires.exe 0x7e7610 ?Method@Adj_007e7610@exe_af@@WCM@AEXXZ size=8
// RELOC: 0x4 REL32 ?Method@Adj_007e7610@exe_af@@UAEXXZ

struct Adj_007e7620 : AdjBaseA<0x20>, AdjBaseB<0x20> {
    void Method();
};
void Adj_007e7620::Method() { FUN_007e7660(this); }
Adj_007e7620 g_adj_007e7620;

// FUNCTION: SpinTires.exe 0x7e7620 ?Method@Adj_007e7620@exe_af@@WCA@AEXXZ size=8
// RELOC: 0x4 REL32 ?Method@Adj_007e7620@exe_af@@UAEXXZ

struct Adj_007e80e0 : AdjBaseA<0x20>, AdjBaseB<0x20> {
    void Method();
};
void Adj_007e80e0::Method() { FUN_007e8140(this); }
Adj_007e80e0 g_adj_007e80e0;

// FUNCTION: SpinTires.exe 0x7e80e0 ?Method@Adj_007e80e0@exe_af@@WCA@AEXXZ size=8
// RELOC: 0x4 REL32 ?Method@Adj_007e80e0@exe_af@@UAEXXZ

struct Adj_007e80f0 : AdjBaseA<0x8>, AdjBaseB<0x8> {
    void Method();
};
void Adj_007e80f0::Method() { FUN_007e8140(this); }
Adj_007e80f0 g_adj_007e80f0;

// FUNCTION: SpinTires.exe 0x7e80f0 ?Method@Adj_007e80f0@exe_af@@W7AEXXZ size=8
// RELOC: 0x4 REL32 ?Method@Adj_007e80f0@exe_af@@UAEXXZ

struct Adj_007e8100 : AdjBaseA<0x28>, AdjBaseB<0x28> {
    void Method();
};
void Adj_007e8100::Method() { FUN_007e8140(this); }
Adj_007e8100 g_adj_007e8100;

// FUNCTION: SpinTires.exe 0x7e8100 ?Method@Adj_007e8100@exe_af@@WCI@AEXXZ size=8
// RELOC: 0x4 REL32 ?Method@Adj_007e8100@exe_af@@UAEXXZ

struct Adj_007e8740 : AdjBaseA<0x20>, AdjBaseB<0x20> {
    void Method();
};
void Adj_007e8740::Method() { FUN_007e87a0(this); }
Adj_007e8740 g_adj_007e8740;

// FUNCTION: SpinTires.exe 0x7e8740 ?Method@Adj_007e8740@exe_af@@WCA@AEXXZ size=8
// RELOC: 0x4 REL32 ?Method@Adj_007e8740@exe_af@@UAEXXZ

struct Adj_007e8750 : AdjBaseA<0x8>, AdjBaseB<0x8> {
    void Method();
};
void Adj_007e8750::Method() { FUN_007e87a0(this); }
Adj_007e8750 g_adj_007e8750;

// FUNCTION: SpinTires.exe 0x7e8750 ?Method@Adj_007e8750@exe_af@@W7AEXXZ size=8
// RELOC: 0x4 REL32 ?Method@Adj_007e8750@exe_af@@UAEXXZ

struct Adj_007e8760 : AdjBaseA<0x28>, AdjBaseB<0x28> {
    void Method();
};
void Adj_007e8760::Method() { FUN_007e87a0(this); }
Adj_007e8760 g_adj_007e8760;

// FUNCTION: SpinTires.exe 0x7e8760 ?Method@Adj_007e8760@exe_af@@WCI@AEXXZ size=8
// RELOC: 0x4 REL32 ?Method@Adj_007e8760@exe_af@@UAEXXZ

struct Adj_007eddf0 : AdjBaseA<0x20>, AdjBaseB<0x20> {
    void Method();
};
void Adj_007eddf0::Method() { FUN_007edea0(this); }
Adj_007eddf0 g_adj_007eddf0;

// FUNCTION: SpinTires.exe 0x7eddf0 ?Method@Adj_007eddf0@exe_af@@WCA@AEXXZ size=8
// RELOC: 0x4 REL32 ?Method@Adj_007eddf0@exe_af@@UAEXXZ

struct Adj_007ede00 : AdjBaseA<0x8>, AdjBaseB<0x8> {
    void Method();
};
void Adj_007ede00::Method() { FUN_007edea0(this); }
Adj_007ede00 g_adj_007ede00;

// FUNCTION: SpinTires.exe 0x7ede00 ?Method@Adj_007ede00@exe_af@@W7AEXXZ size=8
// RELOC: 0x4 REL32 ?Method@Adj_007ede00@exe_af@@UAEXXZ

struct Adj_007f0260 : AdjBaseA<0x20>, AdjBaseB<0x20> {
    void Method();
};
void Adj_007f0260::Method() { FUN_007f02c0(this); }
Adj_007f0260 g_adj_007f0260;

// FUNCTION: SpinTires.exe 0x7f0260 ?Method@Adj_007f0260@exe_af@@WCA@AEXXZ size=8
// RELOC: 0x4 REL32 ?Method@Adj_007f0260@exe_af@@UAEXXZ

struct Adj_007f0270 : AdjBaseA<0x8>, AdjBaseB<0x8> {
    void Method();
};
void Adj_007f0270::Method() { FUN_007f02c0(this); }
Adj_007f0270 g_adj_007f0270;

// FUNCTION: SpinTires.exe 0x7f0270 ?Method@Adj_007f0270@exe_af@@W7AEXXZ size=8
// RELOC: 0x4 REL32 ?Method@Adj_007f0270@exe_af@@UAEXXZ

struct Adj_007f0280 : AdjBaseA<0x28>, AdjBaseB<0x28> {
    void Method();
};
void Adj_007f0280::Method() { FUN_007f02c0(this); }
Adj_007f0280 g_adj_007f0280;

// FUNCTION: SpinTires.exe 0x7f0280 ?Method@Adj_007f0280@exe_af@@WCI@AEXXZ size=8
// RELOC: 0x4 REL32 ?Method@Adj_007f0280@exe_af@@UAEXXZ

struct Adj_007f95b0 : AdjBaseA<0x8>, AdjBaseB<0x8> {
    void Method();
};
void Adj_007f95b0::Method() { FUN_007f95f0(this); }
Adj_007f95b0 g_adj_007f95b0;

// FUNCTION: SpinTires.exe 0x7f95b0 ?Method@Adj_007f95b0@exe_af@@W7AEXXZ size=8
// RELOC: 0x4 REL32 ?Method@Adj_007f95b0@exe_af@@UAEXXZ

struct ReleaseFwd9A { void Run(int index); };
struct CondFwd1A { void Run(void* other); };
// ===== MI adjustor thunks / forwarding families (third-pass coverage) =====
extern "C" void __fastcall FUN_0065aa70(void* self);
// FUNCTION: SpinTires.exe 0x7e6c20 ?Fwd11_007e6c20@exe_af@@YIXPAX@Z size=11
// RELOC: 0x7 REL32 @FUN_0065aa70@4
void __fastcall Fwd11_007e6c20(void* self) { FUN_0065aa70((char*)self + 0xd0); }

// FUNCTION: SpinTires.exe 0x7e6cc0 ?Fwd11_007e6cc0@exe_af@@YIXPAX@Z size=11
// RELOC: 0x7 REL32 @FUN_0065aa70@4
void __fastcall Fwd11_007e6cc0(void* self) { FUN_0065aa70((char*)self + 0xd0); }

// FUNCTION: SpinTires.exe 0x7e6d50 ?Fwd11_007e6d50@exe_af@@YIXPAX@Z size=11
// RELOC: 0x7 REL32 @FUN_0065aa70@4
void __fastcall Fwd11_007e6d50(void* self) { FUN_0065aa70((char*)self + 0xd0); }

extern "C" void* __fastcall FUN_007f2a70(void* self);
// FUNCTION: SpinTires.exe 0x7e6b40 ?Init2_007e6b40@exe_af@@YIPAXPAX@Z size=12
// RELOC: 0x4 REL32 @FUN_007f2a70@4
void* __fastcall Init2_007e6b40(void* self) { FUN_007f2a70(self); return self; }

// FUNCTION: SpinTires.exe 0x7e6b50 ?Init2_007e6b50@exe_af@@YIPAXPAX@Z size=12
// RELOC: 0x4 REL32 @FUN_007f2a70@4
void* __fastcall Init2_007e6b50(void* self) { FUN_007f2a70(self); return self; }

// FUNCTION: SpinTires.exe 0x7e6b60 ?Init2_007e6b60@exe_af@@YIPAXPAX@Z size=12
// RELOC: 0x4 REL32 @FUN_007f2a70@4
void* __fastcall Init2_007e6b60(void* self) { FUN_007f2a70(self); return self; }

// FUNCTION: SpinTires.exe 0x7e6b70 ?Init2_007e6b70@exe_af@@YIPAXPAX@Z size=12
// RELOC: 0x4 REL32 @FUN_007f2a70@4
void* __fastcall Init2_007e6b70(void* self) { FUN_007f2a70(self); return self; }

// FUNCTION: SpinTires.exe 0x7e6b80 ?Init2_007e6b80@exe_af@@YIPAXPAX@Z size=12
// RELOC: 0x4 REL32 @FUN_007f2a70@4
void* __fastcall Init2_007e6b80(void* self) { FUN_007f2a70(self); return self; }

// FUNCTION: SpinTires.exe 0x7e6b90 ?Init2_007e6b90@exe_af@@YIPAXPAX@Z size=12
// RELOC: 0x4 REL32 @FUN_007f2a70@4
void* __fastcall Init2_007e6b90(void* self) { FUN_007f2a70(self); return self; }

// FUNCTION: SpinTires.exe 0x7e6ba0 ?Init2_007e6ba0@exe_af@@YIPAXPAX@Z size=12
// RELOC: 0x4 REL32 @FUN_007f2a70@4
void* __fastcall Init2_007e6ba0(void* self) { FUN_007f2a70(self); return self; }

// FUNCTION: SpinTires.exe 0x7e6bb0 ?Init2_007e6bb0@exe_af@@YIPAXPAX@Z size=12
// RELOC: 0x4 REL32 @FUN_007f2a70@4
void* __fastcall Init2_007e6bb0(void* self) { FUN_007f2a70(self); return self; }

// FUNCTION: SpinTires.exe 0x7e6bc0 ?Init2_007e6bc0@exe_af@@YIPAXPAX@Z size=12
// RELOC: 0x4 REL32 @FUN_007f2a70@4
void* __fastcall Init2_007e6bc0(void* self) { FUN_007f2a70(self); return self; }

extern "C" void __fastcall FUN_00655120(void* self);
// FUNCTION: SpinTires.exe 0x7e6c00 ?Init10_007e6c00@exe_af@@YIPAXPAX@Z size=23
// RELOC: 0x4 REL32 @FUN_007f2a70@4
// RELOC: 0xf REL32 @FUN_00655120@4
void* __fastcall Init10_007e6c00(void* self) {
    FUN_007f2a70(self);
    FUN_00655120((char*)self + 0xd0);
    return self;
}

// FUNCTION: SpinTires.exe 0x7e6ca0 ?Init10_007e6ca0@exe_af@@YIPAXPAX@Z size=23
// RELOC: 0x4 REL32 @FUN_007f2a70@4
// RELOC: 0xf REL32 @FUN_00655120@4
void* __fastcall Init10_007e6ca0(void* self) {
    FUN_007f2a70(self);
    FUN_00655120((char*)self + 0xd0);
    return self;
}

// FUNCTION: SpinTires.exe 0x7e6d30 ?Init10_007e6d30@exe_af@@YIPAXPAX@Z size=23
// RELOC: 0x4 REL32 @FUN_007f2a70@4
// RELOC: 0xf REL32 @FUN_00655120@4
void* __fastcall Init10_007e6d30(void* self) {
    FUN_007f2a70(self);
    FUN_00655120((char*)self + 0xd0);
    return self;
}

struct Ext753530_00751af0 { void __thiscall Accept(void* ptr); };
struct Ext753530_00751c30 { void __thiscall Accept(void* ptr); };
struct Ext753530_00753430 { void __thiscall Accept(void* ptr); };
struct Ext753530_00753530 { void __thiscall Accept(void* ptr); };
struct Host_CondFwd1_007e4b70 { void Run(void* other); };
// FUNCTION: SpinTires.exe 0x7e4b70 ?Run@Host_CondFwd1_007e4b70@exe_af@@QAEXPAX@Z size=38
// RELOC: 0x10 REL32 @FUN_00753530@8
// RELOC: 0x1f REL32 @FUN_00753530@8
void Host_CondFwd1_007e4b70::Run(void* other) {
    void* p = ((char*)this - 0x20) ? ((char*)this + 8) : 0;
    ((Ext753530_00753530*)other)->Accept(p);
}

struct Host_CondFwd1_007e4ba0 { void Run(void* other); };
// FUNCTION: SpinTires.exe 0x7e4ba0 ?Run@Host_CondFwd1_007e4ba0@exe_af@@QAEXPAX@Z size=38
// RELOC: 0x10 REL32 @FUN_00751c30@8
// RELOC: 0x1f REL32 @FUN_00751c30@8
void Host_CondFwd1_007e4ba0::Run(void* other) {
    void* p = ((char*)this - 0x20) ? ((char*)this + 8) : 0;
    ((Ext753530_00751c30*)other)->Accept(p);
}

struct Host_CondFwd1_007e62b0 { void Run(void* other); };
// FUNCTION: SpinTires.exe 0x7e62b0 ?Run@Host_CondFwd1_007e62b0@exe_af@@QAEXPAX@Z size=38
// RELOC: 0x10 REL32 @FUN_00753430@8
// RELOC: 0x1f REL32 @FUN_00753430@8
void Host_CondFwd1_007e62b0::Run(void* other) {
    void* p = ((char*)this - 0x20) ? ((char*)this + 8) : 0;
    ((Ext753530_00753430*)other)->Accept(p);
}

struct Host_CondFwd1_007e62e0 { void Run(void* other); };
// FUNCTION: SpinTires.exe 0x7e62e0 ?Run@Host_CondFwd1_007e62e0@exe_af@@QAEXPAX@Z size=38
// RELOC: 0x10 REL32 @FUN_00751af0@8
// RELOC: 0x1f REL32 @FUN_00751af0@8
void Host_CondFwd1_007e62e0::Run(void* other) {
    void* p = ((char*)this - 0x20) ? ((char*)this + 8) : 0;
    ((Ext753530_00751af0*)other)->Accept(p);
}

struct Host_CondFwd1_007e76b0 { void Run(void* other); };
// FUNCTION: SpinTires.exe 0x7e76b0 ?Run@Host_CondFwd1_007e76b0@exe_af@@QAEXPAX@Z size=38
// RELOC: 0x10 REL32 @FUN_00753430@8
// RELOC: 0x1f REL32 @FUN_00753430@8
void Host_CondFwd1_007e76b0::Run(void* other) {
    void* p = ((char*)this - 0x20) ? ((char*)this + 8) : 0;
    ((Ext753530_00753430*)other)->Accept(p);
}

struct Host_CondFwd1_007e76e0 { void Run(void* other); };
// FUNCTION: SpinTires.exe 0x7e76e0 ?Run@Host_CondFwd1_007e76e0@exe_af@@QAEXPAX@Z size=38
// RELOC: 0x10 REL32 @FUN_00751af0@8
// RELOC: 0x1f REL32 @FUN_00751af0@8
void Host_CondFwd1_007e76e0::Run(void* other) {
    void* p = ((char*)this - 0x20) ? ((char*)this + 8) : 0;
    ((Ext753530_00751af0*)other)->Accept(p);
}

struct Host_CondFwd1_007e8190 { void Run(void* other); };
// FUNCTION: SpinTires.exe 0x7e8190 ?Run@Host_CondFwd1_007e8190@exe_af@@QAEXPAX@Z size=38
// RELOC: 0x10 REL32 @FUN_00753430@8
// RELOC: 0x1f REL32 @FUN_00753430@8
void Host_CondFwd1_007e8190::Run(void* other) {
    void* p = ((char*)this - 0x20) ? ((char*)this + 8) : 0;
    ((Ext753530_00753430*)other)->Accept(p);
}

struct Host_CondFwd1_007e81c0 { void Run(void* other); };
// FUNCTION: SpinTires.exe 0x7e81c0 ?Run@Host_CondFwd1_007e81c0@exe_af@@QAEXPAX@Z size=38
// RELOC: 0x10 REL32 @FUN_00751af0@8
// RELOC: 0x1f REL32 @FUN_00751af0@8
void Host_CondFwd1_007e81c0::Run(void* other) {
    void* p = ((char*)this - 0x20) ? ((char*)this + 8) : 0;
    ((Ext753530_00751af0*)other)->Accept(p);
}

struct Host_CondFwd1_007ef9a0 { void Run(void* other); };
// FUNCTION: SpinTires.exe 0x7ef9a0 ?Run@Host_CondFwd1_007ef9a0@exe_af@@QAEXPAX@Z size=38
// RELOC: 0x10 REL32 @FUN_00753430@8
// RELOC: 0x1f REL32 @FUN_00753430@8
void Host_CondFwd1_007ef9a0::Run(void* other) {
    void* p = ((char*)this - 0x20) ? ((char*)this + 8) : 0;
    ((Ext753530_00753430*)other)->Accept(p);
}

struct Host_CondFwd1_007ef9d0 { void Run(void* other); };
// FUNCTION: SpinTires.exe 0x7ef9d0 ?Run@Host_CondFwd1_007ef9d0@exe_af@@QAEXPAX@Z size=38
// RELOC: 0x10 REL32 @FUN_00751af0@8
// RELOC: 0x1f REL32 @FUN_00751af0@8
void Host_CondFwd1_007ef9d0::Run(void* other) {
    void* p = ((char*)this - 0x20) ? ((char*)this + 8) : 0;
    ((Ext753530_00751af0*)other)->Accept(p);
}

extern "C" void __stdcall FUN_005bf070(void* alloc, void* a, void* b);
// Register/schedule residue: target `mov edx,[esp+0x4]; push edx` vs
// base `mov ecx,[esp+0x4]; push ecx` (98.6% near-match, LTCG coloring).
// FUNCTION: SpinTires.exe 0x7e1260 ?AllocFwd4_007e1260@exe_af@@YGXPAX0@Z size=23
// RELOC: 0x10 REL32 _FUN_005bf070@12
void __stdcall AllocFwd4_007e1260(void* a, void* b) { FUN_005bf070((void*)0x00c9d034, a, b); }

extern "C" void __stdcall FUN_005bfb80(void* alloc, void* a, void* b);
// Register/schedule residue: target `mov edx,[esp+0x4]; push edx` vs
// base `mov ecx,[esp+0x4]; push ecx` (98.6% near-match, LTCG coloring).
// FUNCTION: SpinTires.exe 0x7e1280 ?AllocFwd4_007e1280@exe_af@@YGXPAX0@Z size=23
// RELOC: 0x10 REL32 _FUN_005bfb80@12
void __stdcall AllocFwd4_007e1280(void* a, void* b) { FUN_005bfb80((void*)0x00c9d034, a, b); }

extern "C" void __stdcall FUN_005bf070(void* alloc, void* a, void* b);
// Register/schedule residue: target `mov edx,[esp+0x4]; push edx` vs
// base `mov ecx,[esp+0x4]; push ecx` (98.6% near-match, LTCG coloring).
// FUNCTION: SpinTires.exe 0x7e4960 ?AllocFwd4_007e4960@exe_af@@YGXPAX0@Z size=23
// RELOC: 0x10 REL32 _FUN_005bf070@12
void __stdcall AllocFwd4_007e4960(void* a, void* b) { FUN_005bf070((void*)0x00c9d034, a, b); }

extern "C" void __stdcall FUN_005bf070(void* alloc, void* a, void* b);
// Register/schedule residue: target `mov edx,[esp+0x4]; push edx` vs
// base `mov ecx,[esp+0x4]; push ecx` (98.6% near-match, LTCG coloring).
// FUNCTION: SpinTires.exe 0x7ed730 ?AllocFwd4_007ed730@exe_af@@YGXPAX0@Z size=23
// RELOC: 0x10 REL32 _FUN_005bf070@12
void __stdcall AllocFwd4_007ed730(void* a, void* b) { FUN_005bf070((void*)0x00c9d034, a, b); }

extern "C" void __stdcall FUN_007edca0(void* alloc, void* a, void* b);
// Register/schedule residue: target `mov edx,[esp+0x4]; push edx` vs
// base `mov ecx,[esp+0x4]; push ecx` (98.6% near-match, LTCG coloring).
// FUNCTION: SpinTires.exe 0x7edcc0 ?AllocFwd4_007edcc0@exe_af@@YGXPAX0@Z size=23
// RELOC: 0x10 REL32 _FUN_007edca0@12
void __stdcall AllocFwd4_007edcc0(void* a, void* b) { FUN_007edca0((void*)0x00c9d034, a, b); }

extern "C" void __cdecl FUN_00597460(void* alloc, void* vec, u32 elemSize);
// mov [eax],edx`; cl folds into `mov [eax+edx*4],ecx` (86.4% near-match).
struct Vec4A_007e12f0 { s32* m_data; u32 m_count; u32 m_capacity;
    void Push(void* alloc, const s32* src);
};
DECOMP_OFFSET_ASSERT(Vec4A_007e12f0, m_capacity, 8);
// FUNCTION: SpinTires.exe 0x7e12f0 ?Push@Vec4A_007e12f0@exe_af@@QAEXPAXPBH@Z size=55
// RELOC: 0x19 REL32 _FUN_00597460
void Vec4A_007e12f0::Push(void* alloc, const s32* src) {
    if (m_count == (m_capacity & 0x3fffffffu)) FUN_00597460(alloc, this, 4);
    s32* slot = m_data + m_count;
    s32* const* slotView = &slot;
    **slotView = *src;
    ++m_count;
}

// mov [eax],edx`; cl folds into `mov [eax+edx*4],ecx` (86.4% near-match).
struct Vec4A_007e2280 { s32* m_data; u32 m_count; u32 m_capacity;
    void Push(void* alloc, const s32* src);
};
DECOMP_OFFSET_ASSERT(Vec4A_007e2280, m_capacity, 8);
// FUNCTION: SpinTires.exe 0x7e2280 ?Push@Vec4A_007e2280@exe_af@@QAEXPAXPBH@Z size=55
// RELOC: 0x19 REL32 _FUN_00597460
void Vec4A_007e2280::Push(void* alloc, const s32* src) {
    if (m_count == (m_capacity & 0x3fffffffu)) FUN_00597460(alloc, this, 4);
    s32* slot = m_data + m_count;
    s32* const* slotView = &slot;
    **slotView = *src;
    ++m_count;
}

// mov [eax],edx`; cl folds into `mov [eax+edx*4],ecx` (86.4% near-match).
struct Vec4A_007e5fd0 { s32* m_data; u32 m_count; u32 m_capacity;
    void Push(void* alloc, const s32* src);
};
DECOMP_OFFSET_ASSERT(Vec4A_007e5fd0, m_capacity, 8);
// FUNCTION: SpinTires.exe 0x7e5fd0 ?Push@Vec4A_007e5fd0@exe_af@@QAEXPAXPBH@Z size=55
// RELOC: 0x19 REL32 _FUN_00597460
void Vec4A_007e5fd0::Push(void* alloc, const s32* src) {
    if (m_count == (m_capacity & 0x3fffffffu)) FUN_00597460(alloc, this, 4);
    s32* slot = m_data + m_count;
    s32* const* slotView = &slot;
    **slotView = *src;
    ++m_count;
}

// mov [eax],edx`; cl folds into `mov [eax+edx*4],ecx` (86.4% near-match).
struct Vec4A_007e9ff0 { s32* m_data; u32 m_count; u32 m_capacity;
    void Push(void* alloc, const s32* src);
};
DECOMP_OFFSET_ASSERT(Vec4A_007e9ff0, m_capacity, 8);
// FUNCTION: SpinTires.exe 0x7e9ff0 ?Push@Vec4A_007e9ff0@exe_af@@QAEXPAXPBH@Z size=55
// RELOC: 0x19 REL32 _FUN_00597460
void Vec4A_007e9ff0::Push(void* alloc, const s32* src) {
    if (m_count == (m_capacity & 0x3fffffffu)) FUN_00597460(alloc, this, 4);
    s32* slot = m_data + m_count;
    s32* const* slotView = &slot;
    **slotView = *src;
    ++m_count;
}

// mov [eax],edx`; cl folds into `mov [eax+edx*4],ecx` (86.4% near-match).
struct Vec4A_007ee1b0 { s32* m_data; u32 m_count; u32 m_capacity;
    void Push(void* alloc, const s32* src);
};
DECOMP_OFFSET_ASSERT(Vec4A_007ee1b0, m_capacity, 8);
// FUNCTION: SpinTires.exe 0x7ee1b0 ?Push@Vec4A_007ee1b0@exe_af@@QAEXPAXPBH@Z size=55
// RELOC: 0x19 REL32 _FUN_00597460
void Vec4A_007ee1b0::Push(void* alloc, const s32* src) {
    if (m_count == (m_capacity & 0x3fffffffu)) FUN_00597460(alloc, this, 4);
    s32* slot = m_data + m_count;
    s32* const* slotView = &slot;
    **slotView = *src;
    ++m_count;
}

// mov [eax],edx`; cl folds into `mov [edx+ecx*4],eax` (85.5% near-match).
struct Vec4B_007e1370 { s32* m_data; u32 m_count; u32 m_capacity;
    void Push(const s32* src);
};
DECOMP_OFFSET_ASSERT(Vec4B_007e1370, m_capacity, 8);
// FUNCTION: SpinTires.exe 0x7e1370 ?Push@Vec4B_007e1370@exe_af@@QAEXPBH@Z size=55
// RELOC: 0x14 DIR32 _g_ExeAf_00C9D034
// RELOC: 0x19 REL32 _FUN_00597460
void Vec4B_007e1370::Push(const s32* src) {
    if (m_count == (m_capacity & 0x3fffffffu)) FUN_00597460(&g_ExeAf_00C9D034, this, 4);
    s32* slot = m_data + m_count;
    s32* const* slotView = &slot;
    **slotView = *src;
    ++m_count;
}

// mov [eax],edx`; cl folds into `mov [edx+ecx*4],eax` (85.5% near-match).
struct Vec4B_007e2460 { s32* m_data; u32 m_count; u32 m_capacity;
    void Push(const s32* src);
};
DECOMP_OFFSET_ASSERT(Vec4B_007e2460, m_capacity, 8);
// FUNCTION: SpinTires.exe 0x7e2460 ?Push@Vec4B_007e2460@exe_af@@QAEXPBH@Z size=55
// RELOC: 0x14 DIR32 _g_ExeAf_00C9D034
// RELOC: 0x19 REL32 _FUN_00597460
void Vec4B_007e2460::Push(const s32* src) {
    if (m_count == (m_capacity & 0x3fffffffu)) FUN_00597460(&g_ExeAf_00C9D034, this, 4);
    s32* slot = m_data + m_count;
    s32* const* slotView = &slot;
    **slotView = *src;
    ++m_count;
}

// mov [eax],edx`; cl folds into `mov [edx+ecx*4],eax` (85.5% near-match).
struct Vec4B_007e6050 { s32* m_data; u32 m_count; u32 m_capacity;
    void Push(const s32* src);
};
DECOMP_OFFSET_ASSERT(Vec4B_007e6050, m_capacity, 8);
// FUNCTION: SpinTires.exe 0x7e6050 ?Push@Vec4B_007e6050@exe_af@@QAEXPBH@Z size=55
// RELOC: 0x14 DIR32 _g_ExeAf_00C9D034
// RELOC: 0x19 REL32 _FUN_00597460
void Vec4B_007e6050::Push(const s32* src) {
    if (m_count == (m_capacity & 0x3fffffffu)) FUN_00597460(&g_ExeAf_00C9D034, this, 4);
    s32* slot = m_data + m_count;
    s32* const* slotView = &slot;
    **slotView = *src;
    ++m_count;
}

// mov [eax],edx`; cl folds into `mov [edx+ecx*4],eax` (85.5% near-match).
struct Vec4B_007ea270 { s32* m_data; u32 m_count; u32 m_capacity;
    void Push(const s32* src);
};
DECOMP_OFFSET_ASSERT(Vec4B_007ea270, m_capacity, 8);
// FUNCTION: SpinTires.exe 0x7ea270 ?Push@Vec4B_007ea270@exe_af@@QAEXPBH@Z size=55
// RELOC: 0x14 DIR32 _g_ExeAf_00C9D034
// RELOC: 0x19 REL32 _FUN_00597460
void Vec4B_007ea270::Push(const s32* src) {
    if (m_count == (m_capacity & 0x3fffffffu)) FUN_00597460(&g_ExeAf_00C9D034, this, 4);
    s32* slot = m_data + m_count;
    s32* const* slotView = &slot;
    **slotView = *src;
    ++m_count;
}

// mov [eax],edx`; cl folds into `mov [edx+ecx*4],eax` (85.5% near-match).
struct Vec4B_007ee860 { s32* m_data; u32 m_count; u32 m_capacity;
    void Push(const s32* src);
};
DECOMP_OFFSET_ASSERT(Vec4B_007ee860, m_capacity, 8);
// FUNCTION: SpinTires.exe 0x7ee860 ?Push@Vec4B_007ee860@exe_af@@QAEXPBH@Z size=55
// RELOC: 0x14 DIR32 _g_ExeAf_00C9D034
// RELOC: 0x19 REL32 _FUN_00597460
void Vec4B_007ee860::Push(const s32* src) {
    if (m_count == (m_capacity & 0x3fffffffu)) FUN_00597460(&g_ExeAf_00C9D034, this, 4);
    s32* slot = m_data + m_count;
    s32* const* slotView = &slot;
    **slotView = *src;
    ++m_count;
}

// Family 9 (3 x 21B, 0x7e1220/0x7e4940/0x7ed710) is LTCG-ABI blocked:
// target ends `pop esi; jmp @FUN_005bed80@8` (tail-call forwarding the
// caller stack arg), while single-TU MSVC9 emits `push eax; mov ecx,esi;
// call; pop esi; ret 4` (29 B, 39.3%).
// ===== second-wave small forwarding / initializer families =====
extern "C" void __fastcall FUN_006557d0(void* self);
extern "C" void __fastcall FUN_00654a60(void* self);
// FUNCTION: SpinTires.exe 0x7e6c30 ?Init4_007e6c30@exe_af@@YIPAXPAX@Z size=56
// RELOC: 0x4 REL32 @FUN_007f2a70@4
// RELOC: 0xf REL32 @FUN_006557d0@4
// RELOC: 0x1a REL32 @FUN_006557d0@4
// RELOC: 0x25 REL32 @FUN_006557d0@4
// RELOC: 0x30 REL32 @FUN_00654a60@4
void* __fastcall Init4_007e6c30(void* self) {
    FUN_007f2a70(self);
    FUN_006557d0((char*)self + 0xd0);
    FUN_006557d0((char*)self + 0x160);
    FUN_006557d0((char*)self + 0x1f0);
    FUN_00654a60((char*)self + 0x280);
    return self;
}

// FUNCTION: SpinTires.exe 0x7e6d60 ?Init4_007e6d60@exe_af@@YIPAXPAX@Z size=56
// RELOC: 0x4 REL32 @FUN_007f2a70@4
// RELOC: 0xf REL32 @FUN_006557d0@4
// RELOC: 0x1a REL32 @FUN_006557d0@4
// RELOC: 0x25 REL32 @FUN_006557d0@4
// RELOC: 0x30 REL32 @FUN_00654a60@4
void* __fastcall Init4_007e6d60(void* self) {
    FUN_007f2a70(self);
    FUN_006557d0((char*)self + 0xd0);
    FUN_006557d0((char*)self + 0x160);
    FUN_006557d0((char*)self + 0x1f0);
    FUN_00654a60((char*)self + 0x280);
    return self;
}

extern "C" void __fastcall FUN_0065aa70(void* self);
// FUNCTION: SpinTires.exe 0x7e6c70 ?Release6_007e6c70@exe_af@@YIXPAX@Z size=48
// RELOC: 0xa REL32 @FUN_0065aa70@4
// RELOC: 0x15 REL32 @FUN_0065aa70@4
// RELOC: 0x20 REL32 @FUN_0065aa70@4
// RELOC: 0x2c REL32 @FUN_0065aa70@4
void __fastcall Release6_007e6c70(void* self) {
    FUN_0065aa70((char*)self + 0x280);
    FUN_0065aa70((char*)self + 0x1f0);
    FUN_0065aa70((char*)self + 0x160);
    FUN_0065aa70((char*)self + 0xd0);
}

// FUNCTION: SpinTires.exe 0x7e6da0 ?Release6_007e6da0@exe_af@@YIXPAX@Z size=48
// RELOC: 0xa REL32 @FUN_0065aa70@4
// RELOC: 0x15 REL32 @FUN_0065aa70@4
// RELOC: 0x20 REL32 @FUN_0065aa70@4
// RELOC: 0x2c REL32 @FUN_0065aa70@4
void __fastcall Release6_007e6da0(void* self) {
    FUN_0065aa70((char*)self + 0x280);
    FUN_0065aa70((char*)self + 0x1f0);
    FUN_0065aa70((char*)self + 0x160);
    FUN_0065aa70((char*)self + 0xd0);
}

struct Ext10_Chain10_007e1030 { int __thiscall Find(void* arg); int __thiscall Use(int index); };
struct Host10_Chain10_007e1030 { void Run(void* arg); };
// FUNCTION: SpinTires.exe 0x7e1030 ?Run@Host10_Chain10_007e1030@exe_af@@QAEXPAX@Z size=32
// RELOC: 0xc REL32 @FUN_007e0420@8
// RELOC: 0x18 REL32 @FUN_007e0ea0@8
void Host10_Chain10_007e1030::Run(void* arg) {
    Ext10_Chain10_007e1030* base = (Ext10_Chain10_007e1030*)((char*)this - 0x20);
    int idx = base->Find(arg);
    if (idx >= 0) base->Use(idx);
}

struct Ext10_Chain10_007e5df0 { int __thiscall Find(void* arg); int __thiscall Use(int index); };
struct Host10_Chain10_007e5df0 { void Run(void* arg); };
// FUNCTION: SpinTires.exe 0x7e5df0 ?Run@Host10_Chain10_007e5df0@exe_af@@QAEXPAX@Z size=32
// RELOC: 0xc REL32 @FUN_007e56b0@8
// RELOC: 0x18 REL32 @FUN_007e5ca0@8
void Host10_Chain10_007e5df0::Run(void* arg) {
    Ext10_Chain10_007e5df0* base = (Ext10_Chain10_007e5df0*)((char*)this - 0x20);
    int idx = base->Find(arg);
    if (idx >= 0) base->Use(idx);
}

struct Host12_VtDel12_007e8860 { void* m_vt; void* Set(u8 flag); };
// FUNCTION: SpinTires.exe 0x7e8860 ?Set@Host12_VtDel12_007e8860@exe_af@@QAEPAXE@Z size=31
// RELOC: 0x12 REL32 ??3@YAXPAX@Z
void* Host12_VtDel12_007e8860::Set(u8 flag) {
    m_vt = (void*)0x00c0b0e8;
    if (flag & 1) ::operator delete(this);
    return this;
}

struct Host12_VtDel12_007e88d0 { void* m_vt; void* Set(u8 flag); };
// FUNCTION: SpinTires.exe 0x7e88d0 ?Set@Host12_VtDel12_007e88d0@exe_af@@QAEPAXE@Z size=31
// RELOC: 0x12 REL32 ??3@YAXPAX@Z
void* Host12_VtDel12_007e88d0::Set(u8 flag) {
    m_vt = (void*)0x00c0b0e8;
    if (flag & 1) ::operator delete(this);
    return this;
}


// ===== TLS / chained-call families (third pass) =====
extern "C" u32 g_ExeAf_00CBA834;
struct Ext3A_Host3_007eed10 { void __thiscall Step(void* p); };
struct Ext3B_Host3_007eed10 { void __thiscall Finish(void* p, void* arg); };
struct Host3_007eed10 { void Run(void* a, void* b); };
// FUNCTION: SpinTires.exe 0x7eed10 ?Run@Host3_007eed10@exe_af@@QAEXPAX0@Z size=38
// RELOC: 0xd REL32 ?Step@Ext3A_Host3_007eed10@exe_af@@QAEXPAX@Z
// RELOC: 0x1d REL32 ?Finish@Ext3B_Host3_007eed10@exe_af@@QAEXPAXPBX@Z
void Host3_007eed10::Run(void* a, void* b) {
    ((Ext3A_Host3_007eed10*)this)->Step((char*)a + 0x20);
    ((Ext3B_Host3_007eed10*)this)->Finish(*(void**)((char*)a + 0x18), b);
}

struct Ext3A_Host3_007eef60 { void __thiscall Step(void* p); };
struct Ext3B_Host3_007eef60 { void __thiscall Finish(void* p, void* arg); };
struct Host3_007eef60 { void Run(void* a, void* b); };
// FUNCTION: SpinTires.exe 0x7eef60 ?Run@Host3_007eef60@exe_af@@QAEXPAX0@Z size=38
// RELOC: 0xd REL32 ?Step@Ext3A_Host3_007eef60@exe_af@@QAEXPAX@Z
// RELOC: 0x1d REL32 ?Finish@Ext3B_Host3_007eef60@exe_af@@QAEXPAXPBX@Z
void Host3_007eef60::Run(void* a, void* b) {
    ((Ext3A_Host3_007eef60*)this)->Step((char*)a + 0x20);
    ((Ext3B_Host3_007eef60*)this)->Finish(*(void**)((char*)a + 0x18), b);
}

struct Ext3A_Host3_007eef90 { void __thiscall Step(void* p); };
struct Ext3B_Host3_007eef90 { void __thiscall Finish(void* p, void* arg); };
struct Host3_007eef90 { void Run(void* a, void* b); };
// FUNCTION: SpinTires.exe 0x7eef90 ?Run@Host3_007eef90@exe_af@@QAEXPAX0@Z size=38
// RELOC: 0xd REL32 ?Step@Ext3A_Host3_007eef90@exe_af@@QAEXPAX@Z
// RELOC: 0x1d REL32 ?Finish@Ext3B_Host3_007eef90@exe_af@@QAEXPAXPBX@Z
void Host3_007eef90::Run(void* a, void* b) {
    ((Ext3A_Host3_007eef90*)this)->Step((char*)a + 0x30);
    ((Ext3B_Host3_007eef90*)this)->Finish(*(void**)((char*)a + 0x14), b);
}

struct Ext7A_Host7_007e4030 { void __thiscall Apply(void* p); };
struct Ext7B_Host7_007e4030 { void __thiscall Release(void* p); };
struct Host7_007e4030 { void Run(void* arg); };
// FUNCTION: SpinTires.exe 0x7e4030 ?Run@Host7_007e4030@exe_af@@QAEXPAX@Z size=39
// RELOC: 0x15 REL32 ?Apply@Ext7A_Host7_007e4030@exe_af@@QAEXPAX@Z
// RELOC: 0x1e REL32 ?Release@Ext7B_Host7_007e4030@exe_af@@QAEXPAX@Z
void Host7_007e4030::Run(void* arg) {
    u32 d = (u32)this - 0x30;
    u32 mask = (u32)this & ((s32)d ? 0xffffffffu : 0u);
    ((Ext7A_Host7_007e4030*)arg)->Apply((void*)mask);
    ((Ext7B_Host7_007e4030*)((char*)this + 4))->Release(arg);
}

struct Ext7A_Host7_007e4060 { void __thiscall Apply(void* p); };
struct Ext7B_Host7_007e4060 { void __thiscall Release(void* p); };
struct Host7_007e4060 { void Run(void* arg); };
// FUNCTION: SpinTires.exe 0x7e4060 ?Run@Host7_007e4060@exe_af@@QAEXPAX@Z size=39
// RELOC: 0x15 REL32 ?Apply@Ext7A_Host7_007e4060@exe_af@@QAEXPAX@Z
// RELOC: 0x1e REL32 ?Release@Ext7B_Host7_007e4060@exe_af@@QAEXPAX@Z
void Host7_007e4060::Run(void* arg) {
    u32 d = (u32)this - 0x30;
    u32 mask = (u32)this & ((s32)d ? 0xffffffffu : 0u);
    ((Ext7A_Host7_007e4060*)arg)->Apply((void*)mask);
    ((Ext7B_Host7_007e4060*)((char*)this + 4))->Release(arg);
}

struct AfDeallocVt8 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Dealloc(void* p, u32 size);
};
struct TlsHolder8 {
    u8 m_pad[0x2c];                    // +0x00
    AfDeallocVt8* m_alloc;             // +0x2c
};
DECOMP_OFFSET_ASSERT(TlsHolder8, m_alloc, 0x2c);
// FUNCTION: SpinTires.exe 0x7e11a0 ?Free8_007e11a0@exe_af@@YAXPAX@Z size=36
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
void __cdecl Free8_007e11a0(void* p) {
    if (p) {
        TlsHolder8* tls = (TlsHolder8*)TlsGetValue(g_ExeAf_00CBA834);
        tls->m_alloc->Dealloc(p, 0x10);
    }
}

// FUNCTION: SpinTires.exe 0x7e5f30 ?Free8_007e5f30@exe_af@@YAXPAX@Z size=36
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
void __cdecl Free8_007e5f30(void* p) {
    if (p) {
        TlsHolder8* tls = (TlsHolder8*)TlsGetValue(g_ExeAf_00CBA834);
        tls->m_alloc->Dealloc(p, 0x10);
    }
}

// FUNCTION: SpinTires.exe 0x007ede10 ?Free4_007ede10@exe_af@@YAXPAX@Z size=36
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
void __cdecl Free4_007ede10(void* p) {
    if (p) {
        TlsHolder8* tls = (TlsHolder8*)TlsGetValue(g_ExeAf_00CBA834);
        tls->m_alloc->Dealloc(p, 4);
    }
}

// Family 1 (2 x 58B, 0x007e2350/0x007fb860) TLS bump allocator:
// register/schedule residue (65.5% near-match): target keeps the TLS
// block in ECX and the advanced cursor in ESI (`mov ecx,eax; lea esi,[eax+edx]`),
// while single-TU cl.exe keeps the block in EAX and the cursor in EDX.
// ===== scaled-index virtual dispatch (6 x 18-24B) and 5-arg forwarders (2 x 30B) =====
struct VtSlot4 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Call(u32 pad, u32 index); // vtable slot 4 (+0x10)
    void Call70(u32 pad, u32 index);
    void Call10(u32 pad, u32 index);
    void Call20(u32 pad, u32 index);
    void Call30(u32 pad, u32 index);
    void Call28(u32 pad, u32 index);
    void CallE0(u32 pad, u32 index);
};
// FUNCTION: SpinTires.exe 0x7e3b00 ?Call70@VtSlot4@exe_af@@QAEXII@Z size=18
void VtSlot4::Call70(u32 pad, u32 index) { Call(pad, index * 0x70); }

// FUNCTION: SpinTires.exe 0x7ec130 ?Call10@VtSlot4@exe_af@@QAEXII@Z size=18
void VtSlot4::Call10(u32 pad, u32 index) { Call(pad, index * 0x10); }

// FUNCTION: SpinTires.exe 0x7f9260 ?Call20@VtSlot4@exe_af@@QAEXII@Z size=18
void VtSlot4::Call20(u32 pad, u32 index) { Call(pad, index * 0x20); }

// FUNCTION: SpinTires.exe 0x7f92c0 ?Call30@VtSlot4@exe_af@@QAEXII@Z size=21
void VtSlot4::Call30(u32 pad, u32 index) { Call(pad, index * 0x30); }

// FUNCTION: SpinTires.exe 0x7f92f0 ?Call28@VtSlot4@exe_af@@QAEXII@Z size=24
void VtSlot4::Call28(u32 pad, u32 index) { Call(pad, index * 0x28); }

// FUNCTION: SpinTires.exe 0x7f9340 ?CallE0@VtSlot4@exe_af@@QAEXII@Z size=21
void VtSlot4::CallE0(u32 pad, u32 index) { Call(pad, index * 0xe0); }

// Register/schedule residue on 5-arg forwarders (79.9% near-match):
// target reloads arg3 into EDX (`mov edx,[esp+0xc]; push edx`), cl uses ECX.
extern "C" void __stdcall FUN_007ea030(void*, void*, u32, void*, void*);
extern "C" void __stdcall FUN_007eda70(void*, void*, u32, void*, void*);
// FUNCTION: SpinTires.exe 0x7ea2b0 ?Fwd5_007ea2b0@exe_af@@YGXPAX000@Z size=30
// RELOC: 0x17 REL32 _FUN_007ea030@20
void __stdcall Fwd5_007ea2b0(void* a, void* b, void* c, void* d) {
    FUN_007ea030(a, b, 0, c, d);
}

// FUNCTION: SpinTires.exe 0x7edc40 ?Fwd5_007edc40@exe_af@@YGXPAX000@Z size=30
// RELOC: 0x17 REL32 _FUN_007eda70@20
void __stdcall Fwd5_007edc40(void* a, void* b, void* c, void* d) {
    FUN_007eda70(a, b, 0, c, d);
}


extern "C" void __fastcall FUN_008024e0(void* p);
struct VecRef4 { void* m_data; s32 m_count; };
// FUNCTION: SpinTires.exe 0x007fdca0 ?ReleaseVec@exe_af@@YGXPAX@Z size=37
// RELOC: 0x16 REL32 @FUN_008024e0@4
void __stdcall ReleaseVec(void* v) {
    VecRef4* vec = (VecRef4*)v;
    s32 n = vec->m_count;
    for (s32 i = 0; i < n; ++i) {
        FUN_008024e0(((void**)vec->m_data)[i]);
    }
}
// FUNCTION: SpinTires.exe 0x007fe580 ?ReleaseVecC@exe_af@@YAXPAX@Z size=35
// RELOC: 0x16 REL32 @FUN_008024e0@4
void __cdecl ReleaseVecC(void* v) {
    VecRef4* vec = (VecRef4*)v;
    s32 n = vec->m_count;
    for (s32 i = 0; i < n; ++i) {
        FUN_008024e0(((void**)vec->m_data)[i]);
    }
}

// ===== fourth-pass coverage: 82B chained vtable constructors (2 x 82B) =====
// Near-match (44.3% / 30.0%, 82 B exact length): scheduler residue — target
// emits `xor %eax,%eax; mov %eax,0x30(%esi); mov %eax,0x34(%esi)` after the
// seven vtable stores, while single-TU cl.exe hoists the zero stores right
// after the initial `call @FUN_007edd50@4`.
struct Ctor82Base { void Init(void* arg); };

template<u32 A28, u32 A2c, u32 V0, u32 V8, u32 V20, u32 V28, u32 V2c, int Tag>
struct Ctor82 {
    u32 m_0;                                   // +0x00
    u8 m_pad04[4];
    u32 m_8;                                   // +0x08
    u8 m_pad0c[0x14];
    u32 m_20;                                  // +0x20
    u8 m_pad24[4];
    u32 m_28;                                  // +0x28
    u32 m_2c;                                  // +0x2c
    u32 m_30;                                  // +0x30
    u32 m_34;                                  // +0x34
    u32 m_38;                                  // +0x38
    void* Init(void* arg);
};
typedef Ctor82<0, 0, 0, 0, 0, 0, 0, 0> Ctor82Probe;
DECOMP_OFFSET_ASSERT(Ctor82Probe, m_38, 0x38);

template<u32 A28, u32 A2c, u32 V0, u32 V8, u32 V20, u32 V28, u32 V2c, int Tag>
void* Ctor82<A28, A2c, V0, V8, V20, V28, V2c, Tag>::Init(void* arg) {
    ((Ctor82Base*)this)->Init(arg);
    u32* pair = (u32*)((char*)this + 0x28);
    pair[0] = A28;
    pair[1] = A2c;
    m_0 = V0;
    m_8 = V8;
    m_20 = V20;
    m_28 = V28;
    m_2c = V2c;
    *(unsigned __int64*)((char*)this + 0x30) = 0;
    m_38 = 0x80000000u;
    return this;
}

// FUNCTION: SpinTires.exe 0x007e1a20 ?Init@?$Ctor82@$0MAEPHA@$0LPNLOA@$0MALAAE@$0MAKPOA@$0MAKPNA@$0MAKPLE@$0MAKPKE@$00@exe_af@@QAEPAXPAX@Z size=82
// RELOC: 0x8 REL32 @FUN_007edd50@4
template void* Ctor82<0x00c04f8cu, 0x00bfdbe0u, 0x00c0aab4u, 0x00c0aa90u, 0x00c0aa80u, 0x00c0aa68u, 0x00c0aa58u, 0>::Init(void*);

// FUNCTION: SpinTires.exe 0x007e7480 ?Init@?$Ctor82@$0MAEPIM@$0LPNLOA@$0MAKKLE@$0MAKKJA@$0MAKKIA@$0MAKKGI@$0MAKKFI@$0A@@exe_af@@QAEPAXPAX@Z size=82
// RELOC: 0x8 REL32 @FUN_007edd50@4
template void* Ctor82<0x00c04f70u, 0x00bfdbe0u, 0x00c0b004u, 0x00c0afe0u, 0x00c0afd0u, 0x00c0afb4u, 0x00c0afa4u, 1>::Init(void*);

// ===== fourth-pass coverage: stdcall-mask vtable constructors (2 x 51B) =====
extern "C" void __stdcall FUN_007efa00(void* arg, u32 mask);

template<u32 Mask, u32 Vt0, u32 Vt8, u32 Vt20, u32 Vt28, int Tag>
struct Ctor51 {
    u32 m_0;                                   // +0x00
    u8 m_pad04[4];
    u32 m_8;                                   // +0x08
    u8 m_pad0c[0x14];
    u32 m_20;                                  // +0x20
    u8 m_pad24[4];
    u32 m_28;                                  // +0x28
    void* Init(void* arg);
};
typedef Ctor51<0, 0, 0, 0, 0, 0> Ctor51Probe;
DECOMP_OFFSET_ASSERT(Ctor51Probe, m_28, 0x28);

template<u32 Mask, u32 Vt0, u32 Vt8, u32 Vt20, u32 Vt28, int Tag>
void* Ctor51<Mask, Vt0, Vt8, Vt20, Vt28, Tag>::Init(void* arg) {
    FUN_007efa00(arg, Mask);
    m_0 = Vt0;
    m_8 = Vt8;
    m_20 = Vt20;
    m_28 = Vt28;
    return this;
}

// FUNCTION: SpinTires.exe 0x007e5200 ?Init@?$Ctor51@$0PPAAIAAA@$0MAKNMM@$0MAKNKI@$0MAKNJI@$0MAKNII@$0A@@exe_af@@QAEPAXPAX@Z size=51
// RELOC: 0xe REL32 _FUN_007efa00@8
template void* Ctor51<0xff008000u, 0x00c0adccu, 0x00c0ada8u, 0x00c0ad98u, 0x00c0ad88u, 0>::Init(void*);

// FUNCTION: SpinTires.exe 0x007e53b0 ?Init@?$Ctor51@$0PPAAAAPP@$0MAKODI@$0MAKOBE@$0MAKOAE@$0MAKNPE@$00@exe_af@@QAEPAXPAX@Z size=51
// RELOC: 0xe REL32 _FUN_007efa00@8
template void* Ctor51<0xff0000ffu, 0x00c0ae38u, 0x00c0ae14u, 0x00c0ae04u, 0x00c0adf4u, 1>::Init(void*);

// ===== fourth-pass coverage: multi-stage vtable installers (2 x 62B + 2 x 58B) =====
struct VtInstall {
    u32 m_vt;                                  // +0x00
    u8 m_pad04[5];
    u8 m_flag;                                 // +0x09
    u8 m_pad0a[0x0a];
    u32 m_14;                                  // +0x14
    u8 m_pad18[4];
    u32 m_1c;                                  // +0x1c
};
DECOMP_OFFSET_ASSERT(VtInstall, m_flag, 9);
DECOMP_OFFSET_ASSERT(VtInstall, m_14, 0x14);
DECOMP_OFFSET_ASSERT(VtInstall, m_1c, 0x1c);

template<u32 Vt, u32 Off, u8 FlagVal>
static __forceinline void ApplyVtStages(VtInstall* p, u32 flag) {
    p->m_vt = 0x00c0daa8u;
    if (flag) p->m_flag = 0;
    p->m_vt = Vt;
    u32* view1 = (u32*)((char*)p + Off);
    *view1 = 0x00c0585cu;
    *(u32*)((char*)p + (Off - 8)) = 0x00c0da9cu;
    u32* view2 = (u32*)((char*)p + Off);
    *view2 = 0x00c0da8cu;
    if (flag) p->m_flag = FlagVal;
}

// FUNCTION: SpinTires.exe 0x007f8c50 ?Install62@exe_af@@YAXPAUVtInstall@1@I@Z size=62
void __cdecl Install62(VtInstall* p, u32 flag) {
    if (p) ApplyVtStages<0x00c0dadcu, 0x1c, 1>(p, flag);
}

// FUNCTION: SpinTires.exe 0x007f8d80 ?Install62B@exe_af@@YAXPAUVtInstall@1@I@Z size=62
void __cdecl Install62B(VtInstall* p, u32 flag) {
    if (p) ApplyVtStages<0x00c0dc24u, 0x24, 2>(p, flag);
}

// Near-match (83.1%, 58 B vs 56 B): LTCG register coloring — target swaps
// `this` into EAX and the flag stack arg into ECX
// (`mov %ecx,%eax; mov 0x4(%esp),%ecx`), single-TU cl.exe keeps `this` in ECX.
struct VtInstallThis {
    void Install(u32 flag);
    void InstallB(u32 flag);
};

// FUNCTION: SpinTires.exe 0x007f9c80 ?Install@VtInstallThis@exe_af@@QAEXI@Z size=58
void VtInstallThis::Install(u32 flag) {
    ApplyVtStages<0x00c0dadcu, 0x1c, 1>((VtInstall*)this, flag);
}

// FUNCTION: SpinTires.exe 0x007fa8a0 ?InstallB@VtInstallThis@exe_af@@QAEXI@Z size=58
void VtInstallThis::InstallB(u32 flag) {
    ApplyVtStages<0x00c0dc24u, 0x24, 2>((VtInstall*)this, flag);
}

// ===== fourth-pass coverage: 64B TLS object factory (2 x 64B) =====
// Near-match (59.7%, 64 B exact length): scheduler residue — target emits
// `xor %ecx,%ecx` after `movl $0xc0ab00,(%eax)`, single-TU cl.exe hoists it
// before `mov $0x1,%edx; mov %dx,0x6(%eax)`.
struct Make64Obj {
    u32 m_vt;                                  // +0x00
    u16 m_size;                                // +0x04
    u16 m_kind;                                // +0x06
    u32 m_8;                                   // +0x08
    u32 m_c;                                   // +0x0c
    u32 m_10;                                  // +0x10
};
DECOMP_OFFSET_ASSERT(Make64Obj, m_kind, 6);
DECOMP_OFFSET_ASSERT(Make64Obj, m_10, 0x10);

// FUNCTION: SpinTires.exe 0x007e1d60 ?Make64_007e1d60@exe_af@@YAPAXXZ size=64
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
void* __cdecl Make64_007e1d60() {
    Tls34Block* b = (Tls34Block*)TlsGetValue(g_ExeAf_TlsIndex);
    Make64Obj* p = (Make64Obj*)b->m_holder->m_vt->m_slot1(0x14);
    p->m_size = 0x14;
    u16* pk = &p->m_kind;
    u32* pvt = &p->m_vt;
    *pk = 1;
    *pvt = 0x00c0ab00u;
    u32 z = 0;
    p->m_8 = z;
    p->m_c = z;
    p->m_10 = 0x80000000u;
    return p;
}

// FUNCTION: SpinTires.exe 0x007f1ff0 ?Make64_007f1ff0@exe_af@@YAPAXXZ size=64
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
void* __cdecl Make64_007f1ff0() {
    Tls34Block* b = (Tls34Block*)TlsGetValue(g_ExeAf_TlsIndex);
    Make64Obj* p = (Make64Obj*)b->m_holder->m_vt->m_slot1(0x14);
    p->m_size = 0x14;
    u16* pk = &p->m_kind;
    u32* pvt = &p->m_vt;
    *pk = 1;
    *pvt = 0x00c0ab00u;
    u32 z = 0;
    p->m_8 = z;
    p->m_c = z;
    p->m_10 = 0x80000000u;
    return p;
}

// ===== fourth-pass coverage: TLS arena reserve guard (2 x 70B) =====
// Near-match: fast path byte-identical; slow path is LTCG tail-merge residue —
// target `push %ecx; push %edx; mov %eax,%ecx; call @FUN_005a27d0@8; ret $8`
// vs single-TU `mov %ecx,[esp+4]; mov [esp+8],%edx; mov %eax,%ecx; jmp`.
struct Arena70 {
    u8 m_pad00[8];
    u32 m_limit;                               // +0x08
    u32 m_cur;                                 // +0x0c
    u8 m_pad10[4];
    u32 m_guard;                               // +0x14
};
DECOMP_OFFSET_ASSERT(Arena70, m_guard, 0x14);
struct Arena70Method { u32 Reserve(u32 sz, u32 p); };

// FUNCTION: SpinTires.exe 0x007e2390 ?Reserve70_007e2390@exe_af@@YGXII@Z size=70
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x7 DIR32 __imp__TlsGetValue@4
// RELOC: 0x42 REL32 @FUN_005a27d0@8
void __stdcall Reserve70_007e2390(u32 p, u32 n) {
    Arena70* a = (Arena70*)TlsGetValue(g_ExeAf_TlsIndex);
    u32 sz = (n * 4 + 0x7f) & ~0x7fu;
    u32 aligned = (sz + 0xf) & ~0x0fu;
    u32 q = p;
    if ((s32)sz > (s32)a->m_limit ||
        a->m_cur != aligned + q ||
        a->m_guard == q) {
        ((Arena70Method*)a)->Reserve(aligned, q);
        return;
    }
    a->m_cur = q;
}

// FUNCTION: SpinTires.exe 0x007fb8a0 ?Reserve70_007fb8a0@exe_af@@YGXII@Z size=70
// RELOC: 0x1 DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x7 DIR32 __imp__TlsGetValue@4
// RELOC: 0x42 REL32 @FUN_005a27d0@8
void __stdcall Reserve70_007fb8a0(u32 p, u32 n) {
    Arena70* a = (Arena70*)TlsGetValue(g_ExeAf_TlsIndex);
    u32 sz = (n * 4 + 0x7f) & ~0x7fu;
    u32 aligned = (sz + 0xf) & ~0x0fu;
    u32 q = p;
    if ((s32)sz > (s32)a->m_limit ||
        a->m_cur != aligned + q ||
        a->m_guard == q) {
        ((Arena70Method*)a)->Reserve(aligned, q);
        return;
    }
    a->m_cur = q;
}

// ===== fourth-pass coverage: key search / pair push (2 x 96B) =====
// Near-match (74.6%): register/schedule residue — target keeps the search key
// in EBX and loads the second stack arg into EDI only after the search loop,
// while single-TU cl.exe uses EDI for the key and reloads the second arg late.
struct FindOrPush96 {
    u8 m_pad00[8];
    void* m_data;                              // +0x08
    u32 m_count;                               // +0x0c
    u32 m_cap;                                 // +0x10
    void* FindOrPush(u32 key, u32 val);
    void* FindOrPushB(u32 key, u32 val);
};
DECOMP_OFFSET_ASSERT(FindOrPush96, m_data, 8);
DECOMP_OFFSET_ASSERT(FindOrPush96, m_cap, 0x10);

// FUNCTION: SpinTires.exe 0x007ef2c0 ?FindOrPush@FindOrPush96@exe_af@@QAEPAXII@Z size=96
// RELOC: 0x42 REL32 _FUN_00597460
void* FindOrPush96::FindOrPush(u32 key, u32 val) {
    s32 n = m_count;
    s32 i = 0;
    if (n > 0) {
        u32* p = (u32*)((char*)m_data + 4);
        do {
            if (*p == key) return (void*)i;
            ++i;
            p = (u32*)((char*)p + 8);
        } while (i < n);
    }
    u32 cap = m_cap & 0x3fffffffu;
    struct Arr { void* m_data; u32 m_count; };
    Arr* arr = (Arr*)((char*)this + 8);
    u32 v = val;
    if (arr->m_count == cap) {
        FUN_00597460((void*)0x00c9d034, arr, 8u);
    }
    u8* slot = (u8*)arr->m_data + arr->m_count * 8;
    if (slot) {
        *(u32*)slot = v;
        *(u32*)(slot + 4) = key;
    }
    ++arr->m_count;
    return slot;
}

// FUNCTION: SpinTires.exe 0x007f0dc0 ?FindOrPushB@FindOrPush96@exe_af@@QAEPAXII@Z size=96
// RELOC: 0x42 REL32 _FUN_00597460
void* FindOrPush96::FindOrPushB(u32 key, u32 val) {
    s32 n = m_count;
    s32 i = 0;
    if (n > 0) {
        u32* p = (u32*)((char*)m_data + 4);
        do {
            if (*p == key) return (void*)i;
            ++i;
            p = (u32*)((char*)p + 8);
        } while (i < n);
    }
    u32 cap = m_cap & 0x3fffffffu;
    struct Arr { void* m_data; u32 m_count; };
    Arr* arr = (Arr*)((char*)this + 8);
    u32 v = val;
    if (arr->m_count == cap) {
        FUN_00597460((void*)0x00c9d034, arr, 8u);
    }
    u8* slot = (u8*)arr->m_data + arr->m_count * 8;
    if (slot) {
        *(u32*)slot = v;
        *(u32*)(slot + 4) = key;
    }
    ++arr->m_count;
    return slot;
}

// ===== fourth-pass coverage: swap-with-last removal (2 x 63B) =====
// Near-match (61.1%, 63 B exact length): register/schedule residue — target
// holds the count in ESI, cursor in EDX and key in EDI, while single-TU cl.exe
// assigns count to EDX, cursor to ESI and key to EBX (extra push %ebx).
struct Remove63Host {
    u8 m_pad00[8];
    u32* m_items;                              // +0x08
    s32 m_count;                               // +0x0c
    s32 Remove(u32* item);
    s32 RemoveB(u32* item);
};
DECOMP_OFFSET_ASSERT(Remove63Host, m_items, 8);
DECOMP_OFFSET_ASSERT(Remove63Host, m_count, 0x0c);

// FUNCTION: SpinTires.exe 0x007e3110 ?Remove@Remove63Host@exe_af@@QAEHPAI@Z size=63
s32 Remove63Host::Remove(u32* item) {
    s32 n = m_count;
    s32 i = 0;
    if (n > 0) {
        u32* p = m_items;
        do {
            if (*p == (u32)item) {
                if (i >= 0) {
                    --m_count;
                    s32 last = m_count;
                    if (last != i) {
                        u32* arr = m_items;
                        arr[i] = arr[last];
                    }
                }
                return i;
            }
            ++i;
            ++p;
        } while (i < n);
    }
    return i;
}

// FUNCTION: SpinTires.exe 0x007e7400 ?RemoveB@Remove63Host@exe_af@@QAEHPAI@Z size=63
s32 Remove63Host::RemoveB(u32* item) {
    s32 n = m_count;
    s32 i = 0;
    if (n > 0) {
        u32* p = m_items;
        do {
            if (*p == (u32)item) {
                if (i >= 0) {
                    --m_count;
                    s32 last = m_count;
                    if (last != i) {
                        u32* arr = m_items;
                        arr[i] = arr[last];
                    }
                }
                return i;
            }
            ++i;
            ++p;
        } while (i < n);
    }
    return i;
}

// ===== fourth-pass coverage: 112-byte element vector destroy (2 x 100B) =====
// Near-match (44.7%, 100 B exact): register/schedule residue — target loads
// `mov (%ebx),%eax` (m_data) before `mov 0x4(%ebx),%edi` (m_count), while
// single-TU cl.exe sinks the m_data load into `add (%ebx),%esi` (2 B short).
struct Destroy100Host {
    void* m_data;                              // +0x00
    u32 m_count;                               // +0x04
    u32 m_cap;                                 // +0x08
    void Destroy();
    void DestroyB();
};
DECOMP_OFFSET_ASSERT(Destroy100Host, m_cap, 8);

// FUNCTION: SpinTires.exe 0x007e3cb0 ?Destroy@Destroy100Host@exe_af@@QAEXXZ size=100
// RELOC: 0x3b DIR32 _g_ExeAf_00C9D034
// RELOC: 0x50 DIR32 _g_ExeAf_00C9D034
void Destroy100Host::Destroy() {
    u32 data = (u32)m_data;
    s32 n = (s32)m_count - 1;
    if (n >= 0) {
        char* p = (char*)(data + n * 112);
        do {
            void** vt = *(void***)p;
            ((void (__thiscall*)(void*, int))vt[0])(p, 0);
            --n;
            p -= 112;
        } while (n >= 0);
    }
    m_count = 0;
    u32 cap = m_cap;
    if (!(cap & 0x80000000u)) {
        AF_DEALLOC_CALL(m_data, (cap & 0x3fffffffu) * 112u);
    }
    m_cap = 0x80000000u;
    m_data = 0;
}

// FUNCTION: SpinTires.exe 0x007e3db0 ?DestroyB@Destroy100Host@exe_af@@QAEXXZ size=100
// RELOC: 0x3b DIR32 _g_ExeAf_00C9D034
// RELOC: 0x50 DIR32 _g_ExeAf_00C9D034
void Destroy100Host::DestroyB() {
    u32 data = (u32)m_data;
    s32 n = (s32)m_count - 1;
    if (n >= 0) {
        char* p = (char*)(data + n * 112);
        do {
            void** vt = *(void***)p;
            ((void (__thiscall*)(void*, int))vt[0])(p, 0);
            --n;
            p -= 112;
        } while (n >= 0);
    }
    m_count = 0;
    u32 cap = m_cap;
    if (!(cap & 0x80000000u)) {
        AF_DEALLOC_CALL(m_data, (cap & 0x3fffffffu) * 112u);
    }
    m_cap = 0x80000000u;
    m_data = 0;
}

// ===== fourth-pass coverage: TLS arena reserve constructor (3 x 105B) =====
struct TlsArena105 {
    u8 m_pad00[8];
    u32 m_limit;                               // +0x08
    u32 m_cur;                                 // +0x0c
    u32 m_end;                                 // +0x10
};
DECOMP_OFFSET_ASSERT(TlsArena105, m_limit, 8);
DECOMP_OFFSET_ASSERT(TlsArena105, m_cur, 0x0c);
DECOMP_OFFSET_ASSERT(TlsArena105, m_end, 0x10);

struct Arena105Method { void* Alloc(u32 size); };

struct Reserve105 {
    void* m_data;                              // +0x00
    u32 m_count;                               // +0x04
    u32 m_cap;                                 // +0x08
    void* m_tail;                              // +0x0c
    u32 m_n;                                   // +0x10
    void* Init(u32 n);
    void* InitB(u32 n);
    void* InitC(u32 n);
};
DECOMP_OFFSET_ASSERT(Reserve105, m_tail, 0x0c);
DECOMP_OFFSET_ASSERT(Reserve105, m_n, 0x10);

// FUNCTION: SpinTires.exe 0x007e27f0 ?Init@Reserve105@exe_af@@QAEPAXI@Z size=105
// RELOC: 0x1e DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x26 DIR32 __imp__TlsGetValue@4
// RELOC: 0x4f REL32 @FUN_005a25a0@4
void* Reserve105::Init(u32 n) {
    m_data = 0;
    m_count = 0;
    m_cap = 0x80000000u;
    m_n = n;
    void* p = 0;
    if (n != 0) {
        TlsArena105* a = (TlsArena105*)TlsGetValue(g_ExeAf_TlsIndex);
        u32 sz = (n * 4 + 0x7f) & ~0x7fu;
        u32 cur = a->m_cur;
        u32 next = cur + sz;
        if ((s32)sz <= (s32)a->m_limit && next <= a->m_end) {
            a->m_cur = next;
            p = (void*)cur;
        } else {
            p = ((Arena105Method*)a)->Alloc(sz);
        }
    }
    m_cap = n | 0x80000000u;
    m_data = p;
    m_tail = p;
    return this;
}

// FUNCTION: SpinTires.exe 0x007fbb00 ?InitB@Reserve105@exe_af@@QAEPAXI@Z size=105
// RELOC: 0x1e DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x26 DIR32 __imp__TlsGetValue@4
// RELOC: 0x4f REL32 @FUN_005a25a0@4
void* Reserve105::InitB(u32 n) {
    m_data = 0;
    m_count = 0;
    m_cap = 0x80000000u;
    m_n = n;
    void* p = 0;
    if (n != 0) {
        TlsArena105* a = (TlsArena105*)TlsGetValue(g_ExeAf_TlsIndex);
        u32 sz = (n * 4 + 0x7f) & ~0x7fu;
        u32 cur = a->m_cur;
        u32 next = cur + sz;
        if ((s32)sz <= (s32)a->m_limit && next <= a->m_end) {
            a->m_cur = next;
            p = (void*)cur;
        } else {
            p = ((Arena105Method*)a)->Alloc(sz);
        }
    }
    m_cap = n | 0x80000000u;
    m_data = p;
    m_tail = p;
    return this;
}

// FUNCTION: SpinTires.exe 0x007fbd10 ?InitC@Reserve105@exe_af@@QAEPAXI@Z size=105
// RELOC: 0x1e DIR32 _g_ExeAf_TlsIndex
// RELOC: 0x26 DIR32 __imp__TlsGetValue@4
// RELOC: 0x4f REL32 @FUN_005a25a0@4
void* Reserve105::InitC(u32 n) {
    m_data = 0;
    m_count = 0;
    m_cap = 0x80000000u;
    m_n = n;
    void* p = 0;
    if (n != 0) {
        TlsArena105* a = (TlsArena105*)TlsGetValue(g_ExeAf_TlsIndex);
        u32 sz = (n * 4 + 0x7f) & ~0x7fu;
        u32 cur = a->m_cur;
        u32 next = cur + sz;
        if ((s32)sz <= (s32)a->m_limit && next <= a->m_end) {
            a->m_cur = next;
            p = (void*)cur;
        } else {
            p = ((Arena105Method*)a)->Alloc(sz);
        }
    }
    m_cap = n | 0x80000000u;
    m_data = p;
    m_tail = p;
    return this;
}

// ===== fourth-pass coverage: capacity-checked 8-byte pair push (2 x 65B) =====
struct PushPairHost {
    void* m_data;                              // +0x00
    u32 m_count;                               // +0x04
    u32 m_cap;                                 // +0x08
    void Push(void* alloc, void* item);
    void PushB(void* alloc, void* item);
    void PushC(void* item);
    void PushD(void* item);
};
DECOMP_OFFSET_ASSERT(PushPairHost, m_cap, 8);

// FUNCTION: SpinTires.exe 0x007ef6d0 ?Push@PushPairHost@exe_af@@QAEXPAX0@Z size=65
// RELOC: 0x19 REL32 _FUN_00597460
void PushPairHost::Push(void* alloc, void* item) {
    u32 cap = m_cap & 0x3fffffffu;
    if (m_count == cap) {
        FUN_00597460(alloc, this, 8u);
    }
    u8* slot = (u8*)m_data + m_count * 8;
    if (slot) {
        u32* dst = (u32*)slot;
        u32* src = (u32*)item;
        dst[0] = src[0];
        dst[1] = src[1];
    }
    ++m_count;
}

// FUNCTION: SpinTires.exe 0x007f27d0 ?PushB@PushPairHost@exe_af@@QAEXPAX0@Z size=65
// RELOC: 0x19 REL32 _FUN_00597460
void PushPairHost::PushB(void* alloc, void* item) {
    u32 cap = m_cap & 0x3fffffffu;
    if (m_count == cap) {
        FUN_00597460(alloc, this, 8u);
    }
    u8* slot = (u8*)m_data + m_count * 8;
    if (slot) {
        u32* dst = (u32*)slot;
        u32* src = (u32*)item;
        dst[0] = src[0];
        dst[1] = src[1];
    }
    ++m_count;
}

// FUNCTION: SpinTires.exe 0x007ef760 ?PushC@PushPairHost@exe_af@@QAEXPAX@Z size=65
// RELOC: 0x19 REL32 _FUN_00597460
void PushPairHost::PushC(void* item) {
    u32 cap = m_cap & 0x3fffffffu;
    if (m_count == cap) {
        FUN_00597460((void*)0x00c9d034, this, 8u);
    }
    u8* slot = (u8*)m_data + m_count * 8;
    if (slot) {
        u32* dst = (u32*)slot;
        u32* src = (u32*)item;
        dst[0] = src[0];
        dst[1] = src[1];
    }
    ++m_count;
}

// FUNCTION: SpinTires.exe 0x007f2860 ?PushD@PushPairHost@exe_af@@QAEXPAX@Z size=65
// RELOC: 0x19 REL32 _FUN_00597460
void PushPairHost::PushD(void* item) {
    u32 cap = m_cap & 0x3fffffffu;
    if (m_count == cap) {
        FUN_00597460((void*)0x00c9d034, this, 8u);
    }
    u8* slot = (u8*)m_data + m_count * 8;
    if (slot) {
        u32* dst = (u32*)slot;
        u32* src = (u32*)item;
        dst[0] = src[0];
        dst[1] = src[1];
    }
    ++m_count;
}

// ===== fourth-pass coverage: capacity-checked 4-byte push (2 x 54B) =====
// Near-match (91.3%): register/schedule residue only — target emits
// `lea (%edx,%ecx,4),%eax; mov 0x8(%esp),%ecx; mov %ecx,(%eax)` while
// single-TU cl.exe folds the address into `mov %eax,(%edx,%ecx,4)` (2 B).
extern "C" void __cdecl FUN_00597460(void* alloc, void* arr, u32 elem_size);

struct Push54Host {
    u8 m_pad00[8];
    void* m_data;                              // +0x08
    u32 m_count;                               // +0x0c
    u32 m_cap;                                 // +0x10
    void Push(u32 v);
    void PushB(u32 v);
};
DECOMP_OFFSET_ASSERT(Push54Host, m_data, 8);
DECOMP_OFFSET_ASSERT(Push54Host, m_count, 0x0c);
DECOMP_OFFSET_ASSERT(Push54Host, m_cap, 0x10);

// FUNCTION: SpinTires.exe 0x007e3150 ?Push@Push54Host@exe_af@@QAEXI@Z size=54
// RELOC: 0x1a REL32 _FUN_00597460
void Push54Host::Push(u32 v) {
    struct Arr { u32* m_data; u32 m_count; };
    Arr* arr = (Arr*)((char*)this + 8);
    u32 cap = m_cap & 0x3fffffffu;
    if (arr->m_count == cap) {
        FUN_00597460((void*)0x00c9d034, arr, 4u);
    }
    u32* slot = arr->m_data + arr->m_count;
    u32* const* slotView = &slot;
    **slotView = v;
    ++arr->m_count;
}

// FUNCTION: SpinTires.exe 0x007e7440 ?PushB@Push54Host@exe_af@@QAEXI@Z size=54
// RELOC: 0x1a REL32 _FUN_00597460
void Push54Host::PushB(u32 v) {
    struct Arr { u32* m_data; u32 m_count; };
    Arr* arr = (Arr*)((char*)this + 8);
    u32 cap = m_cap & 0x3fffffffu;
    if (arr->m_count == cap) {
        FUN_00597460((void*)0x00c9d034, arr, 4u);
    }
    u32* slot = arr->m_data + arr->m_count;
    u32* const* slotView = &slot;
    **slotView = v;
    ++arr->m_count;
}

// ===== fourth-pass coverage: pointer-difference copy idioms (2 x 34B) =====
// FUNCTION: SpinTires.exe 0x007e9e60 ?Copy34A@exe_af@@YAXPAI0H@Z size=34
void __cdecl Copy34A(u32* dst, u32* src, s32 n) {
    if (n <= 0) return;
    u32 p = (u32)dst;
    u32 diff = (u32)src - p;
    do {
        *(u32*)p = *(u32*)(p + diff);
        p += 4;
    } while (--n != 0);
}

// FUNCTION: SpinTires.exe 0x007e9e90 ?Copy34B@exe_af@@YAXPAIH0@Z size=34
void __cdecl Copy34B(u32* dst, s32 n, u32* src) {
    if (n <= 0) return;
    u32 p = (u32)dst;
    u32 diff = (u32)src - p;
    do {
        *(u32*)p = *(u32*)(p + diff);
        p += 4;
    } while (--n != 0);
}

// ===== fourth-pass coverage: self-contained 168B aligned-frame constructor =====
struct Src168 {
    u8 m_pad00[0x34];
    void** m_table;                            // +0x34
    u8 m_pad38[0x10];
    u32 m_48;                                  // +0x48
    u8 m_pad4c[0x14];
    u32 m_60;                                  // +0x60
    u32 m_64;                                  // +0x64
    u32 m_68;                                  // +0x68
    u32 m_6c;                                  // +0x6c
    u8 m_pad70[0x10];
    float m_80;                                // +0x80
    float m_84;                                // +0x84
    float m_88;                                // +0x88
};
DECOMP_OFFSET_ASSERT(Src168, m_table, 0x34);
DECOMP_OFFSET_ASSERT(Src168, m_48, 0x48);
DECOMP_OFFSET_ASSERT(Src168, m_60, 0x60);
DECOMP_OFFSET_ASSERT(Src168, m_80, 0x80);

struct Out168 {
    u32 m_0;                                   // +0x00
    u32 m_4;                                   // +0x04
    u32 m_8;                                   // +0x08
    u32 m_c;                                   // +0x0c
    float m_10;                                // +0x10
    float m_14;                                // +0x14
    float m_18;                                // +0x18
    float m_1c;                                // +0x1c
    float m_20;                                // +0x20
    u32 m_24;                                  // +0x24
    u8 m_pad28[0x20];
    float m_48;                                // +0x48
    float m_4c;                                // +0x4c
    float m_50;                                // +0x50
};
DECOMP_OFFSET_ASSERT(Out168, m_24, 0x24);
DECOMP_OFFSET_ASSERT(Out168, m_48, 0x48);
DECOMP_OFFSET_ASSERT(Out168, m_50, 0x50);

struct Aligned16Local { __declspec(align(16)) float m_pad[4]; };

// FUNCTION: SpinTires.exe 0x007fd620 ?Make168_007fd620@exe_af@@YGXPAUSrc168@1@EPAUOut168@1@@Z size=168
void __stdcall Make168_007fd620(Src168* a, u8 idx, Out168* out) {
    Aligned16Local aligned;
    float v;
    float one = 1.0f;
    const u8* table = (const u8*)*(void**)((char*)a->m_table + 8);
    v = *(const float*)(table + idx * 48 + 0x20);
    Src168* p = (Src168*)(a->m_48 + idx * 224);
    out->m_24 = 0;
    float zero = 0.0f;
    out->m_4c = zero;
    out->m_48 = v;
    out->m_0 = p->m_60;
    out->m_4 = p->m_64;
    out->m_8 = p->m_68;
    out->m_c = p->m_6c;
    aligned.m_pad[0] = -p->m_80;
    aligned.m_pad[1] = -p->m_84;
    aligned.m_pad[2] = -p->m_88;
    out->m_10 = aligned.m_pad[0];
    out->m_14 = aligned.m_pad[1];
    out->m_18 = aligned.m_pad[2];
    out->m_20 = v;
    out->m_50 = one;
    out->m_1c = one;
}

// Near-match (87.5%, 168B) of the byte-identical twin at 0x007ffc00:
// x87 stack-scheduling residue only — target keeps `fsts 0x4c` (0.0f) live and
// closes with `fstps 0x1c`, while single-TU cl.exe emits `fstps 0x4c` and
// `fsts 0x1c` (two bytes at 0x45 and 0x9d).
// FUNCTION: SpinTires.exe 0x007ffc00 ?Make168_007ffc00@exe_af@@YGXPAUSrc168@1@EPAUOut168@1@@Z size=168
void __stdcall Make168_007ffc00(Src168* a, u8 idx, Out168* out) {
    Aligned16Local aligned;
    float v;
    float one = 1.0f;
    const u8* table = (const u8*)*(void**)((char*)a->m_table + 8);
    v = *(const float*)(table + idx * 48 + 0x20);
    Src168* p = (Src168*)(a->m_48 + idx * 224);
    out->m_24 = 0;
    out->m_48 = v;
    float zero = 0.0f;
    out->m_4c = zero;
    out->m_0 = p->m_60;
    out->m_4 = p->m_64;
    out->m_8 = p->m_68;
    out->m_c = p->m_6c;
    aligned.m_pad[0] = -p->m_80;
    aligned.m_pad[1] = -p->m_84;
    aligned.m_pad[2] = -p->m_88;
    out->m_10 = aligned.m_pad[0];
    out->m_14 = aligned.m_pad[1];
    out->m_18 = aligned.m_pad[2];
    out->m_20 = v;
    out->m_50 = one;
    out->m_1c = one;
}

// ===== fourth-pass coverage: adjustor thunk and tail-forwarding stubs =====
extern "C" void __fastcall FUN_005bf2b0(void* self);

// FUNCTION: SpinTires.exe 0x007e0220 ?Adj007e0220@exe_af@@YIXPAX@Z size=8
// RELOC: 0x4 REL32 @FUN_005bf2b0@4
void __fastcall Adj007e0220(void* self) {
    FUN_005bf2b0((char*)self + 0x54);
}

extern "C" void __cdecl FUN_005bfbf0();
extern "C" void __cdecl FUN_005bf0f0();
extern "C" void __cdecl FUN_007efa90();
extern "C" void __cdecl FUN_007fb250();
extern "C" void __cdecl FUN_007f2030();

// FUNCTION: SpinTires.exe 0x007e1060 _FUN_007e1060 size=5
// RELOC: 0x1 REL32 _FUN_005bfbf0
extern "C" void __cdecl FUN_007e1060() { FUN_005bfbf0(); }

struct TailTo5bf2b0 { void Target(); };
struct TailFwd_007e1070 { void Forward(); };
// FUNCTION: SpinTires.exe 0x007e1070 ?Forward@TailFwd_007e1070@exe_af@@QAEXXZ size=5
// RELOC: 0x1 REL32 @FUN_005bf2b0@4
void TailFwd_007e1070::Forward() { ((TailTo5bf2b0*)this)->Target(); }

// FUNCTION: SpinTires.exe 0x007e48e0 _FUN_007e48e0 size=5
// RELOC: 0x1 REL32 _FUN_005bf0f0
extern "C" void __cdecl FUN_007e48e0() { FUN_005bf0f0(); }

// FUNCTION: SpinTires.exe 0x007e48f0 _FUN_007e48f0 size=5
// RELOC: 0x1 REL32 _FUN_005bfbf0
extern "C" void __cdecl FUN_007e48f0() { FUN_005bfbf0(); }

struct TailFwd_007e4900 { void Forward(); };
// FUNCTION: SpinTires.exe 0x007e4900 ?Forward@TailFwd_007e4900@exe_af@@QAEXXZ size=5
// RELOC: 0x1 REL32 @FUN_005bf2b0@4
void TailFwd_007e4900::Forward() { ((TailTo5bf2b0*)this)->Target(); }

// FUNCTION: SpinTires.exe 0x007e52c0 _FUN_007e52c0 size=5
// RELOC: 0x1 REL32 _FUN_007efa90
extern "C" void __cdecl FUN_007e52c0() { FUN_007efa90(); }

// FUNCTION: SpinTires.exe 0x007e5470 _FUN_007e5470 size=5
// RELOC: 0x1 REL32 _FUN_007efa90
extern "C" void __cdecl FUN_007e5470() { FUN_007efa90(); }

// FUNCTION: SpinTires.exe 0x007ec070 _FUN_007ec070 size=5
// RELOC: 0x1 REL32 _FUN_005bf0f0
extern "C" void __cdecl FUN_007ec070() { FUN_005bf0f0(); }

// FUNCTION: SpinTires.exe 0x007f2150 _FUN_007f2150 size=5
// RELOC: 0x1 REL32 _FUN_007f2030
extern "C" void __cdecl FUN_007f2150() { FUN_007f2030(); }

// FUNCTION: SpinTires.exe 0x007f8620 _FUN_007f8620 size=5
// RELOC: 0x1 REL32 _FUN_007fb250
extern "C" void __cdecl FUN_007f8620() { FUN_007fb250(); }

// FUNCTION: SpinTires.exe 0x007fa5b0 _FUN_007fa5b0 size=5
// RELOC: 0x1 REL32 _FUN_007fb250
extern "C" void __cdecl FUN_007fa5b0() { FUN_007fb250(); }

// FUNCTION: SpinTires.exe 0x007fa6d0 _FUN_007fa6d0 size=5
// RELOC: 0x1 REL32 _FUN_007fb250
extern "C" void __cdecl FUN_007fa6d0() { FUN_007fb250(); }

} // namespace exe_af

// === WAVE 31 EXACT-TWIN HARVEST (exe_af) ===
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern "C" unsigned long g_AcTlsIndex;   // SpinTires.exe 0x00cba834
extern "C" unsigned long g_W_cba834;     // SpinTires.exe 0x00cba834
extern "C" void FUN_00595090(void*, void*);

namespace w30 {
struct FUN_005bf2e0 { void Go(void* p); };
struct FUN_005bed80 { void Method(); };
struct Call_005bf0f0 { int FUN_005bf0f0(int a); };
struct Rec8 { int m_key; int m_value; };
struct GlobRel_007e1220 { void Go(); };
struct GlobRel_007e4940 { void Go(); };
struct GlobRel_007ed710 { void Go(); };
struct KeyList_007e4a20 {
    Rec8* m_data;
    int m_pad04;
    int m_limit;
    int Next(int index) const;
};
struct Limit8_007ec040 {
    u8 m_pad[8];
    int m_8;
    void* Check_8e73a0(bool* out, s32 a);
};
}

struct AcTlsRegion27 {
    u8 m_pad00[8];
    s32 m_08;
    u32 m_0c;
    u8 m_pad10[4];
    u32 m_14;
    void Grow2(u32 first, u32 aligned);
};
DECOMP_OFFSET_ASSERT(AcTlsRegion27, m_08, 0x08);
DECOMP_OFFSET_ASSERT(AcTlsRegion27, m_0c, 0x0c);
DECOMP_OFFSET_ASSERT(AcTlsRegion27, m_14, 0x14);

struct RetOneA { int Value(int) const; };
struct SwapAOp { static void SwapA(s32* a, s32* b); };
struct Fill4Op { static void fill4(int* dst, int count, const int* value); };

// FUNCTION: SpinTires.exe 0x007e1220 ?Go@GlobRel_007e1220@w30@@QAEXXZ size=21
// RELOC: 0x9 REL32 ?Go@FUN_005bf2e0@w30@@QAEXPAX@Z
// RELOC: 0x11 REL32 ?Method@FUN_005bed80@w30@@QAEXXZ
void w30::GlobRel_007e1220::Go() {
    ((FUN_005bf2e0*)this)->Go((void*)0x00c9d034);
    ((FUN_005bed80*)this)->Method();
}

// FUNCTION: SpinTires.exe 0x007e4940 ?Go@GlobRel_007e4940@w30@@QAEXXZ size=21
// RELOC: 0x9 REL32 ?Go@FUN_005bf2e0@w30@@QAEXPAX@Z
// RELOC: 0x11 REL32 ?Method@FUN_005bed80@w30@@QAEXXZ
void w30::GlobRel_007e4940::Go() {
    ((FUN_005bf2e0*)this)->Go((void*)0x00c9d034);
    ((FUN_005bed80*)this)->Method();
}

// FUNCTION: SpinTires.exe 0x007ed710 ?Go@GlobRel_007ed710@w30@@QAEXXZ size=21
// RELOC: 0x9 REL32 ?Go@FUN_005bf2e0@w30@@QAEXPAX@Z
// RELOC: 0x11 REL32 ?Method@FUN_005bed80@w30@@QAEXXZ
void w30::GlobRel_007ed710::Go() {
    ((FUN_005bf2e0*)this)->Go((void*)0x00c9d034);
    ((FUN_005bed80*)this)->Method();
}

// FUNCTION: SpinTires.exe 0x007e2420 ?fill4@Fill4Op@@SAXPAHHPBH@Z size=35
void Fill4Op::fill4(int* dst, int count, const int* value) {
    if (count > 0) {
        int* p = dst;
        do {
            if (p != 0) {
                *p = *value;
            }
            ++p;
        } while (--count);
    }
}

// FUNCTION: SpinTires.exe 0x007e4a20 ?Next@KeyList_007e4a20@w30@@QBEHH@Z size=33
int w30::KeyList_007e4a20::Next(int index) const {
    ++index;
    while (index <= m_limit && m_data[index].m_key == -1) ++index;
    return index;
}

// FUNCTION: SpinTires.exe 0x007e88b0 ?Value@RetOneA@@QBEHH@Z size=8
int RetOneA::Value(int) const {
    return 1;
}

// FUNCTION: SpinTires.exe 0x007e9db0 ?SwapA@SwapAOp@@SAXPAH0@Z size=19
void SwapAOp::SwapA(s32* a, s32* b) {
    s32 t = *a; *a = *b; *b = t;
}

// FUNCTION: SpinTires.exe 0x007ec040 ?Check_8e73a0@Limit8_007ec040@w30@@QAEPAXPA_NH@Z size=29
// RELOC: 0x9 REL32 ?FUN_005bf0f0@Call_005bf0f0@w30@@QAEHH@Z
void* w30::Limit8_007ec040::Check_8e73a0(bool* out, s32 a) {
    s32 r = ((Call_005bf0f0*)this)->FUN_005bf0f0(a);
    *out = (r <= m_8);
    return out;
}

// FUNCTION: SpinTires.exe 0x007f85a0 _W_6d6bc0 size=30
// RELOC: 0x1 DIR32 _g_W_cba834
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
// RELOC: 0x16 REL32 _FUN_00595090
extern "C" void __cdecl W_6d6bc0(void* arg) {
    char* heap = static_cast<char*>(TlsGetValue(g_W_cba834));
    FUN_00595090(*reinterpret_cast<void**>(heap + 0x2c), arg);
}

// FUNCTION: SpinTires.exe 0x007fde70 _FUN_0078f0b0 size=66
// RELOC: 0x1 DIR32 _g_AcTlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
// RELOC: 0x3d REL32 ?Grow2@AcTlsRegion27@@QAEXII@Z
extern "C" void __cdecl FUN_0078f0b0(u32 a, u32 b) {
    AcTlsRegion27* t = (AcTlsRegion27*)TlsGetValue(g_AcTlsIndex);
    u32 delta = (b + 0x7f) & ~0x7fu;
    u32 aligned = (delta + 0xf) & ~0xfu;
    if ((s32)delta > t->m_08 || aligned + a != t->m_0c || t->m_14 == a) {
        t->Grow2(a, aligned);
    } else {
        t->m_0c = a;
    }
}

// Wave 31 skipped candidate: 0x007ebf70 (23B, twin of unmatched 0x008dc1f0)
// -- register/schedule (class 4). First differing instruction at +0x4:
//    target `mov edx, [esp+0x4]; push edx` vs compiled `mov ecx, [esp+0x4]; push ecx`
//    before `push 0xc9d02c; call _FUN_005bf070@12; ret 8` (98.6% near-match).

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

// FUNCTION: SpinTires.exe 0x007dfff0 _FUN_007dfff0 size=35
// RELOC: 0x01 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x09 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_007dfff0(void* p) { exe_a::NotifyTls28(p); }

namespace exe_o {
template <> void TaggedBufVecVt<2>::Release() {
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
// FUNCTION: SpinTires.exe 0x007e2990 ?Release@?$TaggedBufVecVt@$01@exe_o@@QAEXXZ size=69

namespace exe_y {
struct CountList {
    Record8* m_data;  // +0x00
    int m_pad04;      // +0x04
    int m_count;      // +0x08
    int Count() const;
};
DECOMP_OFFSET_ASSERT(CountList, m_count, 0x08);
}
// FUNCTION: SpinTires.exe 0x007e4a00 ?Count@CountList@exe_y@@QBEHXZ size=30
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

// TLS heap shrink (69 B).
// FUNCTION: SpinTires.exe 0x007e2300 _W_7e2300 size=69
// RELOC: 0x01 DIR32 _g_W31_TlsIdx_cba834
// RELOC: 0x08 DIR32 __imp__TlsGetValue@4
// RELOC: 0x40 REL32 ?Shrink@W38_TlsHeap@@QAEXPAXI@Z
extern "C" void __cdecl W_7e2300(void* p, int count) { W38_TlsShrink<7>(p, count); }

// Item-array destruction loop (38 B).
extern "C" void __fastcall FUN_00656ba0(void*);
// FUNCTION: SpinTires.exe 0x007e3a80 _Destroy_7e3a80 size=38
// RELOC: 0x17 REL32 @FUN_00656ba0@4
extern "C" void __cdecl Destroy_7e3a80(W38Item<0x70>* p, int n) { W38_DESTROY_ITEMS(FUN_00656ba0); }

// Wave 38b new skip ledger (exe_af candidates not claimed):
// - 0x007e3a50 (41 B, tpl 0x007df950), 0x007e3ac0 (51 B, tpl 0x007df9d0):
//   inline/call-set; first diff 0x0d: `call` target / pointer-stride
//   divergence in the outlined element-destruction helper.
// - 0x00779f10, 0x00779fa0, 0x007fb930 (72 B, tpl 0x00a0e9e0):
//   inline/call-set + constant divergence; first diff 0x0d.

// Wave 39: 48-byte-scale twin of Release71::Release (71 B).
struct Release71Scale48 {
    void* m_vt;                                // +0x00
    u8 m_pad04[4];
    void* m_data;                              // +0x08
    u32 m_count;                               // +0x0c
    u32 m_capacity;                            // +0x10
    void Release();
};
DECOMP_OFFSET_ASSERT(Release71Scale48, m_capacity, 0x10);
// FUNCTION: SpinTires.exe 0x007fab20 ?Release@Release71Scale48@@QAEXXZ size=71
// RELOC: 0x16 DIR32 _g_ExeAf_00C9D034
// RELOC: 0x2b DIR32 _g_ExeAf_00C9D034
void Release71Scale48::Release() {
    m_count = 0;
    u32 cap = m_capacity;
    if (!(cap & 0x80000000u)) {
        exe_af::AfAllocObj* alloc = (exe_af::AfAllocObj*)&exe_af::g_ExeAf_00C9D034;
        void (exe_af::AfAllocObj::*fn)(void*, u32) = ((exe_af::AfAllocVtbl*)*(void**)&exe_af::g_ExeAf_00C9D034)->m_dealloc;
        (alloc->*fn)(m_data, (cap & 0x3fffffffu) * 48u);
    }
    m_data = 0;
    m_capacity = 0x80000000u;
    m_vt = (void*)0xbece58;
}

// Wave 39: byte-scale twin of RelObj10::Rel_9610 (65 B).
struct RelObj10Scale1 {
    void* m_vt;        // +0x00
    u8 m_pad04[0x0c];
    void* m_data;      // +0x10
    u32 m_count;       // +0x14
    u32 m_cap;         // +0x18
    void Rel();
};
DECOMP_OFFSET_ASSERT(RelObj10Scale1, m_data, 0x10);
DECOMP_OFFSET_ASSERT(RelObj10Scale1, m_cap, 0x18);
// FUNCTION: SpinTires.exe 0x007fa790 ?Rel@RelObj10Scale1@@QAEXXZ size=65
// RELOC: 0x13 DIR32 _g_ExeAf_00C9D034
// RELOC: 0x25 DIR32 _g_ExeAf_00C9D034
void RelObj10Scale1::Rel() {
    m_count = 0;
    if (!(m_cap & 0x80000000u)) {
        void (exe_af::AfAllocObj::*fn)(void*, u32) = ((exe_af::AfAllocVtbl*)*(void**)&exe_af::g_ExeAf_00C9D034)->m_dealloc;
        (((exe_af::AfAllocObj*)&exe_af::g_ExeAf_00C9D034)->*fn)(m_data, m_cap & 0x3fffffffu);
    }
    m_data = 0;
    m_cap = 0x80000000u;
    m_vt = (void*)0xbece58;
}

// Wave 39: Loop49Host::RunA twin (49 B).
struct De860Group { u8 m_pad[0x6c]; void** m_items; u32 m_count; };
DECOMP_OFFSET_ASSERT(De860Group, m_items, 0x6c);
DECOMP_OFFSET_ASSERT(De860Group, m_count, 0x70);
struct De860Host { u8 m_pad[0x1c]; De860Group* m_group; void RunA(); };
DECOMP_OFFSET_ASSERT(De860Host, m_group, 0x1c);
// FUNCTION: SpinTires.exe 0x007de860 ?RunA@De860Host@@QAEXXZ size=49
// RELOC: 0x20 REL32 ?CallA@Loop49Base@exe_af@@QAEXPAX@Z
void De860Host::RunA() {
    De860Group* g = m_group;
    if (g) {
        u32 i = 0;
        if ((s32)g->m_count > 0) {
            exe_af::Loop49Base* base = (exe_af::Loop49Base*)((u8*)this - 8);
            do {
                base->CallA(g->m_items[i]);
                g = m_group;
                ++i;
            } while ((s32)i < (s32)g->m_count);
        }
    }
}
