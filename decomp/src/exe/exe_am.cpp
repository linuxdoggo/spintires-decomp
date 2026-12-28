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
extern "C" exe_am::Allocator* g_AM_pAlloc_ccabdc;  // SpinTires.exe 0x00ccabdc
extern "C" u32 g_AM_Data_ccabd0;  // SpinTires.exe 0x00ccabd0
extern "C" u32 g_AM_Data_ca74dc;  // SpinTires.exe 0x00ca74dc
extern "C" u32 g_AM_Vtbl_bece58;  // SpinTires.exe 0x00bece58
extern "C" u32 g_AM_Data_ccb164;  // SpinTires.exe 0x00ccb164
extern "C" u32 g_AM_Data_ccb168;  // SpinTires.exe 0x00ccb168
extern "C" u32 g_AM_Data_cba834;  // SpinTires.exe 0x00cba834
extern "C" u32 g_AM_00C9D034;  // SpinTires.exe 0x00c9d034

// --- Wave 38: PushBackPtr variant (shape twin 0x005e65c0, elem 0x14) ---
extern "C" void __cdecl FUN_00597460(void*, void*, u32);
struct AmElem14 { u8 m_a[0x14]; };
struct AmPush14_8cd1e0 { AmElem14* m_data; u32 m_count; u32 m_capacity; AmElem14* Push(); };
DECOMP_OFFSET_ASSERT(AmPush14_8cd1e0, m_capacity, 0x08);
// FUNCTION: SpinTires.exe 0x008cd1e0 ?Push@AmPush14_8cd1e0@@QAEPAUAmElem14@@XZ size=49
// RELOC: 0x14 DIR32 _g_AM_00C9D034
// RELOC: 0x19 REL32 FUN_00597460
AmElem14* AmPush14_8cd1e0::Push() {
    if (m_count == (m_capacity & 0x3fffffffu)) {
        FUN_00597460(&g_AM_00C9D034, &m_data, sizeof(AmElem14));
    }
    return m_data + m_count++;
}
extern "C" u32 g_AM_00C9D02C;  // SpinTires.exe 0x00c9d02c
extern "C" u32 g_AM_Data_ccabbc;  // SpinTires.exe 0x00ccabbc
extern "C" u32 g_AM_Data_ccac2c;  // SpinTires.exe 0x00ccac2c
extern "C" u32 g_AM_Data_ccac3c;  // SpinTires.exe 0x00ccac3c
extern "C" u32 g_AM_Data_ccabe0;  // SpinTires.exe 0x00ccabe0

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
    bool special = m_type == 0x10 || m_type == 0x11 || m_type == 0x12 || m_type == 3;
    *result = special;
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
    bool eq = m_a == other->m_a && m_b == other->m_b;
    *result = eq;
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
    bool eq = m_b0 == other->m_b0 && m_b1 == other->m_b1 && m_b2 == other->m_b2 && m_b3 == other->m_b3;
    *result = eq;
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
        Blk16* d = dst + i;
        Blk16* s = src + i;
        if (d) {
            *d = *s;
        }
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
        Elem12* d = dst + i;
        Elem12* s = src + i;
        if (d) {
            *d = *s;
        }
    }
}

// Residue: target `mov eax, [esp+0x4]` vs base `mov ecx, [esp+0xc]` (register/schedule).
// FUNCTION: SpinTires.exe 0x008d18a0 _Fill12_8d18a0 size=47
extern "C" void __cdecl Fill12_8d18a0(Elem12* dst, int count, Elem12* src) {
    for (int i = 0; i < count; i++) {
        Elem12* d = dst + i;
        if (d) {
            *d = *src;
        }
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

// ---------------------------------------------------------------------------
// Empty bodies: a bare `ret` (1B) or `ret N` (callee-clean, nothing else).
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x008c12f0 _empty_8c12f0 size=1
extern "C" void __cdecl empty_8c12f0() {
}

// FUNCTION: SpinTires.exe 0x008c4280 _empty_8c4280 size=1
extern "C" void __cdecl empty_8c4280() {
}

// FUNCTION: SpinTires.exe 0x008c42f0 _empty_8c42f0 size=1
extern "C" void __cdecl empty_8c42f0() {
}

// FUNCTION: SpinTires.exe 0x008c4320 _empty_8c4320 size=1
extern "C" void __cdecl empty_8c4320() {
}

// FUNCTION: SpinTires.exe 0x008c4390 _empty_8c4390 size=1
extern "C" void __cdecl empty_8c4390() {
}

// FUNCTION: SpinTires.exe 0x008c4400 _empty_8c4400 size=1
extern "C" void __cdecl empty_8c4400() {
}

// FUNCTION: SpinTires.exe 0x008c4410 _empty_8c4410 size=1
extern "C" void __cdecl empty_8c4410() {
}

// FUNCTION: SpinTires.exe 0x008c5400 _empty_8c5400 size=1
extern "C" void __cdecl empty_8c5400() {
}

// FUNCTION: SpinTires.exe 0x008c5580 _empty_8c5580 size=1
extern "C" void __cdecl empty_8c5580() {
}

// FUNCTION: SpinTires.exe 0x008c55e0 _empty_8c55e0 size=1
extern "C" void __cdecl empty_8c55e0() {
}

// FUNCTION: SpinTires.exe 0x008ccad0 _empty_8ccad0 size=1
extern "C" void __cdecl empty_8ccad0() {
}

// FUNCTION: SpinTires.exe 0x008ccb30 _empty_8ccb30 size=1
extern "C" void __cdecl empty_8ccb30() {
}

// FUNCTION: SpinTires.exe 0x008ccb80 _empty_8ccb80 size=1
extern "C" void __cdecl empty_8ccb80() {
}

// FUNCTION: SpinTires.exe 0x008ccbd0 _empty_8ccbd0 size=1
extern "C" void __cdecl empty_8ccbd0() {
}

// FUNCTION: SpinTires.exe 0x008ccbe0 _empty_8ccbe0 size=1
extern "C" void __cdecl empty_8ccbe0() {
}

// FUNCTION: SpinTires.exe 0x008ccc50 _empty_8ccc50 size=1
extern "C" void __cdecl empty_8ccc50() {
}

// FUNCTION: SpinTires.exe 0x008ccc70 _empty_8ccc70 size=1
extern "C" void __cdecl empty_8ccc70() {
}

// FUNCTION: SpinTires.exe 0x008cce70 _empty_8cce70 size=1
extern "C" void __cdecl empty_8cce70() {
}

// FUNCTION: SpinTires.exe 0x008ced90 _empty_8ced90 size=1
extern "C" void __cdecl empty_8ced90() {
}

// FUNCTION: SpinTires.exe 0x008cedd0 _empty_8cedd0 size=1
extern "C" void __cdecl empty_8cedd0() {
}

// FUNCTION: SpinTires.exe 0x008cede0 _empty_8cede0 size=1
extern "C" void __cdecl empty_8cede0() {
}

// FUNCTION: SpinTires.exe 0x008d0e20 _empty_8d0e20 size=1
extern "C" void __cdecl empty_8d0e20() {
}

// FUNCTION: SpinTires.exe 0x008d0eb0 _empty_8d0eb0 size=1
extern "C" void __cdecl empty_8d0eb0() {
}

// FUNCTION: SpinTires.exe 0x008d0fb0 _empty_8d0fb0 size=1
extern "C" void __cdecl empty_8d0fb0() {
}

// FUNCTION: SpinTires.exe 0x008d0fe0 _empty_8d0fe0 size=1
extern "C" void __cdecl empty_8d0fe0() {
}

// FUNCTION: SpinTires.exe 0x008d1040 _empty_8d1040 size=1
extern "C" void __cdecl empty_8d1040() {
}

// FUNCTION: SpinTires.exe 0x008d1070 _empty_8d1070 size=1
extern "C" void __cdecl empty_8d1070() {
}

// FUNCTION: SpinTires.exe 0x008d1300 _empty_8d1300 size=1
extern "C" void __cdecl empty_8d1300() {
}

// FUNCTION: SpinTires.exe 0x008d1310 _empty_8d1310 size=1
extern "C" void __cdecl empty_8d1310() {
}

// FUNCTION: SpinTires.exe 0x008d2b50 _empty_8d2b50 size=1
extern "C" void __cdecl empty_8d2b50() {
}

// FUNCTION: SpinTires.exe 0x008d2bf0 _empty_8d2bf0 size=1
extern "C" void __cdecl empty_8d2bf0() {
}

// FUNCTION: SpinTires.exe 0x008d2c20 _empty_8d2c20 size=1
extern "C" void __cdecl empty_8d2c20() {
}

// FUNCTION: SpinTires.exe 0x008d2e10 _empty_8d2e10 size=1
extern "C" void __cdecl empty_8d2e10() {
}

// FUNCTION: SpinTires.exe 0x008d2e20 _empty_8d2e20 size=1
extern "C" void __cdecl empty_8d2e20() {
}

// FUNCTION: SpinTires.exe 0x008d42d0 _empty_8d42d0 size=1
extern "C" void __cdecl empty_8d42d0() {
}

// FUNCTION: SpinTires.exe 0x008d4610 _empty_8d4610 size=1
extern "C" void __cdecl empty_8d4610() {
}

// FUNCTION: SpinTires.exe 0x008d4650 _empty_8d4650 size=1
extern "C" void __cdecl empty_8d4650() {
}

// FUNCTION: SpinTires.exe 0x008d4680 _empty_8d4680 size=1
extern "C" void __cdecl empty_8d4680() {
}

// FUNCTION: SpinTires.exe 0x008d4ad0 _empty_8d4ad0 size=1
extern "C" void __cdecl empty_8d4ad0() {
}

// FUNCTION: SpinTires.exe 0x008d5750 _empty_8d5750 size=1
extern "C" void __cdecl empty_8d5750() {
}

// FUNCTION: SpinTires.exe 0x008d5760 _empty_8d5760 size=1
extern "C" void __cdecl empty_8d5760() {
}

// FUNCTION: SpinTires.exe 0x008d6190 _empty_8d6190 size=1
extern "C" void __cdecl empty_8d6190() {
}

// FUNCTION: SpinTires.exe 0x008d7ba0 _empty_8d7ba0 size=1
extern "C" void __cdecl empty_8d7ba0() {
}

// FUNCTION: SpinTires.exe 0x008d7cb0 _empty_8d7cb0 size=1
extern "C" void __cdecl empty_8d7cb0() {
}

// FUNCTION: SpinTires.exe 0x008d7d70 _empty_8d7d70 size=1
extern "C" void __cdecl empty_8d7d70() {
}

// FUNCTION: SpinTires.exe 0x008d8e80 _empty_8d8e80 size=1
extern "C" void __cdecl empty_8d8e80() {
}

// FUNCTION: SpinTires.exe 0x008d8eb0 _empty_8d8eb0 size=1
extern "C" void __cdecl empty_8d8eb0() {
}

// FUNCTION: SpinTires.exe 0x008d8ee0 _empty_8d8ee0 size=1
extern "C" void __cdecl empty_8d8ee0() {
}

// FUNCTION: SpinTires.exe 0x008db110 _empty_8db110 size=1
extern "C" void __cdecl empty_8db110() {
}

// FUNCTION: SpinTires.exe 0x008db1f0 _empty_8db1f0 size=1
extern "C" void __cdecl empty_8db1f0() {
}

// FUNCTION: SpinTires.exe 0x008db3f0 _empty_8db3f0 size=1
extern "C" void __cdecl empty_8db3f0() {
}

// FUNCTION: SpinTires.exe 0x008dbef0 _empty_8dbef0 size=1
extern "C" void __cdecl empty_8dbef0() {
}

// FUNCTION: SpinTires.exe 0x008dbf50 _empty_8dbf50 size=1
extern "C" void __cdecl empty_8dbf50() {
}

// FUNCTION: SpinTires.exe 0x008dcec0 _empty_8dcec0 size=1
extern "C" void __cdecl empty_8dcec0() {
}

// FUNCTION: SpinTires.exe 0x008dced0 _empty_8dced0 size=1
extern "C" void __cdecl empty_8dced0() {
}

// FUNCTION: SpinTires.exe 0x008dcf00 _empty_8dcf00 size=1
extern "C" void __cdecl empty_8dcf00() {
}

// FUNCTION: SpinTires.exe 0x008dcf10 _empty_8dcf10 size=1
extern "C" void __cdecl empty_8dcf10() {
}

// FUNCTION: SpinTires.exe 0x008dcfe0 _empty_8dcfe0 size=1
extern "C" void __cdecl empty_8dcfe0() {
}

// FUNCTION: SpinTires.exe 0x008dd010 _empty_8dd010 size=1
extern "C" void __cdecl empty_8dd010() {
}

// FUNCTION: SpinTires.exe 0x008dd530 _empty_8dd530 size=1
extern "C" void __cdecl empty_8dd530() {
}

// FUNCTION: SpinTires.exe 0x008dd580 _empty_8dd580 size=1
extern "C" void __cdecl empty_8dd580() {
}

// FUNCTION: SpinTires.exe 0x008dd700 _empty_8dd700 size=1
extern "C" void __cdecl empty_8dd700() {
}

// FUNCTION: SpinTires.exe 0x008dd710 _empty_8dd710 size=1
extern "C" void __cdecl empty_8dd710() {
}

// FUNCTION: SpinTires.exe 0x008dd730 _empty_8dd730 size=1
extern "C" void __cdecl empty_8dd730() {
}

// FUNCTION: SpinTires.exe 0x008dd750 _empty_8dd750 size=1
extern "C" void __cdecl empty_8dd750() {
}

// FUNCTION: SpinTires.exe 0x008dd780 _empty_8dd780 size=1
extern "C" void __cdecl empty_8dd780() {
}

// FUNCTION: SpinTires.exe 0x008dd8c0 _empty_8dd8c0 size=1
extern "C" void __cdecl empty_8dd8c0() {
}

// FUNCTION: SpinTires.exe 0x008dd8d0 _empty_8dd8d0 size=1
extern "C" void __cdecl empty_8dd8d0() {
}

// FUNCTION: SpinTires.exe 0x008dd8e0 _empty_8dd8e0 size=1
extern "C" void __cdecl empty_8dd8e0() {
}

// FUNCTION: SpinTires.exe 0x008d46b0 _noop1_8d46b0@4 size=3
extern "C" void __stdcall noop1_8d46b0(s32 a) {
}

// FUNCTION: SpinTires.exe 0x008d46d0 _noop1_8d46d0@4 size=3
extern "C" void __stdcall noop1_8d46d0(s32 a) {
}

// FUNCTION: SpinTires.exe 0x008d46e0 _noop1_8d46e0@4 size=3
extern "C" void __stdcall noop1_8d46e0(s32 a) {
}

// FUNCTION: SpinTires.exe 0x008d46a0 _noop3_8d46a0@12 size=3
extern "C" void __stdcall noop3_8d46a0(s32 a, s32 b, s32 c) {
}

// FUNCTION: SpinTires.exe 0x008d46c0 _noop3_8d46c0@12 size=3
extern "C" void __stdcall noop3_8d46c0(s32 a, s32 b, s32 c) {
}

// FUNCTION: SpinTires.exe 0x008d4b70 _noop5_8d4b70@20 size=3
extern "C" void __stdcall noop5_8d4b70(s32 a, s32 b, s32 c, s32 d, s32 e) {
}

// ---------------------------------------------------------------------------
// Constant-return shapes.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x008d42e0 ?Zero_8d42e0@Single@exe_am@@QBEHXZ size=3
s32 Single::Zero_8d42e0() const {
    return 0;
}

// FUNCTION: SpinTires.exe 0x008d46f0 ?ZeroArg_8d46f0@Single@exe_am@@QBEHH@Z size=5
s32 Single::ZeroArg_8d46f0(s32 a) const {
    return 0;
}

// FUNCTION: SpinTires.exe 0x008d4700 ?ZeroArg_8d4700@Single@exe_am@@QBEHH@Z size=5
s32 Single::ZeroArg_8d4700(s32 a) const {
    return 0;
}

// ---------------------------------------------------------------------------
// Field accessors.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x008c4230 ?Get0_8c4230@Single@exe_am@@QBEHXZ size=3
s32 Single::Get0_8c4230() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x008c4250 ?Get0_8c4250@Single@exe_am@@QBEHXZ size=3
s32 Single::Get0_8c4250() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x008ccaa0 ?Get0_8ccaa0@Single@exe_am@@QBEHXZ size=3
s32 Single::Get0_8ccaa0() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x008ccba0 ?Get0_8ccba0@Single@exe_am@@QBEHXZ size=3
s32 Single::Get0_8ccba0() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x008ccbf0 ?Get0_8ccbf0@Single@exe_am@@QBEHXZ size=3
s32 Single::Get0_8ccbf0() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x008ccc40 ?Get0_8ccc40@Single@exe_am@@QBEHXZ size=3
s32 Single::Get0_8ccc40() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x008ccfd0 ?Get0_8ccfd0@Single@exe_am@@QBEHXZ size=3
s32 Single::Get0_8ccfd0() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x008cd020 ?Get0_8cd020@Single@exe_am@@QBEHXZ size=3
s32 Single::Get0_8cd020() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x008cd040 ?Get0_8cd040@Single@exe_am@@QBEHXZ size=3
s32 Single::Get0_8cd040() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x008cedc0 ?Get0_8cedc0@Single@exe_am@@QBEHXZ size=3
s32 Single::Get0_8cedc0() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x008d0e30 ?Get0_8d0e30@Single@exe_am@@QBEHXZ size=3
s32 Single::Get0_8d0e30() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x008d0e40 ?Get0_8d0e40@Single@exe_am@@QBEHXZ size=3
s32 Single::Get0_8d0e40() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x008d0ed0 ?Get0_8d0ed0@Single@exe_am@@QBEHXZ size=3
s32 Single::Get0_8d0ed0() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x008d0f50 ?Get0_8d0f50@Single@exe_am@@QBEHXZ size=3
s32 Single::Get0_8d0f50() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x008d2b70 ?Get0_8d2b70@Single@exe_am@@QBEHXZ size=3
s32 Single::Get0_8d2b70() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x008d2c10 ?Get0_8d2c10@Single@exe_am@@QBEHXZ size=3
s32 Single::Get0_8d2c10() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x008d4620 ?Get0_8d4620@Single@exe_am@@QBEHXZ size=3
s32 Single::Get0_8d4620() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x008d7b10 ?Get0_8d7b10@Single@exe_am@@QBEHXZ size=3
s32 Single::Get0_8d7b10() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x008d8b30 ?Get0_8d8b30@Single@exe_am@@QBEHXZ size=3
s32 Single::Get0_8d8b30() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x008db040 ?Get0_8db040@Single@exe_am@@QBEHXZ size=3
s32 Single::Get0_8db040() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x008db0c0 ?Get0_8db0c0@Single@exe_am@@QBEHXZ size=3
s32 Single::Get0_8db0c0() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x008db170 ?Get0_8db170@Single@exe_am@@QBEHXZ size=3
s32 Single::Get0_8db170() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x008db1b0 ?Get0_8db1b0@Single@exe_am@@QBEHXZ size=3
s32 Single::Get0_8db1b0() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x008db6f0 ?Get0_8db6f0@Single@exe_am@@QBEHXZ size=3
s32 Single::Get0_8db6f0() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x008dc950 ?Get0_8dc950@Single@exe_am@@QBEHXZ size=3
s32 Single::Get0_8dc950() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x008dc9a0 ?Get0_8dc9a0@Single@exe_am@@QBEHXZ size=3
s32 Single::Get0_8dc9a0() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x008dcf70 ?Get0_8dcf70@Single@exe_am@@QBEHXZ size=3
s32 Single::Get0_8dcf70() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x008c55a0 ?GetB_8c55a0@Pair2@exe_am@@QBEHXZ size=4
s32 Pair2::GetB_8c55a0() const {
    return m_b;
}

// FUNCTION: SpinTires.exe 0x008cca70 ?GetB_8cca70@Pair2@exe_am@@QBEHXZ size=4
s32 Pair2::GetB_8cca70() const {
    return m_b;
}

// FUNCTION: SpinTires.exe 0x008cca90 ?GetB_8cca90@Pair2@exe_am@@QBEHXZ size=4
s32 Pair2::GetB_8cca90() const {
    return m_b;
}

// FUNCTION: SpinTires.exe 0x008ccb00 ?GetB_8ccb00@Pair2@exe_am@@QBEHXZ size=4
s32 Pair2::GetB_8ccb00() const {
    return m_b;
}

// FUNCTION: SpinTires.exe 0x008ccb50 ?GetB_8ccb50@Pair2@exe_am@@QBEHXZ size=4
s32 Pair2::GetB_8ccb50() const {
    return m_b;
}

// FUNCTION: SpinTires.exe 0x008ccb90 ?GetB_8ccb90@Pair2@exe_am@@QBEHXZ size=4
s32 Pair2::GetB_8ccb90() const {
    return m_b;
}

// FUNCTION: SpinTires.exe 0x008cedb0 ?GetB_8cedb0@Pair2@exe_am@@QBEHXZ size=4
s32 Pair2::GetB_8cedb0() const {
    return m_b;
}

// FUNCTION: SpinTires.exe 0x008d2c00 ?GetB_8d2c00@Pair2@exe_am@@QBEHXZ size=4
s32 Pair2::GetB_8d2c00() const {
    return m_b;
}

// FUNCTION: SpinTires.exe 0x008d5770 ?GetB_8d5770@Pair2@exe_am@@QBEHXZ size=4
s32 Pair2::GetB_8d5770() const {
    return m_b;
}

// FUNCTION: SpinTires.exe 0x008d5d30 ?GetB_8d5d30@Pair2@exe_am@@QBEHXZ size=4
s32 Pair2::GetB_8d5d30() const {
    return m_b;
}

// FUNCTION: SpinTires.exe 0x008d7bc0 ?GetB_8d7bc0@Pair2@exe_am@@QBEHXZ size=4
s32 Pair2::GetB_8d7bc0() const {
    return m_b;
}

// FUNCTION: SpinTires.exe 0x008d7be0 ?GetB_8d7be0@Pair2@exe_am@@QBEHXZ size=4
s32 Pair2::GetB_8d7be0() const {
    return m_b;
}

// FUNCTION: SpinTires.exe 0x008d8ea0 ?GetB_8d8ea0@Pair2@exe_am@@QBEHXZ size=4
s32 Pair2::GetB_8d8ea0() const {
    return m_b;
}

// FUNCTION: SpinTires.exe 0x008db130 ?GetB_8db130@Pair2@exe_am@@QBEHXZ size=4
s32 Pair2::GetB_8db130() const {
    return m_b;
}

// FUNCTION: SpinTires.exe 0x008dbf10 ?GetB_8dbf10@Pair2@exe_am@@QBEHXZ size=4
s32 Pair2::GetB_8dbf10() const {
    return m_b;
}

// FUNCTION: SpinTires.exe 0x008dc940 ?GetB_8dc940@Pair2@exe_am@@QBEHXZ size=4
s32 Pair2::GetB_8dc940() const {
    return m_b;
}

// FUNCTION: SpinTires.exe 0x008dd000 ?GetB_8dd000@Pair2@exe_am@@QBEHXZ size=4
s32 Pair2::GetB_8dd000() const {
    return m_b;
}

// FUNCTION: SpinTires.exe 0x008dd550 ?GetB_8dd550@Pair2@exe_am@@QBEHXZ size=4
s32 Pair2::GetB_8dd550() const {
    return m_b;
}

// FUNCTION: SpinTires.exe 0x008dd5a0 ?GetB_8dd5a0@Pair2@exe_am@@QBEHXZ size=4
s32 Pair2::GetB_8dd5a0() const {
    return m_b;
}

// FUNCTION: SpinTires.exe 0x008ddde0 ?GetB_8ddde0@Pair2@exe_am@@QBEHXZ size=4
s32 Pair2::GetB_8ddde0() const {
    return m_b;
}

// FUNCTION: SpinTires.exe 0x008d8da0 ?GetLimit_8d8da0@Range3@exe_am@@QBEIXZ size=4
u32 Range3::GetLimit_8d8da0() const {
    return m_limit;
}

// FUNCTION: SpinTires.exe 0x008d9630 ?GetLimit_8d9630@Range3@exe_am@@QBEIXZ size=4
u32 Range3::GetLimit_8d9630() const {
    return m_limit;
}

// FUNCTION: SpinTires.exe 0x008cb670 ?GetC_8cb670@Tail2@exe_am@@QBEHXZ size=4
s32 Tail2::GetC_8cb670() const {
    return m_vC;
}

// FUNCTION: SpinTires.exe 0x008c41c0 ?AddrC_8c41c0@Tail2@exe_am@@QAEPAHXZ size=4
s32* Tail2::AddrC_8c41c0() {
    return &m_vC;
}

// FUNCTION: SpinTires.exe 0x008d1ff0 ?AddrC_8d1ff0@Tail2@exe_am@@QAEPAHXZ size=4
s32* Tail2::AddrC_8d1ff0() {
    return &m_vC;
}

// FUNCTION: SpinTires.exe 0x008dc250 ?AddrC_8dc250@Tail2@exe_am@@QAEPAHXZ size=4
s32* Tail2::AddrC_8dc250() {
    return &m_vC;
}

// FUNCTION: SpinTires.exe 0x008c5550 ?Self_8c5550@Single@exe_am@@QAEAAU12@XZ size=3
Single& Single::Self_8c5550() {
    return *this;
}

// FUNCTION: SpinTires.exe 0x008cbbe0 ?Self_8cbbe0@Single@exe_am@@QAEAAU12@XZ size=3
Single& Single::Self_8cbbe0() {
    return *this;
}

// FUNCTION: SpinTires.exe 0x008cbc40 ?Self_8cbc40@Single@exe_am@@QAEAAU12@XZ size=3
Single& Single::Self_8cbc40() {
    return *this;
}

// FUNCTION: SpinTires.exe 0x008d8790 ?Self_8d8790@Single@exe_am@@QAEAAU12@XZ size=3
Single& Single::Self_8d8790() {
    return *this;
}

// FUNCTION: SpinTires.exe 0x008d8a10 ?Self_8d8a10@Single@exe_am@@QAEAAU12@XZ size=3
Single& Single::Self_8d8a10() {
    return *this;
}

// FUNCTION: SpinTires.exe 0x008d8a50 ?Self_8d8a50@Single@exe_am@@QAEAAU12@XZ size=3
Single& Single::Self_8d8a50() {
    return *this;
}

// FUNCTION: SpinTires.exe 0x008db030 ?Self_8db030@Single@exe_am@@QAEAAU12@XZ size=3
Single& Single::Self_8db030() {
    return *this;
}

// FUNCTION: SpinTires.exe 0x008cf7c0 _Second_8cf7c0 size=5
extern "C" s32 __cdecl Second_8cf7c0(s32 a, s32 b) {
    return b;
}

// FUNCTION: SpinTires.exe 0x008d2000 _Second_8d2000 size=5
extern "C" s32 __cdecl Second_8d2000(s32 a, s32 b) {
    return b;
}

// FUNCTION: SpinTires.exe 0x008d5730 _Second_8d5730 size=5
extern "C" s32 __cdecl Second_8d5730(s32 a, s32 b) {
    return b;
}

// FUNCTION: SpinTires.exe 0x008d5740 _Second_8d5740 size=5
extern "C" s32 __cdecl Second_8d5740(s32 a, s32 b) {
    return b;
}

// FUNCTION: SpinTires.exe 0x008dcea0 _Second_8dcea0 size=5
extern "C" s32 __cdecl Second_8dcea0(s32 a, s32 b) {
    return b;
}

// FUNCTION: SpinTires.exe 0x008dceb0 _Second_8dceb0 size=5
extern "C" s32 __cdecl Second_8dceb0(s32 a, s32 b) {
    return b;
}

// FUNCTION: SpinTires.exe 0x008dcee0 _Second_8dcee0 size=5
extern "C" s32 __cdecl Second_8dcee0(s32 a, s32 b) {
    return b;
}

// FUNCTION: SpinTires.exe 0x008dcef0 _Second_8dcef0 size=5
extern "C" s32 __cdecl Second_8dcef0(s32 a, s32 b) {
    return b;
}

// FUNCTION: SpinTires.exe 0x008c53f0 ?SelfArg_8c53f0@Single@exe_am@@QAEAAU12@H@Z size=5
Single& Single::SelfArg_8c53f0(s32 a) {
    return *this;
}

// FUNCTION: SpinTires.exe 0x008dcf40 ?SelfArg_8dcf40@Single@exe_am@@QAEAAU12@H@Z size=5
Single& Single::SelfArg_8dcf40(s32 a) {
    return *this;
}

// FUNCTION: SpinTires.exe 0x008ddd00 ?SelfArg_8ddd00@Single@exe_am@@QAEAAU12@H@Z size=5
Single& Single::SelfArg_8ddd00(s32 a) {
    return *this;
}

// ---------------------------------------------------------------------------
// Vtable installs: one store of a constant vtable address.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x008cd5f0 ?SetVtblBE_8cd5f0@VtblObj@exe_am@@QAEXXZ size=7
// RELOC: 0x2 DIR32 _g_AM_Vtbl_bece58
void VtblObj::SetVtblBE_8cd5f0() {
    m_vtable = &g_AM_Vtbl_bece58;
}

// FUNCTION: SpinTires.exe 0x008ceff0 ?SetVtblBE_8ceff0@VtblObj@exe_am@@QAEXXZ size=7
// RELOC: 0x2 DIR32 _g_AM_Vtbl_bece58
void VtblObj::SetVtblBE_8ceff0() {
    m_vtable = &g_AM_Vtbl_bece58;
}

// FUNCTION: SpinTires.exe 0x008cf050 ?SetVtblBE_8cf050@VtblObj@exe_am@@QAEXXZ size=7
// RELOC: 0x2 DIR32 _g_AM_Vtbl_bece58
void VtblObj::SetVtblBE_8cf050() {
    m_vtable = &g_AM_Vtbl_bece58;
}

// FUNCTION: SpinTires.exe 0x008cf0b0 ?SetVtblBE_8cf0b0@VtblObj@exe_am@@QAEXXZ size=7
// RELOC: 0x2 DIR32 _g_AM_Vtbl_bece58
void VtblObj::SetVtblBE_8cf0b0() {
    m_vtable = &g_AM_Vtbl_bece58;
}

// FUNCTION: SpinTires.exe 0x008cf110 ?SetVtblBE_8cf110@VtblObj@exe_am@@QAEXXZ size=7
// RELOC: 0x2 DIR32 _g_AM_Vtbl_bece58
void VtblObj::SetVtblBE_8cf110() {
    m_vtable = &g_AM_Vtbl_bece58;
}

// FUNCTION: SpinTires.exe 0x008cf170 ?SetVtblBE_8cf170@VtblObj@exe_am@@QAEXXZ size=7
// RELOC: 0x2 DIR32 _g_AM_Vtbl_bece58
void VtblObj::SetVtblBE_8cf170() {
    m_vtable = &g_AM_Vtbl_bece58;
}

// FUNCTION: SpinTires.exe 0x008d8780 ?SetVtblBE_8d8780@VtblObj@exe_am@@QAEXXZ size=7
// RELOC: 0x2 DIR32 _g_AM_Vtbl_bece58
void VtblObj::SetVtblBE_8d8780() {
    m_vtable = &g_AM_Vtbl_bece58;
}

// FUNCTION: SpinTires.exe 0x008d87c0 ?SetVtblBE_8d87c0@VtblObj@exe_am@@QAEXXZ size=7
// RELOC: 0x2 DIR32 _g_AM_Vtbl_bece58
void VtblObj::SetVtblBE_8d87c0() {
    m_vtable = &g_AM_Vtbl_bece58;
}

// FUNCTION: SpinTires.exe 0x008d87d0 ?SetVtblBE_8d87d0@VtblObj@exe_am@@QAEXXZ size=7
// RELOC: 0x2 DIR32 _g_AM_Vtbl_bece58
void VtblObj::SetVtblBE_8d87d0() {
    m_vtable = &g_AM_Vtbl_bece58;
}

// FUNCTION: SpinTires.exe 0x008d89b0 ?SetVtblBE_8d89b0@VtblObj@exe_am@@QAEXXZ size=7
// RELOC: 0x2 DIR32 _g_AM_Vtbl_bece58
void VtblObj::SetVtblBE_8d89b0() {
    m_vtable = &g_AM_Vtbl_bece58;
}

// FUNCTION: SpinTires.exe 0x008d9770 ?SetVtblBE_8d9770@VtblObj@exe_am@@QAEXXZ size=7
// RELOC: 0x2 DIR32 _g_AM_Vtbl_bece58
void VtblObj::SetVtblBE_8d9770() {
    m_vtable = &g_AM_Vtbl_bece58;
}

// FUNCTION: SpinTires.exe 0x008d9780 ?SetVtblBE_8d9780@VtblObj@exe_am@@QAEXXZ size=7
// RELOC: 0x2 DIR32 _g_AM_Vtbl_bece58
void VtblObj::SetVtblBE_8d9780() {
    m_vtable = &g_AM_Vtbl_bece58;
}

// FUNCTION: SpinTires.exe 0x008d9790 ?SetVtblBE_8d9790@VtblObj@exe_am@@QAEXXZ size=7
// RELOC: 0x2 DIR32 _g_AM_Vtbl_bece58
void VtblObj::SetVtblBE_8d9790() {
    m_vtable = &g_AM_Vtbl_bece58;
}

// FUNCTION: SpinTires.exe 0x008d97e0 ?SetVtblBE_8d97e0@VtblObj@exe_am@@QAEXXZ size=7
// RELOC: 0x2 DIR32 _g_AM_Vtbl_bece58
void VtblObj::SetVtblBE_8d97e0() {
    m_vtable = &g_AM_Vtbl_bece58;
}

// FUNCTION: SpinTires.exe 0x008d97f0 ?SetVtblBE_8d97f0@VtblObj@exe_am@@QAEXXZ size=7
// RELOC: 0x2 DIR32 _g_AM_Vtbl_bece58
void VtblObj::SetVtblBE_8d97f0() {
    m_vtable = &g_AM_Vtbl_bece58;
}

// FUNCTION: SpinTires.exe 0x008db2b0 ?SetVtblBE_8db2b0@VtblObj@exe_am@@QAEXXZ size=7
// RELOC: 0x2 DIR32 _g_AM_Vtbl_bece58
void VtblObj::SetVtblBE_8db2b0() {
    m_vtable = &g_AM_Vtbl_bece58;
}

// FUNCTION: SpinTires.exe 0x008db630 ?SetVtblBE_8db630@VtblObj@exe_am@@QAEXXZ size=7
// RELOC: 0x2 DIR32 _g_AM_Vtbl_bece58
void VtblObj::SetVtblBE_8db630() {
    m_vtable = &g_AM_Vtbl_bece58;
}

// FUNCTION: SpinTires.exe 0x008dc280 ?SetVtblBE_8dc280@VtblObj@exe_am@@QAEXXZ size=7
// RELOC: 0x2 DIR32 _g_AM_Vtbl_bece58
void VtblObj::SetVtblBE_8dc280() {
    m_vtable = &g_AM_Vtbl_bece58;
}

// FUNCTION: SpinTires.exe 0x008dc6e0 ?SetVtblBE_8dc6e0@VtblObj@exe_am@@QAEXXZ size=7
// RELOC: 0x2 DIR32 _g_AM_Vtbl_bece58
void VtblObj::SetVtblBE_8dc6e0() {
    m_vtable = &g_AM_Vtbl_bece58;
}

// FUNCTION: SpinTires.exe 0x008d42c0 ?SetVtbl15d58_8d42c0@VtblObj@exe_am@@QAEXXZ size=7
// RELOC: 0x2 DIR32 _g_AM_Vtbl_c15d58
void VtblObj::SetVtbl15d58_8d42c0() {
    m_vtable = &g_AM_Vtbl_c15d58;
}

// FUNCTION: SpinTires.exe 0x008d4310 ?SetVtbl15d58_8d4310@VtblObj@exe_am@@QAEXXZ size=7
// RELOC: 0x2 DIR32 _g_AM_Vtbl_c15d58
void VtblObj::SetVtbl15d58_8d4310() {
    m_vtable = &g_AM_Vtbl_c15d58;
}

// FUNCTION: SpinTires.exe 0x008d42f0 ?SetVtbl15d58Arg_8d42f0@VtblObj@exe_am@@QAEAAU12@H@Z size=11
// RELOC: 0x4 DIR32 _g_AM_Vtbl_c15d58
VtblObj& VtblObj::SetVtbl15d58Arg_8d42f0(s32 a) {
    m_vtable = &g_AM_Vtbl_c15d58;
    return *this;
}

// FUNCTION: SpinTires.exe 0x008d4710 ?SetVtbl15d58Arg_8d4710@VtblObj@exe_am@@QAEAAU12@H@Z size=11
// RELOC: 0x4 DIR32 _g_AM_Vtbl_c15d58
VtblObj& VtblObj::SetVtbl15d58Arg_8d4710(s32 a) {
    m_vtable = &g_AM_Vtbl_c15d58;
    return *this;
}

// ---------------------------------------------------------------------------
// Global word readers.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x008d87a0 _GlobalValue_8d87a0 size=6
// RELOC: 0x1 DIR32 _g_AM_Data_ccb164
extern "C" u32 __cdecl GlobalValue_8d87a0() {
    return g_AM_Data_ccb164;
}

// FUNCTION: SpinTires.exe 0x008d8d10 _GlobalValue_8d8d10 size=6
// RELOC: 0x1 DIR32 _g_AM_Data_ccb164
extern "C" u32 __cdecl GlobalValue_8d8d10() {
    return g_AM_Data_ccb164;
}

// FUNCTION: SpinTires.exe 0x008d87b0 _GlobalValue_8d87b0 size=6
// RELOC: 0x1 DIR32 _g_AM_Data_ccb168
extern "C" u32 __cdecl GlobalValue_8d87b0() {
    return g_AM_Data_ccb168;
}

// FUNCTION: SpinTires.exe 0x008d8d00 _GlobalValue_8d8d00 size=6
// RELOC: 0x1 DIR32 _g_AM_Data_ccb168
extern "C" u32 __cdecl GlobalValue_8d8d00() {
    return g_AM_Data_ccb168;
}


// ---------------------------------------------------------------------------
// Global TLS-index dispatch.
// ---------------------------------------------------------------------------

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// FUNCTION: SpinTires.exe 0x008c0230 _Call_8c0230 size=35
// RELOC: 0x1 DIR32 _g_AM_Data_cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl Call_8c0230(ArgTag4* arg) {
    Dispatch2* self = (Dispatch2*)TlsGetValue(g_AM_Data_cba834);
    DispatchTarget* owner = self->m_owner;
    owner->Slot2(arg, arg->m_tag);
}

// FUNCTION: SpinTires.exe 0x8c5740 _Call_8c5740 size=35
// RELOC: 0x1 DIR32 _g_AM_Data_cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl Call_8c5740(ArgTag4* arg) {
    Dispatch2* self = (Dispatch2*)TlsGetValue(g_AM_Data_cba834);
    DispatchTarget* owner = self->m_owner;
    owner->Slot2(arg, arg->m_tag);
}

