#include "exe/exe_ap.h"
#include <math.h>

extern "C" u32 g_exe_00c1ebb4;
extern "C" u32 g_exe_00c1f0dc;
extern "C" u32 g_exe_00c1f0ec;
extern "C" u32 g_exe_00c1f18c;
extern "C" u32 g_exe_00c1f1f4;
extern "C" u32 g_exe_00c1f234;
extern "C" u32 g_exe_00c1f2a4;
extern "C" float g_exe_00bed030;
extern "C" u8 g_exe_00c1f2d8[];
extern "C" u32 g_exe_00c10ef4;

namespace exe_ap {

// ---------------------------------------------------------------------------
// Extent3 default initializer: { 0, 0, 0x80000000 } (29 identical sites).
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x009218a0 ?Init_9218a0@Extent3@exe_ap@@QAEAAU12@XZ size=23
Extent3& Extent3::Init_9218a0() { return Reset(); }
// FUNCTION: SpinTires.exe 0x00924750 ?Init_924750@Extent3@exe_ap@@QAEAAU12@XZ size=23
Extent3& Extent3::Init_924750() { return Reset(); }
// FUNCTION: SpinTires.exe 0x00925840 ?Init_925840@Extent3@exe_ap@@QAEAAU12@XZ size=23
Extent3& Extent3::Init_925840() { return Reset(); }
// FUNCTION: SpinTires.exe 0x0092c0e0 ?Init_92c0e0@Extent3@exe_ap@@QAEAAU12@XZ size=23
Extent3& Extent3::Init_92c0e0() { return Reset(); }
// FUNCTION: SpinTires.exe 0x0092c130 ?Init_92c130@Extent3@exe_ap@@QAEAAU12@XZ size=23
Extent3& Extent3::Init_92c130() { return Reset(); }
// FUNCTION: SpinTires.exe 0x0092c1c0 ?Init_92c1c0@Extent3@exe_ap@@QAEAAU12@XZ size=23
Extent3& Extent3::Init_92c1c0() { return Reset(); }
// FUNCTION: SpinTires.exe 0x0092c220 ?Init_92c220@Extent3@exe_ap@@QAEAAU12@XZ size=23
Extent3& Extent3::Init_92c220() { return Reset(); }
// FUNCTION: SpinTires.exe 0x0092c7a0 ?Init_92c7a0@Extent3@exe_ap@@QAEAAU12@XZ size=23
Extent3& Extent3::Init_92c7a0() { return Reset(); }
// FUNCTION: SpinTires.exe 0x0092c7c0 ?Init_92c7c0@Extent3@exe_ap@@QAEAAU12@XZ size=23
Extent3& Extent3::Init_92c7c0() { return Reset(); }
// FUNCTION: SpinTires.exe 0x0092c7e0 ?Init_92c7e0@Extent3@exe_ap@@QAEAAU12@XZ size=23
Extent3& Extent3::Init_92c7e0() { return Reset(); }
// FUNCTION: SpinTires.exe 0x00934000 ?Init_934000@Extent3@exe_ap@@QAEAAU12@XZ size=23
Extent3& Extent3::Init_934000() { return Reset(); }
// FUNCTION: SpinTires.exe 0x00934040 ?Init_934040@Extent3@exe_ap@@QAEAAU12@XZ size=23
Extent3& Extent3::Init_934040() { return Reset(); }
// FUNCTION: SpinTires.exe 0x00934160 ?Init_934160@Extent3@exe_ap@@QAEAAU12@XZ size=23
Extent3& Extent3::Init_934160() { return Reset(); }
// FUNCTION: SpinTires.exe 0x00934180 ?Init_934180@Extent3@exe_ap@@QAEAAU12@XZ size=23
Extent3& Extent3::Init_934180() { return Reset(); }
// FUNCTION: SpinTires.exe 0x00934570 ?Init_934570@Extent3@exe_ap@@QAEAAU12@XZ size=23
Extent3& Extent3::Init_934570() { return Reset(); }
// FUNCTION: SpinTires.exe 0x00934c70 ?Init_934c70@Extent3@exe_ap@@QAEAAU12@XZ size=23
Extent3& Extent3::Init_934c70() { return Reset(); }
// FUNCTION: SpinTires.exe 0x00934ea0 ?Init_934ea0@Extent3@exe_ap@@QAEAAU12@XZ size=23
Extent3& Extent3::Init_934ea0() { return Reset(); }
// FUNCTION: SpinTires.exe 0x00935ee0 ?Init_935ee0@Extent3@exe_ap@@QAEAAU12@XZ size=23
Extent3& Extent3::Init_935ee0() { return Reset(); }
// FUNCTION: SpinTires.exe 0x00936020 ?Init_936020@Extent3@exe_ap@@QAEAAU12@XZ size=23
Extent3& Extent3::Init_936020() { return Reset(); }
// FUNCTION: SpinTires.exe 0x009369d0 ?Init_9369d0@Extent3@exe_ap@@QAEAAU12@XZ size=23
Extent3& Extent3::Init_9369d0() { return Reset(); }
// FUNCTION: SpinTires.exe 0x00936af0 ?Init_936af0@Extent3@exe_ap@@QAEAAU12@XZ size=23
Extent3& Extent3::Init_936af0() { return Reset(); }
// FUNCTION: SpinTires.exe 0x00938500 ?Init_938500@Extent3@exe_ap@@QAEAAU12@XZ size=23
Extent3& Extent3::Init_938500() { return Reset(); }
// FUNCTION: SpinTires.exe 0x00938600 ?Init_938600@Extent3@exe_ap@@QAEAAU12@XZ size=23
Extent3& Extent3::Init_938600() { return Reset(); }
// FUNCTION: SpinTires.exe 0x00938640 ?Init_938640@Extent3@exe_ap@@QAEAAU12@XZ size=23
Extent3& Extent3::Init_938640() { return Reset(); }
// FUNCTION: SpinTires.exe 0x00938a30 ?Init_938a30@Extent3@exe_ap@@QAEAAU12@XZ size=23
Extent3& Extent3::Init_938a30() { return Reset(); }
// FUNCTION: SpinTires.exe 0x00938a60 ?Init_938a60@Extent3@exe_ap@@QAEAAU12@XZ size=23
Extent3& Extent3::Init_938a60() { return Reset(); }
// FUNCTION: SpinTires.exe 0x00938a90 ?Init_938a90@Extent3@exe_ap@@QAEAAU12@XZ size=23
Extent3& Extent3::Init_938a90() { return Reset(); }
// FUNCTION: SpinTires.exe 0x0093f010 ?Init_93f010@Extent3@exe_ap@@QAEAAU12@XZ size=23
Extent3& Extent3::Init_93f010() { return Reset(); }
// FUNCTION: SpinTires.exe 0x0093f0c0 ?Init_93f0c0@Extent3@exe_ap@@QAEAAU12@XZ size=23
Extent3& Extent3::Init_93f0c0() { return Reset(); }

// ---------------------------------------------------------------------------
// Extent3 bit mask: bits & 0x3fffffff (16 identical sites).
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00924830 ?Mask_924830@Extent3@exe_ap@@QBEIXZ size=9
u32 Extent3::Mask_924830() const { return m_bits & 0x3fffffffu; }
// FUNCTION: SpinTires.exe 0x00924880 ?Mask_924880@Extent3@exe_ap@@QBEIXZ size=9
u32 Extent3::Mask_924880() const { return m_bits & 0x3fffffffu; }
// FUNCTION: SpinTires.exe 0x00924890 ?Mask_924890@Extent3@exe_ap@@QBEIXZ size=9
u32 Extent3::Mask_924890() const { return m_bits & 0x3fffffffu; }
// FUNCTION: SpinTires.exe 0x0092c200 ?Mask_92c200@Extent3@exe_ap@@QBEIXZ size=9
u32 Extent3::Mask_92c200() const { return m_bits & 0x3fffffffu; }
// FUNCTION: SpinTires.exe 0x0092c210 ?Mask_92c210@Extent3@exe_ap@@QBEIXZ size=9
u32 Extent3::Mask_92c210() const { return m_bits & 0x3fffffffu; }
// FUNCTION: SpinTires.exe 0x0092c530 ?Mask_92c530@Extent3@exe_ap@@QBEIXZ size=9
u32 Extent3::Mask_92c530() const { return m_bits & 0x3fffffffu; }
// FUNCTION: SpinTires.exe 0x0092c6d0 ?Mask_92c6d0@Extent3@exe_ap@@QBEIXZ size=9
u32 Extent3::Mask_92c6d0() const { return m_bits & 0x3fffffffu; }
// FUNCTION: SpinTires.exe 0x009340d0 ?Mask_9340d0@Extent3@exe_ap@@QBEIXZ size=9
u32 Extent3::Mask_9340d0() const { return m_bits & 0x3fffffffu; }
// FUNCTION: SpinTires.exe 0x00934d20 ?Mask_934d20@Extent3@exe_ap@@QBEIXZ size=9
u32 Extent3::Mask_934d20() const { return m_bits & 0x3fffffffu; }
// FUNCTION: SpinTires.exe 0x00935f70 ?Mask_935f70@Extent3@exe_ap@@QBEIXZ size=9
u32 Extent3::Mask_935f70() const { return m_bits & 0x3fffffffu; }
// FUNCTION: SpinTires.exe 0x00936a50 ?Mask_936a50@Extent3@exe_ap@@QBEIXZ size=9
u32 Extent3::Mask_936a50() const { return m_bits & 0x3fffffffu; }
// FUNCTION: SpinTires.exe 0x009386c0 ?Mask_9386c0@Extent3@exe_ap@@QBEIXZ size=9
u32 Extent3::Mask_9386c0() const { return m_bits & 0x3fffffffu; }
// FUNCTION: SpinTires.exe 0x009386e0 ?Mask_9386e0@Extent3@exe_ap@@QBEIXZ size=9
u32 Extent3::Mask_9386e0() const { return m_bits & 0x3fffffffu; }
// FUNCTION: SpinTires.exe 0x00938840 ?Mask_938840@Extent3@exe_ap@@QBEIXZ size=9
u32 Extent3::Mask_938840() const { return m_bits & 0x3fffffffu; }
// FUNCTION: SpinTires.exe 0x0093f070 ?Mask_93f070@Extent3@exe_ap@@QBEIXZ size=9
u32 Extent3::Mask_93f070() const { return m_bits & 0x3fffffffu; }
// FUNCTION: SpinTires.exe 0x0093f5a0 ?Mask_93f5a0@Extent3@exe_ap@@QBEIXZ size=9
u32 Extent3::Mask_93f5a0() const { return m_bits & 0x3fffffffu; }

// ---------------------------------------------------------------------------
// Extent3: clear the second word (9 identical sites).
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00925860 ?ZeroLast_925860@Extent3@exe_ap@@QAEXXZ size=8
void Extent3::ZeroLast_925860() { m_last = 0; }
// FUNCTION: SpinTires.exe 0x00925960 ?ZeroLast_925960@Extent3@exe_ap@@QAEXXZ size=8
void Extent3::ZeroLast_925960() { m_last = 0; }
// FUNCTION: SpinTires.exe 0x0092c6e0 ?ZeroLast_92c6e0@Extent3@exe_ap@@QAEXXZ size=8
void Extent3::ZeroLast_92c6e0() { m_last = 0; }
// FUNCTION: SpinTires.exe 0x0092cbc0 ?ZeroLast_92cbc0@Extent3@exe_ap@@QAEXXZ size=8
void Extent3::ZeroLast_92cbc0() { m_last = 0; }
// FUNCTION: SpinTires.exe 0x00934ed0 ?ZeroLast_934ed0@Extent3@exe_ap@@QAEXXZ size=8
void Extent3::ZeroLast_934ed0() { m_last = 0; }
// FUNCTION: SpinTires.exe 0x00936a60 ?ZeroLast_936a60@Extent3@exe_ap@@QAEXXZ size=8
void Extent3::ZeroLast_936a60() { m_last = 0; }
// FUNCTION: SpinTires.exe 0x00938850 ?ZeroLast_938850@Extent3@exe_ap@@QAEXXZ size=8
void Extent3::ZeroLast_938850() { m_last = 0; }
// FUNCTION: SpinTires.exe 0x00938c90 ?ZeroLast_938c90@Extent3@exe_ap@@QAEXXZ size=8
void Extent3::ZeroLast_938c90() { m_last = 0; }
// FUNCTION: SpinTires.exe 0x0093f110 ?ZeroLast_93f110@Extent3@exe_ap@@QAEXXZ size=8
void Extent3::ZeroLast_93f110() { m_last = 0; }

// ---------------------------------------------------------------------------
// Extent3: store the second word (6 identical sites).
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00921eb0 ?SetLast_921eb0@Extent3@exe_ap@@QAEXH@Z size=10
void Extent3::SetLast_921eb0(int v) { m_last = v; }
// FUNCTION: SpinTires.exe 0x0092c840 ?SetLast_92c840@Extent3@exe_ap@@QAEXH@Z size=10
void Extent3::SetLast_92c840(int v) { m_last = v; }
// FUNCTION: SpinTires.exe 0x009341e0 ?SetLast_9341e0@Extent3@exe_ap@@QAEXH@Z size=10
void Extent3::SetLast_9341e0(int v) { m_last = v; }
// FUNCTION: SpinTires.exe 0x00934260 ?SetLast_934260@Extent3@exe_ap@@QAEXH@Z size=10
void Extent3::SetLast_934260(int v) { m_last = v; }
// FUNCTION: SpinTires.exe 0x00938ac0 ?SetLast_938ac0@Extent3@exe_ap@@QAEXH@Z size=10
void Extent3::SetLast_938ac0(int v) { m_last = v; }
// FUNCTION: SpinTires.exe 0x0093f3c0 ?SetLast_93f3c0@Extent3@exe_ap@@QAEXH@Z size=10
void Extent3::SetLast_93f3c0(int v) { m_last = v; }

// ---------------------------------------------------------------------------
// Pointer table element accessors (16-byte stride).
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x0092c190 ?GetAt_92c190@PtrTable16@exe_ap@@QAEPAXH@Z size=12
void* PtrTable16::GetAt_92c190(int index) { return m_data + (index << 4); }
// FUNCTION: SpinTires.exe 0x0092c1f0 ?GetAt_92c1f0@PtrTable16@exe_ap@@QAEPAXH@Z size=12
void* PtrTable16::GetAt_92c1f0(int index) { return m_data + (index << 4); }
// FUNCTION: SpinTires.exe 0x0093f040 ?GetAt_93f040@PtrTable16@exe_ap@@QAEPAXH@Z size=12
void* PtrTable16::GetAt_93f040(int index) { return m_data + (index << 4); }

// ---------------------------------------------------------------------------
// Pointer table element accessors (32-byte stride).
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00924780 ?GetAt_924780@PtrTable32@exe_ap@@QAEPAXH@Z size=12
void* PtrTable32::GetAt_924780(int index) { return m_data + (index << 5); }
// FUNCTION: SpinTires.exe 0x00936a00 ?GetAt_936a00@PtrTable32@exe_ap@@QAEPAXH@Z size=12
void* PtrTable32::GetAt_936a00(int index) { return m_data + (index << 5); }
// FUNCTION: SpinTires.exe 0x00936a10 ?GetAt_936a10@PtrTable32@exe_ap@@QAEPAXH@Z size=12
void* PtrTable32::GetAt_936a10(int index) { return m_data + (index << 5); }

// ---------------------------------------------------------------------------
// Byte holder setters.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00939930 ?Set_939930@Byte1@exe_ap@@QAEXE@Z size=9
void Byte1::Set_939930(u8 v) { m_value = v; }
// FUNCTION: SpinTires.exe 0x00939960 ?Set_939960@Byte1@exe_ap@@QAEXE@Z size=9
void Byte1::Set_939960(u8 v) { m_value = v; }
// FUNCTION: SpinTires.exe 0x00939990 ?Set_939990@Byte1@exe_ap@@QAEXE@Z size=9
void Byte1::Set_939990(u8 v) { m_value = v; }
// FUNCTION: SpinTires.exe 0x00939d00 ?Set_939d00@Byte1@exe_ap@@QAEXE@Z size=9
void Byte1::Set_939d00(u8 v) { m_value = v; }
// FUNCTION: SpinTires.exe 0x00939d10 ?Set_939d10@Byte1@exe_ap@@QAEXE@Z size=9
void Byte1::Set_939d10(u8 v) { m_value = v; }

// ---------------------------------------------------------------------------
// Byte holder chainable setters (return *this).
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00939910 ?SetRet_939910@Byte1@exe_ap@@QAEAAU12@E@Z size=11
Byte1& Byte1::SetRet_939910(u8 v) { m_value = v; return *this; }
// FUNCTION: SpinTires.exe 0x00939940 ?SetRet_939940@Byte1@exe_ap@@QAEAAU12@E@Z size=11
Byte1& Byte1::SetRet_939940(u8 v) { m_value = v; return *this; }
// FUNCTION: SpinTires.exe 0x00939970 ?SetRet_939970@Byte1@exe_ap@@QAEAAU12@E@Z size=11
Byte1& Byte1::SetRet_939970(u8 v) { m_value = v; return *this; }
// FUNCTION: SpinTires.exe 0x00939d20 ?SetRet_939d20@Byte1@exe_ap@@QAEAAU12@E@Z size=11
Byte1& Byte1::SetRet_939d20(u8 v) { m_value = v; return *this; }


// ---------------------------------------------------------------------------
// One-word holder: chainable clear (5 identical sites).
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00934b90 ?Clear_934b90@Word1@exe_ap@@QAEAAU12@XZ size=9
Word1& Word1::Clear_934b90() { m_value = 0; return *this; }
// FUNCTION: SpinTires.exe 0x00934c10 ?Clear_934c10@Word1@exe_ap@@QAEAAU12@XZ size=9
Word1& Word1::Clear_934c10() { m_value = 0; return *this; }
// FUNCTION: SpinTires.exe 0x00937790 ?Clear_937790@Word1@exe_ap@@QAEAAU12@XZ size=9
Word1& Word1::Clear_937790() { m_value = 0; return *this; }
// FUNCTION: SpinTires.exe 0x009384b0 ?Clear_9384b0@Word1@exe_ap@@QAEAAU12@XZ size=9
Word1& Word1::Clear_9384b0() { m_value = 0; return *this; }
// FUNCTION: SpinTires.exe 0x00938590 ?Clear_938590@Word1@exe_ap@@QAEAAU12@XZ size=9
Word1& Word1::Clear_938590() { m_value = 0; return *this; }

// ---------------------------------------------------------------------------
// One-word holder setters.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x0093f570 ?Set_93f570@Word1@exe_ap@@QAEXH@Z size=9
void Word1::Set_93f570(int v) { m_value = v; }
// FUNCTION: SpinTires.exe 0x0093f580 ?Set_93f580@Word1@exe_ap@@QAEXH@Z size=9
void Word1::Set_93f580(int v) { m_value = v; }
// FUNCTION: SpinTires.exe 0x00921ec0 ?SetAbsBits_921ec0@Word1@exe_ap@@QAEXI@Z size=14
void Word1::SetAbsBits_921ec0(u32 v) { m_value = v & 0x7fffffffu; }

// ---------------------------------------------------------------------------
// Word at +0x100.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00921f40 ?Clear_921f40@Word100@exe_ap@@QAEPAU12@XZ size=13
Word100* Word100::Clear_921f40() { m100 = 0; return this; }
// FUNCTION: SpinTires.exe 0x00939a00 ?Clear_939a00@Word100@exe_ap@@QAEPAU12@XZ size=13
Word100* Word100::Clear_939a00() { m100 = 0; return this; }
// FUNCTION: SpinTires.exe 0x0093a9a0 ?Clear_93a9a0@Word100@exe_ap@@QAEXXZ size=11
void Word100::Clear_93a9a0() { m100 = 0; }

// ---------------------------------------------------------------------------
// Signed word at +0x18.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00934150 ?IsPositive_934150@Word18@exe_ap@@QBE_NXZ size=9
bool Word18::IsPositive_934150() const { return m18 > 0; }

// ---------------------------------------------------------------------------
// { word, byte at +8 }.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00938a10 ?Clear_938a10@Word8Byte@exe_ap@@QAEPAU12@XZ size=13
Word8Byte* Word8Byte::Clear_938a10() { m_value = 0; m8 = 0; return this; }

// ---------------------------------------------------------------------------
// Table-pointer initializers (7 sites). Each stores its own table address
// (pinned by RELOC) into the first word and returns this; the argument is
// not used by the emitted code.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00925cf0 ?Init_925cf0@VtblObj@exe_ap@@QAEPAU12@H@Z size=11
// RELOC: 0x4 DIR32 _g_exe_00c1ebb4
VtblObj* VtblObj::Init_925cf0(int arg) { (void)arg; m_vptr = &g_exe_00c1ebb4; return this; }
// FUNCTION: SpinTires.exe 0x00933bc0 ?Init_933bc0@VtblObj@exe_ap@@QAEPAU12@H@Z size=11
// RELOC: 0x4 DIR32 _g_exe_00c1f0dc
VtblObj* VtblObj::Init_933bc0(int arg) { (void)arg; m_vptr = &g_exe_00c1f0dc; return this; }
// FUNCTION: SpinTires.exe 0x00934e70 ?Init_934e70@VtblObj@exe_ap@@QAEPAU12@H@Z size=11
// RELOC: 0x4 DIR32 _g_exe_00c1f0ec
VtblObj* VtblObj::Init_934e70(int arg) { (void)arg; m_vptr = &g_exe_00c1f0ec; return this; }
// FUNCTION: SpinTires.exe 0x00936000 ?Init_936000@VtblObj@exe_ap@@QAEPAU12@H@Z size=11
// RELOC: 0x4 DIR32 _g_exe_00c1f18c
VtblObj* VtblObj::Init_936000(int arg) { (void)arg; m_vptr = &g_exe_00c1f18c; return this; }
// FUNCTION: SpinTires.exe 0x00936ad0 ?Init_936ad0@VtblObj@exe_ap@@QAEPAU12@H@Z size=11
// RELOC: 0x4 DIR32 _g_exe_00c1f1f4
VtblObj* VtblObj::Init_936ad0(int arg) { (void)arg; m_vptr = &g_exe_00c1f1f4; return this; }
// FUNCTION: SpinTires.exe 0x00937610 ?Init_937610@VtblObj@exe_ap@@QAEPAU12@H@Z size=11
// RELOC: 0x4 DIR32 _g_exe_00c1f234
VtblObj* VtblObj::Init_937610(int arg) { (void)arg; m_vptr = &g_exe_00c1f234; return this; }
// FUNCTION: SpinTires.exe 0x00938110 ?Init_938110@VtblObj@exe_ap@@QAEPAU12@H@Z size=11
// RELOC: 0x4 DIR32 _g_exe_00c1f2a4
VtblObj* VtblObj::Init_938110(int arg) { (void)arg; m_vptr = &g_exe_00c1f2a4; return this; }


// ---------------------------------------------------------------------------
// Table views.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x0092c110 ?At_92c110@Vec24View@exe_ap@@QAEPAXH@Z size=15
void* Vec24View::At_92c110(int index) { return m_data + index * 24; }
// FUNCTION: SpinTires.exe 0x00934070 ?At_934070@Vec12View@exe_ap@@QAEPAXH@Z size=15
void* Vec12View::At_934070(int index) { return m_data + index * 12; }
// FUNCTION: SpinTires.exe 0x0000938670 ?At_938670@Vec12View@exe_ap@@QAEPAXH@Z size=
void* Vec12View::At_938670(int index) { return m_data + index * 12; }
// FUNCTION: SpinTires.exe 0x0092c160 ?At_92c160@Vec40View@exe_ap@@QAEPAXH@Z size=15
void* Vec40View::At_92c160(int index) { return m_data + index * 40; }
// FUNCTION: SpinTires.exe 0x0092c170 ?At_92c170@Vec40View@exe_ap@@QAEPAXH@Z size=15
void* Vec40View::At_92c170(int index) { return m_data + index * 40; }
// FUNCTION: SpinTires.exe 0x00932870 ?At_932870@Vec144View@exe_ap@@QAEPAXH@Z size=15
void* Vec144View::At_932870(int index) { return m_data + index * 144; }
// FUNCTION: SpinTires.exe 0x00934ca0 ?At_934ca0@Vec4View@exe_ap@@QAEPAHH@Z size=12
s32* Vec4View::At_934ca0(int index) { return &m_data[index]; }
// FUNCTION: SpinTires.exe 0x00935f10 ?At_935f10@Vec4View@exe_ap@@QAEPAHH@Z size=12
s32* Vec4View::At_935f10(int index) { return &m_data[index]; }
// FUNCTION: SpinTires.exe 0x00938630 ?At_938630@Vec2View@exe_ap@@QAEPAFH@Z size=12
s16* Vec2View::At_938630(int index) { return &m_data[index]; }

// ---------------------------------------------------------------------------
// Pair0C inequality through an out-parameter.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x0000934b60 ?NotEq_934b60@Pair0C@exe_ap@@QBEPA_NPA_N@Z size=
bool* Pair0C::NotEq_934b60(bool* out) const { *out = m_second != m_first; return out; }
// FUNCTION: SpinTires.exe 0x000093a860 ?NotEq_93a860@Pair0C@exe_ap@@QBEPA_NPA_N@Z size=
bool* Pair0C::NotEq_93a860(bool* out) const { *out = m_second != m_first; return out; }
// FUNCTION: SpinTires.exe 0x000093eff0 ?NotEq_93eff0@Pair0C@exe_ap@@QBEPA_NPA_N@Z size=
bool* Pair0C::NotEq_93eff0(bool* out) const { *out = m_second != m_first; return out; }

// ---------------------------------------------------------------------------
// Pair1014: order the two words.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00009257e0 ?Sort_9257e0@Pair1014@exe_ap@@QAEXXZ size=
void Pair1014::Sort_9257e0() {
    s32 t = m10;
    if (t > m14) {
        m10 = m14;
        m14 = t;
    }
}

// ---------------------------------------------------------------------------
// Vtable-like word + u16 flag initializers.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00934de0 ?Init_934de0@VtblWordObj@exe_ap@@QAEPAU12@XZ size=18
// RELOC: 0xd DIR32 _g_exe_00c1f0ec
VtblWordObj* VtblWordObj::Init_934de0() { m6 = 1; m_vptr = &g_exe_00c1f0ec; return this; }
// FUNCTION: SpinTires.exe 0x00935fe0 ?Init_935fe0@VtblWordObj@exe_ap@@QAEPAU12@XZ size=18
// RELOC: 0xd DIR32 _g_exe_00c1f18c
VtblWordObj* VtblWordObj::Init_935fe0() { m6 = 1; m_vptr = &g_exe_00c1f18c; return this; }
// FUNCTION: SpinTires.exe 0x00936a90 ?Init_936a90@VtblWordObj@exe_ap@@QAEPAU12@XZ size=18
// RELOC: 0xd DIR32 _g_exe_00c1f1f4
VtblWordObj* VtblWordObj::Init_936a90() { m6 = 1; m_vptr = &g_exe_00c1f1f4; return this; }
// FUNCTION: SpinTires.exe 0x009375f0 ?Init_9375f0@VtblWordObj@exe_ap@@QAEPAU12@XZ size=18
// RELOC: 0xd DIR32 _g_exe_00c1f234
VtblWordObj* VtblWordObj::Init_9375f0() { m6 = 1; m_vptr = &g_exe_00c1f234; return this; }
// FUNCTION: SpinTires.exe 0x009399a0 ?Init_9399a0@VtblWordObj@exe_ap@@QAEPAU12@XZ size=18
// RELOC: 0xd DIR32 _g_exe_00c1ebb4
VtblWordObj* VtblWordObj::Init_9399a0() { m6 = 1; m_vptr = &g_exe_00c1ebb4; return this; }

// ---------------------------------------------------------------------------
// Byte1 comparison helpers.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00939d50 ?Equal_939d50@Byte1@exe_ap@@QBE_NPBE@Z size=16
bool Byte1::Equal_939d50(const u8* p) const { return *p == m_value; }
// FUNCTION: SpinTires.exe 0x00939d30 ?HasBit_939d30@Byte1@exe_ap@@QBE_NE@Z size=17
bool Byte1::HasBit_939d30(u8 mask) const { return (m_value & mask) != 0; }
// FUNCTION: SpinTires.exe 0x00009369a0 ?NotEq_9369a0@Byte1@exe_ap@@QBEPA_NPA_NE@Z size=
bool* Byte1::NotEq_9369a0(bool* out, u8 v) const { *out = m_value != v; return out; }
// FUNCTION: SpinTires.exe 0x00009375b0 ?NotEq_9375b0@Byte1@exe_ap@@QBEPA_NPA_NE@Z size=
bool* Byte1::NotEq_9375b0(bool* out, u8 v) const { *out = m_value != v; return out; }
// FUNCTION: SpinTires.exe 0x000093efd0 ?NotEq_93efd0@Byte1@exe_ap@@QBEPA_NPA_NE@Z size=
bool* Byte1::NotEq_93efd0(bool* out, u8 v) const { *out = m_value != v; return out; }

// ---------------------------------------------------------------------------
// Four-word extent initializer.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00921dd0 ?Init_921dd0@Extent4@exe_ap@@QAEAAU12@XZ size=20
Extent4& Extent4::Init_921dd0() {
    m_first = 0;
    m_last = 0;
    m_bits = 0x80000000u;
    m_extra = 0;
    return *this;
}

// ---------------------------------------------------------------------------
// Indexed word test.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x009213f0 ?Test_9213f0@Indexed4@exe_ap@@QBE_NXZ size=19
bool Indexed4::Test_9213f0() const { return (m_data[m_count + 5] & 0xfffffffc) != 0; }

// ---------------------------------------------------------------------------
// 7-word strides.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00938530 ?At_938530@Vec7At@exe_ap@@QBEHH@Z size=18
s32 Vec7At::At_938530(int index) const { return m_base + index * 7; }
// FUNCTION: SpinTires.exe 0x00938570 ?Get_938570@Pair7@exe_ap@@QBEHXZ size=15
s32 Pair7::Get_938570() const { return m_base + m_count * 7; }

// ---------------------------------------------------------------------------
// Three-word store.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x0092c250 ?Set_92c250@Tri3@exe_ap@@QAEXHHH@Z size=23
void Tri3::Set_92c250(int a, int b, int c) { m0 = a; m4 = b; m8 = c; }


// ---------------------------------------------------------------------------
// Byte1 equality through an out-parameter.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00937590 ?Eq_937590@Byte1@exe_ap@@QBEPA_NPA_NE@Z size=18
bool* Byte1::Eq_937590(bool* out, u8 v) const { *out = m_value == v; return out; }
// FUNCTION: SpinTires.exe 0x009375d0 ?Eq_9375d0@Byte1@exe_ap@@QBEPA_NPA_NE@Z size=18
bool* Byte1::Eq_9375d0(bool* out, u8 v) const { *out = m_value == v; return out; }

// ---------------------------------------------------------------------------
// Self-referential header initializer.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00925c50 ?Init_925c50@SelfPtr@exe_ap@@QAEPAU12@H@Z size=24
SelfPtr* SelfPtr::Init_925c50(int v) { m_ptr = &m_data; m_value = v; m_bits = 0x80000020; return this; }

// ---------------------------------------------------------------------------
// Byte-pair size helper.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x0093f0a0 ?Get_93f0a0@BytePair@exe_ap@@QBEHXZ size=24
// RELOC: 0x6 DIR32 _g_exe_00c1f2d8
int BytePair::Get_93f0a0() const { return (g_exe_00c1f2d8[m0] * m1 + 3) & ~3; }

// ---------------------------------------------------------------------------
// Four-word initializer with a first-word argument.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x0092b880 ?InitArg_92b880@Extent4@exe_ap@@QAEAAU12@H@Z size=26
Extent4& Extent4::InitArg_92b880(int v) {
    m_first = v;
    m_last = 0;
    m_bits = 0;
    m_extra = 0x80000000u;
    return *this;
}

// ---------------------------------------------------------------------------
// Two-word + two-byte + word initializer.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x0093a9b0 ?Init_93a9b0@Word2Byte2@exe_ap@@QAEPAU12@XZ size=27
Word2Byte2* Word2Byte2::Init_93a9b0() {
    m0 = 0;
    m4 = -1;
    m8 = 0;
    m9 = 0;
    mC = 3;
    return this;
}

// ---------------------------------------------------------------------------
// Eight-word initializer with a byte flag.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00932db0 ?Init_932db0@Words8@exe_ap@@QAEPAU12@XZ size=29
Words8* Words8::Init_932db0() {
    m0 = 0; m4 = 0; m8 = 0; mC = 0; m10 = 0;
    m14 = 1;
    m18 = 0; m1C = 0;
    return this;
}

// ---------------------------------------------------------------------------
// Tri3 stores with the bits word OR'ed (two chainable, one void).
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00924850 ?SetOr_924850@Tri3@exe_ap@@QAEAAU12@HHH@Z size=31
Tri3& Tri3::SetOr_924850(int a, int b, int c) { m0 = a; m4 = b; m8 = c | 0x80000000; return *this; }
// FUNCTION: SpinTires.exe 0x00925870 ?SetOr_925870@Tri3@exe_ap@@QAEAAU12@HHH@Z size=31
Tri3& Tri3::SetOr_925870(int a, int b, int c) { m0 = a; m4 = b; m8 = c | 0x80000000; return *this; }
// FUNCTION: SpinTires.exe 0x009376d0 ?SetOrVoid_9376d0@Tri3@exe_ap@@QAEXHHH@Z size=28
void Tri3::SetOrVoid_9376d0(int a, int b, int c) { m0 = a; m4 = b; m8 = c | 0x80000000; }

// ---------------------------------------------------------------------------
// Wide three-word setter (second argument unused by the emitted code).
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x009372c0 ?Set_9372c0@Wide3@exe_ap@@QAEXHHH@Z size=34
void Wide3::Set_9372c0(int a, int unused, int c) { m18C = a; m190 = c; m194 = c | 0x80000000; }


// ---------------------------------------------------------------------------
// Flag scan over a counted array.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00926980 ?AllZero_926980@CountedArray28@exe_ap@@QBE_NXZ size=35
bool CountedArray28::AllZero_926980() const {
    for (int i = 0; i < m_count; i++) {
        if (m_data[i].m24 != 0) {
            return false;
        }
    }
    return true;
}

// ---------------------------------------------------------------------------
// Pair equality through an out-parameter.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00924720 ?Equals_924720@Pair2@exe_ap@@QBEPA_NPA_NPBU12@@Z size=40
bool* Pair2::Equals_924720(bool* out, const Pair2* other) const {
    bool r = m0 == other->m0 && m4 == other->m4;
    *out = r;
    return out;
}

// ---------------------------------------------------------------------------
// Bit-word + u16 field setter.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00921e80 ?Set_921e80@Bits8@exe_ap@@QAEXHGG@Z size=37
void Bits8::Set_921e80(int a, u16 b, u16 c) {
    m4 = b;
    m6 = c;
    m_bits = (m_bits & 0xfffffffc) | a | 0x80000000;
}

// ---------------------------------------------------------------------------
// Wide vtable-like initializer.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00920330 ?Init_920330@VtblWideObj@exe_ap@@QAEPAU12@XZ size=38
// RELOC: 0xf DIR32 _g_exe_00c10ef4
VtblWideObj* VtblWideObj::Init_920330() {
    m6 = 1;
    m_vptr = &g_exe_00c10ef4;
    m8 = 0;
    mC = 0;
    m10 = 0;
    m18 = 0;
    m1C = 0;
    m20 = 0;
    return this;
}


// ---------------------------------------------------------------------------
// Reset a counted run of Extent3 (null-tolerant).
// ---------------------------------------------------------------------------
// Residue: target `mov ecx, [esp+0x8]` vs base `mov eax, [esp+0x8]` (register/schedule).
// FUNCTION: SpinTires.exe 0x00921990 _ResetExtents_921990 size=46
extern "C" void __cdecl ResetExtents_921990(exe_ap::Extent3* p, int count) {
    for (int i = 0; i < count; i++) {
        if (p) {
            p->m_first = 0;
            p->m_last = 0;
            p->m_bits = 0x80000000u;
        }
        p++;
    }
}

// Residue: target `mov ecx, [esp+0x8]` vs base `mov eax, [esp+0x8]` (register/schedule).
// FUNCTION: SpinTires.exe 0x009345f0 _ResetExtents_9345f0 size=46
extern "C" void __cdecl ResetExtents_9345f0(exe_ap::Extent3* p, int count) {
    for (int i = 0; i < count; i++) {
        if (p) {
            p->m_first = 0;
            p->m_last = 0;
            p->m_bits = 0x80000000u;
        }
        p++;
    }
}

// ---------------------------------------------------------------------------
// Fill a counted run of 32-byte blocks from one source block.
// ---------------------------------------------------------------------------
// Residue: target `mov ecx, [esp+0x8]` vs base `mov eax, [esp+0x8]` (register/schedule).
// FUNCTION: SpinTires.exe 0x009258d0 _Fill32_9258d0 size=48
extern "C" void __cdecl Fill32_9258d0(exe_ap::Block32* dst, int count, const exe_ap::Block32* src) {
    for (int i = 0; i < count; i++) {
        if (dst) {
            *dst = *src;
        }
        dst++;
    }
}

// Residue: target `mov ecx, [esp+0x8]` vs base `mov eax, [esp+0x8]` (register/schedule).
// FUNCTION: SpinTires.exe 0x00925930 _Fill32_925930 size=48
extern "C" void __cdecl Fill32_925930(exe_ap::Block32* dst, int count, const exe_ap::Block32* src) {
    for (int i = 0; i < count; i++) {
        if (dst) {
            *dst = *src;
        }
        dst++;
    }
}

// ---------------------------------------------------------------------------
// Seven-word copy.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00925800 ?CopyFrom_925800@Words7@exe_ap@@QAEPAU12@PBU12@@Z size=49
Words7* Words7::CopyFrom_925800(const Words7* other) {
    m0 = other->m0;
    m4 = other->m4;
    m8 = other->m8;
    mC = other->mC;
    m10 = other->m10;
    m14 = other->m14;
    m18 = other->m18;
    return this;
}

// ---------------------------------------------------------------------------
// Five-byte comparison.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00939d60 ?Equals_939d60@Byte5@exe_ap@@QBEHPBU12@@Z size=55
int Byte5::Equals_939d60(const Byte5* other) const {
    return m0 == other->m0 && m1 == other->m1 && m2 == other->m2 && m3 == other->m3 && other->m4 == m4;
}

// ---------------------------------------------------------------------------
// Indexed word search.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00934cc0 ?Find_934cc0@Indexed4@exe_ap@@QBEHPBHHH@Z size=51
int Indexed4::Find_934cc0(const int* key, int start, int end) const {
    if (end < 0) {
        end = m_count;
    }
    if (start < end) {
        for (int i = start; i < end; i++) {
            if (m_data[i] == *key) {
                return i;
            }
        }
    }
    return -1;
}

// ---------------------------------------------------------------------------
// Highest value+1 among records carrying `tag` (0 when none).
// ---------------------------------------------------------------------------
// Residue: target `<nop>` vs base `push esi` (register/schedule).
// FUNCTION: SpinTires.exe 0x00939ac0 ?FindMax_939ac0@TaggedList@exe_ap@@QBEHE@Z size=51
int TaggedList::FindMax_939ac0(u8 tag) const {
    int best = 0;
    for (int i = 0; i < m_count; i++) {
        if (m_recs[i].m_tag == tag) {
            int v = m_recs[i].m_value + 1;
            if (v > best) {
                best = v;
            }
        }
    }
    return best;
}

// ---------------------------------------------------------------------------
// Copy the live records.
// ---------------------------------------------------------------------------
// Residue: target `mov edx, [esp+0x4]` vs base `push esi` (register/schedule).
// FUNCTION: SpinTires.exe 0x009399c0 ?Assign_9399c0@TaggedListCopy@exe_ap@@QAEPAU12@PBU12@@Z size=56
TaggedListCopy* TaggedListCopy::Assign_9399c0(const TaggedListCopy* other) {
    m_count = other->m_count;
    for (int i = 0; i < m_count; i++) {
        m_recs[i] = other->m_recs[i];
    }
    return this;
}


// ---------------------------------------------------------------------------
// Unordered remove: move the last 16-byte element into the hole.
// ---------------------------------------------------------------------------
// Residue: target `<nop>` vs base `mov edx, ecx` (register/schedule).
// FUNCTION: SpinTires.exe 0x0092c950 ?RemoveAt_92c950@Vec16@exe_ap@@QAEXH@Z size=60
void Vec16::RemoveAt_92c950(int index) {
    m_count--;
    if (index != m_count) {
        m_data[index] = m_data[m_count];
    }
}

// ---------------------------------------------------------------------------
// Two-word key search in a counted vector.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x009247a0 ?Find_9247a0@Vec8@exe_ap@@QBEHPBUElem8@2@HH@Z size=62
int Vec8::Find_9247a0(const Elem8* key, int start, int end) const {
    if (end < 0) {
        end = m_count;
    }
    if (start < end) {
        for (int i = start; i < end; i++) {
            if (m_data[i].m0 == key->m0 && m_data[i].m4 == key->m4) {
                return i;
            }
        }
    }
    return -1;
}

// ---------------------------------------------------------------------------
// Five-byte inequality.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00939da0 ?NotEquals_939da0@Byte5@exe_ap@@QBE_NPBU12@@Z size=73
bool Byte5::NotEquals_939da0(const Byte5* other) const {
    int equal = m0 == other->m0 && m1 == other->m1 && m2 == other->m2 && m3 == other->m3 && other->m4 == m4;
    u8 e = equal;
    return !e;
}

// ---------------------------------------------------------------------------
// Store three values twice and order the second triple.
// ---------------------------------------------------------------------------
// Residue: target `mov eax, ecx` vs base `mov edx, [esp+0x8]` (register/schedule).
// FUNCTION: SpinTires.exe 0x00926b80 ?Init_926b80@Triple3x2@exe_ap@@QAEPAU12@HHH@Z size=82
Triple3x2* Triple3x2::Init_926b80(int a, int b, int c) {
    m0 = a;
    mC = a;
    m4 = b;
    m10 = b;
    m8 = c;
    m14 = c;
    if (m10 < mC) {
        s32 t = m10;
        m10 = mC;
        mC = t;
    }
    if (m14 < m10) {
        s32 t = m14;
        m14 = m10;
        m10 = t;
    }
    if (m10 < mC) {
        s32 t = m10;
        m10 = mC;
        mC = t;
    }
    return this;
}

} // namespace exe_ap

