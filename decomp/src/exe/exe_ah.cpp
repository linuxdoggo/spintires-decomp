#include "exe/exe_ah.h"
#include "exe/hk_aabb_query.h"

// ---------------------------------------------------------------------------
// Referenced globals (SpinTires.exe base 0x00400000; addresses pinned by the
// // RELOC: annotations below). These are vtable pointers installed by the
// constructors in this range.
// ---------------------------------------------------------------------------
extern "C" u32 g_AH_Vtbl_c10c48;  // SpinTires.exe 0x00c10c48
extern "C" u32 g_AH_Vtbl_c10c54;  // SpinTires.exe 0x00c10c54
extern "C" u32 g_AH_Vtbl_c10c60;  // SpinTires.exe 0x00c10c60
extern "C" u32 g_AH_Vtbl_c10c6c;  // SpinTires.exe 0x00c10c6c
extern "C" u32 g_AH_Vtbl_c10c78;  // SpinTires.exe 0x00c10c78
extern "C" u32 g_AH_Vtbl_c10c84;  // SpinTires.exe 0x00c10c84
extern "C" u32 g_AH_Vtbl_c10d40;  // SpinTires.exe 0x00c10d40
extern "C" float g_AH_F_bfa4b4;   // SpinTires.exe 0x00bfa4b4
extern "C" u32 g_AH_Vtbl_1c3c;   // SpinTires.exe 0x00c10c3c
extern "C" u32 g_AH_Vtbl_1ba0;   // SpinTires.exe 0x00c10c90
extern "C" u32 g_AH_Vtbl_1c10;   // SpinTires.exe 0x00c10c9c
extern "C" u32 g_AH_Vtbl_1c40;   // SpinTires.exe 0x00c10ca8
extern "C" u32 g_AH_Vtbl_1c70;   // SpinTires.exe 0x00c10cb4
extern "C" u32 g_AH_Vtbl_3d50;   // SpinTires.exe 0x00c10cc0
extern "C" u32 g_AH_Vtbl_5cd0;   // SpinTires.exe 0x00c10ccc
extern "C" u32 g_AH_Vtbl_5f80;   // SpinTires.exe 0x00c10cd8
extern "C" u32 g_AH_Vtbl_64f0;   // SpinTires.exe 0x00c10ce4
extern "C" u32 g_AH_Vtbl_6730;   // SpinTires.exe 0x00c10cf0
extern "C" u32 g_AH_Vtbl_bc80;   // SpinTires.exe 0x00c10cfc
extern "C" u32 g_AH_Vtbl_07a0;   // SpinTires.exe 0x00c10de8
extern "C" u32 g_AH_Vtbl_ce58;   // SpinTires.exe 0x00bece58
extern "C" float g_AH_F_becfa0;  // SpinTires.exe 0x00becfa0
extern "C" float g_AH_F_bed100;  // SpinTires.exe 0x00bed100
extern "C" float g_AH_F_bed104;  // SpinTires.exe 0x00bed104
extern "C" float g_AH_F_bed108;  // SpinTires.exe 0x00bed108
extern "C" float g_AH_F_bed110;  // SpinTires.exe 0x00bed110
extern "C" float g_AH_F_bed114;  // SpinTires.exe 0x00bed114
extern "C" float g_AH_F_bed118;  // SpinTires.exe 0x00bed118
extern "C" float g_AH_F_bed120;  // SpinTires.exe 0x00bed120
extern "C" float g_AH_F_bed124;  // SpinTires.exe 0x00bed124
extern "C" float g_AH_F_bed128;  // SpinTires.exe 0x00bed128
extern "C" u32 g_AH_U_bed140;    // SpinTires.exe 0x00bed140
extern "C" u32 g_AH_U_bed144;    // SpinTires.exe 0x00bed144
extern "C" u32 g_AH_U_bed148;    // SpinTires.exe 0x00bed148
extern "C" u32 g_AH_U_bed14c;    // SpinTires.exe 0x00bed14c
extern "C" exe_ah::Allocator g_AH_Alloc;  // SpinTires.exe 0x00c9d034
extern "C" u32 g_AH_Tls;                   // SpinTires.exe 0x00cba834 (TLS slot index)

extern "C" void* (__stdcall* _imp__TlsGetValue)(u32 index);

extern "C" void __stdcall FUN_0044e790(u32 a);
extern "C" void __fastcall FUN_00837550(void* self);
extern "C" u32* __cdecl FUN_005973d0(void* ctx, void* self, int n, int elem);
extern "C" void __cdecl FUN_00597460(void* ctx, void* self, int elem);
extern "C" void __stdcall FUN_005bf070(void* ctx, u32 a, u32 b);
extern "C" void __fastcall FUN_00894a10(void* self);
extern "C" void __fastcall FUN_00894b10(void* self);
extern "C" void __fastcall FUN_00837b60(void* self);
extern "C" void __fastcall FUN_00595340(void* self);
extern "C" void __fastcall FUN_005953e0(void* self);
extern "C" void* __fastcall FUN_00895410(void* self);
extern "C" u32* __fastcall FUN_005a25a0(void* self, u32 bytes);
extern "C" u32* __stdcall FUN_005a25a0_bytes(u32 bytes);