// FUNCTION: SpinTires.exe 0x8cb830 _Call_8cb830 size=35
// RELOC: 0x1 DIR32 _g_AM_Data_cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl Call_8cb830(ArgTag4* arg) {
    Dispatch2* self = (Dispatch2*)TlsGetValue(g_AM_Data_cba834);
    DispatchTarget* owner = self->m_owner;
    owner->Slot2(arg, arg->m_tag);
}

// FUNCTION: SpinTires.exe 0x8cd4e0 _Call_8cd4e0 size=35
// RELOC: 0x1 DIR32 _g_AM_Data_cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl Call_8cd4e0(ArgTag4* arg) {
    Dispatch2* self = (Dispatch2*)TlsGetValue(g_AM_Data_cba834);
    DispatchTarget* owner = self->m_owner;
    owner->Slot2(arg, arg->m_tag);
}

// FUNCTION: SpinTires.exe 0x8cee30 _Call_8cee30 size=35
// RELOC: 0x1 DIR32 _g_AM_Data_cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl Call_8cee30(ArgTag4* arg) {
    Dispatch2* self = (Dispatch2*)TlsGetValue(g_AM_Data_cba834);
    DispatchTarget* owner = self->m_owner;
    owner->Slot2(arg, arg->m_tag);
}

// FUNCTION: SpinTires.exe 0x8cf000 _Call_8cf000 size=35
// RELOC: 0x1 DIR32 _g_AM_Data_cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl Call_8cf000(ArgTag4* arg) {
    Dispatch2* self = (Dispatch2*)TlsGetValue(g_AM_Data_cba834);
    DispatchTarget* owner = self->m_owner;
    owner->Slot2(arg, arg->m_tag);
}

// FUNCTION: SpinTires.exe 0x8cf060 _Call_8cf060 size=35
// RELOC: 0x1 DIR32 _g_AM_Data_cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl Call_8cf060(ArgTag4* arg) {
    Dispatch2* self = (Dispatch2*)TlsGetValue(g_AM_Data_cba834);
    DispatchTarget* owner = self->m_owner;
    owner->Slot2(arg, arg->m_tag);
}

// FUNCTION: SpinTires.exe 0x8cf0c0 _Call_8cf0c0 size=35
// RELOC: 0x1 DIR32 _g_AM_Data_cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl Call_8cf0c0(ArgTag4* arg) {
    Dispatch2* self = (Dispatch2*)TlsGetValue(g_AM_Data_cba834);
    DispatchTarget* owner = self->m_owner;
    owner->Slot2(arg, arg->m_tag);
}

// FUNCTION: SpinTires.exe 0x8cf120 _Call_8cf120 size=35
// RELOC: 0x1 DIR32 _g_AM_Data_cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl Call_8cf120(ArgTag4* arg) {
    Dispatch2* self = (Dispatch2*)TlsGetValue(g_AM_Data_cba834);
    DispatchTarget* owner = self->m_owner;
    owner->Slot2(arg, arg->m_tag);
}

// FUNCTION: SpinTires.exe 0x8cf180 _Call_8cf180 size=35
// RELOC: 0x1 DIR32 _g_AM_Data_cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl Call_8cf180(ArgTag4* arg) {
    Dispatch2* self = (Dispatch2*)TlsGetValue(g_AM_Data_cba834);
    DispatchTarget* owner = self->m_owner;
    owner->Slot2(arg, arg->m_tag);
}

// FUNCTION: SpinTires.exe 0x8cf670 _Call_8cf670 size=35
// RELOC: 0x1 DIR32 _g_AM_Data_cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl Call_8cf670(ArgTag4* arg) {
    Dispatch2* self = (Dispatch2*)TlsGetValue(g_AM_Data_cba834);
    DispatchTarget* owner = self->m_owner;
    owner->Slot2(arg, arg->m_tag);
}

// FUNCTION: SpinTires.exe 0x8d31c0 _Call_8d31c0 size=35
// RELOC: 0x1 DIR32 _g_AM_Data_cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl Call_8d31c0(ArgTag4* arg) {
    Dispatch2* self = (Dispatch2*)TlsGetValue(g_AM_Data_cba834);
    DispatchTarget* owner = self->m_owner;
    owner->Slot2(arg, arg->m_tag);
}

// FUNCTION: SpinTires.exe 0x8d8940 _Call_8d8940 size=35
// RELOC: 0x1 DIR32 _g_AM_Data_cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl Call_8d8940(ArgTag4* arg) {
    Dispatch2* self = (Dispatch2*)TlsGetValue(g_AM_Data_cba834);
    DispatchTarget* owner = self->m_owner;
    owner->Slot2(arg, arg->m_tag);
}

// FUNCTION: SpinTires.exe 0x8d8d30 _Call_8d8d30 size=35
// RELOC: 0x1 DIR32 _g_AM_Data_cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl Call_8d8d30(ArgTag4* arg) {
    Dispatch2* self = (Dispatch2*)TlsGetValue(g_AM_Data_cba834);
    DispatchTarget* owner = self->m_owner;
    owner->Slot2(arg, arg->m_tag);
}

// FUNCTION: SpinTires.exe 0x8d9000 _Call_8d9000 size=35
// RELOC: 0x1 DIR32 _g_AM_Data_cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl Call_8d9000(ArgTag4* arg) {
    Dispatch2* self = (Dispatch2*)TlsGetValue(g_AM_Data_cba834);
    DispatchTarget* owner = self->m_owner;
    owner->Slot2(arg, arg->m_tag);
}

// FUNCTION: SpinTires.exe 0x8d9140 _Call_8d9140 size=35
// RELOC: 0x1 DIR32 _g_AM_Data_cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl Call_8d9140(ArgTag4* arg) {
    Dispatch2* self = (Dispatch2*)TlsGetValue(g_AM_Data_cba834);
    DispatchTarget* owner = self->m_owner;
    owner->Slot2(arg, arg->m_tag);
}

// FUNCTION: SpinTires.exe 0x8d91e0 _Call_8d91e0 size=35
// RELOC: 0x1 DIR32 _g_AM_Data_cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl Call_8d91e0(ArgTag4* arg) {
    Dispatch2* self = (Dispatch2*)TlsGetValue(g_AM_Data_cba834);
    DispatchTarget* owner = self->m_owner;
    owner->Slot2(arg, arg->m_tag);
}

// FUNCTION: SpinTires.exe 0x8db260 _Call_8db260 size=35
// RELOC: 0x1 DIR32 _g_AM_Data_cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl Call_8db260(ArgTag4* arg) {
    Dispatch2* self = (Dispatch2*)TlsGetValue(g_AM_Data_cba834);
    DispatchTarget* owner = self->m_owner;
    owner->Slot2(arg, arg->m_tag);
}

// FUNCTION: SpinTires.exe 0x8db300 _Call_8db300 size=35
// RELOC: 0x1 DIR32 _g_AM_Data_cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl Call_8db300(ArgTag4* arg) {
    Dispatch2* self = (Dispatch2*)TlsGetValue(g_AM_Data_cba834);
    DispatchTarget* owner = self->m_owner;
    owner->Slot2(arg, arg->m_tag);
}

// FUNCTION: SpinTires.exe 0x8db600 _Call_8db600 size=35
// RELOC: 0x1 DIR32 _g_AM_Data_cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl Call_8db600(ArgTag4* arg) {
    Dispatch2* self = (Dispatch2*)TlsGetValue(g_AM_Data_cba834);
    DispatchTarget* owner = self->m_owner;
    owner->Slot2(arg, arg->m_tag);
}

// FUNCTION: SpinTires.exe 0x8db710 _Call_8db710 size=35
// RELOC: 0x1 DIR32 _g_AM_Data_cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl Call_8db710(ArgTag4* arg) {
    Dispatch2* self = (Dispatch2*)TlsGetValue(g_AM_Data_cba834);
    DispatchTarget* owner = self->m_owner;
    owner->Slot2(arg, arg->m_tag);
}

// FUNCTION: SpinTires.exe 0x8dc6f0 _Call_8dc6f0 size=35
// RELOC: 0x1 DIR32 _g_AM_Data_cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl Call_8dc6f0(ArgTag4* arg) {
    Dispatch2* self = (Dispatch2*)TlsGetValue(g_AM_Data_cba834);
    DispatchTarget* owner = self->m_owner;
    owner->Slot2(arg, arg->m_tag);
}

// FUNCTION: SpinTires.exe 0x8dc750 _Call_8dc750 size=35
// RELOC: 0x1 DIR32 _g_AM_Data_cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl Call_8dc750(ArgTag4* arg) {
    Dispatch2* self = (Dispatch2*)TlsGetValue(g_AM_Data_cba834);
    DispatchTarget* owner = self->m_owner;
    owner->Slot2(arg, arg->m_tag);
}

// FUNCTION: SpinTires.exe 0x8dc880 _Call_8dc880 size=35
// RELOC: 0x1 DIR32 _g_AM_Data_cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl Call_8dc880(ArgTag4* arg) {
    Dispatch2* self = (Dispatch2*)TlsGetValue(g_AM_Data_cba834);
    DispatchTarget* owner = self->m_owner;
    owner->Slot2(arg, arg->m_tag);
}