// ---------------------------------------------------------------------------
// Float constant load helper: *out = g_exe_00bed030.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x0093f150 _Get_93f150 size=13
// RELOC: 0x2 DIR32 _g_exe_00bed030
extern "C" void __cdecl Get_93f150(float* out) { *out = g_exe_00bed030; }


// ---------------------------------------------------------------------------
// Two-argument integer add leaves (8 identical sites).
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x009248c0 _Add_9248c0 size=11
extern "C" int __cdecl Add_9248c0(int a, int b) { return a + b; }
// FUNCTION: SpinTires.exe 0x009248f0 _Add_9248f0 size=11
extern "C" int __cdecl Add_9248f0(int a, int b) { return a + b; }
// FUNCTION: SpinTires.exe 0x00924900 _Add_924900 size=11
extern "C" int __cdecl Add_924900(int a, int b) { return a + b; }
// FUNCTION: SpinTires.exe 0x0092c650 _Add_92c650 size=11
extern "C" int __cdecl Add_92c650(int a, int b) { return a + b; }
// FUNCTION: SpinTires.exe 0x0092c6c0 _Add_92c6c0 size=11
extern "C" int __cdecl Add_92c6c0(int a, int b) { return a + b; }
// FUNCTION: SpinTires.exe 0x0092c730 _Add_92c730 size=11
extern "C" int __cdecl Add_92c730(int a, int b) { return a + b; }
// FUNCTION: SpinTires.exe 0x00932890 _Add_932890 size=11
extern "C" int __cdecl Add_932890(int a, int b) { return a + b; }
// FUNCTION: SpinTires.exe 0x00935fb0 _Add_935fb0 size=11
extern "C" int __cdecl Add_935fb0(int a, int b) { return a + b; }

// ---------------------------------------------------------------------------
// Float absolute value leaves (7 identical sites).
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00921fb0 _Abs_921fb0 size=15
extern "C" float __cdecl Abs_921fb0(float x) { x = fabsf(x); return x; }
// FUNCTION: SpinTires.exe 0x00924920 _Abs_924920 size=15
extern "C" float __cdecl Abs_924920(float x) { x = fabsf(x); return x; }
// FUNCTION: SpinTires.exe 0x00926810 _Abs_926810 size=15
extern "C" float __cdecl Abs_926810(float x) { x = fabsf(x); return x; }
// FUNCTION: SpinTires.exe 0x0092d910 _Abs_92d910 size=15
extern "C" float __cdecl Abs_92d910(float x) { x = fabsf(x); return x; }
// FUNCTION: SpinTires.exe 0x00932df0 _Abs_932df0 size=15
extern "C" float __cdecl Abs_932df0(float x) { x = fabsf(x); return x; }
// FUNCTION: SpinTires.exe 0x0093acb0 _Abs_93acb0 size=15
extern "C" float __cdecl Abs_93acb0(float x) { x = fabsf(x); return x; }
// FUNCTION: SpinTires.exe 0x0093f640 _Abs_93f640 size=15
extern "C" float __cdecl Abs_93f640(float x) { x = fabsf(x); return x; }

// ---------------------------------------------------------------------------
// Four-word record copy into a 16-byte-stride table.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00921f50 _Copy_921f50@12 size=40
extern "C" void __stdcall Copy_921f50(exe_ap::Quad* table, int index, const exe_ap::Quad* src) { table[index] = *src; }

// ---------------------------------------------------------------------------
// Signed word comparison through pointers.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x0092c090 _Less_92c090@8 size=22
extern "C" int __stdcall Less_92c090(const exe_ap::Pair8* a, const exe_ap::Pair8* b) { return a->m8 < b->m8; }

// FUNCTION: SpinTires.exe 0x0093efb0 _Less_93efb0 size=17
extern "C" int __cdecl Less_93efb0(const u32* a, const u32* b) { return *a < *b; }

// ---------------------------------------------------------------------------
// Float square / cube leaves.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00932830 _Square_932830@4 size=17
extern "C" float __stdcall Square_932830(float x) { x = x * x; return x; }

// FUNCTION: SpinTires.exe 0x00932850 _Cube_932850@4 size=21
extern "C" float __stdcall Cube_932850(float x) { x = x * x * x; return x; }

// ---------------------------------------------------------------------------
// Fill `count` words with the first source word.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00934d80 _Fill_934d80 size=33
extern "C" void __cdecl Fill_934d80(int* dst, int count, const int* src) {
    for (int i = 0; i < count; i++) {
        dst[i] = *src;
    }
}

// ---------------------------------------------------------------------------
// Clear a run of 12-byte elements (null-tolerant).
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00938c60 _Clear_938c60 size=34
extern "C" void __cdecl Clear_938c60(exe_ap::Elem12* p, int count) {
    for (int i = 0; i < count; i++) {
        if (p != 0) {
            p->m0 = 0;
            p->m8 = 0;
        }
        p++;
    }
}

// ---------------------------------------------------------------------------
// Word copy loops (s16 elements).
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x009340f0 _CopyWords_9340f0 size=36
extern "C" void __cdecl CopyWords_9340f0(s16* dst, const s16* src, int count) {
    for (int i = 0; i < count; i++) {
        dst[i] = src[i];
    }
}

// FUNCTION: SpinTires.exe 0x009388d0 _CopyWords_9388d0 size=36
extern "C" void __cdecl CopyWords_9388d0(s16* dst, const s16* src, int count) {
    for (int i = 0; i < count; i++) {
        dst[i] = src[i];
    }
}

// Residue: target `mov eax, [esp+0x4]` vs base `mov edx, [esp+0x4]` (register/schedule).
// FUNCTION: SpinTires.exe 0x00938930 _CopyWordsIf_938930 size=40
extern "C" void __cdecl CopyWordsIf_938930(s16* dst, int count, const s16* src) {
    for (int i = 0; i < count; i++) {
        if (dst) {
            dst[i] = src[i];
        }
    }
}

// ---------------------------------------------------------------------------
// 8-byte element copy loop with a null destination check.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00925900 _Copy8If_925900 size=41
extern "C" void __cdecl Copy8If_925900(s32* dst, int count, const s32* src) {
    if (count <= 0) return;
    s32* d = dst;
    const s32* s = src;
    do {
        if (d) { d[0] = s[0]; d[1] = s[1]; }
        d += 2;
    } while (--count);
}

// ---------------------------------------------------------------------------
// Duplicate check over three words.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00926690 _HasDup_926690 size=42
extern "C" bool* __cdecl HasDup_926690(bool* out, const exe_ap::TripleInt* p) {
    bool r = p->m0 == p->m4 || p->m0 == p->m8 || p->m4 == p->m8;
    *out = r;
    return out;
}

// ---------------------------------------------------------------------------
// Lexicographic compare of two byte fields.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00939b80 _Less_939b80 size=42
extern "C" bool* __cdecl Less_939b80(bool* out, const exe_ap::PairByte2* a, const exe_ap::PairByte2* b) {
    bool r = a->m2 < b->m2 || a->m3 < b->m3;
    *out = r;
    return out;
}

// ---------------------------------------------------------------------------
// 24-byte block copy loops.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x0092c580 _Copy24_92c580 size=69
extern "C" void __cdecl Copy24_92c580(exe_ap::Block24* dst, const exe_ap::Block24* src, int count) {
    for (int i = 0; i < count; i++) {
        dst[i] = src[i];
    }
}

// Residue: target `mov eax, [esp+0x4]` vs base `mov ecx, [esp+0xc]` (register/schedule).
// FUNCTION: SpinTires.exe 0x0092c600 _Copy24If_92c600 size=73
extern "C" void __cdecl Copy24If_92c600(exe_ap::Block24* dst, int count, const exe_ap::Block24* src) {
    for (int i = 0; i < count; i++) {
        if (dst) {
            dst[i] = src[i];
        }
    }
}

// ---------------------------------------------------------------------------
// Convert four unsigned words to floats (x87 unsigned-int idiom).
// ---------------------------------------------------------------------------
// Residue: target `<nop>` vs base `fstp dword ptr [eax], st` (register/schedule).
// FUNCTION: SpinTires.exe 0x009223f0 ?Convert4_9223f0@QuadWords@exe_ap@@QAEXPAM@Z size=87
// RELOC: 0xb DIR32 __real@4f800000
// RELOC: 0x21 DIR32 __real@4f800000
// RELOC: 0x34 DIR32 __real@4f800000
// RELOC: 0x4c DIR32 __real@4f800000
void exe_ap::QuadWords::Convert4_9223f0(float* out) {
    out[0] = (float)m0;
    out[1] = (float)m4;
    out[2] = (float)m8;
    out[3] = (float)mC;
}

extern "C" exe_ap::Allocator g_exe_00c9d034;
extern "C" exe_ap::Allocator g_exe_00c9d02c;

