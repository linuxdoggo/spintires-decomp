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
// Residue: target `test al, al` vs base `test eax, eax` (register/schedule).
// FUNCTION: SpinTires.exe 0x00939da0 ?NotEquals_939da0@Byte5@exe_ap@@QBE_NPBU12@@Z size=73
bool Byte5::NotEquals_939da0(const Byte5* other) const {
    int equal = m0 == other->m0 && m1 == other->m1 && m2 == other->m2 && m3 == other->m3 && other->m4 == m4;
    return equal == 0;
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
// Residue: target `mov eax, [esp+0x4]` vs base `mov edx, [esp+0xc]` (register/schedule).
// FUNCTION: SpinTires.exe 0x00925900 _Copy8If_925900 size=41
extern "C" void __cdecl Copy8If_925900(s32* dst, int count, const s32* src) {
    for (int i = 0; i < count; i++) {
        if (dst) {
            dst[0] = src[0];
            dst[1] = src[1];
        }
        dst += 2;
    }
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
// ---------------------------------------------------------------------------