// FUNCTION: SpinTires.exe 0x008cf1b0 ?Release_8cf1b0@Dispatch3@exe_am@@QAEPAXI@Z size=50
// RELOC: 0xa DIR32 _g_AM_Vtbl_bece58
// RELOC: 0x11 DIR32 _g_AM_Data_cba834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
void* Dispatch3::Release_8cf1b0(u32 flags) {
    m_vtable = &g_AM_Vtbl_bece58;
    if (flags & 1) {
        Dispatch2* self = (Dispatch2*)TlsGetValue(g_AM_Data_cba834);
        DispatchTarget* owner = self->m_owner;
        owner->Slot2(this, m_tag);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x8cf1f0 ?Release_8cf1f0@Dispatch3@exe_am@@QAEPAXI@Z size=50
// RELOC: 0xa DIR32 _g_AM_Vtbl_bece58
// RELOC: 0x11 DIR32 _g_AM_Data_cba834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
void* Dispatch3::Release_8cf1f0(u32 flags) {
    m_vtable = &g_AM_Vtbl_bece58;
    if (flags & 1) {
        Dispatch2* self = (Dispatch2*)TlsGetValue(g_AM_Data_cba834);
        DispatchTarget* owner = self->m_owner;
        owner->Slot2(this, m_tag);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x8cf230 ?Release_8cf230@Dispatch3@exe_am@@QAEPAXI@Z size=50
// RELOC: 0xa DIR32 _g_AM_Vtbl_bece58
// RELOC: 0x11 DIR32 _g_AM_Data_cba834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
void* Dispatch3::Release_8cf230(u32 flags) {
    m_vtable = &g_AM_Vtbl_bece58;
    if (flags & 1) {
        Dispatch2* self = (Dispatch2*)TlsGetValue(g_AM_Data_cba834);
        DispatchTarget* owner = self->m_owner;
        owner->Slot2(this, m_tag);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x8cf270 ?Release_8cf270@Dispatch3@exe_am@@QAEPAXI@Z size=50
// RELOC: 0xa DIR32 _g_AM_Vtbl_bece58
// RELOC: 0x11 DIR32 _g_AM_Data_cba834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
void* Dispatch3::Release_8cf270(u32 flags) {
    m_vtable = &g_AM_Vtbl_bece58;
    if (flags & 1) {
        Dispatch2* self = (Dispatch2*)TlsGetValue(g_AM_Data_cba834);
        DispatchTarget* owner = self->m_owner;
        owner->Slot2(this, m_tag);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x8cf2b0 ?Release_8cf2b0@Dispatch3@exe_am@@QAEPAXI@Z size=50
// RELOC: 0xa DIR32 _g_AM_Vtbl_bece58
// RELOC: 0x11 DIR32 _g_AM_Data_cba834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
void* Dispatch3::Release_8cf2b0(u32 flags) {
    m_vtable = &g_AM_Vtbl_bece58;
    if (flags & 1) {
        Dispatch2* self = (Dispatch2*)TlsGetValue(g_AM_Data_cba834);
        DispatchTarget* owner = self->m_owner;
        owner->Slot2(this, m_tag);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x8cf2f0 ?Release_8cf2f0@Dispatch3@exe_am@@QAEPAXI@Z size=50
// RELOC: 0xa DIR32 _g_AM_Vtbl_bece58
// RELOC: 0x11 DIR32 _g_AM_Data_cba834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
void* Dispatch3::Release_8cf2f0(u32 flags) {
    m_vtable = &g_AM_Vtbl_bece58;
    if (flags & 1) {
        Dispatch2* self = (Dispatch2*)TlsGetValue(g_AM_Data_cba834);
        DispatchTarget* owner = self->m_owner;
        owner->Slot2(this, m_tag);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x8d9070 ?Release_8d9070@Dispatch3@exe_am@@QAEPAXI@Z size=50
// RELOC: 0xa DIR32 _g_AM_Vtbl_bece58
// RELOC: 0x11 DIR32 _g_AM_Data_cba834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
void* Dispatch3::Release_8d9070(u32 flags) {
    m_vtable = &g_AM_Vtbl_bece58;
    if (flags & 1) {
        Dispatch2* self = (Dispatch2*)TlsGetValue(g_AM_Data_cba834);
        DispatchTarget* owner = self->m_owner;
        owner->Slot2(this, m_tag);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x8d9250 ?Release_8d9250@Dispatch3@exe_am@@QAEPAXI@Z size=50
// RELOC: 0xa DIR32 _g_AM_Vtbl_bece58
// RELOC: 0x11 DIR32 _g_AM_Data_cba834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
void* Dispatch3::Release_8d9250(u32 flags) {
    m_vtable = &g_AM_Vtbl_bece58;
    if (flags & 1) {
        Dispatch2* self = (Dispatch2*)TlsGetValue(g_AM_Data_cba834);
        DispatchTarget* owner = self->m_owner;
        owner->Slot2(this, m_tag);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x8d9290 ?Release_8d9290@Dispatch3@exe_am@@QAEPAXI@Z size=50
// RELOC: 0xa DIR32 _g_AM_Vtbl_bece58
// RELOC: 0x11 DIR32 _g_AM_Data_cba834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
void* Dispatch3::Release_8d9290(u32 flags) {
    m_vtable = &g_AM_Vtbl_bece58;
    if (flags & 1) {
        Dispatch2* self = (Dispatch2*)TlsGetValue(g_AM_Data_cba834);
        DispatchTarget* owner = self->m_owner;
        owner->Slot2(this, m_tag);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x8db330 ?Release_8db330@Dispatch3@exe_am@@QAEPAXI@Z size=50
// RELOC: 0xa DIR32 _g_AM_Vtbl_bece58
// RELOC: 0x11 DIR32 _g_AM_Data_cba834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
void* Dispatch3::Release_8db330(u32 flags) {
    m_vtable = &g_AM_Vtbl_bece58;
    if (flags & 1) {
        Dispatch2* self = (Dispatch2*)TlsGetValue(g_AM_Data_cba834);
        DispatchTarget* owner = self->m_owner;
        owner->Slot2(this, m_tag);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x8db370 ?Release_8db370@Dispatch3@exe_am@@QAEPAXI@Z size=50
// RELOC: 0xa DIR32 _g_AM_Vtbl_bece58
// RELOC: 0x11 DIR32 _g_AM_Data_cba834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
void* Dispatch3::Release_8db370(u32 flags) {
    m_vtable = &g_AM_Vtbl_bece58;
    if (flags & 1) {
        Dispatch2* self = (Dispatch2*)TlsGetValue(g_AM_Data_cba834);
        DispatchTarget* owner = self->m_owner;
        owner->Slot2(this, m_tag);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x8db640 ?Release_8db640@Dispatch3@exe_am@@QAEPAXI@Z size=50
// RELOC: 0xa DIR32 _g_AM_Vtbl_bece58
// RELOC: 0x11 DIR32 _g_AM_Data_cba834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
void* Dispatch3::Release_8db640(u32 flags) {
    m_vtable = &g_AM_Vtbl_bece58;
    if (flags & 1) {
        Dispatch2* self = (Dispatch2*)TlsGetValue(g_AM_Data_cba834);
        DispatchTarget* owner = self->m_owner;
        owner->Slot2(this, m_tag);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x8db740 ?Release_8db740@Dispatch3@exe_am@@QAEPAXI@Z size=50
// RELOC: 0xa DIR32 _g_AM_Vtbl_bece58
// RELOC: 0x11 DIR32 _g_AM_Data_cba834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
void* Dispatch3::Release_8db740(u32 flags) {
    m_vtable = &g_AM_Vtbl_bece58;
    if (flags & 1) {
        Dispatch2* self = (Dispatch2*)TlsGetValue(g_AM_Data_cba834);
        DispatchTarget* owner = self->m_owner;
        owner->Slot2(this, m_tag);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x8db780 ?Release_8db780@Dispatch3@exe_am@@QAEPAXI@Z size=50
// RELOC: 0xa DIR32 _g_AM_Vtbl_bece58
// RELOC: 0x11 DIR32 _g_AM_Data_cba834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
void* Dispatch3::Release_8db780(u32 flags) {
    m_vtable = &g_AM_Vtbl_bece58;
    if (flags & 1) {
        Dispatch2* self = (Dispatch2*)TlsGetValue(g_AM_Data_cba834);
        DispatchTarget* owner = self->m_owner;
        owner->Slot2(this, m_tag);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x8dc800 ?Release_8dc800@Dispatch3@exe_am@@QAEPAXI@Z size=50
// RELOC: 0xa DIR32 _g_AM_Vtbl_bece58
// RELOC: 0x11 DIR32 _g_AM_Data_cba834
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
void* Dispatch3::Release_8dc800(u32 flags) {
    m_vtable = &g_AM_Vtbl_bece58;
    if (flags & 1) {
        Dispatch2* self = (Dispatch2*)TlsGetValue(g_AM_Data_cba834);
        DispatchTarget* owner = self->m_owner;
        owner->Slot2(this, m_tag);
    }
    return this;
}

// FUNCTION: SpinTires.exe 0x008cf630 ?Free_8cf630@Range3@exe_am@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_AM_00C9D034
// RELOC: 0x28 DIR32 _g_AM_00C9D034
void Range3::Free_8cf630() {
    u32 cap = m_limit;
    m_size = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_AM_00C9D034)->Free(m_begin, (cap & 0x3fffffff) * 4);
    }
    m_begin = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x8cf700 ?Free_8cf700@Range3@exe_am@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_AM_00C9D034
// RELOC: 0x28 DIR32 _g_AM_00C9D034
void Range3::Free_8cf700() {
    u32 cap = m_limit;
    m_size = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_AM_00C9D034)->Free(m_begin, (cap & 0x3fffffff) * 4);
    }
    m_begin = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x8d3000 ?Free_8d3000@Range3@exe_am@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_AM_00C9D034
// RELOC: 0x28 DIR32 _g_AM_00C9D034
void Range3::Free_8d3000() {
    u32 cap = m_limit;
    m_size = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_AM_00C9D034)->Free(m_begin, (cap & 0x3fffffff) * 4);
    }
    m_begin = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x8d3080 ?Free_8d3080@Range3@exe_am@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_AM_00C9D034
// RELOC: 0x28 DIR32 _g_AM_00C9D034
void Range3::Free_8d3080() {
    u32 cap = m_limit;
    m_size = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_AM_00C9D034)->Free(m_begin, (cap & 0x3fffffff) * 4);
    }
    m_begin = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x8d3100 ?Free_8d3100@Range3@exe_am@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_AM_00C9D034
// RELOC: 0x28 DIR32 _g_AM_00C9D034
void Range3::Free_8d3100() {
    u32 cap = m_limit;
    m_size = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_AM_00C9D034)->Free(m_begin, (cap & 0x3fffffff) * 4);
    }
    m_begin = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x8d3180 ?Free_8d3180@Range3@exe_am@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_AM_00C9D034
// RELOC: 0x28 DIR32 _g_AM_00C9D034
void Range3::Free_8d3180() {
    u32 cap = m_limit;
    m_size = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_AM_00C9D034)->Free(m_begin, (cap & 0x3fffffff) * 4);
    }
    m_begin = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x8d8370 ?Free_8d8370@Range3@exe_am@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_AM_00C9D034
// RELOC: 0x28 DIR32 _g_AM_00C9D034
void Range3::Free_8d8370() {
    u32 cap = m_limit;
    m_size = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_AM_00C9D034)->Free(m_begin, (cap & 0x3fffffff) * 4);
    }
    m_begin = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x8d8560 ?Free_8d8560@Range3@exe_am@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_AM_00C9D034
// RELOC: 0x28 DIR32 _g_AM_00C9D034
void Range3::Free_8d8560() {
    u32 cap = m_limit;
    m_size = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_AM_00C9D034)->Free(m_begin, (cap & 0x3fffffff) * 4);
    }
    m_begin = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x8d85c0 ?Free_8d85c0@Range3@exe_am@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_AM_00C9D034
// RELOC: 0x28 DIR32 _g_AM_00C9D034
void Range3::Free_8d85c0() {
    u32 cap = m_limit;
    m_size = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_AM_00C9D034)->Free(m_begin, (cap & 0x3fffffff) * 4);
    }
    m_begin = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x8d8620 ?Free_8d8620@Range3@exe_am@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_AM_00C9D034
// RELOC: 0x28 DIR32 _g_AM_00C9D034
void Range3::Free_8d8620() {
    u32 cap = m_limit;
    m_size = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_AM_00C9D034)->Free(m_begin, (cap & 0x3fffffff) * 4);
    }
    m_begin = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x8d86b0 ?Free_8d86b0@Range3@exe_am@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_AM_00C9D034
// RELOC: 0x28 DIR32 _g_AM_00C9D034
void Range3::Free_8d86b0() {
    u32 cap = m_limit;
    m_size = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_AM_00C9D034)->Free(m_begin, (cap & 0x3fffffff) * 4);
    }
    m_begin = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x8d8710 ?Free_8d8710@Range3@exe_am@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_AM_00C9D034
// RELOC: 0x28 DIR32 _g_AM_00C9D034
void Range3::Free_8d8710() {
    u32 cap = m_limit;
    m_size = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_AM_00C9D034)->Free(m_begin, (cap & 0x3fffffff) * 4);
    }
    m_begin = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x8d9500 ?Free_8d9500@Range3@exe_am@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_AM_00C9D034
// RELOC: 0x28 DIR32 _g_AM_00C9D034
void Range3::Free_8d9500() {
    u32 cap = m_limit;
    m_size = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_AM_00C9D034)->Free(m_begin, (cap & 0x3fffffff) * 4);
    }
    m_begin = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x8d9540 ?Free_8d9540@Range3@exe_am@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_AM_00C9D034
// RELOC: 0x28 DIR32 _g_AM_00C9D034
void Range3::Free_8d9540() {
    u32 cap = m_limit;
    m_size = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_AM_00C9D034)->Free(m_begin, (cap & 0x3fffffff) * 4);
    }
    m_begin = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x8db880 ?Free_8db880@Range3@exe_am@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_AM_00C9D02C
// RELOC: 0x28 DIR32 _g_AM_00C9D02C
void Range3::Free_8db880() {
    u32 cap = m_limit;
    m_size = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_AM_00C9D02C)->Free(m_begin, (cap & 0x3fffffff) * 4);
    }
    m_begin = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x8db8c0 ?Free_8db8c0@Range3@exe_am@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_AM_00C9D02C
// RELOC: 0x28 DIR32 _g_AM_00C9D02C
void Range3::Free_8db8c0() {
    u32 cap = m_limit;
    m_size = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_AM_00C9D02C)->Free(m_begin, (cap & 0x3fffffff) * 4);
    }
    m_begin = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x8dc1b0 ?Free_8dc1b0@Range3@exe_am@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_AM_00C9D02C
// RELOC: 0x28 DIR32 _g_AM_00C9D02C
void Range3::Free_8dc1b0() {
    u32 cap = m_limit;
    m_size = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_AM_00C9D02C)->Free(m_begin, (cap & 0x3fffffff) * 4);
    }
    m_begin = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x8dc210 ?Free_8dc210@Range3@exe_am@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_AM_00C9D02C
// RELOC: 0x28 DIR32 _g_AM_00C9D02C
void Range3::Free_8dc210() {
    u32 cap = m_limit;
    m_size = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_AM_00C9D02C)->Free(m_begin, (cap & 0x3fffffff) * 4);
    }
    m_begin = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x8deca0 ?Free_8deca0@Range3@exe_am@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_AM_00C9D02C
// RELOC: 0x28 DIR32 _g_AM_00C9D02C
void Range3::Free_8deca0() {
    u32 cap = m_limit;
    m_size = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_AM_00C9D02C)->Free(m_begin, (cap & 0x3fffffff) * 4);
    }
    m_begin = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x8dee60 ?Free_8dee60@Range3@exe_am@@QAEXXZ size=61
// RELOC: 0x13 DIR32 _g_AM_00C9D02C
// RELOC: 0x28 DIR32 _g_AM_00C9D02C
void Range3::Free_8dee60() {
    u32 cap = m_limit;
    m_size = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_AM_00C9D02C)->Free(m_begin, (cap & 0x3fffffff) * 4);
    }
    m_begin = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008c00d0 _Tag_8c00d0 size=34
// RELOC: 0x1 DIR32 _g_AM_Data_cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl Tag_8c00d0(void* arg) {
    Dispatch2* self = (Dispatch2*)TlsGetValue(g_AM_Data_cba834);
    DispatchTargetB* owner = (DispatchTargetB*)self->m_owner;
    Entry4* e = owner->Slot1(arg);
    e->m_tag = (u16)(u32)arg;
}

// FUNCTION: SpinTires.exe 0x8c5620 _Tag_8c5620 size=34
// RELOC: 0x1 DIR32 _g_AM_Data_cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl Tag_8c5620(void* arg) {
    Dispatch2* self = (Dispatch2*)TlsGetValue(g_AM_Data_cba834);
    DispatchTargetB* owner = (DispatchTargetB*)self->m_owner;
    Entry4* e = owner->Slot1(arg);
    e->m_tag = (u16)(u32)arg;
}

// FUNCTION: SpinTires.exe 0x8cce80 _Tag_8cce80 size=34
// RELOC: 0x1 DIR32 _g_AM_Data_cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl Tag_8cce80(void* arg) {
    Dispatch2* self = (Dispatch2*)TlsGetValue(g_AM_Data_cba834);
    DispatchTargetB* owner = (DispatchTargetB*)self->m_owner;
    Entry4* e = owner->Slot1(arg);
    e->m_tag = (u16)(u32)arg;
}

// FUNCTION: SpinTires.exe 0x8cceb0 _Tag_8cceb0 size=34
// RELOC: 0x1 DIR32 _g_AM_Data_cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl Tag_8cceb0(void* arg) {
    Dispatch2* self = (Dispatch2*)TlsGetValue(g_AM_Data_cba834);
    DispatchTargetB* owner = (DispatchTargetB*)self->m_owner;
    Entry4* e = owner->Slot1(arg);
    e->m_tag = (u16)(u32)arg;
}

// FUNCTION: SpinTires.exe 0x8cee80 _Tag_8cee80 size=34
// RELOC: 0x1 DIR32 _g_AM_Data_cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl Tag_8cee80(void* arg) {
    Dispatch2* self = (Dispatch2*)TlsGetValue(g_AM_Data_cba834);
    DispatchTargetB* owner = (DispatchTargetB*)self->m_owner;
    Entry4* e = owner->Slot1(arg);
    e->m_tag = (u16)(u32)arg;
}

// FUNCTION: SpinTires.exe 0x8ceeb0 _Tag_8ceeb0 size=34
// RELOC: 0x1 DIR32 _g_AM_Data_cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl Tag_8ceeb0(void* arg) {
    Dispatch2* self = (Dispatch2*)TlsGetValue(g_AM_Data_cba834);
    DispatchTargetB* owner = (DispatchTargetB*)self->m_owner;
    Entry4* e = owner->Slot1(arg);
    e->m_tag = (u16)(u32)arg;
}

// FUNCTION: SpinTires.exe 0x8ceee0 _Tag_8ceee0 size=34
// RELOC: 0x1 DIR32 _g_AM_Data_cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl Tag_8ceee0(void* arg) {
    Dispatch2* self = (Dispatch2*)TlsGetValue(g_AM_Data_cba834);
    DispatchTargetB* owner = (DispatchTargetB*)self->m_owner;
    Entry4* e = owner->Slot1(arg);
    e->m_tag = (u16)(u32)arg;
}

// FUNCTION: SpinTires.exe 0x8cef10 _Tag_8cef10 size=34
// RELOC: 0x1 DIR32 _g_AM_Data_cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl Tag_8cef10(void* arg) {
    Dispatch2* self = (Dispatch2*)TlsGetValue(g_AM_Data_cba834);
    DispatchTargetB* owner = (DispatchTargetB*)self->m_owner;
    Entry4* e = owner->Slot1(arg);
    e->m_tag = (u16)(u32)arg;
}

// FUNCTION: SpinTires.exe 0x8cef40 _Tag_8cef40 size=34
// RELOC: 0x1 DIR32 _g_AM_Data_cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl Tag_8cef40(void* arg) {
    Dispatch2* self = (Dispatch2*)TlsGetValue(g_AM_Data_cba834);
    DispatchTargetB* owner = (DispatchTargetB*)self->m_owner;
    Entry4* e = owner->Slot1(arg);
    e->m_tag = (u16)(u32)arg;
}

// FUNCTION: SpinTires.exe 0x8d8910 _Tag_8d8910 size=34
// RELOC: 0x1 DIR32 _g_AM_Data_cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl Tag_8d8910(void* arg) {
    Dispatch2* self = (Dispatch2*)TlsGetValue(g_AM_Data_cba834);
    DispatchTargetB* owner = (DispatchTargetB*)self->m_owner;
    Entry4* e = owner->Slot1(arg);
    e->m_tag = (u16)(u32)arg;
}

// FUNCTION: SpinTires.exe 0x8d90b0 _Tag_8d90b0 size=34
// RELOC: 0x1 DIR32 _g_AM_Data_cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl Tag_8d90b0(void* arg) {
    Dispatch2* self = (Dispatch2*)TlsGetValue(g_AM_Data_cba834);
    DispatchTargetB* owner = (DispatchTargetB*)self->m_owner;
    Entry4* e = owner->Slot1(arg);
    e->m_tag = (u16)(u32)arg;
}

// FUNCTION: SpinTires.exe 0x8d91b0 _Tag_8d91b0 size=34
// RELOC: 0x1 DIR32 _g_AM_Data_cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl Tag_8d91b0(void* arg) {
    Dispatch2* self = (Dispatch2*)TlsGetValue(g_AM_Data_cba834);
    DispatchTargetB* owner = (DispatchTargetB*)self->m_owner;
    Entry4* e = owner->Slot1(arg);
    e->m_tag = (u16)(u32)arg;
}

// FUNCTION: SpinTires.exe 0x8dc720 _Tag_8dc720 size=34
// RELOC: 0x1 DIR32 _g_AM_Data_cba834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl Tag_8dc720(void* arg) {
    Dispatch2* self = (Dispatch2*)TlsGetValue(g_AM_Data_cba834);
    DispatchTargetB* owner = (DispatchTargetB*)self->m_owner;
    Entry4* e = owner->Slot1(arg);
    e->m_tag = (u16)(u32)arg;
}