// ---------------------------------------------------------------------------
// Tagged span releases: free the block through the allocator vtable slot at
// +0x10, then reset the span. The multiply is the element size.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x009200b0 ?Release_9200b0@Span@exe_ap@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x2a DIR32 _g_exe_00c9d034
void exe_ap::Span::Release_9200b0() {
    s32 n = m_size;
    m_04 = 0;
    if ((n & 0x80000000) == 0) {
        exe_ap::Allocator& alloc = g_exe_00c9d034;
        alloc.Deallocate(m_data, (n & 0x3fffffff) * 8);
    }
    m_data = 0;
    m_size = 0x80000000;
}
// FUNCTION: SpinTires.exe 0x00925bd0 ?Release_925bd0@Span@exe_ap@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x2a DIR32 _g_exe_00c9d034
void exe_ap::Span::Release_925bd0() {
    s32 n = m_size;
    m_04 = 0;
    if ((n & 0x80000000) == 0) {
        exe_ap::Allocator& alloc = g_exe_00c9d034;
        alloc.Deallocate(m_data, (n & 0x3fffffff) * 8);
    }
    m_data = 0;
    m_size = 0x80000000;
}
// FUNCTION: SpinTires.exe 0x00925c10 ?Release_925c10@Span@exe_ap@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x2a DIR32 _g_exe_00c9d034
void exe_ap::Span::Release_925c10() {
    s32 n = m_size;
    m_04 = 0;
    if ((n & 0x80000000) == 0) {
        exe_ap::Allocator& alloc = g_exe_00c9d034;
        alloc.Deallocate(m_data, (n & 0x3fffffff) * 8);
    }
    m_data = 0;
    m_size = 0x80000000;
}
// FUNCTION: SpinTires.exe 0x00925c70 ?Release_925c70@Span@exe_ap@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x2a DIR32 _g_exe_00c9d034
void exe_ap::Span::Release_925c70() {
    s32 n = m_size;
    m_04 = 0;
    if ((n & 0x80000000) == 0) {
        exe_ap::Allocator& alloc = g_exe_00c9d034;
        alloc.Deallocate(m_data, (n & 0x3fffffff) * 8);
    }
    m_data = 0;
    m_size = 0x80000000;
}
// FUNCTION: SpinTires.exe 0x0092cf60 ?Release_92cf60@Span@exe_ap@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x2a DIR32 _g_exe_00c9d034
void exe_ap::Span::Release_92cf60() {
    s32 n = m_size;
    m_04 = 0;
    if ((n & 0x80000000) == 0) {
        exe_ap::Allocator& alloc = g_exe_00c9d034;
        alloc.Deallocate(m_data, (n & 0x3fffffff) * 8);
    }
    m_data = 0;
    m_size = 0x80000000;
}
// FUNCTION: SpinTires.exe 0x0092d020 ?Release_92d020@Span@exe_ap@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x2a DIR32 _g_exe_00c9d034
void exe_ap::Span::Release_92d020() {
    s32 n = m_size;
    m_04 = 0;
    if ((n & 0x80000000) == 0) {
        exe_ap::Allocator& alloc = g_exe_00c9d034;
        alloc.Deallocate(m_data, (n & 0x3fffffff) * 8);
    }
    m_data = 0;
    m_size = 0x80000000;
}
// FUNCTION: SpinTires.exe 0x00920150 ?Release_920150@Span@exe_ap@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
void exe_ap::Span::Release_920150() {
    s32 n = m_size;
    m_04 = 0;
    if ((n & 0x80000000) == 0) {
        exe_ap::Allocator& alloc = g_exe_00c9d034;
        alloc.Deallocate(m_data, (n & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_size = 0x80000000;
}
// FUNCTION: SpinTires.exe 0x00935150 ?Release_935150@Span@exe_ap@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
void exe_ap::Span::Release_935150() {
    s32 n = m_size;
    m_04 = 0;
    if ((n & 0x80000000) == 0) {
        exe_ap::Allocator& alloc = g_exe_00c9d034;
        alloc.Deallocate(m_data, (n & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_size = 0x80000000;
}
// FUNCTION: SpinTires.exe 0x00935190 ?Release_935190@Span@exe_ap@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x28 DIR32 _g_exe_00c9d034
void exe_ap::Span::Release_935190() {
    s32 n = m_size;
    m_04 = 0;
    if ((n & 0x80000000) == 0) {
        exe_ap::Allocator& alloc = g_exe_00c9d034;
        alloc.Deallocate(m_data, (n & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_size = 0x80000000;
}
// FUNCTION: SpinTires.exe 0x00925a40 ?Release_925a40@Span@exe_ap@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x27 DIR32 _g_exe_00c9d034
void exe_ap::Span::Release_925a40() {
    s32 n = m_size;
    m_04 = 0;
    if ((n & 0x80000000) == 0) {
        exe_ap::Allocator& alloc = g_exe_00c9d034;
        alloc.Deallocate(m_data, (n & 0x3fffffff) * 32);
    }
    m_data = 0;
    m_size = 0x80000000;
}
// FUNCTION: SpinTires.exe 0x00925b90 ?Release_925b90@Span@exe_ap@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x27 DIR32 _g_exe_00c9d034
void exe_ap::Span::Release_925b90() {
    s32 n = m_size;
    m_04 = 0;
    if ((n & 0x80000000) == 0) {
        exe_ap::Allocator& alloc = g_exe_00c9d034;
        alloc.Deallocate(m_data, (n & 0x3fffffff) * 32);
    }
    m_data = 0;
    m_size = 0x80000000;
}
// FUNCTION: SpinTires.exe 0x0092cd70 ?Release_92cd70@Span@exe_ap@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x27 DIR32 _g_exe_00c9d034
void exe_ap::Span::Release_92cd70() {
    s32 n = m_size;
    m_04 = 0;
    if ((n & 0x80000000) == 0) {
        exe_ap::Allocator& alloc = g_exe_00c9d034;
        alloc.Deallocate(m_data, (n & 0x3fffffff) * 32);
    }
    m_data = 0;
    m_size = 0x80000000;
}
// FUNCTION: SpinTires.exe 0x0092ce90 ?Release_92ce90@Span@exe_ap@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x27 DIR32 _g_exe_00c9d034
void exe_ap::Span::Release_92ce90() {
    s32 n = m_size;
    m_04 = 0;
    if ((n & 0x80000000) == 0) {
        exe_ap::Allocator& alloc = g_exe_00c9d034;
        alloc.Deallocate(m_data, (n & 0x3fffffff) * 32);
    }
    m_data = 0;
    m_size = 0x80000000;
}
// FUNCTION: SpinTires.exe 0x00936c50 ?Release_936c50@Span@exe_ap@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x27 DIR32 _g_exe_00c9d034
void exe_ap::Span::Release_936c50() {
    s32 n = m_size;
    m_04 = 0;
    if ((n & 0x80000000) == 0) {
        exe_ap::Allocator& alloc = g_exe_00c9d034;
        alloc.Deallocate(m_data, (n & 0x3fffffff) * 32);
    }
    m_data = 0;
    m_size = 0x80000000;
}
// FUNCTION: SpinTires.exe 0x00936cd0 ?Release_936cd0@Span@exe_ap@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x27 DIR32 _g_exe_00c9d034
void exe_ap::Span::Release_936cd0() {
    s32 n = m_size;
    m_04 = 0;
    if ((n & 0x80000000) == 0) {
        exe_ap::Allocator& alloc = g_exe_00c9d034;
        alloc.Deallocate(m_data, (n & 0x3fffffff) * 32);
    }
    m_data = 0;
    m_size = 0x80000000;
}
// FUNCTION: SpinTires.exe 0x00926560 ?Release_926560@Span@exe_ap@@QAEXXZ size=59
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x26 DIR32 _g_exe_00c9d034
void exe_ap::Span::Release_926560() {
    s32 n = m_size;
    m_04 = 0;
    if ((n & 0x80000000) == 0) {
        exe_ap::Allocator& alloc = g_exe_00c9d034;
        alloc.Deallocate(m_data, (n & 0x3fffffff) * 2);
    }
    m_data = 0;
    m_size = 0x80000000;
}
// FUNCTION: SpinTires.exe 0x00939160 ?Release_939160@Span@exe_ap@@QAEXXZ size=59
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x26 DIR32 _g_exe_00c9d034
void exe_ap::Span::Release_939160() {
    s32 n = m_size;
    m_04 = 0;
    if ((n & 0x80000000) == 0) {
        exe_ap::Allocator& alloc = g_exe_00c9d034;
        alloc.Deallocate(m_data, (n & 0x3fffffff) * 2);
    }
    m_data = 0;
    m_size = 0x80000000;
}
// FUNCTION: SpinTires.exe 0x00939330 ?Release_939330@Span@exe_ap@@QAEXXZ size=59
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x26 DIR32 _g_exe_00c9d034
void exe_ap::Span::Release_939330() {
    s32 n = m_size;
    m_04 = 0;
    if ((n & 0x80000000) == 0) {
        exe_ap::Allocator& alloc = g_exe_00c9d034;
        alloc.Deallocate(m_data, (n & 0x3fffffff) * 2);
    }
    m_data = 0;
    m_size = 0x80000000;
}
// FUNCTION: SpinTires.exe 0x00932c90 ?Release_932c90@Span@exe_ap@@QAEXXZ size=63
// RELOC: 0x15 DIR32 _g_exe_00c9d034
// RELOC: 0x2a DIR32 _g_exe_00c9d034
void exe_ap::Span::Release_932c90() {
    s32 n = m_size;
    m_04 = 0;
    if ((n & 0x80000000) == 0) {
        exe_ap::Allocator& alloc = g_exe_00c9d034;
        alloc.Deallocate(m_data, (n & 0x3fffffff) * 144);
    }
    m_data = 0;
    m_size = 0x80000000;
}
// FUNCTION: SpinTires.exe 0x00932cd0 ?Release_932cd0@Span@exe_ap@@QAEXXZ size=63
// RELOC: 0x15 DIR32 _g_exe_00c9d034
// RELOC: 0x2a DIR32 _g_exe_00c9d034
void exe_ap::Span::Release_932cd0() {
    s32 n = m_size;
    m_04 = 0;
    if ((n & 0x80000000) == 0) {
        exe_ap::Allocator& alloc = g_exe_00c9d034;
        alloc.Deallocate(m_data, (n & 0x3fffffff) * 144);
    }
    m_data = 0;
    m_size = 0x80000000;
}
// FUNCTION: SpinTires.exe 0x00938f00 ?Release_938f00@Span@exe_ap@@QAEXXZ size=65
// RELOC: 0x22 DIR32 _g_exe_00c9d034
// RELOC: 0x2c DIR32 _g_exe_00c9d034
void exe_ap::Span::Release_938f00() {
    s32 n = m_size;
    m_04 = 0;
    if ((n & 0x80000000) == 0) {
        exe_ap::Allocator& alloc = g_exe_00c9d034;
        alloc.Deallocate(m_data, (n & 0x3fffffff) * 7);
    }
    m_data = 0;
    m_size = 0x80000000;
}
// FUNCTION: SpinTires.exe 0x00939110 ?Release_939110@Span@exe_ap@@QAEXXZ size=65
// RELOC: 0x22 DIR32 _g_exe_00c9d034
// RELOC: 0x2c DIR32 _g_exe_00c9d034
void exe_ap::Span::Release_939110() {
    s32 n = m_size;
    m_04 = 0;
    if ((n & 0x80000000) == 0) {
        exe_ap::Allocator& alloc = g_exe_00c9d034;
        alloc.Deallocate(m_data, (n & 0x3fffffff) * 7);
    }
    m_data = 0;
    m_size = 0x80000000;
}
// FUNCTION: SpinTires.exe 0x0093f3f0 ?Release_93f3f0@Span@exe_ap@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x27 DIR32 _g_exe_00c9d034
void exe_ap::Span::Release_93f3f0() {
    s32 n = m_size;
    m_04 = 0;
    if ((n & 0x80000000) == 0) {
        exe_ap::Allocator& alloc = g_exe_00c9d034;
        alloc.Deallocate(m_data, (n & 0x3fffffff) * 16);
    }
    m_data = 0;
    m_size = 0x80000000;
}
// FUNCTION: SpinTires.exe 0x0093f430 ?Release_93f430@Span@exe_ap@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x27 DIR32 _g_exe_00c9d034
void exe_ap::Span::Release_93f430() {
    s32 n = m_size;
    m_04 = 0;
    if ((n & 0x80000000) == 0) {
        exe_ap::Allocator& alloc = g_exe_00c9d034;
        alloc.Deallocate(m_data, (n & 0x3fffffff) * 16);
    }
    m_data = 0;
    m_size = 0x80000000;
}
// FUNCTION: SpinTires.exe 0x0092cdb0 ?Release_92cdb0@Span@exe_ap@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_exe_00c9d02c
// RELOC: 0x27 DIR32 _g_exe_00c9d02c
void exe_ap::Span::Release_92cdb0() {
    s32 n = m_size;
    m_04 = 0;
    if ((n & 0x80000000) == 0) {
        exe_ap::Allocator& alloc = g_exe_00c9d02c;
        alloc.Deallocate(m_data, (n & 0x3fffffff) * 16);
    }
    m_data = 0;
    m_size = 0x80000000;
}
// FUNCTION: SpinTires.exe 0x0092ced0 ?Release_92ced0@Span@exe_ap@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_exe_00c9d02c
// RELOC: 0x27 DIR32 _g_exe_00c9d02c
void exe_ap::Span::Release_92ced0() {
    s32 n = m_size;
    m_04 = 0;
    if ((n & 0x80000000) == 0) {
        exe_ap::Allocator& alloc = g_exe_00c9d02c;
        alloc.Deallocate(m_data, (n & 0x3fffffff) * 16);
    }
    m_data = 0;
    m_size = 0x80000000;
}
// FUNCTION: SpinTires.exe 0x00925890 ?ReleaseArg_925890@Span@exe_ap@@QAEXPAUAllocator@2@@Z size=57
void exe_ap::Span::ReleaseArg_925890(exe_ap::Allocator* a) {
    s32 n = m_size;
    m_04 = 0;
    if ((n & 0x80000000) == 0) {
        exe_ap::Allocator& alloc = *a;
        alloc.Deallocate(m_data, (n & 0x3fffffff) * 32);
    }
    m_data = 0;
    m_size = 0x80000000;
}
// FUNCTION: SpinTires.exe 0x00936b20 ?ReleaseArg_936b20@Span@exe_ap@@QAEXPAUAllocator@2@@Z size=57
void exe_ap::Span::ReleaseArg_936b20(exe_ap::Allocator* a) {
    s32 n = m_size;
    m_04 = 0;
    if ((n & 0x80000000) == 0) {
        exe_ap::Allocator& alloc = *a;
        alloc.Deallocate(m_data, (n & 0x3fffffff) * 32);
    }
    m_data = 0;
    m_size = 0x80000000;
}
// FUNCTION: SpinTires.exe 0x00925a80 ?ReleaseArg_925a80@Span@exe_ap@@QAEXPAUAllocator@2@@Z size=60
void exe_ap::Span::ReleaseArg_925a80(exe_ap::Allocator* a) {
    s32 n = m_size;
    m_04 = 0;
    if ((n & 0x80000000) == 0) {
        exe_ap::Allocator& alloc = *a;
        alloc.Deallocate(m_data, (n & 0x3fffffff) * 8);
    }
    m_data = 0;
    m_size = 0x80000000;
}
// FUNCTION: SpinTires.exe 0x0092cb80 ?ReleaseArg_92cb80@Span@exe_ap@@QAEXPAUAllocator@2@@Z size=57
void exe_ap::Span::ReleaseArg_92cb80(exe_ap::Allocator* a) {
    s32 n = m_size;
    m_04 = 0;
    if ((n & 0x80000000) == 0) {
        exe_ap::Allocator& alloc = *a;
        alloc.Deallocate(m_data, (n & 0x3fffffff) * 16);
    }
    m_data = 0;
    m_size = 0x80000000;
}
// FUNCTION: SpinTires.exe 0x0093f220 ?ReleaseArg_93f220@Span@exe_ap@@QAEXPAUAllocator@2@@Z size=57
void exe_ap::Span::ReleaseArg_93f220(exe_ap::Allocator* a) {
    s32 n = m_size;
    m_04 = 0;
    if ((n & 0x80000000) == 0) {
        exe_ap::Allocator& alloc = *a;
        alloc.Deallocate(m_data, (n & 0x3fffffff) * 16);
    }
    m_data = 0;
    m_size = 0x80000000;
}
// FUNCTION: SpinTires.exe 0x00934ff0 ?ReleaseArg_934ff0@Span@exe_ap@@QAEXPAUAllocator@2@@Z size=58
void exe_ap::Span::ReleaseArg_934ff0(exe_ap::Allocator* a) {
    s32 n = m_size;
    m_04 = 0;
    if ((n & 0x80000000) == 0) {
        exe_ap::Allocator& alloc = *a;
        alloc.Deallocate(m_data, (n & 0x3fffffff) * 4);
    }
    m_data = 0;
    m_size = 0x80000000;
}
// FUNCTION: SpinTires.exe 0x00938b30 ?ReleaseArg_938b30@Span@exe_ap@@QAEXPAUAllocator@2@@Z size=65
void exe_ap::Span::ReleaseArg_938b30(exe_ap::Allocator* a) {
    s32 n = m_size;
    m_04 = 0;
    if ((n & 0x80000000) == 0) {
        exe_ap::Allocator& alloc = *a;
        alloc.Deallocate(m_data, (n & 0x3fffffff) * 7);
    }
    m_data = 0;
    m_size = 0x80000000;
}
// FUNCTION: SpinTires.exe 0x00938f50 ?ReleaseArg_938f50@Span@exe_ap@@QAEXPAUAllocator@2@@Z size=56
void exe_ap::Span::ReleaseArg_938f50(exe_ap::Allocator* a) {
    s32 n = m_size;
    m_04 = 0;
    if ((n & 0x80000000) == 0) {
        exe_ap::Allocator& alloc = *a;
        alloc.Deallocate(m_data, (n & 0x3fffffff) * 2);
    }
    m_data = 0;
    m_size = 0x80000000;
}

extern "C" unsigned g_exe_00cba834;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// ---------------------------------------------------------------------------
// TLS-backed dispatch helpers.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00921df0 _TlsCall_00921df0 size=35
// RELOC: 0x1 DIR32 _g_exe_00cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl TlsCall_00921df0(void* p) {
    exe_ap::TlsBlock* b = (exe_ap::TlsBlock*)TlsGetValue(g_exe_00cba834);
    b->m_sub->Dispatch(p, *(unsigned short*)((char*)p + 4));
}
// FUNCTION: SpinTires.exe 0x00926310 _TlsCall_00926310 size=35
// RELOC: 0x1 DIR32 _g_exe_00cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl TlsCall_00926310(void* p) {
    exe_ap::TlsBlock* b = (exe_ap::TlsBlock*)TlsGetValue(g_exe_00cba834);
    b->m_sub->Dispatch(p, *(unsigned short*)((char*)p + 4));
}
// FUNCTION: SpinTires.exe 0x009264e0 _TlsCall_009264e0 size=35
// RELOC: 0x1 DIR32 _g_exe_00cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl TlsCall_009264e0(void* p) {
    exe_ap::TlsBlock* b = (exe_ap::TlsBlock*)TlsGetValue(g_exe_00cba834);
    b->m_sub->Dispatch(p, *(unsigned short*)((char*)p + 4));
}
// FUNCTION: SpinTires.exe 0x00934940 _TlsCall_00934940 size=35
// RELOC: 0x1 DIR32 _g_exe_00cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl TlsCall_00934940(void* p) {
    exe_ap::TlsBlock* b = (exe_ap::TlsBlock*)TlsGetValue(g_exe_00cba834);
    b->m_sub->Dispatch(p, *(unsigned short*)((char*)p + 4));
}
// FUNCTION: SpinTires.exe 0x00935030 _TlsCall_00935030 size=35
// RELOC: 0x1 DIR32 _g_exe_00cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl TlsCall_00935030(void* p) {
    exe_ap::TlsBlock* b = (exe_ap::TlsBlock*)TlsGetValue(g_exe_00cba834);
    b->m_sub->Dispatch(p, *(unsigned short*)((char*)p + 4));
}
// FUNCTION: SpinTires.exe 0x00935aa0 _TlsCall_00935aa0 size=35
// RELOC: 0x1 DIR32 _g_exe_00cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl TlsCall_00935aa0(void* p) {
    exe_ap::TlsBlock* b = (exe_ap::TlsBlock*)TlsGetValue(g_exe_00cba834);
    b->m_sub->Dispatch(p, *(unsigned short*)((char*)p + 4));
}
// FUNCTION: SpinTires.exe 0x009360d0 _TlsCall_009360d0 size=35
// RELOC: 0x1 DIR32 _g_exe_00cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl TlsCall_009360d0(void* p) {
    exe_ap::TlsBlock* b = (exe_ap::TlsBlock*)TlsGetValue(g_exe_00cba834);
    b->m_sub->Dispatch(p, *(unsigned short*)((char*)p + 4));
}
// FUNCTION: SpinTires.exe 0x009363f0 _TlsCall_009363f0 size=35
// RELOC: 0x1 DIR32 _g_exe_00cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl TlsCall_009363f0(void* p) {
    exe_ap::TlsBlock* b = (exe_ap::TlsBlock*)TlsGetValue(g_exe_00cba834);
    b->m_sub->Dispatch(p, *(unsigned short*)((char*)p + 4));
}
// FUNCTION: SpinTires.exe 0x00936ba0 _TlsCall_00936ba0 size=35
// RELOC: 0x1 DIR32 _g_exe_00cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl TlsCall_00936ba0(void* p) {
    exe_ap::TlsBlock* b = (exe_ap::TlsBlock*)TlsGetValue(g_exe_00cba834);
    b->m_sub->Dispatch(p, *(unsigned short*)((char*)p + 4));
}
// FUNCTION: SpinTires.exe 0x00936d40 _TlsCall_00936d40 size=35
// RELOC: 0x1 DIR32 _g_exe_00cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl TlsCall_00936d40(void* p) {
    exe_ap::TlsBlock* b = (exe_ap::TlsBlock*)TlsGetValue(g_exe_00cba834);
    b->m_sub->Dispatch(p, *(unsigned short*)((char*)p + 4));
}
// FUNCTION: SpinTires.exe 0x00937630 _TlsCall_00937630 size=35
// RELOC: 0x1 DIR32 _g_exe_00cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl TlsCall_00937630(void* p) {
    exe_ap::TlsBlock* b = (exe_ap::TlsBlock*)TlsGetValue(g_exe_00cba834);
    b->m_sub->Dispatch(p, *(unsigned short*)((char*)p + 4));
}
// FUNCTION: SpinTires.exe 0x00937720 _TlsCall_00937720 size=35
// RELOC: 0x1 DIR32 _g_exe_00cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl TlsCall_00937720(void* p) {
    exe_ap::TlsBlock* b = (exe_ap::TlsBlock*)TlsGetValue(g_exe_00cba834);
    b->m_sub->Dispatch(p, *(unsigned short*)((char*)p + 4));
}
// FUNCTION: SpinTires.exe 0x00939650 _TlsCall_00939650 size=35
// RELOC: 0x1 DIR32 _g_exe_00cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl TlsCall_00939650(void* p) {
    exe_ap::TlsBlock* b = (exe_ap::TlsBlock*)TlsGetValue(g_exe_00cba834);
    b->m_sub->Dispatch(p, *(unsigned short*)((char*)p + 4));
}
// FUNCTION: SpinTires.exe 0x009262e0 _TlsFree_009262e0 size=36
// RELOC: 0xa DIR32 _g_exe_00cba834
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl TlsFree_009262e0(void* p) {
    if (p) {
        exe_ap::TlsBlock* b = (exe_ap::TlsBlock*)TlsGetValue(g_exe_00cba834);
        b->m_sub->Dispatch(p, 12);
    }
}
// FUNCTION: SpinTires.exe 0x009263c0 _TlsFree_009263c0 size=36
// RELOC: 0xa DIR32 _g_exe_00cba834
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl TlsFree_009263c0(void* p) {
    if (p) {
        exe_ap::TlsBlock* b = (exe_ap::TlsBlock*)TlsGetValue(g_exe_00cba834);
        b->m_sub->Dispatch(p, 12);
    }
}
// FUNCTION: SpinTires.exe 0x0092c740 _TlsFree_0092c740 size=36
// RELOC: 0xa DIR32 _g_exe_00cba834
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl TlsFree_0092c740(void* p) {
    if (p) {
        exe_ap::TlsBlock* b = (exe_ap::TlsBlock*)TlsGetValue(g_exe_00cba834);
        b->m_sub->Dispatch(p, 16);
    }
}
// FUNCTION: SpinTires.exe 0x0092c770 _TlsFree_0092c770 size=36
// RELOC: 0xa DIR32 _g_exe_00cba834
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl TlsFree_0092c770(void* p) {
    if (p) {
        exe_ap::TlsBlock* b = (exe_ap::TlsBlock*)TlsGetValue(g_exe_00cba834);
        b->m_sub->Dispatch(p, 40);
    }
}
// FUNCTION: SpinTires.exe 0x009360a0 _TlsFree_009360a0 size=36
// RELOC: 0xa DIR32 _g_exe_00cba834
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl TlsFree_009360a0(void* p) {
    if (p) {
        exe_ap::TlsBlock* b = (exe_ap::TlsBlock*)TlsGetValue(g_exe_00cba834);
        b->m_sub->Dispatch(p, 4);
    }
}

// FUNCTION: SpinTires.exe 0x00926620 ?Destroy_926620@Span@exe_ap@@QAEPAU12@D@Z size=96
// RELOC: 0x13 DIR32 _g_exe_00c9d034
// RELOC: 0x26 DIR32 _g_exe_00c9d034
// RELOC: 0x42 DIR32 _g_exe_00cba834
// RELOC: 0x49 DIR32 __imp__TlsGetValue@4
exe_ap::Span* exe_ap::Span::Destroy_926620(char flags) {
    s32 n = m_size;
    m_04 = 0;
    if ((n & 0x80000000) == 0) {
        exe_ap::Allocator& alloc = g_exe_00c9d034;
        alloc.Deallocate(m_data, (n & 0x3fffffff) * 2);
    }
    m_data = 0;
    m_size = 0x80000000;
    if (flags & 1) {
        exe_ap::TlsBlock* b = (exe_ap::TlsBlock*)TlsGetValue(g_exe_00cba834);
        b->m_sub->Dispatch(this, 12);
    }
    return this;
}

// ---------------------------------------------------------------------------
// Vtable install / scalar deleting destructor for the 0x00bece58 vtable.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00925d00 ?Set_00925d00@VtblObj58@exe_ap@@QAEXXZ size=7
void exe_ap::VtblObj58::Set_00925d00() { m_vptr = (void*)0x00bece58; }
// FUNCTION: SpinTires.exe 0x00934e80 ?Set_00934e80@VtblObj58@exe_ap@@QAEXXZ size=7
void exe_ap::VtblObj58::Set_00934e80() { m_vptr = (void*)0x00bece58; }
// FUNCTION: SpinTires.exe 0x00936010 ?Set_00936010@VtblObj58@exe_ap@@QAEXXZ size=7
void exe_ap::VtblObj58::Set_00936010() { m_vptr = (void*)0x00bece58; }
// FUNCTION: SpinTires.exe 0x00936ae0 ?Set_00936ae0@VtblObj58@exe_ap@@QAEXXZ size=7
void exe_ap::VtblObj58::Set_00936ae0() { m_vptr = (void*)0x00bece58; }
// FUNCTION: SpinTires.exe 0x00937620 ?Set_00937620@VtblObj58@exe_ap@@QAEXXZ size=7
void exe_ap::VtblObj58::Set_00937620() { m_vptr = (void*)0x00bece58; }
// FUNCTION: SpinTires.exe 0x00926340 ?Destroy_00926340@VtblObj58@exe_ap@@QAEPAU12@D@Z size=50
// RELOC: 0x11 DIR32 _g_exe_00cba834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
exe_ap::VtblObj58* exe_ap::VtblObj58::Destroy_00926340(char flags) {
    m_vptr = (void*)0x00bece58;
    if (flags & 1) {
        exe_ap::TlsBlock* b = (exe_ap::TlsBlock*)TlsGetValue(g_exe_00cba834);
        b->m_sub->Dispatch(this, m4);
    }
    return this;
}
// FUNCTION: SpinTires.exe 0x00935060 ?Destroy_00935060@VtblObj58@exe_ap@@QAEPAU12@D@Z size=50
// RELOC: 0x11 DIR32 _g_exe_00cba834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
exe_ap::VtblObj58* exe_ap::VtblObj58::Destroy_00935060(char flags) {
    m_vptr = (void*)0x00bece58;
    if (flags & 1) {
        exe_ap::TlsBlock* b = (exe_ap::TlsBlock*)TlsGetValue(g_exe_00cba834);
        b->m_sub->Dispatch(this, m4);
    }
    return this;
}
// FUNCTION: SpinTires.exe 0x00936100 ?Destroy_00936100@VtblObj58@exe_ap@@QAEPAU12@D@Z size=50
// RELOC: 0x11 DIR32 _g_exe_00cba834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
exe_ap::VtblObj58* exe_ap::VtblObj58::Destroy_00936100(char flags) {
    m_vptr = (void*)0x00bece58;
    if (flags & 1) {
        exe_ap::TlsBlock* b = (exe_ap::TlsBlock*)TlsGetValue(g_exe_00cba834);
        b->m_sub->Dispatch(this, m4);
    }
    return this;
}
// FUNCTION: SpinTires.exe 0x00936bd0 ?Destroy_00936bd0@VtblObj58@exe_ap@@QAEPAU12@D@Z size=50
// RELOC: 0x11 DIR32 _g_exe_00cba834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
exe_ap::VtblObj58* exe_ap::VtblObj58::Destroy_00936bd0(char flags) {
    m_vptr = (void*)0x00bece58;
    if (flags & 1) {
        exe_ap::TlsBlock* b = (exe_ap::TlsBlock*)TlsGetValue(g_exe_00cba834);
        b->m_sub->Dispatch(this, m4);
    }
    return this;
}
// FUNCTION: SpinTires.exe 0x00937660 ?Destroy_00937660@VtblObj58@exe_ap@@QAEPAU12@D@Z size=50
// RELOC: 0x11 DIR32 _g_exe_00cba834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
exe_ap::VtblObj58* exe_ap::VtblObj58::Destroy_00937660(char flags) {
    m_vptr = (void*)0x00bece58;
    if (flags & 1) {
        exe_ap::TlsBlock* b = (exe_ap::TlsBlock*)TlsGetValue(g_exe_00cba834);
        b->m_sub->Dispatch(this, m4);
    }
    return this;
}

