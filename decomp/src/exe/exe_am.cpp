#include "exe/exe_am.h"

#include <math.h>
#include <string.h>

// Data referenced by this unit (SpinTires.exe base 0x00400000). Every
// reference is pinned by an explicit // RELOC: line.

extern "C" u32 g_AM_Vtbl_c15b5c;  // SpinTires.exe 0x00c15b5c
extern "C" u32 g_AM_Vtbl_c15b74;  // SpinTires.exe 0x00c15b74
extern "C" u32 g_AM_Vtbl_c15b8c;  // SpinTires.exe 0x00c15b8c
extern "C" u32 g_AM_Vtbl_c15ba4;  // SpinTires.exe 0x00c15ba4
extern "C" u32 g_AM_Vtbl_c15bbc;  // SpinTires.exe 0x00c15bbc
extern "C" u32 g_AM_Vtbl_c15bd4;  // SpinTires.exe 0x00c15bd4
extern "C" u32 g_AM_Vtbl_c16078;  // SpinTires.exe 0x00c16078
extern "C" u32 g_AM_Vtbl_c160b8;  // SpinTires.exe 0x00c160b8
extern "C" u32 g_AM_Vtbl_c1620c;  // SpinTires.exe 0x00c1620c
extern "C" u32 g_AM_Vtbl_c1621c;  // SpinTires.exe 0x00c1621c
extern "C" u32 g_AM_Vtbl_c1622c;  // SpinTires.exe 0x00c1622c
extern "C" u32 g_AM_Vtbl_c16268;  // SpinTires.exe 0x00c16268
extern "C" u32 g_AM_Vtbl_c164c8;  // SpinTires.exe 0x00c164c8
extern "C" u32 g_AM_Vtbl_c15d58;  // SpinTires.exe 0x00c15d58
extern "C" u32 g_AM_Vtbl_c15d80;  // SpinTires.exe 0x00c15d80
extern "C" u32 g_AM_Vtbl_c1520c;  // SpinTires.exe 0x00c1520c
extern "C" u32 g_AM_Vtbl_c1526c;  // SpinTires.exe 0x00c1526c
extern "C" u32 g_AM_Vtbl_c15b40;  // SpinTires.exe 0x00c15b40
extern "C" u32 g_AM_Vtbl_c1623c;  // SpinTires.exe 0x00c1623c
extern "C" u32 g_AM_Vtbl_c164f0;  // SpinTires.exe 0x00c164f0
extern "C" u32 g_AM_Data_ccabdc;  // SpinTires.exe 0x00ccabdc
extern "C" u32 g_AM_Data_ccabd0;  // SpinTires.exe 0x00ccabd0
extern "C" u32 g_AM_Data_ca74dc;  // SpinTires.exe 0x00ca74dc