// FUNCTION: SpinTires.exe 0x8cf4b0 ?FreeArg_8cf4b0@Range3@exe_am@@QAEXPAUAllocator@2@@Z size=58
void Range3::FreeArg_8cf4b0(Allocator* alloc) {
    u32 cap = m_limit;
    m_size = 0;
    if (!(cap & 0x80000000)) {
        alloc->Free(m_begin, (cap & 0x3fffffff) * 4);
    }
    m_begin = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x8d2f00 ?FreeArg_8d2f00@Range3@exe_am@@QAEXPAUAllocator@2@@Z size=58
void Range3::FreeArg_8d2f00(Allocator* alloc) {
    u32 cap = m_limit;
    m_size = 0;
    if (!(cap & 0x80000000)) {
        alloc->Free(m_begin, (cap & 0x3fffffff) * 4);
    }
    m_begin = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x8d2f80 ?FreeArg_8d2f80@Range3@exe_am@@QAEXPAUAllocator@2@@Z size=58
void Range3::FreeArg_8d2f80(Allocator* alloc) {
    u32 cap = m_limit;
    m_size = 0;
    if (!(cap & 0x80000000)) {
        alloc->Free(m_begin, (cap & 0x3fffffff) * 4);
    }
    m_begin = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x8d80d0 ?FreeArg_8d80d0@Range3@exe_am@@QAEXPAUAllocator@2@@Z size=58
void Range3::FreeArg_8d80d0(Allocator* alloc) {
    u32 cap = m_limit;
    m_size = 0;
    if (!(cap & 0x80000000)) {
        alloc->Free(m_begin, (cap & 0x3fffffff) * 4);
    }
    m_begin = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x8d83e0 ?FreeArg_8d83e0@Range3@exe_am@@QAEXPAUAllocator@2@@Z size=58
void Range3::FreeArg_8d83e0(Allocator* alloc) {
    u32 cap = m_limit;
    m_size = 0;
    if (!(cap & 0x80000000)) {
        alloc->Free(m_begin, (cap & 0x3fffffff) * 4);
    }
    m_begin = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x8d9300 ?FreeArg_8d9300@Range3@exe_am@@QAEXPAUAllocator@2@@Z size=58
void Range3::FreeArg_8d9300(Allocator* alloc) {
    u32 cap = m_limit;
    m_size = 0;
    if (!(cap & 0x80000000)) {
        alloc->Free(m_begin, (cap & 0x3fffffff) * 4);
    }
    m_begin = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x8db840 ?FreeArg_8db840@Range3@exe_am@@QAEXPAUAllocator@2@@Z size=58
void Range3::FreeArg_8db840(Allocator* alloc) {
    u32 cap = m_limit;
    m_size = 0;
    if (!(cap & 0x80000000)) {
        alloc->Free(m_begin, (cap & 0x3fffffff) * 4);
    }
    m_begin = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x8dc130 ?FreeArg_8dc130@Range3@exe_am@@QAEXPAUAllocator@2@@Z size=58
void Range3::FreeArg_8dc130(Allocator* alloc) {
    u32 cap = m_limit;
    m_size = 0;
    if (!(cap & 0x80000000)) {
        alloc->Free(m_begin, (cap & 0x3fffffff) * 4);
    }
    m_begin = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x8de760 ?FreeArg_8de760@Range3@exe_am@@QAEXPAUAllocator@2@@Z size=58
void Range3::FreeArg_8de760(Allocator* alloc) {
    u32 cap = m_limit;
    m_size = 0;
    if (!(cap & 0x80000000)) {
        alloc->Free(m_begin, (cap & 0x3fffffff) * 4);
    }
    m_begin = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008cee10 ?Scale4_8cee10@Scaler@exe_am@@QAEXHH@Z size=19
void Scaler::Scale4_8cee10(s32 a, s32 b) {
    Slot4(a, b * 4);
}

// FUNCTION: SpinTires.exe 0x8d2c30 ?Scale4_8d2c30@Scaler@exe_am@@QAEXHH@Z size=19
void Scaler::Scale4_8d2c30(s32 a, s32 b) {
    Slot4(a, b * 4);
}

// FUNCTION: SpinTires.exe 0x8d2e50 ?Scale4_8d2e50@Scaler@exe_am@@QAEXHH@Z size=19
void Scaler::Scale4_8d2e50(s32 a, s32 b) {
    Slot4(a, b * 4);
}

// FUNCTION: SpinTires.exe 0x8d7d30 ?Scale4_8d7d30@Scaler@exe_am@@QAEXHH@Z size=19
void Scaler::Scale4_8d7d30(s32 a, s32 b) {
    Slot4(a, b * 4);
}

// FUNCTION: SpinTires.exe 0x8d7d50 ?Scale4_8d7d50@Scaler@exe_am@@QAEXHH@Z size=19
void Scaler::Scale4_8d7d50(s32 a, s32 b) {
    Slot4(a, b * 4);
}

// FUNCTION: SpinTires.exe 0x8d8ec0 ?Scale4_8d8ec0@Scaler@exe_am@@QAEXHH@Z size=19
void Scaler::Scale4_8d8ec0(s32 a, s32 b) {
    Slot4(a, b * 4);
}

// FUNCTION: SpinTires.exe 0x8db1d0 ?Scale4_8db1d0@Scaler@exe_am@@QAEXHH@Z size=19
void Scaler::Scale4_8db1d0(s32 a, s32 b) {
    Slot4(a, b * 4);
}

// FUNCTION: SpinTires.exe 0x8dbf30 ?Scale4_8dbf30@Scaler@exe_am@@QAEXHH@Z size=19
void Scaler::Scale4_8dbf30(s32 a, s32 b) {
    Slot4(a, b * 4);
}

// FUNCTION: SpinTires.exe 0x8dd850 ?Scale4_8dd850@Scaler@exe_am@@QAEXHH@Z size=19
void Scaler::Scale4_8dd850(s32 a, s32 b) {
    Slot4(a, b * 4);
}

// FUNCTION: SpinTires.exe 0x8cce00 ?Scale16_8cce00@Scaler@exe_am@@QAEXHH@Z size=18
void Scaler::Scale16_8cce00(s32 a, s32 b) {
    Slot4(a, b * 16);
}

// FUNCTION: SpinTires.exe 0x8cce30 ?Scale16_8cce30@Scaler@exe_am@@QAEXHH@Z size=18
void Scaler::Scale16_8cce30(s32 a, s32 b) {
    Slot4(a, b * 16);
}

// FUNCTION: SpinTires.exe 0x8d0fc0 ?Scale16_8d0fc0@Scaler@exe_am@@QAEXHH@Z size=18
void Scaler::Scale16_8d0fc0(s32 a, s32 b) {
    Slot4(a, b * 16);
}

// FUNCTION: SpinTires.exe 0x8dd870 ?Scale16_8dd870@Scaler@exe_am@@QAEXHH@Z size=18
void Scaler::Scale16_8dd870(s32 a, s32 b) {
    Slot4(a, b * 16);
}

// FUNCTION: SpinTires.exe 0x8dd8a0 ?Scale16_8dd8a0@Scaler@exe_am@@QAEXHH@Z size=18
void Scaler::Scale16_8dd8a0(s32 a, s32 b) {
    Slot4(a, b * 16);
}

// FUNCTION: SpinTires.exe 0x8c43e0 ?Scale32_8c43e0@Scaler@exe_am@@QAEXHH@Z size=18
void Scaler::Scale32_8c43e0(s32 a, s32 b) {
    Slot4(a, b * 32);
}

// FUNCTION: SpinTires.exe 0x8c55c0 ?Scale32_8c55c0@Scaler@exe_am@@QAEXHH@Z size=18
void Scaler::Scale32_8c55c0(s32 a, s32 b) {
    Slot4(a, b * 32);
}

// FUNCTION: SpinTires.exe 0x8c43b0 ?Scale8_8c43b0@Scaler@exe_am@@QAEXHH@Z size=21
void Scaler::Scale8_8c43b0(s32 a, s32 b) {
    Slot4(a, b * 8);
}

// FUNCTION: SpinTires.exe 0x8d4660 ?Scale8_8d4660@Scaler@exe_am@@QAEXHH@Z size=21
void Scaler::Scale8_8d4660(s32 a, s32 b) {
    Slot4(a, b * 8);
}

// FUNCTION: SpinTires.exe 0x8d1050 ?Scale12_8d1050@Scaler@exe_am@@QAEXHH@Z size=22
void Scaler::Scale12_8d1050(s32 a, s32 b) {
    Slot4(a, b * 12);
}

// FUNCTION: SpinTires.exe 0x8dd830 ?Scale12_8dd830@Scaler@exe_am@@QAEXHH@Z size=22
void Scaler::Scale12_8dd830(s32 a, s32 b) {
    Slot4(a, b * 12);
}

// FUNCTION: SpinTires.exe 0x008dc9e0 ?Call1_8dc9e0@Fwd@exe_am@@QAEXXZ size=9
void Fwd::Call1_8dc9e0() {
    ((Inner1*)m_inner)->Slot1();
}

// FUNCTION: SpinTires.exe 0x8dca10 ?Call9_8dca10@Fwd@exe_am@@QAEXXZ size=9
void Fwd::Call9_8dca10() {
    ((Inner2*)m_inner)->Slot9();
}

// FUNCTION: SpinTires.exe 0x8dccd0 ?Call9_8dccd0@Fwd@exe_am@@QAEXXZ size=9
void Fwd::Call9_8dccd0() {
    ((Inner2*)m_inner)->Slot9();
}

// FUNCTION: SpinTires.exe 0x8dca60 ?Call5_8dca60@Fwd@exe_am@@QAEXXZ size=9
void Fwd::Call5_8dca60() {
    ((Inner2*)m_inner)->Slot5();
}

// FUNCTION: SpinTires.exe 0x8dcbc0 ?Call5_8dcbc0@Fwd@exe_am@@QAEXXZ size=9
void Fwd::Call5_8dcbc0() {
    ((Inner2*)m_inner)->Slot5();
}

// FUNCTION: SpinTires.exe 0x008c7fa0 _Call1_8c7fa0 size=28
// RELOC: 0x1 DIR32 _g_AM_Data_cba834
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl Call1_8c7fa0(void* arg) {
    Dispatch2* self = (Dispatch2*)TlsGetValue(g_AM_Data_cba834);
    DispatchTargetB* owner = (DispatchTargetB*)self->m_owner;
    owner->Slot1(arg);
}

// FUNCTION: SpinTires.exe 0x008d5d90 _Call1_8d5d90 size=28
// RELOC: 0x1 DIR32 _g_AM_Data_cba834
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl Call1_8d5d90(void* arg) {
    Dispatch2* self = (Dispatch2*)TlsGetValue(g_AM_Data_cba834);
    DispatchTargetB* owner = (DispatchTargetB*)self->m_owner;
    owner->Slot1(arg);
}

// FUNCTION: SpinTires.exe 0x008dd970 _Call1_8dd970 size=28
// RELOC: 0x1 DIR32 _g_AM_Data_cba834
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl Call1_8dd970(void* arg) {
    Dispatch2* self = (Dispatch2*)TlsGetValue(g_AM_Data_cba834);
    DispatchTargetB* owner = (DispatchTargetB*)self->m_owner;
    owner->Slot1(arg);
}

// FUNCTION: SpinTires.exe 0x008ddcb0 _Call1_8ddcb0 size=28
// RELOC: 0x1 DIR32 _g_AM_Data_cba834
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl Call1_8ddcb0(void* arg) {
    Dispatch2* self = (Dispatch2*)TlsGetValue(g_AM_Data_cba834);
    DispatchTargetB* owner = (DispatchTargetB*)self->m_owner;
    owner->Slot1(arg);
}

// FUNCTION: SpinTires.exe 0x008ddd40 _Call1_8ddd40 size=28
// RELOC: 0x1 DIR32 _g_AM_Data_cba834
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl Call1_8ddd40(void* arg) {
    Dispatch2* self = (Dispatch2*)TlsGetValue(g_AM_Data_cba834);
    DispatchTargetB* owner = (DispatchTargetB*)self->m_owner;
    owner->Slot1(arg);
}

// FUNCTION: SpinTires.exe 0x008d0e60 ?Swap3_8d0e60@Tail2@exe_am@@QAEXPAU12@@Z size=41
void Tail2::Swap3_8d0e60(Tail2* other) {
    s32 t = m_v0;
    m_v0 = other->m_v0;
    other->m_v0 = t;
    t = m_v4;
    m_v4 = other->m_v4;
    other->m_v4 = t;
    t = m_v8;
    m_v8 = other->m_v8;
    other->m_v8 = t;
}

// FUNCTION: SpinTires.exe 0x8d5be0 ?Swap4_8d5be0@Tail2@exe_am@@QAEXPAU12@@Z size=45
void Tail2::Swap4_8d5be0(Tail2* other) {
    s32 t = m_v0;
    m_v0 = other->m_v0;
    other->m_v0 = t;
    t = m_v4;
    m_v4 = other->m_v4;
    other->m_v4 = t;
    t = m_v8;
    m_v8 = other->m_v8;
    other->m_v8 = t;
    t = m_vC;
    m_vC = other->m_vC;
    other->m_vC = t;
}

// FUNCTION: SpinTires.exe 0x8dd4e0 ?Swap4_8dd4e0@Tail2@exe_am@@QAEXPAU12@@Z size=45
void Tail2::Swap4_8dd4e0(Tail2* other) {
    s32 t = m_v0;
    m_v0 = other->m_v0;
    other->m_v0 = t;
    t = m_v4;
    m_v4 = other->m_v4;
    other->m_v4 = t;
    t = m_v8;
    m_v8 = other->m_v8;
    other->m_v8 = t;
    t = m_vC;
    m_vC = other->m_vC;
    other->m_vC = t;
}

// FUNCTION: SpinTires.exe 0x008cd2d0 ?Free16_8cd2d0@Range3@exe_am@@QAEXXZ size=60
// RELOC: 0x13 DIR32 
// RELOC: 0x27 DIR32 _g_AM_00C9D034
void Range3::Free16_8cd2d0() {
    u32 cap = m_limit;
    m_size = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_AM_00C9D034)->Free(m_begin, (cap & 0x3fffffff) * 16);
    }
    m_begin = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008cd310 ?Free16_8cd310@Range3@exe_am@@QAEXXZ size=60
// RELOC: 0x13 DIR32 
// RELOC: 0x27 DIR32 _g_AM_00C9D034
void Range3::Free16_8cd310() {
    u32 cap = m_limit;
    m_size = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_AM_00C9D034)->Free(m_begin, (cap & 0x3fffffff) * 16);
    }
    m_begin = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008cd390 ?Free16_8cd390@Range3@exe_am@@QAEXXZ size=60
// RELOC: 0x13 DIR32 
// RELOC: 0x27 DIR32 _g_AM_00C9D034
void Range3::Free16_8cd390() {
    u32 cap = m_limit;
    m_size = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_AM_00C9D034)->Free(m_begin, (cap & 0x3fffffff) * 16);
    }
    m_begin = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008cd3d0 ?Free16_8cd3d0@Range3@exe_am@@QAEXXZ size=60
// RELOC: 0x13 DIR32 
// RELOC: 0x27 DIR32 _g_AM_00C9D034
void Range3::Free16_8cd3d0() {
    u32 cap = m_limit;
    m_size = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_AM_00C9D034)->Free(m_begin, (cap & 0x3fffffff) * 16);
    }
    m_begin = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008d1960 ?Free16_8d1960@Range3@exe_am@@QAEXXZ size=60
// RELOC: 0x13 DIR32 
// RELOC: 0x27 DIR32 _g_AM_00C9D034
void Range3::Free16_8d1960() {
    u32 cap = m_limit;
    m_size = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_AM_00C9D034)->Free(m_begin, (cap & 0x3fffffff) * 16);
    }
    m_begin = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008d1ad0 ?Free16_8d1ad0@Range3@exe_am@@QAEXXZ size=60
// RELOC: 0x13 DIR32 
// RELOC: 0x27 DIR32 _g_AM_00C9D034
void Range3::Free16_8d1ad0() {
    u32 cap = m_limit;
    m_size = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_AM_00C9D034)->Free(m_begin, (cap & 0x3fffffff) * 16);
    }
    m_begin = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008dece0 ?Free16_8dece0@Range3@exe_am@@QAEXXZ size=60
// RELOC: 0x13 DIR32 
// RELOC: 0x27 DIR32 _g_AM_00C9D02C
void Range3::Free16_8dece0() {
    u32 cap = m_limit;
    m_size = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_AM_00C9D02C)->Free(m_begin, (cap & 0x3fffffff) * 16);
    }
    m_begin = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008ded20 ?Free16_8ded20@Range3@exe_am@@QAEXXZ size=60
// RELOC: 0x13 DIR32 
// RELOC: 0x27 DIR32 _g_AM_00C9D02C
void Range3::Free16_8ded20() {
    u32 cap = m_limit;
    m_size = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_AM_00C9D02C)->Free(m_begin, (cap & 0x3fffffff) * 16);
    }
    m_begin = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008deea0 ?Free16_8deea0@Range3@exe_am@@QAEXXZ size=60
// RELOC: 0x13 DIR32 
// RELOC: 0x27 DIR32 _g_AM_00C9D02C
void Range3::Free16_8deea0() {
    u32 cap = m_limit;
    m_size = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_AM_00C9D02C)->Free(m_begin, (cap & 0x3fffffff) * 16);
    }
    m_begin = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008deee0 ?Free16_8deee0@Range3@exe_am@@QAEXXZ size=60
// RELOC: 0x13 DIR32 
// RELOC: 0x27 DIR32 _g_AM_00C9D02C
void Range3::Free16_8deee0() {
    u32 cap = m_limit;
    m_size = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_AM_00C9D02C)->Free(m_begin, (cap & 0x3fffffff) * 16);
    }
    m_begin = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008d47f0 ?Free8Ptr_8d47f0@Range3@exe_am@@QAEXXZ size=60
// RELOC: 0x8 DIR32 _g_AM_pAlloc_ccabdc
void Range3::Free8Ptr_8d47f0() {
    u32 cap = m_limit;
    Allocator* alloc = g_AM_pAlloc_ccabdc;
    m_size = 0;
    if (!(cap & 0x80000000)) {
        alloc->Free(m_begin, (cap & 0x3fffffff) * 8);
    }
    m_begin = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008d4830 ?Free8Ptr_8d4830@Range3@exe_am@@QAEXXZ size=60
// RELOC: 0x8 DIR32 _g_AM_pAlloc_ccabdc
void Range3::Free8Ptr_8d4830() {
    u32 cap = m_limit;
    Allocator* alloc = g_AM_pAlloc_ccabdc;
    m_size = 0;
    if (!(cap & 0x80000000)) {
        alloc->Free(m_begin, (cap & 0x3fffffff) * 8);
    }
    m_begin = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008cd0c0 ?Free16Arg_8cd0c0@Range3@exe_am@@QAEXPAUAllocator@2@@Z size=57
void Range3::Free16Arg_8cd0c0(Allocator* alloc) {
    u32 cap = m_limit;
    m_size = 0;
    if (!(cap & 0x80000000)) {
        alloc->Free(m_begin, (cap & 0x3fffffff) * 16);
    }
    m_begin = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008cd100 ?Free16Arg_8cd100@Range3@exe_am@@QAEXPAUAllocator@2@@Z size=57
void Range3::Free16Arg_8cd100(Allocator* alloc) {
    u32 cap = m_limit;
    m_size = 0;
    if (!(cap & 0x80000000)) {
        alloc->Free(m_begin, (cap & 0x3fffffff) * 16);
    }
    m_begin = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008d14c0 ?Free16Arg_8d14c0@Range3@exe_am@@QAEXPAUAllocator@2@@Z size=57
void Range3::Free16Arg_8d14c0(Allocator* alloc) {
    u32 cap = m_limit;
    m_size = 0;
    if (!(cap & 0x80000000)) {
        alloc->Free(m_begin, (cap & 0x3fffffff) * 16);
    }
    m_begin = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008de7a0 ?Free16Arg_8de7a0@Range3@exe_am@@QAEXPAUAllocator@2@@Z size=57
void Range3::Free16Arg_8de7a0(Allocator* alloc) {
    u32 cap = m_limit;
    m_size = 0;
    if (!(cap & 0x80000000)) {
        alloc->Free(m_begin, (cap & 0x3fffffff) * 16);
    }
    m_begin = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008de7e0 ?Free16Arg_8de7e0@Range3@exe_am@@QAEXPAUAllocator@2@@Z size=57
void Range3::Free16Arg_8de7e0(Allocator* alloc) {
    u32 cap = m_limit;
    m_size = 0;
    if (!(cap & 0x80000000)) {
        alloc->Free(m_begin, (cap & 0x3fffffff) * 16);
    }
    m_begin = 0;
    m_limit = 0x80000000;
}

// ---------------------------------------------------------------------------
// Container release with per-element strides other than 4 (and 1-word
// releases). Same {begin,size,limit} triple as Range3; the capacity word's
// high bit marks a non-owned buffer.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x008c5270 ?Free8Arg_8c5270@Range3@exe_am@@QAEXPAUAllocator@2@@Z size=60
void Range3::Free8Arg_8c5270(Allocator* alloc) {
    u32 cap = m_limit;
    m_size = 0;
    if (!(cap & 0x80000000)) {
        alloc->Free(m_begin, (cap & 0x3fffffff) * 8);
    }
    m_begin = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x008c52b0 ?Free32Arg_8c52b0@Range3@exe_am@@QAEXPAUAllocator@2@@Z size=57
void Range3::Free32Arg_8c52b0(Allocator* alloc) {
    u32 cap = m_limit;
    m_size = 0;
    if (!(cap & 0x80000000)) {
        alloc->Free(m_begin, (cap & 0x3fffffff) * 32);
    }
    m_begin = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x8c52f0 ?Free8G2c_8c52f0@Range3@exe_am@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_AM_00C9D02C
// RELOC: 0x2a DIR32 _g_AM_00C9D02C
void Range3::Free8G2c_8c52f0() {
    u32 cap = m_limit;
    m_size = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_AM_00C9D02C)->Free(m_begin, (cap & 0x3fffffff) * 8);
    }
    m_begin = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x8c5330 ?Free32G2c_8c5330@Range3@exe_am@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_AM_00C9D02C
// RELOC: 0x27 DIR32 _g_AM_00C9D02C
void Range3::Free32G2c_8c5330() {
    u32 cap = m_limit;
    m_size = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_AM_00C9D02C)->Free(m_begin, (cap & 0x3fffffff) * 32);
    }
    m_begin = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x8c5370 ?Free8G2c_8c5370@Range3@exe_am@@QAEXXZ size=63
// RELOC: 0x13 DIR32 _g_AM_00C9D02C
// RELOC: 0x2a DIR32 _g_AM_00C9D02C
void Range3::Free8G2c_8c5370() {
    u32 cap = m_limit;
    m_size = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_AM_00C9D02C)->Free(m_begin, (cap & 0x3fffffff) * 8);
    }
    m_begin = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x8c53b0 ?Free32G2c_8c53b0@Range3@exe_am@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_AM_00C9D02C
// RELOC: 0x27 DIR32 _g_AM_00C9D02C
void Range3::Free32G2c_8c53b0() {
    u32 cap = m_limit;
    m_size = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_AM_00C9D02C)->Free(m_begin, (cap & 0x3fffffff) * 32);
    }
    m_begin = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x8c5650 ?Free32Arg_8c5650@Range3@exe_am@@QAEXPAUAllocator@2@@Z size=57
void Range3::Free32Arg_8c5650(Allocator* alloc) {
    u32 cap = m_limit;
    m_size = 0;
    if (!(cap & 0x80000000)) {
        alloc->Free(m_begin, (cap & 0x3fffffff) * 32);
    }
    m_begin = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x8c5690 ?Free32G34_8c5690@Range3@exe_am@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_AM_00C9D034
// RELOC: 0x27 DIR32 _g_AM_00C9D034
void Range3::Free32G34_8c5690() {
    u32 cap = m_limit;
    m_size = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_AM_00C9D034)->Free(m_begin, (cap & 0x3fffffff) * 32);
    }
    m_begin = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x8c56d0 ?Free32G34_8c56d0@Range3@exe_am@@QAEXXZ size=60
// RELOC: 0x13 DIR32 _g_AM_00C9D034
// RELOC: 0x27 DIR32 _g_AM_00C9D034
void Range3::Free32G34_8c56d0() {
    u32 cap = m_limit;
    m_size = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_AM_00C9D034)->Free(m_begin, (cap & 0x3fffffff) * 32);
    }
    m_begin = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x8cd350 ?Free20Arg_8cd350@Range3@exe_am@@QAEXPAUAllocator@2@@Z size=61
void Range3::Free20Arg_8cd350(Allocator* alloc) {
    u32 cap = m_limit;
    m_size = 0;
    if (!(cap & 0x80000000)) {
        alloc->Free(m_begin, (cap & 0x3fffffff) * 20);
    }
    m_begin = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x8cd410 ?Free20G34_8cd410@Range3@exe_am@@QAEXXZ size=64
// RELOC: 0x15 DIR32 _g_AM_00C9D034
// RELOC: 0x2b DIR32 _g_AM_00C9D034
void Range3::Free20G34_8cd410() {
    u32 cap = m_limit;
    m_size = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_AM_00C9D034)->Free(m_begin, (cap & 0x3fffffff) * 20);
    }
    m_begin = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x8cd450 ?Free20G34_8cd450@Range3@exe_am@@QAEXXZ size=64
// RELOC: 0x15 DIR32 _g_AM_00C9D034
// RELOC: 0x2b DIR32 _g_AM_00C9D034
void Range3::Free20G34_8cd450() {
    u32 cap = m_limit;
    m_size = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_AM_00C9D034)->Free(m_begin, (cap & 0x3fffffff) * 20);
    }
    m_begin = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x8cf740 ?Free1G34_8cf740@Range3@exe_am@@QAEXXZ size=57
// RELOC: 0x13 DIR32 _g_AM_00C9D034
// RELOC: 0x24 DIR32 _g_AM_00C9D034
void Range3::Free1G34_8cf740() {
    u32 cap = m_limit;
    m_size = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_AM_00C9D034)->Free(m_begin, cap & 0x3fffffff);
    }
    m_begin = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x8d1590 ?Free12Arg_8d1590@Range3@exe_am@@QAEXPAUAllocator@2@@Z size=61
void Range3::Free12Arg_8d1590(Allocator* alloc) {
    u32 cap = m_limit;
    m_size = 0;
    if (!(cap & 0x80000000)) {
        alloc->Free(m_begin, (cap & 0x3fffffff) * 12);
    }
    m_begin = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x8d1a10 ?Free12G34_8d1a10@Range3@exe_am@@QAEXXZ size=64
// RELOC: 0x15 DIR32 _g_AM_00C9D034
// RELOC: 0x2b DIR32 _g_AM_00C9D034
void Range3::Free12G34_8d1a10() {
    u32 cap = m_limit;
    m_size = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_AM_00C9D034)->Free(m_begin, (cap & 0x3fffffff) * 12);
    }
    m_begin = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x8d1c30 ?Free12G34_8d1c30@Range3@exe_am@@QAEXXZ size=64
// RELOC: 0x15 DIR32 _g_AM_00C9D034
// RELOC: 0x2b DIR32 _g_AM_00C9D034
void Range3::Free12G34_8d1c30() {
    u32 cap = m_limit;
    m_size = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_AM_00C9D034)->Free(m_begin, (cap & 0x3fffffff) * 12);
    }
    m_begin = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x8d47b0 ?Free8Arg_8d47b0@Range3@exe_am@@QAEXPAUAllocator@2@@Z size=60