// ---------------------------------------------------------------------------
// Tail-dispatch wrappers.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00934dc0 ?Scale4_00934dc0@TailDisp@exe_ap@@QAEXHH@Z size=19
void exe_ap::TailDisp::Scale4_00934dc0(int a, int b) { Dispatch(a, b * 4); }
// FUNCTION: SpinTires.exe 0x00935f90 ?Scale4_00935f90@TailDisp@exe_ap@@QAEXHH@Z size=19
void exe_ap::TailDisp::Scale4_00935f90(int a, int b) { Dispatch(a, b * 4); }
// FUNCTION: SpinTires.exe 0x009248a0 ?Scale32_009248a0@TailDisp@exe_ap@@QAEXHH@Z size=18
void exe_ap::TailDisp::Scale32_009248a0(int a, int b) { Dispatch(a, b * 32); }
// FUNCTION: SpinTires.exe 0x00936a70 ?Scale32_00936a70@TailDisp@exe_ap@@QAEXHH@Z size=18
void exe_ap::TailDisp::Scale32_00936a70(int a, int b) { Dispatch(a, b * 32); }
// FUNCTION: SpinTires.exe 0x009248d0 ?Scale8_009248d0@TailDisp@exe_ap@@QAEXHH@Z size=21
void exe_ap::TailDisp::Scale8_009248d0(int a, int b) { Dispatch(a, b * 8); }
// FUNCTION: SpinTires.exe 0x00938900 ?Scale2_00938900@TailDisp@exe_ap@@QAEXHH@Z size=17
void exe_ap::TailDisp::Scale2_00938900(int a, int b) { Dispatch(a, b * 2); }
// ---------------------------------------------------------------------------
// Scattered field accessors.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x009397f0 ?Get19_9397f0@FieldHolder@exe_ap@@QBE_NXZ size=9
bool exe_ap::FieldHolder::Get19_9397f0() const { return m19 != 0; }
// FUNCTION: SpinTires.exe 0x00937710 ?Get1A5_937710@FieldHolder@exe_ap@@QBE_NXZ size=12
bool exe_ap::FieldHolder::Get1A5_937710() const { return m1A5 != 0; }
// FUNCTION: SpinTires.exe 0x00939610 ?Get141_939610@FieldHolder@exe_ap@@QBE_NXZ size=12
bool exe_ap::FieldHolder::Get141_939610() const { return m141 != 0; }
// FUNCTION: SpinTires.exe 0x00936db0 ?Clear19C_936db0@FieldHolder@exe_ap@@QAEXH@Z size=10
void exe_ap::FieldHolder::Clear19C_936db0(int) { m19C = 0; }
// FUNCTION: SpinTires.exe 0x00939800 ?Set19_939800@FieldHolder@exe_ap@@QAEXE@Z size=10
void exe_ap::FieldHolder::Set19_939800(u8 v) { m19 = v; }
// FUNCTION: SpinTires.exe 0x00939820 ?Set1C_939820@FieldHolder@exe_ap@@QAEXH@Z size=10
void exe_ap::FieldHolder::Set1C_939820(s32 v) { m1C = v; }
// FUNCTION: SpinTires.exe 0x00939870 ?Set1A_939870@FieldHolder@exe_ap@@QAEXE@Z size=10
void exe_ap::FieldHolder::Set1A_939870(u8 v) { m1A = v; }
// FUNCTION: SpinTires.exe 0x00939890 ?Set1B_939890@FieldHolder@exe_ap@@QAEXE@Z size=10
void exe_ap::FieldHolder::Set1B_939890(u8 v) { m1B = v; }
// FUNCTION: SpinTires.exe 0x00935af0 ?Get3C_935af0@Chain50@exe_ap@@QBEHXZ size=12
s32 exe_ap::Chain50::Get3C_935af0() const { if (m50 == 0) return 0; return m50->m3C; }
// FUNCTION: SpinTires.exe 0x00935ae0 ?Get0C_935ae0@Chain50@exe_ap@@QBEHXZ size=14
s32 exe_ap::Chain50::Get0C_935ae0() const { if (m50 != 0) return m50->m0C; return 0; }
// FUNCTION: SpinTires.exe 0x00935a00 ?Get_935a00@Table58@exe_ap@@QAEHH@Z size=13
s32 exe_ap::Table58::Get_935a00(int index) { return m58[index]; }
// FUNCTION: SpinTires.exe 0x00935db0 ?Get_935db0@Table0C@exe_ap@@QAEHH@Z size=13
s32 exe_ap::Table0C::Get_935db0(int index) { return m0C[index]; }
// ---------------------------------------------------------------------------
// Blocked / not-yet-matched evidence (NOT annotated above).
//
// x87 min/max select wall (LTCG if-conversion): these emit
// `fucomi` + `fcmovb`/`fcmovnb` selects, which no standard source form
// produces in single-TU /O2 mode (plain ternaries lower to `fcom` + branch):
//   0x00926760 23B  fucomi %st(1),%st ; fcmovnb %st(1),%st
//   0x00926780 23B  fucomi %st(1),%st ; fcmovb  %st(1),%st
//   0x0092d890 23B  fucomi %st(1),%st ; fcmovnb %st(1),%st
//   0x0092d8b0 23B  fucomi %st(1),%st ; fcmovb  %st(1),%st
//   0x00932dd0 23B  fucomi %st(1),%st ; fcmovb  %st(1),%st
//   0x0093ac30 23B  fucomi %st(1),%st ; fcmovnb %st(1),%st
//   0x0093ac50 23B  fucomi %st(1),%st ; fcmovb  %st(1),%st
//   0x009267a0 33B  two selects (clamp): fucomi/fcmovb then fucomi/fcmovnb
//
// Register/schedule residue (same instruction multiset, different register
// assignment or load order):
//   0x0092c580/0x0092c600 handled as Copy24 (0x0092c580 matched).
//   0x009258d0/0x00925930 Fill32: target keeps the loop count in ecx and
//       loads dst before the callee-saved pushes; base loads dst after.
//   0x009258c0-area helpers _CopyWordsIf_938930 (target `mov si,[edx+eax]`,
//       base `mov di,[esi+eax]`), _Copy8If_925900 (arg load order).
//   0x0092c950 RemoveAt: target copies the 16-byte element as two 8-byte
//       units (`mov edx,2; ... add eax,8; sub edx,1; jne`).
//   0x00926b80 Init: target reloads the triple from memory before each
//       compare; base keeps the arguments in registers.
//   0x00939ac0 FindMax / 0x009399c0 Assign: loop induction differs.
//   0x00939da0 NotEquals: everything matches but the final bool
//       materialization (`test al,al` in target vs `test eax,eax` in base).
//   0x009223f0 Convert4: instruction stream matches; the x87 scheduler
//       orders the next `fild` before the previous `fstp` in the target.
//
// Wave 29 exact-twin candidates skipped (referent wall: mid-function split
// fragments, not function entries; identical PE bytes to their MATCHed twins):
//   0x0092b5d0 6B  (+0x1f0 in FUN_0092b3e0, 545B; twin 0x008914a0):
//       first instruction `34 d0` `xorb $-0x30,%al` (mid-instruction start).
//   0x0092bc90 19B (+0x2e0 in FUN_0092b9b0, 1670B; twin 0x0092ba70):
//       first instruction `movl 0xc(%ebx),%esi` (EBX input -> LTCG-ABI too).
//   0x0092cd50 10B (+0xc0 in FUN_0092cc90, 218B; twin 0x0092cb10):
//       first instruction `02 10` `addb (%eax),%dl` (mid-instruction start).
//   0x00932fd0 6B  (+0x120 in FUN_00932eb0, 294B; twin 0x00aa44b0):
//       first instruction `movl %ebp,%esp` (function epilogue tail).
//   0x00934840 9B  (+0x20 in FUN_00934820, 141B; twin 0x009347b0):
//       first instruction `movl (%esi),%eax` (mid-function body).
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Coverage pass: compact leaf/template families claimed from functions.tsv.
// Each family is one emitted shape repeated at several VAs; the function name
// carries the VA. Thiscall-shaped leaves are modelled with the documented
// `__fastcall(void* self)` form (PROJECT.md section 5.8), or as a member of a
// one-field struct when a stack argument must be callee-cleaned.
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Empty bodies: `ret` (45 sites).
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00921fa0 _Empty_00921fa0 size=1
extern "C" void __cdecl Empty_00921fa0() {}
// FUNCTION: SpinTires.exe 0x00924770 _Empty_00924770 size=1
extern "C" void __cdecl Empty_00924770() {}
// FUNCTION: SpinTires.exe 0x00924840 _Empty_00924840 size=1
extern "C" void __cdecl Empty_00924840() {}
// FUNCTION: SpinTires.exe 0x00924870 _Empty_00924870 size=1
extern "C" void __cdecl Empty_00924870() {}
// FUNCTION: SpinTires.exe 0x00924910 _Empty_00924910 size=1
extern "C" void __cdecl Empty_00924910() {}
// FUNCTION: SpinTires.exe 0x00925d50 _Empty_00925d50 size=1
extern "C" void __cdecl Empty_00925d50() {}
// FUNCTION: SpinTires.exe 0x00925d90 _Empty_00925d90 size=1
extern "C" void __cdecl Empty_00925d90() {}
// FUNCTION: SpinTires.exe 0x00925fd0 _Empty_00925fd0 size=1
extern "C" void __cdecl Empty_00925fd0() {}
// FUNCTION: SpinTires.exe 0x00925ff0 _Empty_00925ff0 size=1
extern "C" void __cdecl Empty_00925ff0() {}
// FUNCTION: SpinTires.exe 0x00926090 _Empty_00926090 size=1
extern "C" void __cdecl Empty_00926090() {}
// FUNCTION: SpinTires.exe 0x009260b0 _Empty_009260b0 size=1
extern "C" void __cdecl Empty_009260b0() {}
// FUNCTION: SpinTires.exe 0x009260f0 _Empty_009260f0 size=1
extern "C" void __cdecl Empty_009260f0() {}
// FUNCTION: SpinTires.exe 0x00926130 _Empty_00926130 size=1
extern "C" void __cdecl Empty_00926130() {}
// FUNCTION: SpinTires.exe 0x00926140 _Empty_00926140 size=1
extern "C" void __cdecl Empty_00926140() {}
// FUNCTION: SpinTires.exe 0x00926150 _Empty_00926150 size=1
extern "C" void __cdecl Empty_00926150() {}
// FUNCTION: SpinTires.exe 0x00926160 _Empty_00926160 size=1
extern "C" void __cdecl Empty_00926160() {}
// FUNCTION: SpinTires.exe 0x00926190 _Empty_00926190 size=1
extern "C" void __cdecl Empty_00926190() {}
// FUNCTION: SpinTires.exe 0x0092c100 _Empty_0092c100 size=1
extern "C" void __cdecl Empty_0092c100() {}
// FUNCTION: SpinTires.exe 0x0092c150 _Empty_0092c150 size=1
extern "C" void __cdecl Empty_0092c150() {}
// FUNCTION: SpinTires.exe 0x0092c1e0 _Empty_0092c1e0 size=1
extern "C" void __cdecl Empty_0092c1e0() {}
// FUNCTION: SpinTires.exe 0x0092c240 _Empty_0092c240 size=1
extern "C" void __cdecl Empty_0092c240() {}
// FUNCTION: SpinTires.exe 0x0092c270 _Empty_0092c270 size=1
extern "C" void __cdecl Empty_0092c270() {}
// FUNCTION: SpinTires.exe 0x0092c2c0 _Empty_0092c2c0 size=1
extern "C" void __cdecl Empty_0092c2c0() {}
// FUNCTION: SpinTires.exe 0x0092c5f0 _Empty_0092c5f0 size=1
extern "C" void __cdecl Empty_0092c5f0() {}
// FUNCTION: SpinTires.exe 0x00934060 _Empty_00934060 size=1
extern "C" void __cdecl Empty_00934060() {}
// FUNCTION: SpinTires.exe 0x009340c0 _Empty_009340c0 size=1
extern "C" void __cdecl Empty_009340c0() {}
// FUNCTION: SpinTires.exe 0x00934c90 _Empty_00934c90 size=1
extern "C" void __cdecl Empty_00934c90() {}
// FUNCTION: SpinTires.exe 0x00934d70 _Empty_00934d70 size=1
extern "C" void __cdecl Empty_00934d70() {}
// FUNCTION: SpinTires.exe 0x00934db0 _Empty_00934db0 size=1
extern "C" void __cdecl Empty_00934db0() {}
// FUNCTION: SpinTires.exe 0x009358a0 _Empty_009358a0 size=1
extern "C" void __cdecl Empty_009358a0() {}
// FUNCTION: SpinTires.exe 0x00935f00 _Empty_00935f00 size=1
extern "C" void __cdecl Empty_00935f00() {}
// FUNCTION: SpinTires.exe 0x009369f0 _Empty_009369f0 size=1
extern "C" void __cdecl Empty_009369f0() {}
// FUNCTION: SpinTires.exe 0x00936a30 _Empty_00936a30 size=1
extern "C" void __cdecl Empty_00936a30() {}
// FUNCTION: SpinTires.exe 0x00936a40 _Empty_00936a40 size=1
extern "C" void __cdecl Empty_00936a40() {}
// FUNCTION: SpinTires.exe 0x00938520 _Empty_00938520 size=1
extern "C" void __cdecl Empty_00938520() {}
// FUNCTION: SpinTires.exe 0x00938620 _Empty_00938620 size=1
extern "C" void __cdecl Empty_00938620() {}
// FUNCTION: SpinTires.exe 0x00938660 _Empty_00938660 size=1
extern "C" void __cdecl Empty_00938660() {}
// FUNCTION: SpinTires.exe 0x00938690 _Empty_00938690 size=1
extern "C" void __cdecl Empty_00938690() {}
// FUNCTION: SpinTires.exe 0x009386a0 _Empty_009386a0 size=1
extern "C" void __cdecl Empty_009386a0() {}
// FUNCTION: SpinTires.exe 0x009386d0 _Empty_009386d0 size=1
extern "C" void __cdecl Empty_009386d0() {}
// FUNCTION: SpinTires.exe 0x00938920 _Empty_00938920 size=1
extern "C" void __cdecl Empty_00938920() {}
// FUNCTION: SpinTires.exe 0x0093f030 _Empty_0093f030 size=1
extern "C" void __cdecl Empty_0093f030() {}
// FUNCTION: SpinTires.exe 0x0093f060 _Empty_0093f060 size=1
extern "C" void __cdecl Empty_0093f060() {}
// FUNCTION: SpinTires.exe 0x0093f260 _Empty_0093f260 size=1
extern "C" void __cdecl Empty_0093f260() {}
// FUNCTION: SpinTires.exe 0x0093f5b0 _Empty_0093f5b0 size=1
extern "C" void __cdecl Empty_0093f5b0() {}

// ---------------------------------------------------------------------------
// Empty bodies taking one stack argument: `ret 4` (4 sites).
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00934e60 _EmptyArg_00934e60@4 size=3
extern "C" void __stdcall EmptyArg_00934e60(int) {}
// FUNCTION: SpinTires.exe 0x009358b0 _EmptyArg_009358b0@4 size=3
extern "C" void __stdcall EmptyArg_009358b0(int) {}
// FUNCTION: SpinTires.exe 0x009364e0 _EmptyArg_009364e0@4 size=3
extern "C" void __stdcall EmptyArg_009364e0(int) {}
// FUNCTION: SpinTires.exe 0x00936ac0 _EmptyArg_00936ac0@4 size=3
extern "C" void __stdcall EmptyArg_00936ac0(int) {}

// ---------------------------------------------------------------------------
// Return zero: `xor eax, eax; ret` (6 sites) and `ret 8` variants.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00934e00 _Zero_00934e00 size=3
extern "C" int __cdecl Zero_00934e00() { return 0; }
// FUNCTION: SpinTires.exe 0x00934e10 _Zero_00934e10 size=3
extern "C" int __cdecl Zero_00934e10() { return 0; }
// FUNCTION: SpinTires.exe 0x00934e20 _Zero_00934e20 size=3
extern "C" int __cdecl Zero_00934e20() { return 0; }
// FUNCTION: SpinTires.exe 0x00934e30 _Zero_00934e30 size=3
extern "C" int __cdecl Zero_00934e30() { return 0; }
// FUNCTION: SpinTires.exe 0x00934e50 _Zero_00934e50 size=3
extern "C" int __cdecl Zero_00934e50() { return 0; }
// FUNCTION: SpinTires.exe 0x00936ab0 _Zero_00936ab0 size=3
extern "C" int __cdecl Zero_00936ab0() { return 0; }
// FUNCTION: SpinTires.exe 0x00934e40 _ZeroArg8_934e40@8 size=5
extern "C" int __stdcall ZeroArg8_934e40(int, int) { return 0; }
// FUNCTION: SpinTires.exe 0x00935890 _OneArg8_935890@8 size=8
extern "C" int __stdcall OneArg8_935890(int, int) { return 1; }

// ---------------------------------------------------------------------------
// Return the second cdecl argument: `mov eax, [esp+8]; ret` (11 sites).
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00925cb0 _Second_00925cb0 size=5
extern "C" int __cdecl Second_00925cb0(int, int b) { return b; }
// FUNCTION: SpinTires.exe 0x00925cc0 _Second_00925cc0 size=5
extern "C" int __cdecl Second_00925cc0(int, int b) { return b; }
// FUNCTION: SpinTires.exe 0x00925cd0 _Second_00925cd0 size=5
extern "C" int __cdecl Second_00925cd0(int, int b) { return b; }
// FUNCTION: SpinTires.exe 0x00925ce0 _Second_00925ce0 size=5
extern "C" int __cdecl Second_00925ce0(int, int b) { return b; }
// FUNCTION: SpinTires.exe 0x00925d10 _Second_00925d10 size=5
extern "C" int __cdecl Second_00925d10(int, int b) { return b; }
// FUNCTION: SpinTires.exe 0x00925d20 _Second_00925d20 size=5
extern "C" int __cdecl Second_00925d20(int, int b) { return b; }
// FUNCTION: SpinTires.exe 0x00925d30 _Second_00925d30 size=5
extern "C" int __cdecl Second_00925d30(int, int b) { return b; }
// FUNCTION: SpinTires.exe 0x00925d40 _Second_00925d40 size=5
extern "C" int __cdecl Second_00925d40(int, int b) { return b; }
// FUNCTION: SpinTires.exe 0x00925d60 _Second_00925d60 size=5
extern "C" int __cdecl Second_00925d60(int, int b) { return b; }
// FUNCTION: SpinTires.exe 0x00925d70 _Second_00925d70 size=5
extern "C" int __cdecl Second_00925d70(int, int b) { return b; }
// FUNCTION: SpinTires.exe 0x00925d80 _Second_00925d80 size=5
extern "C" int __cdecl Second_00925d80(int, int b) { return b; }

// ---------------------------------------------------------------------------
// Return a fixed data address: `mov eax, imm32; ret`.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00925da0 _Ptr_00925da0 size=6
extern "C" void* __cdecl Ptr_00925da0() { return (void*)0x00ccac4c; }
// FUNCTION: SpinTires.exe 0x00925db0 _Ptr_00925db0 size=6
extern "C" void* __cdecl Ptr_00925db0() { return (void*)0x00ccac7c; }
// FUNCTION: SpinTires.exe 0x00925e10 _Ptr_00925e10 size=6
extern "C" void* __cdecl Ptr_00925e10() { return (void*)0x00ccacac; }
// FUNCTION: SpinTires.exe 0x00925e70 _Ptr_00925e70 size=6
extern "C" void* __cdecl Ptr_00925e70() { return (void*)0x00ccacf4; }
// FUNCTION: SpinTires.exe 0x00925ed0 _Ptr_00925ed0 size=6
extern "C" void* __cdecl Ptr_00925ed0() { return (void*)0x00ccad3c; }
// FUNCTION: SpinTires.exe 0x009363e0 _Ptr_009363e0 size=6
extern "C" void* __cdecl Ptr_009363e0() { return (void*)0x00ccad3c; }
// FUNCTION: SpinTires.exe 0x00925f30 _Ptr_00925f30 size=6
extern "C" void* __cdecl Ptr_00925f30() { return (void*)0x00ccad84; }
// FUNCTION: SpinTires.exe 0x00936d10 _Ptr_00936d10 size=6
extern "C" void* __cdecl Ptr_00936d10() { return (void*)0x00ccad84; }
// FUNCTION: SpinTires.exe 0x00925f50 _Ptr_00925f50 size=6
extern "C" void* __cdecl Ptr_00925f50() { return (void*)0x00ccadcc; }
// FUNCTION: SpinTires.exe 0x00925fb0 _Ptr_00925fb0 size=6
extern "C" void* __cdecl Ptr_00925fb0() { return (void*)0x00ccae14; }
// FUNCTION: SpinTires.exe 0x00925fc0 _Ptr_00925fc0 size=6
extern "C" void* __cdecl Ptr_00925fc0() { return (void*)0x00ccae5c; }
// FUNCTION: SpinTires.exe 0x00925fe0 _Ptr_00925fe0 size=6
extern "C" void* __cdecl Ptr_00925fe0() { return (void*)0x00ccae8c; }
// FUNCTION: SpinTires.exe 0x00926000 _Ptr_00926000 size=6
extern "C" void* __cdecl Ptr_00926000() { return (void*)0x00ccaebc; }
// FUNCTION: SpinTires.exe 0x00926060 _Ptr_00926060 size=6
extern "C" void* __cdecl Ptr_00926060() { return (void*)0x00ccaeec; }
// FUNCTION: SpinTires.exe 0x00939640 _Ptr_00939640 size=6
extern "C" void* __cdecl Ptr_00939640() { return (void*)0x00ccaeec; }
// FUNCTION: SpinTires.exe 0x00926070 _Ptr_00926070 size=6
extern "C" void* __cdecl Ptr_00926070() { return (void*)0x00ccaf34; }
// FUNCTION: SpinTires.exe 0x00926080 _Ptr_00926080 size=6
extern "C" void* __cdecl Ptr_00926080() { return (void*)0x00ccaf64; }
// FUNCTION: SpinTires.exe 0x009260a0 _Ptr_009260a0 size=6
extern "C" void* __cdecl Ptr_009260a0() { return (void*)0x00ccaf94; }
// FUNCTION: SpinTires.exe 0x009260c0 _Ptr_009260c0 size=6
extern "C" void* __cdecl Ptr_009260c0() { return (void*)0x00ccafc4; }
// FUNCTION: SpinTires.exe 0x009260d0 _Ptr_009260d0 size=6
extern "C" void* __cdecl Ptr_009260d0() { return (void*)0x00ccaff4; }
// FUNCTION: SpinTires.exe 0x009260e0 _Ptr_009260e0 size=6
extern "C" void* __cdecl Ptr_009260e0() { return (void*)0x00ccb024; }
// FUNCTION: SpinTires.exe 0x00926100 _Ptr_00926100 size=6
extern "C" void* __cdecl Ptr_00926100() { return (void*)0x00ccb054; }
// FUNCTION: SpinTires.exe 0x00926110 _Ptr_00926110 size=6
extern "C" void* __cdecl Ptr_00926110() { return (void*)0x00ccb084; }
// FUNCTION: SpinTires.exe 0x00926120 _Ptr_00926120 size=6
extern "C" void* __cdecl Ptr_00926120() { return (void*)0x00ccb0b4; }

// ---------------------------------------------------------------------------
// Return `this`: `mov eax, ecx; ret` (12 sites).
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00926230 @RetThis_00926230@4 size=3
extern "C" void* __fastcall RetThis_00926230(void* self) { return self; }
// FUNCTION: SpinTires.exe 0x00926240 @RetThis_00926240@4 size=3
extern "C" void* __fastcall RetThis_00926240(void* self) { return self; }
// FUNCTION: SpinTires.exe 0x00926250 @RetThis_00926250@4 size=3
extern "C" void* __fastcall RetThis_00926250(void* self) { return self; }
// FUNCTION: SpinTires.exe 0x00926260 @RetThis_00926260@4 size=3
extern "C" void* __fastcall RetThis_00926260(void* self) { return self; }
// FUNCTION: SpinTires.exe 0x00926270 @RetThis_00926270@4 size=3
extern "C" void* __fastcall RetThis_00926270(void* self) { return self; }
// FUNCTION: SpinTires.exe 0x00926280 @RetThis_00926280@4 size=3
extern "C" void* __fastcall RetThis_00926280(void* self) { return self; }
// FUNCTION: SpinTires.exe 0x009263b0 @RetThis_009263b0@4 size=3
extern "C" void* __fastcall RetThis_009263b0(void* self) { return self; }
// FUNCTION: SpinTires.exe 0x00934b30 @RetThis_00934b30@4 size=3
extern "C" void* __fastcall RetThis_00934b30(void* self) { return self; }
// FUNCTION: SpinTires.exe 0x00934b40 @RetThis_00934b40@4 size=3
extern "C" void* __fastcall RetThis_00934b40(void* self) { return self; }
// FUNCTION: SpinTires.exe 0x00934e90 @RetThis_00934e90@4 size=3
extern "C" void* __fastcall RetThis_00934e90(void* self) { return self; }
// FUNCTION: SpinTires.exe 0x00938a20 @RetThis_00938a20@4 size=3
extern "C" void* __fastcall RetThis_00938a20(void* self) { return self; }
// FUNCTION: SpinTires.exe 0x00938d90 @RetThis_00938d90@4 size=3
extern "C" void* __fastcall RetThis_00938d90(void* self) { return self; }