namespace exe_am {

// FUNCTION: SpinTires.exe 0x008c4260 ?Init800_8c4260@Range3@exe_am@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8c4260() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008c4300 ?Init800_8c4300@Range3@exe_am@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8c4300() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008c5560 ?Init800_8c5560@Range3@exe_am@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8c5560() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008c55f0 ?Init800_8c55f0@Range3@exe_am@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8c55f0() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008ccab0 ?Init800_8ccab0@Range3@exe_am@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8ccab0() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008ccb10 ?Init800_8ccb10@Range3@exe_am@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8ccb10() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008ccb60 ?Init800_8ccb60@Range3@exe_am@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8ccb60() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008ccf20 ?Init800_8ccf20@Range3@exe_am@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8ccf20() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008ccf40 ?Init800_8ccf40@Range3@exe_am@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8ccf40() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008ccf60 ?Init800_8ccf60@Range3@exe_am@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8ccf60() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008ced70 ?Init800_8ced70@Range3@exe_am@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8ced70() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008cf490 ?Init800_8cf490@Range3@exe_am@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8cf490() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008d0e00 ?Init800_8d0e00@Range3@exe_am@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8d0e00() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008d0e90 ?Init800_8d0e90@Range3@exe_am@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8d0e90() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008d1470 ?Init800_8d1470@Range3@exe_am@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8d1470() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008d1490 ?Init800_8d1490@Range3@exe_am@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8d1490() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008d2b30 ?Init800_8d2b30@Range3@exe_am@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8d2b30() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008d2bd0 ?Init800_8d2bd0@Range3@exe_am@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8d2bd0() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008d2e90 ?Init800_8d2e90@Range3@exe_am@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8d2e90() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008d2ed0 ?Init800_8d2ed0@Range3@exe_am@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8d2ed0() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008d45f0 ?Init800_8d45f0@Range3@exe_am@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8d45f0() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008d4720 ?Init800_8d4720@Range3@exe_am@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8d4720() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008d7b80 ?Init800_8d7b80@Range3@exe_am@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8d7b80() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008d7ea0 ?Init800_8d7ea0@Range3@exe_am@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8d7ea0() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008d8e60 ?Init800_8d8e60@Range3@exe_am@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8d8e60() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008d8fa0 ?Init800_8d8fa0@Range3@exe_am@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8d8fa0() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008db0f0 ?Init800_8db0f0@Range3@exe_am@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8db0f0() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008db680 ?Init800_8db680@Range3@exe_am@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8db680() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008db6a0 ?Init800_8db6a0@Range3@exe_am@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8db6a0() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008dbed0 ?Init800_8dbed0@Range3@exe_am@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8dbed0() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008dbfa0 ?Init800_8dbfa0@Range3@exe_am@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8dbfa0() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008dcfc0 ?Init800_8dcfc0@Range3@exe_am@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8dcfc0() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008dd510 ?Init800_8dd510@Range3@exe_am@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8dd510() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008dd560 ?Init800_8dd560@Range3@exe_am@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8dd560() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008dd760 ?Init800_8dd760@Range3@exe_am@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8dd760() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008dddc0 ?Init800_8dddc0@Range3@exe_am@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8dddc0() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008dddf0 ?Init800_8dddf0@Range3@exe_am@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8dddf0() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008dde10 ?Init800_8dde10@Range3@exe_am@@QAEAAU12@XZ size=23
Range3& Range3::Init800_8dde10() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008cf530 ?InitFF_8cf530@Range3@exe_am@@QAEAAU12@XZ size=23
Range3& Range3::InitFF_8cf530() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0xffffffff;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008d3040 ?InitFF_8d3040@Range3@exe_am@@QAEAAU12@XZ size=23
Range3& Range3::InitFF_8d3040() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0xffffffff;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008d6040 ?InitFF_8d6040@Range3@exe_am@@QAEAAU12@XZ size=23
Range3& Range3::InitFF_8d6040() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0xffffffff;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008d6060 ?InitFF_8d6060@Range3@exe_am@@QAEAAU12@XZ size=23
Range3& Range3::InitFF_8d6060() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0xffffffff;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008d8170 ?InitFF_8d8170@Range3@exe_am@@QAEAAU12@XZ size=23
Range3& Range3::InitFF_8d8170() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0xffffffff;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008d82b0 ?InitFF_8d82b0@Range3@exe_am@@QAEAAU12@XZ size=23
Range3& Range3::InitFF_8d82b0() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0xffffffff;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008dc840 ?InitFF_8dc840@Range3@exe_am@@QAEAAU12@XZ size=23
Range3& Range3::InitFF_8dc840() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0xffffffff;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008dc860 ?InitFF_8dc860@Range3@exe_am@@QAEAAU12@XZ size=23
Range3& Range3::InitFF_8dc860() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0xffffffff;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008dcf20 ?InitFF_8dcf20@Range3@exe_am@@QAEAAU12@XZ size=23
Range3& Range3::InitFF_8dcf20() {
    m_begin = 0;
    m_size = 0;
    m_limit = 0xffffffff;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008c0190 ?Cap30_8c0190@Range3@exe_am@@QBEIXZ size=9
u32 Range3::Cap30_8c0190() const {
    return m_limit & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x008c43a0 ?Cap30_8c43a0@Range3@exe_am@@QBEIXZ size=9
u32 Range3::Cap30_8c43a0() const {
    return m_limit & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x008c43d0 ?Cap30_8c43d0@Range3@exe_am@@QBEIXZ size=9
u32 Range3::Cap30_8c43d0() const {
    return m_limit & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x008c55b0 ?Cap30_8c55b0@Range3@exe_am@@QBEIXZ size=9
u32 Range3::Cap30_8c55b0() const {
    return m_limit & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x008ccbc0 ?Cap30_8ccbc0@Range3@exe_am@@QBEIXZ size=9
u32 Range3::Cap30_8ccbc0() const {
    return m_limit & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x008ccc00 ?Cap30_8ccc00@Range3@exe_am@@QBEIXZ size=9
u32 Range3::Cap30_8ccc00() const {
    return m_limit & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x008ccc60 ?Cap30_8ccc60@Range3@exe_am@@QBEIXZ size=9
u32 Range3::Cap30_8ccc60() const {
    return m_limit & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x008cce20 ?Cap30_8cce20@Range3@exe_am@@QBEIXZ size=9
u32 Range3::Cap30_8cce20() const {
    return m_limit & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x008cedf0 ?Cap30_8cedf0@Range3@exe_am@@QBEIXZ size=9
u32 Range3::Cap30_8cedf0() const {
    return m_limit & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x008d0f60 ?Cap30_8d0f60@Range3@exe_am@@QBEIXZ size=9
u32 Range3::Cap30_8d0f60() const {
    return m_limit & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x008d0ff0 ?Cap30_8d0ff0@Range3@exe_am@@QBEIXZ size=9
u32 Range3::Cap30_8d0ff0() const {
    return m_limit & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x008d1420 ?Cap30_8d1420@Range3@exe_am@@QBEIXZ size=9
u32 Range3::Cap30_8d1420() const {
    return m_limit & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x008d2e30 ?Cap30_8d2e30@Range3@exe_am@@QBEIXZ size=9
u32 Range3::Cap30_8d2e30() const {
    return m_limit & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x008d4640 ?Cap30_8d4640@Range3@exe_am@@QBEIXZ size=9
u32 Range3::Cap30_8d4640() const {
    return m_limit & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x008d7cc0 ?Cap30_8d7cc0@Range3@exe_am@@QBEIXZ size=9
u32 Range3::Cap30_8d7cc0() const {
    return m_limit & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x008db1c0 ?Cap30_8db1c0@Range3@exe_am@@QBEIXZ size=9
u32 Range3::Cap30_8db1c0() const {
    return m_limit & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x008dbf20 ?Cap30_8dbf20@Range3@exe_am@@QBEIXZ size=9
u32 Range3::Cap30_8dbf20() const {
    return m_limit & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x008dd6f0 ?Cap30_8dd6f0@Range3@exe_am@@QBEIXZ size=9
u32 Range3::Cap30_8dd6f0() const {
    return m_limit & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x008dd720 ?Cap30_8dd720@Range3@exe_am@@QBEIXZ size=9
u32 Range3::Cap30_8dd720() const {
    return m_limit & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x008dd740 ?Cap30_8dd740@Range3@exe_am@@QBEIXZ size=9
u32 Range3::Cap30_8dd740() const {
    return m_limit & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x008dd890 ?Cap30_8dd890@Range3@exe_am@@QBEIXZ size=9
u32 Range3::Cap30_8dd890() const {
    return m_limit & 0x3fffffff;
}

// FUNCTION: SpinTires.exe 0x008c4ed0 ?ClearSize_8c4ed0@Range3@exe_am@@QAEXXZ size=8
void Range3::ClearSize_8c4ed0() {
    m_size = 0;
}

// FUNCTION: SpinTires.exe 0x008c4ee0 ?ClearSize_8c4ee0@Range3@exe_am@@QAEXXZ size=8
void Range3::ClearSize_8c4ee0() {
    m_size = 0;
}

// FUNCTION: SpinTires.exe 0x008c5610 ?ClearSize_8c5610@Range3@exe_am@@QAEXXZ size=8
void Range3::ClearSize_8c5610() {
    m_size = 0;
}

// FUNCTION: SpinTires.exe 0x008ccf80 ?ClearSize_8ccf80@Range3@exe_am@@QAEXXZ size=8
void Range3::ClearSize_8ccf80() {
    m_size = 0;
}

// FUNCTION: SpinTires.exe 0x008cd030 ?ClearSize_8cd030@Range3@exe_am@@QAEXXZ size=8
void Range3::ClearSize_8cd030() {
    m_size = 0;
}

// FUNCTION: SpinTires.exe 0x008cd140 ?ClearSize_8cd140@Range3@exe_am@@QAEXXZ size=8
void Range3::ClearSize_8cd140() {
    m_size = 0;
}

// FUNCTION: SpinTires.exe 0x008cee00 ?ClearSize_8cee00@Range3@exe_am@@QAEXXZ size=8
void Range3::ClearSize_8cee00() {
    m_size = 0;
}

// FUNCTION: SpinTires.exe 0x008d14b0 ?ClearSize_8d14b0@Range3@exe_am@@QAEXXZ size=8
void Range3::ClearSize_8d14b0() {
    m_size = 0;
}

// FUNCTION: SpinTires.exe 0x008d1580 ?ClearSize_8d1580@Range3@exe_am@@QAEXXZ size=8
void Range3::ClearSize_8d1580() {
    m_size = 0;
}

// FUNCTION: SpinTires.exe 0x008d2e40 ?ClearSize_8d2e40@Range3@exe_am@@QAEXXZ size=8
void Range3::ClearSize_8d2e40() {
    m_size = 0;
}

// FUNCTION: SpinTires.exe 0x008d2ef0 ?ClearSize_8d2ef0@Range3@exe_am@@QAEXXZ size=8
void Range3::ClearSize_8d2ef0() {
    m_size = 0;
}

// FUNCTION: SpinTires.exe 0x008d4770 ?ClearSize_8d4770@Range3@exe_am@@QAEXXZ size=8
void Range3::ClearSize_8d4770() {
    m_size = 0;
}

// FUNCTION: SpinTires.exe 0x008d7f40 ?ClearSize_8d7f40@Range3@exe_am@@QAEXXZ size=8
void Range3::ClearSize_8d7f40() {
    m_size = 0;
}

// FUNCTION: SpinTires.exe 0x008d8140 ?ClearSize_8d8140@Range3@exe_am@@QAEXXZ size=8
void Range3::ClearSize_8d8140() {
    m_size = 0;
}

// FUNCTION: SpinTires.exe 0x008d8ff0 ?ClearSize_8d8ff0@Range3@exe_am@@QAEXXZ size=8
void Range3::ClearSize_8d8ff0() {
    m_size = 0;
}

// FUNCTION: SpinTires.exe 0x008db700 ?ClearSize_8db700@Range3@exe_am@@QAEXXZ size=8
void Range3::ClearSize_8db700() {
    m_size = 0;
}

// FUNCTION: SpinTires.exe 0x008dc000 ?ClearSize_8dc000@Range3@exe_am@@QAEXXZ size=8
void Range3::ClearSize_8dc000() {
    m_size = 0;
}

// FUNCTION: SpinTires.exe 0x008dd820 ?ClearSize_8dd820@Range3@exe_am@@QAEXXZ size=8
void Range3::ClearSize_8dd820() {
    m_size = 0;
}

// FUNCTION: SpinTires.exe 0x008de2a0 ?ClearSize_8de2a0@Range3@exe_am@@QAEXXZ size=8
void Range3::ClearSize_8de2a0() {
    m_size = 0;
}

// FUNCTION: SpinTires.exe 0x008de2b0 ?ClearSize_8de2b0@Range3@exe_am@@QAEXXZ size=8
void Range3::ClearSize_8de2b0() {
    m_size = 0;
}

// FUNCTION: SpinTires.exe 0x008de2c0 ?ClearSize_8de2c0@Range3@exe_am@@QAEXXZ size=8
void Range3::ClearSize_8de2c0() {
    m_size = 0;
}

// FUNCTION: SpinTires.exe 0x008c8470 ?At_8c8470@Range3@exe_am@@QAEPAHH@Z size=12
s32* Range3::At_8c8470(int index) {
    return m_begin + index;
}

// FUNCTION: SpinTires.exe 0x008ceda0 ?At_8ceda0@Range3@exe_am@@QAEPAHH@Z size=12
s32* Range3::At_8ceda0(int index) {
    return m_begin + index;
}

// FUNCTION: SpinTires.exe 0x008d0f40 ?At_8d0f40@Range3@exe_am@@QAEPAHH@Z size=12
s32* Range3::At_8d0f40(int index) {
    return m_begin + index;
}

// FUNCTION: SpinTires.exe 0x008d2b60 ?At_8d2b60@Range3@exe_am@@QAEPAHH@Z size=12
s32* Range3::At_8d2b60(int index) {
    return m_begin + index;
}

// FUNCTION: SpinTires.exe 0x008d7ae0 ?At_8d7ae0@Range3@exe_am@@QAEPAHH@Z size=12
s32* Range3::At_8d7ae0(int index) {
    return m_begin + index;
}

// FUNCTION: SpinTires.exe 0x008d7af0 ?At_8d7af0@Range3@exe_am@@QAEPAHH@Z size=12
s32* Range3::At_8d7af0(int index) {
    return m_begin + index;
}

// FUNCTION: SpinTires.exe 0x008d7bb0 ?At_8d7bb0@Range3@exe_am@@QAEPAHH@Z size=12
s32* Range3::At_8d7bb0(int index) {
    return m_begin + index;
}

// FUNCTION: SpinTires.exe 0x008d7bd0 ?At_8d7bd0@Range3@exe_am@@QAEPAHH@Z size=12
s32* Range3::At_8d7bd0(int index) {
    return m_begin + index;
}

// FUNCTION: SpinTires.exe 0x008d8e90 ?At_8d8e90@Range3@exe_am@@QAEPAHH@Z size=12
s32* Range3::At_8d8e90(int index) {
    return m_begin + index;
}

// FUNCTION: SpinTires.exe 0x008db120 ?At_8db120@Range3@exe_am@@QAEPAHH@Z size=12
s32* Range3::At_8db120(int index) {
    return m_begin + index;
}

// FUNCTION: SpinTires.exe 0x008dbf00 ?At_8dbf00@Range3@exe_am@@QAEPAHH@Z size=12
s32* Range3::At_8dbf00(int index) {
    return m_begin + index;
}

// FUNCTION: SpinTires.exe 0x008dd540 ?At_8dd540@Range3@exe_am@@QAEPAHH@Z size=12
s32* Range3::At_8dd540(int index) {
    return m_begin + index;
}

// FUNCTION: SpinTires.exe 0x008c00b0 ?CheckLE_8c00b0@Range3@exe_am@@QBEPA_NPA_NH@Z size=19
bool* Range3::CheckLE_8c00b0(bool* result, int index) const {
    *result = index <= (int)m_limit;
    return result;
}

// FUNCTION: SpinTires.exe 0x008cf380 ?CheckLE_8cf380@Range3@exe_am@@QBEPA_NPA_NH@Z size=19
bool* Range3::CheckLE_8cf380(bool* result, int index) const {
    *result = index <= (int)m_limit;
    return result;
}

// FUNCTION: SpinTires.exe 0x008d1450 ?CheckLE_8d1450@Range3@exe_am@@QBEPA_NPA_NH@Z size=19
bool* Range3::CheckLE_8d1450(bool* result, int index) const {
    *result = index <= (int)m_limit;
    return result;
}

// FUNCTION: SpinTires.exe 0x008d5850 ?CheckLE_8d5850@Range3@exe_am@@QBEPA_NPA_NH@Z size=19
bool* Range3::CheckLE_8d5850(bool* result, int index) const {
    *result = index <= (int)m_limit;
    return result;
}

// FUNCTION: SpinTires.exe 0x008d7df0 ?CheckLE_8d7df0@Range3@exe_am@@QBEPA_NPA_NH@Z size=19
bool* Range3::CheckLE_8d7df0(bool* result, int index) const {
    *result = index <= (int)m_limit;
    return result;
}

// FUNCTION: SpinTires.exe 0x008d7e50 ?CheckLE_8d7e50@Range3@exe_am@@QBEPA_NPA_NH@Z size=19
bool* Range3::CheckLE_8d7e50(bool* result, int index) const {
    *result = index <= (int)m_limit;
    return result;
}

// FUNCTION: SpinTires.exe 0x008d7e80 ?CheckLE_8d7e80@Range3@exe_am@@QBEPA_NPA_NH@Z size=19
bool* Range3::CheckLE_8d7e80(bool* result, int index) const {
    *result = index <= (int)m_limit;
    return result;
}

// FUNCTION: SpinTires.exe 0x008dd0c0 ?CheckLE_8dd0c0@Range3@exe_am@@QBEPA_NPA_NH@Z size=19
bool* Range3::CheckLE_8dd0c0(bool* result, int index) const {
    *result = index <= (int)m_limit;
    return result;
}

// FUNCTION: SpinTires.exe 0x008d1430 ?Mask31Size_8d1430@Range3@exe_am@@QBEIXZ size=9
u32 Range3::Mask31Size_8d1430() const {
    return (u32)m_size & 0x7fffffff;
}

// FUNCTION: SpinTires.exe 0x008dcf50 ?Mask31Size_8dcf50@Range3@exe_am@@QBEIXZ size=9
u32 Range3::Mask31Size_8dcf50() const {
    return (u32)m_size & 0x7fffffff;
}

// FUNCTION: SpinTires.exe 0x008dcf60 ?NextCap31_8dcf60@Range3@exe_am@@QBEIXZ size=10
u32 Range3::NextCap31_8dcf60() const {
    return (m_limit + 1) & 0x7fffffff;
}

// FUNCTION: SpinTires.exe 0x008d7f30 ?SetSize_8d7f30@Range3@exe_am@@QAEXH@Z size=10
void Range3::SetSize_8d7f30(s32 v) {
    m_size = v;
}

// FUNCTION: SpinTires.exe 0x008d7ee0 ?SubSize_8d7ee0@Range3@exe_am@@QAEXH@Z size=10
void Range3::SubSize_8d7ee0(s32 v) {
    m_size -= v;
}

// FUNCTION: SpinTires.exe 0x008dde30 ?SubSize_8dde30@Range3@exe_am@@QAEXH@Z size=10
void Range3::SubSize_8dde30(s32 v) {
    m_size -= v;
}

// FUNCTION: SpinTires.exe 0x008c4290 ?Init_8c4290@Range3@exe_am@@QAEXPAHHI@Z size=23
void Range3::Init_8c4290(s32* begin, s32 size, u32 limit) {
    m_begin = begin;
    m_size = size;
    m_limit = limit;
}

// FUNCTION: SpinTires.exe 0x008c4330 ?Init_8c4330@Range3@exe_am@@QAEXPAHHI@Z size=23
void Range3::Init_8c4330(s32* begin, s32 size, u32 limit) {
    m_begin = begin;
    m_size = size;
    m_limit = limit;
}

// FUNCTION: SpinTires.exe 0x008dd790 ?Init_8dd790@Range3@exe_am@@QAEXPAHHI@Z size=23
void Range3::Init_8dd790(s32* begin, s32 size, u32 limit) {
    m_begin = begin;
    m_size = size;
    m_limit = limit;
}

// FUNCTION: SpinTires.exe 0x008d7c10 ?InitOr_8d7c10@Range3@exe_am@@QAEAAU12@PAHHI@Z size=31
Range3& Range3::InitOr_8d7c10(s32* begin, s32 size, u32 limit) {
    m_begin = begin;
    m_size = size;
    m_limit = limit | 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008d7c90 ?InitOr_8d7c90@Range3@exe_am@@QAEAAU12@PAHHI@Z size=31
Range3& Range3::InitOr_8d7c90(s32* begin, s32 size, u32 limit) {
    m_begin = begin;
    m_size = size;
    m_limit = limit | 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008d7fd0 ?InitOr_8d7fd0@Range3@exe_am@@QAEAAU12@PAHHI@Z size=31
Range3& Range3::InitOr_8d7fd0(s32* begin, s32 size, u32 limit) {
    m_begin = begin;
    m_size = size;
    m_limit = limit | 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008d7ff0 ?InitOr_8d7ff0@Range3@exe_am@@QAEAAU12@PAHHI@Z size=31
Range3& Range3::InitOr_8d7ff0(s32* begin, s32 size, u32 limit) {
    m_begin = begin;
    m_size = size;
    m_limit = limit | 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008ddc90 ?InitOr_8ddc90@Range3@exe_am@@QAEAAU12@PAHHI@Z size=31
Range3& Range3::InitOr_8ddc90(s32* begin, s32 size, u32 limit) {
    m_begin = begin;
    m_size = size;
    m_limit = limit | 0x80000000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008d8330 ?InitOrVoid_8d8330@Range3@exe_am@@QAEXPAHHI@Z size=28
void Range3::InitOrVoid_8d8330(s32* begin, s32 size, u32 limit) {
    m_begin = begin;
    m_size = size;
    m_limit = limit | 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008dd450 ?InitOrDec_8dd450@Range3@exe_am@@QAEXPAHHI@Z size=30
void Range3::InitOrDec_8dd450(s32* begin, s32 size, u32 limit) {
    m_begin = begin;
    m_size = size | 0x80000000;
    m_limit = limit - 1;
}

// FUNCTION: SpinTires.exe 0x008d7b00 ?Last_8d7b00@Range3@exe_am@@QBEPAHXZ size=10
s32* Range3::Last_8d7b00() const {
    return m_begin + m_size - 1;
}

// FUNCTION: SpinTires.exe 0x008dd360 ?Total12_8dd360@Range3@exe_am@@QBEHXZ size=12
s32 Range3::Total12_8dd360() const {
    return (m_limit + 1) * 12;
}

// FUNCTION: SpinTires.exe 0x008ddb30 ?Count8_8ddb30@Range3@exe_am@@QBEHXZ size=19
int Range3::Count8_8ddb30() const {
    return ((m_size + 7) & ~7) / 8;
}

// FUNCTION: SpinTires.exe 0x008db3e0 ?SetBegin_8db3e0@Range3@exe_am@@QAEAAU12@PAH@Z size=11
Range3& Range3::SetBegin_8db3e0(s32* v) {
    m_begin = v;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008c0090 ?GetValue_8c0090@Pair8Array@exe_am@@QAEHH@Z size=12
s32 Pair8Array::GetValue_8c0090(int index) {
    return m_items[index].m_value;
}

// FUNCTION: SpinTires.exe 0x008d7e30 ?GetValue_8d7e30@Pair8Array@exe_am@@QAEHH@Z size=12
s32 Pair8Array::GetValue_8d7e30(int index) {
    return m_items[index].m_value;
}

// FUNCTION: SpinTires.exe 0x008c00a0 ?GetExtra_8c00a0@Pair8Array@exe_am@@QAEHH@Z size=13
s32 Pair8Array::GetExtra_8c00a0(int index) {
    return m_items[index].m_extra;
}

// FUNCTION: SpinTires.exe 0x008cf350 ?GetExtra_8cf350@Pair8Array@exe_am@@QAEHH@Z size=13
s32 Pair8Array::GetExtra_8cf350(int index) {
    return m_items[index].m_extra;
}

// FUNCTION: SpinTires.exe 0x008d1440 ?GetExtra_8d1440@Pair8Array@exe_am@@QAEHH@Z size=13
s32 Pair8Array::GetExtra_8d1440(int index) {
    return m_items[index].m_extra;
}

// FUNCTION: SpinTires.exe 0x008d7de0 ?GetExtra_8d7de0@Pair8Array@exe_am@@QAEHH@Z size=13
s32 Pair8Array::GetExtra_8d7de0(int index) {
    return m_items[index].m_extra;
}

// FUNCTION: SpinTires.exe 0x008d7e40 ?GetExtra_8d7e40@Pair8Array@exe_am@@QAEHH@Z size=13
s32 Pair8Array::GetExtra_8d7e40(int index) {
    return m_items[index].m_extra;
}

// FUNCTION: SpinTires.exe 0x008d7e70 ?GetExtra_8d7e70@Pair8Array@exe_am@@QAEHH@Z size=13
s32 Pair8Array::GetExtra_8d7e70(int index) {
    return m_items[index].m_extra;
}

// FUNCTION: SpinTires.exe 0x008cf360 ?SetExtra_8cf360@Pair8Array@exe_am@@QAEXHH@Z size=17
void Pair8Array::SetExtra_8cf360(int index, s32 v) {
    m_items[index].m_extra = v;
}

// FUNCTION: SpinTires.exe 0x008c4220 ?AtPtr_8c4220@Pair8Array@exe_am@@QAEPAUPair8@2@H@Z size=12
Pair8* Pair8Array::AtPtr_8c4220(int index) {
    return m_items + index;
}

// FUNCTION: SpinTires.exe 0x008d0e50 ?End16_8d0e50@ByteVec@exe_am@@QAEPAEXZ size=9
u8* ByteVec::End16_8d0e50() {
    return m_base + (m_count << 4);
}

// FUNCTION: SpinTires.exe 0x008cca60 ?At16_8cca60@ByteVec@exe_am@@QAEPAEH@Z size=12
u8* ByteVec::At16_8cca60(int index) {
    return m_base + (index << 4);
}

// FUNCTION: SpinTires.exe 0x008ccae0 ?At16_8ccae0@ByteVec@exe_am@@QAEPAEH@Z size=12
u8* ByteVec::At16_8ccae0(int index) {
    return m_base + (index << 4);
}

// FUNCTION: SpinTires.exe 0x008ccaf0 ?At16_8ccaf0@ByteVec@exe_am@@QAEPAEH@Z size=12
u8* ByteVec::At16_8ccaf0(int index) {
    return m_base + (index << 4);
}

// FUNCTION: SpinTires.exe 0x008ccb40 ?At16_8ccb40@ByteVec@exe_am@@QAEPAEH@Z size=12
u8* ByteVec::At16_8ccb40(int index) {
    return m_base + (index << 4);
}

// FUNCTION: SpinTires.exe 0x008dd590 ?At16_8dd590@ByteVec@exe_am@@QAEPAEH@Z size=12
u8* ByteVec::At16_8dd590(int index) {
    return m_base + (index << 4);
}

// FUNCTION: SpinTires.exe 0x008dd5b0 ?At16_8dd5b0@ByteVec@exe_am@@QAEPAEH@Z size=12
u8* ByteVec::At16_8dd5b0(int index) {
    return m_base + (index << 4);
}

// FUNCTION: SpinTires.exe 0x008c4240 ?At32_8c4240@ByteVec@exe_am@@QAEPAEH@Z size=12
u8* ByteVec::At32_8c4240(int index) {
    return m_base + (index << 5);
}

// FUNCTION: SpinTires.exe 0x008c5590 ?At32_8c5590@ByteVec@exe_am@@QAEPAEH@Z size=12
u8* ByteVec::At32_8c5590(int index) {
    return m_base + (index << 5);
}

// FUNCTION: SpinTires.exe 0x008dc8f0 ?Is6_8dc8f0@TypeObj@exe_am@@QBEPA_NPA_N@Z size=15
bool* TypeObj::Is6_8dc8f0(bool* result) const {
    *result = m_type == 6;
    return result;
}

// FUNCTION: SpinTires.exe 0x008dc900 ?Is9_8dc900@TypeObj@exe_am@@QBEPA_NPA_N@Z size=15
bool* TypeObj::Is9_8dc900(bool* result) const {
    *result = m_type == 9;
    return result;
}

// FUNCTION: SpinTires.exe 0x008dc910 ?Is8_8dc910@TypeObj@exe_am@@QBEPA_NPA_N@Z size=15
bool* TypeObj::Is8_8dc910(bool* result) const {
    *result = m_type == 8;
    return result;
}

// FUNCTION: SpinTires.exe 0x008dc920 ?Is1_8dc920@TypeObj@exe_am@@QBEPA_NPA_N@Z size=15
bool* TypeObj::Is1_8dc920(bool* result) const {
    *result = m_type == 1;
    return result;
}

// FUNCTION: SpinTires.exe 0x008dc930 ?Is3_8dc930@TypeObj@exe_am@@QBEPA_NPA_N@Z size=15
bool* TypeObj::Is3_8dc930(bool* result) const {
    *result = m_type == 3;
    return result;
}

// FUNCTION: SpinTires.exe 0x008cff50 ?Init_8cff50@Pair2@exe_am@@QAEAAU12@HH@Z size=18
Pair2& Pair2::Init_8cff50(s32 a, s32 b) {
    m_a = a;
    m_b = b;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008d3250 ?Init_8d3250@Pair2@exe_am@@QAEAAU12@HH@Z size=18
Pair2& Pair2::Init_8d3250(s32 a, s32 b) {
    m_a = a;
    m_b = b;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008dc980 ?Init_8dc980@Pair2@exe_am@@QAEAAU12@HH@Z size=18
Pair2& Pair2::Init_8dc980(s32 a, s32 b) {
    m_a = a;
    m_b = b;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008d3270 ?InitFrom_8d3270@Pair2@exe_am@@QAEXPAU12@@Z size=17
void Pair2::InitFrom_8d3270(Pair2* src) {
    m_a = src->m_a;
    m_b = src->m_b;
}

// FUNCTION: SpinTires.exe 0x008d3f30 ?Set_8d3f30@Pair2@exe_am@@QAEXHH@Z size=16
void Pair2::Set_8d3f30(s32 a, s32 b) {
    m_a = a;
    m_b = b;
}

// FUNCTION: SpinTires.exe 0x008cb8a0 ?ClearZero_8cb8a0@Pair2@exe_am@@QAEXXZ size=14
void Pair2::ClearZero_8cb8a0() {
    m_a = 0;
    m_b = 0;
}

// FUNCTION: SpinTires.exe 0x008cb8b0 ?InitZero_8cb8b0@Pair2@exe_am@@QAEAAU12@XZ size=16
Pair2& Pair2::InitZero_8cb8b0() {
    m_a = 0;
    m_b = 0;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008db910 ?AssignFirst_8db910@Pair2@exe_am@@QAEAAU12@PAU12@@Z size=13
Pair2& Pair2::AssignFirst_8db910(Pair2* src) {
    m_a = src->m_a;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008db060 ?Eq_8db060@Pair2@exe_am@@QBEPA_NPA_NH@Z size=18
bool* Pair2::Eq_8db060(bool* result, s32 v) const {
    *result = m_a == v;
    return result;
}

// FUNCTION: SpinTires.exe 0x008d2ba0 ?Init_8d2ba0@Single@exe_am@@QAEAAU12@XZ size=9
Single& Single::Init_8d2ba0() {
    m_value = 0;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008db140 ?Init_8db140@Single@exe_am@@QAEAAU12@XZ size=9
Single& Single::Init_8db140() {
    m_value = 0;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008daff0 ?Set_8daff0@Single@exe_am@@QAEXH@Z size=9
void Single::Set_8daff0(s32 v) {
    m_value = v;
}

// FUNCTION: SpinTires.exe 0x008db050 ?Set_8db050@Single@exe_am@@QAEXH@Z size=9
void Single::Set_8db050(s32 v) {
    m_value = v;
}

// FUNCTION: SpinTires.exe 0x008db490 ?IsEmpty_8db490@Single@exe_am@@QBE_NXZ size=8
bool Single::IsEmpty_8db490() const {
    return m_value == 0;
}

// FUNCTION: SpinTires.exe 0x008ddb50 ?AddGet_8ddb50@Single@exe_am@@QBEHH@Z size=9
s32 Single::AddGet_8ddb50(s32 v) const {
    return m_value + v;
}

// FUNCTION: SpinTires.exe 0x008cca80 ?At12_8cca80@ElemArray@exe_am@@QAEPAUElem12@2@H@Z size=15
Elem12* ElemArray::At12_8cca80(int index) {
    return (Elem12*)m_items + index;
}

// FUNCTION: SpinTires.exe 0x008d0ec0 ?At12_8d0ec0@ElemArray@exe_am@@QAEPAUElem12@2@H@Z size=15
Elem12* ElemArray::At12_8d0ec0(int index) {
    return (Elem12*)m_items + index;
}

// FUNCTION: SpinTires.exe 0x008ccbb0 ?End20_8ccbb0@ElemArray@exe_am@@QAEPAUElem20@2@XZ size=12
Elem20* ElemArray::End20_8ccbb0() {
    return (Elem20*)m_items + m_count;
}

// FUNCTION: SpinTires.exe 0x008d0ee0 ?End12_8d0ee0@ElemArray@exe_am@@QAEPAUElem12@2@XZ size=12
Elem12* ElemArray::End12_8d0ee0() {
    return (Elem12*)m_items + m_count;
}

// FUNCTION: SpinTires.exe 0x008d4630 ?End8_8d4630@ElemArray@exe_am@@QAEPAUElem8@2@XZ size=9
Elem8* ElemArray::End8_8d4630() {
    return (Elem8*)m_items + m_count;
}

// FUNCTION: SpinTires.exe 0x008dcff0 ?Last12_8dcff0@ElemArray@exe_am@@QAEPAUElem12@2@XZ size=13
Elem12* ElemArray::Last12_8dcff0() {
    return (Elem12*)m_items + m_count - 1;
}

// FUNCTION: SpinTires.exe 0x008c0120 ?FindNext_8c0120@Search8@exe_am@@QBEHH@Z size=33
int Search8::FindNext_8c0120(int index) const {
    int i = index + 1;
    if (i > m_count) {
        return i;
    }
    Elem8* p = m_items + i;
    do {
        if (p->m_key != -1) {
            return i;
        }
        p++;
    } while (++i <= m_count);
    return i;
}

// FUNCTION: SpinTires.exe 0x008cf570 ?FindNext_8cf570@Search8@exe_am@@QBEHH@Z size=33
int Search8::FindNext_8cf570(int index) const {
    int i = index + 1;
    if (i > m_count) {
        return i;
    }
    Elem8* p = m_items + i;
    do {
        if (p->m_key != -1) {
            return i;
        }
        p++;
    } while (++i <= m_count);
    return i;
}

// FUNCTION: SpinTires.exe 0x008d1930 ?FindNext_8d1930@Search8@exe_am@@QBEHH@Z size=33
int Search8::FindNext_8d1930(int index) const {
    int i = index + 1;
    if (i > m_count) {
        return i;
    }
    Elem8* p = m_items + i;
    do {
        if (p->m_key != -1) {
            return i;
        }
        p++;
    } while (++i <= m_count);
    return i;
}

// FUNCTION: SpinTires.exe 0x008d81d0 ?FindNext_8d81d0@Search8@exe_am@@QBEHH@Z size=33
int Search8::FindNext_8d81d0(int index) const {
    int i = index + 1;
    if (i > m_count) {
        return i;
    }
    Elem8* p = m_items + i;
    do {
        if (p->m_key != -1) {
            return i;
        }
        p++;
    } while (++i <= m_count);
    return i;
}

// FUNCTION: SpinTires.exe 0x008d7d80 ?CheckGt_8d7d80@Count9C@exe_am@@QBEPA_NPA_N@Z size=19
bool* Count9C::CheckGt_8d7d80(bool* result) const {
    *result = m_count > 0;
    return result;
}

// FUNCTION: SpinTires.exe 0x008d7b20 ?Init_8d7b20@Wide5@exe_am@@QAEAAU12@XZ size=19
Wide5& Wide5::Init_8d7b20() {
    m_v0 = 0;
    m_v4 = 0;
    m_v8 = 0;
    m_vC = 0;
    m_v10 = 0;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008dc960 ?Init_8dc960@Wide4@exe_am@@QAEAAU12@XZ size=16
Wide4& Wide4::Init_8dc960() {
    m_v0 = 0;
    m_v4 = 0;
    m_v8 = 0;
    m_vC = 0;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008d3320 ?Init_8d3320@Tail2@exe_am@@QAEAAU12@XZ size=11
Tail2& Tail2::Init_8d3320() {
    m_v8 = 0;
    m_vC = 0;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008db000 ?And_8db000@MaskObj@exe_am@@QBEII@Z size=9
u32 MaskObj::And_8db000(u32 mask) const {
    return m_value & mask;
}

// FUNCTION: SpinTires.exe 0x008db010 ?TestAnd_8db010@MaskObj@exe_am@@QBE_NI@Z size=15
bool MaskObj::TestAnd_8db010(u32 mask) const {
    return (m_value & mask) != 0;
}

// FUNCTION: SpinTires.exe 0x008db020 ?TestAnd_8db020@MaskObj@exe_am@@QBE_NI@Z size=15
bool MaskObj::TestAnd_8db020(u32 mask) const {
    return (m_value & mask) != 0;
}

// FUNCTION: SpinTires.exe 0x008d7b70 ?CheckEmpty_8d7b70@Count10@exe_am@@QBEPA_NPA_N@Z size=16
bool* Count10::CheckEmpty_8d7b70(bool* result) const {
    *result = m_count == 0;
    return result;
}

// FUNCTION: SpinTires.exe 0x008dce30 ?Assign_8dce30@Triple3@exe_am@@QAEXPAU12@H@Z size=24
void Triple3::Assign_8dce30(Triple3* src, s32 c) {
    m_a = src->m_a;
    m_b = src->m_b;
    m_c = c;
}

// FUNCTION: SpinTires.exe 0x008d8010 ?Init_8d8010@Triple3@exe_am@@QAEXHHHH@Z size=23
void Triple3::Init_8d8010(s32 a, s32 b, s32 c, s32 unused) {
    m_a = a;
    m_b = b;
    m_c = c;
}

// FUNCTION: SpinTires.exe 0x008d1e60 ?Hash31_8d1e60@HashRange@exe_am@@QBEHXZ size=35
int HashRange::Hash31_8d1e60() const {
    int h = 0;
    for (const char* p = m_begin; p < m_end; p++) {
        h = h * 31 + *(signed char*)p;
    }
    return h;
}

// FUNCTION: SpinTires.exe 0x008cd5d0 ?Init_8cd5d0@VtblObj@exe_am@@QAEAAU12@XZ size=18
// RELOC: 0xd DIR32 _g_AM_Vtbl_c15b5c
VtblObj& VtblObj::Init_8cd5d0() {
    m_type = 1;
    m_vtable = &g_AM_Vtbl_c15b5c;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008cefd0 ?Init_8cefd0@VtblObj@exe_am@@QAEAAU12@XZ size=18
// RELOC: 0xd DIR32 _g_AM_Vtbl_c15b74
VtblObj& VtblObj::Init_8cefd0() {
    m_type = 1;
    m_vtable = &g_AM_Vtbl_c15b74;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008cf030 ?Init_8cf030@VtblObj@exe_am@@QAEAAU12@XZ size=18
// RELOC: 0xd DIR32 _g_AM_Vtbl_c15b8c
VtblObj& VtblObj::Init_8cf030() {
    m_type = 1;
    m_vtable = &g_AM_Vtbl_c15b8c;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008cf090 ?Init_8cf090@VtblObj@exe_am@@QAEAAU12@XZ size=18
// RELOC: 0xd DIR32 _g_AM_Vtbl_c15ba4
VtblObj& VtblObj::Init_8cf090() {
    m_type = 1;
    m_vtable = &g_AM_Vtbl_c15ba4;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008cf0f0 ?Init_8cf0f0@VtblObj@exe_am@@QAEAAU12@XZ size=18
// RELOC: 0xd DIR32 _g_AM_Vtbl_c15bbc
VtblObj& VtblObj::Init_8cf0f0() {
    m_type = 1;
    m_vtable = &g_AM_Vtbl_c15bbc;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008cf150 ?Init_8cf150@VtblObj@exe_am@@QAEAAU12@XZ size=18
// RELOC: 0xd DIR32 _g_AM_Vtbl_c15bd4
VtblObj& VtblObj::Init_8cf150() {
    m_type = 1;
    m_vtable = &g_AM_Vtbl_c15bd4;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008d88f0 ?Init_8d88f0@VtblObj@exe_am@@QAEAAU12@XZ size=18
// RELOC: 0xd DIR32 _g_AM_Vtbl_c16078
VtblObj& VtblObj::Init_8d88f0() {
    m_type = 1;
    m_vtable = &g_AM_Vtbl_c16078;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008d8ab0 ?Init_8d8ab0@VtblObj@exe_am@@QAEAAU12@XZ size=18
// RELOC: 0xd DIR32 _g_AM_Vtbl_c160b8
VtblObj& VtblObj::Init_8d8ab0() {
    m_type = 1;
    m_vtable = &g_AM_Vtbl_c160b8;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008d97a0 ?Init_8d97a0@VtblObj@exe_am@@QAEAAU12@XZ size=18
// RELOC: 0xd DIR32 _g_AM_Vtbl_c1620c
VtblObj& VtblObj::Init_8d97a0() {
    m_type = 1;
    m_vtable = &g_AM_Vtbl_c1620c;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008d97c0 ?Init_8d97c0@VtblObj@exe_am@@QAEAAU12@XZ size=18
// RELOC: 0xd DIR32 _g_AM_Vtbl_c1621c
VtblObj& VtblObj::Init_8d97c0() {
    m_type = 1;
    m_vtable = &g_AM_Vtbl_c1621c;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008db2e0 ?Init_8db2e0@VtblObj@exe_am@@QAEAAU12@XZ size=18
// RELOC: 0xd DIR32 _g_AM_Vtbl_c1622c
VtblObj& VtblObj::Init_8db2e0() {
    m_type = 1;
    m_vtable = &g_AM_Vtbl_c1622c;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008db5e0 ?Init_8db5e0@VtblObj@exe_am@@QAEAAU12@XZ size=18
// RELOC: 0xd DIR32 _g_AM_Vtbl_c16268
VtblObj& VtblObj::Init_8db5e0() {
    m_type = 1;
    m_vtable = &g_AM_Vtbl_c16268;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008dc260 ?Init_8dc260@VtblObj@exe_am@@QAEAAU12@XZ size=18
// RELOC: 0xd DIR32 _g_AM_Vtbl_c164c8
VtblObj& VtblObj::Init_8dc260() {
    m_type = 1;
    m_vtable = &g_AM_Vtbl_c164c8;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008c7f90 ?GetType_8c7f90@VtblObj@exe_am@@QBEGXZ size=10
u16 VtblObj::GetType_8c7f90() const {
    return m_type & 0x3fff;
}

// FUNCTION: SpinTires.exe 0x008d4320 ?Init_8d4320@VtblSmall@exe_am@@QAEAAU12@XZ size=9
// RELOC: 0x4 DIR32 _g_AM_Vtbl_c15d58
VtblSmall& VtblSmall::Init_8d4320() {
    m_vtable = &g_AM_Vtbl_c15d58;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008d4690 ?Init_8d4690@VtblSmall@exe_am@@QAEAAU12@XZ size=9
// RELOC: 0x4 DIR32 _g_AM_Vtbl_c15d80
VtblSmall& VtblSmall::Init_8d4690() {
    m_vtable = &g_AM_Vtbl_c15d80;
    return *this;
}

// Residue: target `mov dword ptr [eax], _g_AM_Vtbl_c1520c` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x008c0150 ?Init_8c0150@VtblBig@exe_am@@QAEAAU12@XZ size=33
// RELOC: 0xd DIR32 _g_AM_Vtbl_c1520c
VtblBig& VtblBig::Init_8c0150() {
    m_type = 1;
    m_vtable = &g_AM_Vtbl_c1520c;
    m_08 = 0;
    m_0c = 0;
    m_10 = -1;
    return *this;
}

// Residue: target `mov dword ptr [eax], _g_AM_Vtbl_c1526c` vs base `mov [eax+0x8], ecx` (referent).
// FUNCTION: SpinTires.exe 0x008c5710 ?Init_8c5710@VtblBig@exe_am@@QAEAAU12@XZ size=39
// RELOC: 0xf DIR32 _g_AM_Vtbl_c1526c
VtblBig& VtblBig::Init_8c5710() {
    m_type = 1;
    m_08 = 0;
    m_0c = 0;
    m_vtable = &g_AM_Vtbl_c1526c;
    m_10 = 0;
    m_14 = 0;
    m_18 = 0x80000000;
    return *this;
}

// Residue: target `mov edx, [esp+0x4]` vs base `mov eax, ecx` (register/schedule).
// FUNCTION: SpinTires.exe 0x008cd490 ?Init_8cd490@VtblBig@exe_am@@QAEAAU12@H@Z size=77
// RELOC: 0xc DIR32 _g_AM_Vtbl_c15b40
VtblBig& VtblBig::Init_8cd490(s32 a) {
    m_08 = a;
    m_vtable = &g_AM_Vtbl_c15b40;
    m_type = 1;
    m_0c = 0;
    m_10 = 0;
    m_14 = 0x80000000;
    m_18 = 0;
    m_1c = 0;
    m_20 = 0x80000000;
    m_24 = 0;
    m_26 = 0;
    m_28 = 0;
    m_29 = 0;
    m_2a = 0;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008db3b0 ?Init_8db3b0@VtblBig@exe_am@@QAEAAU12@HH@Z size=34
// RELOC: 0x15 DIR32 _g_AM_Vtbl_c1623c
VtblBig& VtblBig::Init_8db3b0(s32 a, s32 b) {
    m_type = 1;
    m_vtable = &g_AM_Vtbl_c1623c;
    m_08 = a;
    m_0c = b;
    return *this;
}

// Residue: target `mov dword ptr [eax], _g_AM_Vtbl_c164f0` vs base `or edx, 0xffffffff` (register/schedule).
// FUNCTION: SpinTires.exe 0x008dc4e0 ?Init_8dc4e0@VtblBig@exe_am@@QAEAAU12@XZ size=54
// RELOC: 0x4 DIR32 _g_AM_Vtbl_c164f0
VtblBig& VtblBig::Init_8dc4e0() {
    m_vtable = &g_AM_Vtbl_c164f0;
    m_type = 1;
    m_08 = 0;
    m_0c = 0;
    m_10 = -1;
    m_14 = 0;
    m_18 = 0;
    m_1c = -1;
    m_20 = 0;
    m_24 = 0;
    m_26 = 0x8000;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008db900 ?Init_8db900@GlobalRef@exe_am@@QAEAAU12@XZ size=11
// RELOC: 0x4 DIR32 _g_AM_Data_ca74dc
GlobalRef& GlobalRef::Init_8db900() {
    m_value = g_AM_Data_ca74dc;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008d57e0 ?GetField4_8d57e0@Search12@exe_am@@QBEHH@Z size=16
s32 Search12::GetField4_8d57e0(int index) const {
    return m_items[index].m_v[1];
}

// FUNCTION: SpinTires.exe 0x008d57f0 ?GetField8_8d57f0@Search12@exe_am@@QBEHH@Z size=16
s32 Search12::GetField8_8d57f0(int index) const {
    return m_items[index].m_v[2];
}

// FUNCTION: SpinTires.exe 0x008dd060 ?GetField8_8dd060@Search12@exe_am@@QBEHH@Z size=16
s32 Search12::GetField8_8dd060(int index) const {
    return m_items[index].m_v[2];
}

// FUNCTION: SpinTires.exe 0x008d5800 ?SetField8_8d5800@Search12@exe_am@@QAEXHH@Z size=20
void Search12::SetField8_8d5800(int index, s32 v) {
    m_items[index].m_v[2] = v;
}

// FUNCTION: SpinTires.exe 0x008dd070 ?SetField8_8dd070@Search12@exe_am@@QAEXHH@Z size=20
void Search12::SetField8_8dd070(int index, s32 v) {
    m_items[index].m_v[2] = v;
}

// Residue: target `mov edx, [ecx+0x8]` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x008d5ba0 ?Reset_8d5ba0@Search12@exe_am@@QAEXXZ size=50
void Search12::Reset_8d5ba0() {
    for (int i = 0; i <= m_count; i++) {
        m_items[i].m_v[0] = -1;
    }
    m_size = 0;
}

// Residue: target `dec dword ptr [ecx+0x4]` vs base `dec dword ptr [ecx+0x8]` (referent).
// FUNCTION: SpinTires.exe 0x008d1610 ?EraseAt_8d1610@Search12@exe_am@@QAEXH@Z size=65
void Search12::EraseAt_8d1610(int index) {
    m_count--;
    int n = m_count - index;
    if (n > 0) {
        memcpy(&((Elem12*)m_items)[index], &((Elem12*)m_items)[index + 1], n * 12);
    }
}

// FUNCTION: SpinTires.exe 0x008d5820 ?FindNext_8d5820@Search12@exe_am@@QBEHH@Z size=38
int Search12::FindNext_8d5820(int index) const {
    int i = index + 1;
    if (i > m_count) {
        return i;
    }
    Elem12* p = m_items + i;
    do {
        if (p->m_v[0] != -1) {
            return i;
        }
        p++;
    } while (++i <= m_count);
    return i;
}

// FUNCTION: SpinTires.exe 0x008dd090 ?FindNext_8dd090@Search12@exe_am@@QBEHH@Z size=38
int Search12::FindNext_8dd090(int index) const {
    int i = index + 1;
    if (i > m_count) {
        return i;
    }
    Elem12* p = m_items + i;
    do {
        if (p->m_v[0] != -1) {
            return i;
        }
        p++;
    } while (++i <= m_count);
    return i;
}

// FUNCTION: SpinTires.exe 0x008d7b40 ?Pop_8d7b40@Ring@exe_am@@QAEXPAH@Z size=38
void Ring::Pop_8d7b40(s32* out) {
    *out = m_items[m_index];
    m_index++;
    m_count--;
    if (m_index == m_limit) {
        m_index = 0;
    }
}

// Residue: target `jne short 0x1c` vs base `jne short 0x24` (control-flow).
// FUNCTION: SpinTires.exe 0x008cbc50 ?IsMap_8cbc50@TypeRange@exe_am@@QBEPA_NPA_N@Z size=33
bool* TypeRange::IsMap_8cbc50(bool* result) const {
    *result = m_type == 0x12 && (m_end - m_begin) > 0 && *m_begin == '{';
    return result;
}

// Residue: target `xor cl, cl` vs base `xor ecx, ecx` (register/schedule).
// FUNCTION: SpinTires.exe 0x008cbb60 ?IsSpecial_8cbb60@TypeRange@exe_am@@QBEPA_NPA_N@Z size=44
bool* TypeRange::IsSpecial_8cbb60(bool* result) const {
    *result = m_type == 0x10 || m_type == 0x11 || m_type == 0x12 || m_type == 3;
    return result;
}

// FUNCTION: SpinTires.exe 0x008d9610 ?Set0_8d9610@BytePair@exe_am@@QAEAAU12@E@Z size=11
BytePair& BytePair::Set0_8d9610(u8 v) {
    m_b0 = v;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008d9620 ?Set1_8d9620@BytePair@exe_am@@QAEAAU12@E@Z size=12
BytePair& BytePair::Set1_8d9620(u8 v) {
    m_b1 = v;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008d9650 ?AddRef_8d9650@RefObj@exe_am@@QAEXXZ size=13
void RefObj::AddRef_8d9650() {
    m_refs16++;
    m_refs32++;
}

// FUNCTION: SpinTires.exe 0x008d9660 ?Assign_8d9660@SmartPtr@exe_am@@QAEAAU12@PAURefObj@2@@Z size=27
SmartPtr& SmartPtr::Assign_8d9660(RefObj* p) {
    m_ptr = p;
    if (p) {
        p->m_refs16++;
        p->m_refs32++;
    }
    return *this;
}

// FUNCTION: SpinTires.exe 0x008dcb40 ?Assign_8dcb40@SmartPtr@exe_am@@QAEAAU12@PAURefObj@2@@Z size=27
SmartPtr& SmartPtr::Assign_8dcb40(RefObj* p) {
    m_ptr = p;
    if (p) {
        p->m_refs16++;
        p->m_refs32++;
    }
    return *this;
}

// FUNCTION: SpinTires.exe 0x008db410 ?AssignPtr_8db410@SmartPtr@exe_am@@QAEAAU12@PAPAURefObj@2@@Z size=29
SmartPtr& SmartPtr::AssignPtr_8db410(RefObj** pp) {
    RefObj* p = *pp;
    m_ptr = p;
    if (p) {
        p->m_refs16++;
        p->m_refs32++;
    }
    return *this;
}

// FUNCTION: SpinTires.exe 0x008dbf90 ?Set_8dbf90@Word12@exe_am@@QAEXG@Z size=12
void Word12::Set_8dbf90(u16 v) {
    m_w12 = v;
}

// FUNCTION: SpinTires.exe 0x008cb8c0 ?Init_8cb8c0@Wide6@exe_am@@QAEAAU12@H@Z size=28
Wide6& Wide6::Init_8cb8c0(s32 v) {
    m_v0 = v;
    m_v4 = 0;
    m_v8 = 0;
    m_vC = 0;
    m_v10 = 0;
    m_v14 = 0;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008c7770 ?Add_8c7770@Vec3@exe_am@@QAEXPAU12@@Z size=31
void Vec3::Add_8c7770(Vec3* v) {
    m_x += v->m_x;
    m_y += v->m_y;
    m_z += v->m_z;
}

// FUNCTION: SpinTires.exe 0x008c7790 ?Calc_8c7790@FloatObj@exe_am@@QBEMMM@Z size=41
float FloatObj::Calc_8c7790(float a, float b) const {
    float t = a - m_0c;
    t = t + b;
    t = t * m_1c;
    return t;
}

// Residue: target `mov cl, 0x1` vs base `mov ecx, 0x1` (register/schedule).
// FUNCTION: SpinTires.exe 0x008cfee0 ?Eq_8cfee0@PairC@exe_am@@QBEPA_NPA_NPAU12@@Z size=40
bool* PairC::Eq_8cfee0(bool* result, PairC* other) const {
    *result = m_a == other->m_a && m_b == other->m_b;
    return result;
}

// FUNCTION: SpinTires.exe 0x008cff10 ?Ne_8cff10@PairC@exe_am@@QBEPA_NPA_NPAU12@@Z size=50
bool* PairC::Ne_8cff10(bool* result, PairC* other) const {
    bool eq = m_a == other->m_a && m_b == other->m_b;
    *result = !eq;
    return result;
}

// FUNCTION: SpinTires.exe 0x008d3290 ?Get_8d3290@Array8@exe_am@@QBEHH@Z size=11
s32 Array8::Get_8d3290(int index) const {
    return m_values[index];
}

// FUNCTION: SpinTires.exe 0x008cf6e0 ?Init80_8cf6e0@SmallVec@exe_am@@QAEAAU12@H@Z size=24
SmallVec& SmallVec::Init80_8cf6e0(s32 size) {
    m_begin = m_buf;
    m_size = size;
    m_limit = 0x80000080;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008d85a0 ?Init10_8d85a0@SmallVec@exe_am@@QAEAAU12@H@Z size=24
SmallVec& SmallVec::Init10_8d85a0(s32 size) {
    m_begin = m_buf;
    m_size = size;
    m_limit = 0x80000010;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008d86f0 ?Init10_8d86f0@SmallVec@exe_am@@QAEAAU12@H@Z size=24
SmallVec& SmallVec::Init10_8d86f0(s32 size) {
    m_begin = m_buf;
    m_size = size;
    m_limit = 0x80000010;
    return *this;
}

// Residue: target `mov cl, 0x1` vs base `mov ecx, 0x1` (register/schedule).
// FUNCTION: SpinTires.exe 0x008db200 ?Eq_8db200@Quad@exe_am@@QBEPA_NPA_NPAU12@@Z size=56
bool* Quad::Eq_8db200(bool* result, Quad* other) const {
    *result = m_b0 == other->m_b0 && m_b1 == other->m_b1 && m_b2 == other->m_b2 && m_b3 == other->m_b3;
    return result;
}

// Residue: target `mov eax, [esp+0x4]` vs base `mov ecx, [ecx]` (register/schedule).
// FUNCTION: SpinTires.exe 0x008dcb80 ?Get_8dcb80@OutPair@exe_am@@QBEXPAHH@Z size=18
void OutPair::Get_8dcb80(s32* out, s32 extra) const {
    *out = m_a;
    out[1] = extra;
}

// Residue: target `mov eax, [esp+0x4]` vs base `mov ecx, [ecx]` (register/schedule).
// FUNCTION: SpinTires.exe 0x008dcba0 ?Get_8dcba0@OutPair@exe_am@@QBEXPAHH@Z size=18
void OutPair::Get_8dcba0(s32* out, s32 extra) const {
    *out = m_a;
    out[1] = extra;
}

// Residue: target `add eax, 0x8` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x008c4e70 ?MergeAB_8c4e70@MergeObj@exe_am@@QAEXPAU12@0PAH11@Z size=40
void MergeObj::MergeAB_8c4e70(MergeObj* a, MergeObj* b, s32* out, s32* end, int* overflow) {
    if (out < end) {
        out[0] = b->m_c;
        out[1] = a->m_c;
    } else {
        (*overflow)++;
    }
}

// Residue: target `add eax, 0x8` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x008c4ea0 ?MergeBA_8c4ea0@MergeObj@exe_am@@QAEXPAU12@0PAH11@Z size=40
void MergeObj::MergeBA_8c4ea0(MergeObj* a, MergeObj* b, s32* out, s32* end, int* overflow) {
    if (out < end) {
        out[0] = a->m_c;
        out[1] = b->m_c;
    } else {
        (*overflow)++;
    }
}

// Residue: target `mov [eax], ecx` vs base `mov edx, 0x80000000` (register/schedule).
// FUNCTION: SpinTires.exe 0x008d03d0 ?Init_8d03d0@Wide13@exe_am@@QAEAAU12@XZ size=51
Wide13& Wide13::Init_8d03d0() {
    m_0 = 0;
    m_4 = 0;
    m_8 = 0x80000000;
    m_14 = 0x80000000;
    m_c = 0;
    m_10 = 0;
    m_20 = 0x80000000;
    m_18 = 0;
    m_1c = 0;
    m_24 = 0;
    m_28 = -1;
    m_2c = -1;
    m_30 = 0;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008d2010 ?Init_8d2010@Wide7@exe_am@@QAEAAU12@HHHH@Z size=47
Wide7& Wide7::Init_8d2010(s32 a, s32 b, s32 c, s32 d) {
    m_0 = a;
    m_4 = b;
    m_8 = c;
    m_c = -1;
    m_10 = 0;
    m_14 = 0;
    m_18 = d;
    return *this;
}

// Residue: target `<nop>` vs base `mov edx, [esp+0xc]` (register/schedule).
// FUNCTION: SpinTires.exe 0x008d32a0 ?Push_8d32a0@Elem16Array@exe_am@@QAEXHPAUPair8@2@H@Z size=45
void Elem16Array::Push_8d32a0(s32 a, Pair8* b, s32 c) {
    Elem16* e = &m_items[m_index++];
    e->m_0 = a;
    e->m_4 = c;
    e->m_8 = b->m_value;
    e->m_c = b->m_extra;
}

// FUNCTION: SpinTires.exe 0x008d4300 _GlobalGet_8d4300@4 size=8
extern "C" u32 __stdcall GlobalGet_8d4300(u32 unused) {
    return g_AM_Data_ccabdc;
}

// FUNCTION: SpinTires.exe 0x008d4330 _GlobalSet_8d4330 size=10
extern "C" void __cdecl GlobalSet_8d4330(u32 v) {
    g_AM_Data_ccabd0 = v;
}

// FUNCTION: SpinTires.exe 0x008c58f0 _SetFloats_8c58f0 size=19
extern "C" void __cdecl SetFloats_8c58f0(float a, float b, FloatObj* o) {
    o->m_4c = a;
    o->m_5c = b;
}

// FUNCTION: SpinTires.exe 0x008cffb0 _IncIf_8cffb0 size=14
extern "C" void __cdecl IncIf_8cffb0(s32 a, s32 b, bool flag, s32 c, int* counter) {
    if (flag) {
        (*counter)++;
    }
}

// Residue: target `mov ecx, eax` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x008d9690 _Swap_8d9690 size=40
extern "C" u32 __cdecl Swap_8d9690(u32 v) {
    u8* p = (u8*)&v;
    p[0] = (u8)(v >> 24);
    p[1] = (u8)(v >> 16);
    p[2] = (u8)(v >> 8);
    p[3] = (u8)v;
    return v;
}

// FUNCTION: SpinTires.exe 0x008d3300 _IsDigit_8d3300 size=18
extern "C" bool* __cdecl IsDigit_8d3300(bool* result, char c) {
    *result = (u8)(c - '0') <= 9;
    return result;
}

// Residue: target `cmp al, 0x19` vs base `cmp al, 0x39` (referent).
// FUNCTION: SpinTires.exe 0x008d32d0 _IsAlpha_8d32d0 size=36
extern "C" void __cdecl IsAlpha_8d32d0(bool* result, char c) {
    if ((c >= 'a' && c <= 'z') || (u8)(c - 'A') <= 'z' - 'A') {
        *result = true;
    } else {
        *result = false;
    }
}

// FUNCTION: SpinTires.exe 0x008d1320 _Copy16_8d1320 size=55
extern "C" void __cdecl Copy16_8d1320(Blk16* dst, Blk16* src, int count) {
    for (int i = 0; i < count; i++) {
        dst[i] = src[i];
    }
}

// Residue: target `mov eax, [esp+0x4]` vs base `mov ecx, [esp+0xc]` (register/schedule).
// FUNCTION: SpinTires.exe 0x008d1360 _Copy16Checked_8d1360 size=59
extern "C" void __cdecl Copy16Checked_8d1360(Blk16* dst, int count, Blk16* src) {
    for (int i = 0; i < count; i++) {
        if (dst) {
            *dst = *src;
        }
        dst++;
        src++;
    }
}

// FUNCTION: SpinTires.exe 0x008d13a0 _Copy12_8d13a0 size=48
extern "C" void __cdecl Copy12_8d13a0(Elem12* dst, Elem12* src, int count) {
    for (int i = 0; i < count; i++) {
        dst[i] = src[i];
    }
}

// Residue: target `mov eax, [esp+0x4]` vs base `mov ecx, [esp+0xc]` (register/schedule).
// FUNCTION: SpinTires.exe 0x008d13d0 _Copy12Checked_8d13d0 size=52
extern "C" void __cdecl Copy12Checked_8d13d0(Elem12* dst, int count, Elem12* src) {
    for (int i = 0; i < count; i++) {
        if (dst) {
            *dst = *src;
        }
        dst++;
        src++;
    }
}

// Residue: target `mov eax, [esp+0x4]` vs base `mov ecx, [esp+0xc]` (register/schedule).
// FUNCTION: SpinTires.exe 0x008d18a0 _Fill12_8d18a0 size=47
extern "C" void __cdecl Fill12_8d18a0(Elem12* dst, int count, Elem12* src) {
    for (int i = 0; i < count; i++) {
        if (dst) {
            *dst = *src;
        }
        dst++;
    }
}

// FUNCTION: SpinTires.exe 0x008d7d00 _Copy4_8d7d00 size=34
extern "C" void __cdecl Copy4_8d7d00(s32* dst, int count, s32* src) {
    for (int i = 0; i < count; i++) {
        dst[i] = src[i];
    }
}

// FUNCTION: SpinTires.exe 0x008dbf60 _Copy4_8dbf60 size=34
extern "C" void __cdecl Copy4_8dbf60(s32* dst, int count, s32* src) {
    for (int i = 0; i < count; i++) {
        dst[i] = src[i];
    }
}

// Residue: target `add eax, 0x8` vs base `mov edi, edi` (register/schedule).
// FUNCTION: SpinTires.exe 0x008dd7f0 _Zero16_8dd7f0 size=46
extern "C" void __cdecl Zero16_8dd7f0(s32* dst, int count) {
    if (count <= 0) {
        return;
    }
    do {
        if (dst) {
            dst[0] = 0;
            dst[1] = 0;
            dst[2] = 0;
            dst[3] = 0;
        }
        dst += 4;
    } while (--count);
}

// FUNCTION: SpinTires.exe 0x008c01a0 _Fill_8c01a0 size=33
extern "C" void __cdecl Fill_8c01a0(int* dst, int count, const int* value) {
    for (int i = 0; i < count; i++) {
        dst[i] = *value;
    }
}

// FUNCTION: SpinTires.exe 0x008ccc10 _Fill_8ccc10 size=33
extern "C" void __cdecl Fill_8ccc10(int* dst, int count, const int* value) {
    for (int i = 0; i < count; i++) {
        dst[i] = *value;
    }
}

// FUNCTION: SpinTires.exe 0x008d7c30 _Fill_8d7c30 size=33
extern "C" void __cdecl Fill_8d7c30(int* dst, int count, const int* value) {
    for (int i = 0; i < count; i++) {
        dst[i] = *value;
    }
}

// FUNCTION: SpinTires.exe 0x008d7c60 _Fill_8d7c60 size=33
extern "C" void __cdecl Fill_8d7c60(int* dst, int count, const int* value) {
    for (int i = 0; i < count; i++) {
        dst[i] = *value;
    }
}

// FUNCTION: SpinTires.exe 0x008d7cd0 _Fill_8d7cd0 size=33
extern "C" void __cdecl Fill_8d7cd0(int* dst, int count, const int* value) {
    for (int i = 0; i < count; i++) {
        dst[i] = *value;
    }
}

// FUNCTION: SpinTires.exe 0x008cff70 _Less_8cff70 size=17
extern "C" u32 __cdecl Less_8cff70(u32* a, u32* b) {
    return *a < *b;
}

// FUNCTION: SpinTires.exe 0x008cff90 _Less8_8cff90 size=19
extern "C" u32 __cdecl Less8_8cff90(u8* a, u8* b) {
    return *(u32*)(a + 8) < *(u32*)(b + 8);
}

// FUNCTION: SpinTires.exe 0x008cbc20 _LessOut_8cbc20 size=22
extern "C" bool* __cdecl LessOut_8cbc20(bool* result, u32* a, u32* b) {
    *result = *a < *b;
    return result;
}

// FUNCTION: SpinTires.exe 0x008c12d0 _Add_8c12d0 size=11
extern "C" int __cdecl Add_8c12d0(int a, int b) {
    return a + b;
}

// FUNCTION: SpinTires.exe 0x008c12e0 _Add_8c12e0 size=11
extern "C" int __cdecl Add_8c12e0(int a, int b) {
    return a + b;
}

// FUNCTION: SpinTires.exe 0x008d1410 _Add_8d1410 size=11
extern "C" int __cdecl Add_8d1410(int a, int b) {
    return a + b;
}

// FUNCTION: SpinTires.exe 0x008c3720 _AbsF_8c3720 size=15
extern "C" float __cdecl AbsF_8c3720(float x) {
    x = (float)fabs(x);
    return x;
}

// FUNCTION: SpinTires.exe 0x008c5890 _AbsF_8c5890 size=15
extern "C" float __cdecl AbsF_8c5890(float x) {
    x = (float)fabs(x);
    return x;
}

// FUNCTION: SpinTires.exe 0x008c8c50 _AbsF_8c8c50 size=15
extern "C" float __cdecl AbsF_8c8c50(float x) {
    x = (float)fabs(x);
    return x;
}

// FUNCTION: SpinTires.exe 0x008c3f70 _DivCeil32_8c3f70 size=11
extern "C" int __cdecl DivCeil32_8c3f70(int x) {
    return (x + 31) >> 5;
}

// FUNCTION: SpinTires.exe 0x008c4200 _AbsBits_8c4200 size=19
extern "C" int __cdecl AbsBits_8c4200(int* p) {
    int v = *p;
    return v ^ ((v >> 31) | 0x80000000);
}

// FUNCTION: SpinTires.exe 0x008dcd10 _Hash_8dcd10 size=20
extern "C" u32 __cdecl Hash_8dcd10(u32* value, u32 mask) {
    return ((*value >> 4) * 0x9e3779b1) & mask;
}

// FUNCTION: SpinTires.exe 0x008dcd30 _Invalidate_8dcd30 size=11
extern "C" void __cdecl Invalidate_8dcd30(s32* p) {
    *p = -1;
}

// FUNCTION: SpinTires.exe 0x008dcd40 _IsValid_8dcd40 size=13
extern "C" bool __cdecl IsValid_8dcd40(s32* p) {
    return *p != -1;
}

// FUNCTION: SpinTires.exe 0x008dcd50 _PairEq_8dcd50 size=31
extern "C" bool __cdecl PairEq_8dcd50(Pair2* a, Pair2* b) {
    return a->m_a == b->m_a && a->m_b == b->m_b;
}

// FUNCTION: SpinTires.exe 0x008dcfa0 _IsPow2_8dcfa0 size=15
extern "C" int __cdecl IsPow2_8dcfa0(u32 v) {
    return (v & (v - 1)) == 0;
}

// FUNCTION: SpinTires.exe 0x008dd470 _SizeFor_8dd470 size=30
extern "C" int __cdecl SizeFor_8dd470(int n) {
    n *= 2;
    int cap = 8;
    if (cap < n) {
        do {
            cap += cap;
        } while (cap < n);
    }
    return cap * 12;
}

} // namespace exe_am

// ---------------------------------------------------------------------------
// Not matched in this range (documented, not forced):
//
//   0x008c5830  x87 min/max select (fucomi + fcmovb). FCMOV is not
//               expressible from plain C++ without SSE2, which this exe was
//               not built with.
//   0x008db930  __thiscall shape that reads [esp+4] yet ends with a plain
//               `ret`: no standard ABI can pass `this` in ecx and also read a
//               stack argument without popping it.
//   0x008dbec0  16-bit mask: retail keeps the mask in a register
//               (`mov ecx,[esp+4]` / `and ecx,eax`); cl folds the operand
//               into the `and`.
//   0x008dcf80  bit-31 test: retail emits `test dword ptr [ecx+4],0x80000000`
//               + `sete`; cl strength-reduces the same expression to
//               shr/not/and.
//   0x008c81b0  Larger multi-field float initialiser (110B), not reconstructed.
//   0x008cabb0  Larger x87 helper with a 4-float loop (152B), not
//               reconstructed.
//   0x008d2070  Larger pointer-array search with bounds checks (87B), not
//               reconstructed.
//   0x008d96c0  Endian-independent magic check (123B); its byte-swap half is
//               the same residue as ByteSwap::Swap, not reconstructed.
//
// Near misses (annotated with their best reconstruction; the first differing
// instruction is noted):
//   0x008c0150  VtblBig::Init    retail stores the vtable before `xor ecx,ecx`;
//                               cl hoists the zero register above the store.
//   0x008c5710  VtblBig::Init    zero-store order differs from retail.
//   0x008cd490  VtblBig::Init    argument loads are scheduled differently.
//   0x008dc4e0  VtblBig::Init    retail stores the vtable first; cl groups the
//                               -1 constant earlier.
//   0x008d03d0  Wide13::Init     cl groups stores by constant value; retail
//                               keeps the source order 0,4,8,14,c,10,20,...
//   0x008d5ba0  Search12::Reset  loop bound reload/scheduling differs.
//   0x008d1610  Search12::EraseAt  memcpy expansion differs in the byte-count
//                               rounding.
//   0x008cbc50  TypeRange::IsMap  branch polarity differs after the type test.
//   0x008cbb60  TypeRange::IsSpecial  retail materialises the bool as
//                               `mov cl,1`/`xor cl,cl`; cl uses `mov ecx,1`.
//   0x008cfee0  PairC::Eq       same bool-constant materialisation.
//   0x008db200  Quad::Eq        same bool-constant materialisation.
//   0x008dcb80  OutPair::Get    cl assigns the out pointer to ecx, not eax.
//   0x008dcba0  OutPair::Get    same.
//   0x008c4e70  MergeObj::MergeAB  branch layout differs.
//   0x008c4ea0  MergeObj::MergeBA  same.
//   0x008d9690  ByteSwap::Swap  shift/store scheduling differs.
//   0x008d32d0  IsAlpha         compare operands differ.
//   0x008d1360  Copy16Checked   pointer induction not strength-reduced.
//   0x008d13d0  Copy12Checked   pointer induction not strength-reduced.
//   0x008d18a0  Fill12          one instruction differs.
//   0x008dd7f0  Zero16          retail biases the induction pointer by +8.
//   0x008d32a0  Elem16Array::Push  register allocation differs.
// ---------------------------------------------------------------------------