void Range3::Free8Arg_8d47b0(Allocator* alloc) {
    u32 cap = m_limit;
    m_size = 0;
    if (!(cap & 0x80000000)) {
        alloc->Free(m_begin, (cap & 0x3fffffff) * 8);
    }
    m_begin = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x8de260 ?Free12Arg_8de260@Range3@exe_am@@QAEXPAUAllocator@2@@Z size=61
void Range3::Free12Arg_8de260(Allocator* alloc) {
    u32 cap = m_limit;
    m_size = 0;
    if (!(cap & 0x80000000)) {
        alloc->Free(m_begin, (cap & 0x3fffffff) * 12);
    }
    m_begin = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x8de720 ?Free12G2c_8de720@Range3@exe_am@@QAEXXZ size=64
// RELOC: 0x15 DIR32 _g_AM_00C9D02C
// RELOC: 0x2b DIR32 _g_AM_00C9D02C
void Range3::Free12G2c_8de720() {
    u32 cap = m_limit;
    m_size = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_AM_00C9D02C)->Free(m_begin, (cap & 0x3fffffff) * 12);
    }
    m_begin = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x8dec60 ?Free12G2c_8dec60@Range3@exe_am@@QAEXXZ size=64
// RELOC: 0x15 DIR32 _g_AM_00C9D02C
// RELOC: 0x2b DIR32 _g_AM_00C9D02C
void Range3::Free12G2c_8dec60() {
    u32 cap = m_limit;
    m_size = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_AM_00C9D02C)->Free(m_begin, (cap & 0x3fffffff) * 12);
    }
    m_begin = 0;
    m_limit = 0x80000000;
}

// FUNCTION: SpinTires.exe 0x8dedf0 ?Free1G2c_8dedf0@Range3@exe_am@@QAEXXZ size=57
// RELOC: 0x13 DIR32 _g_AM_00C9D02C
// RELOC: 0x24 DIR32 _g_AM_00C9D02C
void Range3::Free1G2c_8dedf0() {
    u32 cap = m_limit;
    m_size = 0;
    if (!(cap & 0x80000000)) {
        ((Allocator*)&g_AM_00C9D02C)->Free(m_begin, cap & 0x3fffffff);
    }
    m_begin = 0;
    m_limit = 0x80000000;
}

// ---------------------------------------------------------------------------
// Vector push helpers: grow when size reaches the masked capacity, then
// store the new element. The grow helper is shared by the whole executable.
// ---------------------------------------------------------------------------

extern "C" void __cdecl GrowVector(Allocator* alloc, void* vec, int elemSize);

// FUNCTION: SpinTires.exe 0x008c01f0 ?Push4Arg_8c01f0@Range3@exe_am@@QAEXPAUAllocator@2@PAH@Z size=55
// RELOC: 0x19 REL32 _GrowVector
void Range3::Push4Arg_8c01f0(Allocator* alloc, s32* value) {
    if (m_size == (s32)(m_limit & 0x3fffffff)) {
        GrowVector(alloc, this, 4);
    }
    s32* slot = m_begin + m_size;
    s32* const* slotView = &slot;
    **slotView = *value;
    ++m_size;
}

// FUNCTION: SpinTires.exe 0x8ccfe0 ?Push4Arg_8ccfe0@Range3@exe_am@@QAEXPAUAllocator@2@PAH@Z size=55
// RELOC: 0x19 REL32 _GrowVector
void Range3::Push4Arg_8ccfe0(Allocator* alloc, s32* value) {
    if (m_size == (s32)(m_limit & 0x3fffffff)) {
        GrowVector(alloc, this, 4);
    }
    s32* slot = m_begin + m_size;
    s32* const* slotView = &slot;
    **slotView = *value;
    ++m_size;
}

// FUNCTION: SpinTires.exe 0x8d7ef0 ?Push4Arg_8d7ef0@Range3@exe_am@@QAEXPAUAllocator@2@PAH@Z size=55
// RELOC: 0x19 REL32 _GrowVector
void Range3::Push4Arg_8d7ef0(Allocator* alloc, s32* value) {
    if (m_size == (s32)(m_limit & 0x3fffffff)) {
        GrowVector(alloc, this, 4);
    }
    s32* slot = m_begin + m_size;
    s32* const* slotView = &slot;
    **slotView = *value;
    ++m_size;
}

// FUNCTION: SpinTires.exe 0x8d7f50 ?Push4Arg_8d7f50@Range3@exe_am@@QAEXPAUAllocator@2@PAH@Z size=55
// RELOC: 0x19 REL32 _GrowVector
void Range3::Push4Arg_8d7f50(Allocator* alloc, s32* value) {
    if (m_size == (s32)(m_limit & 0x3fffffff)) {
        GrowVector(alloc, this, 4);
    }
    s32* slot = m_begin + m_size;
    s32* const* slotView = &slot;
    **slotView = *value;
    ++m_size;
}

// FUNCTION: SpinTires.exe 0x8d7f90 ?Push4Arg_8d7f90@Range3@exe_am@@QAEXPAUAllocator@2@PAH@Z size=55
// RELOC: 0x19 REL32 _GrowVector
void Range3::Push4Arg_8d7f90(Allocator* alloc, s32* value) {
    if (m_size == (s32)(m_limit & 0x3fffffff)) {
        GrowVector(alloc, this, 4);
    }
    s32* slot = m_begin + m_size;
    s32* const* slotView = &slot;
    **slotView = *value;
    ++m_size;
}

// FUNCTION: SpinTires.exe 0x8c0290 ?Push4G34_8c0290@Range3@exe_am@@QAEXPAH@Z size=55
// RELOC: 0x14 DIR32 _g_AM_00C9D034
// RELOC: 0x19 REL32 _GrowVector
void Range3::Push4G34_8c0290(s32* value) {
    if (m_size == (s32)(m_limit & 0x3fffffff)) {
        GrowVector((Allocator*)&g_AM_00C9D034, this, 4);
    }
    s32* slot = m_begin + m_size;
    s32* const* slotView = &slot;
    **slotView = *value;
    ++m_size;
}

// FUNCTION: SpinTires.exe 0x8cd1a0 ?Push4G34_8cd1a0@Range3@exe_am@@QAEXPAH@Z size=55
// RELOC: 0x14 DIR32 _g_AM_00C9D034
// RELOC: 0x19 REL32 _GrowVector
void Range3::Push4G34_8cd1a0(s32* value) {
    if (m_size == (s32)(m_limit & 0x3fffffff)) {
        GrowVector((Allocator*)&g_AM_00C9D034, this, 4);
    }
    s32* slot = m_begin + m_size;
    s32* const* slotView = &slot;
    **slotView = *value;
    ++m_size;
}

// FUNCTION: SpinTires.exe 0x8d8200 ?Push4G34_8d8200@Range3@exe_am@@QAEXPAH@Z size=55
// RELOC: 0x14 DIR32 _g_AM_00C9D034
// RELOC: 0x19 REL32 _GrowVector
void Range3::Push4G34_8d8200(s32* value) {
    if (m_size == (s32)(m_limit & 0x3fffffff)) {
        GrowVector((Allocator*)&g_AM_00C9D034, this, 4);
    }
    s32* slot = m_begin + m_size;
    s32* const* slotView = &slot;
    **slotView = *value;
    ++m_size;
}

// FUNCTION: SpinTires.exe 0x8d8270 ?Push4G34_8d8270@Range3@exe_am@@QAEXPAH@Z size=55
// RELOC: 0x14 DIR32 _g_AM_00C9D034
// RELOC: 0x19 REL32 _GrowVector
void Range3::Push4G34_8d8270(s32* value) {
    if (m_size == (s32)(m_limit & 0x3fffffff)) {
        GrowVector((Allocator*)&g_AM_00C9D034, this, 4);
    }
    s32* slot = m_begin + m_size;
    s32* const* slotView = &slot;
    **slotView = *value;
    ++m_size;
}

// FUNCTION: SpinTires.exe 0x8d82f0 ?Push4G34_8d82f0@Range3@exe_am@@QAEXPAH@Z size=55
// RELOC: 0x14 DIR32 _g_AM_00C9D034
// RELOC: 0x19 REL32 _GrowVector
void Range3::Push4G34_8d82f0(s32* value) {
    if (m_size == (s32)(m_limit & 0x3fffffff)) {
        GrowVector((Allocator*)&g_AM_00C9D034, this, 4);
    }
    s32* slot = m_begin + m_size;
    s32* const* slotView = &slot;
    **slotView = *value;
    ++m_size;
}

// FUNCTION: SpinTires.exe 0x8ccf90 ?PushRet16Arg_8ccf90@Range3@exe_am@@QAEPAHPAUAllocator@2@@Z size=50
// RELOC: 0x19 REL32 _GrowVector
s32* Range3::PushRet16Arg_8ccf90(Allocator* alloc) {
    if (m_size == (s32)(m_limit & 0x3fffffff)) {
        GrowVector(alloc, this, 0x10);
    }
    s32* p = (s32*)((char*)m_begin + m_size * 0x10);
    ++m_size;
    return p;
}

// FUNCTION: SpinTires.exe 0x8d1540 ?PushRet16Arg_8d1540@Range3@exe_am@@QAEPAHPAUAllocator@2@@Z size=50
// RELOC: 0x19 REL32 _GrowVector
s32* Range3::PushRet16Arg_8d1540(Allocator* alloc) {
    if (m_size == (s32)(m_limit & 0x3fffffff)) {
        GrowVector(alloc, this, 0x10);
    }
    s32* p = (s32*)((char*)m_begin + m_size * 0x10);
    ++m_size;
    return p;
}

// FUNCTION: SpinTires.exe 0x8d4b00 ?PushRet16Arg_8d4b00@Range3@exe_am@@QAEPAHPAUAllocator@2@@Z size=50
// RELOC: 0x19 REL32 _GrowVector
s32* Range3::PushRet16Arg_8d4b00(Allocator* alloc) {
    if (m_size == (s32)(m_limit & 0x3fffffff)) {
        GrowVector(alloc, this, 0x10);
    }
    s32* p = (s32*)((char*)m_begin + m_size * 0x10);
    ++m_size;
    return p;
}

// FUNCTION: SpinTires.exe 0x8de060 ?PushRet16Arg_8de060@Range3@exe_am@@QAEPAHPAUAllocator@2@@Z size=50
// RELOC: 0x19 REL32 _GrowVector
s32* Range3::PushRet16Arg_8de060(Allocator* alloc) {
    if (m_size == (s32)(m_limit & 0x3fffffff)) {
        GrowVector(alloc, this, 0x10);
    }
    s32* p = (s32*)((char*)m_begin + m_size * 0x10);
    ++m_size;
    return p;
}

// FUNCTION: SpinTires.exe 0x8cd170 ?PushRet16G34_8cd170@Range3@exe_am@@QAEPAHXZ size=48
// RELOC: 0x14 DIR32 _g_AM_00C9D034
// RELOC: 0x19 REL32 _GrowVector
s32* Range3::PushRet16G34_8cd170() {
    if (m_size == (s32)(m_limit & 0x3fffffff)) {
        GrowVector((Allocator*)&g_AM_00C9D034, this, 0x10);
    }
    s32* p = (s32*)((char*)m_begin + m_size * 0x10);
    ++m_size;
    return p;
}

// FUNCTION: SpinTires.exe 0x8d19e0 ?PushRet16G34_8d19e0@Range3@exe_am@@QAEPAHXZ size=48
// RELOC: 0x14 DIR32 _g_AM_00C9D034
// RELOC: 0x19 REL32 _GrowVector
s32* Range3::PushRet16G34_8d19e0() {
    if (m_size == (s32)(m_limit & 0x3fffffff)) {
        GrowVector((Allocator*)&g_AM_00C9D034, this, 0x10);
    }
    s32* p = (s32*)((char*)m_begin + m_size * 0x10);
    ++m_size;
    return p;
}

// FUNCTION: SpinTires.exe 0x8d4b40 ?PushRet16G34_8d4b40@Range3@exe_am@@QAEPAHXZ size=48
// RELOC: 0x14 DIR32 _g_AM_00C9D034
// RELOC: 0x19 REL32 _GrowVector
s32* Range3::PushRet16G34_8d4b40() {
    if (m_size == (s32)(m_limit & 0x3fffffff)) {
        GrowVector((Allocator*)&g_AM_00C9D034, this, 0x10);
    }
    s32* p = (s32*)((char*)m_begin + m_size * 0x10);
    ++m_size;
    return p;
}

// FUNCTION: SpinTires.exe 0x8de560 ?PushRet16G2c_8de560@Range3@exe_am@@QAEPAHXZ size=48
// RELOC: 0x14 DIR32 _g_AM_00C9D02C
// RELOC: 0x19 REL32 _GrowVector
s32* Range3::PushRet16G2c_8de560() {
    if (m_size == (s32)(m_limit & 0x3fffffff)) {
        GrowVector((Allocator*)&g_AM_00C9D02C, this, 0x10);
    }
    s32* p = (s32*)((char*)m_begin + m_size * 0x10);
    ++m_size;
    return p;
}




// ---------------------------------------------------------------------------
// Pointer-offset accessors and one-word global getters.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x8cbc00 @ptr20_8cbc00@4 size=4
extern "C" u8* __fastcall ptr20_8cbc00(void* self) {
    return (u8*)self + 0x20;
}

// FUNCTION: SpinTires.exe 0x8cbc10 @ptr2c_8cbc10@4 size=4
extern "C" u8* __fastcall ptr2c_8cbc10(void* self) {
    return (u8*)self + 0x2c;
}

// FUNCTION: SpinTires.exe 0x8cfed0 @ptr58_8cfed0@4 size=4
extern "C" u8* __fastcall ptr58_8cfed0(void* self) {
    return (u8*)self + 0x58;
}

// FUNCTION: SpinTires.exe 0x8d1fe0 @ptr18_8d1fe0@4 size=4
extern "C" u8* __fastcall ptr18_8d1fe0(void* self) {
    return (u8*)self + 0x18;
}

// FUNCTION: SpinTires.exe 0x8d6230 @ptr38_8d6230@4 size=4
extern "C" u8* __fastcall ptr38_8d6230(void* self) {
    return (u8*)self + 0x38;
}

// FUNCTION: SpinTires.exe 0x8cd150 @get20_8cd150@4 size=4
extern "C" u32 __fastcall get20_8cd150(const void* self) {
    return *(const u32*)((const char*)self + 0x20);
}

// FUNCTION: SpinTires.exe 0x8cd160 @get88_8cd160@4 size=7
extern "C" u32 __fastcall get88_8cd160(const void* self) {
    return *(const u32*)((const char*)self + 0x88);
}

// FUNCTION: SpinTires.exe 0x8d9680 @get18_8d9680@4 size=4
extern "C" u32 __fastcall get18_8d9680(const void* self) {
    return *(const u32*)((const char*)self + 0x18);
}

// FUNCTION: SpinTires.exe 0x8cfea0 _GlobalValue_8cfea0 size=6
// RELOC: 0x1 DIR32 _g_AM_Data_ccabd0
extern "C" u32 __cdecl GlobalValue_8cfea0() {
    return g_AM_Data_ccabd0;
}

// FUNCTION: SpinTires.exe 0x8d8d20 _GlobalValue_8d8d20 size=6
// RELOC: 0x1 DIR32 _g_AM_Data_ccabbc
extern "C" u32 __cdecl GlobalValue_8d8d20() {
    return g_AM_Data_ccabbc;
}

// FUNCTION: SpinTires.exe 0x8db080 _GlobalValue_8db080 size=6
// RELOC: 0x1 DIR32 _g_AM_Data_ccac2c
extern "C" u32 __cdecl GlobalValue_8db080() {
    return g_AM_Data_ccac2c;
}

// FUNCTION: SpinTires.exe 0x8db090 _GlobalValue_8db090 size=6
// RELOC: 0x1 DIR32 _g_AM_Data_ccac3c
extern "C" u32 __cdecl GlobalValue_8db090() {
    return g_AM_Data_ccac3c;
}


// ---------------------------------------------------------------------------
// Virtual-slot forwarders.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x8cce50 @Call4_8cce50@4 size=22
extern "C" void __fastcall Call4_8cce50(VObject* self) {
    self->Slot4();
}

// FUNCTION: SpinTires.exe 0x8dc9b0 @Call3_8dc9b0@4 size=9
extern "C" void __fastcall Call3_8dc9b0(VHolder* self) {
    self->m_obj->Slot3();
}

// FUNCTION: SpinTires.exe 0x8dc9f0 @Call6_8dc9f0@4 size=9
extern "C" void __fastcall Call6_8dc9f0(VHolder* self) {
    self->m_obj->Slot6();
}

// FUNCTION: SpinTires.exe 0x8dcac0 @Call12Arg_8dcac0@4 size=16
extern "C" void __fastcall Call12Arg_8dcac0(VHolderA* self) {
    self->m_obj->A12(self->m_extra);
}

// FUNCTION: SpinTires.exe 0x8d5c60 @Call1_8d5c60@4 size=9
extern "C" void __fastcall Call1_8d5c60(VObject* self) {
    self->Slot1();
}

// FUNCTION: SpinTires.exe 0x8d5c80 @Call2_8d5c80@4 size=9
extern "C" void __fastcall Call2_8d5c80(VObject* self) {
    self->Slot2();
}

// FUNCTION: SpinTires.exe 0x8dca00 @Call10_8dca00@4 size=9
extern "C" int __fastcall Call10_8dca00(VHolderR* self) {
    typedef int (__thiscall *Fn)(VObjectR*);
    void** const vt = *reinterpret_cast<void***>(self->m_obj);
    Fn fn = (Fn)vt[10];
    return fn(self->m_obj);
}

// FUNCTION: SpinTires.exe 0x8dca20 @Call11_8dca20@4 size=9
extern "C" int __fastcall Call11_8dca20(VHolder* self) {
    typedef int (__thiscall *Fn)(VObject*);
    void** const vt = *reinterpret_cast<void***>(self->m_obj);
    Fn fn = (Fn)vt[11];
    return fn(self->m_obj);
}

// FUNCTION: SpinTires.exe 0x8dca30 @Call12_8dca30@4 size=9
extern "C" int __fastcall Call12_8dca30(VHolder* self) {
    typedef int (__thiscall *Fn)(VObject*);
    void** const vt = *reinterpret_cast<void***>(self->m_obj);
    Fn fn = (Fn)vt[12];
    return fn(self->m_obj);
}

// FUNCTION: SpinTires.exe 0x8dca70 @Call6_8dca70@4 size=9
extern "C" int __fastcall Call6_8dca70(VHolder* self) {
    typedef int (__thiscall *Fn)(VObject*);
    void** const vt = *reinterpret_cast<void***>(self->m_obj);
    Fn fn = (Fn)vt[6];
    return fn(self->m_obj);
}

// FUNCTION: SpinTires.exe 0x8dca80 @Call7_8dca80@4 size=9
extern "C" int __fastcall Call7_8dca80(VHolder* self) {
    typedef int (__thiscall *Fn)(VObject*);
    void** const vt = *reinterpret_cast<void***>(self->m_obj);
    Fn fn = (Fn)vt[7];
    return fn(self->m_obj);
}

// FUNCTION: SpinTires.exe 0x8dca90 @Call8_8dca90@4 size=9
extern "C" int __fastcall Call8_8dca90(VHolder* self) {
    typedef int (__thiscall *Fn)(VObject*);
    void** const vt = *reinterpret_cast<void***>(self->m_obj);
    Fn fn = (Fn)vt[8];
    return fn(self->m_obj);
}

// FUNCTION: SpinTires.exe 0x8dcbd0 @Call1_8dcbd0@4 size=9
extern "C" void __fastcall Call1_8dcbd0(VHolder* self) {
    self->m_obj->Slot1();
}

// FUNCTION: SpinTires.exe 0x8dcbe0 @Call1_8dcbe0@4 size=9
extern "C" void __fastcall Call1_8dcbe0(VHolder* self) {
    self->m_obj->Slot1();
}

// FUNCTION: SpinTires.exe 0x8db400 @Call2_8db400@4 size=9
extern "C" void __fastcall Call2_8db400(VHolder* self) {
    self->m_obj->Slot2();
}

// FUNCTION: SpinTires.exe 0x8dcaf0 @Call11Arg_8dcaf0@4 size=16
extern "C" void __fastcall Call11Arg_8dcaf0(VHolderA* self) {
    self->m_obj->A11(self->m_extra);
}

// FUNCTION: SpinTires.exe 0x8dcb30 @Call15Arg_8dcb30@4 size=16
extern "C" void __fastcall Call15Arg_8dcb30(VHolderA* self) {
    self->m_obj->A15(self->m_extra);
}

// FUNCTION: SpinTires.exe 0x8dcc30 @Call13Arg_8dcc30@4 size=16
extern "C" void __fastcall Call13Arg_8dcc30(VHolderA* self) {
    self->m_obj->A13(self->m_extra);
}

// FUNCTION: SpinTires.exe 0x8dcc40 @Call15Arg_8dcc40@4 size=16
extern "C" void __fastcall Call15Arg_8dcc40(VHolderA* self) {
    self->m_obj->A15(self->m_extra);
}


// ---------------------------------------------------------------------------
// Owned-pointer resets.
// ---------------------------------------------------------------------------

extern "C" void __fastcall DestroyObject(void* p);

// FUNCTION: SpinTires.exe 0x8ced50 ?Reset_8ced50@PtrObj@exe_am@@QAEXXZ size=22
// RELOC: 0xa REL32 _DestroyObject
void PtrObj::Reset_8ced50() {
    if (m_ptr) {
        DestroyObject(m_ptr);
    }
    m_ptr = 0;
}

// FUNCTION: SpinTires.exe 0x8d2bb0 ?Reset_8d2bb0@PtrObj@exe_am@@QAEXXZ size=22
// RELOC: 0xa REL32 _DestroyObject
void PtrObj::Reset_8d2bb0() {
    if (m_ptr) {
        DestroyObject(m_ptr);
    }
    m_ptr = 0;
}

// FUNCTION: SpinTires.exe 0x8db0d0 ?Reset_8db0d0@PtrObj@exe_am@@QAEXXZ size=22
// RELOC: 0xa REL32 _DestroyObject
void PtrObj::Reset_8db0d0() {
    if (m_ptr) {
        DestroyObject(m_ptr);
    }
    m_ptr = 0;
}

// FUNCTION: SpinTires.exe 0x8db150 ?Reset_8db150@PtrObj@exe_am@@QAEXXZ size=22
// RELOC: 0xa REL32 _DestroyObject
void PtrObj::Reset_8db150() {
    if (m_ptr) {
        DestroyObject(m_ptr);
    }
    m_ptr = 0;
}


// ---------------------------------------------------------------------------
// Call-and-return-first-argument helpers.
// ---------------------------------------------------------------------------

extern "C" void __stdcall SetPair(u32 a, u32 b);

// FUNCTION: SpinTires.exe 0x8cecc0 _Fwd_8cecc0@8 size=22
// RELOC: 0xc REL32 _SetPair
extern "C" u32 __stdcall Fwd_8cecc0(u32 a, u32 b) {
    SetPair(a, b);
    return a;
}

extern "C" void __stdcall SetPairAlt(u32 a, u32 b);

// FUNCTION: SpinTires.exe 0x8cfbf0 _Fwd_8cfbf0@8 size=22
// RELOC: 0xc REL32 _SetPair
extern "C" u32 __stdcall Fwd_8cfbf0(u32 a, u32 b) {
    SetPair(a, b);
    return a;
}

// FUNCTION: SpinTires.exe 0x8cfc30 _Fwd_8cfc30@8 size=22
// RELOC: 0xc REL32 _SetPair
extern "C" u32 __stdcall Fwd_8cfc30(u32 a, u32 b) {
    SetPair(a, b);
    return a;
}

// FUNCTION: SpinTires.exe 0x8d52a0 _Fwd_8d52a0@8 size=22
// RELOC: 0xc REL32 _SetPair
extern "C" u32 __stdcall Fwd_8d52a0(u32 a, u32 b) {
    SetPair(a, b);
    return a;
}