// ---------------------------------------------------------------------------
// Return `this`, taking one stack argument: `mov eax, ecx; ret 4` (24 sites).
// A stack argument forces a callee-clean thiscall, i.e. a real member function.
// ---------------------------------------------------------------------------
struct FwdArg {
    FwdArg* F_00926290(int);
    FwdArg* F_009262a0(int);
    FwdArg* F_009262d0(int);
    FwdArg* F_009263f0(int);
    FwdArg* F_00926450(int);
    FwdArg* F_00926460(int);
    FwdArg* F_009264b0(int);
    FwdArg* F_00933fe0(int);
    FwdArg* F_009341a0(int);
    FwdArg* F_00934b50(int);
    FwdArg* F_00934b80(int);
    FwdArg* F_00934c00(int);
    FwdArg* F_00934ec0(int);
    FwdArg* F_00935ed0(int);
    FwdArg* F_00936040(int);
    FwdArg* F_009369c0(int);
    FwdArg* F_00936b10(int);
    FwdArg* F_00938480(int);
    FwdArg* F_00938490(int);
    FwdArg* F_009384a0(int);
    FwdArg* F_00938580(int);
    FwdArg* F_00938a50(int);
    FwdArg* F_00938a80(int);
    FwdArg* F_00938ab0(int);
};
// FUNCTION: SpinTires.exe 0x00926290 ?F_00926290@FwdArg@@QAEPAU1@H@Z size=5
FwdArg* FwdArg::F_00926290(int) { return this; }
// FUNCTION: SpinTires.exe 0x009262a0 ?F_009262a0@FwdArg@@QAEPAU1@H@Z size=5
FwdArg* FwdArg::F_009262a0(int) { return this; }
// FUNCTION: SpinTires.exe 0x009262d0 ?F_009262d0@FwdArg@@QAEPAU1@H@Z size=5
FwdArg* FwdArg::F_009262d0(int) { return this; }
// FUNCTION: SpinTires.exe 0x009263f0 ?F_009263f0@FwdArg@@QAEPAU1@H@Z size=5
FwdArg* FwdArg::F_009263f0(int) { return this; }
// FUNCTION: SpinTires.exe 0x00926450 ?F_00926450@FwdArg@@QAEPAU1@H@Z size=5
FwdArg* FwdArg::F_00926450(int) { return this; }
// FUNCTION: SpinTires.exe 0x00926460 ?F_00926460@FwdArg@@QAEPAU1@H@Z size=5
FwdArg* FwdArg::F_00926460(int) { return this; }
// FUNCTION: SpinTires.exe 0x009264b0 ?F_009264b0@FwdArg@@QAEPAU1@H@Z size=5
FwdArg* FwdArg::F_009264b0(int) { return this; }
// FUNCTION: SpinTires.exe 0x00933fe0 ?F_00933fe0@FwdArg@@QAEPAU1@H@Z size=5
FwdArg* FwdArg::F_00933fe0(int) { return this; }
// FUNCTION: SpinTires.exe 0x009341a0 ?F_009341a0@FwdArg@@QAEPAU1@H@Z size=5
FwdArg* FwdArg::F_009341a0(int) { return this; }
// FUNCTION: SpinTires.exe 0x00934b50 ?F_00934b50@FwdArg@@QAEPAU1@H@Z size=5
FwdArg* FwdArg::F_00934b50(int) { return this; }
// FUNCTION: SpinTires.exe 0x00934b80 ?F_00934b80@FwdArg@@QAEPAU1@H@Z size=5
FwdArg* FwdArg::F_00934b80(int) { return this; }
// FUNCTION: SpinTires.exe 0x00934c00 ?F_00934c00@FwdArg@@QAEPAU1@H@Z size=5
FwdArg* FwdArg::F_00934c00(int) { return this; }
// FUNCTION: SpinTires.exe 0x00934ec0 ?F_00934ec0@FwdArg@@QAEPAU1@H@Z size=5
FwdArg* FwdArg::F_00934ec0(int) { return this; }
// FUNCTION: SpinTires.exe 0x00935ed0 ?F_00935ed0@FwdArg@@QAEPAU1@H@Z size=5
FwdArg* FwdArg::F_00935ed0(int) { return this; }
// FUNCTION: SpinTires.exe 0x00936040 ?F_00936040@FwdArg@@QAEPAU1@H@Z size=5
FwdArg* FwdArg::F_00936040(int) { return this; }
// FUNCTION: SpinTires.exe 0x009369c0 ?F_009369c0@FwdArg@@QAEPAU1@H@Z size=5
FwdArg* FwdArg::F_009369c0(int) { return this; }
// FUNCTION: SpinTires.exe 0x00936b10 ?F_00936b10@FwdArg@@QAEPAU1@H@Z size=5
FwdArg* FwdArg::F_00936b10(int) { return this; }
// FUNCTION: SpinTires.exe 0x00938480 ?F_00938480@FwdArg@@QAEPAU1@H@Z size=5
FwdArg* FwdArg::F_00938480(int) { return this; }
// FUNCTION: SpinTires.exe 0x00938490 ?F_00938490@FwdArg@@QAEPAU1@H@Z size=5
FwdArg* FwdArg::F_00938490(int) { return this; }
// FUNCTION: SpinTires.exe 0x009384a0 ?F_009384a0@FwdArg@@QAEPAU1@H@Z size=5
FwdArg* FwdArg::F_009384a0(int) { return this; }
// FUNCTION: SpinTires.exe 0x00938580 ?F_00938580@FwdArg@@QAEPAU1@H@Z size=5
FwdArg* FwdArg::F_00938580(int) { return this; }
// FUNCTION: SpinTires.exe 0x00938a50 ?F_00938a50@FwdArg@@QAEPAU1@H@Z size=5
FwdArg* FwdArg::F_00938a50(int) { return this; }
// FUNCTION: SpinTires.exe 0x00938a80 ?F_00938a80@FwdArg@@QAEPAU1@H@Z size=5
FwdArg* FwdArg::F_00938a80(int) { return this; }
// FUNCTION: SpinTires.exe 0x00938ab0 ?F_00938ab0@FwdArg@@QAEPAU1@H@Z size=5
FwdArg* FwdArg::F_00938ab0(int) { return this; }

// ---------------------------------------------------------------------------
// Load the word at +0x00: `mov eax, [ecx]; ret` (21 sites).
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x0092c1b0 @Get0_0092c1b0@4 size=3
extern "C" int __fastcall Get0_0092c1b0(const void** self) { return (int)*self; }
// FUNCTION: SpinTires.exe 0x00933ff0 @Get0_00933ff0@4 size=3
extern "C" int __fastcall Get0_00933ff0(const void** self) { return (int)*self; }
// FUNCTION: SpinTires.exe 0x00934020 @Get0_00934020@4 size=3
extern "C" int __fastcall Get0_00934020(const void** self) { return (int)*self; }
// FUNCTION: SpinTires.exe 0x00934030 @Get0_00934030@4 size=3
extern "C" int __fastcall Get0_00934030(const void** self) { return (int)*self; }
// FUNCTION: SpinTires.exe 0x00934bf0 @Get0_00934bf0@4 size=3
extern "C" int __fastcall Get0_00934bf0(const void** self) { return (int)*self; }
// FUNCTION: SpinTires.exe 0x00934d00 @Get0_00934d00@4 size=3
extern "C" int __fastcall Get0_00934d00(const void** self) { return (int)*self; }
// FUNCTION: SpinTires.exe 0x009358d0 @Get0_009358d0@4 size=3
extern "C" int __fastcall Get0_009358d0(const void** self) { return (int)*self; }
// FUNCTION: SpinTires.exe 0x009358f0 @Get0_009358f0@4 size=3
extern "C" int __fastcall Get0_009358f0(const void** self) { return (int)*self; }
// FUNCTION: SpinTires.exe 0x00935900 @Get0_00935900@4 size=3
extern "C" int __fastcall Get0_00935900(const void** self) { return (int)*self; }
// FUNCTION: SpinTires.exe 0x00935910 @Get0_00935910@4 size=3
extern "C" int __fastcall Get0_00935910(const void** self) { return (int)*self; }
// FUNCTION: SpinTires.exe 0x00935a80 @Get0_00935a80@4 size=3
extern "C" int __fastcall Get0_00935a80(const void** self) { return (int)*self; }
// FUNCTION: SpinTires.exe 0x00935a90 @Get0_00935a90@4 size=3
extern "C" int __fastcall Get0_00935a90(const void** self) { return (int)*self; }
// FUNCTION: SpinTires.exe 0x00935f80 @Get0_00935f80@4 size=3
extern "C" int __fastcall Get0_00935f80(const void** self) { return (int)*self; }
// FUNCTION: SpinTires.exe 0x00936050 @Get0_00936050@4 size=3
extern "C" int __fastcall Get0_00936050(const void** self) { return (int)*self; }
// FUNCTION: SpinTires.exe 0x009384f0 @Get0_009384f0@4 size=3
extern "C" int __fastcall Get0_009384f0(const void** self) { return (int)*self; }
// FUNCTION: SpinTires.exe 0x00938560 @Get0_00938560@4 size=3
extern "C" int __fastcall Get0_00938560(const void** self) { return (int)*self; }
// FUNCTION: SpinTires.exe 0x009385f0 @Get0_009385f0@4 size=3
extern "C" int __fastcall Get0_009385f0(const void** self) { return (int)*self; }
// FUNCTION: SpinTires.exe 0x009386b0 @Get0_009386b0@4 size=3
extern "C" int __fastcall Get0_009386b0(const void** self) { return (int)*self; }
// FUNCTION: SpinTires.exe 0x00938ad0 @Get0_00938ad0@4 size=3
extern "C" int __fastcall Get0_00938ad0(const void** self) { return (int)*self; }
// FUNCTION: SpinTires.exe 0x0093f050 @Get0_0093f050@4 size=3
extern "C" int __fastcall Get0_0093f050(const void** self) { return (int)*self; }
// FUNCTION: SpinTires.exe 0x0093f590 @Get0_0093f590@4 size=3
extern "C" int __fastcall Get0_0093f590(const void** self) { return (int)*self; }

// ---------------------------------------------------------------------------
// Load the word at +0x04: `mov eax, [ecx+4]; ret` (13 sites).
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00924790 @Get4_00924790@4 size=4
extern "C" int __fastcall Get4_00924790(const char* self) { return *(const int*)(self + 4); }
// FUNCTION: SpinTires.exe 0x0092c120 @Get4_0092c120@4 size=4
extern "C" int __fastcall Get4_0092c120(const char* self) { return *(const int*)(self + 4); }
// FUNCTION: SpinTires.exe 0x0092c180 @Get4_0092c180@4 size=4
extern "C" int __fastcall Get4_0092c180(const char* self) { return *(const int*)(self + 4); }
// FUNCTION: SpinTires.exe 0x0092c1a0 @Get4_0092c1a0@4 size=4
extern "C" int __fastcall Get4_0092c1a0(const char* self) { return *(const int*)(self + 4); }
// FUNCTION: SpinTires.exe 0x00932880 @Get4_00932880@4 size=4
extern "C" int __fastcall Get4_00932880(const char* self) { return *(const int*)(self + 4); }
// FUNCTION: SpinTires.exe 0x009340e0 @Get4_009340e0@4 size=4
extern "C" int __fastcall Get4_009340e0(const char* self) { return *(const int*)(self + 4); }
// FUNCTION: SpinTires.exe 0x00934cb0 @Get4_00934cb0@4 size=4
extern "C" int __fastcall Get4_00934cb0(const char* self) { return *(const int*)(self + 4); }
// FUNCTION: SpinTires.exe 0x009358e0 @Get4_009358e0@4 size=4
extern "C" int __fastcall Get4_009358e0(const char* self) { return *(const int*)(self + 4); }
// FUNCTION: SpinTires.exe 0x00935f20 @Get4_00935f20@4 size=4
extern "C" int __fastcall Get4_00935f20(const char* self) { return *(const int*)(self + 4); }
// FUNCTION: SpinTires.exe 0x00936a20 @Get4_00936a20@4 size=4
extern "C" int __fastcall Get4_00936a20(const char* self) { return *(const int*)(self + 4); }
// FUNCTION: SpinTires.exe 0x00938550 @Get4_00938550@4 size=4
extern "C" int __fastcall Get4_00938550(const char* self) { return *(const int*)(self + 4); }
// FUNCTION: SpinTires.exe 0x00938680 @Get4_00938680@4 size=4
extern "C" int __fastcall Get4_00938680(const char* self) { return *(const int*)(self + 4); }
// FUNCTION: SpinTires.exe 0x00938880 @Get4_00938880@4 size=4
extern "C" int __fastcall Get4_00938880(const char* self) { return *(const int*)(self + 4); }

// ---------------------------------------------------------------------------
// Load the word at +0x0C: `mov eax, [ecx+0xC]; ret` (2 sites).
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00934140 @GetC_00934140@4 size=4
extern "C" int __fastcall GetC_00934140(const char* self) { return *(const int*)(self + 0x0C); }
// FUNCTION: SpinTires.exe 0x009364f0 @GetC_009364f0@4 size=4
extern "C" int __fastcall GetC_009364f0(const char* self) { return *(const int*)(self + 0x0C); }

// ---------------------------------------------------------------------------
// Load the unsigned byte at +0x00: `movzx eax, byte [ecx]; ret` (4 sites).
// Load the signed byte at +0x00: `movsx eax, byte [ecx]; ret` (3 sites).
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00936980 @GetByte_00936980@4 size=4
extern "C" unsigned __fastcall GetByte_00936980(const unsigned char* self) { return *self; }
// FUNCTION: SpinTires.exe 0x00936990 @GetByte_00936990@4 size=4
extern "C" unsigned __fastcall GetByte_00936990(const unsigned char* self) { return *self; }
// FUNCTION: SpinTires.exe 0x00937580 @GetByte_00937580@4 size=4
extern "C" unsigned __fastcall GetByte_00937580(const unsigned char* self) { return *self; }
// FUNCTION: SpinTires.exe 0x00938470 @GetByte_00938470@4 size=4
extern "C" unsigned __fastcall GetByte_00938470(const unsigned char* self) { return *self; }
// FUNCTION: SpinTires.exe 0x00939920 @GetSByte_00939920@4 size=4
extern "C" int __fastcall GetSByte_00939920(const signed char* self) { return *self; }
// FUNCTION: SpinTires.exe 0x00939950 @GetSByte_00939950@4 size=4
extern "C" int __fastcall GetSByte_00939950(const signed char* self) { return *self; }
// FUNCTION: SpinTires.exe 0x00939980 @GetSByte_00939980@4 size=4
extern "C" int __fastcall GetSByte_00939980(const signed char* self) { return *self; }

// ---------------------------------------------------------------------------
// Load the signed byte at +0x1A / +0x1B.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00939860 @GetSByte1A_00939860@4 size=5
extern "C" int __fastcall GetSByte1A_00939860(const char* self) { return *(const signed char*)(self + 0x1A); }
// FUNCTION: SpinTires.exe 0x00939880 @GetSByte1B_00939880@4 size=5
extern "C" int __fastcall GetSByte1B_00939880(const char* self) { return *(const signed char*)(self + 0x1B); }

// ---------------------------------------------------------------------------
// Masked word getters: `mov eax, [ecx+N]; and eax, -2; ret`.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00935cb0 @GetMask8_00935cb0@4 size=7
extern "C" unsigned __fastcall GetMask8_00935cb0(const char* self) { return *(const unsigned*)(self + 0x8) & ~1u; }
// FUNCTION: SpinTires.exe 0x00939850 @GetMask8_00939850@4 size=7
extern "C" unsigned __fastcall GetMask8_00939850(const char* self) { return *(const unsigned*)(self + 0x8) & ~1u; }
// FUNCTION: SpinTires.exe 0x00935a70 @GetMask64_00935a70@4 size=7
extern "C" unsigned __fastcall GetMask64_00935a70(const char* self) { return *(const unsigned*)(self + 0x64) & ~1u; }
// FUNCTION: SpinTires.exe 0x00936d30 @GetMask2C_00936d30@4 size=7
extern "C" unsigned __fastcall GetMask2C_00936d30(const char* self) { return *(const unsigned*)(self + 0x2C) & ~1u; }

// ---------------------------------------------------------------------------
// Address-of getter: `lea eax, [ecx+0x38]; ret`.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00935880 @Addr38_935880@4 size=4
extern "C" void* __fastcall Addr38_935880(char* self) { return self + 0x38; }

// ---------------------------------------------------------------------------
// Chained pointer loads at +0x50 then +0x20/+0x2C/+0x38.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00935a40 @Chain50_20_00935a40@4 size=7
extern "C" int __fastcall Chain50_20_00935a40(const char* self) { return *(const int*)(*(const char**)(self + 0x50) + 0x20); }
// FUNCTION: SpinTires.exe 0x00935a50 @Chain50_2C_00935a50@4 size=7
extern "C" int __fastcall Chain50_2C_00935a50(const char* self) { return *(const int*)(*(const char**)(self + 0x50) + 0x2C); }
// FUNCTION: SpinTires.exe 0x00935a60 @Chain50_38_00935a60@4 size=7
extern "C" int __fastcall Chain50_38_00935a60(const char* self) { return *(const int*)(*(const char**)(self + 0x50) + 0x38); }

// ---------------------------------------------------------------------------
// Wide-offset word getters.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00937700 @Get1A0_00937700@4 size=7
extern "C" int __fastcall Get1A0_00937700(const char* self) { return *(const int*)(self + 0x1A0); }
// FUNCTION: SpinTires.exe 0x00939630 @Get134_00939630@4 size=7
extern "C" int __fastcall Get134_00939630(const char* self) { return *(const int*)(self + 0x134); }
// FUNCTION: SpinTires.exe 0x00935ad0 @Get54_00935ad0@4 size=4
extern "C" int __fastcall Get54_00935ad0(const char* self) { return *(const int*)(self + 0x54); }
// FUNCTION: SpinTires.exe 0x00935cc0 @Get10_00935cc0@4 size=4
extern "C" int __fastcall Get10_00935cc0(const char* self) { return *(const int*)(self + 0x10); }
// FUNCTION: SpinTires.exe 0x00939810 @Get1C_00939810@4 size=4
extern "C" int __fastcall Get1C_00939810(const char* self) { return *(const int*)(self + 0x1C); }

// ---------------------------------------------------------------------------
// Store -1 into the first word: `mov dword [ecx], -1; ret`.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00926680 @SetM1_926680@4 size=7
extern "C" void __fastcall SetM1_926680(int* self) { *self = -1; }

// ---------------------------------------------------------------------------
// Virtual dispatch through the first table slot with a constant argument.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00925de0 _CallVirt_00925de0 size=13
extern "C" void __cdecl CallVirt_00925de0(void* p) { ((void (__thiscall*)(void*, int))((*(void***)p)[0]))(p, 0); }
// FUNCTION: SpinTires.exe 0x00925e40 _CallVirt_00925e40 size=13
extern "C" void __cdecl CallVirt_00925e40(void* p) { ((void (__thiscall*)(void*, int))((*(void***)p)[0]))(p, 0); }
// FUNCTION: SpinTires.exe 0x00925ea0 _CallVirt_00925ea0 size=13
extern "C" void __cdecl CallVirt_00925ea0(void* p) { ((void (__thiscall*)(void*, int))((*(void***)p)[0]))(p, 0); }
// FUNCTION: SpinTires.exe 0x00925f00 _CallVirt_00925f00 size=13
extern "C" void __cdecl CallVirt_00925f00(void* p) { ((void (__thiscall*)(void*, int))((*(void***)p)[0]))(p, 0); }
// FUNCTION: SpinTires.exe 0x00925f40 _CallVirt_00925f40 size=13
extern "C" void __cdecl CallVirt_00925f40(void* p) { ((void (__thiscall*)(void*, int))((*(void***)p)[0]))(p, 0); }
// FUNCTION: SpinTires.exe 0x00925f80 _CallVirt_00925f80 size=13
extern "C" void __cdecl CallVirt_00925f80(void* p) { ((void (__thiscall*)(void*, int))((*(void***)p)[0]))(p, 0); }
// FUNCTION: SpinTires.exe 0x00926030 _CallVirt_00926030 size=13
extern "C" void __cdecl CallVirt_00926030(void* p) { ((void (__thiscall*)(void*, int))((*(void***)p)[0]))(p, 0); }

// ---------------------------------------------------------------------------
// Coverage-pass residue (same semantics, different code selection).
//
//   0x0092cf10 / 0x0092cfd0 (66B) and 0x0092cdf0 (63B): element size 48. The
//       target expands it as `lea (eax,eax,2)` + four `add eax,eax`; writing
//       `* 48` (or any constant factorisation) makes MSVC emit
//       `lea (eax,eax,2)` + `shl eax,4` instead.
//   0x009350a0 / 0x009376a0 / 0x00938d60 (34B): target loads the vtable slot
//       (`mov eax,[edx+4]`) before the argument (`mov esi,[esp+8]`); every
//       source order tried loads the argument first.
//   0x0092c6f0 family (18B, 3 sites): target scales the second argument with
//       `shl edx,2`; `b * 4` and `b << 2` both emit two `add edx,edx`.
//   0x00934120 family (22B, 2 sites): target keeps the argument in edx and the
//       vtable slot in eax, the mirror image of the base.
// ---------------------------------------------------------------------------

// --- W30A twin harvest ---
extern "C" void FUN_00595590(void);
extern "C" void FUN_007923c0(void);
// FUNCTION: SpinTires.exe 0x009267d0 _w30_sqrt_009267d0 size=18
// RELOC: 0x5 REL32 __CIsqrt
extern "C" float __cdecl w30_sqrt_009267d0(float x) { return sqrt(x); }
// FUNCTION: SpinTires.exe 0x009267f0 _w30_sqrt_009267f0 size=30
// RELOC: 0x5 REL32 __CIsqrt
extern "C" float __cdecl w30_sqrt_009267f0(float x) { return 1.0f / sqrt(x); }
// FUNCTION: SpinTires.exe 0x0092d8d0 _w30_sqrt_0092d8d0 size=18
// RELOC: 0x5 REL32 __CIsqrt
extern "C" float __cdecl w30_sqrt_0092d8d0(float x) { return sqrt(x); }
// FUNCTION: SpinTires.exe 0x0092d8f0 _w30_sqrt_0092d8f0 size=30
// RELOC: 0x5 REL32 __CIsqrt
extern "C" float __cdecl w30_sqrt_0092d8f0(float x) { return 1.0f / sqrt(x); }
// FUNCTION: SpinTires.exe 0x00934d10 _FUN_00934d10 size=5
// RELOC: 0x1 REL32 _FUN_00595590
extern "C" void FUN_00934d10(void) { FUN_00595590(); }
// FUNCTION: SpinTires.exe 0x0093ac70 _w30_sqrt_0093ac70 size=18
// RELOC: 0x5 REL32 __CIsqrt
extern "C" float __cdecl w30_sqrt_0093ac70(float x) { return sqrt(x); }
// FUNCTION: SpinTires.exe 0x0093ac90 _w30_sqrt_0093ac90 size=30
// RELOC: 0x5 REL32 __CIsqrt
extern "C" float __cdecl w30_sqrt_0093ac90(float x) { return 1.0f / sqrt(x); }

// --- W30B twin harvest ---
extern "C" u32 g_W30_AJ_TlsIdx;
namespace exe_aj { struct TlsHeap { u8 m_pad00[8]; s32 m_limit; u32 m_bump; u32 m_end; u32 m_last; void Shrink(void*, u32); }; DECOMP_OFFSET_ASSERT(TlsHeap, m_bump, 0x0c); DECOMP_OFFSET_ASSERT(TlsHeap, m_last, 0x14); }

extern "C" u32 g_W30_Q_TlsIdx;
struct W30QTls2 { u8 m_pad[8]; u32 m_limit; u32 m_cur; u8 m_pad2[4]; u32 m_14; };
DECOMP_OFFSET_ASSERT(W30QTls2, m_cur, 0x0c);
DECOMP_OFFSET_ASSERT(W30QTls2, m_14, 0x14);
struct W30QHelper { void Alloc(void* p, u32 sz); };

extern "C" void __cdecl FUN_0092c2d0(void*, int, int, void*);

extern "C" void __cdecl FUN_0092c420(void*, int, int, void*);

extern "C" void __cdecl FUN_009386f0(void*, int, int, void*);

extern "C" void __cdecl FUN_00939df0(void*, int, int, void*);

extern "C" void __cdecl FUN_0093f270(void*, int, int, void*);


