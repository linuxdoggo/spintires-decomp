#include "exe/exe_af.h"

#include <math.h>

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

} // namespace exe_af