// FUNCTION: SpinTires.exe 0x8d5d70 _Fwd_8d5d70@8 size=22
// RELOC: 0xc REL32 _SetPairAlt
extern "C" u32 __stdcall Fwd_8d5d70(u32 a, u32 b) {
    SetPairAlt(a, b);
    return a;
}

// FUNCTION: SpinTires.exe 0x8d8bc0 _Fwd_8d8bc0@8 size=22
// RELOC: 0xc REL32 _SetPair
extern "C" u32 __stdcall Fwd_8d8bc0(u32 a, u32 b) {
    SetPair(a, b);
    return a;
}

// FUNCTION: SpinTires.exe 0x8d8e40 _Fwd_8d8e40@8 size=22
// RELOC: 0xc REL32 _SetPair
extern "C" u32 __stdcall Fwd_8d8e40(u32 a, u32 b) {
    SetPair(a, b);
    return a;
}


// ---------------------------------------------------------------------------
// Small raw-layout accessors.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x8cbbf0 @diff_8cbbf0@4 size=6
extern "C" int __fastcall diff_8cbbf0(int* p) {
    return p[1] - *p;
}

// FUNCTION: SpinTires.exe 0x8cb600 _set1_8cb600@4 size=10
extern "C" void __stdcall set1_8cb600(u8* p) {
    *p = 1;
}

// FUNCTION: SpinTires.exe 0x8d9640 @inc8_8d9640@4 size=4
extern "C" void __fastcall inc8_8d9640(void* self) {
    ++*(int*)((char*)self + 8);
}

// FUNCTION: SpinTires.exe 0x8dc2f0 @ptr8plusc_8dc2f0@4 size=7
extern "C" u8* __fastcall ptr8plusc_8dc2f0(void* self) {
    return (u8*)(*(int*)((char*)self + 8) + 0xc);
}

// FUNCTION: SpinTires.exe 0x8d61a0 _addr_8d61a0 size=6
// RELOC: 0x1 DIR32 _g_AM_Data_ccabe0
extern "C" u32* __cdecl addr_8d61a0() {
    return &g_AM_Data_ccabe0;
}


// ---------------------------------------------------------------------------
// x87 square-root wrappers and descriptor initialisers.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x8c5850 _sqrtf_8c5850 size=18
extern "C" float __cdecl sqrtf_8c5850(float x) {
    return sqrtf(x);
}

// FUNCTION: SpinTires.exe 0x8c5870 _invsqrtf_8c5870 size=30
extern "C" float __cdecl invsqrtf_8c5870(float x) {
    return 1.0f / sqrtf(x);
}

// FUNCTION: SpinTires.exe 0x8d4870 _descA_8d4870@12 size=30
extern "C" int __stdcall descA_8d4870(int a, int b, Desc* out) {
    out->m_0 = 0xc;
    out->m_4 = 4;
    out->m_8 = 1;
    out->m_9 = 1;
    return 0;
}

// FUNCTION: SpinTires.exe 0x8d4b80 _descB_8d4b80@12 size=30
extern "C" int __stdcall descB_8d4b80(int a, int b, Desc* out) {
    out->m_0 = 4;
    out->m_4 = 4;
    out->m_8 = 1;
    out->m_9 = 0;
    return 0;
}


// FUNCTION: SpinTires.exe 0x8c8170 _sqrtf_8c8170 size=18
extern "C" float __cdecl sqrtf_8c8170(float x) {
    return sqrtf(x);
}

// FUNCTION: SpinTires.exe 0x8c8c10 _sqrtf_8c8c10 size=18
extern "C" float __cdecl sqrtf_8c8c10(float x) {
    return sqrtf(x);
}

// FUNCTION: SpinTires.exe 0x8c8190 _invsqrtf_8c8190 size=30
extern "C" float __cdecl invsqrtf_8c8190(float x) {
    return 1.0f / sqrtf(x);
}

// FUNCTION: SpinTires.exe 0x8c8c30 _invsqrtf_8c8c30 size=30
extern "C" float __cdecl invsqrtf_8c8c30(float x) {
    return 1.0f / sqrtf(x);
}


// ---------------------------------------------------------------------------
// Byte-tagged word dispatch: the low byte of the word is cleared before the
// value is handed to the shared handler, and the original word is returned.
// ---------------------------------------------------------------------------

extern "C" void __stdcall HandleTagged(u32 v);

// FUNCTION: SpinTires.exe 0x8cca00 @tagword_8cca00@4 size=24
// RELOC: 0xf REL32 _HandleTagged
extern "C" u32 __fastcall tagword_8cca00(u32 x) {
    union {
        u32 v;
        u8 b;
    } u;
    u.b = 0;
    HandleTagged(u.v);
    return x;
}

extern "C" void __stdcall HandleTagged2(u32 v);

// FUNCTION: SpinTires.exe 0x8cec50 @tagword_8cec50@4 size=24
// RELOC: 0xf REL32 _HandleTagged
extern "C" u32 __fastcall tagword_8cec50(u32 x) {
    union {
        u32 v;
        u8 b;
    } u;
    u.b = 0;
    HandleTagged(u.v);
    return x;
}

// FUNCTION: SpinTires.exe 0x8cef90 @tagword_8cef90@4 size=24
// RELOC: 0xf REL32 _HandleTagged
extern "C" u32 __fastcall tagword_8cef90(u32 x) {
    union {
        u32 v;
        u8 b;
    } u;
    u.b = 0;
    HandleTagged(u.v);
    return x;
}

// FUNCTION: SpinTires.exe 0x8cfbb0 @tagword_8cfbb0@4 size=24
// RELOC: 0xf REL32 _HandleTagged
extern "C" u32 __fastcall tagword_8cfbb0(u32 x) {
    union {
        u32 v;
        u8 b;
    } u;
    u.b = 0;
    HandleTagged(u.v);
    return x;
}

// FUNCTION: SpinTires.exe 0x8cfcb0 @tagword_8cfcb0@4 size=24
// RELOC: 0xf REL32 _HandleTagged
extern "C" u32 __fastcall tagword_8cfcb0(u32 x) {
    union {
        u32 v;
        u8 b;
    } u;
    u.b = 0;
    HandleTagged(u.v);
    return x;
}

// FUNCTION: SpinTires.exe 0x8d6080 @tagword_8d6080@4 size=24
// RELOC: 0xf REL32 _HandleTagged2
extern "C" u32 __fastcall tagword_8d6080(u32 x) {
    union {
        u32 v;
        u8 b;
    } u;
    u.b = 0;
    HandleTagged2(u.v);
    return x;
}

// FUNCTION: SpinTires.exe 0x8d89c0 @tagword_8d89c0@4 size=24
// RELOC: 0xf REL32 _HandleTagged
extern "C" u32 __fastcall tagword_8d89c0(u32 x) {
    union {
        u32 v;
        u8 b;
    } u;
    u.b = 0;
    HandleTagged(u.v);
    return x;
}

// FUNCTION: SpinTires.exe 0x8d8a60 @tagword_8d8a60@4 size=24
// RELOC: 0xf REL32 _HandleTagged
extern "C" u32 __fastcall tagword_8d8a60(u32 x) {
    union {
        u32 v;
        u8 b;
    } u;
    u.b = 0;
    HandleTagged(u.v);
    return x;
}


// FUNCTION: SpinTires.exe 0x8c02d0 ?Fwd_8c02d0@Obj8@exe_am@@QAEXHH@Z size=26
// RELOC: 0xb DIR32 _g_AM_00C9D034
// RELOC: 0x13 REL32 ?Method@Sub8@exe_am@@QAEXPAUAllocator@2@HH@Z
void Obj8::Fwd_8c02d0(s32 x, s32 y) {
    m_sub.Method((Allocator*)&g_AM_00C9D034, x, y);
}

// FUNCTION: SpinTires.exe 0x8cf330 ?Fwd_8cf330@Obj0@exe_am@@QAEXHH@Z size=23
// RELOC: 0xb DIR32 _g_AM_00C9D034
// RELOC: 0x10 REL32 ?Method@Sub8@exe_am@@QAEXPAUAllocator@2@HH@Z
void Obj0::Fwd_8cf330(s32 x, s32 y) {
    m_sub.Method((Allocator*)&g_AM_00C9D034, x, y);
}

// FUNCTION: SpinTires.exe 0x8d2eb0 ?Fwd_8d2eb0@Obj0@exe_am@@QAEXHH@Z size=23
// RELOC: 0xb DIR32 _g_AM_00C9D034
// RELOC: 0x10 REL32 ?Method@Sub8@exe_am@@QAEXPAUAllocator@2@HH@Z
void Obj0::Fwd_8d2eb0(s32 x, s32 y) {
    m_sub.Method((Allocator*)&g_AM_00C9D034, x, y);
}

// FUNCTION: SpinTires.exe 0x8d7e10 ?Fwd_8d7e10@Obj0@exe_am@@QAEXHH@Z size=23
// RELOC: 0xb DIR32 _g_AM_00C9D034
// RELOC: 0x10 REL32 ?Method@Sub8@exe_am@@QAEXPAUAllocator@2@HH@Z
void Obj0::Fwd_8d7e10(s32 x, s32 y) {
    m_sub.Method((Allocator*)&g_AM_00C9D034, x, y);
}

// FUNCTION: SpinTires.exe 0x8d7ec0 ?Fwd_8d7ec0@Obj0@exe_am@@QAEXHH@Z size=23
// RELOC: 0xb DIR32 _g_AM_00C9D034
// RELOC: 0x10 REL32 ?Method@Sub8@exe_am@@QAEXPAUAllocator@2@HH@Z
void Obj0::Fwd_8d7ec0(s32 x, s32 y) {
    m_sub.Method((Allocator*)&g_AM_00C9D034, x, y);
}

// FUNCTION: SpinTires.exe 0x8dc0b0 ?Fwd_8dc0b0@Obj0@exe_am@@QAEXHH@Z size=23
// RELOC: 0xb DIR32 _g_AM_00C9D034
// RELOC: 0x10 REL32 ?Method@Sub8@exe_am@@QAEXPAUAllocator@2@HH@Z
void Obj0::Fwd_8dc0b0(s32 x, s32 y) {
    m_sub.Method((Allocator*)&g_AM_00C9D034, x, y);
}

// FUNCTION: SpinTires.exe 0x8dc1f0 ?Fwd_8dc1f0@Obj0@exe_am@@QAEXHH@Z size=23
// RELOC: 0xb DIR32 _g_AM_00C9D02C
// RELOC: 0x10 REL32 ?Method2@Sub8@exe_am@@QAEXPAUAllocator@2@HH@Z
void Obj0::Fwd_8dc1f0(s32 x, s32 y) {
    m_sub.Method2((Allocator*)&g_AM_00C9D02C, x, y);
}

// FUNCTION: SpinTires.exe 0x8cd8b0 ?Fwd_8cd8b0@Obj34@exe_am@@QAEXHH@Z size=26
// RELOC: 0xb DIR32 _g_AM_00C9D034
// RELOC: 0x13 REL32 ?Method@Sub8@exe_am@@QAEXPAUAllocator@2@HH@Z
void Obj34::Fwd_8cd8b0(s32 x, s32 y) {
    m_sub.Method((Allocator*)&g_AM_00C9D034, x, y);
}

// FUNCTION: SpinTires.exe 0x8db470 ?GetN_8db470@VHolderR@exe_am@@QAEPAHPAH@Z size=20
int* VHolderR::GetN_8db470(int* out) {
    *out = m_obj->R2();
    return out;
}

// FUNCTION: SpinTires.exe 0x8dc9c0 ?GetN_8dc9c0@VHolderR@exe_am@@QAEPAHPAH@Z size=20
int* VHolderR::GetN_8dc9c0(int* out) {
    *out = m_obj->R4();
    return out;
}

// FUNCTION: SpinTires.exe 0x8dcbf0 ?GetN_8dcbf0@VHolderR@exe_am@@QAEPAHPAH@Z size=20
int* VHolderR::GetN_8dcbf0(int* out) {
    *out = m_obj->R6();
    return out;
}

// ---------------------------------------------------------------------------
// Five-byte tail-jump thunks (incremental-link stubs): the body forwards to
// the shared implementation without touching arguments or the stack.
// ---------------------------------------------------------------------------
extern "C" void Target_005b7ca0();
extern "C" void Target_005b7cc0();
extern "C" void Target_005b7cd0();
extern "C" void Target_005b7ce0();
extern "C" void Target_005b7d00();
extern "C" void Target_005b7d30();
extern "C" void Target_005b7df0();
extern "C" void Target_005b7fc0();
extern "C" void Target_005b8100();
extern "C" void Target_005b8460();
extern "C" void Target_005bf0f0();
extern "C" void Target_005bf130();
extern "C" void Target_005bf1b0();
extern "C" void Target_005bf2b0();
extern "C" void Target_0064dc40();
extern "C" void Target_008bde00();
extern "C" void Target_008bde60();
extern "C" void Target_008be060();
extern "C" void Target_008d4060();
extern "C" void Target_008d5450();
extern "C" void Target_008d57c0();
extern "C" void Target_008d57f0();
extern "C" void Target_008d5820();
extern "C" void Target_008d5870();
extern "C" void Target_008d5e90();
extern "C" void Target_008d5ec0();

// FUNCTION: SpinTires.exe 0x008c0180 _Thunk_008c0180 size=5
// RELOC: 0x1 REL32 _Target_005bf130
extern "C" void __cdecl Thunk_008c0180() {
    Target_005bf130();
}

// FUNCTION: SpinTires.exe 0x008cc9f0 _Thunk_008cc9f0 size=5
// RELOC: 0x1 REL32 _Target_005b8100
extern "C" void __cdecl Thunk_008cc9f0() {
    Target_005b8100();
}

// FUNCTION: SpinTires.exe 0x008cca20 _Thunk_008cca20 size=5
// RELOC: 0x1 REL32 _Target_005b7d30
extern "C" void __cdecl Thunk_008cca20() {
    Target_005b7d30();
}

// FUNCTION: SpinTires.exe 0x008cca30 _Thunk_008cca30 size=5
// RELOC: 0x1 REL32 _Target_005b8460
extern "C" void __cdecl Thunk_008cca30() {
    Target_005b8460();
}

// FUNCTION: SpinTires.exe 0x008cca40 _Thunk_008cca40 size=5
// RELOC: 0x1 REL32 _Target_005bf2b0
extern "C" void __cdecl Thunk_008cca40() {
    Target_005bf2b0();
}

// FUNCTION: SpinTires.exe 0x008cca50 _Thunk_008cca50 size=5
// RELOC: 0x1 REL32 _Target_005bf130
extern "C" void __cdecl Thunk_008cca50() {
    Target_005bf130();
}

// FUNCTION: SpinTires.exe 0x008cd5c0 _Thunk_008cd5c0 size=5
// RELOC: 0x1 REL32 _Target_005b8100
extern "C" void __cdecl Thunk_008cd5c0() {
    Target_005b8100();
}

// FUNCTION: SpinTires.exe 0x008cec20 _Thunk_008cec20 size=5
// RELOC: 0x1 REL32 _Target_005bf0f0
extern "C" void __cdecl Thunk_008cec20() {
    Target_005bf0f0();
}

// FUNCTION: SpinTires.exe 0x008cec30 _Thunk_008cec30 size=5
// RELOC: 0x1 REL32 _Target_005bf130
extern "C" void __cdecl Thunk_008cec30() {
    Target_005bf130();
}

// FUNCTION: SpinTires.exe 0x008cec40 _Thunk_008cec40 size=5
// RELOC: 0x1 REL32 _Target_005bf2b0
extern "C" void __cdecl Thunk_008cec40() {
    Target_005bf2b0();
}

// FUNCTION: SpinTires.exe 0x008cec70 _Thunk_008cec70 size=5
// RELOC: 0x1 REL32 _Target_005b7df0
extern "C" void __cdecl Thunk_008cec70() {
    Target_005b7df0();
}

// FUNCTION: SpinTires.exe 0x008cec80 _Thunk_008cec80 size=5
// RELOC: 0x1 REL32 _Target_005b8460
extern "C" void __cdecl Thunk_008cec80() {
    Target_005b8460();
}

// FUNCTION: SpinTires.exe 0x008cec90 _Thunk_008cec90 size=5
// RELOC: 0x1 REL32 _Target_005b7ca0
extern "C" void __cdecl Thunk_008cec90() {
    Target_005b7ca0();
}

// FUNCTION: SpinTires.exe 0x008ceca0 _Thunk_008ceca0 size=5
// RELOC: 0x1 REL32 _Target_005b7cd0
extern "C" void __cdecl Thunk_008ceca0() {
    Target_005b7cd0();
}

// FUNCTION: SpinTires.exe 0x008cecb0 _Thunk_008cecb0 size=5
// RELOC: 0x1 REL32 _Target_005b7d00
extern "C" void __cdecl Thunk_008cecb0() {
    Target_005b7d00();
}

// FUNCTION: SpinTires.exe 0x008cece0 _Thunk_008cece0 size=5
// RELOC: 0x1 REL32 _Target_005bf130
extern "C" void __cdecl Thunk_008cece0() {
    Target_005bf130();
}

// FUNCTION: SpinTires.exe 0x008cecf0 _Thunk_008cecf0 size=5
// RELOC: 0x1 REL32 _Target_005b7d30
extern "C" void __cdecl Thunk_008cecf0() {
    Target_005b7d30();
}

// FUNCTION: SpinTires.exe 0x008ced00 _Thunk_008ced00 size=5
// RELOC: 0x1 REL32 _Target_005b7cc0
extern "C" void __cdecl Thunk_008ced00() {
    Target_005b7cc0();
}

// FUNCTION: SpinTires.exe 0x008ced10 _Thunk_008ced10 size=5
// RELOC: 0x1 REL32 _Target_005b7ce0
extern "C" void __cdecl Thunk_008ced10() {
    Target_005b7ce0();
}

// FUNCTION: SpinTires.exe 0x008ced20 _Thunk_008ced20 size=5
// RELOC: 0x1 REL32 _Target_005b7fc0
extern "C" void __cdecl Thunk_008ced20() {
    Target_005b7fc0();
}

// FUNCTION: SpinTires.exe 0x008cf7d0 _Thunk_008cf7d0 size=5
// RELOC: 0x1 REL32 _Target_005b8100
extern "C" void __cdecl Thunk_008cf7d0() {
    Target_005b8100();
}

// FUNCTION: SpinTires.exe 0x008cfbd0 _Thunk_008cfbd0 size=5
// RELOC: 0x1 REL32 _Target_005b7df0
extern "C" void __cdecl Thunk_008cfbd0() {
    Target_005b7df0();
}

// FUNCTION: SpinTires.exe 0x008cfbe0 _Thunk_008cfbe0 size=5
// RELOC: 0x1 REL32 _Target_005b7cc0
extern "C" void __cdecl Thunk_008cfbe0() {
    Target_005b7cc0();
}

// FUNCTION: SpinTires.exe 0x008cfc10 _Thunk_008cfc10 size=5
// RELOC: 0x1 REL32 _Target_005b7df0
extern "C" void __cdecl Thunk_008cfc10() {
    Target_005b7df0();
}

// FUNCTION: SpinTires.exe 0x008cfc20 _Thunk_008cfc20 size=5
// RELOC: 0x1 REL32 _Target_005b7cd0
extern "C" void __cdecl Thunk_008cfc20() {
    Target_005b7cd0();
}

// FUNCTION: SpinTires.exe 0x008cfc50 _Thunk_008cfc50 size=5
// RELOC: 0x1 REL32 _Target_005b7fc0
extern "C" void __cdecl Thunk_008cfc50() {
    Target_005b7fc0();
}

// FUNCTION: SpinTires.exe 0x008cfc60 _Thunk_008cfc60 size=5
// RELOC: 0x1 REL32 _Target_005b7d30
extern "C" void __cdecl Thunk_008cfc60() {
    Target_005b7d30();
}

// FUNCTION: SpinTires.exe 0x008cfc70 _Thunk_008cfc70 size=5
// RELOC: 0x1 REL32 _Target_005b7ca0
extern "C" void __cdecl Thunk_008cfc70() {
    Target_005b7ca0();
}

// FUNCTION: SpinTires.exe 0x008cfc80 _Thunk_008cfc80 size=5
// RELOC: 0x1 REL32 _Target_005b7ce0
extern "C" void __cdecl Thunk_008cfc80() {
    Target_005b7ce0();
}

// FUNCTION: SpinTires.exe 0x008cfc90 _Thunk_008cfc90 size=5
// RELOC: 0x1 REL32 _Target_005b7d00
extern "C" void __cdecl Thunk_008cfc90() {
    Target_005b7d00();
}

// FUNCTION: SpinTires.exe 0x008cfca0 _Thunk_008cfca0 size=5
// RELOC: 0x1 REL32 _Target_005b7fc0
extern "C" void __cdecl Thunk_008cfca0() {
    Target_005b7fc0();
}

// FUNCTION: SpinTires.exe 0x008d2b10 _Thunk_008d2b10 size=5
// RELOC: 0x1 REL32 _Target_005bf2b0
extern "C" void __cdecl Thunk_008d2b10() {
    Target_005bf2b0();
}

// FUNCTION: SpinTires.exe 0x008d2b20 _Thunk_008d2b20 size=5
// RELOC: 0x1 REL32 _Target_005bf130
extern "C" void __cdecl Thunk_008d2b20() {
    Target_005bf130();
}

// FUNCTION: SpinTires.exe 0x008d40a0 _Thunk_008d40a0 size=5
// RELOC: 0x1 REL32 _Target_008d4060
extern "C" void __cdecl Thunk_008d40a0() {
    Target_008d4060();
}

// FUNCTION: SpinTires.exe 0x008d5270 _Thunk_008d5270 size=5
// RELOC: 0x1 REL32 _Target_005b7ca0
extern "C" void __cdecl Thunk_008d5270() {
    Target_005b7ca0();
}

// FUNCTION: SpinTires.exe 0x008d5280 _Thunk_008d5280 size=5
// RELOC: 0x1 REL32 _Target_005b7cc0
extern "C" void __cdecl Thunk_008d5280() {
    Target_005b7cc0();
}

// FUNCTION: SpinTires.exe 0x008d5290 _Thunk_008d5290 size=5
// RELOC: 0x1 REL32 _Target_005b7d00
extern "C" void __cdecl Thunk_008d5290() {
    Target_005b7d00();
}

// FUNCTION: SpinTires.exe 0x008d5510 _Thunk_008d5510 size=5
// RELOC: 0x1 REL32 _Target_008d5450
extern "C" void __cdecl Thunk_008d5510() {
    Target_008d5450();
}

// FUNCTION: SpinTires.exe 0x008d5540 _Thunk_008d5540 size=5
// RELOC: 0x1 REL32 _Target_008d5450
extern "C" void __cdecl Thunk_008d5540() {
    Target_008d5450();
}

// FUNCTION: SpinTires.exe 0x008d56c0 _Thunk_008d56c0 size=5
// RELOC: 0x1 REL32 _Target_005bf2b0
extern "C" void __cdecl Thunk_008d56c0() {
    Target_005bf2b0();
}

// FUNCTION: SpinTires.exe 0x008d56f0 _Thunk_008d56f0 size=5
// RELOC: 0x1 REL32 _Target_005bf0f0
extern "C" void __cdecl Thunk_008d56f0() {
    Target_005bf0f0();
}

// FUNCTION: SpinTires.exe 0x008d5700 _Thunk_008d5700 size=5
// RELOC: 0x1 REL32 _Target_005bf130
extern "C" void __cdecl Thunk_008d5700() {
    Target_005bf130();
}

// FUNCTION: SpinTires.exe 0x008d5710 _Thunk_008d5710 size=5
// RELOC: 0x1 REL32 _Target_005bf1b0
extern "C" void __cdecl Thunk_008d5710() {
    Target_005bf1b0();
}

// FUNCTION: SpinTires.exe 0x008d5720 _Thunk_008d5720 size=5
// RELOC: 0x1 REL32 _Target_005bf2b0
extern "C" void __cdecl Thunk_008d5720() {
    Target_005bf2b0();
}

// FUNCTION: SpinTires.exe 0x008d5d20 _Thunk_008d5d20 size=5
// RELOC: 0x1 REL32 _Target_008d5870
extern "C" void __cdecl Thunk_008d5d20() {
    Target_008d5870();
}