// Shared TLS / global-vector helpers (verified layout, SpinTires.exe).
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern "C" u32 g_W30_TlsIdx;
extern "C" u8 g_W30_GlobAlloc[];
namespace w30_a {
struct TlsVtable28;
struct TlsObj28 {
    TlsVtable28* m_vt;
    void* Set(short arg);
    void Notify(void* p, u16 w);
};
struct TlsVtable28 {
    u8 m_pad00[4];
    void* (__thiscall TlsObj28::*m_set)(short);
    void (__thiscall TlsObj28::*m_notify)(void*, u16);
};
DECOMP_OFFSET_ASSERT(TlsVtable28, m_set, 0x04);
DECOMP_OFFSET_ASSERT(TlsVtable28, m_notify, 0x08);
struct TlsContext28 { u8 m_pad00[0x2c]; TlsObj28* m_obj; };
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
struct GlobVec28 { u8* m_first; int m_count; u32 m_cap; };
DECOMP_OFFSET_ASSERT(GlobVec28, m_count, 0x04);
DECOMP_OFFSET_ASSERT(GlobVec28, m_cap, 0x08);
inline void NotifyTls28(void* p) {
    TlsContext28* ctx = (TlsContext28*)TlsGetValue(g_W30_TlsIdx);
    TlsObj28* obj = ctx->m_obj;
    (obj->*obj->m_vt->m_notify)(p, *(u16*)((char*)p + 4));
}
inline void SetTls28(u32 p) {
    TlsBlock4* b = (TlsBlock4*)TlsGetValue(g_W30_TlsIdx);
    u8* r = b->m_holder->m_vt->slot1(p);
    *(u16*)(r + 4) = (u16)p;
}
inline void ReleaseGlob4(GlobVec28* v) {
    v->m_count = 0;
    u32 cap = v->m_cap;
    if ((cap & 0x80000000u) == 0) {
        ((GlobalAlloc28*)g_W30_GlobAlloc)->Free(v->m_first, (cap & 0x3fffffffu) * 4);
    }
    v->m_first = 0;
    v->m_cap = 0x80000000u;
}
} // namespace w30_a
// FUNCTION: SpinTires.exe 0x009350a0 _FUN_009350a0 size=34
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_009350a0(u32 p) { w30_a::SetTls28(p); }
// FUNCTION: SpinTires.exe 0x009376a0 _FUN_009376a0 size=34
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_009376a0(u32 p) { w30_a::SetTls28(p); }
// FUNCTION: SpinTires.exe 0x00938d60 _FUN_00938d60 size=34
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_00938d60(u32 p) { w30_a::SetTls28(p); }
// FUNCTION: SpinTires.exe 0x0092ca10 _FUN_0092ca10 size=32
// RELOC: 0x18 REL32 _FUN_0092c2d0
extern "C" void __cdecl FUN_0092ca10(void* a, int n, void* c) {
    if (n > 1) FUN_0092c2d0(a, 0, n - 1, c);
}
// FUNCTION: SpinTires.exe 0x0092ca30 _FUN_0092ca30 size=32
// RELOC: 0x18 REL32 _FUN_0092c420
extern "C" void __cdecl FUN_0092ca30(void* a, int n, void* c) {
    if (n > 1) FUN_0092c420(a, 0, n - 1, c);
}
// FUNCTION: SpinTires.exe 0x00934fa0 _FUN_00934fa0 size=70
// RELOC: 0x1 DIR32 _g_W30_Q_TlsIdx
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
// RELOC: 0x41 REL32 ?Alloc@TlsAllocHelper@exe_q@@QAEXPAXI@Z
extern "C" void __cdecl FUN_00934fa0(void* p, u32 n) {
    W30QTls2* b = (W30QTls2*)TlsGetValue(g_W30_Q_TlsIdx);
    u32 sz = (n * 4 + 0x7f) & 0xffffff80u;
    u32 asz = (sz + 0xf) & 0xfffffff0u;
    if ((int)sz > (int)b->m_limit || (u32)((char*)p + asz) != b->m_cur || b->m_14 == (u32)p) {
        ((W30QHelper*)b)->Alloc(p, asz);
        return;
    }
    b->m_cur = (u32)p;
}
// FUNCTION: SpinTires.exe 0x00938b10 _FUN_00938b10 size=32
// RELOC: 0x18 REL32 _FUN_009386f0
extern "C" void __cdecl FUN_00938b10(void* a, int n, void* c) {
    if (n > 1) FUN_009386f0(a, 0, n - 1, c);
}
// FUNCTION: SpinTires.exe 0x00939f00 _FUN_00939f00 size=32
// RELOC: 0x18 REL32 _FUN_00939df0
extern "C" void __cdecl FUN_00939f00(void* a, int n, void* c) {
    if (n > 1) FUN_00939df0(a, 0, n - 1, c);
}
// FUNCTION: SpinTires.exe 0x0093f1d0 _FUN_0093f1d0 size=69
// RELOC: 0x1 DIR32 _g_W30_AJ_TlsIdx
// RELOC: 0x40 REL32 ?Shrink@TlsHeap@exe_aj@@QAEXPAXI@Z
extern "C" void __cdecl FUN_0093f1d0(void* p, int count) {
    exe_aj::TlsHeap* h = (exe_aj::TlsHeap*) TlsGetValue(g_W30_AJ_TlsIdx);
    u32 n = (count * 16 + 0x7f) & ~0x7f;
    u32 a = (n + 0xf) & ~0xf;
    if ((s32) n > h->m_limit || (u32) p + a != h->m_bump || h->m_last == (u32) p) {
        h->Shrink(p, a);
        return;
    }
    h->m_bump = (u32) p;
}
// FUNCTION: SpinTires.exe 0x0093f3d0 _FUN_0093f3d0 size=32
// RELOC: 0x18 REL32 _FUN_0093f270
extern "C" void __cdecl FUN_0093f3d0(void* a, int n, void* c) {
    if (n > 1) FUN_0093f270(a, 0, n - 1, c);
}

// --- W30C twin harvest ---

#include "exe/exe_o.h"
#include "exe/exe_r.h"
#include "exe/exe_s.h"
#include "exe/exe_al.h"
#include <string.h>

extern "C" u32 g_exe_r_alloc[];
namespace exe_o {
extern "C" void __stdcall FUN_005bf2e0(void*);
extern "C" void __fastcall FUN_00595340(void*);
extern "C" void __fastcall FUN_005953e0(void*);
extern "C" void __fastcall FUN_00595ad0(void*, int);
extern "C" void __fastcall FUN_00595ae0(void*, int);
struct ReleaseTail { void Method(); };
template <int Tag> struct GlobalRelease {
    void Go() {
        FUN_005bf2e0((void*)0x00c9d034);
        ((ReleaseTail*)this)->Method();
    }
};
template <int Tag> struct RefSlot {
    void* m_ptr;   // +0x00
    void Assign(void* p) {
        if (p) FUN_00595340(p);
        if (m_ptr) FUN_005953e0(m_ptr);
        m_ptr = p;
    }
};
template <int Tag> void __cdecl ClearPtrArray(void** data, int size) {
    for (int i = size - 1; i >= 0; --i) {
        void* p = data[i];
        if (p) {
            FUN_005953e0(p);
        }
        data[i] = 0;
    }
}
template <int Tag, int Scale> void TailSlot<Tag, Scale>::Go(void* p, u32 count) {
    void (__thiscall* dealloc)(void*, void*, u32) = m_vt->m_dealloc;
    dealloc(this, p, count * Scale);
}
template <int Tag, int Scale> void TailSlot1<Tag, Scale>::Go(void* p, u32 count) {
    void (__thiscall* dealloc)(void*, void*, u32) = m_vt->m_dealloc;
    dealloc(this, p, count * Scale);
}
template <int Tag> void PtrVecT<Tag>::Clear() {
    void** data = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        void* p = data[i];
        if (p) {
            FUN_005953e0(p);
        }
        data[i] = 0;
    }
    m_size = 0;
}
} // namespace exe_o
namespace exe_r {
template<int ELEM, int TAG> void RelVec<ELEM, TAG>::Release() {
    m_count = 0;
    u32 cap = m_cap;
    if ((cap & 0x80000000u) == 0) {
        ((Alloc2*)g_exe_r_alloc)->Deallocate(m_first, (cap & 0x3fffffffu) * ELEM);
    }
    m_first = 0;
    m_cap = 0x80000000u;
}
template<int ELEM, int TAG> u32* MakeRoomAlloc<ELEM, TAG>::MakeRoom(void* alloc) {
    if (m_count == (m_cap & 0x3fffffffu)) {
        FUN_00597460(alloc, this, ELEM);
    }
    u32& n = m_count;
    u32* p = m_first + n * (ELEM / 4);
    ++n;
    return p;
}
template<int ELEM, int TAG> void PushCopyAlloc<ELEM, TAG>::Push(void* alloc, const u32* src) {
    if (m_count == (m_cap & 0x3fffffffu)) {
        FUN_00597460(alloc, this, ELEM);
    }
    u32* dst = m_first + m_count * (ELEM / 4);
    if (dst != 0) {
        memcpy(dst, src, ELEM);
    }
    ++m_count;
}
template<int ELEM, int TAG> void PushCopyGlobal<ELEM, TAG>::Push(const u32* src) {
    if (m_count == (m_cap & 0x3fffffffu)) {
        FUN_00597460(g_exe_r_alloc, this, ELEM);
    }
    u32* dst = m_first + m_count * (ELEM / 4);
    if (dst != 0) {
        memcpy(dst, src, ELEM);
    }
    ++m_count;
}
template<int ELEM, int TAG> void Push2Alloc<ELEM, TAG>::Push(void* alloc, const u32* src) {
    if (m_count == (m_cap & 0x3fffffffu)) {
        FUN_00597460(alloc, this, ELEM);
    }
    u32* dst = m_first + m_count * (ELEM / 4);
    if (dst != 0) {
        dst[0] = src[0];
        dst[1] = src[1];
    }
    ++m_count;
}
template<int ELEM, int TAG> int ReserveExact<ELEM, TAG>::Reserve(int n) {
    int cap = m_cap & 0x3fffffff;
    if (cap < n) {
        return FUN_005973d0(g_exe_r_alloc, this, n, ELEM);
    }
    return 0;
}
template<int OFF, int WHICH, int TAG> u32* PoolGet<OFF, WHICH, TAG>::Get() {
    u32* holder = m_ptr;
    if (holder == 0 || ((u32*)((u8*)holder + OFF))[0] == 0) {
        holder = (u32*)PoolSource<WHICH>::Get();
    }
    if (holder != 0) {
        u32** link = (u32**)((u8*)holder + OFF);
        u32* node = *link;
        *link = (u32*)node[0];
        ((u32**)node)[(0x20 + (OFF - 0x600) / 0x20) / 4] = holder;
        ++*((s32*)((u8*)holder + OFF + 0xC));
        return node;
    }
    return 0;
}
} // namespace exe_r
// FUNCTION: SpinTires.exe 0x0092c6f0 ?Go@?$TailSlot1@$0JCMGPA@$0BA@@exe_o@@QAEXPAXI@Z size=18
template struct exe_o::TailSlot1<9619184, 16>;
// FUNCTION: SpinTires.exe 0x0092c710 ?Go@?$TailSlot1@$0JCMHBA@$0BA@@exe_o@@QAEXPAXI@Z size=18
template struct exe_o::TailSlot1<9619216, 16>;
// FUNCTION: SpinTires.exe 0x00934120 ?Go@?$TailSlot1@$0JDEBCA@$0M@@exe_o@@QAEXPAXI@Z size=22
template struct exe_o::TailSlot1<9650464, 12>;
// FUNCTION: SpinTires.exe 0x009389a0 ?Go@?$TailSlot1@$0JDIJKA@$0M@@exe_o@@QAEXPAXI@Z size=22
template struct exe_o::TailSlot1<9669024, 12>;
// FUNCTION: SpinTires.exe 0x00939a30 ?Go@?$TailCall@$0JDJKDA@@exe_o@@QAEXXZ size=5
template struct exe_o::TailCall<9673264>;
// FUNCTION: SpinTires.exe 0x0093f080 ?Go@?$TailSlot1@$0JDPAIA@$0BA@@exe_o@@QAEXPAXI@Z size=18
template struct exe_o::TailSlot1<9695360, 16>;
// FUNCTION: SpinTires.exe 0x00920280 ?Get@?$PoolGet@$0GAA@$01$0JCACIA@@exe_r@@QAEPAIXZ size=53
// RELOC: 0x10 REL32 _FUN_006183a0
template struct exe_r::PoolGet<0x600, 2, 9568896>;
// FUNCTION: SpinTires.exe 0x00925970 ?Push@?$PushCopyAlloc@$0CA@$0JCFJHA@@exe_r@@QAEXPAXPBI@Z size=64
// RELOC: 0x1a REL32 _FUN_00597460
template struct exe_r::PushCopyAlloc<0x20, 9591152>;
// FUNCTION: SpinTires.exe 0x009259b0 ?Push@?$Push2Alloc@$07$0JCFJLA@@exe_r@@QAEXPAXPBI@Z size=65
// RELOC: 0x19 REL32 _FUN_00597460
template struct exe_r::Push2Alloc<8, 9591216>;
// FUNCTION: SpinTires.exe 0x00925a00 ?Push@?$PushCopyAlloc@$0CA@$0JCFKAA@@exe_r@@QAEXPAXPBI@Z size=64
// RELOC: 0x1a REL32 _FUN_00597460
template struct exe_r::PushCopyAlloc<0x20, 9591296>;
// FUNCTION: SpinTires.exe 0x00925ac0 ?Push@?$PushCopyGlobal@$0CA@$0JCFKMA@@exe_r@@QAEXPBI@Z size=64
// RELOC: 0x15 DIR32 _g_exe_r_alloc
// RELOC: 0x1a REL32 _FUN_00597460
template struct exe_r::PushCopyGlobal<0x20, 9591488>;
// FUNCTION: SpinTires.exe 0x00925b50 ?Push@?$PushCopyGlobal@$0CA@$0JCFLFA@@exe_r@@QAEXPBI@Z size=64
// RELOC: 0x15 DIR32 _g_exe_r_alloc
// RELOC: 0x1a REL32 _FUN_00597460
template struct exe_r::PushCopyGlobal<0x20, 9591632>;
// FUNCTION: SpinTires.exe 0x009262b0 ?Clear@?$PtrHolderT@$0JCGCLA@@exe_o@@QAEXXZ size=22
template struct exe_o::PtrHolderT<9593520>;
// FUNCTION: SpinTires.exe 0x00926400 ?Clear@?$PtrHolderT@$0JCGEAA@@exe_o@@QAEXXZ size=22
template struct exe_o::PtrHolderT<9593856>;
// FUNCTION: SpinTires.exe 0x009343f0 ?Reserve@?$ReserveExact@$03$0JDEDPA@@exe_r@@QAEHH@Z size=42
// RELOC: 0x16 DIR32 _g_exe_r_alloc
// RELOC: 0x1b REL32 _FUN_005973d0
template struct exe_r::ReserveExact<4, 9651184>;
// FUNCTION: SpinTires.exe 0x00934ba0 ?Clear@?$PtrHolderT@$0JDELKA@@exe_o@@QAEXXZ size=22
template struct exe_o::PtrHolderT<9653152>;
// FUNCTION: SpinTires.exe 0x00934bc0 ?Assign@?$RefSlot@$0JDELMA@@exe_o@@QAEXPAX@Z size=37
// RELOC: 0xf REL32 @FUN_00595340@4
// RELOC: 0x1a REL32 @FUN_005953e0@4
template struct exe_o::RefSlot<9653184>;
// FUNCTION: SpinTires.exe 0x00934c20 ?Clear@?$PtrHolderT@$0JDEMCA@@exe_o@@QAEXXZ size=22
template struct exe_o::PtrHolderT<9653280>;
// FUNCTION: SpinTires.exe 0x00934c40 ?Assign@?$RefSlot@$0JDEMEA@@exe_o@@QAEXPAX@Z size=37
// RELOC: 0xf REL32 @FUN_00595340@4
// RELOC: 0x1a REL32 @FUN_005953e0@4
template struct exe_o::RefSlot<9653312>;
// FUNCTION: SpinTires.exe 0x00935ca0 ?Go@?$TailAdjust@$0JDFMKA@$07@exe_o@@QAEXXZ size=8
template struct exe_o::TailAdjust<9657504, 0x8>;
// FUNCTION: SpinTires.exe 0x00935f50 ?Clear@?$PtrHolderT@$0JDFPFA@@exe_o@@QAEXXZ size=22
template struct exe_o::PtrHolderT<9658192>;
// FUNCTION: SpinTires.exe 0x00936250 ?Clear@?$PtrVecT@$0JDGCFA@@exe_o@@QAEXXZ size=52
template struct exe_o::PtrVecT<9658960>;
// FUNCTION: SpinTires.exe 0x009384c0 ?Assign@?$RefSlot@$0JDIEMA@@exe_o@@QAEXPAX@Z size=37
// RELOC: 0xf REL32 @FUN_00595340@4
// RELOC: 0x1a REL32 @FUN_005953e0@4
template struct exe_o::RefSlot<9667776>;
// FUNCTION: SpinTires.exe 0x009385a0 ?Clear@?$PtrHolderT@$0JDIFKA@@exe_o@@QAEXXZ size=22
template struct exe_o::PtrHolderT<9668000>;
// FUNCTION: SpinTires.exe 0x009385c0 ?Assign@?$RefSlot@$0JDIFMA@@exe_o@@QAEXPAX@Z size=37
// RELOC: 0xf REL32 @FUN_00595340@4
// RELOC: 0x1a REL32 @FUN_005953e0@4
template struct exe_o::RefSlot<9668032>;
// FUNCTION: SpinTires.exe 0x009397e0 ?Go@?$TailAdjust@$0JDJHOA@$07@exe_o@@QAEXXZ size=8
template struct exe_o::TailAdjust<9672672, 0x8>;

// --- W30D twin harvest ---
extern "C" void __fastcall FUN_00936420(void*);
extern "C" void __fastcall FUN_009368a0(void*);
extern "C" void __fastcall FUN_00939680(void*);

#include "decomp_macros.h"
extern "C" int __cdecl FUN_005973d0(void* alloc, void* vec, u32 cap, u32 elemSize);
extern "C" void __fastcall FUN_00595340(void* p);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern "C" u32 g_W30_TlsIdx_00CBA834;
namespace w30m {
struct TlsAllocVtbl {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Free(void* p, u32 size);
};
struct TlsBlockHeader { u8 m_pad00[0x2c]; TlsAllocVtbl* m_heap; };
DECOMP_OFFSET_ASSERT(TlsBlockHeader, m_heap, 0x2c);
struct TlsBlock { u32 m_word0; u16 m_size; };
DECOMP_OFFSET_ASSERT(TlsBlock, m_size, 0x04);
struct DeallocVtblThis {
    void* m_slot0; void* m_slot1; void* m_slot2; void* m_slot3;
    void (__thiscall *m_dealloc)(void* self, void* p, u32 bytes);
};
DECOMP_OFFSET_ASSERT(DeallocVtblThis, m_dealloc, 0x10);

template <int Id, int ElemSize> struct GrowVec {
    void* m_data; s32 m_size; u32 m_cap;
    int Grow(void* alloc, int desired) {
        int cap = (int)(m_cap & 0x3fffffffu);
        if (cap < desired) {
            int next = cap * 2;
            if (desired >= next) next = desired;
            return FUN_005973d0(alloc, this, next, ElemSize);
        }
        return 0;
    }
};
template <int Id, int Alloc, int ElemSize> struct ResizeVec {
    void* m_data; s32 m_size; u32 m_cap;
    void Resize(int newSize) {
        int cap = (int)(m_cap & 0x3fffffffu);
        if (cap < newSize) {
            int next = cap * 2;
            if (newSize >= next) next = newSize;
            FUN_005973d0((void*)Alloc, this, next, ElemSize);
        }
        m_size = newSize;
    }
};
template <int Id, int ElemSize> struct ResizeWithVec {
    void* m_data; s32 m_size; u32 m_cap;
    void ResizeWith(void* alloc, int newSize) {
        int cap = (int)(m_cap & 0x3fffffffu);
        if (cap < newSize) {
            int next = cap * 2;
            if (newSize >= next) next = newSize;
            FUN_005973d0(alloc, this, next, ElemSize);
        }
        m_size = newSize;
    }
};
template <int Id, int ElemSize> struct EnsureVec {
    void* m_data; s32 m_size; u32 m_cap;
    int Ensure(void* alloc, int desired) {
        int cap = (int)(m_cap & 0x3fffffffu);
        if (cap < desired) return FUN_005973d0(alloc, this, desired, ElemSize);
        return 0;
    }
    int EnsureGlobal(int desired) {
        int cap = (int)(m_cap & 0x3fffffffu);
        if (cap < desired) return FUN_005973d0((void*)0x00c9d034, this, desired, ElemSize);
        return 0;
    }
};
template <int Id> struct AssignPtr {
    void* m_p;
    void* Assign(void* p) {
        if (p) FUN_00595340(p);
        m_p = p;
        return this;
    }
};
template <int Id, int Scale> struct TaggedBufVec {
    void* m_data; s32 m_size; u32 m_cap;
    void ReleaseWithAlloc(void* alloc) {
        u32 cap = m_cap;
        m_size = 0;
        if ((cap & 0x80000000u) == 0) {
            DeallocVtblThis* vt = *(DeallocVtblThis**)alloc;
            void (__thiscall* dealloc)(void*, void*, u32) = vt->m_dealloc;
            dealloc(alloc, m_data, (cap & 0x3fffffffu) * Scale);
        }
        m_data = 0;
        m_cap = 0x80000000u;
    }
};
template <int Id> void __cdecl CopyPtrN(void* dst, int count, const void* src) {
    if (count > 0) {
        for (int i = count; i != 0; --i) {
            if (dst) {
                void* p = *(void* const*)src;
                if (p) FUN_00595340(p);
                *(void**)dst = *(void* const*)src;
            }
            dst = (u8*)dst + 4;
        }
    }
}
template <int Id> struct FlagCtor {
    u32 m_word0;
    u16 m_size;    // +0x04
    void* Construct(bool freeBlock);
};
DECOMP_OFFSET_ASSERT(FlagCtor<0>, m_size, 0x04);
} // namespace w30m
// FUNCTION: SpinTires.exe 0x009364a0 ?Construct@?$FlagCtor@$0JDGEKA@@w30m@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_00936420@4
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
template <> void* w30m::FlagCtor<9659552>::Construct(bool freeBlock) {
    FUN_00936420(this);
    if (freeBlock & 1) {
        w30m::TlsBlockHeader* tb = (w30m::TlsBlockHeader*)TlsGetValue(*(unsigned long*)0x00cba834);
        tb->m_heap->Free(this, m_size);
    }
    return this;
}
// FUNCTION: SpinTires.exe 0x00936d70 ?Construct@?$FlagCtor@$0JDGNHA@@w30m@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_009368a0@4
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
template <> void* w30m::FlagCtor<9661808>::Construct(bool freeBlock) {
    FUN_009368a0(this);
    if (freeBlock & 1) {
        w30m::TlsBlockHeader* tb = (w30m::TlsBlockHeader*)TlsGetValue(*(unsigned long*)0x00cba834);
        tb->m_heap->Free(this, m_size);
    }
    return this;
}
// FUNCTION: SpinTires.exe 0x009397a0 ?Construct@?$FlagCtor@$0JDJHKA@@w30m@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_00939680@4
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
template <> void* w30m::FlagCtor<9672608>::Construct(bool freeBlock) {
    FUN_00939680(this);
    if (freeBlock & 1) {
        w30m::TlsBlockHeader* tb = (w30m::TlsBlockHeader*)TlsGetValue(*(unsigned long*)0x00cba834);
        tb->m_heap->Free(this, m_size);
    }
    return this;
}
// FUNCTION: SpinTires.exe 0x00934080 ?Grow@?$GrowVec@$0JDEAIA@$0EA@@w30m@@QAEHPAXH@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
template struct w30m::GrowVec<9650304, 64>;
// FUNCTION: SpinTires.exe 0x009342a0 ?Ensure@?$EnsureVec@$0JDECKA@$0M@@w30m@@QAEHPAXH@Z size=42
// RELOC: 0x1b REL32 _FUN_005973d0
template struct w30m::EnsureVec<9650848, 12>;
// FUNCTION: SpinTires.exe 0x00934420 ?EnsureGlobal@?$EnsureVec@$0JDECKA@$0M@@w30m@@QAEHH@Z size=42
// RELOC: 0x1b REL32 _FUN_005973d0
template struct w30m::EnsureVec<9651232, 12>;
// FUNCTION: SpinTires.exe 0x00934d30 ?Grow@?$GrowVec@$0JDENDA@$03@w30m@@QAEHPAXH@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
template struct w30m::GrowVec<9653552, 4>;
// FUNCTION: SpinTires.exe 0x00934f20 ?ResizeWith@?$ResizeWithVec@$0JDEPCA@$03@w30m@@QAEXPAXH@Z size=53
// RELOC: 0x26 REL32 _FUN_005973d0
template struct w30m::ResizeWithVec<9654048, 4>;
// FUNCTION: SpinTires.exe 0x00935110 ?Resize@?$ResizeVec@$0JDFBBA@$0MJNADE@$03@w30m@@QAEXH@Z size=53
// RELOC: 0x26 REL32 _FUN_005973d0
template struct w30m::ResizeVec<9654544, 0xc9d034, 4>;
// FUNCTION: SpinTires.exe 0x00935f30 ?Assign@?$AssignPtr@$0JDFPDA@@w30m@@QAEPAXPAX@Z size=28
// RELOC: 0xf REL32 _FUN_00595340
template struct w30m::AssignPtr<9658160>;
// FUNCTION: SpinTires.exe 0x00936060 ??$CopyPtrN@$0JDGAGA@@w30m@@YAXPAXHPBX@Z size=52
// RELOC: 0x20 REL32 _FUN_00595340
template void __cdecl w30m::CopyPtrN<9658464>(void*, int, const void*);
// FUNCTION: SpinTires.exe 0x00938890 ?Grow@?$GrowVec@$0JDIIJA@$01@w30m@@QAEHPAXH@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
template struct w30m::GrowVec<9668752, 2>;

// --- W30E twin harvest ---

#include "exe/exe_p.h"
#include "exe/exe_r.h"
#include "exe/exe_m.h"
#include "exe/exe_ah.h"
#include <string.h>
extern "C" void __cdecl FUN_00597460(void* alloc, void* vec, u32 elemSize);
extern "C" u32 g_EP_00C9D034;
extern "C" exe_ah::Allocator g_AH_Alloc;
extern "C" void __cdecl sub_00597460(const exe_m::Elem12*, void*, int);

namespace exe_an { struct Callee_5bf0f0 { int FUN_005bf0f0(int); }; }

namespace w30e {
template <int Id> struct Limit8 {
    u32 m_pad[2]; s32 m_8;
    bool* Check(bool* out, s32 a) {
        s32 r = ((exe_an::Callee_5bf0f0*)this)->FUN_005bf0f0(a);
        *out = (r <= m_8);
        return out;
    }
};
template <int Id> struct PushBack4 {
    s32* m_data; u32 m_count; u32 m_capacity;
    s32* Push(void* alloc) { return exe_p::PushBackPtr(&m_data, &m_count, &m_capacity, alloc, 4); }
};
template <int Id> struct PushAllocView28 {
    s32* m_data; u32 m_size; u32 m_cap;
    s32* Push(void* alloc, s32* item) {
        if (m_size == (m_cap & 0x3fffffff)) FUN_00597460(alloc, this, 4);
        s32* dst = &m_data[m_size];
        *dst = *item;
        m_size++;
        return dst;
    }
};
template <int Id> struct PushView28 {
    s32* m_data; u32 m_size; u32 m_cap;
    s32* Push4(s32* item) {
        if (m_size == (m_cap & 0x3fffffff)) FUN_00597460((void*)0x00c9d034, this, 4);
        s32* dst = &m_data[m_size];
        *dst = *item;
        m_size++;
        return dst;
    }
};
template <int Id> struct Vec12W {
    exe_m::Elem12* m_data; u32 m_size; u32 m_capacityAndFlags;
    exe_m::Elem12* push(const exe_m::Elem12& value) {
        if (m_size == (m_capacityAndFlags & 0x3fffffff)) sub_00597460(&value, this, 0xc);
        exe_m::Elem12* result = &m_data[m_size];
        ++m_size;
        return result;
    }
};
template <int Id> struct Grow12W {
    u32 m_pad[2]; u32 m_cap;
    s32* Reserve(s32* dst, int n) {
        u32 cap = m_cap & 0x3fffffff;
        if ((int)cap < n) {
            u32 newCap = cap + cap;
            if (n >= (int)newCap) newCap = n;
            return (s32*)FUN_005973d0(dst, this, newCap, 12);
        }
        return 0;
    }
};
template <int Id> struct Vec8AW {
    exe_r::Elem8* m_first; u32 m_count; u32 m_cap;
    exe_r::Elem8* MakeRoom() {
        if (m_count == (m_cap & 0x3fffffffu)) FUN_00597460(g_exe_r_alloc, this, 8);
        return &m_first[m_count++];
    }
};
template <int Id> struct PushBack4GW {
    s32* m_data; u32 m_count; u32 m_capacity;
    s32* Push() { return exe_p::PushBackPtr(&m_data, &m_count, &m_capacity, &g_EP_00C9D034, 4); }
};
template <int Id> struct PushBack12GW {
    exe_p::Elem12* m_data; u32 m_count; u32 m_capacity;
    exe_p::Elem12* Push() { return exe_p::PushBackPtr(&m_data, &m_count, &m_capacity, &g_EP_00C9D034, 12); }
};
template <int Id> struct PushObjRel {
    u8* m_data; s32 m_count; u32 m8;
    void Rel() {
        m_count = 0;
        if (!(m8 & 0x80000000)) {
            void* data = m_data;
            exe_ah::Allocator* a = &g_AH_Alloc;
            u32 size = (m8 & 0x3fffffff) * 0x50;
            a->m_vptr->Free(a, data, size);
        }
        m_data = 0;
        m8 = 0x80000000;
    }
};
template <int Id> struct Flag10A {
    u8 m_pad[0x10]; s32 m_value;
    bool* NotZero(bool* out) const { *out = m_value != 0; return out; }
};
DECOMP_OFFSET_ASSERT(Flag10A<0>, m_value, 0x10);
template <int Id> struct SetU32 {
    u32 m_pad[2]; u32 m_8;
    void set(u32 v) { m_8 = v; }
};
DECOMP_OFFSET_ASSERT(SetU32<0>, m_8, 0x08);
template <int Id> struct NegFlag4 {
    s32 m_0; u32 m_flags;
    bool* CheckClear(bool* result) const { int v = m_flags & 0x80000000; *result = v == 0; return result; }
};
DECOMP_OFFSET_ASSERT(NegFlag4<0>, m_flags, 0x04);
template <int Id> struct Words3 { u32 m_v[3]; void CopyTo(u32* dst) { for (int i = 0; i != 3; ++i) dst[i] = m_v[i]; } };
} // namespace w30e
// FUNCTION: SpinTires.exe 0x0093f120 ?CopyTo@?$Words3@$0JDPBCA@@w30e@@QAEXPAI@Z size=33
template struct w30e::Words3<9695520>;
// FUNCTION: SpinTires.exe 0x00920300 ?MakeRoom@?$Vec8AW@$0JCADAA@@w30e@@QAEPAUElem8@exe_r@@XZ size=46
// RELOC: 0x19 REL32 _FUN_00597460
template struct w30e::Vec8AW<9569024>;
// FUNCTION: SpinTires.exe 0x00934ee0 ?Push@?$PushAllocView28@$0JDEOOA@@w30e@@QAEPAHPAXPAH@Z size=55
// RELOC: 0x19 REL32 _FUN_00597460
template struct w30e::PushAllocView28<9653984>;
// FUNCTION: SpinTires.exe 0x009350d0 ?Push4@?$PushView28@$0JDFANA@@w30e@@QAEPAHPAH@Z size=55
// RELOC: 0x19 REL32 _FUN_00597460
template struct w30e::PushView28<9654480>;
// FUNCTION: SpinTires.exe 0x00938960 ?Reserve@?$Grow12W@$0JDIJGA@@w30e@@QAEPAHPAHH@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
template struct w30e::Grow12W<9668960>;