namespace exe_ah {

// ---------------------------------------------------------------------------
// ClearObj
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00822640 ?Clear_2640@ClearObj@exe_ah@@QAEXXZ size=8
void ClearObj::Clear_2640() {
    m4 = 0;
}

// FUNCTION: SpinTires.exe 0x00827540 ?Clear_7540@ClearObj@exe_ah@@QAEXXZ size=8
void ClearObj::Clear_7540() {
    m4 = 0;
}

// FUNCTION: SpinTires.exe 0x00827690 ?Clear_7690@ClearObj@exe_ah@@QAEXXZ size=8
void ClearObj::Clear_7690() {
    m4 = 0;
}

// FUNCTION: SpinTires.exe 0x0082a170 ?Clear_a170@ClearObj@exe_ah@@QAEXXZ size=8
void ClearObj::Clear_a170() {
    m4 = 0;
}

// FUNCTION: SpinTires.exe 0x0082a2b0 ?Clear_a2b0@ClearObj@exe_ah@@QAEXXZ size=8
void ClearObj::Clear_a2b0() {
    m4 = 0;
}

// ---------------------------------------------------------------------------
// TakeObj
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00821ff0 ?Take_1ff0@TakeObj@exe_ah@@QAEPAIXZ size=9
u32* TakeObj::Take_1ff0() {
    u32* old = m0;
    m0 = 0;
    return old;
}

// FUNCTION: SpinTires.exe 0x00822000 ?Take_2000@TakeObj@exe_ah@@QAEPAIXZ size=9
u32* TakeObj::Take_2000() {
    u32* old = m0;
    m0 = 0;
    return old;
}

// FUNCTION: SpinTires.exe 0x00822010 ?Take_2010@TakeObj@exe_ah@@QAEPAIXZ size=9
u32* TakeObj::Take_2010() {
    u32* old = m0;
    m0 = 0;
    return old;
}

// FUNCTION: SpinTires.exe 0x00822020 ?Take_2020@TakeObj@exe_ah@@QAEPAIXZ size=9
u32* TakeObj::Take_2020() {
    u32* old = m0;
    m0 = 0;
    return old;
}

// FUNCTION: SpinTires.exe 0x00822030 ?Take_2030@TakeObj@exe_ah@@QAEPAIXZ size=9
u32* TakeObj::Take_2030() {
    u32* old = m0;
    m0 = 0;
    return old;
}

// FUNCTION: SpinTires.exe 0x00822040 ?Take_2040@TakeObj@exe_ah@@QAEPAIXZ size=9
u32* TakeObj::Take_2040() {
    u32* old = m0;
    m0 = 0;
    return old;
}

// FUNCTION: SpinTires.exe 0x00822050 ?Take_2050@TakeObj@exe_ah@@QAEPAIXZ size=9
u32* TakeObj::Take_2050() {
    u32* old = m0;
    m0 = 0;
    return old;
}

// FUNCTION: SpinTires.exe 0x00822410 ?Take_2410@TakeObj@exe_ah@@QAEPAIXZ size=9
u32* TakeObj::Take_2410() {
    u32* old = m0;
    m0 = 0;
    return old;
}

// ---------------------------------------------------------------------------
// VtObj
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00821770 ?Init_1770@VtObj@exe_ah@@QAEPAU12@XZ size=9
// RELOC: 0x4 DIR32 _g_AH_Vtbl_1c3c
VtObj* VtObj::Init_1770() {
    m_vptr = &g_AH_Vtbl_1c3c;
    return this;
}

// FUNCTION: SpinTires.exe 0x008207a0 ?Init_07a0@VtObj@exe_ah@@QAEPAU12@I@Z size=11
// RELOC: 0x4 DIR32 _g_AH_Vtbl_07a0
VtObj* VtObj::Init_07a0(u32 arg) {
    (void)arg;
    m_vptr = &g_AH_Vtbl_07a0;
    return this;
}

// FUNCTION: SpinTires.exe 0x00821ba0 ?Init_1ba0@VtObj@exe_ah@@QAEPAU12@XZ size=9
// RELOC: 0x4 DIR32 _g_AH_Vtbl_1ba0
VtObj* VtObj::Init_1ba0() {
    m_vptr = &g_AH_Vtbl_1ba0;
    return this;
}

// FUNCTION: SpinTires.exe 0x00821c10 ?Init_1c10@VtObj@exe_ah@@QAEPAU12@XZ size=9
// RELOC: 0x4 DIR32 _g_AH_Vtbl_1c10
VtObj* VtObj::Init_1c10() {
    m_vptr = &g_AH_Vtbl_1c10;
    return this;
}

// FUNCTION: SpinTires.exe 0x00821c40 ?Init_1c40@VtObj@exe_ah@@QAEPAU12@XZ size=9
// RELOC: 0x4 DIR32 _g_AH_Vtbl_1c40
VtObj* VtObj::Init_1c40() {
    m_vptr = &g_AH_Vtbl_1c40;
    return this;
}

// FUNCTION: SpinTires.exe 0x00821c70 ?Init_1c70@VtObj@exe_ah@@QAEPAU12@XZ size=9
// RELOC: 0x4 DIR32 _g_AH_Vtbl_1c70
VtObj* VtObj::Init_1c70() {
    m_vptr = &g_AH_Vtbl_1c70;
    return this;
}

// FUNCTION: SpinTires.exe 0x00823d50 ?Init_3d50@VtObj@exe_ah@@QAEPAU12@XZ size=9
// RELOC: 0x4 DIR32 _g_AH_Vtbl_3d50
VtObj* VtObj::Init_3d50() {
    m_vptr = &g_AH_Vtbl_3d50;
    return this;
}

// FUNCTION: SpinTires.exe 0x00825cd0 ?Init_5cd0@VtObj@exe_ah@@QAEPAU12@XZ size=9
// RELOC: 0x4 DIR32 _g_AH_Vtbl_5cd0
VtObj* VtObj::Init_5cd0() {
    m_vptr = &g_AH_Vtbl_5cd0;
    return this;
}

// FUNCTION: SpinTires.exe 0x00825f80 ?Init_5f80@VtObj@exe_ah@@QAEPAU12@XZ size=9
// RELOC: 0x4 DIR32 _g_AH_Vtbl_5f80
VtObj* VtObj::Init_5f80() {
    m_vptr = &g_AH_Vtbl_5f80;
    return this;
}

// FUNCTION: SpinTires.exe 0x008264f0 ?Init_64f0@VtObj@exe_ah@@QAEPAU12@XZ size=9
// RELOC: 0x4 DIR32 _g_AH_Vtbl_64f0
VtObj* VtObj::Init_64f0() {
    m_vptr = &g_AH_Vtbl_64f0;
    return this;
}

// FUNCTION: SpinTires.exe 0x00826730 ?Init_6730@VtObj@exe_ah@@QAEPAU12@XZ size=9
// RELOC: 0x4 DIR32 _g_AH_Vtbl_6730
VtObj* VtObj::Init_6730() {
    m_vptr = &g_AH_Vtbl_6730;
    return this;
}

// FUNCTION: SpinTires.exe 0x0082bc80 ?Init_bc80@VtObj@exe_ah@@QAEPAU12@XZ size=9
// RELOC: 0x4 DIR32 _g_AH_Vtbl_bc80
VtObj* VtObj::Init_bc80() {
    m_vptr = &g_AH_Vtbl_bc80;
    return this;
}

// ---------------------------------------------------------------------------
// PtrSet / PtrAssign
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00821410 ?Set_1410@PtrSet@exe_ah@@QAEXPAI@Z size=9
void PtrSet::Set_1410(u32* v) {
    m0 = v;
}

// FUNCTION: SpinTires.exe 0x00822420 ?Assign_2420@PtrAssign@exe_ah@@QAEPAU12@PAI@Z size=11
PtrAssign* PtrAssign::Assign_2420(u32* v) {
    m0 = v;
    return this;
}

// FUNCTION: SpinTires.exe 0x00822430 ?Assign_2430@PtrAssign@exe_ah@@QAEPAU12@PAI@Z size=11
PtrAssign* PtrAssign::Assign_2430(u32* v) {
    m0 = v;
    return this;
}

// FUNCTION: SpinTires.exe 0x00822a70 ?Assign_2a70@PtrAssign@exe_ah@@QAEPAU12@PAI@Z size=11
PtrAssign* PtrAssign::Assign_2a70(u32* v) {
    m0 = v;
    return this;
}

// FUNCTION: SpinTires.exe 0x00822d40 ?Assign_2d40@PtrAssign@exe_ah@@QAEPAU12@PAI@Z size=11
PtrAssign* PtrAssign::Assign_2d40(u32* v) {
    m0 = v;
    return this;
}

// FUNCTION: SpinTires.exe 0x00826fd0 ?Assign_6fd0@PtrAssign@exe_ah@@QAEPAU12@PAI@Z size=11
PtrAssign* PtrAssign::Assign_6fd0(u32* v) {
    m0 = v;
    return this;
}

// FUNCTION: SpinTires.exe 0x00821eb0 ?Assign_1eb0@PtrAssign@exe_ah@@QAEPAU12@PAI@Z size=11
PtrAssign* PtrAssign::Assign_1eb0(u32* v) {
    m0 = v;
    return this;
}

// FUNCTION: SpinTires.exe 0x00821ec0 ?Assign_1ec0@PtrAssign@exe_ah@@QAEPAU12@PAI@Z size=11
PtrAssign* PtrAssign::Assign_1ec0(u32* v) {
    m0 = v;
    return this;
}

// ---------------------------------------------------------------------------
// WordSet
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00821dc0 ?Set_1dc0@WordSet@exe_ah@@QAEPAU12@G@Z size=13
WordSet* WordSet::Set_1dc0(u16 v) {
    m0 = v;
    return this;
}

// FUNCTION: SpinTires.exe 0x00821dd0 ?Set_1dd0@WordSet@exe_ah@@QAEPAU12@G@Z size=13
WordSet* WordSet::Set_1dd0(u16 v) {
    m0 = v;
    return this;
}

// FUNCTION: SpinTires.exe 0x00821e00 ?Set_1e00@WordSet@exe_ah@@QAEPAU12@G@Z size=13
WordSet* WordSet::Set_1e00(u16 v) {
    m0 = v;
    return this;
}

// FUNCTION: SpinTires.exe 0x00821e10 ?Set_1e10@WordSet@exe_ah@@QAEPAU12@G@Z size=13
WordSet* WordSet::Set_1e10(u16 v) {
    m0 = v;
    return this;
}

// FUNCTION: SpinTires.exe 0x00821e50 ?Set_1e50@WordSet@exe_ah@@QAEPAU12@G@Z size=13
WordSet* WordSet::Set_1e50(u16 v) {
    m0 = v;
    return this;
}

// FUNCTION: SpinTires.exe 0x00821e60 ?Set_1e60@WordSet@exe_ah@@QAEPAU12@G@Z size=13
WordSet* WordSet::Set_1e60(u16 v) {
    m0 = v;
    return this;
}

// FUNCTION: SpinTires.exe 0x00821e80 ?Set_1e80@WordSet@exe_ah@@QAEPAU12@G@Z size=13
WordSet* WordSet::Set_1e80(u16 v) {
    m0 = v;
    return this;
}

// FUNCTION: SpinTires.exe 0x00821e90 ?Set_1e90@WordSet@exe_ah@@QAEPAU12@G@Z size=13
WordSet* WordSet::Set_1e90(u16 v) {
    m0 = v;
    return this;
}

// ---------------------------------------------------------------------------
// PairSet
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00821ef0 ?Set_1ef0@PairSet@exe_ah@@QAEXII@Z size=17
void PairSet::Set_1ef0(u32 a, u32 b) {
    m4 = a;
    m8 = b;
}

// FUNCTION: SpinTires.exe 0x00821f10 ?Set_1f10@PairSet@exe_ah@@QAEXII@Z size=17
void PairSet::Set_1f10(u32 a, u32 b) {
    m4 = a;
    m8 = b;
}

// FUNCTION: SpinTires.exe 0x00821f30 ?Set_1f30@PairSet@exe_ah@@QAEXII@Z size=17
void PairSet::Set_1f30(u32 a, u32 b) {
    m4 = a;
    m8 = b;
}

// FUNCTION: SpinTires.exe 0x00821f50 ?Set_1f50@PairSet@exe_ah@@QAEXII@Z size=17
void PairSet::Set_1f50(u32 a, u32 b) {
    m4 = a;
    m8 = b;
}

// FUNCTION: SpinTires.exe 0x00821f70 ?Set_1f70@PairSet@exe_ah@@QAEXII@Z size=17
void PairSet::Set_1f70(u32 a, u32 b) {
    m4 = a;
    m8 = b;
}

// ---------------------------------------------------------------------------
// RangeA
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00822180 ?Init_2180@RangeA@exe_ah@@QAEPAU12@XZ size=23
RangeA* RangeA::Init_2180() {
    m_first = 0;
    m_last = 0;
    m_limit = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x008221c0 ?Init_21c0@RangeA@exe_ah@@QAEPAU12@XZ size=23
RangeA* RangeA::Init_21c0() {
    m_first = 0;
    m_last = 0;
    m_limit = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x008221e0 ?Init_21e0@RangeA@exe_ah@@QAEPAU12@XZ size=23
RangeA* RangeA::Init_21e0() {
    m_first = 0;
    m_last = 0;
    m_limit = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x00822230 ?Init_2230@RangeA@exe_ah@@QAEPAU12@XZ size=23
RangeA* RangeA::Init_2230() {
    m_first = 0;
    m_last = 0;
    m_limit = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x00822280 ?Init_2280@RangeA@exe_ah@@QAEPAU12@XZ size=23
RangeA* RangeA::Init_2280() {
    m_first = 0;
    m_last = 0;
    m_limit = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x008222d0 ?Init_22d0@RangeA@exe_ah@@QAEPAU12@XZ size=23
RangeA* RangeA::Init_22d0() {
    m_first = 0;
    m_last = 0;
    m_limit = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x008223f0 ?Init_23f0@RangeA@exe_ah@@QAEPAU12@XZ size=23
RangeA* RangeA::Init_23f0() {
    m_first = 0;
    m_last = 0;
    m_limit = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x00822540 ?Init_2540@RangeA@exe_ah@@QAEPAU12@XZ size=23
RangeA* RangeA::Init_2540() {
    m_first = 0;
    m_last = 0;
    m_limit = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x00822ab0 ?Init_2ab0@RangeA@exe_ah@@QAEPAU12@XZ size=23
RangeA* RangeA::Init_2ab0() {
    m_first = 0;
    m_last = 0;
    m_limit = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x00822b60 ?Init_2b60@RangeA@exe_ah@@QAEPAU12@XZ size=23
RangeA* RangeA::Init_2b60() {
    m_first = 0;
    m_last = 0;
    m_limit = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x00826e20 ?Init_6e20@RangeA@exe_ah@@QAEPAU12@XZ size=23
RangeA* RangeA::Init_6e20() {
    m_first = 0;
    m_last = 0;
    m_limit = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x00826ee0 ?Init_6ee0@RangeA@exe_ah@@QAEPAU12@XZ size=23
RangeA* RangeA::Init_6ee0() {
    m_first = 0;
    m_last = 0;
    m_limit = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x00826f00 ?Init_6f00@RangeA@exe_ah@@QAEPAU12@XZ size=23
RangeA* RangeA::Init_6f00() {
    m_first = 0;
    m_last = 0;
    m_limit = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x00826f20 ?Init_6f20@RangeA@exe_ah@@QAEPAU12@XZ size=23
RangeA* RangeA::Init_6f20() {
    m_first = 0;
    m_last = 0;
    m_limit = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x00826f40 ?Init_6f40@RangeA@exe_ah@@QAEPAU12@XZ size=23
RangeA* RangeA::Init_6f40() {
    m_first = 0;
    m_last = 0;
    m_limit = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x00826f60 ?Init_6f60@RangeA@exe_ah@@QAEPAU12@XZ size=23
RangeA* RangeA::Init_6f60() {
    m_first = 0;
    m_last = 0;
    m_limit = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x00826f80 ?Init_6f80@RangeA@exe_ah@@QAEPAU12@XZ size=23
RangeA* RangeA::Init_6f80() {
    m_first = 0;
    m_last = 0;
    m_limit = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x00826fa0 ?Init_6fa0@RangeA@exe_ah@@QAEPAU12@XZ size=23
RangeA* RangeA::Init_6fa0() {
    m_first = 0;
    m_last = 0;
    m_limit = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x00827320 ?Init_7320@RangeA@exe_ah@@QAEPAU12@XZ size=23
RangeA* RangeA::Init_7320() {
    m_first = 0;
    m_last = 0;
    m_limit = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x00828fd0 ?Init_8fd0@RangeA@exe_ah@@QAEPAU12@XZ size=23
RangeA* RangeA::Init_8fd0() {
    m_first = 0;
    m_last = 0;
    m_limit = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x0082a290 ?Init_a290@RangeA@exe_ah@@QAEPAU12@XZ size=23
RangeA* RangeA::Init_a290() {
    m_first = 0;
    m_last = 0;
    m_limit = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x0083a780 ?Init_3a780@RangeA@exe_ah@@QAEPAU12@XZ size=23
RangeA* RangeA::Init_3a780() {
    m_first = 0;
    m_last = 0;
    m_limit = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x0083caa0 ?Init_3caa0@RangeA@exe_ah@@QAEPAU12@XZ size=23
RangeA* RangeA::Init_3caa0() {
    m_first = 0;
    m_last = 0;
    m_limit = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x0083cd40 ?Init_3cd40@RangeA@exe_ah@@QAEPAU12@XZ size=23
RangeA* RangeA::Init_3cd40() {
    m_first = 0;
    m_last = 0;
    m_limit = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x0083d630 ?Init_3d630@RangeA@exe_ah@@QAEPAU12@XZ size=23
RangeA* RangeA::Init_3d630() {
    m_first = 0;
    m_last = 0;
    m_limit = 0x80000000;
    return this;
}

// ---------------------------------------------------------------------------
// GrowObj: capacity-grow wrappers (element size is the last argument).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00826ff0 ?Grow_ff0@GrowObj@exe_ah@@QAEPAIPAIH@Z size=42
u32* GrowObj::Grow_ff0(u32* ctx, int n) {
    if ((int)(m8 & 0x3fffffff) < n) {
        return FUN_005973d0(ctx, this, n, 0x40);
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x00827020 ?Grow_020@GrowObj@exe_ah@@QAEPAIPAIH@Z size=42
u32* GrowObj::Grow_020(u32* ctx, int n) {
    if ((int)(m8 & 0x3fffffff) < n) {
        return FUN_005973d0(ctx, this, n, 0x40);
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x00827050 ?Grow_050@GrowObj@exe_ah@@QAEPAIPAIH@Z size=42
u32* GrowObj::Grow_050(u32* ctx, int n) {
    if ((int)(m8 & 0x3fffffff) < n) {
        return FUN_005973d0(ctx, this, n, 0x08);
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x00827080 ?Grow_080@GrowObj@exe_ah@@QAEPAIPAIH@Z size=42
u32* GrowObj::Grow_080(u32* ctx, int n) {
    if ((int)(m8 & 0x3fffffff) < n) {
        return FUN_005973d0(ctx, this, n, 0x08);
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x00827100 ?Grow_100@GrowObj@exe_ah@@QAEPAIPAIH@Z size=42
u32* GrowObj::Grow_100(u32* ctx, int n) {
    if ((int)(m8 & 0x3fffffff) < n) {
        return FUN_005973d0(ctx, this, n, 0x20);
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x00827180 ?Grow_180@GrowObj@exe_ah@@QAEPAIPAIH@Z size=42
u32* GrowObj::Grow_180(u32* ctx, int n) {
    if ((int)(m8 & 0x3fffffff) < n) {
        return FUN_005973d0(ctx, this, n, 0x0c);
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x008272b0 ?Grow_2b0@GrowObj@exe_ah@@QAEPAIPAIH@Z size=42
u32* GrowObj::Grow_2b0(u32* ctx, int n) {
    if ((int)(m8 & 0x3fffffff) < n) {
        return FUN_005973d0(ctx, this, n, 0x50);
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x0082d2f0 ?Grow_d2f0@GrowObj@exe_ah@@QAEPAIH@Z size=42
// RELOC: 0x16 DIR32 _g_AH_Alloc
u32* GrowObj::Grow_d2f0(int n) {
    if ((int)(m8 & 0x3fffffff) < n) {
        return FUN_005973d0(&g_AH_Alloc, this, n, 0x50);
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x0082d370 ?Grow_d370@GrowObj@exe_ah@@QAEPAIH@Z size=42
// RELOC: 0x16 DIR32 _g_AH_Alloc
u32* GrowObj::Grow_d370(int n) {
    if ((int)(m8 & 0x3fffffff) < n) {
        return FUN_005973d0(&g_AH_Alloc, this, n, 0x40);
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x0082d3a0 ?Grow_d3a0@GrowObj@exe_ah@@QAEPAIH@Z size=42
// RELOC: 0x16 DIR32 _g_AH_Alloc
u32* GrowObj::Grow_d3a0(int n) {
    if ((int)(m8 & 0x3fffffff) < n) {
        return FUN_005973d0(&g_AH_Alloc, this, n, 0x40);
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x0082d3d0 ?Grow_d3d0@GrowObj@exe_ah@@QAEPAIH@Z size=42
// RELOC: 0x16 DIR32 _g_AH_Alloc
u32* GrowObj::Grow_d3d0(int n) {
    if ((int)(m8 & 0x3fffffff) < n) {
        return FUN_005973d0(&g_AH_Alloc, this, n, 0x08);
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x0082d410 ?Grow_d410@GrowObj@exe_ah@@QAEPAIH@Z size=42
// RELOC: 0x16 DIR32 _g_AH_Alloc
u32* GrowObj::Grow_d410(int n) {
    if ((int)(m8 & 0x3fffffff) < n) {
        return FUN_005973d0(&g_AH_Alloc, this, n, 0x08);
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x0082d440 ?Grow_d440@GrowObj@exe_ah@@QAEPAIH@Z size=42
// RELOC: 0x16 DIR32 _g_AH_Alloc
u32* GrowObj::Grow_d440(int n) {
    if ((int)(m8 & 0x3fffffff) < n) {
        return FUN_005973d0(&g_AH_Alloc, this, n, 0x20);
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x0082d470 ?Grow_d470@GrowObj@exe_ah@@QAEPAIH@Z size=42
// RELOC: 0x16 DIR32 _g_AH_Alloc
u32* GrowObj::Grow_d470(int n) {
    if ((int)(m8 & 0x3fffffff) < n) {
        return FUN_005973d0(&g_AH_Alloc, this, n, 0x0c);
    }
    return 0;
}

// ---------------------------------------------------------------------------
// Forwarders into the global allocator.
// ---------------------------------------------------------------------------

// 98.57% register/schedule wall (0x826e40, 0x826ec0): first differing
// instruction `mov edx, [esp+0x4]` (T) vs `mov ecx, [esp+0x4]` (B), with
// `push edx` / `push ecx` and call-symbol name; __cdecl callee adds `add esp,0xc`.
// FUNCTION: SpinTires.exe 0x00826e40 ?Fwd_6e40@exe_ah@@YGXII@Z size=23
// RELOC: 0xb DIR32 _g_AH_Alloc
void __stdcall Fwd_6e40(u32 a, u32 b) {
    FUN_005bf070(&g_AH_Alloc, a, b);
}


// FUNCTION: SpinTires.exe 0x00826ec0 ?Fwd_6ec0@exe_ah@@YGXII@Z size=23
// RELOC: 0xb DIR32 _g_AH_Alloc
void __stdcall Fwd_6ec0(u32 a, u32 b) {
    FUN_005bf070(&g_AH_Alloc, a, b);
}

// ---------------------------------------------------------------------------
// TLS-backed pool frees.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00823390 ?Free4@exe_ah@@YAXPAX@Z size=36
// RELOC: 0xa DIR32 _g_AH_Tls
void Free4(void* p) {
    if (p) {
        TlsPool* t = (TlsPool*)_imp__TlsGetValue(g_AH_Tls);
        PoolAllocator* a = t->m_alloc;
        a->m_vptr->Free(a, p, 0x4);
    }
}

// FUNCTION: SpinTires.exe 0x00825ce0 ?Free12@exe_ah@@YAXPAX@Z size=36
// RELOC: 0xa DIR32 _g_AH_Tls
void Free12(void* p) {
    if (p) {
        TlsPool* t = (TlsPool*)_imp__TlsGetValue(g_AH_Tls);
        PoolAllocator* a = t->m_alloc;
        a->m_vptr->Free(a, p, 0xc);
    }
}

// FUNCTION: SpinTires.exe 0x00825f90 ?Free12_5f90@exe_ah@@YAXPAX@Z size=36
// RELOC: 0xa DIR32 _g_AH_Tls
void Free12_5f90(void* p) {
    if (p) {
        TlsPool* t = (TlsPool*)_imp__TlsGetValue(g_AH_Tls);
        PoolAllocator* a = t->m_alloc;
        a->m_vptr->Free(a, p, 0xc);
    }
}

// FUNCTION: SpinTires.exe 0x00826500 ?Free12_6500@exe_ah@@YAXPAX@Z size=36
// RELOC: 0xa DIR32 _g_AH_Tls
void Free12_6500(void* p) {
    if (p) {
        TlsPool* t = (TlsPool*)_imp__TlsGetValue(g_AH_Tls);
        PoolAllocator* a = t->m_alloc;
        a->m_vptr->Free(a, p, 0xc);
    }
}

// FUNCTION: SpinTires.exe 0x00826740 ?Free12_6740@exe_ah@@YAXPAX@Z size=36
// RELOC: 0xa DIR32 _g_AH_Tls
void Free12_6740(void* p) {
    if (p) {
        TlsPool* t = (TlsPool*)_imp__TlsGetValue(g_AH_Tls);
        PoolAllocator* a = t->m_alloc;
        a->m_vptr->Free(a, p, 0xc);
    }
}

// FUNCTION: SpinTires.exe 0x0082bc90 ?Free12_bc90@exe_ah@@YAXPAX@Z size=36
// RELOC: 0xa DIR32 _g_AH_Tls
void Free12_bc90(void* p) {
    if (p) {
        TlsPool* t = (TlsPool*)_imp__TlsGetValue(g_AH_Tls);
        PoolAllocator* a = t->m_alloc;
        a->m_vptr->Free(a, p, 0xc);
    }
}

// FUNCTION: SpinTires.exe 0x00823300 ?FreeRec_3300@exe_ah@@YAXPAUFreeRec@1@@Z size=35
// RELOC: 0x1 DIR32 _g_AH_Tls
void FreeRec_3300(FreeRec* p) {
    TlsPool* t = (TlsPool*)_imp__TlsGetValue(g_AH_Tls);
    PoolAllocator* a = t->m_alloc;
    a->m_vptr->Free(a, p, p->m4);
}

// FUNCTION: SpinTires.exe 0x008235d0 ?FreeRec_35d0@exe_ah@@YAXPAUFreeRec@1@@Z size=35
// RELOC: 0x1 DIR32 _g_AH_Tls
void FreeRec_35d0(FreeRec* p) {
    TlsPool* t = (TlsPool*)_imp__TlsGetValue(g_AH_Tls);
    PoolAllocator* a = t->m_alloc;
    a->m_vptr->Free(a, p, p->m4);
}

// FUNCTION: SpinTires.exe 0x008237e0 ?FreeRec_37e0@exe_ah@@YAXPAUFreeRec@1@@Z size=35
// RELOC: 0x1 DIR32 _g_AH_Tls
void FreeRec_37e0(FreeRec* p) {
    TlsPool* t = (TlsPool*)_imp__TlsGetValue(g_AH_Tls);
    PoolAllocator* a = t->m_alloc;
    a->m_vptr->Free(a, p, p->m4);
}

// FUNCTION: SpinTires.exe 0x00824200 ?FreeRec_4200@exe_ah@@YAXPAUFreeRec@1@@Z size=35
// RELOC: 0x1 DIR32 _g_AH_Tls
void FreeRec_4200(FreeRec* p) {
    TlsPool* t = (TlsPool*)_imp__TlsGetValue(g_AH_Tls);
    PoolAllocator* a = t->m_alloc;
    a->m_vptr->Free(a, p, p->m4);
}

// FUNCTION: SpinTires.exe 0x00824a40 ?FreeRec_4a40@exe_ah@@YAXPAUFreeRec@1@@Z size=35
// RELOC: 0x1 DIR32 _g_AH_Tls
void FreeRec_4a40(FreeRec* p) {
    TlsPool* t = (TlsPool*)_imp__TlsGetValue(g_AH_Tls);
    PoolAllocator* a = t->m_alloc;
    a->m_vptr->Free(a, p, p->m4);
}

// FUNCTION: SpinTires.exe 0x008254a0 ?FreeRec_54a0@exe_ah@@YAXPAUFreeRec@1@@Z size=35
// RELOC: 0x1 DIR32 _g_AH_Tls
void FreeRec_54a0(FreeRec* p) {
    TlsPool* t = (TlsPool*)_imp__TlsGetValue(g_AH_Tls);
    PoolAllocator* a = t->m_alloc;
    a->m_vptr->Free(a, p, p->m4);
}

// FUNCTION: SpinTires.exe 0x00825ab0 ?FreeRec_5ab0@exe_ah@@YAXPAUFreeRec@1@@Z size=35
// RELOC: 0x1 DIR32 _g_AH_Tls
void FreeRec_5ab0(FreeRec* p) {
    TlsPool* t = (TlsPool*)_imp__TlsGetValue(g_AH_Tls);
    PoolAllocator* a = t->m_alloc;
    a->m_vptr->Free(a, p, p->m4);
}

// FUNCTION: SpinTires.exe 0x0083a860 ?FreeRec_a860@exe_ah@@YAXPAUFreeRec@1@@Z size=35
// RELOC: 0x1 DIR32 _g_AH_Tls
void FreeRec_a860(FreeRec* p) {
    TlsPool* t = (TlsPool*)_imp__TlsGetValue(g_AH_Tls);
    PoolAllocator* a = t->m_alloc;
    a->m_vptr->Free(a, p, p->m4);
}

// ---------------------------------------------------------------------------
// PushObj: append one element, growing storage first when full.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x008284d0 ?Push_4d0@PushObj@exe_ah@@QAEPAEPAI@Z size=48
u8* PushObj::Push_4d0(u32* ctx) {
    if (m_count == (int)(m8 & 0x3fffffff)) {
        FUN_00597460(ctx, this, 0x2);
    }
    u8* p = m_data + m_count * 0x2;
    m_count++;
    return p;
}

// FUNCTION: SpinTires.exe 0x0082ad30 ?Push_ad30@PushObj@exe_ah@@QAEPAEPAI@Z size=51
u8* PushObj::Push_ad30(u32* ctx) {
    if (m_count == (int)(m8 & 0x3fffffff)) {
        FUN_00597460(ctx, this, 0x30);
    }
    u8* p = m_data + m_count * 0x30;
    m_count++;
    return p;
}

// FUNCTION: SpinTires.exe 0x0082d830 ?Push_830@PushObj@exe_ah@@QAEPAEPAI@Z size=48
u8* PushObj::Push_830(u32* ctx) {
    if (m_count == (int)(m8 & 0x3fffffff)) {
        FUN_00597460(ctx, this, 0x4);
    }
    u8* p = m_data + m_count * 0x4;
    m_count++;
    return p;
}

// FUNCTION: SpinTires.exe 0x00838ee0 ?Push_8ee0@PushObj@exe_ah@@QAEPAEPAI@Z size=51
u8* PushObj::Push_8ee0(u32* ctx) {
    if (m_count == (int)(m8 & 0x3fffffff)) {
        FUN_00597460(ctx, this, 0x60);
    }
    u8* p = m_data + m_count * 0x60;
    m_count++;
    return p;
}

// FUNCTION: SpinTires.exe 0x0082d860 ?Push_d860@PushObj@exe_ah@@QAEPAEXZ size=46
// RELOC: 0x14 DIR32 _g_AH_Alloc
u8* PushObj::Push_d860() {
    if (m_count == (int)(m8 & 0x3fffffff)) {
        FUN_00597460(&g_AH_Alloc, this, 0x2);
    }
    u8* p = m_data + m_count * 0x2;
    m_count++;
    return p;
}

// FUNCTION: SpinTires.exe 0x0082f5a0 ?Push_f5a0@PushObj@exe_ah@@QAEPAEXZ size=49
// RELOC: 0x14 DIR32 _g_AH_Alloc
u8* PushObj::Push_f5a0() {
    if (m_count == (int)(m8 & 0x3fffffff)) {
        FUN_00597460(&g_AH_Alloc, this, 0x30);
    }
    u8* p = m_data + m_count * 0x30;
    m_count++;
    return p;
}

// FUNCTION: SpinTires.exe 0x00837c50 ?Push_7c50@PushObj@exe_ah@@QAEPAEXZ size=46
// RELOC: 0x14 DIR32 _g_AH_Alloc
u8* PushObj::Push_7c50() {
    if (m_count == (int)(m8 & 0x3fffffff)) {
        FUN_00597460(&g_AH_Alloc, this, 0x4);
    }
    u8* p = m_data + m_count * 0x4;
    m_count++;
    return p;
}

// FUNCTION: SpinTires.exe 0x00837c80 ?Push_7c80@PushObj@exe_ah@@QAEPAEXZ size=46
// RELOC: 0x14 DIR32 _g_AH_Alloc
u8* PushObj::Push_7c80() {
    if (m_count == (int)(m8 & 0x3fffffff)) {
        FUN_00597460(&g_AH_Alloc, this, 0x2);
    }
    u8* p = m_data + m_count * 0x2;
    m_count++;
    return p;
}

// FUNCTION: SpinTires.exe 0x00838f20 ?Push_8f20@PushObj@exe_ah@@QAEPAEXZ size=49
// RELOC: 0x14 DIR32 _g_AH_Alloc
u8* PushObj::Push_8f20() {
    if (m_count == (int)(m8 & 0x3fffffff)) {
        FUN_00597460(&g_AH_Alloc, this, 0x30);
    }
    u8* p = m_data + m_count * 0x30;
    m_count++;
    return p;
}

// FUNCTION: SpinTires.exe 0x00839d10 ?Push_9d10@PushObj@exe_ah@@QAEPAEXZ size=46
// RELOC: 0x14 DIR32 _g_AH_Alloc
u8* PushObj::Push_9d10() {
    if (m_count == (int)(m8 & 0x3fffffff)) {
        FUN_00597460(&g_AH_Alloc, this, 0x4);
    }
    u8* p = m_data + m_count * 0x4;
    m_count++;
    return p;
}

// FUNCTION: SpinTires.exe 0x00839fb0 ?Push_9fb0@PushObj@exe_ah@@QAEPAEXZ size=49
// RELOC: 0x14 DIR32 _g_AH_Alloc
u8* PushObj::Push_9fb0() {
    if (m_count == (int)(m8 & 0x3fffffff)) {
        FUN_00597460(&g_AH_Alloc, this, 0x60);
    }
    u8* p = m_data + m_count * 0x60;
    m_count++;
    return p;
}

// FUNCTION: SpinTires.exe 0x0083cec0 ?Push_cec0@PushObj@exe_ah@@QAEPAEXZ size=49
// RELOC: 0x14 DIR32 _g_AH_Alloc
u8* PushObj::Push_cec0() {
    if (m_count == (int)(m8 & 0x3fffffff)) {
        FUN_00597460(&g_AH_Alloc, this, 0x60);
    }
    u8* p = m_data + m_count * 0x60;
    m_count++;
    return p;
}

// FUNCTION: SpinTires.exe 0x0082ef30 ?Rel_ef30@PushObj@exe_ah@@QAEXXZ size=63
// RELOC: 0x15 DIR32 _g_AH_Alloc
// RELOC: 0x2a DIR32 _g_AH_Alloc
void PushObj::Rel_ef30() {
    m_count = 0;
    if (!(m8 & 0x80000000)) {
        void* data = m_data;
        Allocator* a = &g_AH_Alloc;
        u32 size = (m8 & 0x3fffffff) * 0x60;
        a->m_vptr->Free(a, data, size);
    }
    m_data = 0;
    m8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0082d730 ?Rel_730@PushObj@exe_ah@@QAEXXZ size=63
// RELOC: 0x15 DIR32 _g_AH_Alloc
// RELOC: 0x2a DIR32 _g_AH_Alloc
void PushObj::Rel_730() {
    m_count = 0;
    if (!(m8 & 0x80000000)) {
        void* data = m_data;
        Allocator* a = &g_AH_Alloc;
        u32 size = (m8 & 0x3fffffff) * 0x50;
        a->m_vptr->Free(a, data, size);
    }
    m_data = 0;
    m8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0082f560 ?Rel_560@PushObj@exe_ah@@QAEXXZ size=63
// RELOC: 0x15 DIR32 _g_AH_Alloc
// RELOC: 0x2a DIR32 _g_AH_Alloc
void PushObj::Rel_560() {
    m_count = 0;
    if (!(m8 & 0x80000000)) {
        void* data = m_data;
        Allocator* a = &g_AH_Alloc;
        u32 size = (m8 & 0x3fffffff) * 0x30;
        a->m_vptr->Free(a, data, size);
    }
    m_data = 0;
    m8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008375d0 ?Rel_75d0@PushObj@exe_ah@@QAEXXZ size=63
// RELOC: 0x15 DIR32 _g_AH_Alloc
// RELOC: 0x2a DIR32 _g_AH_Alloc
void PushObj::Rel_75d0() {
    m_count = 0;
    if (!(m8 & 0x80000000)) {
        void* data = m_data;
        Allocator* a = &g_AH_Alloc;
        u32 size = (m8 & 0x3fffffff) * 0x50;
        a->m_vptr->Free(a, data, size);
    }
    m_data = 0;
    m8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00837610 ?Rel_7610@PushObj@exe_ah@@QAEXXZ size=63
// RELOC: 0x15 DIR32 _g_AH_Alloc
// RELOC: 0x2a DIR32 _g_AH_Alloc
void PushObj::Rel_7610() {
    m_count = 0;
    if (!(m8 & 0x80000000)) {
        void* data = m_data;
        Allocator* a = &g_AH_Alloc;
        u32 size = (m8 & 0x3fffffff) * 0x50;
        a->m_vptr->Free(a, data, size);
    }
    m_data = 0;
    m8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00838e60 ?Rel_8e60@PushObj@exe_ah@@QAEXXZ size=63
// RELOC: 0x15 DIR32 _g_AH_Alloc
// RELOC: 0x2a DIR32 _g_AH_Alloc
void PushObj::Rel_8e60() {
    m_count = 0;
    if (!(m8 & 0x80000000)) {
        void* data = m_data;
        Allocator* a = &g_AH_Alloc;
        u32 size = (m8 & 0x3fffffff) * 0x60;
        a->m_vptr->Free(a, data, size);
    }
    m_data = 0;
    m8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00838ea0 ?Rel_8ea0@PushObj@exe_ah@@QAEXXZ size=63
// RELOC: 0x15 DIR32 _g_AH_Alloc
// RELOC: 0x2a DIR32 _g_AH_Alloc
void PushObj::Rel_8ea0() {
    m_count = 0;
    if (!(m8 & 0x80000000)) {
        void* data = m_data;
        Allocator* a = &g_AH_Alloc;
        u32 size = (m8 & 0x3fffffff) * 0x30;
        a->m_vptr->Free(a, data, size);
    }
    m_data = 0;
    m8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008396a0 ?Rel_96a0@PushObj@exe_ah@@QAEXXZ size=63
// RELOC: 0x15 DIR32 _g_AH_Alloc
// RELOC: 0x2a DIR32 _g_AH_Alloc
void PushObj::Rel_96a0() {
    m_count = 0;
    if (!(m8 & 0x80000000)) {
        void* data = m_data;
        Allocator* a = &g_AH_Alloc;
        u32 size = (m8 & 0x3fffffff) * 0x50;
        a->m_vptr->Free(a, data, size);
    }
    m_data = 0;
    m8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0083c3d0 ?Rel_c3d0@PushObj@exe_ah@@QAEXXZ size=63
// RELOC: 0x15 DIR32 _g_AH_Alloc
// RELOC: 0x2a DIR32 _g_AH_Alloc
void PushObj::Rel_c3d0() {
    m_count = 0;
    if (!(m8 & 0x80000000)) {
        void* data = m_data;
        Allocator* a = &g_AH_Alloc;
        u32 size = (m8 & 0x3fffffff) * 0x50;
        a->m_vptr->Free(a, data, size);
    }
    m_data = 0;
    m8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00839610 ?Rel_9610@RelObj10@exe_ah@@QAEXXZ size=65
// RELOC: 0x16 DIR32 _g_AH_Alloc
// RELOC: 0x2b DIR32 _g_AH_Alloc
void RelObj10::Rel_9610() {
    m_count = 0;
    if (!(m8 & 0x80000000)) {
        void* data = m_data;
        Allocator* a = &g_AH_Alloc;
        u32 size = (m8 & 0x3fffffff) * 0x50;
        a->m_vptr->Free(a, data, size);
    }
    m_data = 0;
    m8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00827500 ?Rel_500@PushObj@exe_ah@@QAEXPAUAllocator@2@@Z size=60
void PushObj::Rel_500(Allocator* a) {
    m_count = 0;
    if (!(m8 & 0x80000000)) {
        void* data = m_data;
        u32 size = (m8 & 0x3fffffff) * 0x50;
        a->m_vptr->Free(a, data, size);
    }
    m_data = 0;
    m8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0082a2c0 ?Rel_2c0@PushObj@exe_ah@@QAEXPAUAllocator@2@@Z size=60
void PushObj::Rel_2c0(Allocator* a) {
    m_count = 0;
    if (!(m8 & 0x80000000)) {
        void* data = m_data;
        u32 size = (m8 & 0x3fffffff) * 0x60;
        a->m_vptr->Free(a, data, size);
    }
    m_data = 0;
    m8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0082ace0 ?Rel_ce0@PushObj@exe_ah@@QAEXPAUAllocator@2@@Z size=60
void PushObj::Rel_ce0(Allocator* a) {
    m_count = 0;
    if (!(m8 & 0x80000000)) {
        void* data = m_data;
        u32 size = (m8 & 0x3fffffff) * 0x30;
        a->m_vptr->Free(a, data, size);
    }
    m_data = 0;
    m8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0082d770 ?Rel_d770@PushObj@exe_ah@@QAEXPAUAllocator@2@@Z size=60
void PushObj::Rel_d770(Allocator* a) {
    m_count = 0;
    if (!(m8 & 0x80000000)) {
        void* data = m_data;
        u32 size = (m8 & 0x3fffffff) * 0x50;
        a->m_vptr->Free(a, data, size);
    }
    m_data = 0;
    m8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0082d7f0 ?Rel_7f0@PushObj@exe_ah@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_AH_Alloc
// RELOC: 0x28 DIR32 _g_AH_Alloc
void PushObj::Rel_7f0() {
    m_count = 0;
    if (!(m8 & 0x80000000)) {
        void* data = m_data;
        Allocator* a = &g_AH_Alloc;
        u32 size = (m8 & 0x3fffffff) * 0x4;
        a->m_vptr->Free(a, data, size);
    }
    m_data = 0;
    m8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00837b20 ?Rel_7b20@PushObj@exe_ah@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_AH_Alloc
// RELOC: 0x28 DIR32 _g_AH_Alloc
void PushObj::Rel_7b20() {
    m_count = 0;
    if (!(m8 & 0x80000000)) {
        void* data = m_data;
        Allocator* a = &g_AH_Alloc;
        u32 size = (m8 & 0x3fffffff) * 0x4;
        a->m_vptr->Free(a, data, size);
    }
    m_data = 0;
    m8 = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0083cd60 ?Rel_cd60@PushObj@exe_ah@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_AH_Alloc
// RELOC: 0x28 DIR32 _g_AH_Alloc
void PushObj::Rel_cd60() {
    m_count = 0;
    if (!(m8 & 0x80000000)) {
        void* data = m_data;
        Allocator* a = &g_AH_Alloc;
        u32 size = (m8 & 0x3fffffff) * 0x4;
        a->m_vptr->Free(a, data, size);
    }
    m_data = 0;
    m8 = 0x80000000;
}

// ---------------------------------------------------------------------------
// TripleSet
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00821d70 ?Set_1d70@TripleSet@exe_ah@@QAEPAU12@III@Z size=25
TripleSet* TripleSet::Set_1d70(u32 a, u32 b, u32 c) {
    m0 = a;
    m4 = b;
    m8 = c;
    return this;
}

// FUNCTION: SpinTires.exe 0x00822d50 ?Set_2d50@TripleSet@exe_ah@@QAEXIII@Z size=23
void TripleSet::Set_2d50(u32 a, u32 b, u32 c) {
    m0 = a;
    m4 = b;
    m8 = c;
}

// FUNCTION: SpinTires.exe 0x008273c0 ?Set_273c0@TripleSet@exe_ah@@QAEXIIII@Z size=23
void TripleSet::Set_273c0(u32 a, u32 b, u32 c, u32 d) {
    (void)d;
    m0 = a;
    m4 = b;
    m8 = c;
}

// FUNCTION: SpinTires.exe 0x0082acc0 ?Set_2acc0@TripleSet@exe_ah@@QAEXIIII@Z size=23
void TripleSet::Set_2acc0(u32 a, u32 b, u32 c, u32 d) {
    (void)d;
    m0 = a;
    m4 = b;
    m8 = c;
}

// FUNCTION: SpinTires.exe 0x0082d520 ?Set_2d520@TripleSet@exe_ah@@QAEXIII@Z size=28
void TripleSet::Set_2d520(u32 a, u32 b, u32 c) {
    m0 = a;
    m4 = b;
    m8 = c | 0x80000000;
}

// FUNCTION: SpinTires.exe 0x0082ef70 ?Set_2ef70@TripleSet@exe_ah@@QAEXIII@Z size=28
void TripleSet::Set_2ef70(u32 a, u32 b, u32 c) {
    m0 = a;
    m4 = b;
    m8 = c | 0x80000000;
}

// ---------------------------------------------------------------------------
// FlagsObj
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x008224f0 ?GetFlags_24f0@FlagsObj@exe_ah@@QBEIXZ size=9
u32 FlagsObj::GetFlags_24f0() const {
    return m8 & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x00822610 ?GetFlags_2610@FlagsObj@exe_ah@@QBEIXZ size=9
u32 FlagsObj::GetFlags_2610() const {
    return m8 & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x008226f0 ?GetFlags_26f0@FlagsObj@exe_ah@@QBEIXZ size=9
u32 FlagsObj::GetFlags_26f0() const {
    return m8 & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x00822d10 ?GetFlags_2d10@FlagsObj@exe_ah@@QBEIXZ size=9
u32 FlagsObj::GetFlags_2d10() const {
    return m8 & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x00822d70 ?GetFlags_2d70@FlagsObj@exe_ah@@QBEIXZ size=9
u32 FlagsObj::GetFlags_2d70() const {
    return m8 & 0x3fffffff;
}

// ---------------------------------------------------------------------------
// SubObj
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x008226e0 ?Sub_26e0@SubObj@exe_ah@@QAEXI@Z size=10
void SubObj::Sub_26e0(u32 n) {
    m4 -= n;
}

// FUNCTION: SpinTires.exe 0x008276e0 ?Sub_76e0@SubObj@exe_ah@@QAEXI@Z size=10
void SubObj::Sub_76e0(u32 n) {
    m4 -= n;
}

// FUNCTION: SpinTires.exe 0x0082a300 ?Sub_a300@SubObj@exe_ah@@QAEXI@Z size=10
void SubObj::Sub_a300(u32 n) {
    m4 -= n;
}

// FUNCTION: SpinTires.exe 0x0082ad20 ?Sub_ad20@SubObj@exe_ah@@QAEXI@Z size=10
void SubObj::Sub_ad20(u32 n) {
    m4 -= n;
}

// ---------------------------------------------------------------------------
// ByteQuad
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x008212d0 ?GetBE_12d0@ByteQuad@exe_ah@@QBEIXZ size=32
u32 ByteQuad::GetBE_12d0() const {
    return (((u32)m7 << 8 | m6) << 8 | m5) << 8 | m4;
}

// FUNCTION: SpinTires.exe 0x008212f0 ?SetBE_12f0@ByteQuad@exe_ah@@QAEXI@Z size=32
void ByteQuad::SetBE_12f0(u32 v) {
    m5 = (u8)(v >> 8);
    m4 = (u8)v;
    m6 = (u8)(v >> 16);
    m7 = (u8)(v >> 24);
}

// ---------------------------------------------------------------------------
// FlagWord
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00821370 ?Set_1370@FlagWord@exe_ah@@QAEX_NI@Z size=26
void FlagWord::Set_1370(bool f, u32 v) {
    m18 = v;
    if (f) {
        mc |= 0x200;
    }
}

// ---------------------------------------------------------------------------
// HalfObj / WordObj / Byte3
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x008213f0 ?GetBit_13f0@HalfObj@exe_ah@@QBEIXZ size=8
u32 HalfObj::GetBit_13f0() const {
    return m4 & 1;
}

// FUNCTION: SpinTires.exe 0x00821e40 ?IsNonZero_1e40@HalfObj@exe_ah@@QBEHXZ size=9
int HalfObj::IsNonZero_1e40() const {
    return m0 != 0;
}

// FUNCTION: SpinTires.exe 0x00821ea0 ?IsNotFFFF_1ea0@HalfObj@exe_ah@@QBE_NXZ size=16
bool HalfObj::IsNotFFFF_1ea0() const {
    return m0 != 0xffff;
}

// FUNCTION: SpinTires.exe 0x00821ee0 ?IsNotMax_1ee0@WordObj@exe_ah@@QBE_NXZ size=12
bool WordObj::IsNotMax_1ee0() const {
    return m0 != 0x7fffffff;
}

// FUNCTION: SpinTires.exe 0x00821d30 ?GetHigh_1d30@Byte3@exe_ah@@QBEIXZ size=10
u32 Byte3::GetHigh_1d30() const {
    return m3 & 0x80;
}

// FUNCTION: SpinTires.exe 0x00821d40 ?Get14_1d40@Byte3@exe_ah@@QBEIXZ size=19
u32 Byte3::Get14_1d40() const {
    return (((m3 & 0x7f) << 16) | m4) << 1;
}

// FUNCTION: SpinTires.exe 0x00821d60 ?Get15_1d60@Byte3@exe_ah@@QBEIXZ size=14
u32 Byte3::Get15_1d60() const {
    return ((u32)m3 << 16) | m4;
}

// ---------------------------------------------------------------------------
// Pair32
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00821420 ?And_1420@Pair32@exe_ah@@QAEXPAI0@Z size=17
void Pair32::And_1420(u32* a, u32* b) {
    m0 = *a & *b;
}

// FUNCTION: SpinTires.exe 0x00821440 ?Or_1440@Pair32@exe_ah@@QAEXPAI0@Z size=17
void Pair32::Or_1440(u32* a, u32* b) {
    m0 = *a | *b;
}

// FUNCTION: SpinTires.exe 0x00821460 ?Copy_1460@Pair32@exe_ah@@QAEXPAU12@@Z size=17
void Pair32::Copy_1460(Pair32* p) {
    m0 = p->m0;
    m4 = p->m4;
}

// FUNCTION: SpinTires.exe 0x00821480 ?Fill_1480@Pair32@exe_ah@@QAEXI@Z size=12
void Pair32::Fill_1480(u32 v) {
    m0 = v;
    m4 = v;
}

// FUNCTION: SpinTires.exe 0x00821c30 ?Sum_1c30@Pair32@exe_ah@@QAEHPAU12@@Z size=12
int Pair32::Sum_1c30(Pair32* p) {
    return p->m4 + p->m0;
}

// FUNCTION: SpinTires.exe 0x00821490 ?And2_1490@Pair32@exe_ah@@QAEXPAI0@Z size=28
void Pair32::And2_1490(u32* a, u32* b) {
    m0 = *a & *b;
    m4 = a[1] & b[1];
}

// FUNCTION: SpinTires.exe 0x008214b0 ?Or2_14b0@Pair32@exe_ah@@QAEXPAI0@Z size=28
void Pair32::Or2_14b0(u32* a, u32* b) {
    m0 = *a | *b;
    m4 = a[1] | b[1];
}

// FUNCTION: SpinTires.exe 0x008214d0 ?LessPair_14d0@exe_ah@@YA_NPAUPair32@1@0@Z size=38
bool LessPair_14d0(Pair32* a, Pair32* b) {
    return a->m0 < b->m0 || (a->m0 == b->m0 && a->m4 < b->m4);
}

// ---------------------------------------------------------------------------
// FloatObj
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00821600 ?Add_1600@FloatObj@exe_ah@@QAEXPAM0@Z size=17
void FloatObj::Add_1600(float* a, float* b) {
    m_f = *a + *b;
}

// FUNCTION: SpinTires.exe 0x00821620 ?Add_1620@FloatObj@exe_ah@@QAEXPAM@Z size=13
void FloatObj::Add_1620(float* a) {
    m_f = *a + m_f;
}

// FUNCTION: SpinTires.exe 0x00821500 ?Compare_1500@FloatObj@exe_ah@@QAEPAIPAIPAM@Z size=38
u32* FloatObj::Compare_1500(u32* out, float* b) {
    *out = (m_f >= *b) ? 0xf : 0;
    return out;
}

// FUNCTION: SpinTires.exe 0x00821390 ?Sub3_1390@Vec4@exe_ah@@QAEPAU12@PAU12@00@Z size=69
Vec4* Vec4::Sub3_1390(Vec4* a, Vec4* b, Vec4* c) {
    x = a->x - b->x * c->x;
    y = a->y - b->y * c->y;
    z = a->z - b->z * c->z;
    w = a->w - b->w * c->w;
    return this;
}

// ---------------------------------------------------------------------------
// BitOps
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00821780 ?Index_1780@BitOps@exe_ah@@QAEIPAUWord2@2@@Z size=25
u32 BitOps::Index_1780(Word2* p) {
    return (p->m_hi & 1) + 2 * (p->m_lo + ((p->m_hi >> 1) & 1));
}

// ---------------------------------------------------------------------------
// MapObj
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00821bc0 ?Map_1bc0@MapObj@exe_ah@@QAEHPAH@Z size=44
int MapObj::Map_1bc0(int* v) {
    int x = *v;
    if (x < m44) {
        return x >> 1;
    }
    return (x - m44) / 3 + (m44 >> 1);
}

// ---------------------------------------------------------------------------
// InitObj
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00821bf0 ?Init_1bf0@InitObj@exe_ah@@QAEPAU12@XZ size=20
InitObj* InitObj::Init_1bf0() {
    m0 = 1;
    m4 = 0;
    m8 = 0;
    mc = 0;
    return this;
}

// ---------------------------------------------------------------------------
// Quad
// ---------------------------------------------------------------------------

// Residue: target `<nop>` vs base `shr edx, 0x4` (register/schedule).
// FUNCTION: SpinTires.exe 0x00822360 ?Shr4_2360@Quad@exe_ah@@QAEXPAU12@@Z size=41
void Quad::Shr4_2360(Quad* p) {
    m0 = p->m0 >> 4;
    m4 = p->m4 >> 4;
    m8 = p->m8 >> 4;
    mc = p->mc >> 4;
}

// Residue: target `<nop>` vs base `shl edx, 0x1c` (register/schedule).
// FUNCTION: SpinTires.exe 0x00822390 ?Shl28_2390@Quad@exe_ah@@QAEXPAU12@@Z size=41
void Quad::Shl28_2390(Quad* p) {
    m0 = p->m0 << 28;
    m4 = p->m4 << 28;
    m8 = p->m8 << 28;
    mc = p->mc << 28;
}

// Residue: target `<nop>` vs base `shr edx, 0x1c` (register/schedule).
// FUNCTION: SpinTires.exe 0x008223c0 ?Shr28_23c0@Quad@exe_ah@@QAEXPAU12@@Z size=41
void Quad::Shr28_23c0(Quad* p) {
    m0 = p->m0 >> 28;
    m4 = p->m4 >> 28;
    m8 = p->m8 >> 28;
    mc = p->mc >> 28;
}

// ---------------------------------------------------------------------------
// BoolOut
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00822440 ?Set_2440@BoolOut@exe_ah@@QBEPA_NPA_N@Z size=17
bool* BoolOut::Set_2440(bool* out) const {
    *out = mc != m0;
    return out;
}

// FUNCTION: SpinTires.exe 0x00822a80 ?Set_2a80@BoolOut@exe_ah@@QBEPAEPAE@Z size=17
u8* BoolOut::Set_2a80(u8* out) const {
    *out = (u8)(mc != m0);
    return out;
}

// FUNCTION: SpinTires.exe 0x00822b20 ?Set_2b20@BoolOut@exe_ah@@QBEPAEPAE@Z size=17
u8* BoolOut::Set_2b20(u8* out) const {
    *out = (u8)(mc != m0);
    return out;
}

// ---------------------------------------------------------------------------
// Pair16
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x008225a0 ?Set_25a0@Pair16@exe_ah@@QAEPAU12@PAG0@Z size=26
Pair16* Pair16::Set_25a0(u16* a, u16* b) {
    m0 = *a;
    m2 = *b;
    return this;
}

// ---------------------------------------------------------------------------
// CopyWords
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x008225e0 ?CopyWords@exe_ah@@YAXPAI0H@Z size=34
void CopyWords(u32* dst, u32* src, int count) {
    for (int i = 0; i < count; i++) {
        dst[i] = src[i];
    }
}

// FUNCTION: SpinTires.exe 0x008225c0 ?CopyBytes@exe_ah@@YAXPAE0H@Z size=32
void CopyBytes(u8* dst, u8* src, int count) {
    for (int i = 0; i < count; i++) {
        dst[i] = src[i];
    }
}

// FUNCTION: SpinTires.exe 0x00822510 ?Copy10@exe_ah@@YAXPAUPair32@1@0@Z size=38
void Copy10(Pair32* dst, Pair32* src) {
    int n = 10;
    do {
        *dst = *src;
        dst++;
        src++;
    } while (--n);
}

// ---------------------------------------------------------------------------
// Byte-addressed tables
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00822130 ?Last_2130@List80@exe_ah@@QAEPAUElem80@2@XZ size=16
Elem80* List80::Last_2130() {
    return &m_array[m_count - 1];
}

// FUNCTION: SpinTires.exe 0x00822340 ?At_2340@List80@exe_ah@@QAEPAUElem80@2@H@Z size=15
Elem80* List80::At_2340(int index) {
    return &m_array[index];
}

// FUNCTION: SpinTires.exe 0x00822150 ?At_2150@List4@exe_ah@@QAEPAEH@Z size=12
u8* List4::At_2150(int index) {
    return m_data + index * 4;
}

// FUNCTION: SpinTires.exe 0x00822670 ?At_2670@List4@exe_ah@@QAEPAEH@Z size=12
u8* List4::At_2670(int index) {
    return m_data + index * 4;
}

// FUNCTION: SpinTires.exe 0x00822200 ?At_2200@List8@exe_ah@@QAEPAEH@Z size=12
u8* List8::At_2200(int index) {
    return m_data + index * 8;
}

// FUNCTION: SpinTires.exe 0x00822210 ?At_2210@List8@exe_ah@@QAEPAEH@Z size=12
u8* List8::At_2210(int index) {
    return m_data + index * 8;
}

// FUNCTION: SpinTires.exe 0x00822250 ?At_2250@List8@exe_ah@@QAEPAEH@Z size=12
u8* List8::At_2250(int index) {
    return m_data + index * 8;
}

// FUNCTION: SpinTires.exe 0x00822260 ?At_2260@List8@exe_ah@@QAEPAEH@Z size=12
u8* List8::At_2260(int index) {
    return m_data + index * 8;
}

// FUNCTION: SpinTires.exe 0x00826d50 ?At_6d50@List8@exe_ah@@QAEPAEG@Z size=13
u8* List8::At_6d50(u16 index) {
    return m_data + index * 8;
}

// FUNCTION: SpinTires.exe 0x00826d60 ?At_6d60@List8@exe_ah@@QAEPAEG@Z size=13
u8* List8::At_6d60(u16 index) {
    return m_data + index * 8;
}

// FUNCTION: SpinTires.exe 0x00826d90 ?At_6d90@List8@exe_ah@@QAEPAEG@Z size=13
u8* List8::At_6d90(u16 index) {
    return m_data + index * 8;
}

// FUNCTION: SpinTires.exe 0x00826da0 ?At_6da0@List8@exe_ah@@QAEPAEG@Z size=13
u8* List8::At_6da0(u16 index) {
    return m_data + index * 8;
}

// FUNCTION: SpinTires.exe 0x00826dc0 ?At_6dc0@List8@exe_ah@@QAEPAEG@Z size=13
u8* List8::At_6dc0(u16 index) {
    return m_data + index * 8;
}

// FUNCTION: SpinTires.exe 0x008222a0 ?At_22a0@List32@exe_ah@@QAEPAEH@Z size=12
u8* List32::At_22a0(int index) {
    return m_data + index * 0x20;
}

// FUNCTION: SpinTires.exe 0x008222b0 ?At_22b0@List32@exe_ah@@QAEPAEH@Z size=12
u8* List32::At_22b0(int index) {
    return m_data + index * 0x20;
}

// FUNCTION: SpinTires.exe 0x00826dd0 ?At_6dd0@List32@exe_ah@@QAEPAEG@Z size=13
u8* List32::At_6dd0(u16 index) {
    return m_data + index * 0x20;
}

// FUNCTION: SpinTires.exe 0x00826df0 ?At_6df0@List32@exe_ah@@QAEPAEG@Z size=13
u8* List32::At_6df0(u16 index) {
    return m_data + index * 0x20;
}

// FUNCTION: SpinTires.exe 0x008221a0 ?At_21a0@List64@exe_ah@@QAEPAEH@Z size=12
u8* List64::At_21a0(int index) {
    return m_data + index * 0x40;
}

// FUNCTION: SpinTires.exe 0x008222f0 ?At_22f0@List12@exe_ah@@QAEPAEH@Z size=15
u8* List12::At_22f0(int index) {
    return m_data + index * 0x0C;
}

// FUNCTION: SpinTires.exe 0x00822b90 ?At_2b90@List96@exe_ah@@QAEPAEH@Z size=15
u8* List96::At_2b90(int index) {
    return m_data + index * 0x60;
}

// FUNCTION: SpinTires.exe 0x00822bd0 ?At_2bd0@List6@exe_ah@@QAEPAEH@Z size=15
u8* List6::At_2bd0(int index) {
    return m_data + index * 0x06;
}

// FUNCTION: SpinTires.exe 0x00822be0 ?At_2be0@List48@exe_ah@@QAEPAEH@Z size=15
u8* List48::At_2be0(int index) {
    return m_data + index * 0x30;
}

// ---------------------------------------------------------------------------
// Grid element accessors and mixed init blocks.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00823370 ?Bump_3370@BumpObj@exe_ah@@QAEII@Z size=19
u32 BumpObj::Bump_3370(u32 n) {
    u32 old = m0;
    m0 = old + ((n + 0xf) & ~0xf);
    return old;
}

// FUNCTION: SpinTires.exe 0x00823400 ?Set4_3400@PtrSlot@exe_ah@@QAEXI@Z size=12
void PtrSlot::Set4_3400(u32 v) {
    m0[1] = v;
}

// FUNCTION: SpinTires.exe 0x00823410 ?At_3410@Grid2@exe_ah@@QAEPAEH@Z size=21
u8* Grid2::At_3410(int i) {
    return m_data + i * (m13 * m12);
}

// FUNCTION: SpinTires.exe 0x00823430 ?At_3430@Grid2@exe_ah@@QAEPAEH@Z size=21
u8* Grid2::At_3430(int i) {
    return m_data + i * (m13 * m12);
}

// FUNCTION: SpinTires.exe 0x00823450 ?Get32_3450@Grid2@exe_ah@@QAEIH@Z size=51
u32 Grid2::Get32_3450(int i) {
    u8* p = m_data + i * (m13 * m12);
    return (((u32)p[3] << 8 | p[2]) << 8 | p[1]) << 8 | p[0];
}

// FUNCTION: SpinTires.exe 0x00823490 ?Set32_3490@Grid2@exe_ah@@QAEXHI@Z size=49
void Grid2::Set32_3490(int i, u32 v) {
    u8* p = m_data + i * (m13 * m12);
    p[1] = (u8)(v >> 8);
    p[0] = (u8)v;
    p[2] = (u8)(v >> 16);
    p[3] = (u8)(v >> 24);
}

// FUNCTION: SpinTires.exe 0x008236f0 ?Get_36f0@Table14@exe_ah@@QBEIH@Z size=13
u32 Table14::Get_36f0(int i) const {
    return m_table[i];
}

// FUNCTION: SpinTires.exe 0x00823720 ?GetFirst_3720@List80B@exe_ah@@QAEIXZ size=16
u32 List80B::GetFirst_3720() {
    return m_array[m_count - 1].m0;
}

// FUNCTION: SpinTires.exe 0x00823730 ?Get10_3730@List80B@exe_ah@@QAEPAIXZ size=16
u32* List80B::Get10_3730() {
    return &m_array[m_count - 1].m10;
}

// Residue: target `mov [eax+0x22], cx` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x00823770 ?Init_3770@Init53@exe_ah@@QAEPAU12@XZ size=53
Init53* Init53::Init_3770() {
    m22 = 0xffff;
    m30 = 0;
    m32 = 0xffff;
    m34 = 0xffff;
    m38 = 0x7fffffff;
    m3c = 0xffff;
    m36 = 0;
    m24 = 0;
    m28 = 0;
    return this;
}

// FUNCTION: SpinTires.exe 0x008237b0 ?IsEmpty_37b0@Init53@exe_ah@@QBE_NXZ size=10
bool Init53::IsEmpty_37b0() const {
    return m32 == 0;
}

// FUNCTION: SpinTires.exe 0x008237c0 ?Init_37c0@WordInit@exe_ah@@QAEPAU12@XZ size=18
WordInit* WordInit::Init_37c0() {
    m6 = 0xffff;
    m4 = 0;
    return this;
}

// FUNCTION: SpinTires.exe 0x00826ca0 ?Assign_6ca0@Trio@exe_ah@@QAEPAU12@PAU12@@Z size=29
Trio* Trio::Assign_6ca0(Trio* p) {
    m0 = p->m0;
    m4 = p->m4;
    m6 = p->m6;
    return this;
}

// FUNCTION: SpinTires.exe 0x00826d00 ?Less_6d00@WordRef@exe_ah@@QBEHG@Z size=15
int WordRef::Less_6d00(u16 v) const {
    return m0 < v;
}

// FUNCTION: SpinTires.exe 0x00826d80 ?Get4_6d80@WordRef@exe_ah@@QBEPAGPAG@Z size=14
u16* WordRef::Get4_6d80(u16* out) const {
    *out = m4;
    return out;
}

// ---------------------------------------------------------------------------
// Descending insertion sort over Item8 records.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00827550 ?SortDesc_7550@exe_ah@@YAXPAUItem8@1@H@Z size=88
void SortDesc_7550(Item8* a, int n) {
    for (int i = 0; i < n; i++) {
        Item8 key = a[i];
        int j = i;
        while (j > 0 && (key.m_lo < a[j - 1].m_lo ||
                        (key.m_lo == a[j - 1].m_lo && key.m_hi < a[j - 1].m_hi))) {
            a[j] = a[j - 1];
            j--;
        }
        a[j] = key;
    }
}

// FUNCTION: SpinTires.exe 0x0082d690 ?SortDesc_d690@exe_ah@@YAXPAUItem8@1@H@Z size=88
void SortDesc_d690(Item8* a, int n) {
    for (int i = 0; i < n; i++) {
        Item8 key = a[i];
        int j = i;
        while (j > 0 && (key.m_lo < a[j - 1].m_lo ||
                        (key.m_lo == a[j - 1].m_lo && key.m_hi < a[j - 1].m_hi))) {
            a[j] = a[j - 1];
            j--;
        }
        a[j] = key;
    }
}

// ---------------------------------------------------------------------------
// Release helpers.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0082d280 ?Set_d280@List64Clear@exe_ah@@QAEXG@Z size=51
void List64Clear::Set_d280(u16 index) {
    Elem64* e = &m_data[index];
    e->m36 = 0;
    e->m24 = 0;
    e->m28 = 0;
    m_data[index].m0 = mc;
    mc = index;
}

// Residue: target `mov eax, [ecx]` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x00837550 ?Clear_7550@List64Clear@exe_ah@@QAEXXZ size=70
void List64Clear::Clear_7550() {
    int i = m_count - 1;
    while (i >= 0) {
        m_data[i].m24 = 0;
        m_data[i].m28 = 0;
        m_data[i].m36 = 0;
        i--;
    }
    m_count = 0;
    mc = 0xffffffff;
}

// FUNCTION: SpinTires.exe 0x0082d2c0 ?Set_d2c0@List8B@exe_ah@@QAEXG@Z size=40
void List8B::Set_d2c0(u16 index) {
    m_data[index].m4 = 0;
    m_data[index].m0 = mc;
    mc = index;
}

// Residue: target `mov edx, [ecx]` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x008375a0 ?Clear_75a0@List8B@exe_ah@@QAEXXZ size=45
void List8B::Clear_75a0() {
    int i = m_count - 1;
    while (i >= 0) {
        m_data[i].m4 = 0;
        i--;
    }
    mc = 0xffffffff;
    m_count = 0;
}

// ---------------------------------------------------------------------------
// Member-wise copies.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0082ee20 ?Copy_ee20@Part54@exe_ah@@QAEPAU12@PAU12@@Z size=115
Part54* Part54::Copy_ee20(Part54* p) {
    m00 = p->m00;
    m04 = p->m04;
    m08 = p->m08;
    m0c = p->m0c;
    m10 = p->m10;
    m14 = p->m14;
    m18 = p->m18;
    m1c = p->m1c;
    m20 = p->m20;
    m30 = p->m30;
    m34 = p->m34;
    m38 = p->m38;
    m3c = p->m3c;
    m40 = p->m40;
    m44 = p->m44;
    m48 = p->m48;
    m4c = p->m4c;
    m50 = p->m50;
    return this;
}

// FUNCTION: SpinTires.exe 0x0082eea0 ?Copy_eea0@Part54@exe_ah@@QAEPAU12@PAU12@@Z size=67
Part54* Part54::Copy_eea0(Part54* p) {
    m00 = p->m00;
    m04 = p->m04;
    m08 = p->m08;
    m0c = p->m0c;
    m10 = p->m10;
    m14 = p->m14;
    m18 = p->m18;
    m1c = p->m1c;
    m20 = p->m20;
    m30 = p->m30;
    return this;
}

// FUNCTION: SpinTires.exe 0x0082ef90 ?Get_ef90@Part54@exe_ah@@QBEXPAUPart54Out@2@I@Z size=66
void Part54::Get_ef90(Part54Out* out, u32 unused) const {
    (void)unused;
    out->m00 = m10;
    out->m04 = m14;
    out->m08 = m18;
    out->m0c = m1c;
    out->m10 = m20;
    out->m14 = m24;
    out->m18 = m28;
    out->m1c = m2c;
    out->m30 = m00;
    out->m20 = 0;
}

// ---------------------------------------------------------------------------
// Bit-set helpers.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0082b1e0 ?Clear_1e0@BitRef@exe_ah@@QAEXH@Z size=36
void BitRef::Clear_1e0(int i) {
    m0->m_words[(i * m0->m_size) >> 5] &= ~(1u << (i & 31));
}

// ---------------------------------------------------------------------------
// Range/clear inits with all-ones limits.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0082d320 ?Init_d320@RangeB@exe_ah@@QAEPAU12@XZ size=23
RangeB* RangeB::Init_d320() {
    m_first = 0;
    m_last = 0;
    m_limit = 0xffffffff;
    return this;
}

// FUNCTION: SpinTires.exe 0x0082d340 ?Init_d340@RangeB@exe_ah@@QAEPAU12@XZ size=23
RangeB* RangeB::Init_d340() {
    m_first = 0;
    m_last = 0;
    m_limit = 0xffffffff;
    return this;
}

// FUNCTION: SpinTires.exe 0x0082d360 ?Clear_d360@Clear2Obj@exe_ah@@QAEXXZ size=15
void Clear2Obj::Clear_d360() {
    m4 = 0;
    mc = 0xffffffff;
}

// FUNCTION: SpinTires.exe 0x0082d400 ?Clear_d400@Clear2Obj@exe_ah@@QAEXXZ size=15
void Clear2Obj::Clear_d400() {
    m4 = 0;
    mc = 0xffffffff;
}

// ---------------------------------------------------------------------------
// Quad init family.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00839660 ?Init_9660@QuadInit@exe_ah@@QAEPAU12@XZ size=30
QuadInit* QuadInit::Init_9660() {
    m0 = 0;
    m8 = 0x80000000;
    m4 = 0;
    mc = 0xffffffff;
    return this;
}

// FUNCTION: SpinTires.exe 0x00839680 ?Init_9680@QuadInit@exe_ah@@QAEPAU12@XZ size=30
QuadInit* QuadInit::Init_9680() {
    m0 = 0;
    m8 = 0x80000000;
    m4 = 0;
    mc = 0xffffffff;
    return this;
}

// FUNCTION: SpinTires.exe 0x0083a7a0 ?Init_3a7a0@QuadInit@exe_ah@@QAEPAU12@XZ size=30
QuadInit* QuadInit::Init_3a7a0() {
    m0 = 0;
    m8 = 0x80000000;
    m4 = 0;
    mc = 0xffffffff;
    return this;
}

// FUNCTION: SpinTires.exe 0x0083a7c0 ?Init_3a7c0@QuadInit@exe_ah@@QAEPAU12@XZ size=30
QuadInit* QuadInit::Init_3a7c0() {
    m0 = 0;
    m8 = 0x80000000;
    m4 = 0;
    mc = 0xffffffff;
    return this;
}

// FUNCTION: SpinTires.exe 0x0083ca80 ?Init_3ca80@QuadInit@exe_ah@@QAEPAU12@XZ size=30
QuadInit* QuadInit::Init_3ca80() {
    m0 = 0;
    m8 = 0x80000000;
    m4 = 0;
    mc = 0xffffffff;
    return this;
}

// FUNCTION: SpinTires.exe 0x0083d460 ?Init_3d460@QuadInit@exe_ah@@QAEPAU12@XZ size=30
QuadInit* QuadInit::Init_3d460() {
    m0 = 0;
    m8 = 0x80000000;
    m4 = 0;
    mc = 0xffffffff;
    return this;
}

// FUNCTION: SpinTires.exe 0x0083a7e0 ?Init_3a7e0@WordInit2@exe_ah@@QAEPAU12@XZ size=29
WordInit2* WordInit2::Init_3a7e0() {
    m0 = 0;
    m4 = 0;
    m8 = 0x80000000;
    mc = 0;
    return this;
}

// FUNCTION: SpinTires.exe 0x0083d020 ?Init_3d020@Off10Init@exe_ah@@QAEPAU12@XZ size=18
Off10Init* Off10Init::Init_3d020() {
    m8 = 0;
    mc = 0;
    m10 = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x0083d080 ?Init_3d080@Off34Init@exe_ah@@QAEPAU12@XZ size=18
Off34Init* Off34Init::Init_3d080() {
    m34 = 0;
    m38 = 0;
    m3c = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x0083d790 ?Init_3d790@Off3cInit@exe_ah@@QAEPAU12@XZ size=18
Off3cInit* Off3cInit::Init_3d790() {
    m3c = 0;
    m40 = 0;
    m44 = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x0083d480 ?Init_3d480@BigInit@exe_ah@@QAEPAU12@XZ size=33
BigInit* BigInit::Init_3d480() {
    m0 = 0;
    m4 = 0;
    m8 = 0x80000000;
    mc = 0;
    m10 = 0;
    m14 = 0;
    m18 = 0;
    return this;
}

// FUNCTION: SpinTires.exe 0x0083d7f0 ?Init_3d7f0@TwoRangeInit@exe_ah@@QAEPAU12@XZ size=46
TwoRangeInit* TwoRangeInit::Init_3d7f0() {
    m94 = 0;
    m98 = 0;
    m9c = 0x80000000;
    ma8 = 0;
    mac = 0;
    mb0 = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x0083cd10 ?InitTriples@exe_ah@@YAXPAUTripleInit@1@H@Z size=46
void InitTriples(TripleInit* p, int count) {
    if (count <= 0) {
        return;
    }
    do {
        if (p) {
            p->m0 = 0;
            p->m4 = 0;
            p->m8 = 0x80000000;
        }
        p++;
    } while (--count);
}

// FUNCTION: SpinTires.exe 0x00821fa0 ?Init_1fa0@B38@exe_ah@@QAEPAU12@IPAIII@Z size=50
B38* B38::Init_1fa0(u32 a, u32* src, u32 b, u32 c) {
    m0 = a;
    m10 = *(Vec8*)src;
    m30 = 0;
    m34 = b;
    m38 = c;
    return this;
}

// FUNCTION: SpinTires.exe 0x00822ae0 ?Init_2ae0@Ctor60@exe_ah@@QAEPAU12@PAUBlock30@2@0@Z size=36
Ctor60* Ctor60::Init_2ae0(Block30* a, Block30* b) {
    m0 = *a;
    m30 = *b;
    return this;
}

// FUNCTION: SpinTires.exe 0x00839e40 ?Assign_9e40@B30@exe_ah@@QAEXPAU12@@Z size=85
void B30::Assign_9e40(B30* p) {
    m10 = p->m10;
    m14 = p->m14;
    m18 = p->m18;
    m1c = p->m1c;
    m20 = p->m20;
    m24 = p->m24;
    m28 = p->m28;
    m2c = p->m2c;
    u32 v = p->m8;
    m4 = p->m4;
    m0 = p->m0;
    m8 = (v & 0x3fffffff) | 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00830140 ?Tag_0140@B30@exe_ah@@QAEXPAU12@@Z size=35
void B30::Tag_0140(B30* p) {
    u32 v8 = p->m8;
    u32 v4 = p->m4;
    u32 v0 = p->m0;
    m4 = v4;
    m0 = v0;
    m8 = (v8 & 0x3fffffff) | 0x80000000;
}

// FUNCTION: SpinTires.exe 0x00838e30 ?Tag_8e30@B30@exe_ah@@QAEXPAU12@@Z size=35
void B30::Tag_8e30(B30* p) {
    u32 v8 = p->m8;
    u32 v4 = p->m4;
    u32 v0 = p->m0;
    m4 = v4;
    m0 = v0;
    m8 = (v8 & 0x3fffffff) | 0x80000000;
}

// ---------------------------------------------------------------------------
// Small slots, pops and getters.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x008272e0 ?Init_72e0@Slot40@exe_ah@@QAEPAU12@PAI@Z size=18
Slot40* Slot40::Init_72e0(u32* p) {
    m0 = (u32)p;
    m40 = 0xffffffff;
    return this;
}

// FUNCTION: SpinTires.exe 0x00827300 ?Init_7300@Slot1@exe_ah@@QAEPAU12@PAI@Z size=18
Slot1* Slot1::Init_7300(u32* p) {
    m0 = (u32)p;
    m4 = 1;
    return this;
}

// FUNCTION: SpinTires.exe 0x00828fb0 ?Init_8fb0@Slot1@exe_ah@@QAEPAU12@PAI@Z size=18
Slot1* Slot1::Init_8fb0(u32* p) {
    m0 = (u32)p;
    m4 = 1;
    return this;
}

// FUNCTION: SpinTires.exe 0x0082afa0 ?Init_afa0@Slot1@exe_ah@@QAEPAU12@PAI@Z size=18
Slot1* Slot1::Init_afa0(u32* p) {
    m0 = (u32)p;
    m4 = 1;
    return this;
}

// FUNCTION: SpinTires.exe 0x00828fa0 ?Get_8fa0@exe_ah@@YAIPAE@Z size=8
u32 Get_8fa0(u8* p) {
    return *(u32*)(p + 0x40);
}

// FUNCTION: SpinTires.exe 0x0082d890 ?Get_d890@exe_ah@@YAIPAE@Z size=8
u32 Get_d890(u8* p) {
    return *(u32*)(p + 0x40);
}

// Residue: target `mov eax, [ecx+0x4]` vs base `dec dword ptr [ecx+0x4]` (register/schedule).
// FUNCTION: SpinTires.exe 0x008284c0 ?Pop_84c0@Pop16@exe_ah@@QAEPAGXZ size=16
u16* Pop16::Pop_84c0() {
    const int count = m_count;
    m_count = count - 1;
    return m_data + count - 1;
}

// FUNCTION: SpinTires.exe 0x0082d7e0 ?Pop_d7e0@Pop32@exe_ah@@QAEPAIXZ size=14
u32* Pop32::Pop_d7e0() {
    u32* p = &m_data[m_count - 1];
    m_count--;
    return p;
}

// FUNCTION: SpinTires.exe 0x0082a270 ?Avail_2a270@MaxObj@exe_ah@@QAEHXZ size=18
int MaxObj::Avail_2a270() {
    int n = m4 - 3;
    return n < 0 ? 0 : n;
}

// Residue: target `xor edx, edx` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x0082eef0 ?IsEmpty_2eef0@MaxObj@exe_ah@@QBE_NXZ size=27
bool MaxObj::IsEmpty_2eef0() const {
    int n = m4 - 3;
    n = n < 0 ? 0 : n;
    return n == 0;
}

// FUNCTION: SpinTires.exe 0x0082aca0 ?At_2aca0@At2Arg@exe_ah@@QAEPAEHH@Z size=15
u8* At2Arg::At_2aca0(int index, int unused) {
    (void)unused;
    return m_data + index * 6;
}

// Residue: target `mov eax, [ecx+0x4]` vs base `mov edx, [ecx+0x4]` (register/schedule).
// FUNCTION: SpinTires.exe 0x0082f540 ?Last_f540@Last48@exe_ah@@QAEPAUElem48@2@XZ size=22
Elem48* Last48::Last_f540() {
    const int count = m_count;
    m_count = count - 1;
    return m_data + count - 1;
}

// Residue: target `lea eax, [eax+eax-0x1]` vs base `dec eax` (register/schedule).
// FUNCTION: SpinTires.exe 0x00821f90 ?Get_1f90@Off16@exe_ah@@QAEIXZ size=14
u32 Off16::Get_1f90() {
    return (m10 - 1) * 0x40 + 0x3c;
}

// FUNCTION: SpinTires.exe 0x0082ef10 ?Pop_ef10@Pop96@exe_ah@@QAEPAUElem96@2@XZ size=22
Elem96* Pop96::Pop_ef10() {
    Elem96* p = m_data + m_count - 1;
    m_count--;
    return p;
}

// ---------------------------------------------------------------------------
// Remaining table accessors, sums and sentinels.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00821c60 ?Sum_1c60@Pair32@exe_ah@@QAEHPAU12@@Z size=12
int Pair32::Sum_1c60(Pair32* p) {
    return p->m4 + p->m0;
}

// FUNCTION: SpinTires.exe 0x00821c90 ?Sum_1c90@Pair32@exe_ah@@QAEHPAU12@@Z size=12
int Pair32::Sum_1c90(Pair32* p) {
    return p->m4 + p->m0;
}

// FUNCTION: SpinTires.exe 0x00821db0 ?Assign_1db0@PtrAssign@exe_ah@@QAEPAU12@PAI@Z size=11
PtrAssign* PtrAssign::Assign_1db0(u32* v) {
    m0 = v;
    return this;
}

// FUNCTION: SpinTires.exe 0x00821df0 ?SetFFFF@exe_ah@@YAPAGPAG@Z size=13
u16* SetFFFF(u16* out) {
    *out = 0xffff;
    return out;
}

// FUNCTION: SpinTires.exe 0x00822310 ?Init_2310@RangeA@exe_ah@@QAEPAU12@XZ size=23
RangeA* RangeA::Init_2310() {
    m_first = 0;
    m_last = 0;
    m_limit = 0x80000000;
    return this;
}

// FUNCTION: SpinTires.exe 0x00826d30 ?At_6d30@List64@exe_ah@@QAEPAEG@Z size=13
u8* List64::At_6d30(u16 index) {
    return m_data + index * 0x40;
}

// FUNCTION: SpinTires.exe 0x00826d10 ?Set_6d10@List64@exe_ah@@QAEXG@Z size=29
void List64::Set_6d10(u16 index) {
    *(u32*)(m_data + index * 0x40) = m12;
    m12 = index;
}

// FUNCTION: SpinTires.exe 0x00826e00 ?At_6e00@List12@exe_ah@@QAEPAEH@Z size=15
u8* List12::At_6e00(int index) {
    return m_data + index * 0x0C;
}

// Residue: target `mov ecx, [esp+0x4]` vs base `fst dword ptr [eax+0x80], st` (FP/frame/EH).
// FUNCTION: SpinTires.exe 0x00826e60 ?Init_6e60@FloatBlock@exe_ah@@QAEPAU12@II@Z size=85
FloatBlock* FloatBlock::Init_6e60(u32 a, u32 b) {
    m80 = 0.0f;
    m84 = 0.0f;
    m88 = 0.0f;
    m8c = 0.0f;
    m90 = 0.0f;
    m94 = 0.0f;
    m98 = 0.0f;
    m9c = 0.0f;
    ma8 = a;
    mac = 0;
    mb0 = b;
    return this;
}

// Residue: target `mov edx, [_g_AH_U_bed144]` vs base `fld st, dword ptr [eax+0x10]` (FP/frame/EH).
// FUNCTION: SpinTires.exe 0x0083d6e0 ?Init_3d6e0@FloatInit@exe_ah@@QAEPAU12@XZ size=91
// RELOC: 0x18 DIR32 _g_AH_U_bed140
// RELOC: 0x21 DIR32 _g_AH_U_bed144
// RELOC: 0x2a DIR32 _g_AH_U_bed148
// RELOC: 0x33 DIR32 _g_AH_U_bed14c
FloatInit* FloatInit::Init_3d6e0() {
    m0 = 0;
    m4 = 0;
    m8 = 0x80000000;
    m10.m_u = g_AH_U_bed140;
    m14.m_u = g_AH_U_bed144;
    m18.m_u = g_AH_U_bed148;
    m1c.m_u = g_AH_U_bed14c;
    m20.m_f = -m10.m_f;
    m24.m_f = -m14.m_f;
    m28.m_f = -m18.m_f;
    m2c.m_f = -m1c.m_f;
    return this;
}

// Residue: target `mov ecx, [esp+0x8]` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x00824620 ?Build_4620@PlaneSource@exe_ah@@QBEXPAUPlane@2@@Z size=106
void PlaneSource::Build_4620(Plane* out) const {
    Vec4 v(m8, m8, m8, m8);
    out->m_hi = v;
    out->m_lo.x = -v.x;
    out->m_lo.y = -v.y;
    out->m_lo.z = -v.z;
    out->m_lo.w = -v.w;
}

// Residue: target `fld st, dword ptr [esp+0xc]` vs base `fld st, dword ptr [esp+0x20]` (FP/frame/EH).
// FUNCTION: SpinTires.exe 0x00824000 ?Build_4000@PlaneSource@exe_ah@@QBEXPAUPlane@2@@Z size=242
void PlaneSource::Build_4000(Plane* out) const {
    Vec4 t = m30 - m20;
    Vec4 s = m20 + m30;
    float q = m8;
    s.x = q + s.x;
    s.y = q + s.y;
    s.z = q + s.z;
    s.w = q + s.w;
    t.x = t.x - q;
    t.y = t.y - q;
    t.z = t.z - q;
    t.w = t.w - q;
    out->m_lo = t;
    out->m_hi = s;
}

// Residue: target `fld st, dword ptr [esp+0xc]` vs base `fld st, dword ptr [esp+0x20]` (FP/frame/EH).
// FUNCTION: SpinTires.exe 0x00824100 ?Build_4100@PlaneSource@exe_ah@@QBEXPAUPlane@2@@Z size=242
void PlaneSource::Build_4100(Plane* out) const {
    Vec4 t = m30 - m20;
    Vec4 s = m20 + m30;
    float q = m8;
    s.x = q + s.x;
    s.y = q + s.y;
    s.z = q + s.z;
    s.w = q + s.w;
    t.x = t.x - q;
    t.y = t.y - q;
    t.z = t.z - q;
    t.w = t.w - q;
    out->m_lo = t;
    out->m_hi = s;
}

// Wave 41 MATCH (229B): `float z = 0.0f;` hoisted before the basis load plus a
// pointer alias `float* p = &m40; *p = z; p[1..3] = z;` keeps `fldz` before the
// integer stores and groups the four `fst`/`fstp` stores at the tail.
// FUNCTION: SpinTires.exe 0x00837b60 ?Init_7b60@Camera@exe_ah@@QAEPAU12@XZ size=229
// RELOC: 0xb DIR32 _g_AH_F_becfa0
// RELOC: 0x17 DIR32 _g_AH_F_bed100
// RELOC: 0x25 DIR32 _g_AH_F_bed104
// RELOC: 0x33 DIR32 _g_AH_F_bed108
// RELOC: 0x45 DIR32 _g_AH_F_bed110
// RELOC: 0x4f DIR32 _g_AH_F_bed114
// RELOC: 0x59 DIR32 _g_AH_F_bed118
// RELOC: 0x67 DIR32 _g_AH_F_bed120
// RELOC: 0x71 DIR32 _g_AH_F_bed124
// RELOC: 0x7b DIR32 _g_AH_F_bed128
Camera* Camera::Init_7b60() {
    float a = g_AH_F_becfa0;
    float z = 0.0f;
    Basis12 b;
    b.r0.x = g_AH_F_bed100;
    b.r0.y = g_AH_F_bed104;
    b.r0.z = g_AH_F_bed108;
    b.r0.w = a;
    b.r1.x = g_AH_F_bed110;
    b.r1.y = g_AH_F_bed114;
    b.r1.z = g_AH_F_bed118;
    b.r1.w = a;
    b.r2.x = g_AH_F_bed120;
    b.r2.y = g_AH_F_bed124;
    b.r2.z = g_AH_F_bed128;
    b.r2.w = a;
    m_basis.r0 = b.r0;
    m_basis.r1 = b.r1;
    m_basis.r2 = b.r2;
    float* p = &m40;
    *p = z;
    p[1] = z;
    p[2] = z;
    p[3] = z;
    return this;
}

// ---------------------------------------------------------------------------
// Nine-word copies.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x0082a220 ?Copy_a220@Copy9@exe_ah@@QAEPAU12@PAU12@@Z size=61
Copy9* Copy9::Copy_a220(Copy9* p) {
    m00 = p->m00;
    m04 = p->m04;
    m08 = p->m08;
    m0c = p->m0c;
    m10 = p->m10;
    m14 = p->m14;
    m18 = p->m18;
    m1c = p->m1c;
    m20 = p->m20;
    return this;
}

// FUNCTION: SpinTires.exe 0x0082a310 ?Copy_a310@exe_ah@@YGXPAUCopy9@1@0@Z size=63
void __stdcall Copy_a310(Copy9* src, Copy9* dst) {
    dst->m00 = src->m00;
    dst->m04 = src->m04;
    dst->m08 = src->m08;
    dst->m0c = src->m0c;
    dst->m10 = src->m10;
    dst->m14 = src->m14;
    dst->m18 = src->m18;
    dst->m1c = src->m1c;
    dst->m20 = src->m20;
}

// FUNCTION: SpinTires.exe 0x008274d0 ?InitWords_74d0@exe_ah@@YAXPAUWord4@1@H@Z size=46
void InitWords_74d0(Word4* p, int count) {
    if (count <= 0) {
        return;
    }
    u16* q = (u16*)p + 2;
    do {
        if (q - 2) {
            q[1] = 0xffff;
            q[0] = 0;
        }
        q += 4;
    } while (--count);
}




// ---------------------------------------------------------------------------
// Tiny leaves (1-7 bytes).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00822330 ?Done_2330@Empty@exe_ah@@QAEXXZ size=1
void Empty::Done_2330() {}

// FUNCTION: SpinTires.exe 0x00822480 ?Done_2480@Empty@exe_ah@@QAEXXZ size=1
void Empty::Done_2480() {}

// FUNCTION: SpinTires.exe 0x00822500 ?Done_2500@Empty@exe_ah@@QAEXXZ size=1
void Empty::Done_2500() {}

// FUNCTION: SpinTires.exe 0x00822560 ?Done_2560@Empty@exe_ah@@QAEXXZ size=1
void Empty::Done_2560() {}

// FUNCTION: SpinTires.exe 0x00822690 ?Done_2690@Empty@exe_ah@@QAEXXZ size=1
void Empty::Done_2690() {}

// FUNCTION: SpinTires.exe 0x008226b0 ?Done_26b0@Empty@exe_ah@@QAEXXZ size=1
void Empty::Done_26b0() {}

// FUNCTION: SpinTires.exe 0x008226c0 ?Done_26c0@Empty@exe_ah@@QAEXXZ size=1
void Empty::Done_26c0() {}

// FUNCTION: SpinTires.exe 0x008226d0 ?Done_26d0@Empty@exe_ah@@QAEXXZ size=1
void Empty::Done_26d0() {}

// FUNCTION: SpinTires.exe 0x00822840 ?Done_2840@Empty@exe_ah@@QAEXXZ size=1
void Empty::Done_2840() {}

// FUNCTION: SpinTires.exe 0x00822a60 ?Done_2a60@Empty@exe_ah@@QAEXXZ size=1
void Empty::Done_2a60() {}

// FUNCTION: SpinTires.exe 0x00822ad0 ?Done_2ad0@Empty@exe_ah@@QAEXXZ size=1
void Empty::Done_2ad0() {}

// FUNCTION: SpinTires.exe 0x00822b80 ?Done_2b80@Empty@exe_ah@@QAEXXZ size=1
void Empty::Done_2b80() {}

// FUNCTION: SpinTires.exe 0x00822bb0 ?Done_2bb0@Empty@exe_ah@@QAEXXZ size=1
void Empty::Done_2bb0() {}

// FUNCTION: SpinTires.exe 0x00822bc0 ?Done_2bc0@Empty@exe_ah@@QAEXXZ size=1
void Empty::Done_2bc0() {}

// FUNCTION: SpinTires.exe 0x00822c00 ?Done_2c00@Empty@exe_ah@@QAEXXZ size=1
void Empty::Done_2c00() {}

// FUNCTION: SpinTires.exe 0x00822da0 ?Done_2da0@Empty@exe_ah@@QAEXXZ size=1
void Empty::Done_2da0() {}

// FUNCTION: SpinTires.exe 0x00822fc0 ?Done_2fc0@Empty@exe_ah@@QAEXXZ size=1
void Empty::Done_2fc0() {}

// FUNCTION: SpinTires.exe 0x00822fd0 ?Done_2fd0@Empty@exe_ah@@QAEXXZ size=1
void Empty::Done_2fd0() {}

// FUNCTION: SpinTires.exe 0x008232f0 ?Done_32f0@Empty@exe_ah@@QAEXXZ size=1
void Empty::Done_32f0() {}

// FUNCTION: SpinTires.exe 0x00828d60 ?Done_8d60@Empty@exe_ah@@QAEXXZ size=1
void Empty::Done_8d60() {}

// FUNCTION: SpinTires.exe 0x00828d70 ?Done_8d70@Empty@exe_ah@@QAEXXZ size=1
void Empty::Done_8d70() {}

// FUNCTION: SpinTires.exe 0x00828f90 ?Done_8f90@Empty@exe_ah@@QAEXXZ size=1
void Empty::Done_8f90() {}

// FUNCTION: SpinTires.exe 0x0082af80 ?Done_af80@Empty@exe_ah@@QAEXXZ size=1
void Empty::Done_af80() {}

// FUNCTION: SpinTires.exe 0x0082b1d0 ?Done_b1d0@Empty@exe_ah@@QAEXXZ size=1
void Empty::Done_b1d0() {}

// FUNCTION: SpinTires.exe 0x0082f5e0 ?Done_f5e0@Empty@exe_ah@@QAEXXZ size=1
void Empty::Done_f5e0() {}

// FUNCTION: SpinTires.exe 0x00821400 ?Self_1400@Self@exe_ah@@QAEPAU12@XZ size=3
Self* Self::Self_1400() { return this; }

// FUNCTION: SpinTires.exe 0x00821e30 ?Self_1e30@Self@exe_ah@@QAEPAU12@XZ size=3
Self* Self::Self_1e30() { return this; }

// FUNCTION: SpinTires.exe 0x00822060 ?Self_2060@Self@exe_ah@@QAEPAU12@XZ size=3
Self* Self::Self_2060() { return this; }

// FUNCTION: SpinTires.exe 0x00822070 ?Self_2070@Self@exe_ah@@QAEPAU12@XZ size=3
Self* Self::Self_2070() { return this; }

// FUNCTION: SpinTires.exe 0x00822830 ?Self_2830@Self@exe_ah@@QAEPAU12@XZ size=3
Self* Self::Self_2830() { return this; }

// FUNCTION: SpinTires.exe 0x0082a210 ?Self_a210@Self@exe_ah@@QAEPAU12@XZ size=3
Self* Self::Self_a210() { return this; }

// FUNCTION: SpinTires.exe 0x0082af90 ?Self_af90@Self@exe_ah@@QAEPAU12@XZ size=3
Self* Self::Self_af90() { return this; }

// FUNCTION: SpinTires.exe 0x0082ee10 ?Self_ee10@Self@exe_ah@@QAEPAU12@XZ size=3
Self* Self::Self_ee10() { return this; }

// FUNCTION: SpinTires.exe 0x00821ed0 ?Get_1ed0@Word@exe_ah@@QAEIXZ size=3
u32 Word::Get_1ed0() { return m0; }

// FUNCTION: SpinTires.exe 0x008220f0 ?Get_20f0@Word@exe_ah@@QAEIXZ size=3
u32 Word::Get_20f0() { return m0; }

// FUNCTION: SpinTires.exe 0x00822120 ?Get_2120@Word@exe_ah@@QAEIXZ size=3
u32 Word::Get_2120() { return m0; }

// FUNCTION: SpinTires.exe 0x00822170 ?Get_2170@Word@exe_ah@@QAEIXZ size=3
u32 Word::Get_2170() { return m0; }

// FUNCTION: SpinTires.exe 0x00822460 ?Get_2460@Word@exe_ah@@QAEIXZ size=3
u32 Word::Get_2460() { return m0; }

// FUNCTION: SpinTires.exe 0x00822470 ?Get_2470@Word@exe_ah@@QAEIXZ size=3
u32 Word::Get_2470() { return m0; }

// FUNCTION: SpinTires.exe 0x00822b50 ?Get_2b50@Word@exe_ah@@QAEIXZ size=3
u32 Word::Get_2b50() { return m0; }

// FUNCTION: SpinTires.exe 0x00826fc0 ?Get_6fc0@Word@exe_ah@@QAEIXZ size=3
u32 Word::Get_6fc0() { return m0; }

// FUNCTION: SpinTires.exe 0x00826fe0 ?Get_6fe0@Word@exe_ah@@QAEIXZ size=3
u32 Word::Get_6fe0() { return m0; }

// FUNCTION: SpinTires.exe 0x00822a50 ?Zero_2a50@Zero@exe_ah@@QAEHXZ size=3
int Zero::Zero_2a50() { return 0; }

// FUNCTION: SpinTires.exe 0x00822fb0 ?Zero_2fb0@Zero@exe_ah@@QAEHXZ size=3
int Zero::Zero_2fb0() { return 0; }

// FUNCTION: SpinTires.exe 0x008232e0 ?Zero_32e0@Zero@exe_ah@@QAEHXZ size=3
int Zero::Zero_32e0() { return 0; }

// FUNCTION: SpinTires.exe 0x00828f80 ?Zero_8f80@Zero@exe_ah@@QAEHXZ size=3
int Zero::Zero_8f80() { return 0; }

// FUNCTION: SpinTires.exe 0x0082af70 ?Zero_af70@Zero@exe_ah@@QAEHXZ size=3
int Zero::Zero_af70() { return 0; }

// FUNCTION: SpinTires.exe 0x0082b1c0 ?Zero_b1c0@Zero@exe_ah@@QAEHXZ size=3
int Zero::Zero_b1c0() { return 0; }

// FUNCTION: SpinTires.exe 0x00822140 ?Get_2140@Pair32b@exe_ah@@QAEIXZ size=4
u32 Pair32b::Get_2140() { return m4; }

// FUNCTION: SpinTires.exe 0x00822160 ?Get_2160@Pair32b@exe_ah@@QAEIXZ size=4
u32 Pair32b::Get_2160() { return m4; }

// FUNCTION: SpinTires.exe 0x008221b0 ?Get_21b0@Pair32b@exe_ah@@QAEIXZ size=4
u32 Pair32b::Get_21b0() { return m4; }

// FUNCTION: SpinTires.exe 0x00822220 ?Get_2220@Pair32b@exe_ah@@QAEIXZ size=4
u32 Pair32b::Get_2220() { return m4; }

// FUNCTION: SpinTires.exe 0x00822270 ?Get_2270@Pair32b@exe_ah@@QAEIXZ size=4
u32 Pair32b::Get_2270() { return m4; }

// FUNCTION: SpinTires.exe 0x008222c0 ?Get_22c0@Pair32b@exe_ah@@QAEIXZ size=4
u32 Pair32b::Get_22c0() { return m4; }

// FUNCTION: SpinTires.exe 0x00822300 ?Get_2300@Pair32b@exe_ah@@QAEIXZ size=4
u32 Pair32b::Get_2300() { return m4; }

// FUNCTION: SpinTires.exe 0x00822350 ?Get_2350@Pair32b@exe_ah@@QAEIXZ size=4
u32 Pair32b::Get_2350() { return m4; }

// FUNCTION: SpinTires.exe 0x00822680 ?Get_2680@Pair32b@exe_ah@@QAEIXZ size=4
u32 Pair32b::Get_2680() { return m4; }

// FUNCTION: SpinTires.exe 0x008226a0 ?Get_26a0@Pair32b@exe_ah@@QAEIXZ size=4
u32 Pair32b::Get_26a0() { return m4; }

// FUNCTION: SpinTires.exe 0x00822b40 ?Get_2b40@Pair32b@exe_ah@@QAEIXZ size=4
u32 Pair32b::Get_2b40() { return m4; }

// FUNCTION: SpinTires.exe 0x00822ba0 ?Get_2ba0@Pair32b@exe_ah@@QAEIXZ size=4
u32 Pair32b::Get_2ba0() { return m4; }

// FUNCTION: SpinTires.exe 0x00822bf0 ?Get_2bf0@Pair32b@exe_ah@@QAEIXZ size=4
u32 Pair32b::Get_2bf0() { return m4; }

// FUNCTION: SpinTires.exe 0x00826d40 ?Get_6d40@Pair32b@exe_ah@@QAEIXZ size=4
u32 Pair32b::Get_6d40() { return m4; }

// FUNCTION: SpinTires.exe 0x00826d70 ?Get_6d70@Pair32b@exe_ah@@QAEIXZ size=4
u32 Pair32b::Get_6d70() { return m4; }

// FUNCTION: SpinTires.exe 0x00826db0 ?Get_6db0@Pair32b@exe_ah@@QAEIXZ size=4
u32 Pair32b::Get_6db0() { return m4; }

// FUNCTION: SpinTires.exe 0x00826de0 ?Get_6de0@Pair32b@exe_ah@@QAEIXZ size=4
u32 Pair32b::Get_6de0() { return m4; }

// FUNCTION: SpinTires.exe 0x00826e10 ?Get_6e10@Pair32b@exe_ah@@QAEIXZ size=4
u32 Pair32b::Get_6e10() { return m4; }

// FUNCTION: SpinTires.exe 0x00827680 ?Get_7680@Pair32b@exe_ah@@QAEIXZ size=4
u32 Pair32b::Get_7680() { return m4; }

// FUNCTION: SpinTires.exe 0x0082a260 ?Get_a260@Pair32b@exe_ah@@QAEIXZ size=4
u32 Pair32b::Get_a260() { return m4; }

// FUNCTION: SpinTires.exe 0x0082acb0 ?Get_acb0@Pair32b@exe_ah@@QAEIXZ size=4
u32 Pair32b::Get_acb0() { return m4; }

// FUNCTION: SpinTires.exe 0x00823710 ?Get_3710@Pair32b@exe_ah@@QAEIXZ size=4
u32 Pair32b::Get_3710() { return m4; }

// FUNCTION: SpinTires.exe 0x00821e20 ?Get_1e20@Half@exe_ah@@QAEGXZ size=4
u16 Half::Get_1e20() { return m0; }

// FUNCTION: SpinTires.exe 0x00821e70 ?Get_1e70@Half@exe_ah@@QAEGXZ size=4
u16 Half::Get_1e70() { return m0; }

// FUNCTION: SpinTires.exe 0x00822820 ?Get_2820@Half@exe_ah@@QAEGXZ size=4
u16 Half::Get_2820() { return m0; }

// FUNCTION: SpinTires.exe 0x00821d90 ?Get_1d90@Byte@exe_ah@@QAEIXZ size=4
u32 Byte::Get_1d90() { return m0; }

// FUNCTION: SpinTires.exe 0x00821da0 ?Get_1da0@Byte@exe_ah@@QAEIXZ size=4
u32 Byte::Get_1da0() { return m0; }

// FUNCTION: SpinTires.exe 0x00821de0 ?Inc_1de0@HalfInc@exe_ah@@QAEXXZ size=4
void HalfInc::Inc_1de0() { m0++; }

// FUNCTION: SpinTires.exe 0x008212c0 ?Set_12c0@VtSet@exe_ah@@QAEXXZ size=7
// RELOC: 0x2 DIR32 _g_AH_Vtbl_ce58
void VtSet::Set_12c0() { m_vptr = &g_AH_Vtbl_ce58; }

// FUNCTION: SpinTires.exe 0x008215e0 ?Set_15e0@VtSet@exe_ah@@QAEXXZ size=7
// RELOC: 0x2 DIR32 _g_AH_Vtbl_ce58
void VtSet::Set_15e0() { m_vptr = &g_AH_Vtbl_ce58; }

// FUNCTION: SpinTires.exe 0x00821990 ?Set_1990@VtSet@exe_ah@@QAEXXZ size=7
// RELOC: 0x2 DIR32 _g_AH_Vtbl_ce58
void VtSet::Set_1990() { m_vptr = &g_AH_Vtbl_ce58; }

// FUNCTION: SpinTires.exe 0x00821a20 ?Set_1a20@VtSet@exe_ah@@QAEXXZ size=7
// RELOC: 0x2 DIR32 _g_AH_Vtbl_ce58
void VtSet::Set_1a20() { m_vptr = &g_AH_Vtbl_ce58; }

// FUNCTION: SpinTires.exe 0x00821ad0 ?Set_1ad0@VtSet@exe_ah@@QAEXXZ size=7
// RELOC: 0x2 DIR32 _g_AH_Vtbl_ce58
void VtSet::Set_1ad0() { m_vptr = &g_AH_Vtbl_ce58; }

// FUNCTION: SpinTires.exe 0x00821b80 ?Set_1b80@VtSet@exe_ah@@QAEXXZ size=7
// RELOC: 0x2 DIR32 _g_AH_Vtbl_ce58
void VtSet::Set_1b80() { m_vptr = &g_AH_Vtbl_ce58; }

// FUNCTION: SpinTires.exe 0x00821760 ?Set_1760@VtSet2@exe_ah@@QAEXXZ size=7
// RELOC: 0x2 DIR32 _g_AH_Vtbl_1c3c
void VtSet2::Set_1760() { m_vptr = &g_AH_Vtbl_1c3c; }

// FUNCTION: SpinTires.exe 0x00821bb0 ?Set_1bb0@VtSet2@exe_ah@@QAEXXZ size=7
// RELOC: 0x2 DIR32 _g_AH_Vtbl_1c3c
void VtSet2::Set_1bb0() { m_vptr = &g_AH_Vtbl_1c3c; }

// FUNCTION: SpinTires.exe 0x00821c20 ?Set_1c20@VtSet2@exe_ah@@QAEXXZ size=7
// RELOC: 0x2 DIR32 _g_AH_Vtbl_1c3c
void VtSet2::Set_1c20() { m_vptr = &g_AH_Vtbl_1c3c; }

// FUNCTION: SpinTires.exe 0x00821c50 ?Set_1c50@VtSet2@exe_ah@@QAEXXZ size=7
// RELOC: 0x2 DIR32 _g_AH_Vtbl_1c3c
void VtSet2::Set_1c50() { m_vptr = &g_AH_Vtbl_1c3c; }

// FUNCTION: SpinTires.exe 0x00821c80 ?Set_1c80@VtSet2@exe_ah@@QAEXXZ size=7
// RELOC: 0x2 DIR32 _g_AH_Vtbl_1c3c
void VtSet2::Set_1c80() { m_vptr = &g_AH_Vtbl_1c3c; }

// FUNCTION: SpinTires.exe 0x00823d40 ?Set_3d40@VtSet2@exe_ah@@QAEXXZ size=7
// RELOC: 0x2 DIR32 _g_AH_Vtbl_1c3c
void VtSet2::Set_3d40() { m_vptr = &g_AH_Vtbl_1c3c; }

// FUNCTION: SpinTires.exe 0x00825d10 ?Set_5d10@VtSet2@exe_ah@@QAEXXZ size=7
// RELOC: 0x2 DIR32 _g_AH_Vtbl_1c3c
void VtSet2::Set_5d10() { m_vptr = &g_AH_Vtbl_1c3c; }

// FUNCTION: SpinTires.exe 0x00825fc0 ?Set_5fc0@VtSet2@exe_ah@@QAEXXZ size=7
// RELOC: 0x2 DIR32 _g_AH_Vtbl_1c3c
void VtSet2::Set_5fc0() { m_vptr = &g_AH_Vtbl_1c3c; }

// FUNCTION: SpinTires.exe 0x00826530 ?Set_6530@VtSet2@exe_ah@@QAEXXZ size=7
// RELOC: 0x2 DIR32 _g_AH_Vtbl_1c3c
void VtSet2::Set_6530() { m_vptr = &g_AH_Vtbl_1c3c; }

// FUNCTION: SpinTires.exe 0x00826770 ?Set_6770@VtSet2@exe_ah@@QAEXXZ size=7
// RELOC: 0x2 DIR32 _g_AH_Vtbl_1c3c
void VtSet2::Set_6770() { m_vptr = &g_AH_Vtbl_1c3c; }

// FUNCTION: SpinTires.exe 0x008213e0 ?Set_13e0@Flag36@exe_ah@@QAEXXZ size=6
void Flag36::Set_13e0() { m36 |= 4; }

// FUNCTION: SpinTires.exe 0x00821530 ?Ret1_1530@RetArgs@exe_ah@@QAEIIII@Z size=7
u32 RetArgs::Ret1_1530(u32 a, u32 b, u32 c) { return a; }

// FUNCTION: SpinTires.exe 0x008215f0 ?RetThis_15f0@RetArgs2@exe_ah@@QAEPAU12@III@Z size=5
RetArgs2* RetArgs2::RetThis_15f0(u32 a, u32 b, u32 c) { return this; }

// FUNCTION: SpinTires.exe 0x008217b0 ?RetThis_17b0@RetArgs2@exe_ah@@QAEPAU12@III@Z size=5
RetArgs2* RetArgs2::RetThis_17b0(u32 a, u32 b, u32 c) { return this; }

// FUNCTION: SpinTires.exe 0x008219a0 ?RetThis_19a0@RetArgs2@exe_ah@@QAEPAU12@III@Z size=5
RetArgs2* RetArgs2::RetThis_19a0(u32 a, u32 b, u32 c) { return this; }

// FUNCTION: SpinTires.exe 0x00821a30 ?RetThis_1a30@RetArgs2@exe_ah@@QAEPAU12@III@Z size=5
RetArgs2* RetArgs2::RetThis_1a30(u32 a, u32 b, u32 c) { return this; }

// FUNCTION: SpinTires.exe 0x00821ae0 ?RetThis_1ae0@RetArgs2@exe_ah@@QAEPAU12@III@Z size=5
RetArgs2* RetArgs2::RetThis_1ae0(u32 a, u32 b, u32 c) { return this; }

// FUNCTION: SpinTires.exe 0x00821b90 ?RetThis_1b90@RetArgs2@exe_ah@@QAEPAU12@III@Z size=5
RetArgs2* RetArgs2::RetThis_1b90(u32 a, u32 b, u32 c) { return this; }

// FUNCTION: SpinTires.exe 0x008233f0 ?Get_33f0@Byte0C@exe_ah@@QAEIXZ size=5
u32 Byte0C::Get_33f0() { return m0c; }

// FUNCTION: SpinTires.exe 0x00822aa0 ?Get_2aa0@Get40@exe_ah@@QAEII@Z size=6
u32 Get40::Get_2aa0(u32 x) { (void)x; return m40; }

// FUNCTION: SpinTires.exe 0x0082b210 ?Get_b210@Get10@exe_ah@@QAEII@Z size=6
u32 Get10::Get_b210(u32 x) { (void)x; return m10; }

// FUNCTION: SpinTires.exe 0x008235b0 ?Get_35b0@Chain@exe_ah@@QAEIXZ size=6
u32 Chain::Get_35b0() { return m0->m4; }

// FUNCTION: SpinTires.exe 0x00823700 ?Get_3700@Word18@exe_ah@@QAEIXZ size=4
u32 Word18::Get_3700() { return m18; }

// FUNCTION: SpinTires.exe 0x00822b10 ?Get_2b10@Word30@exe_ah@@QAEIXZ size=4
u32 Word30::Get_2b10() { return m30; }

// FUNCTION: SpinTires.exe 0x00821540 ?Ret2_1540@exe_ah@@YAIII@Z size=5
u32 Ret2_1540(u32 a, u32 b) {
    (void)a;
    return b;
}

// FUNCTION: SpinTires.exe 0x008217a0 ?Ret2_17a0@exe_ah@@YAIII@Z size=5
u32 Ret2_17a0(u32 a, u32 b) {
    (void)a;
    return b;
}

// FUNCTION: SpinTires.exe 0x00821880 ?Ret2_1880@exe_ah@@YAIII@Z size=5
u32 Ret2_1880(u32 a, u32 b) {
    (void)a;
    return b;
}

// FUNCTION: SpinTires.exe 0x008219b0 ?Ret2_19b0@exe_ah@@YAIII@Z size=5
u32 Ret2_19b0(u32 a, u32 b) {
    (void)a;
    return b;
}

// FUNCTION: SpinTires.exe 0x00821a40 ?Ret2_1a40@exe_ah@@YAIII@Z size=5
u32 Ret2_1a40(u32 a, u32 b) {
    (void)a;
    return b;
}

// FUNCTION: SpinTires.exe 0x00821af0 ?Ret2_1af0@exe_ah@@YAIII@Z size=5
u32 Ret2_1af0(u32 a, u32 b) {
    (void)a;
    return b;
}


// FUNCTION: SpinTires.exe 0x008233c0 ?Destroy_33c0@DtorObj@exe_ah@@QAEPAXI@Z size=47
// RELOC: 0xa DIR32 _g_AH_Vtbl_1c3c
// RELOC: 0x11 DIR32 _g_AH_Tls
void* DtorObj::Destroy_33c0(u32 flags) {
    m_vptr = &g_AH_Vtbl_1c3c;
    if (flags & 1) {
        TlsPool* t = (TlsPool*)_imp__TlsGetValue(g_AH_Tls);
        PoolAllocator* a = t->m_alloc;
        a->m_vptr->Free(a, this, 0x4);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00823fd0 ?Destroy_3fd0@DtorObj@exe_ah@@QAEPAXI@Z size=47
// RELOC: 0xa DIR32 _g_AH_Vtbl_1c3c
// RELOC: 0x11 DIR32 _g_AH_Tls
void* DtorObj::Destroy_3fd0(u32 flags) {
    m_vptr = &g_AH_Vtbl_1c3c;
    if (flags & 1) {
        TlsPool* t = (TlsPool*)_imp__TlsGetValue(g_AH_Tls);
        PoolAllocator* a = t->m_alloc;
        a->m_vptr->Free(a, this, 0x4);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00825d20 ?Destroy_5d20@DtorObj@exe_ah@@QAEPAXI@Z size=47
// RELOC: 0xa DIR32 _g_AH_Vtbl_1c3c
// RELOC: 0x11 DIR32 _g_AH_Tls
void* DtorObj::Destroy_5d20(u32 flags) {
    m_vptr = &g_AH_Vtbl_1c3c;
    if (flags & 1) {
        TlsPool* t = (TlsPool*)_imp__TlsGetValue(g_AH_Tls);
        PoolAllocator* a = t->m_alloc;
        a->m_vptr->Free(a, this, 0xc);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00825d50 ?Destroy_5d50@DtorObj@exe_ah@@QAEPAXI@Z size=47
// RELOC: 0xa DIR32 _g_AH_Vtbl_1c3c
// RELOC: 0x11 DIR32 _g_AH_Tls
void* DtorObj::Destroy_5d50(u32 flags) {
    m_vptr = &g_AH_Vtbl_1c3c;
    if (flags & 1) {
        TlsPool* t = (TlsPool*)_imp__TlsGetValue(g_AH_Tls);
        PoolAllocator* a = t->m_alloc;
        a->m_vptr->Free(a, this, 0x4);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00825fd0 ?Destroy_5fd0@DtorObj@exe_ah@@QAEPAXI@Z size=47
// RELOC: 0xa DIR32 _g_AH_Vtbl_1c3c
// RELOC: 0x11 DIR32 _g_AH_Tls
void* DtorObj::Destroy_5fd0(u32 flags) {
    m_vptr = &g_AH_Vtbl_1c3c;
    if (flags & 1) {
        TlsPool* t = (TlsPool*)_imp__TlsGetValue(g_AH_Tls);
        PoolAllocator* a = t->m_alloc;
        a->m_vptr->Free(a, this, 0xc);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00826000 ?Destroy_6000@DtorObj@exe_ah@@QAEPAXI@Z size=47
// RELOC: 0xa DIR32 _g_AH_Vtbl_1c3c
// RELOC: 0x11 DIR32 _g_AH_Tls
void* DtorObj::Destroy_6000(u32 flags) {
    m_vptr = &g_AH_Vtbl_1c3c;
    if (flags & 1) {
        TlsPool* t = (TlsPool*)_imp__TlsGetValue(g_AH_Tls);
        PoolAllocator* a = t->m_alloc;
        a->m_vptr->Free(a, this, 0x4);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00826540 ?Destroy_6540@DtorObj@exe_ah@@QAEPAXI@Z size=47
// RELOC: 0xa DIR32 _g_AH_Vtbl_1c3c
// RELOC: 0x11 DIR32 _g_AH_Tls
void* DtorObj::Destroy_6540(u32 flags) {
    m_vptr = &g_AH_Vtbl_1c3c;
    if (flags & 1) {
        TlsPool* t = (TlsPool*)_imp__TlsGetValue(g_AH_Tls);
        PoolAllocator* a = t->m_alloc;
        a->m_vptr->Free(a, this, 0xc);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00826570 ?Destroy_6570@DtorObj@exe_ah@@QAEPAXI@Z size=47
// RELOC: 0xa DIR32 _g_AH_Vtbl_1c3c
// RELOC: 0x11 DIR32 _g_AH_Tls
void* DtorObj::Destroy_6570(u32 flags) {
    m_vptr = &g_AH_Vtbl_1c3c;
    if (flags & 1) {
        TlsPool* t = (TlsPool*)_imp__TlsGetValue(g_AH_Tls);
        PoolAllocator* a = t->m_alloc;
        a->m_vptr->Free(a, this, 0x4);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00826780 ?Destroy_6780@DtorObj@exe_ah@@QAEPAXI@Z size=47
// RELOC: 0xa DIR32 _g_AH_Vtbl_1c3c
// RELOC: 0x11 DIR32 _g_AH_Tls
void* DtorObj::Destroy_6780(u32 flags) {
    m_vptr = &g_AH_Vtbl_1c3c;
    if (flags & 1) {
        TlsPool* t = (TlsPool*)_imp__TlsGetValue(g_AH_Tls);
        PoolAllocator* a = t->m_alloc;
        a->m_vptr->Free(a, this, 0xc);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x008267b0 ?Destroy_67b0@DtorObj@exe_ah@@QAEPAXI@Z size=47
// RELOC: 0xa DIR32 _g_AH_Vtbl_1c3c
// RELOC: 0x11 DIR32 _g_AH_Tls
void* DtorObj::Destroy_67b0(u32 flags) {
    m_vptr = &g_AH_Vtbl_1c3c;
    if (flags & 1) {
        TlsPool* t = (TlsPool*)_imp__TlsGetValue(g_AH_Tls);
        PoolAllocator* a = t->m_alloc;
        a->m_vptr->Free(a, this, 0x4);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x0082bcc0 ?Destroy_bcc0@DtorObj@exe_ah@@QAEPAXI@Z size=47
// RELOC: 0xa DIR32 _g_AH_Vtbl_1c3c
// RELOC: 0x11 DIR32 _g_AH_Tls
void* DtorObj::Destroy_bcc0(u32 flags) {
    m_vptr = &g_AH_Vtbl_1c3c;
    if (flags & 1) {
        TlsPool* t = (TlsPool*)_imp__TlsGetValue(g_AH_Tls);
        PoolAllocator* a = t->m_alloc;
        a->m_vptr->Free(a, this, 0xc);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00823330 ?Destroy2_3330@DtorObj2@exe_ah@@QAEPAXI@Z size=50
// RELOC: 0xa DIR32 _g_AH_Vtbl_ce58
// RELOC: 0x11 DIR32 _g_AH_Tls
void* DtorObj2::Destroy2_3330(u32 flags) {
    m_vptr = &g_AH_Vtbl_ce58;
    if (flags & 1) {
        TlsPool* t = (TlsPool*)_imp__TlsGetValue(g_AH_Tls);
        PoolAllocator* a = t->m_alloc;
        a->m_vptr->Free(a, this, m4);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00823600 ?Destroy2_3600@DtorObj2@exe_ah@@QAEPAXI@Z size=50
// RELOC: 0xa DIR32 _g_AH_Vtbl_ce58
// RELOC: 0x11 DIR32 _g_AH_Tls
void* DtorObj2::Destroy2_3600(u32 flags) {
    m_vptr = &g_AH_Vtbl_ce58;
    if (flags & 1) {
        TlsPool* t = (TlsPool*)_imp__TlsGetValue(g_AH_Tls);
        PoolAllocator* a = t->m_alloc;
        a->m_vptr->Free(a, this, m4);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00823810 ?Destroy2_3810@DtorObj2@exe_ah@@QAEPAXI@Z size=50
// RELOC: 0xa DIR32 _g_AH_Vtbl_ce58
// RELOC: 0x11 DIR32 _g_AH_Tls
void* DtorObj2::Destroy2_3810(u32 flags) {
    m_vptr = &g_AH_Vtbl_ce58;
    if (flags & 1) {
        TlsPool* t = (TlsPool*)_imp__TlsGetValue(g_AH_Tls);
        PoolAllocator* a = t->m_alloc;
        a->m_vptr->Free(a, this, m4);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00824230 ?Destroy2_4230@DtorObj2@exe_ah@@QAEPAXI@Z size=50
// RELOC: 0xa DIR32 _g_AH_Vtbl_ce58
// RELOC: 0x11 DIR32 _g_AH_Tls
void* DtorObj2::Destroy2_4230(u32 flags) {
    m_vptr = &g_AH_Vtbl_ce58;
    if (flags & 1) {
        TlsPool* t = (TlsPool*)_imp__TlsGetValue(g_AH_Tls);
        PoolAllocator* a = t->m_alloc;
        a->m_vptr->Free(a, this, m4);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00824a70 ?Destroy2_4a70@DtorObj2@exe_ah@@QAEPAXI@Z size=50
// RELOC: 0xa DIR32 _g_AH_Vtbl_ce58
// RELOC: 0x11 DIR32 _g_AH_Tls
void* DtorObj2::Destroy2_4a70(u32 flags) {
    m_vptr = &g_AH_Vtbl_ce58;
    if (flags & 1) {
        TlsPool* t = (TlsPool*)_imp__TlsGetValue(g_AH_Tls);
        PoolAllocator* a = t->m_alloc;
        a->m_vptr->Free(a, this, m4);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x008254d0 ?Destroy2_54d0@DtorObj2@exe_ah@@QAEPAXI@Z size=50
// RELOC: 0xa DIR32 _g_AH_Vtbl_ce58
// RELOC: 0x11 DIR32 _g_AH_Tls
void* DtorObj2::Destroy2_54d0(u32 flags) {
    m_vptr = &g_AH_Vtbl_ce58;
    if (flags & 1) {
        TlsPool* t = (TlsPool*)_imp__TlsGetValue(g_AH_Tls);
        PoolAllocator* a = t->m_alloc;
        a->m_vptr->Free(a, this, m4);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x00825ae0 ?Destroy2_5ae0@DtorObj2@exe_ah@@QAEPAXI@Z size=50
// RELOC: 0xa DIR32 _g_AH_Vtbl_ce58
// RELOC: 0x11 DIR32 _g_AH_Tls
void* DtorObj2::Destroy2_5ae0(u32 flags) {
    m_vptr = &g_AH_Vtbl_ce58;
    if (flags & 1) {
        TlsPool* t = (TlsPool*)_imp__TlsGetValue(g_AH_Tls);
        PoolAllocator* a = t->m_alloc;
        a->m_vptr->Free(a, this, m4);
    }
    return this;
}

// ---------------------------------------------------------------------------
// Global-allocator span release family. A (pointer, count, capacity) triple
// releases its buffer only when bit 31 of capacity is clear, then resets the
// triple to (null, 0, 0x80000000).
// ---------------------------------------------------------------------------

template<u32 Scale>
void Span<Scale>::Release() {
    u32 cap = m_cap;
    m_count = 0;
    if (!(cap & 0x80000000u)) {
        g_AH_Alloc.m_vptr->Free(&g_AH_Alloc, m_ptr, (cap & 0x3fffffffu) * Scale);
    }
    m_ptr = 0;
    m_cap = 0x80000000u;
}

template<int Base, u32 Scale>
void SpanAt<Base, Scale>::Release() {
    m_span.Release();
}

// FUNCTION: SpinTires.exe 0x0083d040 ?Release@?$SpanAt@$07$03@exe_ah@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_AH_Alloc
// RELOC: 0x29 DIR32 _g_AH_Alloc
template void SpanAt<8, 4>::Release();

// FUNCTION: SpinTires.exe 0x0083d0a0 ?Release@?$SpanAt@$0DE@$03@exe_ah@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_AH_Alloc
// RELOC: 0x29 DIR32 _g_AH_Alloc
template void SpanAt<0x34, 4>::Release();

// FUNCTION: SpinTires.exe 0x0083d650 ?Release@?$Span@$0FA@@exe_ah@@QAEXXZ size=63
// RELOC: 0x15 DIR32 _g_AH_Alloc
// RELOC: 0x2a DIR32 _g_AH_Alloc
template void Span<80>::Release();

// FUNCTION: SpinTires.exe 0x0083d7b0 ?Release@?$SpanAt@$0DM@$03@exe_ah@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_AH_Alloc
// RELOC: 0x29 DIR32 _g_AH_Alloc
template void SpanAt<0x3c, 4>::Release();

// FUNCTION: SpinTires.exe 0x0083d820 ?Release@SpanPair820@exe_ah@@QAEXXZ size=139
// RELOC: 0x18 DIR32 _g_AH_Alloc
// RELOC: 0x31 DIR32 _g_AH_Alloc
// RELOC: 0x5f DIR32 _g_AH_Alloc
// RELOC: 0x72 DIR32 _g_AH_Alloc
void SpanPair820::Release() {
    m_hi.Release();
    m_lo.Release();
}

// FUNCTION: SpinTires.exe 0x0083a890 ?Release@SpanPairA890@exe_ah@@QAEXXZ size=115
// RELOC: 0x12 DIR32 _g_AH_Alloc
// RELOC: 0x27 DIR32 _g_AH_Alloc
// RELOC: 0x4d DIR32 _g_AH_Alloc
// RELOC: 0x5a DIR32 _g_AH_Alloc
// RELOC: 0x6d DIR32 _g_AH_Vtbl_ce58
void SpanPairA890::Release() {
    m_hi.Release();
    m_lo.Release();
    m_vptr = &g_AH_Vtbl_ce58;
}

// ---------------------------------------------------------------------------
// Counted-array destruction loops: `n` elements of stride 8 / 0x20 / 0x50,
// skipping null pointers on each iteration.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00822490 ?Destroy_2490@exe_ah@@YAXPAUItem8@1@H@Z size=38
// RELOC: 0x17 REL32 ?InitSub@Sub10@exe_ah@@QAEXXZ
void Destroy_2490(Item8* p, int n) {
    if (n > 0) {
        do {
            if (p) FUN_00894a10(p);
            ++p;
        } while (--n);
    }
}

// FUNCTION: SpinTires.exe 0x008224c0 ?Destroy_24c0@exe_ah@@YAXPAUItem8@1@H@Z size=38
// RELOC: 0x17 REL32 @FUN_00894b10@4
void Destroy_24c0(Item8* p, int n) {
    if (n > 0) {
        do {
            if (p) FUN_00894b10(p);
            p = (Item8*)((u8*)p + 0x20);
        } while (--n);
    }
}

// FUNCTION: SpinTires.exe 0x00839ce0 ?Destroy_9ce0@exe_ah@@YAXPAUItem8@1@H@Z size=38
// RELOC: 0x17 REL32 @FUN_00837b60@4
void Destroy_9ce0(Item8* p, int n) {
    if (n > 0) {
        do {
            if (p) FUN_00837b60(p);
            p = (Item8*)((u8*)p + 0x50);
        } while (--n);
    }
}

// ---------------------------------------------------------------------------
// RefHolder: external refcount acquire (FUN_00595340) / release (FUN_005953e0).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00822080 ?Set_2080@RefHolder@exe_ah@@QAEPAU12@PAX@Z size=28
// RELOC: 0xf REL32 @FUN_00595340@4
RefHolder* RefHolder::Set_2080(void* p) {
    if (p) FUN_00595340(p);
    m0 = p;
    return this;
}

// FUNCTION: SpinTires.exe 0x008220a0 ?Clear_20a0@RefHolder@exe_ah@@QAEXXZ size=22
// RELOC: 0xa REL32 @FUN_005953e0@4
void RefHolder::Clear_20a0() {
    if (m0) FUN_005953e0(m0);
    m0 = 0;
}

// FUNCTION: SpinTires.exe 0x008220c0 ?Set_20c0@RefHolder@exe_ah@@QAEXPAX@Z size=37
// RELOC: 0xf REL32 @FUN_00595340@4
// RELOC: 0x1a REL32 @FUN_005953e0@4
void RefHolder::Set_20c0(void* p) {
    if (p) FUN_00595340(p);
    if (m0) FUN_005953e0(m0);
    m0 = p;
}

// FUNCTION: SpinTires.exe 0x00822100 ?Clear_2100@RefHolder@exe_ah@@QAEXXZ size=22
// RELOC: 0xa REL32 @FUN_005953e0@4
void RefHolder::Clear_2100() {
    if (m0) FUN_005953e0(m0);
    m0 = 0;
}

// ---------------------------------------------------------------------------
// TLS-pool record allocation: 0x823680 stamps the caller's 16-bit size in the
// record header; 0x8236b0 allocates a fixed 0x20-byte record, initializes it
// and stores the pointer through the out parameter (returning out).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00823680 ?Alloc_3680@exe_ah@@YAPAXG@Z size=34
// RELOC: 0x1 DIR32 _g_AH_Tls
void* Alloc_3680(u16 size) {
    TlsPool* t = (TlsPool*)_imp__TlsGetValue(g_AH_Tls);
    PoolAllocator* a = t->m_alloc;
    u32* p = (u32*)a->m_vptr->Alloc(a, size);
    *(u16*)(p + 1) = size;
    return p;
}

// FUNCTION: SpinTires.exe 0x008236b0 ?Init_36b0@exe_ah@@YAPAXPAPAX@Z size=49
// RELOC: 0x1 DIR32 _g_AH_Tls
// RELOC: 0x24 REL32 @FUN_00895410@4
void* Init_36b0(void** out) {
    TlsPool* t = (TlsPool*)_imp__TlsGetValue(g_AH_Tls);
    PoolAllocator* a = t->m_alloc;
    u32* p = (u32*)a->m_vptr->Alloc(a, 0x20);
    *(u16*)(p + 1) = 0x20;
    p = (u32*)FUN_00895410(p);
    *out = p;
    return out;
}

// ---------------------------------------------------------------------------
// TLS arena reserve/commit family. Reserve advances m_cur by a 128-byte-rounded
// block when the arena has room; Commit rewinds m_cur to p after verifying the
// block matches m_cur and p is not the guard pointer.
// ---------------------------------------------------------------------------

template<u32 Stride>
void __cdecl TlsCheck<Stride>::Reserve(u32 n) {
    TlsArena* a = (TlsArena*)_imp__TlsGetValue(g_AH_Tls);
    u32 bytes = (n * Stride + 0x7f) & ~0x7fu;
    u32 end = a->m_cur + bytes;
    if (bytes <= a->m_limit && end <= a->m_end) {
        a->m_cur = end;
    } else {
        FUN_005a25a0_bytes(bytes);
    }
}

template<u32 Stride>
void __cdecl TlsCheck<Stride>::Commit(u32 n, void* p) {
    TlsArena* a = (TlsArena*)_imp__TlsGetValue(g_AH_Tls);
    u32 bytes = (n * Stride + 0x7f) & ~0x7fu;
    u32 aligned = (bytes + 0x0f) & ~0x0fu;
    u32 end = (u32)p + aligned;
    if (bytes <= a->m_limit && end == a->m_cur && a->m_guard != (u32)p) {
        a->m_cur = (u32)p;
    } else {
        FUN_005a27d0(p, aligned);
    }
}

// FUNCTION: SpinTires.exe 0x008275f0 ?Reserve@?$TlsCheck@$03@exe_ah@@SAXI@Z size=58
// RELOC: 0x1 DIR32 _g_AH_Tls
// RELOC: 0x34 REL32 @FUN_005a25a0@8@4
template void TlsCheck<4>::Reserve(u32);

// ---------------------------------------------------------------------------
// ObjCtor family: constructors sharing the type-tag/subobject-init prefix.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00821950 ?Init_1950@ObjCtor@exe_ah@@QAEPAU12@M@Z size=61
// RELOC: 0x21 DIR32 _g_AH_Vtbl_c10c48
// RELOC: 0x26 REL32 ?InitSub@Sub10@exe_ah@@QAEXXZ
// RELOC: 0x33 DIR32 _g_AH_Vtbl_c10c60
ObjCtor* ObjCtor::Init_1950(float f) {
    InitCommon(f, 0x41, &g_AH_Vtbl_c10c48);
    m18 = 0;
    m_vptr = &g_AH_Vtbl_c10c60;
    return this;
}

// FUNCTION: SpinTires.exe 0x00821280 ?Init_1280@ObjCtor@exe_ah@@QAEPAU12@IM@Z size=56
// RELOC: 0x22 DIR32 _g_AH_Vtbl_c10c48
// RELOC: 0x27 REL32 ?InitSub@Sub10@exe_ah@@QAEXXZ
ObjCtor* ObjCtor::Init_1280(u32 tag, float f) {
    InitCommon(f, (u8)tag, &g_AH_Vtbl_c10c48);
    m18 = 0;
    return this;
}

// FUNCTION: SpinTires.exe 0x008219c0 ?Init_19c0@ObjCtor@exe_ah@@QAEPAU12@PBIM@Z size=88
// RELOC: 0x21 DIR32 _g_AH_Vtbl_c10c48
// RELOC: 0x26 REL32 ?InitSub@Sub10@exe_ah@@QAEXXZ
// RELOC: 0x37 DIR32 _g_AH_Vtbl_c10c6c
ObjCtor* ObjCtor::Init_19c0(const u32* a, float f) {
    InitCommon(f, 0x42, &g_AH_Vtbl_c10c48);
    m18 = 0;
    m_vptr = &g_AH_Vtbl_c10c6c;
    m20 = a[0]; m24 = a[1]; m28 = a[2]; m2c = a[3];
    return this;
}

// FUNCTION: SpinTires.exe 0x00821a50 ?Init_1a50@ObjCtor@exe_ah@@QAEPAU12@PBI0M@Z size=115
// RELOC: 0x21 DIR32 _g_AH_Vtbl_c10c48
// RELOC: 0x26 REL32 ?InitSub@Sub10@exe_ah@@QAEXXZ
// RELOC: 0x37 DIR32 _g_AH_Vtbl_c10c78
ObjCtor* ObjCtor::Init_1a50(const u32* a, const u32* b, float f) {
    InitCommon(f, 0x43, &g_AH_Vtbl_c10c48);
    m18 = 0;
    m_vptr = &g_AH_Vtbl_c10c78;
    m20 = a[0]; m24 = a[1]; m28 = a[2]; m2c = a[3];
    m30 = b[0]; m34 = b[1]; m38 = b[2]; m3c = b[3];
    return this;
}

// FUNCTION: SpinTires.exe 0x00821b00 ?Init_1b00@ObjCtor@exe_ah@@QAEPAU12@PBI0MM@Z size=122
// RELOC: 0x21 DIR32 _g_AH_Vtbl_c10c48
// RELOC: 0x26 REL32 ?InitSub@Sub10@exe_ah@@QAEXXZ
// RELOC: 0x3b DIR32 _g_AH_Vtbl_c10c84
ObjCtor* ObjCtor::Init_1b00(const u32* a, const u32* b, float g, float f) {
    InitCommon(f, 0x44, &g_AH_Vtbl_c10c48);
    m18 = 0;
    m_vptr = &g_AH_Vtbl_c10c84;
    m20 = a[0]; m24 = a[1]; m28 = a[2]; m2c = a[3];
    m30 = b[0]; m34 = b[1]; m38 = b[2]; m3c = b[3];
    m40 = g;
    return this;
}

// FUNCTION: SpinTires.exe 0x00821550 ?Init_1550@ObjCtor@exe_ah@@QAEPAU12@PBI00M@Z size=142
// RELOC: 0x21 DIR32 _g_AH_Vtbl_c10c48
// RELOC: 0x26 REL32 ?InitSub@Sub10@exe_ah@@QAEXXZ
// RELOC: 0x37 DIR32 _g_AH_Vtbl_c10c54
ObjCtor* ObjCtor::Init_1550(const u32* a, const u32* b, const u32* c, float f) {
    InitCommon(f, 0x45, &g_AH_Vtbl_c10c48);
    m18 = 0;
    m_vptr = &g_AH_Vtbl_c10c54;
    m20 = a[0]; m24 = a[1]; m28 = a[2]; m2c = a[3];
    m30 = b[0]; m34 = b[1]; m38 = b[2]; m3c = b[3];
    *(u32*)&m40 = c[0]; m44 = c[1]; m48 = c[2]; m4c = c[3];
    return this;
}

// FUNCTION: SpinTires.exe 0x0083a800 ?Init_a800@ObjCtor@exe_ah@@QAEPAU12@XZ size=82
// RELOC: 0x2 DIR32 _g_AH_F_bfa4b4
// RELOC: 0x23 DIR32 _g_AH_Vtbl_c10c48
// RELOC: 0x28 REL32 ?InitSub@Sub10@exe_ah@@QAEXXZ
// RELOC: 0x33 DIR32 _g_AH_Vtbl_c10d40
ObjCtor* ObjCtor::Init_a800() {
    InitCommon(g_AH_F_bfa4b4, 0x47, &g_AH_Vtbl_c10c48);
    m18 = 0;
    m_vptr = &g_AH_Vtbl_c10d40;
    *(u32*)&m40 = 0; m44 = 0; m48 = 0x80000000u;
    m50 = 0; m54 = 0; m58 = 0x80000000u;
    return this;
}

// ---------------------------------------------------------------------------
// TlsInit family: reserve a thread-local arena block for n elements, then
// install the buffer pointer and a tagged capacity into the record.
// ---------------------------------------------------------------------------

template<u32 Stride, u32 MinCap>
void* TlsInit<Stride, MinCap>::Init(u32 n) {
    if (MinCap != 0 && (s32)n <= (s32)MinCap) n = MinCap;
    u32* p = 0;
    m0 = 0;
    m4 = 0;
    m8 = 0x80000000u;
    m10 = n;
    if (n != 0) {
        TlsArena* a = (TlsArena*)_imp__TlsGetValue(g_AH_Tls);
        u32 bytes = (n * Stride + 0x7f) & ~0x7fu;
        u32 old = a->m_cur;
        u32 end = old + bytes;
        if ((int)bytes <= (int)a->m_limit && end <= a->m_end) {
            a->m_cur = end;
            p = (u32*)old;
        } else {
            p = a->Grow(bytes);
        }
    }
    m8 = n | 0x80000000u;
    m0 = p;
    m0c = (u32)p;
    return this;
}

// FUNCTION: SpinTires.exe 0x00839be0 ?Init@?$TlsInit@$03$0A@@exe_ah@@QAEPAXI@Z size=105
// RELOC: 0x1e DIR32 _g_AH_Tls
// RELOC: 0x4f REL32 @FUN_005a25a0@8
template void* TlsInit<4, 0>::Init(u32);


// FUNCTION: SpinTires.exe 0x00839d40 ?Init@?$TlsInit@$01$0EA@@exe_ah@@QAEPAXI@Z size=112
// RELOC: 0x28 DIR32 _g_AH_Tls
// RELOC: 0x56 REL32 @FUN_005a25a0@8
template void* TlsInit<2, 0x40>::Init(u32);

// FUNCTION: SpinTires.exe 0x00839ea0 ?Init@?$TlsInit@$0GA@$0A@@exe_ah@@QAEPAXI@Z size=107
// RELOC: 0x1e DIR32 _g_AH_Tls
// RELOC: 0x51 REL32 @FUN_005a25a0@8
template void* TlsInit<96, 0>::Init(u32);

// FUNCTION: SpinTires.exe 0x00839ff0 ?Init@?$TlsInit@$0DA@$0A@@exe_ah@@QAEPAXI@Z size=107
// RELOC: 0x1e DIR32 _g_AH_Tls
// RELOC: 0x51 REL32 @FUN_005a25a0@8
template void* TlsInit<48, 0>::Init(u32);

// FUNCTION: SpinTires.exe 0x0083cc00 ?Init@?$TlsInit@$03$0EA@@exe_ah@@QAEPAXI@Z size=115
// RELOC: 0x28 DIR32 _g_AH_Tls
// RELOC: 0x59 REL32 @FUN_005a25a0@8
template void* TlsInit<4, 0x40>::Init(u32);

// FUNCTION: SpinTires.exe 0x0083cda0 ?Init@?$TlsInit@$0GA@$0EA@@exe_ah@@QAEPAXI@Z size=117
// RELOC: 0x28 DIR32 _g_AH_Tls
// RELOC: 0x5b REL32 @FUN_005a25a0@8
template void* TlsInit<96, 0x40>::Init(u32);

// FUNCTION: SpinTires.exe 0x0083cf00 ?Init@?$TlsInit@$0DA@$0EA@@exe_ah@@QAEPAXI@Z size=117
// RELOC: 0x28 DIR32 _g_AH_Tls
// RELOC: 0x5b REL32 @FUN_005a25a0@8
template void* TlsInit<48, 0x40>::Init(u32);


template<u32 TlsStride, u32 FreeScale>
void TlsRelease<TlsStride, FreeScale>::Release() {
    u32 count = m10;
    u32 mc_ = mc;
    if (mc_ == (u32)m0) m4 = 0;
    TlsArena* a = (TlsArena*)_imp__TlsGetValue(g_AH_Tls);
    u32 bytes = (count * TlsStride + 0x7f) & ~0x7fu;
    u32 aligned = (bytes + 0x0f) & ~0x0fu;
    if ((int)bytes <= (int)a->m_limit && a->m_cur + aligned == mc_ && a->m_guard != mc_) {
        a->m_cur = mc_;
    } else {
        ((TlsAllocHelper*)a)->Alloc((void*)mc_, aligned);
    }
    m4 = 0;
    u32 cap = m8;
    if (!(cap & 0x80000000u)) {
        g_AH_Alloc.m_vptr->Free(&g_AH_Alloc, m0, (cap & 0x3fffffffu) * FreeScale);
    }
    m8 = 0x80000000u;
    m0 = 0;
}

// FUNCTION: SpinTires.exe 0x00839c50 ?Release@?$TlsRelease@$03$03@exe_ah@@QAEXXZ size=143
// RELOC: 0x13 DIR32 _g_AH_Tls
// RELOC: 0x4f REL32 ?Alloc@TlsAllocHelper@exe_ah@@QAEXPAXI@Z
// RELOC: 0x68 DIR32 _g_AH_Alloc
// RELOC: 0x7d DIR32 _g_AH_Alloc
template void TlsRelease<4, 4>::Release();

// FUNCTION: SpinTires.exe 0x00839db0 ?Release@?$TlsRelease@$01$03@exe_ah@@QAEXXZ size=138
// RELOC: 0x13 DIR32 _g_AH_Tls
// RELOC: 0x4c REL32 ?Alloc@TlsAllocHelper@exe_ah@@QAEXPAXI@Z
// RELOC: 0x65 DIR32 _g_AH_Alloc
// RELOC: 0x78 DIR32 _g_AH_Alloc
template void TlsRelease<2, 4>::Release();

// FUNCTION: SpinTires.exe 0x00839f10 ?Release@?$TlsRelease@$0GA@$0GA@@exe_ah@@QAEXXZ size=147
// RELOC: 0x14 DIR32 _g_AH_Tls
// RELOC: 0x50 REL32 ?Alloc@TlsAllocHelper@exe_ah@@QAEXPAXI@Z
// RELOC: 0x6b DIR32 _g_AH_Alloc
// RELOC: 0x80 DIR32 _g_AH_Alloc
template void TlsRelease<96, 96>::Release();

// FUNCTION: SpinTires.exe 0x0083cf80 ?Release@?$TlsRelease@$0DA@$0DA@@exe_ah@@QAEXXZ size=147
// RELOC: 0x14 DIR32 _g_AH_Tls
// RELOC: 0x50 REL32 ?Alloc@TlsAllocHelper@exe_ah@@QAEXPAXI@Z
// RELOC: 0x6b DIR32 _g_AH_Alloc
// RELOC: 0x80 DIR32 _g_AH_Alloc
template void TlsRelease<48, 48>::Release();

// FUNCTION: SpinTires.exe 0x008235c0 ?Forward_35c0@TailForward@exe_ah@@QAEXXZ size=8
// RELOC: 0x4 REL32 ?Forward@TailTarget@exe_ah@@QAEXXZ
void TailForward::Forward_35c0() {
    m10->Forward();
}

// FUNCTION: SpinTires.exe 0x00823640 ?Get_3640@BitWord4@exe_ah@@QAEIXZ size=64
u32 BitWord4::Get_3640() {
    u32 bits = m_bits;
    u32 high;
    if (bits == 4) high = 0;
    else high = ~0u << (bits * 8);
    u32 word = (u32)m_b7 << 24 | (u32)m_b6 << 16 | (u32)m_b5 << 8 | m_b4;
    return word & ~high;
}

// FUNCTION: SpinTires.exe 0x008234d0 ?Get_34d0@BitSpan@exe_ah@@QAEIH@Z size=80
u32 BitSpan::Get_34d0(int n) {
    u32 bits = m_bits;
    u32 high;
    if (bits == 4) high = 0;
    else high = ~0u << (bits * 8);
    u8* p = m0 + (bits * (u32)m_stride) * (u32)n;
    u32 word = (u32)p[3] << 24 | (u32)p[2] << 16 | (u32)p[1] << 8 | p[0];
    return word & ~high;
}

// 95.0% register-coloring wall (0x822620/2650/2d20/2d80): first differing
// instruction `mov edx, [ecx]` (T) vs `mov ecx, [ecx]` (B), and scaled index
// computed in eax (T) vs edx (B); named vtable/view locals are invariant.
// FUNCTION: SpinTires.exe 0x00822620 ?Forward_2620@JumpObj@exe_ah@@QAEXII@Z size=21
void JumpObj::Forward_2620(u32 a, u32 n) {
    m_vptr->Call(a, n * 80);
}

// FUNCTION: SpinTires.exe 0x00822650 ?Forward_2650@JumpObj@exe_ah@@QAEXII@Z size=21
void JumpObj::Forward_2650(u32 a, u32 n) {
    m_vptr->Call(a, n * 80);
}

// FUNCTION: SpinTires.exe 0x00822700 ?Forward_2700@JumpObj@exe_ah@@QAEXII@Z size=19
void JumpObj::Forward_2700(u32 a, u32 n) {
    m_vptr->Call(a, n * 4);
}

// FUNCTION: SpinTires.exe 0x00822d20 ?Forward_2d20@JumpObj@exe_ah@@QAEXII@Z size=21
void JumpObj::Forward_2d20(u32 a, u32 n) {
    m_vptr->Call(a, n * 96);
}

// FUNCTION: SpinTires.exe 0x00822d80 ?Forward_2d80@JumpObj@exe_ah@@QAEXII@Z size=21
void JumpObj::Forward_2d80(u32 a, u32 n) {
    m_vptr->Call(a, n * 48);
}


// FUNCTION: SpinTires.exe 0x0082a180 ?Reserve@?$TlsCheck@$0GA@@exe_ah@@SAXI@Z size=60
// RELOC: 0x1 DIR32 _g_AH_Tls
// RELOC: 0x36 REL32 _FUN_005a25a0_bytes@4
template void TlsCheck<96>::Reserve(u32);

// FUNCTION: SpinTires.exe 0x0082ac10 ?Reserve@?$TlsCheck@$0DA@@exe_ah@@SAXI@Z size=60
// RELOC: 0x1 DIR32 _g_AH_Tls
// RELOC: 0x36 REL32 _FUN_005a25a0_bytes@4
template void TlsCheck<48>::Reserve(u32);

// FUNCTION: SpinTires.exe 0x0083d5f0 ?Release_a890@ObjCtor2@exe_ah@@QAEPAU12@I@Z size=49
// RELOC: 0x4 REL32 ?Release@SpanPairA890@exe_ah@@QAEXXZ
// RELOC: 0x10 DIR32 _g_AH_Tls
ObjCtor2* ObjCtor2::Release_a890(u32 flags) {
    ((SpanPairA890*)this)->Release();
    if (flags & 1) {
        TlsPool* t = (TlsPool*)_imp__TlsGetValue(g_AH_Tls);
        PoolAllocator* a = t->m_alloc;
        a->m_vptr->Free(a, this, m4);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x0083ca60 ?Clear_ca60@List64Clear2@exe_ah@@QAEPAU12@XZ size=32
// RELOC: 0x18 REL32 @FUN_00837550@4
List64Clear2* List64Clear2::Clear_ca60() {
    m0 = 0;
    m4 = 0;
    m8 = 0x80000000u;
    FUN_00837550(this);
    return this;
}

// FUNCTION: SpinTires.exe 0x0082b450 ?Forward_b450@FwdObj@exe_ah@@QAEPAU12@I@Z size=19
// RELOC: 0x9 REL32 _FUN_0044e790@4
FwdObj* FwdObj::Forward_b450(u32 a) {
    FUN_0044e790(a);
    return this;
}

// FUNCTION: SpinTires.exe 0x0082d640 ?Append_2d640@Elem8Init@exe_ah@@QAEPAEH@Z size=72
u8* Elem8Init::Append_2d640(int n) {
    u32 old = m4;
    u32 total = old + (u32)n;
    m4 = total;
    u32 delta = total - old;
    Elem8* p = m0 + old;
    if ((int)delta > 0) {
        do {
            if (p) {
                p->m0 = 0;
                p->m2 = 0xffffu;
            }
            ++p;
        } while (--delta);
    }
    return (u8*)(m0 + old);
}

// ---------------------------------------------------------------------------
// Blocked residue (not forced). These are all register/schedule-wall cases:
// the instruction multiset is identical but single-TU cl.exe schedules or
// strength-reduces differently from the retail /LTCG build. First differing
// instruction (T = retail, B = this build):
//   0x00822360 41B  71.1%  Quad::Shr4_2360
//       T: movl 0xc(%eax),%eax   B: shrl $0x4,%edx
//   0x00822390 41B  71.1%  Quad::Shl28_2390
//       T: movl 0xc(%eax),%eax   B: shll $0x1c,%edx
//   0x008223c0 41B  71.1%  Quad::Shr28_23c0
//       T: movl 0xc(%eax),%eax   B: shrl $0x1c,%edx
//   0x00823770 53B  71.7%  Init53::Init_3770
//       T: movw %cx,0x22(%eax)   B: xorl %edx,%edx
//   0x00837550 70B  57.3%  List64Clear::Clear_7550
//       T: movl (%ecx),%eax      B: pushl %ebx
//   0x008375a0 45B  44.5%  List8B::Clear_75a0
//       T: movl (%ecx),%edx      B: pushl %esi
//   0x008284c0 16B  59.0%  Pop16::Pop_84c0
//       T: movl 0x4(%ecx),%eax   B: decl 0x4(%ecx)
//   0x0082eef0 27B  69.5%  MaxObj::IsEmpty_2eef0
//       T: xorl %edx,%edx        B: decl %ecx
//   0x00821f90 14B  87.6%  Off16::Get_1f90
//       T: leal -0x1(%eax,%eax),%eax   B: decl %eax
//   0x00826e60 85B  65.6%  FloatBlock::Init_6e60
//       T: movl 0x4(%esp),%ecx   B: fsts 0x80(%eax)
//   0x0083d6e0 91B  69.6%  FloatInit::Init_3d6e0
//       T: movl 0x0,%edx         B: flds 0x10(%eax)
//   0x00824620 106B 81.2%  PlaneSource::Build_4620
//       T: movl 0x8(%esp),%ecx   B: flds (%esp)
//   0x00824000 242B 94.0%  PlaneSource::Build_4000
//       T: flds 0xc(%esp)        B: flds 0x20(%esp)
//   0x00824100 242B 94.0%  PlaneSource::Build_4100
//       T: flds 0xc(%esp)        B: flds 0x20(%esp)
//   0x00837b60 229B 86.9%  Camera::Init_7b60
//       T: movl %edx,0x1c(%eax)  B: fsts 0x40(%eax)
//   0x0082f540 22B  33.1%  Last48::Last_f540
//       T: movl %ecx,%edx       B: pushl %esi
// The 0x824000/0x824100 pair is the same body at two folded VAs; both differ
// only in how the broadcast q is kept on the x87 stack (target keeps q live in
// st0: `fld [esp+0xc]; fld st(0); fadd [esp+0x20]`, base: 4 B larger with
// `fld [esp+0x20]; fld [esp+0xc]; fld st(0); faddp st(2),st; fxch`). Wave 35
// tried ~30 source spellings (pointer aliases, statement/declaration order,
// operand order, named temporaries, Vec4 ctor, direct-out writes, __forceinline
// scalar helpers) - all invariant at 94.04% / 246 B vs 242 B: FP/register
// schedule wall, documented and stopped.
//
// Coverage-pass near-matches (all register/schedule residue from the retail
// /LTCG backend; identical instruction multisets and standard ABIs). First
// differing instruction (T = retail, B = this build):
//   0x0083a800 82B  92.8%  ObjCtor::Init_a800
//       T: movl %eax,0x18(%esi)   B: movl $0x80000000,%ecx
//   0x008275f0 58B  62.6% / 0x82a180,0x82ac10 60B 65.2%  TlsCheck::Reserve
//       T: pushl %esi             B: pushl %eax
//   Wave 34 cracked all 7 TlsInit<*,MinCap>::Init (105/107/112/115/117 B):
//   explicit __thiscall TlsArena::Grow (push edx; mov ecx,eax; call) plus a
//   signed `<=` clamp (`if (MinCap != 0 && (s32)n <= (s32)MinCap)`).
//   0x00839c50 143B 78.7% / 0x839db0 138B 76.1%  TlsRelease<*,4>::Release
//       T: movl 0xc(%esi),%edi    B: movl 0xc(%esi),%eax
//   0x00839f10,0x83cf80 147B 81.0%  TlsRelease<96|48,96|48>::Release
//       T: pushl %ebx             B: pushl %esi
//   0x00822620,0x822650,0x822d20,0x822d80 21B 95.0%  JumpObj tail forwards
//       T: movl (%ecx),%edx       B: movl (%ecx),%ecx
//   0x00822700 19B  31.9%  JumpObj::Forward_2700
//       T: movl 0x8(%esp),%edx    B: movl (%ecx),%eax
//   0x0082d640 72B  56.6%  Elem8Init::Append_2d640
//       T: pushl %esi             B: (esi saved later)
// /OPT:ICF aliases in this stratum share a body and are annotated once:
//   0x839c50≡0x83cc80, 0x839f10≡0x83ce20.
// ---------------------------------------------------------------------------

} // namespace exe_ah

// === WAVE 31 HARVEST (exe_ah) ===
extern "C" void FUN_005bf130();

// FUNCTION: SpinTires.exe 0x00821fe0 _w31_thunk_00821fe0 size=5
// RELOC: 0x1 REL32 _FUN_005bf130
extern "C" void w31_thunk_00821fe0(void) {
    FUN_005bf130();
}

// === WAVE 31 EXACT-TWIN HARVEST (exe_ah) ===
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern "C" unsigned long g_TlsIdx_00CBA834; // SpinTires.exe 0x00cba834
extern "C" char g_exe_00c9d034[];

namespace w30 {
extern "C" unsigned long g_ExeQ_CBA834;     // SpinTires.exe 0x00cba834
struct FUN_005bf2e0 { void Go(void* p); };
struct FUN_005bed80 { void Method(); };
struct GlobRel_00826cc0 { void Go(); };
struct GlobRel_00826ce0 { void Go(); };
struct TlsB2 { u32 m_pad[2]; u32 m_limit; u32 m_cur; u32 m_pad10; u32 m_guard; };
struct Shrink005a27d0 { void Alloc(void* p, u32 bytes); };
}
DECOMP_OFFSET_ASSERT(w30::TlsB2, m_limit, 0x08);
DECOMP_OFFSET_ASSERT(w30::TlsB2, m_cur, 0x0c);
DECOMP_OFFSET_ASSERT(w30::TlsB2, m_guard, 0x14);

namespace exe_q { struct TlsAllocHelper { void Alloc(void* p, u32 bytes); }; }
struct W30_AfTlsArena {
    u8 m_pad00[8];
    u32 m_limit;
    u32 m_cur;
    u32 m_end;
    u32 m_guard;
};
DECOMP_OFFSET_ASSERT(W30_AfTlsArena, m_limit, 8);
DECOMP_OFFSET_ASSERT(W30_AfTlsArena, m_cur, 0x0c);
DECOMP_OFFSET_ASSERT(W30_AfTlsArena, m_guard, 0x14);
struct W30_Alloc2 {
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Deallocate(void* p, u32 bytes);
};
struct AfDestruct143_0083cc80 {
    void* m_data;
    u32 m_count;
    u32 m_capacity;
    void* m_tail;
    u32 m_n;
    void Destroy();
};
DECOMP_OFFSET_ASSERT(AfDestruct143_0083cc80, m_n, 0x10);

struct DeallocVtbl28 {
    u8 m_pad00[0x10];
    void (__thiscall *m_dealloc)(void*, void*, u32);
};
DECOMP_OFFSET_ASSERT(DeallocVtbl28, m_dealloc, 0x10);
struct BufVec28_008276a0 {
    void* m_data;
    u32 m_size;
    u32 m_cap;
    void ReleaseWithAlloc(void* alloc);
};
DECOMP_OFFSET_ASSERT(BufVec28_008276a0, m_size, 0x04);
DECOMP_OFFSET_ASSERT(BufVec28_008276a0, m_cap, 0x08);

struct Vec4F { float m_x, m_y, m_z, m_w; };
struct Extent { Vec4F m_min; Vec4F m_max; };
struct Bounds_00822c10 {
    u32 m_unk00;
    u32 m_flag;
    u8 m_pad08[0x08];
    Vec4F m_lo;
    Vec4F m_hi;
    int Test(const Extent* other) const;
};
DECOMP_OFFSET_ASSERT(Bounds_00822c10, m_flag, 0x04);
DECOMP_OFFSET_ASSERT(Bounds_00822c10, m_lo, 0x10);
DECOMP_OFFSET_ASSERT(Bounds_00822c10, m_hi, 0x20);

// FUNCTION: SpinTires.exe 0x00826cc0 ?Go@GlobRel_00826cc0@w30@@QAEXXZ size=21
// RELOC: 0x9 REL32 ?Go@FUN_005bf2e0@w30@@QAEXPAX@Z
// RELOC: 0x11 REL32 ?Method@FUN_005bed80@w30@@QAEXXZ
void w30::GlobRel_00826cc0::Go() {
    ((FUN_005bf2e0*)this)->Go((void*)0x00c9d034);
    ((FUN_005bed80*)this)->Method();
}

// FUNCTION: SpinTires.exe 0x00826ce0 ?Go@GlobRel_00826ce0@w30@@QAEXXZ size=21
// RELOC: 0x9 REL32 ?Go@FUN_005bf2e0@w30@@QAEXPAX@Z
// RELOC: 0x11 REL32 ?Method@FUN_005bed80@w30@@QAEXXZ
void w30::GlobRel_00826ce0::Go() {
    ((FUN_005bf2e0*)this)->Go((void*)0x00c9d034);
    ((FUN_005bed80*)this)->Method();
}

// FUNCTION: SpinTires.exe 0x00827630 _FUN_005b3310 size=70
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

// FUNCTION: SpinTires.exe 0x008276a0 ?ReleaseWithAlloc@BufVec28_008276a0@@QAEXPAX@Z size=58
void BufVec28_008276a0::ReleaseWithAlloc(void* alloc) {
    u32 cap = m_cap;
    m_size = 0;
    if ((cap & 0x80000000u) == 0) {
        DeallocVtbl28* vt = *(DeallocVtbl28**)alloc;
        vt->m_dealloc(alloc, m_data, (cap & 0x3fffffffu) * 4);
    }
    m_data = 0;
    m_cap = 0x80000000u;
}

// FUNCTION: SpinTires.exe 0x0083cc80 ?Destroy@AfDestruct143_0083cc80@@QAEXXZ size=143
// RELOC: 0x13 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x1e DIR32 __imp__TlsGetValue@4
// RELOC: 0x4f REL32 ?Alloc@TlsAllocHelper@exe_q@@QAEXPAXI@Z
// RELOC: 0x68 DIR32 _g_exe_00c9d034
// RELOC: 0x7d DIR32 _g_exe_00c9d034
void AfDestruct143_0083cc80::Destroy() {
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

// FUNCTION: SpinTires.exe 0x00822c10 ?Test@Bounds_00822c10@@QBEHPBUExtent@@@Z size=249
int Bounds_00822c10::Test(const Extent* other) const {
    if (m_flag != 0) {
        const Vec4F& omax = other->m_max;
        const Vec4F& omin = other->m_min;
        u32 lo = (m_lo.m_x <= omax.m_x ? 1 : 0)
               | (m_lo.m_y <= omax.m_y ? 2 : 0)
               | (m_lo.m_z <= omax.m_z ? 4 : 0)
               | (m_lo.m_w <= omax.m_w ? 8 : 0);
        u32 hi = (omin.m_x <= m_hi.m_x ? 1 : 0)
               | (omin.m_y <= m_hi.m_y ? 2 : 0)
               | (omin.m_z <= m_hi.m_z ? 4 : 0)
               | (omin.m_w <= m_hi.m_w ? 8 : 0);
        if (((lo & hi) & 7) == 7) {
            return 1;
        }
    }
    return 0;
}

struct Bounds_00822fe0 {
    u32 m_unk00;
    u32 m_flag;
    u8 m_pad08[0x08];
    Vec4F m_lo;
    Vec4F m_hi;
    int Test(const Extent* other) const;
};
DECOMP_OFFSET_ASSERT(Bounds_00822fe0, m_flag, 0x04);
DECOMP_OFFSET_ASSERT(Bounds_00822fe0, m_lo, 0x10);
DECOMP_OFFSET_ASSERT(Bounds_00822fe0, m_hi, 0x20);

// FUNCTION: SpinTires.exe 0x00822fe0 ?Test@Bounds_00822fe0@@QBEHPBUExtent@@@Z size=249
int Bounds_00822fe0::Test(const Extent* other) const {
    if (m_flag != 0) {
        const Vec4F& omax = other->m_max;
        const Vec4F& omin = other->m_min;
        u32 lo = (m_lo.m_x <= omax.m_x ? 1 : 0)
               | (m_lo.m_y <= omax.m_y ? 2 : 0)
               | (m_lo.m_z <= omax.m_z ? 4 : 0)
               | (m_lo.m_w <= omax.m_w ? 8 : 0);
        u32 hi = (omin.m_x <= m_hi.m_x ? 1 : 0)
               | (omin.m_y <= m_hi.m_y ? 2 : 0)
               | (omin.m_z <= m_hi.m_z ? 4 : 0)
               | (omin.m_w <= m_hi.m_w ? 8 : 0);
        if (((lo & hi) & 7) == 7) {
            return 1;
        }
    }
    return 0;
}

// ===========================================================================
// Wave 37: Havok hkAabb::overlaps tree query templates (7 functions, 3,312 B)
// ===========================================================================
// FUNCTION: SpinTires.exe 0x00822850 ??$queryAabbPair10@$00@hk_aabb@@YAHPBUHkAabbQuery@0@PBUHkAabbPair10@0@@Z size=511
template int __cdecl hk_aabb::queryAabbPair10<1>(const hk_aabb::HkAabbQuery*, const hk_aabb::HkAabbPair10*);
// FUNCTION: SpinTires.exe 0x00828d80 ??$queryAabbPair10@$01@hk_aabb@@YAHPBUHkAabbQuery@0@PBUHkAabbPair10@0@@Z size=511
template int __cdecl hk_aabb::queryAabbPair10<2>(const hk_aabb::HkAabbQuery*, const hk_aabb::HkAabbPair10*);

// FUNCTION: SpinTires.exe 0x00822db0 ??$queryAabbPair00@$00@hk_aabb@@YAHPBUHkAabbQuery@0@PBUHkAabbPair00@0@@Z size=510
template int __cdecl hk_aabb::queryAabbPair00<1>(const hk_aabb::HkAabbQuery*, const hk_aabb::HkAabbPair00*);
// FUNCTION: SpinTires.exe 0x008230e0 ??$queryAabbPair00@$01@hk_aabb@@YAHPBUHkAabbQuery@0@PBUHkAabbPair00@0@@Z size=510
template int __cdecl hk_aabb::queryAabbPair00<2>(const hk_aabb::HkAabbQuery*, const hk_aabb::HkAabbPair00*);
// FUNCTION: SpinTires.exe 0x0082ad70 ??$queryAabbPair00@$02@hk_aabb@@YAHPBUHkAabbQuery@0@PBUHkAabbPair00@0@@Z size=510
template int __cdecl hk_aabb::queryAabbPair00<3>(const hk_aabb::HkAabbQuery*, const hk_aabb::HkAabbPair00*);
// FUNCTION: SpinTires.exe 0x0082afc0 ??$queryAabbPair00@$03@hk_aabb@@YAHPBUHkAabbQuery@0@PBUHkAabbPair00@0@@Z size=510
template int __cdecl hk_aabb::queryAabbPair00<4>(const hk_aabb::HkAabbQuery*, const hk_aabb::HkAabbPair00*);

// FUNCTION: SpinTires.exe 0x00822720 ?overlapsOne@?$HkAabbTester@$00@hk_aabb@@QBEHPBUHkAabbQuery@2@@Z size=250
template int hk_aabb::HkAabbTester<1>::overlapsOne(const hk_aabb::HkAabbQuery*) const;

// --- Wave 39: TLS bump-arena shrink twins (shape twin 0x00a0e9e0) ---
namespace w39_ah {
struct Block {
    u8 m_pad00[8];
    int m_limit;
    unsigned m_cursor;
    unsigned m_end;
    void ShrinkHook(void* p, int aligned);
};
DECOMP_OFFSET_ASSERT(Block, m_limit, 0x08);
DECOMP_OFFSET_ASSERT(Block, m_cursor, 0x0c);
DECOMP_OFFSET_ASSERT(Block, m_end, 0x10);
template<int Scale> void Shrink(void* p, int n) {
    Block* tb = (Block*)_imp__TlsGetValue(g_AH_Tls);
    int size = (n * Scale + 0x7f) & 0xffffff80;
    int aligned = (size + 0xf) & 0xfffffff0;
    if (size > tb->m_limit || (u8*)p + aligned != (u8*)tb->m_cursor
        || *(unsigned*)((u8*)tb + 0x14) == (unsigned)p) {
        tb->ShrinkHook(p, aligned);
        return;
    }
    tb->m_cursor = (unsigned)p;
}
}
// FUNCTION: SpinTires.exe 0x0082a1c0 ??$Shrink@$0GA@@w39_ah@@YAXPAXH@Z size=72
// RELOC: 0x1 DIR32 _g_AH_Tls
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
// RELOC: 0x43 REL32 ?ShrinkHook@Block@w39_ah@@QAEXPAXH@Z
template void w39_ah::Shrink<96>(void*, int);
// FUNCTION: SpinTires.exe 0x0082ac50 ??$Shrink@$0DA@@w39_ah@@YAXPAXH@Z size=72
// RELOC: 0x1 DIR32 _g_AH_Tls
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
// RELOC: 0x43 REL32 ?ShrinkHook@Block@w39_ah@@QAEXPAXH@Z
template void w39_ah::Shrink<48>(void*, int);

// Wave 39 skip ledger (mid-band twins):
// - 0x0065ed00, 0x007785e0 (49 B, tpl 0x008236b0): control-flow/tail-call wall;
//   first differing instruction at +0x28: target `push edx; call` (2-arg
//   finialiser) vs single-TU base `jmp` tail-merge.
// - 0x0064d1e0, 0x00662a70, 0x00779f60, 0x00779ed0, 0x007fb8f0 (60 B,
//   tpl 0x0082a180/0x0082ac10 65.2%): register/schedule residue; first diff
//   0x14: ECX/EDX coloring in the TLS arena guard comparisons.
// Big-body twins of the TlsRelease wall (register/schedule, class 4):
//   0x0083a060, 0x0083ce20 (147 B; tpl 0x0083cf80 / 0x00839f10, 81.0%);
//   first differing instruction at +0x2 target `mov eax,[esi+0xc]; push edi`
//   vs compiled `push edi; mov eax,[esi+0xc]`.
// Note: earlier wall note on 0x00809210 / 0x00809330 / 0x00809450 (143 B)
//   was refuted; all three now MATCH via AkVecVec<4,true>::Clear (exe_ag.cpp).