// FUNCTION: SpinTires.exe 0x008d5d40 _Thunk_008d5d40 size=5
// RELOC: 0x1 REL32 _Target_008d57c0
extern "C" void __cdecl Thunk_008d5d40() {
    Target_008d57c0();
}

// FUNCTION: SpinTires.exe 0x008d5d50 _Thunk_008d5d50 size=5
// RELOC: 0x1 REL32 _Target_008d57f0
extern "C" void __cdecl Thunk_008d5d50() {
    Target_008d57f0();
}

// FUNCTION: SpinTires.exe 0x008d5d60 _Thunk_008d5d60 size=5
// RELOC: 0x1 REL32 _Target_008d5820
extern "C" void __cdecl Thunk_008d5d60() {
    Target_008d5820();
}

// FUNCTION: SpinTires.exe 0x008d6030 _Thunk_008d6030 size=5
// RELOC: 0x1 REL32 _Target_008d5e90
extern "C" void __cdecl Thunk_008d6030() {
    Target_008d5e90();
}

// FUNCTION: SpinTires.exe 0x008d60a0 _Thunk_008d60a0 size=5
// RELOC: 0x1 REL32 _Target_008d5ec0
extern "C" void __cdecl Thunk_008d60a0() {
    Target_008d5ec0();
}

// FUNCTION: SpinTires.exe 0x008d7a70 _Thunk_008d7a70 size=5
// RELOC: 0x1 REL32 _Target_005bf0f0
extern "C" void __cdecl Thunk_008d7a70() {
    Target_005bf0f0();
}

// FUNCTION: SpinTires.exe 0x008d7a80 _Thunk_008d7a80 size=5
// RELOC: 0x1 REL32 _Target_005bf130
extern "C" void __cdecl Thunk_008d7a80() {
    Target_005bf130();
}

// FUNCTION: SpinTires.exe 0x008d7a90 _Thunk_008d7a90 size=5
// RELOC: 0x1 REL32 _Target_005bf2b0
extern "C" void __cdecl Thunk_008d7a90() {
    Target_005bf2b0();
}

// FUNCTION: SpinTires.exe 0x008d7aa0 _Thunk_008d7aa0 size=5
// RELOC: 0x1 REL32 _Target_005bf2b0
extern "C" void __cdecl Thunk_008d7aa0() {
    Target_005bf2b0();
}

// FUNCTION: SpinTires.exe 0x008d7ab0 _Thunk_008d7ab0 size=5
// RELOC: 0x1 REL32 _Target_008bde00
extern "C" void __cdecl Thunk_008d7ab0() {
    Target_008bde00();
}

// FUNCTION: SpinTires.exe 0x008d7ac0 _Thunk_008d7ac0 size=5
// RELOC: 0x1 REL32 _Target_008bde60
extern "C" void __cdecl Thunk_008d7ac0() {
    Target_008bde60();
}

// FUNCTION: SpinTires.exe 0x008d7ad0 _Thunk_008d7ad0 size=5
// RELOC: 0x1 REL32 _Target_008be060
extern "C" void __cdecl Thunk_008d7ad0() {
    Target_008be060();
}

// FUNCTION: SpinTires.exe 0x008d8260 _Thunk_008d8260 size=5
// RELOC: 0x1 REL32 _Target_0064dc40
extern "C" void __cdecl Thunk_008d8260() {
    Target_0064dc40();
}

// FUNCTION: SpinTires.exe 0x008d8990 _Thunk_008d8990 size=5
// RELOC: 0x1 REL32 _Target_005b8100
extern "C" void __cdecl Thunk_008d8990() {
    Target_005b8100();
}

// FUNCTION: SpinTires.exe 0x008d89a0 _Thunk_008d89a0 size=5
// RELOC: 0x1 REL32 _Target_005b8100
extern "C" void __cdecl Thunk_008d89a0() {
    Target_005b8100();
}

// FUNCTION: SpinTires.exe 0x008d8b60 _Thunk_008d8b60 size=5
// RELOC: 0x1 REL32 _Target_005b7d30
extern "C" void __cdecl Thunk_008d8b60() {
    Target_005b7d30();
}

// FUNCTION: SpinTires.exe 0x008d8b70 _Thunk_008d8b70 size=5
// RELOC: 0x1 REL32 _Target_005b8460
extern "C" void __cdecl Thunk_008d8b70() {
    Target_005b8460();
}

// FUNCTION: SpinTires.exe 0x008d8b80 _Thunk_008d8b80 size=5
// RELOC: 0x1 REL32 _Target_005b7ca0
extern "C" void __cdecl Thunk_008d8b80() {
    Target_005b7ca0();
}

// FUNCTION: SpinTires.exe 0x008d8b90 _Thunk_008d8b90 size=5
// RELOC: 0x1 REL32 _Target_005b7cc0
extern "C" void __cdecl Thunk_008d8b90() {
    Target_005b7cc0();
}

// FUNCTION: SpinTires.exe 0x008d8ba0 _Thunk_008d8ba0 size=5
// RELOC: 0x1 REL32 _Target_005b7cd0
extern "C" void __cdecl Thunk_008d8ba0() {
    Target_005b7cd0();
}

// FUNCTION: SpinTires.exe 0x008d8bb0 _Thunk_008d8bb0 size=5
// RELOC: 0x1 REL32 _Target_005b7d00
extern "C" void __cdecl Thunk_008d8bb0() {
    Target_005b7d00();
}

// FUNCTION: SpinTires.exe 0x008d8df0 _Thunk_008d8df0 size=5
// RELOC: 0x1 REL32 _Target_005b7d30
extern "C" void __cdecl Thunk_008d8df0() {
    Target_005b7d30();
}

// FUNCTION: SpinTires.exe 0x008d8e00 _Thunk_008d8e00 size=5
// RELOC: 0x1 REL32 _Target_005b8460
extern "C" void __cdecl Thunk_008d8e00() {
    Target_005b8460();
}

// FUNCTION: SpinTires.exe 0x008d8e10 _Thunk_008d8e10 size=5
// RELOC: 0x1 REL32 _Target_005b7ca0
extern "C" void __cdecl Thunk_008d8e10() {
    Target_005b7ca0();
}

// FUNCTION: SpinTires.exe 0x008d8e20 _Thunk_008d8e20 size=5
// RELOC: 0x1 REL32 _Target_005b7cd0
extern "C" void __cdecl Thunk_008d8e20() {
    Target_005b7cd0();
}

// FUNCTION: SpinTires.exe 0x008d8e30 _Thunk_008d8e30 size=5
// RELOC: 0x1 REL32 _Target_005b7d00
extern "C" void __cdecl Thunk_008d8e30() {
    Target_005b7d00();
}