// --- W30F twin harvest ---
extern "C" void __fastcall FUN_00891980(void*);
extern "C" void __fastcall FUN_00937400(void*);
namespace w30f { struct GuardCallee_00925dc0 { void call(int arg); }; }
namespace w30f { struct GuardCallee_00925e20 { void call(int arg); }; }
namespace w30f { struct GuardCallee_00925e80 { void call(int arg); }; }
namespace w30f { struct GuardCallee_00925ee0 { void call(int arg); }; }
namespace w30f { struct GuardCallee_00925f60 { void call(int arg); }; }
namespace w30f { struct GuardCallee_00926010 { void call(int arg); }; }

namespace w30f_a {
struct TlsVtable28;
struct TlsObj28 { TlsVtable28* m_vt; void* Set(short); void Notify(void*, u16); };
struct TlsVtable28 {
    u8 m_pad00[4];
    void* (__thiscall TlsObj28::*m_set)(short);
    void (__thiscall TlsObj28::*m_notify)(void*, u16);
};
struct TlsContext28 { u8 m_pad00[0x2c]; TlsObj28* m_obj; };
DECOMP_OFFSET_ASSERT(TlsContext28, m_obj, 0x2c);
inline void NotifyTls28(void* p) {
    TlsContext28* ctx = (TlsContext28*)TlsGetValue(g_W30_TlsIdx);
    TlsObj28* obj = ctx->m_obj;
    (obj->*obj->m_vt->m_notify)(p, *(u16*)((char*)p + 4));
}
}

#include "exe/exe_m.h"
#include "exe/exe_ap.h"
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern "C" u32 g_EM_TlsIndex;
namespace w30f {
template <int Id> void __cdecl tlsCall(int arg) {
    exe_m::TlsDispatch* obj = (exe_m::TlsDispatch*)TlsGetValue(g_EM_TlsIndex);
    obj->m_dispatch->slot1(arg);
}
template <int Id> void __cdecl guardCall(void* p, int arg);
template <int Id> struct FlagCtor28 {
    void* m_vt; u16 m_size;
    void* Construct(bool freeBlock);
};
} // namespace w30f
// FUNCTION: SpinTires.exe 0x00938d10 ??$tlsCall@$0JDINBA@@w30f@@YAXH@Z size=28
// RELOC: 0x1 DIR32 g_EM_TlsIndex
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
template void __cdecl w30f::tlsCall<9669904>(int);
// FUNCTION: SpinTires.exe 0x00921e20 ?Construct@?$FlagCtor28@$0JCBOCA@@w30f@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_00891980@4
// RELOC: 0x10 DIR32 _g_W30_TlsIdx
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
template <> void* w30f::FlagCtor28<9575968>::Construct(bool freeBlock) { FUN_00891980(this); if (freeBlock & 1) w30f_a::NotifyTls28(this); return this; }
// FUNCTION: SpinTires.exe 0x00925dc0 ??$guardCall@$0JCFNMA@@w30f@@YAXPAXH@Z size=19
// RELOC: 0xe REL32 ?call@GuardCallee_00925dc0@w30f@@QAEXH@Z
template <> void __cdecl w30f::guardCall<9592256>(void* p, int arg) { if (p != 0) ((w30f::GuardCallee_00925dc0*)p)->call(arg); }
// FUNCTION: SpinTires.exe 0x00925e20 ??$guardCall@$0JCFOCA@@w30f@@YAXPAXH@Z size=19
// RELOC: 0xe REL32 ?call@GuardCallee_00925e20@w30f@@QAEXH@Z
template <> void __cdecl w30f::guardCall<9592352>(void* p, int arg) { if (p != 0) ((w30f::GuardCallee_00925e20*)p)->call(arg); }
// FUNCTION: SpinTires.exe 0x00925e80 ??$guardCall@$0JCFOIA@@w30f@@YAXPAXH@Z size=19
// RELOC: 0xe REL32 ?call@GuardCallee_00925e80@w30f@@QAEXH@Z
template <> void __cdecl w30f::guardCall<9592448>(void* p, int arg) { if (p != 0) ((w30f::GuardCallee_00925e80*)p)->call(arg); }
// FUNCTION: SpinTires.exe 0x00925ee0 ??$guardCall@$0JCFOOA@@w30f@@YAXPAXH@Z size=19
// RELOC: 0xe REL32 ?call@GuardCallee_00925ee0@w30f@@QAEXH@Z
template <> void __cdecl w30f::guardCall<9592544>(void* p, int arg) { if (p != 0) ((w30f::GuardCallee_00925ee0*)p)->call(arg); }
// FUNCTION: SpinTires.exe 0x00925f60 ??$guardCall@$0JCFPGA@@w30f@@YAXPAXH@Z size=19
// RELOC: 0xe REL32 ?call@GuardCallee_00925f60@w30f@@QAEXH@Z
template <> void __cdecl w30f::guardCall<9592672>(void* p, int arg) { if (p != 0) ((w30f::GuardCallee_00925f60*)p)->call(arg); }
// FUNCTION: SpinTires.exe 0x00926010 ??$guardCall@$0JCGABA@@w30f@@YAXPAXH@Z size=19
// RELOC: 0xe REL32 ?call@GuardCallee_00926010@w30f@@QAEXH@Z
template <> void __cdecl w30f::guardCall<9592848>(void* p, int arg) { if (p != 0) ((w30f::GuardCallee_00926010*)p)->call(arg); }
// FUNCTION: SpinTires.exe 0x00937750 ?Construct@?$FlagCtor28@$0JDHHFA@@w30f@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_00937400@4
// RELOC: 0x10 DIR32 _g_W30_TlsIdx
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
template <> void* w30f::FlagCtor28<9664336>::Construct(bool freeBlock) { FUN_00937400(this); if (freeBlock & 1) w30f_a::NotifyTls28(this); return this; }

// --- W30G twin harvest ---


#include "exe/exe_s.h"
namespace exe_ao { struct CallBase { virtual void V0(); virtual void V1(); virtual void V2(); virtual s32 V3(s32*); }; }
namespace exe_an { struct ChainTarget_008ef9b0 { void Call_008ef9b0(int a, int b); }; }
namespace w30g {
struct DeallocVtbl28 { u8 m_pad[0x10]; void (__thiscall* m_dealloc)(void*, void*, u32); };
DECOMP_OFFSET_ASSERT(DeallocVtbl28, m_dealloc, 0x10);
struct S_BufAlloc { virtual void Pad0() {} virtual void Pad1() {} virtual void Pad2() {} virtual void* Alloc(int* bytes) = 0; virtual void Free(void* p, u32 bytes) = 0; };
struct S_BufAllocObj { void* m_vtbl; };
template <int Id> struct BufVec28W {
    void* m_data; u32 m_size; u32 m_cap;
    void ReleaseWithAlloc(void* alloc) {
        u32 cap = m_cap;
        m_size = 0;
        if ((cap & 0x80000000u) == 0) {
            DeallocVtbl28* vt = *(DeallocVtbl28**)alloc;
            vt->m_dealloc(alloc, m_data, (cap & 0x3fffffffu) * 4);
        }
        m_data = 0;
        m_cap = 0x80000000u;
    }
};
template <int Id> struct Swap3W {
    u32 m_a, m_b, m_c;
    void Swap(Swap3W* other) {
        u32 t = m_a; m_a = other->m_a; other->m_a = t;
        t = m_b; m_b = other->m_b; other->m_b = t;
        t = m_c; m_c = other->m_c; other->m_c = t;
    }
};
template <int Id> struct WrapEC06W {
    void* m_vt;
    s32 Run(s32* io) {
        s32 v = *io * 16;
        s32 r = ((exe_ao::CallBase*)this)->V3(&v);
        *io = v / 16;
        return r;
    }
};
extern "C" S_BufAllocObj g_S_Allocator_c9d034;
template <int Id> struct BufReleaseGW {
    void* m_ptr; int m_unused; u32 m_size;
    void Release() {
        m_unused = 0;
        if ((m_size & 0x80000000u) == 0) {
            ((S_BufAlloc*)&g_S_Allocator_c9d034)->Free(m_ptr, (m_size & 0x3fffffff) * 24);
        }
        m_ptr = 0;
        m_size = 0x80000000;
    }
};
template <int Id> void __fastcall DrainPair(void* self) {
    W30_DRAIN1(self);
    W30_DRAIN2(self);
}
template <int Id> struct ChainW {
    void* m_vt;
    ChainW* Fwd(s32 a, s32 b) { ((exe_an::ChainTarget_008ef9b0*)this)->Call_008ef9b0(a, b); return this; }
};
} // namespace w30g
// FUNCTION: SpinTires.exe 0x0092c0b0 ?Swap@?$Swap3W@$0JCMALA@@w30g@@QAEXPAU12@@Z size=41
template struct w30g::Swap3W<9617584>;
// FUNCTION: SpinTires.exe 0x0092c280 ?Run@?$WrapEC06W@$0JCMCIA@@w30g@@QAEHPAH@Z size=49
template struct w30g::WrapEC06W<9618048>;
// FUNCTION: SpinTires.exe 0x0092cf10 ?Release@?$BufReleaseGW@$0JCMPBA@@w30g@@QAEXXZ size=66
// RELOC: 0x15 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x2d DIR32 _g_S_Allocator_c9d034
template struct w30g::BufReleaseGW<9621264>;
// FUNCTION: SpinTires.exe 0x0092cfd0 ?Release@?$BufReleaseGW@$0JCMPNA@@w30g@@QAEXXZ size=66
// RELOC: 0x15 DIR32 _g_S_Allocator_c9d034
// RELOC: 0x2d DIR32 _g_S_Allocator_c9d034
template struct w30g::BufReleaseGW<9621456>;

// --- W30H twin harvest ---

#include "exe/exe_p.h"
#include "exe/exe_m.h"
#include "exe/exe_ah.h"
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern "C" void __fastcall FUN_005953e0(void* p);
extern "C" u32 g_ExeAf_TlsIndex;
extern "C" u32 g_AN_Allocc9d034;
extern "C" u32 g_exe_00bece58;
extern "C" u32 g_TlsIdx_00CBA834;

namespace w30h {
template <int Id> void __cdecl SwapA(s32* a, s32* b) { s32 t = *a; *a = *b; *b = t; }
template <int Id> struct ReleaseHandleH { void* m_p; };
template <int Id> void __cdecl ReleaseHandle(ReleaseHandleH<Id>* h) {
    if (h->m_p) FUN_005953e0(h->m_p);
    h->m_p = 0;
}
template <int Id> struct GrowObjH {
    u8 m_pad[8]; u32 m8;
    u32* Grow_ff0(u32* ctx, int n) {
        if ((int)(m8 & 0x3fffffff) < n) return (u32*)FUN_005973d0(ctx, this, n, 0x40);
        return 0;
    }
    u32* Grow_d370(int n) {
        if ((int)(m8 & 0x3fffffff) < n) return (u32*)FUN_005973d0(&g_AH_Alloc, this, n, 0x40);
        return 0;
    }
};
template <int Id> struct PushObjH {
    u8* m_data; s32 m_count; u32 m8;
    u8* Push_4d0(u32* ctx) {
        if (m_count == (int)(m8 & 0x3fffffff)) FUN_00597460(ctx, this, 0x2);
        u8* p = m_data + m_count * 0x2;
        m_count++;
        return p;
    }
    u8* Push_d860() {
        if (m_count == (int)(m8 & 0x3fffffff)) FUN_00597460(&g_AH_Alloc, this, 0x2);
        u8* p = m_data + m_count * 0x2;
        m_count++;
        return p;
    }
};
template <int Id> void __cdecl tlsCallK(void* p) {
    if (p != 0) {
        exe_m::TlsDispatch2* obj = (exe_m::TlsDispatch2*)TlsGetValue(g_EM_TlsIndex);
        obj->m_dispatch->slot2((exe_m::SomeObj*)p, 0x10);
    }
}
template <int Id> struct VtFlagCtor28H {
    void* m_vt; u16 m_size;
    void* ConstructVt(bool freeBlock) {
        bool doFree = (freeBlock & 1) != 0;
        m_vt = &g_exe_00bece58;
        if (doFree) w30h::NotifyTls(this);
        return this;
    }
};
struct TlsVtable28;
struct TlsObj28 { TlsVtable28* m_vt; void* Set(short); void Notify(void*, u16); };
struct TlsVtable28 {
    u8 m_pad00[4];
    void* (__thiscall TlsObj28::*m_set)(short);
    void (__thiscall TlsObj28::*m_notify)(void*, u16);
};
struct TlsContext28 { u8 m_pad00[0x2c]; TlsObj28* m_obj; };
DECOMP_OFFSET_ASSERT(TlsContext28, m_obj, 0x2c);
inline void NotifyTls(void* p) {
    TlsContext28* ctx = (TlsContext28*)TlsGetValue(g_TlsIdx_00CBA834);
    TlsObj28* obj = ctx->m_obj;
    (obj->*obj->m_vt->m_notify)(p, *(u16*)((char*)p + 4));
}
} // namespace w30h
// FUNCTION: SpinTires.exe 0x00926170 ??$ReleaseHandle@$0JCGBHA@@w30h@@YAXPAU?$ReleaseHandleH@$0JCGBHA@@0@@Z size=24
// RELOC: 0xc REL32 _FUN_005953e0
template void __cdecl w30h::ReleaseHandle<9593200>(w30h::ReleaseHandleH<9593200>*);
// FUNCTION: SpinTires.exe 0x009341f0 ?Grow_ff0@?$GrowObjH@$0JDEBPA@@w30h@@QAEPAIPAIH@Z size=42
// RELOC: 0x1b REL32 _FUN_005973d0
template struct w30h::GrowObjH<9650672>;
// FUNCTION: SpinTires.exe 0x00934380 ?Grow_d370@?$GrowObjH@$0JDEBPA@@w30h@@QAEPAIH@Z size=42
// RELOC: 0x16 DIR32 _g_AH_Alloc
// RELOC: 0x1b REL32 _FUN_005973d0
template struct w30h::GrowObjH<9651072>;
// FUNCTION: SpinTires.exe 0x00938ae0 ?Push_4d0@?$PushObjH@$0JDIKOA@@w30h@@QAEPAEPAI@Z size=48
// RELOC: 0x19 REL32 _FUN_00597460
template struct w30h::PushObjH<9669344>;
// FUNCTION: SpinTires.exe 0x00938da0 ?Push_d860@?$PushObjH@$0JDIKOA@@w30h@@QAEPAEXZ size=46
// RELOC: 0x14 DIR32 _g_AH_Alloc
// RELOC: 0x19 REL32 _FUN_00597460
template struct w30h::PushObjH<9670048>;

// --- W30I twin harvest ---

#include "exe/exe_o.h"
#include "exe/exe_x.h"
#include "exe/exe_y.h"
#include "exe/exe_al.h"
#include "exe/exe_s.h"
extern "C" int __cdecl FUN_005973d0(void*, void*, u32, u32);
extern "C" u32 g_exe_y_alloc;
extern "C" __declspec(dllimport) __int64 __cdecl _time64(__int64*);
namespace exe_s {
struct S_BufAlloc {
    virtual void Pad0() {} virtual void Pad1() {} virtual void Pad2() {}
    virtual void* Alloc(int* bytes) = 0;
    virtual void Free(void* ptr, u32 bytes) = 0;
};
template<int Id, int Elem> struct S_ReserveGrow {
    u8* m_first; int m_count; u32 m_cap;
    int F(S_BufAlloc* alloc, int count);
};
template<int Id, int Elem> int S_ReserveGrow<Id, Elem>::F(S_BufAlloc* alloc, int count) {
    unsigned cap = m_cap & 0x3fffffffu;
    if ((int)cap < count) {
        int n = cap * 2;
        if (count >= n) n = count;
        return FUN_005973d0(alloc, this, n, Elem);
    }
    return 0;
}
}
namespace w30i {
extern "C" u32 g_S_Allocator_c9d034;
struct S_BufAllocObj { void* m_vtbl; };
struct S_ThunkBase { virtual void P0() {} virtual void P1() {} virtual void P2() {} virtual void P3() {} virtual void Slot(int, int) = 0; };
template<int Id, int Scale> struct S_TailThunk : S_ThunkBase { void Fwd(int a, int index); };
template<int Id, int Scale> void S_TailThunk<Id, Scale>::Fwd(int a, int index) { Slot(a, index * Scale); }
template<int Id, int Scale> struct S_BufReleaseA {
    void* m_ptr; int m_unused; u32 m_size;
    void Release(S_BufAllocObj* alloc);
};
template<int Id, int Scale> void S_BufReleaseA<Id, Scale>::Release(S_BufAllocObj* alloc) {
    m_unused = 0;
    if ((m_size & 0x80000000u) == 0) {
        ((exe_s::S_BufAlloc*)alloc)->Free(m_ptr, (m_size & 0x3fffffff) * Scale);
    }
    m_ptr = 0;
    m_size = 0x80000000;
}
template <int Id, int Elem> struct ReserveAllocH {
    u8 m_pad00[0x04]; int m_count; int m_capacity;
    void Reserve(void* alloc, int count);
};
template <int Id, int Elem> void ReserveAllocH<Id, Elem>::Reserve(void* alloc, int count) {
    unsigned cap = (unsigned)m_capacity & 0x3fffffffu;
    if ((int)cap < count) {
        int n = (int)(cap * 2);
        if (count >= n) n = count;
        FUN_005973d0(alloc, this, n, Elem);
    }
    m_count = count;
}
template <int Id, int Elem> struct ReserveGlobalH {
    u8 m_pad00[0x04]; int m_count; int m_capacity;
    void Reserve(int count);
};
template <int Id, int Elem> void ReserveGlobalH<Id, Elem>::Reserve(int count) {
    unsigned cap = (unsigned)m_capacity & 0x3fffffffu;
    if ((int)cap < count) {
        int n = (int)(cap * 2);
        if (count >= n) n = count;
        FUN_005973d0(&g_exe_y_alloc, this, n, Elem);
    }
    m_count = count;
}
} // namespace w30i
namespace exe_x {
extern "C" Alloc g_x_c9d034;
template <int Tag> void RefVecT<Tag>::ClearAndRelease(Alloc* alloc) {
    void** base = m_first;
    int i = m_count - 1;
    if (i >= 0) {
        do {
            void* p = base[i];
            if (p) FUN_005953e0(p);
            base[i] = 0;
        } while (--i >= 0);
    }
    m_count = 0;
    u32 cap = m_cap;
    if ((cap & 0x80000000u) == 0) alloc->Free(m_first, (cap & 0x3fffffff) * 4);
    m_cap = 0x80000000;
    m_first = 0;
}
template <int Tag> void RefVecT<Tag>::ClearAndReleaseGlobal() {
    void** base = m_first;
    int i = m_count - 1;
    if (i >= 0) {
        do {
            void* p = base[i];
            if (p) FUN_005953e0(p);
            base[i] = 0;
        } while (--i >= 0);
    }
    m_count = 0;
    u32 cap = m_cap;
    if ((cap & 0x80000000u) == 0) {
        Alloc* alloc = &g_x_c9d034;
        alloc->Free(m_first, (cap & 0x3fffffff) * 4);
    }
    m_cap = 0x80000000;
    m_first = 0;
}
}
namespace exe_o {
template <int Tag> void* PtrHolderFlag<Tag>::Release(bool freeBlock) {
    void* p = m_p;
    if (p) FUN_005953e0(p);
    m_p = 0;
    if (freeBlock & 1) {
        TlsBlockHeader* tb = (TlsBlockHeader*)TlsGetValue(*(unsigned long*)0x00cba834);
        tb->m_heap->Free(this, 4);
    }
    return this;
}
extern "C" void __stdcall FUN_008de700(void*, int);
template <int Tag> void __stdcall GlobalFree1(int a) { FUN_008de700(&g_exe_00bece58, a); }
}
// FUNCTION: SpinTires.exe 0x0092c5d0 ?Fwd@?$S_TailThunk@$0JCMFNA@$0BI@@w30i@@QAEXHH@Z size=24
template struct w30i::S_TailThunk<9618896, 24>;
// FUNCTION: SpinTires.exe 0x0092cdf0 ?Release@?$S_BufReleaseA@$0JCMNPA@$0BI@@w30i@@QAEXPAUS_BufAllocObj@2@@Z size=63
template struct w30i::S_BufReleaseA<9620976, 24>;
// FUNCTION: SpinTires.exe 0x0092c540 ?F@?$S_ReserveGrow@$0JCMFEA@$0BI@@exe_s@@QAEHPAUS_BufAlloc@2@H@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
template struct exe_s::S_ReserveGrow<9618752, 24>;
// FUNCTION: SpinTires.exe 0x00936190 ?Release@?$PtrHolderFlag@$0JDGBJA@@exe_o@@QAEPAX_N@Z size=58
// RELOC: 0xa REL32 _FUN_005953e0
// RELOC: 0x23 6 __imp__TlsGetValue@4
template struct exe_o::PtrHolderFlag<9658768>;
// FUNCTION: SpinTires.exe 0x00936220 ??$ClearPtrArray@$0JDGCCA@@exe_o@@YAXPAPAXH@Z size=44
// RELOC: 0x18 REL32 _FUN_005953e0
template void __cdecl exe_o::ClearPtrArray<9658912>(void**, int);
// FUNCTION: SpinTires.exe 0x00936290 ?ClearAndRelease@?$RefVecT@$0JDGCJA@@exe_x@@QAEXPAUAlloc@2@@Z size=99
// RELOC: 0x18 REL32 _FUN_005953e0
template void exe_x::RefVecT<9659024>::ClearAndRelease(exe_x::Alloc*);
// FUNCTION: SpinTires.exe 0x00936300 ?ClearAndReleaseGlobal@?$RefVecT@$0JDGDAA@@exe_x@@QAEXXZ size=102
// RELOC: 0x18 REL32 _FUN_005953e0
// RELOC: 0x3e DIR32 _g_x_c9d034
// RELOC: 0x53 DIR32 _g_x_c9d034
template void exe_x::RefVecT<9659136>::ClearAndReleaseGlobal();
// FUNCTION: SpinTires.exe 0x00936370 ?ClearAndReleaseGlobal@?$RefVecT@$0JDGDHA@@exe_x@@QAEXXZ size=102
// RELOC: 0x18 REL32 _FUN_005953e0
// RELOC: 0x3e DIR32 _g_x_c9d034
// RELOC: 0x53 DIR32 _g_x_c9d034
template void exe_x::RefVecT<9659248>::ClearAndReleaseGlobal();
// FUNCTION: SpinTires.exe 0x00936b60 ?F@?$S_ReserveGrow@$0JDGLGA@$0CA@@exe_s@@QAEHPAUS_BufAlloc@2@H@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
template struct exe_s::S_ReserveGrow<9661280, 32>;
// FUNCTION: SpinTires.exe 0x00936c10 ?Reserve@?$ReserveAllocH@$0JDGMBA@$0CA@@w30i@@QAEXPAXH@Z size=53
// RELOC: 0x26 REL32 _FUN_005973d0
template struct w30i::ReserveAllocH<9661456, 0x20>;
// FUNCTION: SpinTires.exe 0x00936c90 ?Reserve@?$ReserveGlobalH@$0JDGMJA@$0CA@@w30i@@QAEXH@Z size=53
// RELOC: 0x21 DIR32 _g_exe_y_alloc
// RELOC: 0x26 REL32 _FUN_005973d0
template struct w30i::ReserveGlobalH<9661584, 0x20>;

// --- W30J twin harvest ---

#include "decomp_macros.h"
extern "C" void __stdcall FUN_008de700(u32*, int);
extern "C" void* __cdecl FUN_00593fa0(int);
namespace w30j {
struct Callee_8d61b0 { void call(); };
struct Callee_920190 { void Release(); };
struct Callee_8dd190 { int Call(int a, int b); };
struct Callee_5b8460 { void Call(int a, int b); };
template <int Id> struct RetSelf3 { void* m_vt; RetSelf3* method(int arg) { ((Callee_8d61b0*)this)->call(); return this; } };
template <int Id> struct ReleaseIfPtr { void* m_ptr; ReleaseIfPtr* Check() { if (m_ptr) ((Callee_920190*)this)->Release(); return this; } };
template <int Id> struct Limit8C {
    void* m_data; s32 m_count; s32 m_8;
    void Check(bool* out, s32 a, s32 b) {
        s32 r = ((Callee_8dd190*)this)->Call(a, b);
        *out = (r <= m_8);
    }
};
template <int Id> struct AoIdxLookup12 {
    s32* m_data; s32 m_pad; s32 m_count;
    s32 Lookup(u32 a, u32 b, s32* out) {
        s32 idx = ((Callee_8dd190*)this)->Call(a, b);
        if (idx <= m_count) { *out = m_data[idx * 3 + 2]; return 0; }
        return 1;
    }
};
template <int Id> struct F_8e8660 { u8 m_pad[0xb4]; void Call(s32 a) { ((Callee_5b8460*)((char*)this + 0xb4))->Call(a, 0); } };
template <int Id> struct Init48 {
    s32 m_0; s32 m_4; s32 m_8;
    Init48* Init(s32 n) { m_0 = 0; m_4 = 0; m_8 = -1; if (n) FUN_008de700(&g_AN_Allocc9d034, n); return this; }
};
} // namespace w30j
// FUNCTION: SpinTires.exe 0x00921700 ?Check@?$ReleaseIfPtr@$0JCBHAA@@w30j@@QAEPAU12@XZ size=17
// RELOC: 0x9 REL32 ?Release@Callee_920190@w30j@@QAEXXZ
template struct w30j::ReleaseIfPtr<9574144>;
// FUNCTION: SpinTires.exe 0x00921e70 _FUN_00921e70 size=11
// RELOC: 0x3 REL32 _FUN_00593fa0
extern "C" void* __cdecl FUN_00921e70(void) { return FUN_00593fa0(0); }

// --- W30K twin harvest ---

#include "decomp_macros.h"
#include "exe/exe_p.h"
extern "C" void __fastcall FUN_005b8100(void* p);
extern "C" u32 g_S_Vtbl_bece58[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern "C" u32 g_W_cba834;
namespace w30k {
template <int Id, int Stride> struct RemoveAtN {
    int* m_first; int m_count;
    void RemoveAt(int index) {
        --m_count;
        if (m_count != index) {
            int* q = m_first + m_count * Stride;
            int* p = m_first + index * Stride;
            for (int i = 0; i != Stride; ++i) p[i] = q[i];
        }
    }
};
struct InnerB340 { void F() { FUN_005b8100(this); } };
template <int Id> struct B340 {
    u32 m_vtbl; u8 m_pad[4]; InnerB340 m_in;
    void F() { m_in.F(); m_vtbl = (u32)g_S_Vtbl_bece58; }
};
template <int Id> struct PushCopy8 {
    exe_p::Elem8* m_data; u32 m_count; u32 m_capacity;
    void Push(const exe_p::Elem8* src) {
        exe_p::PushBackCopy(&m_data, &m_count, &m_capacity, &g_EP_00C9D034, 8, src, true);
    }
};
struct VtSlot4Base { virtual void P0(); virtual void P1(); virtual void P2(); virtual void P3(); virtual void Call(u32 pad, u32 index); };
template <int Id> struct VtSlot4 : VtSlot4Base { void Call28(u32 pad, u32 index) { Call(pad, index * 0x28); } };
struct WAlloc { virtual void m0(); virtual void m1(); virtual void m2(void* obj, unsigned short size); };
struct WHeapMgr { char m_pad00[0x2c]; WAlloc* m_alloc; };
DECOMP_OFFSET_ASSERT(WHeapMgr, m_alloc, 0x2c);
} // namespace w30k
template <int Id> void __cdecl W_TLS_RELEASE_CONST_K(void* p) {
    if (p) {
        w30k::WHeapMgr* heap = static_cast<w30k::WHeapMgr*>(TlsGetValue(g_W_cba834));
        heap->m_alloc->m2(p, 0x30);
    }
}
// FUNCTION: SpinTires.exe 0x0092c6a0 ?Call28@?$VtSlot4@$0JCMGKA@@w30k@@QAEXII@Z size=24
template struct w30k::VtSlot4<9619104>;
// FUNCTION: SpinTires.exe 0x00925b00 ?Push@?$PushCopy8@$0JCFLAA@@w30k@@QAEXPBUElem8@exe_p@@@Z size=65
// RELOC: 0x14 DIR32 _g_EP_00C9D034
// RELOC: 0x19 REL32 _FUN_00597460
template struct w30k::PushCopy8<9591552>;

// --- W30L twin harvest ---

#include "decomp_macros.h"
extern "C" int __stdcall FUN_008d8420(int v);
extern "C" void __stdcall FUN_008dd400(u32* p);
namespace w30l {
template <int Id> struct ScaledValue {
    u32 m_pad; s32 m_value;
    int get() const {
        int value = m_value;
        if (value == 0) return FUN_008d8420(8);
        return FUN_008d8420(value * 2);
    }
};
template <int Id> struct Grow49 {
    u8 m_pad[8]; u32 m_cap;
    s32* Grow(s32 n) {
        u32 cap = m_cap & 0x3fffffff;
        if ((int)cap < n) {
            cap += cap;
            if (n >= (int)cap) cap = n;
            return (s32*)FUN_005973d0((void*)0x00c9d02c, this, cap, 16);
        }
        return 0;
    }
};
template <int Id> struct ReserveSimple {
    u8 m_pad[8]; u32 m_cap;
    int Reserve(void* alloc, int count) {
        int cap = m_cap & 0x3fffffff;
        if (cap < count) return FUN_005973d0(alloc, this, count, 4);
        return 0;
    }
};
template <int Id> struct RetSelf2 {
    void* m_vt;
    RetSelf2* methodA(int arg) { ((W30Callee_9399c0*)this)->call(arg); return this; }
};
struct W30Callee_9399c0 { void* call(int arg); };
} // namespace w30l
template <int Id> void __cdecl Thunk_8eff40() { FUN_008dd400(&g_AN_Allocc9d034); }
// FUNCTION: SpinTires.exe 0x00934270 ?Reserve@?$ReserveSimple@$0JDECHA@@w30l@@QAEHPAXH@Z size=42
// RELOC: 0x1b REL32 _FUN_005973d0
template struct w30l::ReserveSimple<9650800>;
// FUNCTION: SpinTires.exe 0x00939a10 ?methodA@?$RetSelf2@$0JDJKBA@@w30l@@QAEPAU12@H@Z size=19
// RELOC: 0x9 REL32 ?call@W30Callee_9399c0@w30l@@QAEPAXH@Z
template struct w30l::RetSelf2<9673232>;

// --- Wave 30 skipped candidates (documented walls) ---
// 0x008d1be0 (74B), 0x008d1d60 (74B): 0x00904a30 / 0x00904ac0 AoVec push-back
//   family (parse body attached to neighbouring comment blocks; referent wall:
//   no verified 100%-MATCH template source).
// 0x00925df0 (28B), 0x00925eb0 (28B), 0x00925f10 (28B): make_00764530 /
//   make_00763dd0 / make_00763ba0 (templates 0x00764530 / 0x00763dd0 /
//   0x00763ba0), inline/call-set wall: aligned-local ctor family not replicated.
// 0x0092d630 (50B): TlsObjC::method_760970 (template 0x00760970),
//   inline/call-set wall: exe_ab tls_free<0x10> helper not replicated here.
// 0x00934270 (42B): AC_RESERVE_SIMPLE_DEF(AcGrowO,4) (template 0x0078ede0),
//   inline/call-set wall: AcGrowO class family not replicated here.
// 0x00935b00 (105B), 0x0093a880 (105B): Reserve105::Init (template 0x007e27f0)
//   and 0x00935b70 (143B), 0x0093a8f0 (143B): AfDestruct143::Destroy
//   (template 0x007e2860), inline/call-set wall: exe_af TlsArena105 /
//   AfTlsArena helper families not replicated here.
// 0x00935c00 (49B): AC_TOUCH_INIT_DEF(AcTouchH, FUN_0079c7b0)
//   (template 0x0079d1c0), inline/call-set wall: AcTlsThread helper family
//   not replicated here.
// 0x00934af0 and 0x0093f4e0 are documented in exe/exe_am.cpp.

// ===========================================================================
// Wave 31 twin harvest (exe_ap): exact twins of verified 100% MATCH templates
// in exe_o, exe_v and exe_aj, with RELOCs pinned from the target stream.
// ===========================================================================
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern "C" unsigned long g_W31_AP_TlsIdx; // SpinTires.exe 0x00cba834
extern "C" u8 g_W31_AP_Alloc_c9d034[];    // SpinTires.exe 0x00c9d034
extern "C" void __fastcall FUN_0092d590(void*);

typedef void (__fastcall *W31AP_FastCallVoid)(void*);
template <int Tag, int Stride, W31AP_FastCallVoid Fn> void __cdecl W31AP_ClearStrideFn(void* arr, int count) {
    for (int i = count - 1; i >= 0; --i) {
        Fn((u8*)arr + i * Stride);
    }
}

// FUNCTION: SpinTires.exe 0x0092d6b0 ??$W31AP_ClearStrideFn@$0A@$0BA@$1?FUN_0092d590@@YIXPAX@Z@@YAXPAXH@Z size=38
// RELOC: 0x17 REL32 @FUN_0092d590@4
template void __cdecl W31AP_ClearStrideFn<0, 16, FUN_0092d590>(void*, int);

struct W31AP_ReserveAB {
    u8 m_pad00[8]; // +0x00..+0x07
    s32 m_cap;     // +0x08
    s32 Reserve(s32 a, s32 b);
    s32 Reserve(s32 b);
};
DECOMP_OFFSET_ASSERT(W31AP_ReserveAB, m_cap, 0x08);

// FUNCTION: SpinTires.exe 0x009341b0 ?Reserve@W31AP_ReserveAB@@QAEHHH@Z size=42
// RELOC: 0x1b REL32 _FUN_005973d0
s32 W31AP_ReserveAB::Reserve(s32 a, s32 b) {
    if ((m_cap & 0x3fffffff) < b) {
        return FUN_005973d0((void*)a, this, (u32)b, 0x02);
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x00934350 ?Reserve@W31AP_ReserveAB@@QAEHH@Z size=42
// RELOC: 0x16 DIR32 _g_W31_AP_Alloc_c9d034
// RELOC: 0x1b REL32 _FUN_005973d0
s32 W31AP_ReserveAB::Reserve(s32 b) {
    if ((m_cap & 0x3fffffff) < b) {
        return FUN_005973d0((void*)g_W31_AP_Alloc_c9d034, this, (u32)b, 0x02);
    }
    return 0;
}

struct W31AP_TlsHeap {
    u8 m_pad00[0x08];
    s32 m_limit; // +0x08
    u32 m_bump;  // +0x0c
    u32 m_end;   // +0x10
    u32 m_last;  // +0x14
    void* Allocate(u32 size); // 0x005a25a0
};
DECOMP_OFFSET_ASSERT(W31AP_TlsHeap, m_limit, 0x08);
DECOMP_OFFSET_ASSERT(W31AP_TlsHeap, m_bump, 0x0c);
DECOMP_OFFSET_ASSERT(W31AP_TlsHeap, m_end, 0x10);
DECOMP_OFFSET_ASSERT(W31AP_TlsHeap, m_last, 0x14);

struct W31AP_Span5 {
    void* m_data; // +0x00
    u32 m_04;     // +0x04
    s32 m_size;   // +0x08
    void* m_0C;   // +0x0c
    u32 m_cap;    // +0x10
    W31AP_Span5* Init(u32 count);
};
DECOMP_SIZE_ASSERT(W31AP_Span5, 0x14);

// FUNCTION: SpinTires.exe 0x0093f470 ?Init@W31AP_Span5@@QAEPAU1@I@Z size=106
// RELOC: 0x1e DIR32 _g_W31_AP_TlsIdx
// RELOC: 0x26 DIR32 __imp__TlsGetValue@4
// RELOC: 0x50 REL32 ?Allocate@W31AP_TlsHeap@@QAEPAXI@Z
W31AP_Span5* W31AP_Span5::Init(u32 count) {
    m_data = 0;
    m_04 = 0;
    m_size = 0x80000000;
    m_cap = count;
    void* p = 0;
    if (count != 0) {
        W31AP_TlsHeap* h = (W31AP_TlsHeap*) TlsGetValue(g_W31_AP_TlsIdx);
        u32 n = (count * 16 + 0x7f) & ~0x7f;
        u8* old = (u8*) h->m_bump;
        u8* end = old + n;
        if ((s32) n > h->m_limit || (u32) end > h->m_end) {
            p = h->Allocate(n);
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

// ---------------------------------------------------------------------------
// Wave 38: aligned-frame ctor wrappers (shape twin 0x006db920, 4 sites).
// ---------------------------------------------------------------------------
namespace exe_ap {
template <int N>
struct ApAlignedFrame {
    __declspec(align(16)) int m[N];
};
struct ApZero4 { int m; };
extern "C" void __cdecl FUN_00933bc0();
extern "C" void __cdecl FUN_009351d0();
extern "C" void __cdecl FUN_00935eb0();
extern "C" void __cdecl FUN_00936800();
typedef void (__fastcall *ApInitZero4)(void*, ApZero4);

// FUNCTION: SpinTires.exe 0x00925df0 ?make_925df0@exe_ap@@YAHXZ size=28
// RELOC: 0x11 REL32 ?Init_933bc0@VtblObj@exe_ap@@QAEPAU12@H@Z
int __cdecl make_925df0() {
    ApAlignedFrame<0x14> buf;
    ((ApInitZero4)FUN_00933bc0)(&buf, ApZero4());
    return *reinterpret_cast<int*>(&buf);
}
// FUNCTION: SpinTires.exe 0x00925e50 ?make_925e50@exe_ap@@YAHXZ size=28
// RELOC: 0x11 REL32 FUN_009351d0
int __cdecl make_925e50() {
    ApAlignedFrame<0x1c> buf;
    ((ApInitZero4)FUN_009351d0)(&buf, ApZero4());
    return *reinterpret_cast<int*>(&buf);
}
// FUNCTION: SpinTires.exe 0x00925eb0 ?make_925eb0@exe_ap@@YAHXZ size=28
// RELOC: 0x11 REL32 FUN_00935eb0
int __cdecl make_925eb0() {
    ApAlignedFrame<0x18> buf;
    ((ApInitZero4)FUN_00935eb0)(&buf, ApZero4());
    return *reinterpret_cast<int*>(&buf);
}
// FUNCTION: SpinTires.exe 0x00925f10 ?make_925f10@exe_ap@@YAHXZ size=28
// RELOC: 0x11 REL32 FUN_00936800
int __cdecl make_925f10() {
    ApAlignedFrame<0x0c> buf;
    ((ApInitZero4)FUN_00936800)(&buf, ApZero4());
    return *reinterpret_cast<int*>(&buf);
}
} // namespace exe_ap

// --- Wave 38: TLS size-tagged release wrappers (shape twin 0x0075a9b0) ---
namespace exe_ap {
struct ApReleaseVtbl { u8 m_pad[0x08]; void (__thiscall* m_release)(void*, void*, u32); };
DECOMP_OFFSET_ASSERT(ApReleaseVtbl, m_release, 0x08);
struct ApReleaseObj { ApReleaseVtbl* m_vtable; };
struct ApHeapHeader { u8 m_pad[0x2c]; ApReleaseObj* m_alloc; };
DECOMP_OFFSET_ASSERT(ApHeapHeader, m_alloc, 0x2c);
template <u32 Size>
void TlsFreeSizedAp(void* p) {
    if (p) {
        ApHeapHeader* heap = (ApHeapHeader*)TlsGetValue(g_exe_00cba834);
        ApReleaseObj* alloc = heap->m_alloc;
        alloc->m_vtable->m_release(alloc, p, Size);
    }
}
// FUNCTION: SpinTires.exe 0x00926380 ?TlsFree_926380@exe_ap@@YAXPAX@Z size=39
// RELOC: 0xa DIR32 _g_exe_00cba834
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
void __cdecl TlsFree_926380(void* p) { TlsFreeSizedAp<0x104>(p); }
// FUNCTION: SpinTires.exe 0x00938d30 ?TlsFree_938d30@exe_ap@@YAXPAX@Z size=39
// RELOC: 0xa DIR32 _g_exe_00cba834
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
void __cdecl TlsFree_938d30(void* p) { TlsFreeSizedAp<0x20c>(p); }
} // namespace exe_ap

// Wave 38 skipped twin candidates (evidence only, not annotated):
// - 0x00925f90 / 0x00926040 (31 B): functions.tsv mid-instruction split
//   fragment; first differing instruction `mov eax,<imm32>; ret` starting at
//   +29 overlaps the next 6 B function, so the 31 B body cannot be annotated.
// - 0x00908480 / 0x00908680 are owned/documented in exe_ao (ICF copies).

// --- Wave 39: descending clear + global allocator release (twins 0x005cd9b0/0x005cda40) ---
#include "exe/wave38_vec.h"
extern "C" void __fastcall FUN_0092d590(void*);
extern "C" u32 g_Ap_alloc_c9d02c; // 0x00c9d02c
struct W39_ApAllocVt { u8 m_pad00[0x10]; void (__thiscall* m_free)(void*, void*, int); };
DECOMP_OFFSET_ASSERT(W39_ApAllocVt, m_free, 0x10);
template <int ElemSize, int ReleaseScale, W38FastFn Fn, int Site>
void W38_VecRel<ElemSize, ReleaseScale, Fn, Site>::ClearElementsAndReleaseGlobal() {
    u8* p = (u8*)m_first;
    int i = m_count - 1;
    if (i >= 0) {
        do {
            Fn(p + i * ElemSize);
        } while (--i >= 0);
    }
    u32 cap = m_cap;
    m_count = 0;
    if ((cap & 0x80000000u) == 0) {
        W39_ApAllocVt* vt = *(W39_ApAllocVt**)&g_Ap_alloc_c9d02c;
        vt->m_free(&g_Ap_alloc_c9d02c, m_first, (cap & 0x3fffffffu) * ReleaseScale);
    }
    m_cap = 0x80000000u;
    m_first = 0;
}
// FUNCTION: SpinTires.exe 0x0092d720 ?Clear@?$W38_RefVecArrClear@$0BA@$1?FUN_0092d590@@YIXPAX@Z@@QAEXXZ size=48
// RELOC: 0x19 REL32 @FUN_0092d590@4
template struct W38_RefVecArrClear<16, FUN_0092d590>;
// FUNCTION: SpinTires.exe 0x0092d7b0 ?ClearElementsAndReleaseGlobal@?$W38_VecRel@$0BA@$0BA@$1?FUN_0092d590@@YIXPAX@Z$00@@QAEXXZ size=97
// RELOC: 0x19 REL32 @FUN_0092d590@4
// RELOC: 0x3b DIR32 _g_exe_00c9d02c
// RELOC: 0x4f DIR32 _g_exe_00c9d02c
template void W38_VecRel<16, 16, FUN_0092d590, 0>::ClearElementsAndReleaseGlobal();
// FUNCTION: SpinTires.exe 0x0092d820 ?ClearElementsAndReleaseGlobal@?$W38_VecRel@$0BA@$0BA@$1?FUN_0092d590@@YIXPAX@Z$0A@@@QAEXXZ size=97
// RELOC: 0x19 REL32 @FUN_0092d590@4
// RELOC: 0x3b DIR32 _g_exe_00c9d02c
// RELOC: 0x4f DIR32 _g_exe_00c9d02c
template void W38_VecRel<16, 16, FUN_0092d590, 1>::ClearElementsAndReleaseGlobal();

// --- Wave 39: 28 B guarded ctor-object destroyer (shape twin 0x0059f190) ---
extern "C" int g_Ap_obj_c1ebf0; // 0x00c1ebf0
struct W39_SubInit { W39_SubInit* getA(int arg); };
struct W39_CtorObj8 { void* m_ptr; int m_pad04; W39_SubInit m_sub; };
DECOMP_OFFSET_ASSERT(W39_CtorObj8, m_sub, 0x08);
// FUNCTION: SpinTires.exe 0x009261a0 _destroyObj8_9261a0 size=28
// RELOC: 0x12 DIR32 _g_exe_00c1ebf0
// RELOC: 0x17 REL32 _FUN_00595930
extern "C" void __cdecl destroyObj8_9261a0(W39_CtorObj8* p, int arg) {
    if (p != 0) {
        p->m_ptr = &g_Ap_obj_c1ebf0;
        p->m_sub.getA(arg);
    }
}

// --- Wave 39: 39 B descending 40-byte-stride apply (tpl 0x007097f0) ---
extern "C" void __fastcall FUN_0092d060(void*);
// FUNCTION: SpinTires.exe 0x0092d1c0 _FUN_0092d1c0 size=39
// RELOC: 0x18 REL32 @FUN_0092d060@4
extern "C" void __cdecl FUN_0092d1c0(void* base, int count) {
    for (int i = count - 1; i >= 0; --i)
        FUN_0092d060((char*)base + (i * 5 * 8));
}

// Wave 39 skipped twin candidate (evidence only, not annotated):
// - 0x00934680 (103 B, shape twin 0x00688130 [90.2%]): register/schedule wall;
//   first differing instruction at +1 target `mov ebp,ecx; mov eax,[ebp]`
//   vs compiled `push ebx; mov ebp,ecx; mov edx,[ebp+4]`.

// ---------------------------------------------------------------------------
// Big-body twins in exe_ap (>128 B): TLS-arena release + global-allocator free.
// ---------------------------------------------------------------------------
namespace exe_ap_big {
extern "C" unsigned long g_TlsIdx_00CBA834;   // SpinTires.exe 0x00cba834
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern "C" u32 g_exe_00c9d034;                 // SpinTires.exe 0x00c9d034

namespace exe_q { struct TlsAllocHelper { void Alloc(void* p, u32 n); }; }

struct ApTlsArena {
    u8 m_pad00[8];
    u32 m_limit; // +0x08
    u32 m_cur;   // +0x0c
    u32 m_end;   // +0x10
    u32 m_guard; // +0x14
};
DECOMP_OFFSET_ASSERT(ApTlsArena, m_limit, 8);
DECOMP_OFFSET_ASSERT(ApTlsArena, m_cur, 0x0c);
DECOMP_OFFSET_ASSERT(ApTlsArena, m_guard, 0x14);
struct ApAlloc2 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(void* p, u32 size);
    virtual void Slot3();
    virtual void Deallocate(void* p, u32 size);
};
struct DestroyAp143 {
    void* m_data;   // +0x00
    u32 m_count;    // +0x04
    u32 m_capacity; // +0x08
    void* m_tail;   // +0x0c
    u32 m_n;        // +0x10
    void Destroy();
    void Destroy2();
};
DECOMP_OFFSET_ASSERT(DestroyAp143, m_n, 0x10);
void DestroyAp143::Destroy() {
    void* p = m_tail;
    if (p == m_data) { m_count = 0; }
    u32 n = m_n;
    ApTlsArena* a = (ApTlsArena*)TlsGetValue(g_TlsIdx_00CBA834);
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
        ((ApAlloc2*)&g_exe_00c9d034)->Deallocate(m_data, (cap & 0x3fffffffu) * 4u);
    }
    m_capacity = own;
    m_data = 0;
}

// FUNCTION: SpinTires.exe 0x00935b70 ?Destroy@DestroyAp143@exe_ap_big@@QAEXXZ size=143
// RELOC: 0x13 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x1e DIR32 __imp__TlsGetValue@4
// RELOC: 0x4f REL32 ?Alloc@TlsAllocHelper@exe_q@@QAEXPAXI@Z
// RELOC: 0x68 DIR32 _g_exe_00c9d034
// RELOC: 0x7d DIR32 _g_exe_00c9d034
// FUNCTION: SpinTires.exe 0x0093a8f0 ?Destroy2@DestroyAp143@exe_ap_big@@QAEXXZ size=143
// RELOC: 0x13 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x1e DIR32 __imp__TlsGetValue@4
// RELOC: 0x4f REL32 ?Alloc@TlsAllocHelper@exe_q@@QAEXPAXI@Z
// RELOC: 0x68 DIR32 _g_exe_00c9d034
// RELOC: 0x7d DIR32 _g_exe_00c9d034
void DestroyAp143::Destroy2() {
    void* p = m_tail;
    if (p == m_data) { m_count = 0; }
    u32 n = m_n;
    ApTlsArena* a = (ApTlsArena*)TlsGetValue(g_TlsIdx_00CBA834);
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
        ((ApAlloc2*)&g_exe_00c9d034)->Deallocate(m_data, (cap & 0x3fffffffu) * 4u);
    }
    m_capacity = own;
    m_data = 0;
}

struct ApTlsHeap {
    u8 m_pad00[0x08];   // +0x00..+0x07
    s32 m_limit;        // +0x08
    u32 m_bump;         // +0x0c
    u32 m_end;          // +0x10
    u32 m_last;         // +0x14
    void Shrink(void* p, u32 size);
};
DECOMP_OFFSET_ASSERT(ApTlsHeap, m_limit, 0x08);
DECOMP_OFFSET_ASSERT(ApTlsHeap, m_bump, 0x0c);
DECOMP_OFFSET_ASSERT(ApTlsHeap, m_last, 0x14);
struct SpanAp141 {
    u8* m_data;   // +0x00
    u32 m_04;     // +0x04
    u32 m_size;   // +0x08
    u8* m_0C;     // +0x0c
    u32 m_cap;    // +0x10
    void Release();
};
DECOMP_OFFSET_ASSERT(SpanAp141, m_0C, 0x0c);
DECOMP_OFFSET_ASSERT(SpanAp141, m_cap, 0x10);
// FUNCTION: SpinTires.exe 0x0093f4e0 ?Release@SpanAp141@exe_ap_big@@QAEXXZ size=141
// RELOC: 0x14 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x1e DIR32 __imp__TlsGetValue@4
// RELOC: 0x4d REL32 ?Alloc@TlsAllocHelper@exe_q@@QAEXPAXI@Z
// RELOC: 0x66 DIR32 _g_exe_00c9d034
// RELOC: 0x7a DIR32 _g_exe_00c9d034
void SpanAp141::Release() {
    void* p = m_0C;
    if (m_0C == m_data) {
        m_04 = 0;
    }
    u32 cap = m_cap;
    ApTlsHeap* h = (ApTlsHeap*)TlsGetValue(g_TlsIdx_00CBA834);
    u32 n = (cap * 16 + 0x7f) & ~0x7f;
    u32 a = (n + 0xf) & ~0xf;
    if ((s32)n > h->m_limit || (u32)p + a != h->m_bump || h->m_last == (u32)p) {
        ((exe_q::TlsAllocHelper*)h)->Alloc(p, a);
    } else {
        h->m_bump = (u32)p;
    }
    m_04 = 0;
    if ((m_size & 0x80000000) == 0) {
        ((ApAlloc2*)&g_exe_00c9d034)->Deallocate(m_data, (m_size & 0x3fffffff) * 16);
    }
    m_size = 0x80000000;
    m_data = 0;
}
} // namespace exe_ap_big