// FUNCTION: SpinTires.exe 0x008dcfb0 _Thunk_008dcfb0 size=5
// RELOC: 0x1 REL32 _Target_005b8460
extern "C" void __cdecl Thunk_008dcfb0() {
    Target_005b8460();
}
// FUNCTION: SpinTires.exe 0x8d5c50 ?IncLimit_8d5c50@Range3@exe_am@@QBEIXZ size=5
u32 Range3::IncLimit_8d5c50() const {
    return m_limit + 1;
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
//   0x008d5be0  Tail2::Swap4    cl keeps one temp (esi) and reuses it; retail runs
//                               out of registers, keeping the old words in
//                               edx/esi/edi while loading each new one into ebx.
//   0x008dd4e0  Tail2::Swap4    same shape.
// ---------------------------------------------------------------------------
// Wave 29 exact-twin harvest (0x008c..0x008d): all 8 owned candidates already
// 100% MATCH (incl. 0x008c5370 63B, 0x008cd450 64B). Skipped 2 unassigned VAs:
//   0x008c1c50 (5B; template 0x009c9950): mid-function split fragment of
//     FUN_008c1ba0 (825B). First differing instruction at +5: `fstps 0x14(%esp)`
//     vs `fstps 0x24(%edx)` (referent / fragment, not standalone).
//   0x008cf300 (20B; template 0x008db380): mid-function split fragment of
//     FUN_008cf2f0 (50B); the 20B code run starting here is byte-identical to
//     0x008db380 because it is the ICF-shared TLS tail. First differing
//     instruction from the enclosing function at -0x10: `testb $0x1,0x4(%esp)`.
// ---------------------------------------------------------------------------

// --- W30B twin harvest ---
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern "C" unsigned long g_EJ_00CBA834;
struct ExeJAllocVtbl { u8 m_pad[4]; void* (__stdcall* m_alloc)(u32 size); void (__stdcall* m_free)(void* p, u32 size); };
DECOMP_OFFSET_ASSERT(ExeJAllocVtbl, m_alloc, 0x04);
DECOMP_OFFSET_ASSERT(ExeJAllocVtbl, m_free, 0x08);
struct ExeJAllocCtx { ExeJAllocVtbl* m_vtbl; };
struct ExeJTls { u8 m_pad[0x2C]; ExeJAllocCtx* m_alloc; };
DECOMP_OFFSET_ASSERT(ExeJTls, m_alloc, 0x2C);
static inline ExeJAllocVtbl* ExeJAlloc() { ExeJTls* tls = (ExeJTls*)TlsGetValue(g_EJ_00CBA834); return tls->m_alloc->m_vtbl; }

extern "C" void __cdecl FUN_008ccc80(void*, int, int, void*);

extern "C" void __cdecl FUN_008d1080(void*, int, int, void*);

extern "C" void __cdecl FUN_008d11d0(void*, int, int, void*);

extern "C" void __cdecl FUN_008d2c50(void*, int, int, void*);

extern "C" void __cdecl FUN_008d2d30(void*, int, int, void*);
// FUNCTION: SpinTires.exe 0x008dd990 _FUN_008dd990 size=36
// RELOC: 0xa DIR32 _g_EJ_00CBA834
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_008dd990(void* p) {
    if (p) {
        ExeJAlloc()->m_free(p, 4);
    }
}
// FUNCTION: SpinTires.exe 0x008ddcd0 _FUN_008ddcd0 size=36
// RELOC: 0xa DIR32 _g_EJ_00CBA834
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_008ddcd0(void* p) { if (p) ExeJAlloc()->m_free(p, 0x0C); }
// FUNCTION: SpinTires.exe 0x008ddd60 _FUN_008ddd60 size=36
// RELOC: 0xa DIR32 _g_EJ_00CBA834
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_008ddd60(void* p) { if (p) ExeJAlloc()->m_free(p, 0x0C); }
// FUNCTION: SpinTires.exe 0x008cd090 _FUN_008cd090 size=32
// RELOC: 0x18 REL32 _FUN_008ccc80
extern "C" void __cdecl FUN_008cd090(void* a, int n, void* c) {
    if (n > 1) FUN_008ccc80(a, 0, n - 1, c);
}
// FUNCTION: SpinTires.exe 0x008d16e0 _FUN_008d16e0 size=32
// RELOC: 0x18 REL32 _FUN_008d1080
extern "C" void __cdecl FUN_008d16e0(void* a, int n, void* c) {
    if (n > 1) FUN_008d1080(a, 0, n - 1, c);
}
// FUNCTION: SpinTires.exe 0x008d1700 _FUN_008d1700 size=32
// RELOC: 0x18 REL32 _FUN_008d11d0
extern "C" void __cdecl FUN_008d1700(void* a, int n, void* c) {
    if (n > 1) FUN_008d11d0(a, 0, n - 1, c);
}
// FUNCTION: SpinTires.exe 0x008d2f40 _FUN_008d2f40 size=32
// RELOC: 0x18 REL32 _FUN_008d2c50
extern "C" void __cdecl FUN_008d2f40(void* a, int n, void* c) {
    if (n > 1) FUN_008d2c50(a, 0, n - 1, c);
}
// FUNCTION: SpinTires.exe 0x008d2f60 _FUN_008d2f60 size=32
// RELOC: 0x18 REL32 _FUN_008d2d30
extern "C" void __cdecl FUN_008d2f60(void* a, int n, void* c) {
    if (n > 1) FUN_008d2d30(a, 0, n - 1, c);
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
// FUNCTION: SpinTires.exe 0x008cef70 ?Go@?$GlobalRelease@$0IMOPHA@@exe_o@@QAEXXZ size=21
// RELOC: 0x9 REL32 _FUN_005bf2e0@4
// RELOC: 0x11 REL32 ?Method@ReleaseTail@exe_o@@QAEXXZ
template struct exe_o::GlobalRelease<9236336>;
// FUNCTION: SpinTires.exe 0x008cefb0 ?Go@?$GlobalRelease@$0IMOPLA@@exe_o@@QAEXXZ size=21
// RELOC: 0x9 REL32 _FUN_005bf2e0@4
// RELOC: 0x11 REL32 ?Method@ReleaseTail@exe_o@@QAEXXZ
template struct exe_o::GlobalRelease<9236400>;
// FUNCTION: SpinTires.exe 0x008d2e70 ?Go@?$GlobalRelease@$0INCOHA@@exe_o@@QAEXXZ size=21
// RELOC: 0x9 REL32 _FUN_005bf2e0@4
// RELOC: 0x11 REL32 ?Method@ReleaseTail@exe_o@@QAEXXZ
template struct exe_o::GlobalRelease<9252464>;
// FUNCTION: SpinTires.exe 0x008d4740 ?MakeRoom@?$MakeRoomAlloc@$07$0INEHEA@@exe_r@@QAEPAIPAX@Z size=48
// RELOC: 0x19 REL32 _FUN_00597460
template struct exe_r::MakeRoomAlloc<8, 9258816>;
// FUNCTION: SpinTires.exe 0x008d7da0 ?Go@?$GlobalRelease@$0INHNKA@@exe_o@@QAEXXZ size=21
// RELOC: 0x9 REL32 _FUN_005bf2e0@4
// RELOC: 0x11 REL32 ?Method@ReleaseTail@exe_o@@QAEXXZ
template struct exe_o::GlobalRelease<9272736>;
// FUNCTION: SpinTires.exe 0x008d7dc0 ?Go@?$GlobalRelease@$0INHNMA@@exe_o@@QAEXXZ size=21
// RELOC: 0x9 REL32 _FUN_005bf2e0@4
// RELOC: 0x11 REL32 ?Method@ReleaseTail@exe_o@@QAEXXZ
template struct exe_o::GlobalRelease<9272768>;
// FUNCTION: SpinTires.exe 0x008d9800 ?Go@?$TailAdjust@$0INJIAA@$07@exe_o@@QAEXXZ size=8
template struct exe_o::TailAdjust<9279488, 0x8>;
// FUNCTION: SpinTires.exe 0x008dc780 ?Go@?$GlobalRelease@$0INMHIA@@exe_o@@QAEXXZ size=21
// RELOC: 0x9 REL32 _FUN_005bf2e0@4
// RELOC: 0x11 REL32 ?Method@ReleaseTail@exe_o@@QAEXXZ
template struct exe_o::GlobalRelease<9291648>;
// FUNCTION: SpinTires.exe 0x008dc7a0 ?Go@?$GlobalRelease@$0INMHKA@@exe_o@@QAEXXZ size=21
// RELOC: 0x9 REL32 _FUN_005bf2e0@4
// RELOC: 0x11 REL32 ?Method@ReleaseTail@exe_o@@QAEXXZ
template struct exe_o::GlobalRelease<9291680>;

// --- W30D twin harvest ---
extern "C" void __fastcall FUN_008cb7f0(void*);
extern "C" void __fastcall FUN_008cd510(void*);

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
// FUNCTION: SpinTires.exe 0x008cb860 ?Construct@?$FlagCtor@$0IMLIGA@@w30m@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_008cb7f0@4
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
template <> void* w30m::FlagCtor<9222240>::Construct(bool freeBlock) {
    FUN_008cb7f0(this);
    if (freeBlock & 1) {
        w30m::TlsBlockHeader* tb = (w30m::TlsBlockHeader*)TlsGetValue(*(unsigned long*)0x00cba834);
        tb->m_heap->Free(this, m_size);
    }
    return this;
}
// FUNCTION: SpinTires.exe 0x008cd580 ?Construct@?$FlagCtor@$0IMNFIA@@w30m@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_008cd510@4
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
template <> void* w30m::FlagCtor<9229696>::Construct(bool freeBlock) {
    FUN_008cd510(this);
    if (freeBlock & 1) {
        w30m::TlsBlockHeader* tb = (w30m::TlsBlockHeader*)TlsGetValue(*(unsigned long*)0x00cba834);
        tb->m_heap->Free(this, m_size);
    }
    return this;
}
// FUNCTION: SpinTires.exe 0x008ced30 ?Assign@?$AssignPtr@$0IMONDA@@w30m@@QAEPAXPAX@Z size=28
// RELOC: 0xf REL32 _FUN_00595340
template struct w30m::AssignPtr<9235760>;
// FUNCTION: SpinTires.exe 0x008cf4f0 ?Grow@?$GrowVec@$0IMPEPA@$03@w30m@@QAEHPAXH@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
template struct w30m::GrowVec<9237744, 4>;
// FUNCTION: SpinTires.exe 0x008cf5f0 ?ResizeWith@?$ResizeWithVec@$0IMPFPA@$03@w30m@@QAEXPAXH@Z size=53
// RELOC: 0x26 REL32 _FUN_005973d0
template struct w30m::ResizeWithVec<9238000, 4>;
// FUNCTION: SpinTires.exe 0x008cf6a0 ?Resize@?$ResizeVec@$0IMPGKA@$0MJNADE@$03@w30m@@QAEXH@Z size=53
// RELOC: 0x26 REL32 _FUN_005973d0
template struct w30m::ResizeVec<9238176, 0xc9d034, 4>;
// FUNCTION: SpinTires.exe 0x008d0f70 ?Grow@?$GrowVec@$0INAPHA@$0BA@@w30m@@QAEHPAXH@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
template struct w30m::GrowVec<9244528, 16>;
// FUNCTION: SpinTires.exe 0x008d1500 ?ResizeWith@?$ResizeWithVec@$0INBFAA@$0BA@@w30m@@QAEXPAXH@Z size=53
// RELOC: 0x26 REL32 _FUN_005973d0
template struct w30m::ResizeWithVec<9245952, 16>;
// FUNCTION: SpinTires.exe 0x008d18d0 ?Grow@?$GrowVec@$0INBINA@$03@w30m@@QAEHPAXH@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
template struct w30m::GrowVec<9246928, 4>;
// FUNCTION: SpinTires.exe 0x008d19a0 ?Resize@?$ResizeVec@$0INBJKA@$0MJNADE@$0BA@@w30m@@QAEXH@Z size=53
// RELOC: 0x26 REL32 _FUN_005973d0
template struct w30m::ResizeVec<9247136, 0xc9d034, 16>;
// FUNCTION: SpinTires.exe 0x008d1d20 ?ResizeWith@?$ResizeWithVec@$0INBNCA@$03@w30m@@QAEXPAXH@Z size=53
// RELOC: 0x26 REL32 _FUN_005973d0
template struct w30m::ResizeWithVec<9248032, 4>;
// FUNCTION: SpinTires.exe 0x008d1db0 ?Resize@?$ResizeVec@$0INBNLA@$0MJNADE@$03@w30m@@QAEXH@Z size=53
// RELOC: 0x26 REL32 _FUN_005973d0
template struct w30m::ResizeVec<9248176, 0xc9d034, 4>;
// FUNCTION: SpinTires.exe 0x008d2b80 ?Assign@?$AssignPtr@$0INCLIA@@w30m@@QAEPAXPAX@Z size=28
// RELOC: 0xf REL32 _FUN_00595340
template struct w30m::AssignPtr<9251712>;
// FUNCTION: SpinTires.exe 0x008d2fc0 ?Grow@?$GrowVec@$0INCPMA@$03@w30m@@QAEHPAXH@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
template struct w30m::GrowVec<9252800, 4>;
// FUNCTION: SpinTires.exe 0x008d30c0 ?ResizeWith@?$ResizeWithVec@$0INDAMA@$03@w30m@@QAEXPAXH@Z size=53
// RELOC: 0x26 REL32 _FUN_005973d0
template struct w30m::ResizeWithVec<9253056, 4>;
// FUNCTION: SpinTires.exe 0x008d3140 ?Resize@?$ResizeVec@$0INDBEA@$0MJNADE@$03@w30m@@QAEXH@Z size=53
// RELOC: 0x26 REL32 _FUN_005973d0
template struct w30m::ResizeVec<9253184, 0xc9d034, 4>;
// FUNCTION: SpinTires.exe 0x008dbfc0 ?Grow@?$GrowVec@$0INLPMA@$03@w30m@@QAEHPAXH@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
template struct w30m::GrowVec<9289664, 4>;
// FUNCTION: SpinTires.exe 0x008de020 ?Grow@?$GrowVec@$0INOACA@$0BA@@w30m@@QAEHPAXH@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
template struct w30m::GrowVec<9297952, 16>;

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
// FUNCTION: SpinTires.exe 0x008cb760 ?NotZero@?$Flag10A@$0IMLHGA@@w30e@@QBEPA_NPA_N@Z size=16
template struct w30e::Flag10A<9221984>;
// FUNCTION: SpinTires.exe 0x008d8db0 ?set@?$SetU32@$0ININLA@@w30e@@QAEXI@Z size=10
template struct w30e::SetU32<9276848>;
// FUNCTION: SpinTires.exe 0x008dcf80 ?CheckClear@?$NegFlag4@$0INMPIA@@w30e@@QBEPA_NPA_N@Z size=19
template struct w30e::NegFlag4<9293696>;
// FUNCTION: SpinTires.exe 0x008cf5a0 ?Check@?$Limit8@$0IMPFKA@@w30e@@QAEPA_NPA_NH@Z size=29
// RELOC: 0x9 REL32 _FUN_005bf0f0
template struct w30e::Limit8<9237920>;
// FUNCTION: SpinTires.exe 0x008d1000 ?Reserve@?$Grow12W@$0INBAAA@@w30e@@QAEPAHPAHH@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
template struct w30e::Grow12W<9244672>;
// FUNCTION: SpinTires.exe 0x008d16a0 ?push@?$Vec12W@$0INBGKA@@w30e@@QAEPAUElem12@exe_m@@ABU34@@Z size=51
// RELOC: 0x19 REL32 _FUN_00597460
template struct w30e::Vec12W<9246368>;
// FUNCTION: SpinTires.exe 0x008d1a90 ?Push@?$PushBack12GW@$0INBKJA@@w30e@@QAEPAUElem12@exe_p@@XZ size=49
// RELOC: 0x19 REL32 _FUN_00597460
template struct w30e::PushBack12GW<9247376>;
// FUNCTION: SpinTires.exe 0x008d3060 ?Check@?$Limit8@$0INDAGA@@w30e@@QAEPA_NPA_NH@Z size=29
// RELOC: 0x9 REL32 _FUN_005bf0f0
template struct w30e::Limit8<9252960>;
// FUNCTION: SpinTires.exe 0x008d8190 ?Check@?$Limit8@$0INIBJA@@w30e@@QAEPA_NPA_NH@Z size=29
// RELOC: 0x9 REL32 _FUN_005bf0f0
template struct w30e::Limit8<9273744>;
// FUNCTION: SpinTires.exe 0x008d8240 ?Check@?$Limit8@$0INICEA@@w30e@@QAEPA_NPA_NH@Z size=29
// RELOC: 0x9 REL32 _FUN_005bf0f0
template struct w30e::Limit8<9273920>;
// FUNCTION: SpinTires.exe 0x008d82d0 ?Check@?$Limit8@$0INICNA@@w30e@@QAEPA_NPA_NH@Z size=29
// RELOC: 0x9 REL32 _FUN_005bf0f0
template struct w30e::Limit8<9274064>;
// FUNCTION: SpinTires.exe 0x008d8fc0 ?Push@?$PushBack4@$0INIPMA@@w30e@@QAEPAHPAX@Z size=48
// RELOC: 0x19 REL32 _FUN_00597460
template struct w30e::PushBack4<9277376>;
// FUNCTION: SpinTires.exe 0x008d92d0 ?Push@?$PushBack4GW@$0INJCNA@@w30e@@QAEPAHXZ size=46
// RELOC: 0x19 REL32 _FUN_00597460
template struct w30e::PushBack4GW<9278160>;
// FUNCTION: SpinTires.exe 0x008dc0d0 ?Check@?$Limit8@$0INMANA@@w30e@@QAEPA_NPA_NH@Z size=29
// RELOC: 0x9 REL32 _FUN_005bf0f0
template struct w30e::Limit8<9289936>;
// FUNCTION: SpinTires.exe 0x008dde40 ?Reserve@?$Grow12W@$0INNOEA@@w30e@@QAEPAHPAHH@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
template struct w30e::Grow12W<9297472>;
// FUNCTION: SpinTires.exe 0x008dde80 ?push@?$Vec12W@$0INNOIA@@w30e@@QAEPAUElem12@exe_m@@ABU34@@Z size=51
// RELOC: 0x19 REL32 _FUN_00597460
template struct w30e::Vec12W<9297536>;
// FUNCTION: SpinTires.exe 0x008ddff0 ?Push@?$PushBack4@$0INNPPA@@w30e@@QAEPAHPAX@Z size=48
// RELOC: 0x19 REL32 _FUN_00597460
template struct w30e::PushBack4<9297904>;

// --- W30F twin harvest ---
extern "C" void __fastcall FUN_008cdb80(void*);
extern "C" void __fastcall FUN_008d2990(void*);
extern "C" void __fastcall FUN_008dc290(void*);

namespace w30f_a {
extern "C" u32 g_W30_TlsIdx;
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
// FUNCTION: SpinTires.exe 0x008cf780 ?Construct@?$FlagCtor28@$0IMPHIA@@w30f@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_008cdb80@4
// RELOC: 0x10 DIR32 _g_W30_TlsIdx
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
template <> void* w30f::FlagCtor28<9238400>::Construct(bool freeBlock) { FUN_008cdb80(this); if (freeBlock & 1) w30f_a::NotifyTls28(this); return this; }
// FUNCTION: SpinTires.exe 0x008d31f0 ?Construct@?$FlagCtor28@$0INDBPA@@w30f@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_008d2990@4
// RELOC: 0x10 DIR32 _g_W30_TlsIdx
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
template <> void* w30f::FlagCtor28<9253360>::Construct(bool freeBlock) { FUN_008d2990(this); if (freeBlock & 1) w30f_a::NotifyTls28(this); return this; }
// FUNCTION: SpinTires.exe 0x008dc7c0 ?Construct@?$FlagCtor28@$0INMHMA@@w30f@@QAEPAX_N@Z size=49
// RELOC: 0x4 REL32 @FUN_008dc290@4
// RELOC: 0x10 DIR32 _g_W30_TlsIdx
// RELOC: 0x17 DIR32 __imp__TlsGetValue@4
template <> void* w30f::FlagCtor28<9291712>::Construct(bool freeBlock) { FUN_008dc290(this); if (freeBlock & 1) w30f_a::NotifyTls28(this); return this; }

// --- W30G twin harvest ---
extern "C" void __fastcall FUN_005b8100(void*);
extern "C" void __fastcall FUN_008cf410(void*);
extern "C" void __fastcall FUN_008cfd40(void*);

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
// FUNCTION: SpinTires.exe 0x008d0ef0 ?Swap@?$Swap3W@$0INAOPA@@w30g@@QAEXPAU12@@Z size=41
template struct w30g::Swap3W<9244400>;
// FUNCTION: SpinTires.exe 0x008dd7b0 ?Run@?$WrapEC06W@$0INNHLA@@w30g@@QAEHPAH@Z size=49
template struct w30g::WrapEC06W<9295792>;
// FUNCTION: SpinTires.exe 0x008cf5c0 ??$DrainPair@$0IMPFMA@@w30g@@YIXPAX@Z size=16
// RELOC: 0x4 REL32 @FUN_008cf410@4
// RELOC: 0xc REL32 @FUN_005b8100@4
template <> void __fastcall w30g::DrainPair<9237952>(void* self) { FUN_008cf410(self); FUN_005b8100(self); }
// FUNCTION: SpinTires.exe 0x008cfdb0 ??$DrainPair@$0IMPNLA@@w30g@@YIXPAX@Z size=16
// RELOC: 0x4 REL32 @FUN_008cfd40@4
// RELOC: 0xc REL32 @FUN_005b8100@4
template <> void __fastcall w30g::DrainPair<9239984>(void* self) { FUN_008cfd40(self); FUN_005b8100(self); }
// FUNCTION: SpinTires.exe 0x008ddec0 ?Fwd@?$ChainW@$0INNOMA@@w30g@@QAEPAU12@HH@Z size=26
// RELOC: 0x10 REL32 _FUN_008dd490
template struct w30g::ChainW<9297600>;
// FUNCTION: SpinTires.exe 0x008de4d0 ?Fwd@?$ChainW@$0INOENA@@w30g@@QAEPAU12@HH@Z size=26
// RELOC: 0x10 REL32 _FUN_008ddec0
template struct w30g::ChainW<9299152>;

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
// FUNCTION: SpinTires.exe 0x008d5db0 ??$tlsCallK@$0INFNLA@@w30h@@YAXPAX@Z size=36
// RELOC: 0xa DIR32 g_EM_TlsIndex
// RELOC: 0x11 DIR32 __imp__TlsGetValue@4
template void __cdecl w30h::tlsCallK<9264560>(void*);
// FUNCTION: SpinTires.exe 0x008d7bf0 ??$SwapA@$0INHLPA@@w30h@@YAXPAH0@Z size=19
template void __cdecl w30h::SwapA<9272304>(s32*, s32*);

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
// FUNCTION: SpinTires.exe 0x008d1660 ?Reserve@?$ReserveAllocH@$0INBGGA@$0M@@w30i@@QAEXPAXH@Z size=53
// RELOC: 0x26 REL32 _FUN_005973d0
template struct w30i::ReserveAllocH<9246304, 0x0c>;
// FUNCTION: SpinTires.exe 0x008d1a50 ?Reserve@?$ReserveGlobalH@$0INBKFA@$0M@@w30i@@QAEXH@Z size=53
// RELOC: 0x21 DIR32 _g_exe_y_alloc
// RELOC: 0x26 REL32 _FUN_005973d0
template struct w30i::ReserveGlobalH<9247312, 0x0c>;
// FUNCTION: SpinTires.exe 0x008dec40 ??$GlobalFree1@$0INOMEA@@exe_o@@YGXH@Z size=18
// RELOC: 0xb REL32 _FUN_008de700
template void __stdcall exe_o::GlobalFree1<9301056>(int);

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
// FUNCTION: SpinTires.exe 0x008cf880 ?Call@?$F_8e8660@$0IMPIIA@@w30j@@QAEXH@Z size=21
// RELOC: 0xe REL32 ?Call@Callee_5b8460@w30j@@QAEXHH@Z
template struct w30j::F_8e8660<9238656>;
// FUNCTION: SpinTires.exe 0x008d6220 ?method@?$RetSelf3@$0INGCCA@@w30j@@QAEPAU12@H@Z size=14
// RELOC: 0x4 REL32 ?call@Callee_8d61b0@w30j@@QAEXXZ
template struct w30j::RetSelf3<9265696>;
// FUNCTION: SpinTires.exe 0x008dd250 ?Lookup@?$AoIdxLookup12@$0INNCFA@@w30j@@QAEHIIPAH@Z size=55
// RELOC: 0x10 REL32 ?Call@Callee_8dd190@w30j@@QAEHHH@Z
template struct w30j::AoIdxLookup12<9294416>;
// FUNCTION: SpinTires.exe 0x008ddd90 ?Check@?$Limit8C@$0INNNJA@@w30j@@QAEXPA_NHH@Z size=36
// RELOC: 0x10 REL32 ?Call@Callee_8dd190@w30j@@QAEHHH@Z
template struct w30j::Limit8C<9297296>;
// FUNCTION: SpinTires.exe 0x008dee30 ?Init@?$Init48@$0INOODA@@w30j@@QAEPAU12@H@Z size=48
// RELOC: 0x21 DIR32 _g_AN_Allocc9d034
// RELOC: 0x26 REL32 _FUN_008de700@8
template struct w30j::Init48<9301552>;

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
// FUNCTION: SpinTires.exe 0x008d15d0 ?RemoveAt@?$RemoveAtN@$0INBFNA@$02@w30k@@QAEXH@Z size=53
template struct w30k::RemoveAtN<9246160, 3>;
// FUNCTION: SpinTires.exe 0x008d8b40 ?F@?$B340@$0INILEA@@w30k@@QAEXXZ size=19
// RELOC: 0x7 REL32 @FUN_005b8100@4
// RELOC: 0xd DIR32 _g_S_Vtbl_bece58
template struct w30k::B340<9276224>;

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
// FUNCTION: SpinTires.exe 0x008d8600 ?get@?$ScaledValue@$0INIGAA@@w30l@@QBEHXZ size=24
// RELOC: 0xa REL32 _FUN_008d8420@4
// RELOC: 0x13 REL32 _FUN_008d8420@4
template struct w30l::ScaledValue<9274880>;
// FUNCTION: SpinTires.exe 0x008ddd10 ??$Thunk_8eff40@$0INNNBA@@@YAXXZ size=11
// RELOC: 0x1 DIR32 _g_AN_Allocc9d034
// RELOC: 0x6 REL32 _FUN_008dd400@4
template void __cdecl Thunk_8eff40<9297168>();
// FUNCTION: SpinTires.exe 0x008de520 ?Grow@?$Grow49@$0INOFCA@@w30l@@QAEPAHH@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
template struct w30l::Grow49<9299232>;

// --- Wave 30 skipped candidates (documented walls) ---
// 0x008c42b0 (52B): S_ReserveScaled<0x65fe20,8>::F (template 0x0065fe20),
//   inline/call-set wall: exe_s S_ResAlloc helper family not replicated here.
// 0x008d9210 (58B): S_TlsDeleteB4b0::F (template 0x0064b4b0), inline/call-set
//   wall: nested S_TlsOwnerU16/TlsGetValue helper family not replicated here.
// 0x008dc0f0 (49B): CapGrowG02C<Tag55,4>::Grow (template 0x008ad8b0),
//   inline/call-set wall: exe_al Tag55/allocator family not replicated here.
// 0x008dc8b0 (49B), 0x00934af0 (49B): Init50::Init49AB/Init49L
//   (templates 0x007faf40 / 0x007e7660), inline/call-set wall: exe_af
//   Tls35Block helper family not replicated here.
// 0x008dcad0 (25B): T25Outer<0x38>::Call_8e83c0 (template 0x008e83c0),
//   inline/call-set wall: double-vtable slot +0x38 dispatch not replicated here.
// 0x0092d6b0 (38B): ClearStrideFn<0,16,FUN_005ccfb0> (template 0x005cd8c0),
//   inline/call-set wall: function-template argument callee not replicated here.
// 0x009341b0 (42B), 0x00934350 (42B): templates 0x006beeb0 / 0x006beee0
//   (exe_v compact fast-call family), inline/call-set wall.
// 0x00934af0 (49B) see above.

// === WAVE 31 EXACT-TWIN HARVEST (exe_am) ===
extern "C" char g_Alloc[];

namespace w31_am {
struct AoTriple3 { u32 m_0; u32 m_4; u32 m_8; };
struct AoPushRec3A_008d1be0 {
    void* m_data; s32 m_count; u32 m_cap;
    void Push(void* buf, const AoTriple3* src);
};
struct AoPushRec3B_008d1d60 {
    void* m_data; s32 m_count; u32 m_cap;
    void Push(const AoTriple3* src);
};
} // namespace w31_am

// FUNCTION: SpinTires.exe 0x008d1be0 ?Push@AoPushRec3A_008d1be0@w31_am@@QAEXPAXPBUAoTriple3@2@@Z size=74
// RELOC: 0x19 REL32 _FUN_00597460
void w31_am::AoPushRec3A_008d1be0::Push(void* buf, const AoTriple3* src) {
    if (m_count == (s32)(m_cap & 0x3fffffff)) {
        FUN_00597460(buf, this, 12);
    }
    AoTriple3* slot = (AoTriple3*)((char*)m_data + m_count * sizeof(AoTriple3));
    if (slot) {
        slot->m_0 = src->m_0; slot->m_4 = src->m_4; slot->m_8 = src->m_8;
    }
    ++m_count;
}

// FUNCTION: SpinTires.exe 0x008d1d60 ?Push@AoPushRec3B_008d1d60@w31_am@@QAEXPBUAoTriple3@2@@Z size=74
// RELOC: 0x14 DIR32 _g_Alloc
// RELOC: 0x19 REL32 _FUN_00597460
void w31_am::AoPushRec3B_008d1d60::Push(const AoTriple3* src) {
    if (m_count == (s32)(m_cap & 0x3fffffff)) {
        FUN_00597460(&g_Alloc, this, 12);
    }
    AoTriple3* slot = (AoTriple3*)((char*)m_data + m_count * sizeof(AoTriple3));
    if (slot) {
        slot->m_0 = src->m_0; slot->m_4 = src->m_4; slot->m_8 = src->m_8;
    }
    ++m_count;
}

// Wave 32 cracked families (pure C++ source shape):
// - _Fill12_8d18a0 47B: `Elem12* d = dst + i; if (d) *d = *src;` loads dst
//   into eax before src into ecx.
// - _Copy16Checked_8d1360 59B, _Copy12Checked_8d13d0 52B: index-derived `d`
//   and `s` pointers produce the target's `sub ecx,eax` / `(%ecx,%eax)`
//   strength-reduced copy loop.
// - Quad::Eq_8db200 56B, PairC::Eq_8cfee0 40B, TypeRange::IsSpecial_8cbb60 44B:
//   store the boolean into a named local before `*result = ...`, which emits
//   `movb $1,%cl` / `xorb %cl,%cl` instead of 32-bit `mov/xor ecx`.
// Wave 33 resolved: @Call10_8dca00@4 family 6x9B via explicit int-returning
//   __thiscall slot dispatch (`mov 0x28(%eax),%eax; jmp eax` MATCH).
//   Wave 34 cracked PushRet16Arg 4x50B + PushRet16G34/G2c 4x48B (compute the
//   out pointer from m_size before `++m_size`) and Push4Arg/G34 10x55B via a
//   non-CSE pointer-to-pointer slot view (`s32* const* slotView = &slot`).
//   PushRet16G34 4x48B (91.3%, same tail), _Zero16_8dd7f0 46B (71.0%,
//   target rotates the IV by +8 with `add eax,8; lea esi,[eax-8]`).

// --- Wave 39: 30 B sentinel Count twins (functions.tsv size 27 truncated) ---
namespace w39_am {
struct Rec8 { s32 m_key; s32 m_pad; };
struct Count8 { Rec8* m_data; s32 m_pad; s32 m_count; };
DECOMP_OFFSET_ASSERT(Count8, m_count, 0x08);
__forceinline int Count8Impl(const Count8* self) {
    int n = 0;
    s32 limit = self->m_count;
    if (limit >= 0) {
        Rec8* p = self->m_data;
        do {
            if (p->m_key != -1) break;
            ++n;
            ++p;
        } while (n <= limit);
    }
    return n;
}
struct Rec12 { s32 m_key; s32 m_pad[2]; };
struct Count12 { Rec12* m_data; s32 m_pad; s32 m_count; };
DECOMP_OFFSET_ASSERT(Count12, m_count, 0x08);
__forceinline int Count12Impl(const Count12* self) {
    s32 n = self->m_count;
    s32 i = 0;
    if (n >= 0) {
        Rec12* p = self->m_data;
        do {
            if (p->m_key != -1) break;
            i++;
            p++;
        } while (i <= n);
    }
    return i;
}
}
// FUNCTION: SpinTires.exe 0x008c0100 @FUN_008c0100@4 size=30
extern "C" int __fastcall FUN_008c0100(w39_am::Count8* self) { return w39_am::Count8Impl(self); }
// FUNCTION: SpinTires.exe 0x008cf550 @FUN_008cf550@4 size=30
extern "C" int __fastcall FUN_008cf550(w39_am::Count8* self) { return w39_am::Count8Impl(self); }
// FUNCTION: SpinTires.exe 0x008d1910 @FUN_008d1910@4 size=30
extern "C" int __fastcall FUN_008d1910(w39_am::Count8* self) { return w39_am::Count8Impl(self); }
// FUNCTION: SpinTires.exe 0x008d81b0 @FUN_008d81b0@4 size=30
extern "C" int __fastcall FUN_008d81b0(w39_am::Count8* self) { return w39_am::Count8Impl(self); }
// FUNCTION: SpinTires.exe 0x008d57c0 @FUN_008d57c0@4 size=30
extern "C" int __fastcall FUN_008d57c0(w39_am::Count12* self) { return w39_am::Count12Impl(self); }
// FUNCTION: SpinTires.exe 0x008dd020 @FUN_008dd020@4 size=30
extern "C" int __fastcall FUN_008dd020(w39_am::Count12* self) { return w39_am::Count12Impl(self); }

// --- Wave 39: 70 B TLS-context object constructor ---
namespace w39_am {
struct AllocCtx {
    virtual void v0();
    virtual void* v1(u32 size);
};
struct TlsBlock { u8 m_pad[0x2c]; AllocCtx* m2c; };
DECOMP_OFFSET_ASSERT(TlsBlock, m2c, 0x2c);
struct Obj {
    u32 m_vt;
    u16 m_4;
    u16 m_6;
    u32 m_8;
    u32 m_c;
    u32 m_10;
    u32 m_14;
    u32 m_cap;
};
DECOMP_OFFSET_ASSERT(Obj, m_cap, 0x18);
}
extern "C" unsigned long g_AM_Tls39; // 0x00cba834
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
// FUNCTION: SpinTires.exe 0x008c5500 _FUN_008c5500 size=70
// RELOC: 0x1 DIR32 _g_AM_Tls39
// RELOC: 0x8 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_008c5500() {
    w39_am::TlsBlock* h = (w39_am::TlsBlock*)TlsGetValue(g_AM_Tls39);
    w39_am::Obj* o = (w39_am::Obj*)h->m2c->v1(0x1c);
    o->m_4 = 0x1c;
    o->m_6 = 1;
    o->m_vt = 0x00c1526c;
    o->m_10 = 0;
    o->m_14 = 0;
    o->m_cap = 0x80000000u;
    o->m_8 = 0;
    o->m_c = 0;
}

// Wave 39 skipped twin candidates (evidence only, not annotated):
// - 0x008d8150 (32 B, tpl 0x007d3330 [75.4%]) and 0x008d8110 (37 B,
//   tpl 0x0075fb40 [71.1%]): register/schedule wall; first differing
//   instruction at +0xc target `mov ecx,[eax+0x2c]; mov eax,[esp+4]`
//   vs compiled `mov ecx,[esp+4]; mov eax,[ecx+0x2c]`.

// --- Wave 39: 48 B MakeRoom twin (shape twin 0x00620670) ---
extern "C" void* g_AM_alloc_ccabdc;
extern "C" void __cdecl FUN_00597460(void*, void*, u32);
struct W39_Elem8 { u32 m_a; u32 m_b; };
struct W39_Vec8 { W39_Elem8* m_first; s32 m_count; u32 m_cap; W39_Elem8* MakeRoom(); };
DECOMP_OFFSET_ASSERT(W39_Vec8, m_count, 0x04);
DECOMP_OFFSET_ASSERT(W39_Vec8, m_cap, 0x08);
// FUNCTION: SpinTires.exe 0x008d4780 ?MakeRoom@W39_Vec8@@QAEPAUW39_Elem8@@XZ size=48
// RELOC: 0x12 DIR32 _g_AM_alloc_ccabdc
// RELOC: 0x1b REL32 _FUN_00597460
W39_Elem8* W39_Vec8::MakeRoom() {
    if (m_count == (m_cap & 0x3fffffffu)) {
        FUN_00597460(g_AM_alloc_ccabdc, this, 8);
    }
    return &m_first[m_count++];
}

// Raw-scan standalone functions in exe_am (shape twins 0x007058b0 / 0x0073fa70).
namespace am_big {
struct SentinelArray {
    void* m_data;   // +0x00
    s32 m_count;    // +0x04
    s32 m_capacity; // +0x08
    SentinelArray* Init();
};
DECOMP_OFFSET_ASSERT(SentinelArray, m_capacity, 0x08);
// FUNCTION: SpinTires.exe 0x008cf5d0 ?Init@SentinelArray@am_big@@QAEPAU12@XZ size=23
SentinelArray* SentinelArray::Init() {
    m_data = 0;
    m_count = 0;
    m_capacity = -1;
    return this;
}

extern "C" unsigned long g_TlsIdx_00CBA834;   // SpinTires.exe 0x00cba834
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
struct TlsVtable28;
struct TlsObj28 {
    TlsVtable28* m_vt;
    void* Set(short arg);
    void Notify(void* p, u16 w);
};
struct TlsVtable28 {
    u8 m_pad00[4];
    void* (__thiscall TlsObj28::*m_set)(short);         // +0x04
    void (__thiscall TlsObj28::*m_notify)(void*, u16);  // +0x08
};
DECOMP_OFFSET_ASSERT(TlsVtable28, m_set, 0x04);
DECOMP_OFFSET_ASSERT(TlsVtable28, m_notify, 0x08);
struct TlsContext28 {
    u8 m_pad00[0x2c];
    TlsObj28* m_obj; // +0x2c
};
DECOMP_OFFSET_ASSERT(TlsContext28, m_obj, 0x2c);
inline void NotifyTls28(void* p) {
    TlsContext28* ctx = (TlsContext28*)TlsGetValue(g_TlsIdx_00CBA834);
    TlsObj28* obj = ctx->m_obj;
    (obj->*obj->m_vt->m_notify)(p, *(u16*)((char*)p + 4));
}
// FUNCTION: SpinTires.exe 0x008cfdc0 _FUN_008cfdc0 size=35
// RELOC: 0x1 DIR32 _g_TlsIdx_00CBA834
// RELOC: 0x9 DIR32 __imp__TlsGetValue@4
extern "C" void __cdecl FUN_008cfdc0(void* p) { NotifyTls28(p); }
} // namespace am_big

// --- Wave 41: buffer-release twins of 0x008e7e90 ---
extern "C" void __stdcall FUN_005bf2e0(void*);
extern "C" void __fastcall FUN_005bed80(void*);
struct AmReleaseVtbl {
    u8 m_pad[0x10];
    void (__thiscall *m_free)(void*, void*, u32);
};
struct AmReleaseAlloc {
    AmReleaseVtbl* m_vtable;
};
struct AmReleaseP1 {
    void Call(void* g);         // __thiscall: ECX = self+0xc, [esp+4] = g
};
struct AmReleaseBuf {
    void* m_0;                  // +0x00
    s32 m_4;                    // +0x04
    u32 m_8;                    // +0x08
    u8 m_pad[4];                // +0x0c..+0x0f
    void Destroy_903130();
    void Destroy_903980();
};
DECOMP_OFFSET_ASSERT(AmReleaseBuf, m_8, 0x08);
DECOMP_OFFSET_ASSERT(AmReleaseVtbl, m_free, 0x10);
__forceinline void AmReleaseBuf_Impl(AmReleaseBuf* self) {
    u8* alias = (u8*)self + 0xc;
    ((AmReleaseP1*)alias)->Call(&g_AN_Allocc9d034);
    FUN_005bed80(alias);
    u32 flags = self->m_8;
    u32 sentinel = 0x80000000u;
    self->m_4 = 0;
    if ((flags & sentinel) == 0) {
        AmReleaseAlloc* a = (AmReleaseAlloc*)&g_AN_Allocc9d034;
        a->m_vtable->m_free(a, self->m_0, (flags & 0x3fffffffu) * 8);
    }
    self->m_8 = sentinel;
    self->m_0 = 0;
}
// FUNCTION: SpinTires.exe 0x00903130 ?Destroy_903130@AmReleaseBuf@@QAEXXZ size=88
// RELOC: 0x8 DIR32 _g_AN_Allocc9d034
// RELOC: 0xf REL32 _FUN_005bf2e0@4
// RELOC: 0x16 REL32 @FUN_005bed80@4
// RELOC: 0x2f DIR32 _g_AN_Allocc9d034
// RELOC: 0x46 DIR32 _g_AN_Allocc9d034
void AmReleaseBuf::Destroy_903130() { AmReleaseBuf_Impl(this); }
// FUNCTION: SpinTires.exe 0x00903980 ?Destroy_903980@AmReleaseBuf@@QAEXXZ size=88
// RELOC: 0x8 DIR32 _g_AN_Allocc9d034
// RELOC: 0xf REL32 _FUN_005bf2e0@4
// RELOC: 0x16 REL32 @FUN_005bed80@4
// RELOC: 0x2f DIR32 _g_AN_Allocc9d034
// RELOC: 0x46 DIR32 _g_AN_Allocc9d034
void AmReleaseBuf::Destroy_903980() { AmReleaseBuf_Impl(this); }
