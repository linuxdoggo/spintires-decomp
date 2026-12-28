#include "exe/exe_b.h"
#include <math.h>
#include <string.h>

// ---------------------------------------------------------------------------
// exe/exe_b: SpinTires.exe standard-ABI leaves in VA 0x00420000..0x0043ffff.
//
// SpinTires.exe has no PE .reloc section: every global data reference below is
// pinned with an explicit `// RELOC: <off> DIR32 <symbol>` annotation.
//
// /GL+/LTCG custom-register functions are NOT reconstructed here (PROJECT.md
// quality rule 2). Verified blocked in this range (all read custom input
// registers before writing them and/or return through EAX with cdecl `ret`
// cleanup, which single-TU MSVC 9 never emits for a standard C++ ABI):
//   copy/fill loop helpers taking src in ECX, end in EDX, dst in EAX with
//   plain `ret` (caller-clean): 0x00427d70, 0x00428790, 0x00428a40,
//   0x00429aa0, 0x0042a390, 0x0042a440, 0x0042a940, 0x0042b050, 0x0042b2c0,
//   0x0042c0d0, 0x0042c110, 0x0042c350, 0x0042c640, 0x0042d300, 0x0042e1e0,
//   0x0042e590, 0x0042e610, 0x0042ec20, 0x0042efa0, 0x0042f000, 0x00430060,
//   0x004304e0, 0x004305c0, 0x00430680, 0x004307a0, 0x004307f0, 0x00437ee0,
//   0x00438370, 0x004384d0, 0x00438620, 0x004386f0, 0x004387a0, 0x004388f0,
//   0x00438a60, 0x00438b80, 0x00438e20, 0x00438e50, 0x00438e90, 0x00438ee0,
//   0x00438f70, 0x00439510, 0x00439570, 0x00439620, 0x004396c0, 0x004397c0,
//   0x00439800, 0x00439870
//   x87 vector math with EAX in/out, ECX/EDX/ESI inputs (Havok-style):
//   0x00426b20, 0x0042f760, 0x0042f790, 0x0042f890, 0x0042f8b0, 0x0042f900,
//   0x0042f930, 0x0042f960, 0x0042fa50, 0x0042fb10, 0x0042fb40, 0x0042fbf0,
//   0x0042fc70 (AX input), 0x0042fcc0, 0x00430d90, 0x00430df0, 0x00430e20,
//   0x00430ec0, 0x00431040, 0x00431060, 0x00439b40
//   EAX-object setters/getters: 0x004311d0, 0x004313c0, 0x004313f0,
//   0x00431410, 0x00431470, 0x00431490, 0x004314b0, 0x00431b20, 0x00431b60,
//   0x00431be0, 0x0043a110, 0x0043a150, 0x0043a170, 0x0043a2e0, 0x0043a2f0,
//   0x0043a310, 0x0043a320, 0x0043a330
// ---------------------------------------------------------------------------

// Global data (SpinTires.exe .data; pinned via // RELOC: DIR32 lines):
extern "C" exe_b::NodeD29* g_ExeHeadD408;  // SpinTires.exe 0x00ccd408
extern "C" exe_b::NodeE29* g_ExeHeadD488;  // SpinTires.exe 0x00ccd488
extern "C" exe_b::NodeF31* g_ExeHeadD4A8;  // SpinTires.exe 0x00ccd4a8
extern "C" exe_b::NodeG11* g_ExeHeadDE3C;  // SpinTires.exe 0x00ccde3c
extern "C" u8* g_ExeI20A;                 // SpinTires.exe 0x00ccddd0
extern "C" u8* g_ExeI20B;                 // SpinTires.exe 0x00ccddd4
extern "C" u8* g_ExeI20C;                 // SpinTires.exe 0x00ccddd8
extern "C" u8* g_ExeI72A;                 // SpinTires.exe 0x00ccdde8
extern "C" u8* g_ExeI72B;                 // SpinTires.exe 0x00ccddec
extern "C" u8* g_ExeI72C;                 // SpinTires.exe 0x00ccddf0
extern "C" u8* g_ExeI16A;                 // SpinTires.exe 0x00ccde00
extern "C" u8* g_ExeI16B;                 // SpinTires.exe 0x00ccde04
extern "C" u8* g_ExeI16C;                 // SpinTires.exe 0x00ccde08
extern "C" u8* g_ExeDE40;                   // SpinTires.exe 0x00ccde40
extern "C" float g_fC56E80;               // SpinTires.exe 0x00c56e80
extern "C" double g_fC56E38;              // SpinTires.exe 0x00c56e38
extern "C" float g_fC56E64;               // SpinTires.exe 0x00c56e64
extern "C" void* g_ExeB_00CCD3F0;         // SpinTires.exe 0x00ccd3f0
extern "C" void* g_ExeB_00CCD470;         // SpinTires.exe 0x00ccd470
extern "C" void* g_ExeB_00CCD490;         // SpinTires.exe 0x00ccd490
extern "C" unsigned int g_ExeB_00CCC560;           // SpinTires.exe 0x00ccc560
extern "C" unsigned int g_ExeB_00CCC564;           // SpinTires.exe 0x00ccc564
extern "C" float g_fC56D88;               // SpinTires.exe 0x00c56d88 (2^32)

namespace exe_b {

// =========================================================================
// std::_Tree-style rotate pairs (0x00422130..0x00434280)
// =========================================================================

// FUNCTION: SpinTires.exe 0x00422130 ?lrotate@NodeA15@exe_b@@QAEXPAUTreeA15@2@@Z size=76
void NodeA15::lrotate(TreeA15* tree) {
    NodeA15* right = m_right;
    m_right = right->m_left;
    if (!right->m_left->m_isNil) {
        right->m_left->m_parent = this;
    }
    right->m_parent = m_parent;
    if (this == tree->m_myhead->m_parent) {
        tree->m_myhead->m_parent = right;
    } else if (this == m_parent->m_left) {
        m_parent->m_left = right;
    } else {
        m_parent->m_right = right;
    }
    right->m_left = this;
    m_parent = right;
}

// FUNCTION: SpinTires.exe 0x00422190 ?rrotate@NodeA15@exe_b@@QAEXPAUTreeA15@2@@Z size=80
void NodeA15::rrotate(TreeA15* tree) {
    NodeA15* left = m_left;
    m_left = left->m_right;
    if (!left->m_right->m_isNil) {
        left->m_right->m_parent = this;
    }
    left->m_parent = m_parent;
    if (this == tree->m_myhead->m_parent) {
        tree->m_myhead->m_parent = left;
    } else if (this == m_parent->m_right) {
        m_parent->m_right = left;
    } else {
        m_parent->m_left = left;
    }
    left->m_right = this;
    m_parent = left;
}

// FUNCTION: SpinTires.exe 0x004241f0 ?lrotate@NodeB15@exe_b@@QAEXPAUTreeB15@2@@Z size=76
void NodeB15::lrotate(TreeB15* tree) {
    NodeB15* right = m_right;
    m_right = right->m_left;
    if (!right->m_left->m_isNil) {
        right->m_left->m_parent = this;
    }
    right->m_parent = m_parent;
    if (this == tree->m_myhead->m_parent) {
        tree->m_myhead->m_parent = right;
    } else if (this == m_parent->m_left) {
        m_parent->m_left = right;
    } else {
        m_parent->m_right = right;
    }
    right->m_left = this;
    m_parent = right;
}

// FUNCTION: SpinTires.exe 0x00424250 ?rrotate@NodeB15@exe_b@@QAEXPAUTreeB15@2@@Z size=80
void NodeB15::rrotate(TreeB15* tree) {
    NodeB15* left = m_left;
    m_left = left->m_right;
    if (!left->m_right->m_isNil) {
        left->m_right->m_parent = this;
    }
    left->m_parent = m_parent;
    if (this == tree->m_myhead->m_parent) {
        tree->m_myhead->m_parent = left;
    } else if (this == m_parent->m_right) {
        m_parent->m_right = left;
    } else {
        m_parent->m_left = left;
    }
    left->m_right = this;
    m_parent = left;
}

// FUNCTION: SpinTires.exe 0x00423d10 ?lrotate@NodeC2d@exe_b@@QAEXPAUTreeC2d@2@@Z size=76
void NodeC2d::lrotate(TreeC2d* tree) {
    NodeC2d* right = m_right;
    m_right = right->m_left;
    if (!right->m_left->m_isNil) {
        right->m_left->m_parent = this;
    }
    right->m_parent = m_parent;
    if (this == tree->m_myhead->m_parent) {
        tree->m_myhead->m_parent = right;
    } else if (this == m_parent->m_left) {
        m_parent->m_left = right;
    } else {
        m_parent->m_right = right;
    }
    right->m_left = this;
    m_parent = right;
}

// FUNCTION: SpinTires.exe 0x00423d60 ?rrotate@NodeC2d@exe_b@@QAEXPAUTreeC2d@2@@Z size=80
void NodeC2d::rrotate(TreeC2d* tree) {
    NodeC2d* left = m_left;
    m_left = left->m_right;
    if (!left->m_right->m_isNil) {
        left->m_right->m_parent = this;
    }
    left->m_parent = m_parent;
    if (this == tree->m_myhead->m_parent) {
        tree->m_myhead->m_parent = left;
    } else if (this == m_parent->m_right) {
        m_parent->m_right = left;
    } else {
        m_parent->m_left = left;
    }
    left->m_right = this;
    m_parent = left;
}

// FUNCTION: SpinTires.exe 0x00422f50 ?lrotate@NodeD29@exe_b@@QAEXXZ size=69
// RELOC: 0x1b DIR32 _g_ExeHeadD408
void NodeD29::lrotate() {
    NodeD29* right = m_right;
    m_right = right->m_left;
    if (!right->m_left->m_isNil) {
        right->m_left->m_parent = this;
    }
    right->m_parent = m_parent;
    NodeD29* head = g_ExeHeadD408;
    if (this == head->m_parent) {
        head->m_parent = right;
        right->m_left = this;
        m_parent = right;
        return;
    }
    NodeD29* parent = m_parent;
    if (this == parent->m_left) {
        parent->m_left = right;
    } else {
        parent->m_right = right;
    }
    right->m_left = this;
    m_parent = right;
}

// FUNCTION: SpinTires.exe 0x00422fa0 ?rrotate@NodeD29@exe_b@@QAEXXZ size=73
// RELOC: 0x1b DIR32 _g_ExeHeadD408
void NodeD29::rrotate() {
    NodeD29* left = m_left;
    m_left = left->m_right;
    if (!left->m_right->m_isNil) {
        left->m_right->m_parent = this;
    }
    left->m_parent = m_parent;
    NodeD29* head = g_ExeHeadD408;
    if (this == head->m_parent) {
        head->m_parent = left;
        left->m_right = this;
        m_parent = left;
        return;
    }
    NodeD29* parent = m_parent;
    if (this == parent->m_right) {
        parent->m_right = left;
    } else {
        parent->m_left = left;
    }
    left->m_right = this;
    m_parent = left;
}

// FUNCTION: SpinTires.exe 0x004259f0 ?lrotate@NodeE29@exe_b@@QAEXXZ size=69
// RELOC: 0x1b DIR32 _g_ExeHeadD488
void NodeE29::lrotate() {
    NodeE29* right = m_right;
    m_right = right->m_left;
    if (!right->m_left->m_isNil) {
        right->m_left->m_parent = this;
    }
    right->m_parent = m_parent;
    NodeE29* head = g_ExeHeadD488;
    if (this == head->m_parent) {
        head->m_parent = right;
        right->m_left = this;
        m_parent = right;
        return;
    }
    NodeE29* parent = m_parent;
    if (this == parent->m_left) {
        parent->m_left = right;
    } else {
        parent->m_right = right;
    }
    right->m_left = this;
    m_parent = right;
}

// FUNCTION: SpinTires.exe 0x00425a80 ?rrotate@NodeE29@exe_b@@QAEXXZ size=73
// RELOC: 0x1b DIR32 _g_ExeHeadD488
void NodeE29::rrotate() {
    NodeE29* left = m_left;
    m_left = left->m_right;
    if (!left->m_right->m_isNil) {
        left->m_right->m_parent = this;
    }
    left->m_parent = m_parent;
    NodeE29* head = g_ExeHeadD488;
    if (this == head->m_parent) {
        head->m_parent = left;
        left->m_right = this;
        m_parent = left;
        return;
    }
    NodeE29* parent = m_parent;
    if (this == parent->m_right) {
        parent->m_right = left;
    } else {
        parent->m_left = left;
    }
    left->m_right = this;
    m_parent = left;
}

// FUNCTION: SpinTires.exe 0x00425b30 ?lrotate@NodeF31@exe_b@@QAEXXZ size=69
// RELOC: 0x1b DIR32 _g_ExeHeadD4A8
void NodeF31::lrotate() {
    NodeF31* right = m_right;
    m_right = right->m_left;
    if (!right->m_left->m_isNil) {
        right->m_left->m_parent = this;
    }
    right->m_parent = m_parent;
    NodeF31* head = g_ExeHeadD4A8;
    if (this == head->m_parent) {
        head->m_parent = right;
        right->m_left = this;
        m_parent = right;
        return;
    }
    NodeF31* parent = m_parent;
    if (this == parent->m_left) {
        parent->m_left = right;
    } else {
        parent->m_right = right;
    }
    right->m_left = this;
    m_parent = right;
}

// FUNCTION: SpinTires.exe 0x00425bc0 ?rrotate@NodeF31@exe_b@@QAEXXZ size=73
// RELOC: 0x1b DIR32 _g_ExeHeadD4A8
void NodeF31::rrotate() {
    NodeF31* left = m_left;
    m_left = left->m_right;
    if (!left->m_right->m_isNil) {
        left->m_right->m_parent = this;
    }
    left->m_parent = m_parent;
    NodeF31* head = g_ExeHeadD4A8;
    if (this == head->m_parent) {
        head->m_parent = left;
        left->m_right = this;
        m_parent = left;
        return;
    }
    NodeF31* parent = m_parent;
    if (this == parent->m_right) {
        parent->m_right = left;
    } else {
        parent->m_left = left;
    }
    left->m_right = this;
    m_parent = left;
}

// FUNCTION: SpinTires.exe 0x004341d0 ?lrotate@NodeG11@exe_b@@QAEXXZ size=69
// RELOC: 0x1b DIR32 _g_ExeHeadDE3C
void NodeG11::lrotate() {
    NodeG11* right = m_right;
    m_right = right->m_left;
    if (!right->m_left->m_isNil) {
        right->m_left->m_parent = this;
    }
    right->m_parent = m_parent;
    NodeG11* head = g_ExeHeadDE3C;
    if (this == head->m_parent) {
        head->m_parent = right;
        right->m_left = this;
        m_parent = right;
        return;
    }
    NodeG11* parent = m_parent;
    if (this == parent->m_left) {
        parent->m_left = right;
    } else {
        parent->m_right = right;
    }
    right->m_left = this;
    m_parent = right;
}

// FUNCTION: SpinTires.exe 0x00434280 ?rrotate@NodeG11@exe_b@@QAEXXZ size=73
// RELOC: 0x1b DIR32 _g_ExeHeadDE3C
void NodeG11::rrotate() {
    NodeG11* left = m_left;
    m_left = left->m_right;
    if (!left->m_right->m_isNil) {
        left->m_right->m_parent = this;
    }
    left->m_parent = m_parent;
    NodeG11* head = g_ExeHeadDE3C;
    if (this == head->m_parent) {
        head->m_parent = left;
        left->m_right = this;
        m_parent = left;
        return;
    }
    NodeG11* parent = m_parent;
    if (this == parent->m_right) {
        parent->m_right = left;
    } else {
        parent->m_left = left;
    }
    left->m_right = this;
    m_parent = left;
}

// =========================================================================
// Container accessors (0x00430060..0x0043fd10)
// =========================================================================

// FUNCTION: SpinTires.exe 0x004304c0 ?size@VecQ8a@exe_b@@QBEHXZ size=10
int VecQ8a::size() const {
    return (int)(m_end - m_begin) >> 3;
}

// FUNCTION: SpinTires.exe 0x0043c8c0 ?size@VecQ8b@exe_b@@QBEHXZ size=10
int VecQ8b::size() const {
    return (int)(m_end - m_begin) >> 3;
}

// FUNCTION: SpinTires.exe 0x0043dc70 ?size@VecQ8c@exe_b@@QBEHXZ size=10
int VecQ8c::size() const {
    return (int)(m_end - m_begin) >> 3;
}

// FUNCTION: SpinTires.exe 0x00432d20 ?size@VecQ8d@exe_b@@QBEHXZ size=10
int VecQ8d::size() const {
    return (int)(m_end - m_begin) >> 3;
}

// FUNCTION: SpinTires.exe 0x0043cb80 ?size@VecQ4a@exe_b@@QBEHXZ size=10
int VecQ4a::size() const {
    return (int)(m_end - m_begin) >> 2;
}

// FUNCTION: SpinTires.exe 0x0043cea0 ?size@VecQ4b@exe_b@@QBEHXZ size=10
int VecQ4b::size() const {
    return (int)(m_end - m_begin) >> 2;
}

// FUNCTION: SpinTires.exe 0x0043db20 ?size@VecQ4c@exe_b@@QBEHXZ size=10
int VecQ4c::size() const {
    return (int)(m_end - m_begin) >> 2;
}

// FUNCTION: SpinTires.exe 0x0043de40 ?size@VecQ4d@exe_b@@QBEHXZ size=10
int VecQ4d::size() const {
    return (int)(m_end - m_begin) >> 2;
}

// FUNCTION: SpinTires.exe 0x0043fd10 ?size@VecQ4e@exe_b@@QBEHXZ size=10
int VecQ4e::size() const {
    return (int)(m_end - m_begin) >> 2;
}

// FUNCTION: SpinTires.exe 0x00432ec0 ?size@VecQ4f@exe_b@@QBEHXZ size=10
int VecQ4f::size() const {
    return (int)(m_end - m_begin) >> 2;
}

// FUNCTION: SpinTires.exe 0x0043c020 ?size@VecQ32@exe_b@@QBEHXZ size=10
int VecQ32::size() const {
    return (int)(m_end - m_begin) >> 5;
}

// FUNCTION: SpinTires.exe 0x0043d070 ?size@VecQ64@exe_b@@QBEHXZ size=10
int VecQ64::size() const {
    return (int)(m_end - m_begin) >> 6;
}

// FUNCTION: SpinTires.exe 0x00432620 ?size@VecQ128@exe_b@@QBEHXZ size=10
int VecQ128::size() const {
    return (int)(m_end - m_begin) >> 7;
}

// FUNCTION: SpinTires.exe 0x0043c8d0 ?empty@VecE8a@exe_b@@QBE_NXZ size=15
bool VecE8a::empty() const {
    return !((int)(m_end - m_begin) & ~7);
}

// FUNCTION: SpinTires.exe 0x00432d30 ?empty@VecE8b@exe_b@@QBE_NXZ size=15
bool VecE8b::empty() const {
    return !((int)(m_end - m_begin) & ~7);
}

// FUNCTION: SpinTires.exe 0x0043c980 ?empty@VecE4a@exe_b@@QBE_NXZ size=15
bool VecE4a::empty() const {
    return !((int)(m_end - m_begin) & ~3);
}

// FUNCTION: SpinTires.exe 0x0043d770 ?empty@VecE4b@exe_b@@QBE_NXZ size=15
bool VecE4b::empty() const {
    return !((int)(m_end - m_begin) & ~3);
}

// FUNCTION: SpinTires.exe 0x00431d80 ?empty@VecE4c@exe_b@@QBE_NXZ size=15
bool VecE4c::empty() const {
    return !((int)(m_end - m_begin) & ~3);
}

// FUNCTION: SpinTires.exe 0x0043a4d0 ?not_empty@VecN4@exe_b@@QBE_NXZ size=22
bool VecN4::not_empty() const {
    return ((int)(m_end - m_begin) & ~3) != 0;
}

// FUNCTION: SpinTires.exe 0x0043c6f0 ?is_null@PtrCk@exe_b@@QBE_NXZ size=8
bool PtrCk::is_null() const {
    return m_ptr == 0;
}

// FUNCTION: SpinTires.exe 0x004313e0 ?at@Arr4@exe_b@@QAEPAIH@Z size=10
u32* Arr4::at(int i) {
    return &m_arr[i];
}

// =========================================================================
// Byte-range counters (0x004243c0..0x0043e740)
// =========================================================================

// FUNCTION: SpinTires.exe 0x004243c0 ?count@DivA@exe_b@@QBEHXZ size=33
int DivA::count() const {
    int begin = m_begin;
    if (begin == 0) {
        return 0;
    }
    return (m_end - begin) / 28;
}

// FUNCTION: SpinTires.exe 0x00424470 ?count@DivB@exe_b@@QBEHXZ size=31
int DivB::count() const {
    int begin = m_begin;
    if (begin == 0) {
        return 0;
    }
    return (m_end - begin) / 72;
}

// FUNCTION: SpinTires.exe 0x0043e210 ?count@DivC@exe_b@@QBEHXZ size=31
int DivC::count() const {
    int begin = m_begin;
    if (begin == 0) {
        return 0;
    }
    return (m_end - begin) / 196;
}

// FUNCTION: SpinTires.exe 0x0043e740 ?count@DivD@exe_b@@QBEHXZ size=31
int DivD::count() const {
    int begin = m_begin;
    if (begin == 0) {
        return 0;
    }
    return (m_end - begin) / 152;
}

// =========================================================================
// Small record helpers (0x00431370..0x0043cc40)
// =========================================================================

// FUNCTION: SpinTires.exe 0x00431370 ?clear@FlagsA@exe_b@@QAEPAU12@XZ size=27
FlagsA* FlagsA::clear() {
    m_b = 0;
    m_c = 0;
    m_a = 0;
    m_x = 0;
    return this;
}

// FUNCTION: SpinTires.exe 0x00439e70 ?reset@SRec@exe_b@@QAEPAU12@XZ size=33
SRec* SRec::reset() {
    m_w0 = 0xFFFF;
    m_b2 = (u8)((m_b2 & 0xFB) | 0x03);
    m_w4 = 0xFFFF;
    m_w6 = 0xFFFF;
    return this;
}

// FUNCTION: SpinTires.exe 0x0043cc40 ?cell@GridCell@exe_b@@QBEPAEHH@Z size=20
u8* GridCell::cell(int a, int b) const {
    return m_arr + (m_f4 * b + a) * 0x58;
}

// =========================================================================
// Scale record (0x0042fc20 / 0x0042fd10)
// =========================================================================

// FUNCTION: SpinTires.exe 0x0042fd10 ?is_active@ScaleA@exe_b@@QBE_NXZ size=13
bool ScaleA::is_active() const {
    return m_flag > 0;
}

// FUNCTION: SpinTires.exe 0x0042fc20 ?set_scale@ScaleA@exe_b@@QAEXM@Z size=70
// RELOC: 0x0b DIR32 _g_fC56E80
// RELOC: 0x28 DIR32 _g_fC56E38
// RELOC: 0x39 DIR32 _g_fC56E64
void ScaleA::set_scale(float x) {
    if (m_flag == 0) {
        m_fc = g_fC56E80;
        if (x != 0.0f) {
            m_scale = g_fC56E38 / x;
        } else {
            m_scale = g_fC56E64;
        }
    }
}

} // namespace exe_b

// =========================================================================
// Free functions (fastcall / cdecl)
// =========================================================================

// FUNCTION: SpinTires.exe 0x00439dc0 @FUN_00439dc0@12 size=36
extern "C" int __fastcall FUN_00439dc0(int x, int y, exe_b::Box4* rc) {
    if (x < rc->m_x0) {
        goto false_;
    }
    if (x > rc->m_x1) {
        goto false_;
    }
    if (y < rc->m_y0) {
        goto false_;
    }
    if (y <= rc->m_y1) {
        return 1;
    }
false_:
    return 0;
}

// =========================================================================
// Static-container size helpers (0x00432040..0x00434270); begin/end pointers
// live in exe globals pinned with explicit DIR32 relocs (no .reloc section).
// =========================================================================

// FUNCTION: SpinTires.exe 0x00432040 _FUN_00432040 size=30
// RELOC: 0x02 DIR32 _g_ExeI20B
// RELOC: 0x08 DIR32 _g_ExeI20A
extern "C" int __cdecl FUN_00432040(void) {
    return (int)(g_ExeI20B - g_ExeI20A) / 20;
}

// FUNCTION: SpinTires.exe 0x00433390 _FUN_00433390 size=36
// RELOC: 0x01 DIR32 _g_ExeI20A
// RELOC: 0x0c DIR32 _g_ExeI20C
extern "C" int __cdecl FUN_00433390(void) {
    u8* begin = g_ExeI20A;
    if (begin == 0) {
        return 0;
    }
    return (int)(g_ExeI20C - begin) / 20;
}

// FUNCTION: SpinTires.exe 0x00432250 _FUN_00432250 size=30
// RELOC: 0x02 DIR32 _g_ExeI72B
// RELOC: 0x08 DIR32 _g_ExeI72A
extern "C" int __cdecl FUN_00432250(void) {
    return (int)(g_ExeI72B - g_ExeI72A) / 72;
}

// FUNCTION: SpinTires.exe 0x00433650 _FUN_00433650 size=36
// RELOC: 0x01 DIR32 _g_ExeI72A
// RELOC: 0x0c DIR32 _g_ExeI72C
extern "C" int __cdecl FUN_00433650(void) {
    u8* begin = g_ExeI72A;
    if (begin == 0) {
        return 0;
    }
    return (int)(g_ExeI72C - begin) / 72;
}

// FUNCTION: SpinTires.exe 0x00432460 _FUN_00432460 size=15
// RELOC: 0x01 DIR32 _g_ExeI16B
// RELOC: 0x07 DIR32 _g_ExeI16A
extern "C" int __cdecl FUN_00432460(void) {
    return (int)(g_ExeI16B - g_ExeI16A) >> 4;
}

// FUNCTION: SpinTires.exe 0x00433940 _FUN_00433940 size=24
// RELOC: 0x02 DIR32 _g_ExeI16A
// RELOC: 0x0e DIR32 _g_ExeI16C
extern "C" int __cdecl FUN_00433940(void) {
    u8* begin = g_ExeI16A;
    if (begin == 0) {
        return 0;
    }
    return (int)(g_ExeI16C - begin) >> 4;
}

// FUNCTION: SpinTires.exe 0x00434260 _FUN_00434260 size=9
// RELOC: 0x01 DIR32 _g_ExeHeadDE3C
extern "C" exe_b::NodeG11** __cdecl FUN_00434260(void) {
    return &g_ExeHeadDE3C->m_right;
}

// FUNCTION: SpinTires.exe 0x00434270 _FUN_00434270 size=9
// RELOC: 0x01 DIR32 _g_ExeHeadDE3C
extern "C" exe_b::NodeG11** __cdecl FUN_00434270(void) {
    return &g_ExeHeadDE3C->m_parent;
}

// =========================================================================
// Empty functions and constant returns. Both families are fully verified:
// the body of every entry below is exactly the indexed function bytes
// (`c3` for a no-op, `b8 <imm32> c3` for a constant return), so one shape
// reconstructs each whole family.
// =========================================================================

// ---- no-op functions (single `ret`) ----

// FUNCTION: SpinTires.exe 0x00420110 _FUN_00420110 size=1
extern "C" void __cdecl FUN_00420110(void) {}

// FUNCTION: SpinTires.exe 0x00425740 _FUN_00425740 size=1
extern "C" void __cdecl FUN_00425740(void) {}

// FUNCTION: SpinTires.exe 0x00425db0 _FUN_00425db0 size=1
extern "C" void __cdecl FUN_00425db0(void) {}

// FUNCTION: SpinTires.exe 0x00426cd0 _FUN_00426cd0 size=1
extern "C" void __cdecl FUN_00426cd0(void) {}

// FUNCTION: SpinTires.exe 0x00426d60 _FUN_00426d60 size=1
extern "C" void __cdecl FUN_00426d60(void) {}

// FUNCTION: SpinTires.exe 0x00426fc0 _FUN_00426fc0 size=1
extern "C" void __cdecl FUN_00426fc0(void) {}

// FUNCTION: SpinTires.exe 0x00427370 _FUN_00427370 size=1
extern "C" void __cdecl FUN_00427370(void) {}

// FUNCTION: SpinTires.exe 0x004273a0 _FUN_004273a0 size=1
extern "C" void __cdecl FUN_004273a0(void) {}

// FUNCTION: SpinTires.exe 0x004273b0 _FUN_004273b0 size=1
extern "C" void __cdecl FUN_004273b0(void) {}

// FUNCTION: SpinTires.exe 0x004273c0 _FUN_004273c0 size=1
extern "C" void __cdecl FUN_004273c0(void) {}

// FUNCTION: SpinTires.exe 0x004273f0 _FUN_004273f0 size=1
extern "C" void __cdecl FUN_004273f0(void) {}

// FUNCTION: SpinTires.exe 0x004274e0 _FUN_004274e0 size=1
extern "C" void __cdecl FUN_004274e0(void) {}

// FUNCTION: SpinTires.exe 0x004274f0 _FUN_004274f0 size=1
extern "C" void __cdecl FUN_004274f0(void) {}

// FUNCTION: SpinTires.exe 0x004275c0 _FUN_004275c0 size=1
extern "C" void __cdecl FUN_004275c0(void) {}

// FUNCTION: SpinTires.exe 0x004275d0 _FUN_004275d0 size=1
extern "C" void __cdecl FUN_004275d0(void) {}

// FUNCTION: SpinTires.exe 0x00427640 _FUN_00427640 size=1
extern "C" void __cdecl FUN_00427640(void) {}

// FUNCTION: SpinTires.exe 0x004276b0 _FUN_004276b0 size=1
extern "C" void __cdecl FUN_004276b0(void) {}

// FUNCTION: SpinTires.exe 0x004277a0 _FUN_004277a0 size=1
extern "C" void __cdecl FUN_004277a0(void) {}

// FUNCTION: SpinTires.exe 0x00427880 _FUN_00427880 size=1
extern "C" void __cdecl FUN_00427880(void) {}

// FUNCTION: SpinTires.exe 0x00427970 _FUN_00427970 size=1
extern "C" void __cdecl FUN_00427970(void) {}

// FUNCTION: SpinTires.exe 0x00427a00 _FUN_00427a00 size=1
extern "C" void __cdecl FUN_00427a00(void) {}

// FUNCTION: SpinTires.exe 0x00427b40 _FUN_00427b40 size=1
extern "C" void __cdecl FUN_00427b40(void) {}

// FUNCTION: SpinTires.exe 0x00427bc0 _FUN_00427bc0 size=1
extern "C" void __cdecl FUN_00427bc0(void) {}

// FUNCTION: SpinTires.exe 0x00427bd0 _FUN_00427bd0 size=1
extern "C" void __cdecl FUN_00427bd0(void) {}

// FUNCTION: SpinTires.exe 0x00427be0 _FUN_00427be0 size=1
extern "C" void __cdecl FUN_00427be0(void) {}

// FUNCTION: SpinTires.exe 0x00427c50 _FUN_00427c50 size=1
extern "C" void __cdecl FUN_00427c50(void) {}

// FUNCTION: SpinTires.exe 0x00427cc0 _FUN_00427cc0 size=1
extern "C" void __cdecl FUN_00427cc0(void) {}

// FUNCTION: SpinTires.exe 0x00427cd0 _FUN_00427cd0 size=1
extern "C" void __cdecl FUN_00427cd0(void) {}

// FUNCTION: SpinTires.exe 0x00427d30 _FUN_00427d30 size=1
extern "C" void __cdecl FUN_00427d30(void) {}

// FUNCTION: SpinTires.exe 0x00427dd0 _FUN_00427dd0 size=1
extern "C" void __cdecl FUN_00427dd0(void) {}

// FUNCTION: SpinTires.exe 0x00427de0 _FUN_00427de0 size=1
extern "C" void __cdecl FUN_00427de0(void) {}

// FUNCTION: SpinTires.exe 0x00427e60 _FUN_00427e60 size=1
extern "C" void __cdecl FUN_00427e60(void) {}

// FUNCTION: SpinTires.exe 0x00427e80 _FUN_00427e80 size=1
extern "C" void __cdecl FUN_00427e80(void) {}

// FUNCTION: SpinTires.exe 0x00427eb0 _FUN_00427eb0 size=1
extern "C" void __cdecl FUN_00427eb0(void) {}

// FUNCTION: SpinTires.exe 0x00427f30 _FUN_00427f30 size=1
extern "C" void __cdecl FUN_00427f30(void) {}

// FUNCTION: SpinTires.exe 0x00427f40 _FUN_00427f40 size=1
extern "C" void __cdecl FUN_00427f40(void) {}

// FUNCTION: SpinTires.exe 0x00427fe0 _FUN_00427fe0 size=1
extern "C" void __cdecl FUN_00427fe0(void) {}

// FUNCTION: SpinTires.exe 0x00428050 _FUN_00428050 size=1
extern "C" void __cdecl FUN_00428050(void) {}

// FUNCTION: SpinTires.exe 0x004280f0 _FUN_004280f0 size=1
extern "C" void __cdecl FUN_004280f0(void) {}

// FUNCTION: SpinTires.exe 0x00428160 _FUN_00428160 size=1
extern "C" void __cdecl FUN_00428160(void) {}

// FUNCTION: SpinTires.exe 0x00428200 _FUN_00428200 size=1
extern "C" void __cdecl FUN_00428200(void) {}

// FUNCTION: SpinTires.exe 0x00428270 _FUN_00428270 size=1
extern "C" void __cdecl FUN_00428270(void) {}

// FUNCTION: SpinTires.exe 0x00428310 _FUN_00428310 size=1
extern "C" void __cdecl FUN_00428310(void) {}

// FUNCTION: SpinTires.exe 0x00428400 _FUN_00428400 size=1
extern "C" void __cdecl FUN_00428400(void) {}

// FUNCTION: SpinTires.exe 0x00428510 _FUN_00428510 size=1
extern "C" void __cdecl FUN_00428510(void) {}

// FUNCTION: SpinTires.exe 0x00428610 _FUN_00428610 size=1
extern "C" void __cdecl FUN_00428610(void) {}

// FUNCTION: SpinTires.exe 0x004286f0 _FUN_004286f0 size=1
extern "C" void __cdecl FUN_004286f0(void) {}

// FUNCTION: SpinTires.exe 0x00428750 _FUN_00428750 size=1
extern "C" void __cdecl FUN_00428750(void) {}

// FUNCTION: SpinTires.exe 0x00428800 _FUN_00428800 size=1
extern "C" void __cdecl FUN_00428800(void) {}

// FUNCTION: SpinTires.exe 0x00428990 _FUN_00428990 size=1
extern "C" void __cdecl FUN_00428990(void) {}

// FUNCTION: SpinTires.exe 0x00428a00 _FUN_00428a00 size=1
extern "C" void __cdecl FUN_00428a00(void) {}

// FUNCTION: SpinTires.exe 0x00428ab0 _FUN_00428ab0 size=1
extern "C" void __cdecl FUN_00428ab0(void) {}

// FUNCTION: SpinTires.exe 0x00428b40 _FUN_00428b40 size=1
extern "C" void __cdecl FUN_00428b40(void) {}

// FUNCTION: SpinTires.exe 0x00428be0 _FUN_00428be0 size=1
extern "C" void __cdecl FUN_00428be0(void) {}

// FUNCTION: SpinTires.exe 0x00428d30 _FUN_00428d30 size=1
extern "C" void __cdecl FUN_00428d30(void) {}

// FUNCTION: SpinTires.exe 0x00428da0 _FUN_00428da0 size=1
extern "C" void __cdecl FUN_00428da0(void) {}

// FUNCTION: SpinTires.exe 0x00428db0 _FUN_00428db0 size=1
extern "C" void __cdecl FUN_00428db0(void) {}

// FUNCTION: SpinTires.exe 0x00428eb0 _FUN_00428eb0 size=1
extern "C" void __cdecl FUN_00428eb0(void) {}

// FUNCTION: SpinTires.exe 0x00428ec0 _FUN_00428ec0 size=1
extern "C" void __cdecl FUN_00428ec0(void) {}

// FUNCTION: SpinTires.exe 0x00428ed0 _FUN_00428ed0 size=1
extern "C" void __cdecl FUN_00428ed0(void) {}

// FUNCTION: SpinTires.exe 0x00428ee0 _FUN_00428ee0 size=1
extern "C" void __cdecl FUN_00428ee0(void) {}

// FUNCTION: SpinTires.exe 0x00428f60 _FUN_00428f60 size=1
extern "C" void __cdecl FUN_00428f60(void) {}

// FUNCTION: SpinTires.exe 0x00428fd0 _FUN_00428fd0 size=1
extern "C" void __cdecl FUN_00428fd0(void) {}

// FUNCTION: SpinTires.exe 0x00428ff0 _FUN_00428ff0 size=1
extern "C" void __cdecl FUN_00428ff0(void) {}

// FUNCTION: SpinTires.exe 0x00429000 _FUN_00429000 size=1
extern "C" void __cdecl FUN_00429000(void) {}

// FUNCTION: SpinTires.exe 0x00429020 _FUN_00429020 size=1
extern "C" void __cdecl FUN_00429020(void) {}

// FUNCTION: SpinTires.exe 0x00429030 _FUN_00429030 size=1
extern "C" void __cdecl FUN_00429030(void) {}

// FUNCTION: SpinTires.exe 0x00429050 _FUN_00429050 size=1
extern "C" void __cdecl FUN_00429050(void) {}

// FUNCTION: SpinTires.exe 0x004290c0 _FUN_004290c0 size=1
extern "C" void __cdecl FUN_004290c0(void) {}

// FUNCTION: SpinTires.exe 0x00429130 _FUN_00429130 size=1
extern "C" void __cdecl FUN_00429130(void) {}

// FUNCTION: SpinTires.exe 0x004291a0 _FUN_004291a0 size=1
extern "C" void __cdecl FUN_004291a0(void) {}

// FUNCTION: SpinTires.exe 0x00429210 _FUN_00429210 size=1
extern "C" void __cdecl FUN_00429210(void) {}

// FUNCTION: SpinTires.exe 0x00429280 _FUN_00429280 size=1
extern "C" void __cdecl FUN_00429280(void) {}

// FUNCTION: SpinTires.exe 0x004292a0 _FUN_004292a0 size=1
extern "C" void __cdecl FUN_004292a0(void) {}

// FUNCTION: SpinTires.exe 0x004292b0 _FUN_004292b0 size=1
extern "C" void __cdecl FUN_004292b0(void) {}

// FUNCTION: SpinTires.exe 0x004292c0 _FUN_004292c0 size=1
extern "C" void __cdecl FUN_004292c0(void) {}

// FUNCTION: SpinTires.exe 0x004292d0 _FUN_004292d0 size=1
extern "C" void __cdecl FUN_004292d0(void) {}

// FUNCTION: SpinTires.exe 0x004292e0 _FUN_004292e0 size=1
extern "C" void __cdecl FUN_004292e0(void) {}

// FUNCTION: SpinTires.exe 0x004292f0 _FUN_004292f0 size=1
extern "C" void __cdecl FUN_004292f0(void) {}

// FUNCTION: SpinTires.exe 0x00429300 _FUN_00429300 size=1
extern "C" void __cdecl FUN_00429300(void) {}

// FUNCTION: SpinTires.exe 0x00429310 _FUN_00429310 size=1
extern "C" void __cdecl FUN_00429310(void) {}

// FUNCTION: SpinTires.exe 0x00429520 _FUN_00429520 size=1
extern "C" void __cdecl FUN_00429520(void) {}

// FUNCTION: SpinTires.exe 0x004295e0 _FUN_004295e0 size=1
extern "C" void __cdecl FUN_004295e0(void) {}

// FUNCTION: SpinTires.exe 0x00429600 _FUN_00429600 size=1
extern "C" void __cdecl FUN_00429600(void) {}

// FUNCTION: SpinTires.exe 0x00429680 _FUN_00429680 size=1
extern "C" void __cdecl FUN_00429680(void) {}

// FUNCTION: SpinTires.exe 0x004296c0 _FUN_004296c0 size=1
extern "C" void __cdecl FUN_004296c0(void) {}

// FUNCTION: SpinTires.exe 0x00429700 _FUN_00429700 size=1
extern "C" void __cdecl FUN_00429700(void) {}

// FUNCTION: SpinTires.exe 0x00429810 _FUN_00429810 size=1
extern "C" void __cdecl FUN_00429810(void) {}

// FUNCTION: SpinTires.exe 0x00429920 _FUN_00429920 size=1
extern "C" void __cdecl FUN_00429920(void) {}

// FUNCTION: SpinTires.exe 0x004299b0 _FUN_004299b0 size=1
extern "C" void __cdecl FUN_004299b0(void) {}

// FUNCTION: SpinTires.exe 0x00429a30 _FUN_00429a30 size=1
extern "C" void __cdecl FUN_00429a30(void) {}

// FUNCTION: SpinTires.exe 0x00429ae0 _FUN_00429ae0 size=1
extern "C" void __cdecl FUN_00429ae0(void) {}

// FUNCTION: SpinTires.exe 0x00429bd0 _FUN_00429bd0 size=1
extern "C" void __cdecl FUN_00429bd0(void) {}

// FUNCTION: SpinTires.exe 0x00429c50 _FUN_00429c50 size=1
extern "C" void __cdecl FUN_00429c50(void) {}

// FUNCTION: SpinTires.exe 0x00429d00 _FUN_00429d00 size=1
extern "C" void __cdecl FUN_00429d00(void) {}

// FUNCTION: SpinTires.exe 0x00429db0 _FUN_00429db0 size=1
extern "C" void __cdecl FUN_00429db0(void) {}

// FUNCTION: SpinTires.exe 0x00429e60 _FUN_00429e60 size=1
extern "C" void __cdecl FUN_00429e60(void) {}

// FUNCTION: SpinTires.exe 0x00429f10 _FUN_00429f10 size=1
extern "C" void __cdecl FUN_00429f10(void) {}

// FUNCTION: SpinTires.exe 0x0042a020 _FUN_0042a020 size=1
extern "C" void __cdecl FUN_0042a020(void) {}

// FUNCTION: SpinTires.exe 0x0042a140 _FUN_0042a140 size=1
extern "C" void __cdecl FUN_0042a140(void) {}

// FUNCTION: SpinTires.exe 0x0042a340 _FUN_0042a340 size=1
extern "C" void __cdecl FUN_0042a340(void) {}

// FUNCTION: SpinTires.exe 0x0042a420 _FUN_0042a420 size=1
extern "C" void __cdecl FUN_0042a420(void) {}

// FUNCTION: SpinTires.exe 0x0042a540 _FUN_0042a540 size=1
extern "C" void __cdecl FUN_0042a540(void) {}

// FUNCTION: SpinTires.exe 0x0042a550 _FUN_0042a550 size=1
extern "C" void __cdecl FUN_0042a550(void) {}

// FUNCTION: SpinTires.exe 0x0042a570 _FUN_0042a570 size=1
extern "C" void __cdecl FUN_0042a570(void) {}

// FUNCTION: SpinTires.exe 0x0042a590 _FUN_0042a590 size=1
extern "C" void __cdecl FUN_0042a590(void) {}

// FUNCTION: SpinTires.exe 0x0042a5a0 _FUN_0042a5a0 size=1
extern "C" void __cdecl FUN_0042a5a0(void) {}

// FUNCTION: SpinTires.exe 0x0042a610 _FUN_0042a610 size=1
extern "C" void __cdecl FUN_0042a610(void) {}

// FUNCTION: SpinTires.exe 0x0042a6f0 _FUN_0042a6f0 size=1
extern "C" void __cdecl FUN_0042a6f0(void) {}

// FUNCTION: SpinTires.exe 0x0042a790 _FUN_0042a790 size=1
extern "C" void __cdecl FUN_0042a790(void) {}

// FUNCTION: SpinTires.exe 0x0042a8e0 _FUN_0042a8e0 size=1
extern "C" void __cdecl FUN_0042a8e0(void) {}

// FUNCTION: SpinTires.exe 0x0042a8f0 _FUN_0042a8f0 size=1
extern "C" void __cdecl FUN_0042a8f0(void) {}

// FUNCTION: SpinTires.exe 0x0042a900 _FUN_0042a900 size=1
extern "C" void __cdecl FUN_0042a900(void) {}

// FUNCTION: SpinTires.exe 0x0042a910 _FUN_0042a910 size=1
extern "C" void __cdecl FUN_0042a910(void) {}

// FUNCTION: SpinTires.exe 0x0042a9d0 _FUN_0042a9d0 size=1
extern "C" void __cdecl FUN_0042a9d0(void) {}

// FUNCTION: SpinTires.exe 0x0042aa70 _FUN_0042aa70 size=1
extern "C" void __cdecl FUN_0042aa70(void) {}

// FUNCTION: SpinTires.exe 0x0042ab10 _FUN_0042ab10 size=1
extern "C" void __cdecl FUN_0042ab10(void) {}

// FUNCTION: SpinTires.exe 0x0042abb0 _FUN_0042abb0 size=1
extern "C" void __cdecl FUN_0042abb0(void) {}

// FUNCTION: SpinTires.exe 0x0042afd0 _FUN_0042afd0 size=1
extern "C" void __cdecl FUN_0042afd0(void) {}

// FUNCTION: SpinTires.exe 0x0042b020 _FUN_0042b020 size=1
extern "C" void __cdecl FUN_0042b020(void) {}

// FUNCTION: SpinTires.exe 0x0042b0e0 _FUN_0042b0e0 size=1
extern "C" void __cdecl FUN_0042b0e0(void) {}

// FUNCTION: SpinTires.exe 0x0042b280 _FUN_0042b280 size=1
extern "C" void __cdecl FUN_0042b280(void) {}

// FUNCTION: SpinTires.exe 0x0042b2f0 _FUN_0042b2f0 size=1
extern "C" void __cdecl FUN_0042b2f0(void) {}

// FUNCTION: SpinTires.exe 0x0042b360 _FUN_0042b360 size=1
extern "C" void __cdecl FUN_0042b360(void) {}

// FUNCTION: SpinTires.exe 0x0042b3d0 _FUN_0042b3d0 size=1
extern "C" void __cdecl FUN_0042b3d0(void) {}

// FUNCTION: SpinTires.exe 0x0042b480 _FUN_0042b480 size=1
extern "C" void __cdecl FUN_0042b480(void) {}

// FUNCTION: SpinTires.exe 0x0042baa0 _FUN_0042baa0 size=1
extern "C" void __cdecl FUN_0042baa0(void) {}

// FUNCTION: SpinTires.exe 0x0042bb00 _FUN_0042bb00 size=1
extern "C" void __cdecl FUN_0042bb00(void) {}

// FUNCTION: SpinTires.exe 0x0042bb10 _FUN_0042bb10 size=1
extern "C" void __cdecl FUN_0042bb10(void) {}

// FUNCTION: SpinTires.exe 0x0042bcb0 _FUN_0042bcb0 size=1
extern "C" void __cdecl FUN_0042bcb0(void) {}

// FUNCTION: SpinTires.exe 0x0042bce0 _FUN_0042bce0 size=1
extern "C" void __cdecl FUN_0042bce0(void) {}

// FUNCTION: SpinTires.exe 0x0042bd10 _FUN_0042bd10 size=1
extern "C" void __cdecl FUN_0042bd10(void) {}

// FUNCTION: SpinTires.exe 0x0042bd40 _FUN_0042bd40 size=1
extern "C" void __cdecl FUN_0042bd40(void) {}

// FUNCTION: SpinTires.exe 0x0042be40 _FUN_0042be40 size=1
extern "C" void __cdecl FUN_0042be40(void) {}

// FUNCTION: SpinTires.exe 0x0042bea0 _FUN_0042bea0 size=1
extern "C" void __cdecl FUN_0042bea0(void) {}

// FUNCTION: SpinTires.exe 0x0042bed0 _FUN_0042bed0 size=1
extern "C" void __cdecl FUN_0042bed0(void) {}

// FUNCTION: SpinTires.exe 0x0042d340 _FUN_0042d340 size=1
extern "C" void __cdecl FUN_0042d340(void) {}

// FUNCTION: SpinTires.exe 0x0042d3a0 _FUN_0042d3a0 size=1
extern "C" void __cdecl FUN_0042d3a0(void) {}

// FUNCTION: SpinTires.exe 0x0042d3b0 _FUN_0042d3b0 size=1
extern "C" void __cdecl FUN_0042d3b0(void) {}

// FUNCTION: SpinTires.exe 0x0042d430 _FUN_0042d430 size=1
extern "C" void __cdecl FUN_0042d430(void) {}

// FUNCTION: SpinTires.exe 0x0042d460 _FUN_0042d460 size=1
extern "C" void __cdecl FUN_0042d460(void) {}

// FUNCTION: SpinTires.exe 0x0042d490 _FUN_0042d490 size=1
extern "C" void __cdecl FUN_0042d490(void) {}

// FUNCTION: SpinTires.exe 0x0042d4c0 _FUN_0042d4c0 size=1
extern "C" void __cdecl FUN_0042d4c0(void) {}

// FUNCTION: SpinTires.exe 0x0042d670 _FUN_0042d670 size=1
extern "C" void __cdecl FUN_0042d670(void) {}

// FUNCTION: SpinTires.exe 0x0042d710 _FUN_0042d710 size=1
extern "C" void __cdecl FUN_0042d710(void) {}

// FUNCTION: SpinTires.exe 0x0042d740 _FUN_0042d740 size=1
extern "C" void __cdecl FUN_0042d740(void) {}

// FUNCTION: SpinTires.exe 0x0042df70 _FUN_0042df70 size=1
extern "C" void __cdecl FUN_0042df70(void) {}

// FUNCTION: SpinTires.exe 0x0042dfa0 _FUN_0042dfa0 size=1
extern "C" void __cdecl FUN_0042dfa0(void) {}

// FUNCTION: SpinTires.exe 0x0042e000 _FUN_0042e000 size=1
extern "C" void __cdecl FUN_0042e000(void) {}

// FUNCTION: SpinTires.exe 0x0042e030 _FUN_0042e030 size=1
extern "C" void __cdecl FUN_0042e030(void) {}

// FUNCTION: SpinTires.exe 0x0042e0f0 _FUN_0042e0f0 size=1
extern "C" void __cdecl FUN_0042e0f0(void) {}

// FUNCTION: SpinTires.exe 0x00430550 _FUN_00430550 size=1
extern "C" void __cdecl FUN_00430550(void) {}

// FUNCTION: SpinTires.exe 0x00430560 _FUN_00430560 size=1
extern "C" void __cdecl FUN_00430560(void) {}

// FUNCTION: SpinTires.exe 0x00430570 _FUN_00430570 size=1
extern "C" void __cdecl FUN_00430570(void) {}

// FUNCTION: SpinTires.exe 0x004305a0 _FUN_004305a0 size=1
extern "C" void __cdecl FUN_004305a0(void) {}

// FUNCTION: SpinTires.exe 0x004305b0 _FUN_004305b0 size=1
extern "C" void __cdecl FUN_004305b0(void) {}

// FUNCTION: SpinTires.exe 0x00430750 _FUN_00430750 size=1
extern "C" void __cdecl FUN_00430750(void) {}

// FUNCTION: SpinTires.exe 0x00430e10 _FUN_00430e10 size=1
extern "C" void __cdecl FUN_00430e10(void) {}

// FUNCTION: SpinTires.exe 0x00431cd0 _FUN_00431cd0 size=1
extern "C" void __cdecl FUN_00431cd0(void) {}

// FUNCTION: SpinTires.exe 0x00431ce0 _FUN_00431ce0 size=1
extern "C" void __cdecl FUN_00431ce0(void) {}

// FUNCTION: SpinTires.exe 0x00431cf0 _FUN_00431cf0 size=1
extern "C" void __cdecl FUN_00431cf0(void) {}

// FUNCTION: SpinTires.exe 0x00433380 _FUN_00433380 size=1
extern "C" void __cdecl FUN_00433380(void) {}

// FUNCTION: SpinTires.exe 0x00433640 _FUN_00433640 size=1
extern "C" void __cdecl FUN_00433640(void) {}

// FUNCTION: SpinTires.exe 0x00433930 _FUN_00433930 size=1
extern "C" void __cdecl FUN_00433930(void) {}

// FUNCTION: SpinTires.exe 0x00433bf0 _FUN_00433bf0 size=1
extern "C" void __cdecl FUN_00433bf0(void) {}

// FUNCTION: SpinTires.exe 0x00433eb0 _FUN_00433eb0 size=1
extern "C" void __cdecl FUN_00433eb0(void) {}

// FUNCTION: SpinTires.exe 0x00433ef0 _FUN_00433ef0 size=1
extern "C" void __cdecl FUN_00433ef0(void) {}

// FUNCTION: SpinTires.exe 0x00434330 _FUN_00434330 size=1
extern "C" void __cdecl FUN_00434330(void) {}

// FUNCTION: SpinTires.exe 0x00434350 _FUN_00434350 size=1
extern "C" void __cdecl FUN_00434350(void) {}

// FUNCTION: SpinTires.exe 0x004345e0 _FUN_004345e0 size=1
extern "C" void __cdecl FUN_004345e0(void) {}

// FUNCTION: SpinTires.exe 0x00434860 _FUN_00434860 size=1
extern "C" void __cdecl FUN_00434860(void) {}

// FUNCTION: SpinTires.exe 0x00434940 _FUN_00434940 size=1
extern "C" void __cdecl FUN_00434940(void) {}

// FUNCTION: SpinTires.exe 0x00434cc0 _FUN_00434cc0 size=1
extern "C" void __cdecl FUN_00434cc0(void) {}

// FUNCTION: SpinTires.exe 0x004350a0 _FUN_004350a0 size=1
extern "C" void __cdecl FUN_004350a0(void) {}

// FUNCTION: SpinTires.exe 0x00435470 _FUN_00435470 size=1
extern "C" void __cdecl FUN_00435470(void) {}

// FUNCTION: SpinTires.exe 0x00436010 _FUN_00436010 size=1
extern "C" void __cdecl FUN_00436010(void) {}

// FUNCTION: SpinTires.exe 0x00436020 _FUN_00436020 size=1
extern "C" void __cdecl FUN_00436020(void) {}

// FUNCTION: SpinTires.exe 0x00436380 _FUN_00436380 size=1
extern "C" void __cdecl FUN_00436380(void) {}

// FUNCTION: SpinTires.exe 0x00437930 _FUN_00437930 size=1
extern "C" void __cdecl FUN_00437930(void) {}

// FUNCTION: SpinTires.exe 0x004379b0 _FUN_004379b0 size=1
extern "C" void __cdecl FUN_004379b0(void) {}

// FUNCTION: SpinTires.exe 0x00437a40 _FUN_00437a40 size=1
extern "C" void __cdecl FUN_00437a40(void) {}

// FUNCTION: SpinTires.exe 0x00437aa0 _FUN_00437aa0 size=1
extern "C" void __cdecl FUN_00437aa0(void) {}

// FUNCTION: SpinTires.exe 0x00437b20 _FUN_00437b20 size=1
extern "C" void __cdecl FUN_00437b20(void) {}

// FUNCTION: SpinTires.exe 0x00437c20 _FUN_00437c20 size=1
extern "C" void __cdecl FUN_00437c20(void) {}

// FUNCTION: SpinTires.exe 0x00437c90 _FUN_00437c90 size=1
extern "C" void __cdecl FUN_00437c90(void) {}

// FUNCTION: SpinTires.exe 0x00437d20 _FUN_00437d20 size=1
extern "C" void __cdecl FUN_00437d20(void) {}

// FUNCTION: SpinTires.exe 0x00437e40 _FUN_00437e40 size=1
extern "C" void __cdecl FUN_00437e40(void) {}

// FUNCTION: SpinTires.exe 0x00437ea0 _FUN_00437ea0 size=1
extern "C" void __cdecl FUN_00437ea0(void) {}

// FUNCTION: SpinTires.exe 0x00437f50 _FUN_00437f50 size=1
extern "C" void __cdecl FUN_00437f50(void) {}

// FUNCTION: SpinTires.exe 0x00438040 _FUN_00438040 size=1
extern "C" void __cdecl FUN_00438040(void) {}

// FUNCTION: SpinTires.exe 0x004380c0 _FUN_004380c0 size=1
extern "C" void __cdecl FUN_004380c0(void) {}

// FUNCTION: SpinTires.exe 0x004380d0 _FUN_004380d0 size=1
extern "C" void __cdecl FUN_004380d0(void) {}

// FUNCTION: SpinTires.exe 0x00438140 _FUN_00438140 size=1
extern "C" void __cdecl FUN_00438140(void) {}

// FUNCTION: SpinTires.exe 0x00438210 _FUN_00438210 size=1
extern "C" void __cdecl FUN_00438210(void) {}

// FUNCTION: SpinTires.exe 0x00438290 _FUN_00438290 size=1
extern "C" void __cdecl FUN_00438290(void) {}

// FUNCTION: SpinTires.exe 0x00438300 _FUN_00438300 size=1
extern "C" void __cdecl FUN_00438300(void) {}

// FUNCTION: SpinTires.exe 0x004383c0 _FUN_004383c0 size=1
extern "C" void __cdecl FUN_004383c0(void) {}

// FUNCTION: SpinTires.exe 0x00438470 _FUN_00438470 size=1
extern "C" void __cdecl FUN_00438470(void) {}

// FUNCTION: SpinTires.exe 0x00438520 _FUN_00438520 size=1
extern "C" void __cdecl FUN_00438520(void) {}

// FUNCTION: SpinTires.exe 0x00438610 _FUN_00438610 size=1
extern "C" void __cdecl FUN_00438610(void) {}

// FUNCTION: SpinTires.exe 0x00438660 _FUN_00438660 size=1
extern "C" void __cdecl FUN_00438660(void) {}

// FUNCTION: SpinTires.exe 0x004386c0 _FUN_004386c0 size=1
extern "C" void __cdecl FUN_004386c0(void) {}

// FUNCTION: SpinTires.exe 0x00438770 _FUN_00438770 size=1
extern "C" void __cdecl FUN_00438770(void) {}

// FUNCTION: SpinTires.exe 0x00438820 _FUN_00438820 size=1
extern "C" void __cdecl FUN_00438820(void) {}

// FUNCTION: SpinTires.exe 0x004388c0 _FUN_004388c0 size=1
extern "C" void __cdecl FUN_004388c0(void) {}

// FUNCTION: SpinTires.exe 0x00438ae0 _FUN_00438ae0 size=1
extern "C" void __cdecl FUN_00438ae0(void) {}

// FUNCTION: SpinTires.exe 0x00438c60 _FUN_00438c60 size=1
extern "C" void __cdecl FUN_00438c60(void) {}

// FUNCTION: SpinTires.exe 0x00438ca0 _FUN_00438ca0 size=1
extern "C" void __cdecl FUN_00438ca0(void) {}

// FUNCTION: SpinTires.exe 0x00438cd0 _FUN_00438cd0 size=1
extern "C" void __cdecl FUN_00438cd0(void) {}

// FUNCTION: SpinTires.exe 0x00438d00 _FUN_00438d00 size=1
extern "C" void __cdecl FUN_00438d00(void) {}

// FUNCTION: SpinTires.exe 0x00438dc0 _FUN_00438dc0 size=1
extern "C" void __cdecl FUN_00438dc0(void) {}

// FUNCTION: SpinTires.exe 0x00439320 _FUN_00439320 size=1
extern "C" void __cdecl FUN_00439320(void) {}

// FUNCTION: SpinTires.exe 0x00439360 _FUN_00439360 size=1
extern "C" void __cdecl FUN_00439360(void) {}

// FUNCTION: SpinTires.exe 0x00439390 _FUN_00439390 size=1
extern "C" void __cdecl FUN_00439390(void) {}

// FUNCTION: SpinTires.exe 0x004393c0 _FUN_004393c0 size=1
extern "C" void __cdecl FUN_004393c0(void) {}

// FUNCTION: SpinTires.exe 0x00439430 _FUN_00439430 size=1
extern "C" void __cdecl FUN_00439430(void) {}

// FUNCTION: SpinTires.exe 0x00439460 _FUN_00439460 size=1
extern "C" void __cdecl FUN_00439460(void) {}

// FUNCTION: SpinTires.exe 0x004394c0 _FUN_004394c0 size=1
extern "C" void __cdecl FUN_004394c0(void) {}

// FUNCTION: SpinTires.exe 0x00439ea0 _FUN_00439ea0 size=1
extern "C" void __cdecl FUN_00439ea0(void) {}

// FUNCTION: SpinTires.exe 0x0043a530 _FUN_0043a530 size=1
extern "C" void __cdecl FUN_0043a530(void) {}

// FUNCTION: SpinTires.exe 0x0043a6b0 _FUN_0043a6b0 size=1
extern "C" void __cdecl FUN_0043a6b0(void) {}

// FUNCTION: SpinTires.exe 0x0043bfa0 _FUN_0043bfa0 size=1
extern "C" void __cdecl FUN_0043bfa0(void) {}

// FUNCTION: SpinTires.exe 0x0043e010 _FUN_0043e010 size=1
extern "C" void __cdecl FUN_0043e010(void) {}

// FUNCTION: SpinTires.exe 0x0043e4a0 _FUN_0043e4a0 size=1
extern "C" void __cdecl FUN_0043e4a0(void) {}

// FUNCTION: SpinTires.exe 0x0043ee00 _FUN_0043ee00 size=1
extern "C" void __cdecl FUN_0043ee00(void) {}

// FUNCTION: SpinTires.exe 0x0043f110 _FUN_0043f110 size=1
extern "C" void __cdecl FUN_0043f110(void) {}

// FUNCTION: SpinTires.exe 0x0043f200 _FUN_0043f200 size=1
extern "C" void __cdecl FUN_0043f200(void) {}

// FUNCTION: SpinTires.exe 0x0043f490 _FUN_0043f490 size=1
extern "C" void __cdecl FUN_0043f490(void) {}

// FUNCTION: SpinTires.exe 0x0043f500 _FUN_0043f500 size=1
extern "C" void __cdecl FUN_0043f500(void) {}

// FUNCTION: SpinTires.exe 0x0043f6e0 _FUN_0043f6e0 size=1
extern "C" void __cdecl FUN_0043f6e0(void) {}

// FUNCTION: SpinTires.exe 0x0043f710 _FUN_0043f710 size=1
extern "C" void __cdecl FUN_0043f710(void) {}

// FUNCTION: SpinTires.exe 0x0043f9e0 _FUN_0043f9e0 size=1
extern "C" void __cdecl FUN_0043f9e0(void) {}

// FUNCTION: SpinTires.exe 0x0043fa00 _FUN_0043fa00 size=1
extern "C" void __cdecl FUN_0043fa00(void) {}

// FUNCTION: SpinTires.exe 0x0043fd80 _FUN_0043fd80 size=1
extern "C" void __cdecl FUN_0043fd80(void) {}


// ---- constant returns (`mov eax, imm32; ret`) ----

// FUNCTION: SpinTires.exe 0x00420070 _FUN_00420070 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_00420070(void) { return 0x038e38e3u; }

// FUNCTION: SpinTires.exe 0x00420490 _FUN_00420490 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_00420490(void) { return 0x03ffffffu; }

// FUNCTION: SpinTires.exe 0x00422240 _FUN_00422240 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_00422240(void) { return 0x3fffffffu; }

// FUNCTION: SpinTires.exe 0x00422920 _FUN_00422920 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_00422920(void) { return 0x3fffffffu; }

// FUNCTION: SpinTires.exe 0x00422b50 _FUN_00422b50 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_00422b50(void) { return 0x01af286bu; }

// FUNCTION: SpinTires.exe 0x00422b60 _FUN_00422b60 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_00422b60(void) { return 0x3fffffffu; }

// FUNCTION: SpinTires.exe 0x00422b70 _FUN_00422b70 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_00422b70(void) { return 0x0aaaaaaau; }

// FUNCTION: SpinTires.exe 0x00422b80 _FUN_00422b80 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_00422b80(void) { return 0x3fffffffu; }

// FUNCTION: SpinTires.exe 0x00422b90 _FUN_00422b90 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_00422b90(void) { return 0x3fffffffu; }

// FUNCTION: SpinTires.exe 0x00422ba0 _FUN_00422ba0 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_00422ba0(void) { return 0x3fffffffu; }

// FUNCTION: SpinTires.exe 0x00422bb0 _FUN_00422bb0 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_00422bb0(void) { return 0x3fffffffu; }

// FUNCTION: SpinTires.exe 0x00422bc0 _FUN_00422bc0 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_00422bc0(void) { return 0x3fffffffu; }

// FUNCTION: SpinTires.exe 0x00422bd0 _FUN_00422bd0 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_00422bd0(void) { return 0x7fffffffu; }

// FUNCTION: SpinTires.exe 0x00422be0 _FUN_00422be0 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_00422be0(void) { return 0x3fffffffu; }

// FUNCTION: SpinTires.exe 0x00422c70 _FUN_00422c70 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_00422c70(void) { return 0x09249249u; }

// FUNCTION: SpinTires.exe 0x00423100 _FUN_00423100 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_00423100(void) { return 0x3fffffffu; }

// FUNCTION: SpinTires.exe 0x00423240 _FUN_00423240 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_00423240(void) { return 0x04924924u; }

// FUNCTION: SpinTires.exe 0x00423250 _FUN_00423250 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_00423250(void) { return 0x04ec4ec4u; }

// FUNCTION: SpinTires.exe 0x00423340 _FUN_00423340 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_00423340(void) { return 0x15555555u; }

// FUNCTION: SpinTires.exe 0x00423350 _FUN_00423350 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_00423350(void) { return 0x02222222u; }

// FUNCTION: SpinTires.exe 0x00423a00 _FUN_00423a00 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_00423a00(void) { return 0x014e5e0au; }

// FUNCTION: SpinTires.exe 0x00423a40 _FUN_00423a40 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_00423a40(void) { return 0x07ffffffu; }

// FUNCTION: SpinTires.exe 0x00423eb0 _FUN_00423eb0 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_00423eb0(void) { return 0x071c71c7u; }

// FUNCTION: SpinTires.exe 0x00423ef0 _FUN_00423ef0 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_00423ef0(void) { return 0x1fffffffu; }

// FUNCTION: SpinTires.exe 0x00424340 _FUN_00424340 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_00424340(void) { return 0x00853408u; }

// FUNCTION: SpinTires.exe 0x00424350 _FUN_00424350 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_00424350(void) { return 0x001ee9c7u; }

// FUNCTION: SpinTires.exe 0x00424360 _FUN_00424360 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_00424360(void) { return 0x001ee9c7u; }

// FUNCTION: SpinTires.exe 0x00424370 _FUN_00424370 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_00424370(void) { return 0x02e8ba2eu; }

// FUNCTION: SpinTires.exe 0x00424380 _FUN_00424380 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_00424380(void) { return 0x0028c197u; }

// FUNCTION: SpinTires.exe 0x00424390 _FUN_00424390 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_00424390(void) { return 0x04444444u; }

// FUNCTION: SpinTires.exe 0x004243a0 _FUN_004243a0 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_004243a0(void) { return 0x04ec4ec4u; }

// FUNCTION: SpinTires.exe 0x004243b0 _FUN_004243b0 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_004243b0(void) { return 0x1fffffffu; }

// FUNCTION: SpinTires.exe 0x00424450 _FUN_00424450 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_00424450(void) { return 0x09249249u; }

// FUNCTION: SpinTires.exe 0x00424460 _FUN_00424460 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_00424460(void) { return 0x1fffffffu; }

// FUNCTION: SpinTires.exe 0x004244f0 _FUN_004244f0 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_004244f0(void) { return 0x038e38e3u; }

// FUNCTION: SpinTires.exe 0x00424570 _FUN_00424570 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_00424570(void) { return 0x03ffffffu; }

// FUNCTION: SpinTires.exe 0x00425970 _FUN_00425970 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_00425970(void) { return 0x09249249u; }

// FUNCTION: SpinTires.exe 0x00425cc0 _FUN_00425cc0 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_00425cc0(void) { return 0x07ffffffu; }

// FUNCTION: SpinTires.exe 0x00425d90 _FUN_00425d90 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_00425d90(void) { return 0x1fffffffu; }

// FUNCTION: SpinTires.exe 0x0042f840 _FUN_0042f840 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_0042f840(void) { return 0x00ccf018u; }

// FUNCTION: SpinTires.exe 0x00430430 _FUN_00430430 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_00430430(void) { return 0x1fffffffu; }

// FUNCTION: SpinTires.exe 0x00430440 _FUN_00430440 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_00430440(void) { return 0x1fffffffu; }

// FUNCTION: SpinTires.exe 0x00433120 _FUN_00433120 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_00433120(void) { return 0x00ccf028u; }

// FUNCTION: SpinTires.exe 0x00434930 _FUN_00434930 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_00434930(void) { return 0x0fffffffu; }

// FUNCTION: SpinTires.exe 0x00434cb0 _FUN_00434cb0 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_00434cb0(void) { return 0x0cccccccu; }

// FUNCTION: SpinTires.exe 0x00435090 _FUN_00435090 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_00435090(void) { return 0x038e38e3u; }

// FUNCTION: SpinTires.exe 0x00435460 _FUN_00435460 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_00435460(void) { return 0x0fffffffu; }

// FUNCTION: SpinTires.exe 0x004357e0 _FUN_004357e0 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_004357e0(void) { return 0x01ffffffu; }

// FUNCTION: SpinTires.exe 0x00436070 _FUN_00436070 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_00436070(void) { return 0x1fffffffu; }

// FUNCTION: SpinTires.exe 0x00436370 _FUN_00436370 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_00436370(void) { return 0x3fffffffu; }

// FUNCTION: SpinTires.exe 0x00436cf0 _FUN_00436cf0 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_00436cf0(void) { return 0x0fffffffu; }

// FUNCTION: SpinTires.exe 0x00436d00 _FUN_00436d00 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_00436d00(void) { return 0x0cccccccu; }

// FUNCTION: SpinTires.exe 0x00436d10 _FUN_00436d10 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_00436d10(void) { return 0x038e38e3u; }

// FUNCTION: SpinTires.exe 0x00436d20 _FUN_00436d20 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_00436d20(void) { return 0x0fffffffu; }

// FUNCTION: SpinTires.exe 0x00436d30 _FUN_00436d30 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_00436d30(void) { return 0x01ffffffu; }

// FUNCTION: SpinTires.exe 0x00436d40 _FUN_00436d40 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_00436d40(void) { return 0x3fffffffu; }

// FUNCTION: SpinTires.exe 0x00436e40 _FUN_00436e40 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_00436e40(void) { return 0x1fffffffu; }

// FUNCTION: SpinTires.exe 0x00436e50 _FUN_00436e50 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_00436e50(void) { return 0x3fffffffu; }

// FUNCTION: SpinTires.exe 0x004373f0 _FUN_004373f0 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_004373f0(void) { return 0x3fffffffu; }

// FUNCTION: SpinTires.exe 0x0043c2f0 _FUN_0043c2f0 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_0043c2f0(void) { return 0x00000108u; }

// FUNCTION: SpinTires.exe 0x0043e730 _FUN_0043e730 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_0043e730(void) { return 0x00ccf03cu; }

// FUNCTION: SpinTires.exe 0x0043ea30 _FUN_0043ea30 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_0043ea30(void) { return 0x00ccf040u; }

// FUNCTION: SpinTires.exe 0x0043ea40 _FUN_0043ea40 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_0043ea40(void) { return 0x00ccf044u; }

// FUNCTION: SpinTires.exe 0x0043ea50 _FUN_0043ea50 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_0043ea50(void) { return 0x00ccf048u; }

// FUNCTION: SpinTires.exe 0x0043f210 _FUN_0043f210 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_0043f210(void) { return 0x00ccf04cu; }

// FUNCTION: SpinTires.exe 0x0043f220 _FUN_0043f220 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_0043f220(void) { return 0x00ccf050u; }

// FUNCTION: SpinTires.exe 0x0043f320 _FUN_0043f320 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_0043f320(void) { return 0x00ccf054u; }

// FUNCTION: SpinTires.exe 0x0043f520 _FUN_0043f520 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_0043f520(void) { return 0x00ccf058u; }

// FUNCTION: SpinTires.exe 0x0043f530 _FUN_0043f530 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_0043f530(void) { return 0x00ccf05cu; }

// FUNCTION: SpinTires.exe 0x0043f540 _FUN_0043f540 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_0043f540(void) { return 0x00ccf060u; }

// FUNCTION: SpinTires.exe 0x0043f550 _FUN_0043f550 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_0043f550(void) { return 0x00ccf064u; }

// FUNCTION: SpinTires.exe 0x0043f560 _FUN_0043f560 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_0043f560(void) { return 0x00ccf068u; }

// FUNCTION: SpinTires.exe 0x0043f570 _FUN_0043f570 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_0043f570(void) { return 0x00ccf06cu; }

// FUNCTION: SpinTires.exe 0x0043f580 _FUN_0043f580 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_0043f580(void) { return 0x00ccf070u; }

// FUNCTION: SpinTires.exe 0x0043f590 _FUN_0043f590 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_0043f590(void) { return 0x00ccf074u; }

// FUNCTION: SpinTires.exe 0x0043f5a0 _FUN_0043f5a0 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_0043f5a0(void) { return 0x00ccf078u; }

// FUNCTION: SpinTires.exe 0x0043f5b0 _FUN_0043f5b0 size=6
extern "C" __declspec(noinline) unsigned int __cdecl FUN_0043f5b0(void) { return 0x00ccf07cu; }

// =========================================================================
// Returning helpers: two-dword struct return and global getters.
// =========================================================================

// FUNCTION: SpinTires.exe 0x0042f880 ?get@PairHolder@exe_b@@QAE_KXZ size=6
unsigned __int64 exe_b::PairHolder::get() {
    return m_v;
}

// FUNCTION: SpinTires.exe 0x004341c0 _FUN_004341c0 size=6
// RELOC: 0x01 DIR32 _g_ExeHeadDE3C
extern "C" exe_b::NodeG11* __cdecl FUN_004341c0(void) {
    return g_ExeHeadDE3C;
}

// FUNCTION: SpinTires.exe 0x00432840 _FUN_00432840 size=6
// RELOC: 0x01 DIR32 _g_ExeDE40
extern "C" u8* __cdecl FUN_00432840(void) {
    return g_ExeDE40;
}

// =========================================================================
// Second-pass coverage: standard-ABI wrappers around constant-return getters
// and IAT tail-jump thunks.
// =========================================================================

// FUNCTION: SpinTires.exe 0x0043c3d0 _FUN_0043c3d0 size=8
extern "C" void* __cdecl FUN_0043c3d0(void) {
    return *(void**)FUN_0043e730();
}

// FUNCTION: SpinTires.exe 0x0043d2a0 _FUN_0043d2a0 size=8
extern "C" void* __cdecl FUN_0043d2a0(void) {
    return *(void**)FUN_0043f570();
}

// FUNCTION: SpinTires.exe 0x0043d0a0 _FUN_0043d0a0 size=15
extern "C" bool __cdecl FUN_0043d0a0(void) {
    return *(void**)FUN_0043f520() != 0;
}

// Import thunk for MSVCP90 std::string::~basic_string (ECX = this).
namespace std {
template<class E> struct char_traits { typedef char char_type; };
template<class T> class allocator { typedef T value_type; };
template<class E, class T, class A> class basic_string {
public:
    __declspec(dllimport) ~basic_string();
};
}

// FUNCTION: SpinTires.exe 0x0042bc80 @FUN_0042bc80@4 size=6
// RELOC: 0x2 DIR32 __imp_??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
extern "C" void __fastcall FUN_0042bc80(std::basic_string<char, std::char_traits<char>, std::allocator<char> >* s) {
    s->~basic_string();
}

// FUNCTION: SpinTires.exe 0x0043cda0 _FUN_0043cda0 size=22
extern "C" void __cdecl FUN_0043cda0(void) {
    struct SlotVtbl { void (__thiscall *Call)(void* self, int); };
    struct Slot { SlotVtbl* m_vtbl; };
    Slot* slot = *(Slot**)FUN_0043f210();
    if (slot != 0) {
        slot->m_vtbl->Call(slot, 1);
    }
}

// FUNCTION: SpinTires.exe 0x00425cd0 _FUN_00425cd0 size=10
// RELOC: 0x6 REL32 @FUN_004291b0@4
extern "C" void __fastcall FUN_004291b0(unsigned int n);
extern "C" void __cdecl FUN_00425cd0(void) { FUN_004291b0(1); }

// 94.1% near-match (45 B): referent wall on the CRT thunk call relocation.
// Target calls 0x008bab28 with reloc `MSVCR90.DLL::memset`, while single-TU
// C++ emits `_FUN_008bab28`; no standard C++ declaration reproduces the IAT
// thunk's COFF symbol name. All 45 instruction bytes agree.
// FUNCTION: SpinTires.exe 0x00439d40 _FUN_00439d40@4 size=45
extern "C" void* __cdecl FUN_008bab28(void* dst, int val, unsigned int n);
extern "C" void __stdcall FUN_00439d40(void* dst) {
    unsigned char local[0x30];
    FUN_008bab28(local, 0, 0x30);
    memcpy((unsigned char*)dst + 8, local, 0x30);
}

// 58.5% near-match (54 B): register/schedule wall. Target opens the three
// guarded zero stores with `test eax,eax; movl $0,(%eax)`; MSVC CSEs the zero
// into EDX (`xorl %edx,%edx; cmpl %edx,%eax; movl %edx,(%eax)`) and reverses
// the +0x28/+0x29 byte stores. First differing instruction: `xorl %edx,%edx`
// vs `testl %eax,%eax` at offset 0x0a.
// FUNCTION: SpinTires.exe 0x00423640 _FUN_00423640 size=54
// RELOC: 0x6 REL32 @FUN_004290d0@4
extern "C" void* __fastcall FUN_004290d0(unsigned int n);
extern "C" void __cdecl FUN_00423640(void) {
    unsigned int* p = (unsigned int*)FUN_004290d0(1);
    if (p) p[0] = 0;
    unsigned int* q = p + 1;
    if (q) *q = 0;
    unsigned int* r = p + 2;
    if (r) *r = 0;
    *(unsigned char*)((char*)p + 0x28) = 1;
    *(unsigned char*)((char*)p + 0x29) = 0;
}

// FUNCTION: SpinTires.exe 0x00423680 _FUN_00423680@4 size=48
// RELOC: 0x6 REL32 @FUN_00404710@4
// RELOC: 0x10 DIR32 _g_ExeB_00CCD470
// RELOC: 0x15 DIR32 _g_ExeB_00CCD470
// RELOC: 0x1a DIR32 _g_ExeB_00CCD470
// RELOC: 0x24 DIR32 _g_ExeB_00CCD470
// RELOC: 0x29 DIR32 _g_ExeB_00CCD470
extern "C" void* __fastcall FUN_00404710(unsigned int n);
extern "C" void** __stdcall FUN_00423680(void* unused) {
    void* p = FUN_00404710(1);
    if (p) {
        *(void**)p = &g_ExeB_00CCD470;
    } else {
        p = 0;
    }
    g_ExeB_00CCD470 = p;
    return &g_ExeB_00CCD470;
}

// FUNCTION: SpinTires.exe 0x00426740 _FUN_00426740@8 size=48
// RELOC: 0x6 REL32 @FUN_00404710@4
// RELOC: 0x10 DIR32 _g_ExeB_00CCD3F0
// RELOC: 0x15 DIR32 _g_ExeB_00CCD3F0
// RELOC: 0x1a DIR32 _g_ExeB_00CCD3F0
// RELOC: 0x24 DIR32 _g_ExeB_00CCD3F0
// RELOC: 0x29 DIR32 _g_ExeB_00CCD3F0
extern "C" void** __stdcall FUN_00426740(void* unused1, void* unused2) {
    void* p = FUN_00404710(1);
    if (p) {
        *(void**)p = &g_ExeB_00CCD3F0;
    } else {
        p = 0;
    }
    g_ExeB_00CCD3F0 = p;
    return &g_ExeB_00CCD3F0;
}

// 62.1% near-match (101 B): FP/x87 scheduling wall. Target keeps 0.0 in st0
// across both range checks (`fldz; fcoms (%ecx)` at 0x00), while /fp:precise
// opens with `flds (%ecx); fldz; fcom st(1); fstp st(1)`. The unsigned-int to
// float conversions (`fildl; test; jge; fadds 2^32`) and all branch targets
// agree; first differing instruction is `flds (%ecx)` vs `fldz` at 0x01.
// FUNCTION: SpinTires.exe 0x0042fd50 @FUN_0042fd50@4 size=101
// RELOC: 0x0d DIR32 _g_ExeB_00CCC560
// RELOC: 0x15 DIR32 _g_ExeB_00CCC560
// RELOC: 0x1f DIR32 __real@4f800000
// RELOC: 0x3b DIR32 _g_ExeB_00CCC564
// RELOC: 0x41 DIR32 _g_ExeB_00CCC564
// RELOC: 0x4b DIR32 __real@4f800000
extern "C" int __fastcall FUN_0042fd50(const float* p) {
    const float zero = 0.0f;
    float a = (float)g_ExeB_00CCC560;
    if (zero < p[0] && p[0] < a && zero < p[1]) {
        float b = (float)g_ExeB_00CCC564;
        return p[1] < b;
    }
    return false;
}

// ---------------------------------------------------------------------------
// Documented blocker (second pass): standard-ABI wrappers that spill a zeroed
// byte local with `push ecx; movb $0,(%esp); movl (%esp),%eax` (e.g.
// 0x00426f00, 0x00439660, 0x00439680). The store-less stack-slot spill is the
// same /GL backend artifact as the 7-byte ECX high-byte family below: clean
// C++ folds the local to an immediate `push $0` (35.3% for 0x00426f00, first
// differing instruction `pushl $0x0` vs `pushl %ecx`). Left unclaimed.
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Documented blocker: the 71 x 7-byte `push ecx; mov al,[esp+3]; pop ecx; ret`
// family (e.g. 0x00429530, 0x0042a4f0, 0x00431510, 0x00438220). ECX is a
// standard input register, but the target reads the high byte of the input
// through the pushed slot without storing it (`push ecx` itself is the spill).
// Every C++ spelling tried (union/byte view of the parameter, struct-by-value,
// bitfield, local copy then &local[3], by-value/const-ref pointer views) either
// folds to `mov eax,ecx; shr eax,0x18` or adds `mov [esp],ecx` (60.0%, one
// extra instruction). The store-less spill is a backend artifact that source
// cannot control, so the family is left unclaimed.
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Wave 28: standalone exact-twin harvest (byte-identical to already-MATCHed
// template bodies elsewhere in SpinTires.exe).
// ---------------------------------------------------------------------------

extern "C" __declspec(dllimport) int __cdecl memmove_s(void* dst, unsigned dstSize,
                                                       const void* src, unsigned srcSize);

// FUNCTION: SpinTires.exe 0x00426c90 @FUN_00426c90@24 size=49
extern "C" void* __fastcall FUN_00426c90(void*, void* dst, int, void* src, int, int end) {
    int n = (end - (int)src) >> 2;
    unsigned size = n * 4;
    void* r = (char*)dst + size;
    if ((unsigned)n > 0) {
        memmove_s(dst, size, src, size);
    }
    return r;
}

// FUNCTION: SpinTires.exe 0x0042e840 _FUN_0042e840 size=3
extern "C" s32 __cdecl FUN_0042e840(void) { return 0; }

// FUNCTION: SpinTires.exe 0x0042e850 _FUN_0042e850 size=3
extern "C" s32 __cdecl FUN_0042e850(void) { return 0; }

// FUNCTION: SpinTires.exe 0x0042f5d0 _FUN_0042f5d0 size=3
extern "C" bool FUN_0042f5d0(void) { return true; }

// FUNCTION: SpinTires.exe 0x0042fc10 @FUN_0042fc10@4 size=3
extern "C" void* __fastcall FUN_0042fc10(void* self) { return self; }

// FUNCTION: SpinTires.exe 0x00431d40 @FUN_00431d40@4 size=3
extern "C" void* __fastcall FUN_00431d40(void* self) { return self; }

// FUNCTION: SpinTires.exe 0x004399a0 @FUN_004399a0@4 size=3
extern "C" void* __fastcall FUN_004399a0(void* self) { return self; }

namespace exe_b {
struct SProxyOff28 {
    u8 m_pad[0x0c];
    void* m_base;                        // +0x0c
    void (__thiscall* m_fn)(void* self); // +0x10
    int m_off;                           // +0x14
    void call(int a, int b, int c, int d);
};
DECOMP_OFFSET_ASSERT(SProxyOff28, m_base, 0x0c);
DECOMP_OFFSET_ASSERT(SProxyOff28, m_fn, 0x10);
DECOMP_OFFSET_ASSERT(SProxyOff28, m_off, 0x14);

// FUNCTION: SpinTires.exe 0x0043c2d0 ?call@SProxyOff28@exe_b@@QAEXHHHH@Z size=21
void SProxyOff28::call(int a, int b, int c, int d) {
    ((void (__thiscall*)(void*, int))m_fn)((char*)m_base + m_off, a);
}
} // namespace exe_b
// ---------------------------------------------------------------------------
// Wave 28: fastcall allocator dispatch twins (same body as FUN_004a3670;
// each site tail-jumps to its own fastcall handler).
// ---------------------------------------------------------------------------
extern "C" void __cdecl FUN_00593fa0(void*);
extern "C" void __fastcall FUN_00428ac0(u32);
// FUNCTION: SpinTires.exe 0x00420030 @FUN_00420030@4 size=20
// RELOC: 0x10 REL32 @FUN_00428ac0@4
extern "C" void __fastcall FUN_00420030(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_00428ac0(n);
}

extern "C" void __fastcall FUN_00428bf0(u32);
// FUNCTION: SpinTires.exe 0x00420450 @FUN_00420450@4 size=20
// RELOC: 0x10 REL32 @FUN_00428bf0@4
extern "C" void __fastcall FUN_00420450(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_00428bf0(n);
}

extern "C" void __fastcall FUN_00428d40(u32);
// FUNCTION: SpinTires.exe 0x00420920 @FUN_00420920@4 size=20
// RELOC: 0x10 REL32 @FUN_00428d40@4
extern "C" void __fastcall FUN_00420920(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_00428d40(n);
}

extern "C" void __fastcall FUN_00437a50(u32);
// FUNCTION: SpinTires.exe 0x00434c50 @FUN_00434c50@4 size=20
// RELOC: 0x10 REL32 @FUN_00437a50@4
extern "C" void __fastcall FUN_00434c50(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_00437a50(n);
}

extern "C" void __fastcall FUN_00437b30(u32);
// FUNCTION: SpinTires.exe 0x00435030 @FUN_00435030@4 size=20
// RELOC: 0x10 REL32 @FUN_00437b30@4
extern "C" void __fastcall FUN_00435030(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_00437b30(n);
}

extern "C" void __fastcall FUN_00437c30(u32);
// FUNCTION: SpinTires.exe 0x00435400 @FUN_00435400@4 size=20
// RELOC: 0x10 REL32 @FUN_00437c30@4
extern "C" void __fastcall FUN_00435400(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_00437c30(n);
}

extern "C" void __fastcall FUN_00437d30(u32);
// FUNCTION: SpinTires.exe 0x00435790 @FUN_00435790@4 size=20
// RELOC: 0x10 REL32 @FUN_00437d30@4
extern "C" void __fastcall FUN_00435790(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_00437d30(n);
}

extern "C" void __fastcall FUN_00437e50(u32);
// FUNCTION: SpinTires.exe 0x00435ba0 @FUN_00435ba0@4 size=20
// RELOC: 0x10 REL32 @FUN_00437e50@4
extern "C" void __fastcall FUN_00435ba0(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_00437e50(n);
}

extern "C" void __fastcall FUN_00437f60(u32);
// FUNCTION: SpinTires.exe 0x00436320 @FUN_00436320@4 size=20
// RELOC: 0x10 REL32 @FUN_00437f60@4
extern "C" void __fastcall FUN_00436320(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_00437f60(n);
}

extern "C" void __fastcall FUN_00438050(u32);
// FUNCTION: SpinTires.exe 0x00436610 @FUN_00436610@4 size=20
// RELOC: 0x10 REL32 @FUN_00438050@4
extern "C" void __fastcall FUN_00436610(u32 n) {
    if (n <= 0) {
        FUN_00593fa0(0);
        return;
    }
    FUN_00438050(n);
}

// ---------------------------------------------------------------------------
// Wave 28: global-buffer cleanup twins (same body as _FUN_00be8930 family in
// exe_bl; each site releases its group through operator delete).
// ---------------------------------------------------------------------------
extern "C" void* g_ExeI20Base;  // SpinTires.exe 0x00ccddc4
extern "C" void* g_ExeI72Base;  // SpinTires.exe 0x00ccdddc
extern "C" void* g_ExeI16Base;  // SpinTires.exe 0x00ccddf4

// FUNCTION: SpinTires.exe 0x00432000 _FUN_00432000 size=61
// RELOC: 0x1 DIR32 _g_ExeI20A
// RELOC: 0xb REL32 ??3@YAXPAX@Z
// RELOC: 0x13 DIR32 _g_ExeI20Base
// RELOC: 0x1a DIR32 _g_ExeI20A
// RELOC: 0x24 DIR32 _g_ExeI20B
// RELOC: 0x2e DIR32 _g_ExeI20C
// RELOC: 0x37 REL32 ??3@YAXPAX@Z
extern "C" void FUN_00432000() {
    if (g_ExeI20A != 0) {
        operator delete(g_ExeI20A);
    }
    g_ExeI20A = 0;
    g_ExeI20B = 0;
    g_ExeI20C = 0;
    operator delete(g_ExeI20Base);
}

// FUNCTION: SpinTires.exe 0x00432210 _FUN_00432210 size=61
// RELOC: 0x1 DIR32 _g_ExeI72A
// RELOC: 0xb REL32 ??3@YAXPAX@Z
// RELOC: 0x13 DIR32 _g_ExeI72Base
// RELOC: 0x1a DIR32 _g_ExeI72A
// RELOC: 0x24 DIR32 _g_ExeI72B
// RELOC: 0x2e DIR32 _g_ExeI72C
// RELOC: 0x37 REL32 ??3@YAXPAX@Z
extern "C" void FUN_00432210() {
    if (g_ExeI72A != 0) {
        operator delete(g_ExeI72A);
    }
    g_ExeI72A = 0;
    g_ExeI72B = 0;
    g_ExeI72C = 0;
    operator delete(g_ExeI72Base);
}

// FUNCTION: SpinTires.exe 0x00432420 _FUN_00432420 size=61
// RELOC: 0x1 DIR32 _g_ExeI16A
// RELOC: 0xb REL32 ??3@YAXPAX@Z
// RELOC: 0x13 DIR32 _g_ExeI16Base
// RELOC: 0x1a DIR32 _g_ExeI16A
// RELOC: 0x24 DIR32 _g_ExeI16B
// RELOC: 0x2e DIR32 _g_ExeI16C
// RELOC: 0x37 REL32 ??3@YAXPAX@Z
extern "C" void FUN_00432420() {
    if (g_ExeI16A != 0) {
        operator delete(g_ExeI16A);
    }
    g_ExeI16A = 0;
    g_ExeI16B = 0;
    g_ExeI16C = 0;
    operator delete(g_ExeI16Base);
}
// ---------------------------------------------------------------------------
// Wave 28: fastcall self-forwarder and cdecl-to-fastcall leaf twins.
// ---------------------------------------------------------------------------
extern "C" void* __fastcall FUN_00425ec0(void*);
// FUNCTION: SpinTires.exe 0x00424770 @FUN_00424770@4 size=12
// RELOC: 0x4 REL32 @FUN_00425ec0@4
extern "C" void* __fastcall FUN_00424770(void* self) {
    FUN_00425ec0(self);
    return self;
}

extern "C" void* __fastcall FUN_00425f10(void*);
// FUNCTION: SpinTires.exe 0x00424870 @FUN_00424870@4 size=12
// RELOC: 0x4 REL32 @FUN_00425f10@4
extern "C" void* __fastcall FUN_00424870(void* self) {
    FUN_00425f10(self);
    return self;
}

extern "C" void* __fastcall FUN_00425fc0(void*);
// FUNCTION: SpinTires.exe 0x00424af0 @FUN_00424af0@4 size=12
// RELOC: 0x4 REL32 @FUN_00425fc0@4
extern "C" void* __fastcall FUN_00424af0(void* self) {
    FUN_00425fc0(self);
    return self;
}

extern "C" void* __fastcall FUN_00426370(void*);
// FUNCTION: SpinTires.exe 0x004250d0 @FUN_004250d0@4 size=12
// RELOC: 0x4 REL32 @FUN_00426370@4
extern "C" void* __fastcall FUN_004250d0(void* self) {
    FUN_00426370(self);
    return self;
}

extern "C" void* __fastcall FUN_00437470(void*);
// FUNCTION: SpinTires.exe 0x00436fc0 @FUN_00436fc0@4 size=12
// RELOC: 0x4 REL32 @FUN_00437470@4
extern "C" void* __fastcall FUN_00436fc0(void* self) {
    FUN_00437470(self);
    return self;
}

extern "C" void* __fastcall FUN_004374c0(void*);
// FUNCTION: SpinTires.exe 0x00437020 @FUN_00437020@4 size=12
// RELOC: 0x4 REL32 @FUN_004374c0@4
extern "C" void* __fastcall FUN_00437020(void* self) {
    FUN_004374c0(self);
    return self;
}

extern "C" int __fastcall FUN_00428e20(int);
// FUNCTION: SpinTires.exe 0x00422930 _FUN_00422930 size=10
// RELOC: 0x6 REL32 @FUN_00428e20@4
extern "C" int __cdecl FUN_00422930() { return FUN_00428e20(1); }

extern "C" int __fastcall FUN_00429060(int);
// FUNCTION: SpinTires.exe 0x00425980 _FUN_00425980 size=10
// RELOC: 0x6 REL32 @FUN_00429060@4
extern "C" int __cdecl FUN_00425980() { return FUN_00429060(1); }

extern "C" int __fastcall FUN_00429220(int);
// FUNCTION: SpinTires.exe 0x00425da0 _FUN_00425da0 size=10
// RELOC: 0x6 REL32 @FUN_00429220@4
extern "C" int __cdecl FUN_00425da0() { return FUN_00429220(1); }

extern "C" int __fastcall FUN_004380e0(int);
// FUNCTION: SpinTires.exe 0x00437400 _FUN_00437400 size=10
// RELOC: 0x6 REL32 @FUN_004380e0@4
extern "C" int __cdecl FUN_00437400() { return FUN_004380e0(1); }

// FUNCTION: SpinTires.exe 0x00425ad0 _FUN_00425ad0@4 size=48
// RELOC: 0x6 REL32 @FUN_00404710@4
// RELOC: 0x10 DIR32 _g_ExeB_00CCD470
// RELOC: 0x15 DIR32 _g_ExeB_00CCD470
// RELOC: 0x1a DIR32 _g_ExeB_00CCD470
// RELOC: 0x24 DIR32 _g_ExeB_00CCD470
// RELOC: 0x29 DIR32 _g_ExeB_00CCD470
extern "C" void** __stdcall FUN_00425ad0(void* unused) {
    void* p = FUN_00404710(1);
    if (p) {
        *(void**)p = &g_ExeB_00CCD470;
    } else {
        p = 0;
    }
    g_ExeB_00CCD470 = p;
    return &g_ExeB_00CCD470;
}

// FUNCTION: SpinTires.exe 0x00430d40 _FUN_00430d40 size=29
// RELOC: 0xd REL32 __CIsqrt
extern "C" float __cdecl FUN_00430d40(float x) {
    __declspec(align(8)) double d = (double)x;
    return (float)sqrt(d);
}

// === WAVE 30 BEGIN ===
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern "C" void __cdecl FUN_00597460(void* alloc, void* cont, int size);
extern "C" __declspec(dllimport) int __cdecl memmove_s(void* dst, unsigned dstSize, const void* src, unsigned srcSize);
// Wave 30 shared type/referent support (copied from the verified exe_a / exe_b strata).
extern "C" {
extern unsigned long g_TlsIdx_00CBA834;
extern u32 g_exe_00c9d034;
}
namespace w30_support {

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
struct TlsVtbl4 {
    void* m_pad0;
    u8* (__stdcall *slot1)(u32 p);
};
DECOMP_OFFSET_ASSERT(TlsVtbl4, slot1, 4);
struct TlsHolder4 { TlsVtbl4* m_vt; };
struct TlsBlock4 { u8 m_pad00[0x2c]; TlsHolder4* m_holder; };
DECOMP_OFFSET_ASSERT(TlsBlock4, m_holder, 0x2c);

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

template <u32 Scale>
inline void ReleaseGlob(GlobVec28* v) {
    v->m_count = 0;
    u32 cap = v->m_cap;
    if ((cap & 0x80000000u) == 0) {
        ((GlobalAlloc28*)&g_exe_00c9d034)->Free(v->m_first, (cap & 0x3fffffffu) * Scale);
    }
    v->m_first = 0;
    v->m_cap = 0x80000000u;
}

} // namespace w30_support
using namespace w30_support;


// Wave 30 second-stratum allocator / table types.
extern "C" char g_w30_alloc_c9d034[];
extern "C" unsigned long g_w30_tls_cba834[];

struct W30_WAlloc2 {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4(void* p, int bytes);
};
struct W30_WCont {
    void* m_data;    // +0x00
    int m_count;     // +0x04
    int m_flags;     // +0x08
};
DECOMP_OFFSET_ASSERT(W30_WCont, m_count, 0x04);
DECOMP_OFFSET_ASSERT(W30_WCont, m_flags, 0x08);
inline void W30_ReleaseWCont(W30_WCont* self, u32 scale) {
    self->m_count = 0;
    if (!(self->m_flags & 0x80000000)) {
        ((W30_WAlloc2*)g_w30_alloc_c9d034)->m4(self->m_data, (self->m_flags & 0x3fffffff) * (int)scale);
    }
    self->m_data = 0;
    self->m_flags = 0x80000000;
}

struct W30_SBufAlloc {
    virtual void Pad0(); virtual void Pad1(); virtual void Pad2();
    virtual void* Alloc(int* bytes);         // +0x0c
    virtual void Free(void* ptr, u32 bytes); // +0x10
};
inline void W30_ReleaseSBuf(void* ptr, int unused, u32* size, u32 scale) {
    unused = 0;
    if ((*size & 0x80000000u) == 0) {
        ((W30_SBufAlloc*)g_w30_alloc_c9d034)->Free(ptr, (*size & 0x3fffffffu) * scale);
    }
    ptr = 0;
    *size = 0x80000000u;
}

struct W30_Alloc2 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(void* p, u32 size);
    virtual void Slot3();
    virtual void Deallocate(void* p, u32 size);
};
inline void W30_ReleaseRelVec(u32*& first, u32& count, u32& cap, u32 elem) {
    count = 0;
    u32 c = cap;
    if ((c & 0x80000000u) == 0) {
        ((W30_Alloc2*)g_w30_alloc_c9d034)->Deallocate(first, (c & 0x3fffffffu) * elem);
    }
    first = 0;
    cap = 0x80000000u;
}

struct W30_DeallocVtblThis {
    void* m_slot0; void* m_slot1; void* m_slot2; void* m_slot3;
    void (__thiscall* m_dealloc)(void* self, void* p, u32 bytes); // +0x10
};
inline void W30_ReleaseTaggedBuf(void*& data, int& size, u32& cap, void* alloc, u32 scale) {
    u32 c = cap;
    size = 0;
    if ((c & 0x80000000u) == 0) {
        W30_DeallocVtblThis* vt = *(W30_DeallocVtblThis**)alloc;
        vt->m_dealloc(alloc, data, (c & 0x3fffffffu) * scale);
    }
    data = 0;
    cap = 0x80000000u;
}

struct W30_ZeroArg { u32 x; };
struct W30_ReleaseTail { void Method(); };
namespace exe_q { struct TlsAllocHelper { void Alloc(void* p, u32 n); }; }
struct W30_ResAlloc {
    virtual void P0() {} virtual void P1() {} virtual void P2() {}
    virtual u32 Reserve(int* bytes) = 0; // +0x0c
};
struct W30_SResReq { u32 m_count; };
template<int Tag> struct W30_SReserve : W30_ResAlloc {
    u32 F(W30_SResReq* req) {
        int bytes = req->m_count * 4;
        u32 ret = Reserve(&bytes);
        req->m_count = bytes / 4;
        return ret;
    }
};

struct W30_VtFwd {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void slot(s32 a, s32 b);
};
template<int Scale>
struct W30_ScaleFwd {
    void Forward(s32 a, s32 b) { ((W30_VtFwd*)this)->slot(a, b * Scale); }
};

struct W30_DispInner;
struct W30_Dispatch28 {
    W30_DispInner* m_p;
    void* m_pad[2];
    void Dispatch(int a, int b);
};
struct W30_DispInner {
    void* m_pad[4];
    void (__thiscall* m_fn)(void*, int, int);
};
DECOMP_OFFSET_ASSERT(W30_DispInner, m_fn, 0x10);

struct W30_Disp4506a0 {
    u8 m_pad00[0x0C];
    void* m_obj; // +0x0C
    void* m_fn;  // +0x10
    void invoke(int a, int b, int c, int d);
};
DECOMP_OFFSET_ASSERT(W30_Disp4506a0, m_obj, 0x0C);
DECOMP_OFFSET_ASSERT(W30_Disp4506a0, m_fn, 0x10);

struct W30_AoSwap3 {
    s32 m_0, m_4, m_8;
    void Swap(W30_AoSwap3* other);
};
struct W30_Rec8 { int m_key; int m_value; };
struct W30_KeyList {
    W30_Rec8* m_data; // +0x00
    int m_pad04;
    int m_limit;      // +0x08
    int Next(int index) const;
};
DECOMP_OFFSET_ASSERT(W30_KeyList, m_limit, 0x08);

struct W30_TlsAlloc2 {
    u8 m_pad[8];
    u32 m_limit;  // +0x08
    u32 m_cur;    // +0x0C
    u8 m_pad2[4];
    u32 m_14;     // +0x14
};
DECOMP_OFFSET_ASSERT(W30_TlsAlloc2, m_limit, 0x08);
DECOMP_OFFSET_ASSERT(W30_TlsAlloc2, m_cur, 0x0C);
DECOMP_OFFSET_ASSERT(W30_TlsAlloc2, m_14, 0x14);


extern "C" int __cdecl FUN_005973d0(void*, void*, u32, u32);
template <u32 Unit>
inline int EnsureImpl(u32* cap, void* self, void* alloc, int n) {
    int c = (int)(*cap & 0x3fffffffu);
    if (c < n) {
        return FUN_005973d0(alloc, self, n, Unit);
    }
    return 0;
}
template <u32 Unit>
inline int EnsureDoubledImpl(u32* cap, void* self, void* alloc, int n) {
    int c = (int)(*cap & 0x3fffffffu);
    if (c < n) {
        int next = c * 2;
        if (n >= next) next = n;
        return FUN_005973d0(alloc, self, next, Unit);
    }
    return 0;
}


struct W30_AfAllocObj;
struct W30_AfAllocVtbl {
    u8 m_pad[0x10];
    void (W30_AfAllocObj::*m_dealloc)(void*, u32); // +0x10
};
DECOMP_OFFSET_ASSERT(W30_AfAllocVtbl, m_dealloc, 0x10);
struct W30_AfAllocObj {
    W30_AfAllocVtbl* m_vt;
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void Dealloc(void*, u32);
};
inline void W30_AfDealloc(void* p, u32 sz) {
    void (W30_AfAllocObj::*fn)(void*, u32) = ((W30_AfAllocVtbl*)*(void**)&g_exe_00c9d034)->m_dealloc;
    (((W30_AfAllocObj*)&g_exe_00c9d034)->*fn)(p, sz);
}
struct W30_AfTlsArena {
    u8 m_pad00[8];
    u32 m_limit; // +0x08
    u32 m_cur;   // +0x0c
    u32 m_end;   // +0x10
    u32 m_guard; // +0x14
};
DECOMP_OFFSET_ASSERT(W30_AfTlsArena, m_limit, 8);
DECOMP_OFFSET_ASSERT(W30_AfTlsArena, m_cur, 0x0c);
DECOMP_OFFSET_ASSERT(W30_AfTlsArena, m_guard, 0x14);

extern "C" char g_w30_alloc_c9d02c[];

// ---------------------------------------------------------------------------
// Wave 30 systematic twin harvest (verified 100% MATCH shape templates).
// ---------------------------------------------------------------------------
extern "C" __declspec(noinline) unsigned int __cdecl FUN_004136d0(void) { return 0x00ccefe8u; }
extern "C" __declspec(noinline) unsigned int __cdecl FUN_00414c10(void) { return 0x00ccf008u; }
extern "C" __declspec(noinline) unsigned int __cdecl FUN_00414c20(void) { return 0x00ccf00cu; }
extern "C" __declspec(noinline) unsigned int __cdecl FUN_00440210(void) { return 0x00ccf080u; }

struct ExeStrD_00427f20 {
    u8 m_pad[12];
    std::basic_string<char, std::char_traits<char>, std::allocator<char> > m_base;
    ~ExeStrD_00427f20();
};
DECOMP_OFFSET_ASSERT(ExeStrD_00427f20, m_base, 12);
// FUNCTION: SpinTires.exe 0x00427f20 ??1ExeStrD_00427f20@@QAE@XZ size=9
ExeStrD_00427f20::~ExeStrD_00427f20() {}

struct ExeStrD_00429390 {
    u8 m_pad[12];
    std::basic_string<char, std::char_traits<char>, std::allocator<char> > m_base;
    ~ExeStrD_00429390();
};
DECOMP_OFFSET_ASSERT(ExeStrD_00429390, m_base, 12);
// FUNCTION: SpinTires.exe 0x00429390 ??1ExeStrD_00429390@@QAE@XZ size=9
ExeStrD_00429390::~ExeStrD_00429390() {}

// FUNCTION: SpinTires.exe 0x004293c0 @FUN_004293c0@4 size=6
// RELOC: 0x2 DIR32 __imp_??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
extern "C" void __fastcall FUN_004293c0(std::basic_string<char, std::char_traits<char>, std::allocator<char> >* s) {
    s->~basic_string();
}

extern "C" void __cdecl FUN_0042d520();
// FUNCTION: SpinTires.exe 0x0042bda0 _FUN_0042bda0 size=5
// RELOC: 0x1 REL32 _FUN_0042d520
extern "C" void FUN_0042bda0(void) { FUN_0042d520(); }

extern "C" void __cdecl FUN_0042d5f0();
// FUNCTION: SpinTires.exe 0x0042be10 _FUN_0042be10 size=5
// RELOC: 0x1 REL32 _FUN_0042d5f0
extern "C" void FUN_0042be10(void) { FUN_0042d5f0(); }

// FUNCTION: SpinTires.exe 0x0042d400 @FUN_0042d400@4 size=6
// RELOC: 0x2 DIR32 __imp_??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
extern "C" void __fastcall FUN_0042d400(std::basic_string<char, std::char_traits<char>, std::allocator<char> >* s) {
    s->~basic_string();
}

// FUNCTION: SpinTires.exe 0x0042d9b0 @FUN_0042d9b0@4 size=6
// RELOC: 0x2 DIR32 __imp_??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
extern "C" void __fastcall FUN_0042d9b0(std::basic_string<char, std::char_traits<char>, std::allocator<char> >* s) {
    s->~basic_string();
}

extern "C" void __cdecl FUN_0042f600();
// FUNCTION: SpinTires.exe 0x0042f4c0 _FUN_0042f4c0 size=5
// RELOC: 0x1 REL32 _FUN_0042f600
extern "C" void FUN_0042f4c0(void) { FUN_0042f600(); }

extern "C" void __cdecl FUN_0042f600();
// FUNCTION: SpinTires.exe 0x0042f5c0 _FUN_0042f5c0 size=5
// RELOC: 0x1 REL32 _FUN_0042f600
extern "C" void FUN_0042f5c0(void) { FUN_0042f600(); }

// FUNCTION: SpinTires.exe 0x0042f8e0 ?sqrtA_0042f8e0@@YAMM@Z size=18
// RELOC: 0x5 REL32 _CIsqrt
float __cdecl sqrtA_0042f8e0(float x) { return sqrt(x); }

// FUNCTION: SpinTires.exe 0x004314d0 @FUN_004314d0@4 size=6
// RELOC: 0x2 DIR32 __imp_??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
extern "C" void __fastcall FUN_004314d0(std::basic_string<char, std::char_traits<char>, std::allocator<char> >* s) {
    s->~basic_string();
}

// FUNCTION: SpinTires.exe 0x004314e0 @FUN_004314e0@4 size=6
// RELOC: 0x2 DIR32 __imp_??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
extern "C" void __fastcall FUN_004314e0(std::basic_string<char, std::char_traits<char>, std::allocator<char> >* s) {
    s->~basic_string();
}

struct CtorStd_00431c40 { void* __thiscall Init(u32 flags); };
extern "C" void __stdcall FUN_00b6b560(void*);
// FUNCTION: SpinTires.exe 0x00431c40 ?Init@CtorStd_00431c40@@QAEPAXI@Z size=31
// RELOC: 0x5 REL32 _FUN_00b6b560@4
void* __thiscall CtorStd_00431c40::Init(u32 flags) {
    FUN_00b6b560(this);
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

extern "C" void __cdecl FUN_0040c4f0();
// FUNCTION: SpinTires.exe 0x00431cc0 _FUN_00431cc0 size=5
// RELOC: 0x1 REL32 _FUN_0040c4f0
extern "C" void FUN_00431cc0(void) { FUN_0040c4f0(); }

// FUNCTION: SpinTires.exe 0x00431d30 @FUN_00431d30@4 size=6
// RELOC: 0x2 DIR32 __imp_??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
extern "C" void __fastcall FUN_00431d30(std::basic_string<char, std::char_traits<char>, std::allocator<char> >* s) {
    s->~basic_string();
}

// FUNCTION: SpinTires.exe 0x00431dd0 _FUN_00431dd0 size=8
extern "C" void* __cdecl FUN_00431dd0(void) {
    return *(void**)FUN_00433120();
}

// FUNCTION: SpinTires.exe 0x00438d50 @FUN_00438d50@4 size=6
// RELOC: 0x2 DIR32 __imp_??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
extern "C" void __fastcall FUN_00438d50(std::basic_string<char, std::char_traits<char>, std::allocator<char> >* s) {
    s->~basic_string();
}

// FUNCTION: SpinTires.exe 0x00439410 @FUN_00439410@4 size=6
// RELOC: 0x2 DIR32 __imp_??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
extern "C" void __fastcall FUN_00439410(std::basic_string<char, std::char_traits<char>, std::allocator<char> >* s) {
    s->~basic_string();
}

struct CtorFast_0043bf00 { void* __thiscall Init(u32 flags); };
extern "C" void __fastcall FUN_0043b7a0(void*);
// FUNCTION: SpinTires.exe 0x0043bf00 ?Init@CtorFast_0043bf00@@QAEPAXI@Z size=30
// RELOC: 0x4 REL32 @FUN_0043b7a0@4
void* __thiscall CtorFast_0043bf00::Init(u32 flags) {
    FUN_0043b7a0(this);
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

struct CtorStd_0043bf20 { void* __thiscall Init(u32 flags); };
extern "C" void __stdcall FUN_00b65490(void*);
// FUNCTION: SpinTires.exe 0x0043bf20 ?Init@CtorStd_0043bf20@@QAEPAXI@Z size=31
// RELOC: 0x5 REL32 _FUN_00b65490@4
void* __thiscall CtorStd_0043bf20::Init(u32 flags) {
    FUN_00b65490(this);
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

extern "C" unsigned int __cdecl FUN_004136d0();
// FUNCTION: SpinTires.exe 0x0043c300 _FUN_0043c300 size=22
extern "C" void __cdecl FUN_0043c300(void) {
    struct SlotVtbl { void (__thiscall *Call)(void* self, int); };
    struct Slot { SlotVtbl* m_vtbl; };
    Slot* slot = *(Slot**)FUN_004136d0();
    if (slot != 0) {
        slot->m_vtbl->Call(slot, 1);
    }
}

// FUNCTION: SpinTires.exe 0x0043c650 _FUN_0043c650 size=8
extern "C" void* __cdecl FUN_0043c650(void) {
    return *(void**)FUN_0043ea30();
}

// FUNCTION: SpinTires.exe 0x0043c660 _FUN_0043c660 size=8
extern "C" void* __cdecl FUN_0043c660(void) {
    return *(void**)FUN_0043ea40();
}

// FUNCTION: SpinTires.exe 0x0043c670 _FUN_0043c670 size=8
extern "C" void* __cdecl FUN_0043c670(void) {
    return *(void**)FUN_0043ea50();
}

// FUNCTION: SpinTires.exe 0x0043cd80 _FUN_0043cd80 size=15
extern "C" bool __cdecl FUN_0043cd80(void) {
    return *(void**)FUN_0043f210() != 0;
}

// FUNCTION: SpinTires.exe 0x0043cd90 _FUN_0043cd90 size=8
extern "C" void* __cdecl FUN_0043cd90(void) {
    return *(void**)FUN_0043f210();
}

// FUNCTION: SpinTires.exe 0x0043cdc0 _FUN_0043cdc0 size=15
extern "C" bool __cdecl FUN_0043cdc0(void) {
    return *(void**)FUN_0043f220() != 0;
}

// FUNCTION: SpinTires.exe 0x0043cdd0 _FUN_0043cdd0 size=8
extern "C" void* __cdecl FUN_0043cdd0(void) {
    return *(void**)FUN_0043f220();
}

// FUNCTION: SpinTires.exe 0x0043ce90 _FUN_0043ce90 size=8
extern "C" void* __cdecl FUN_0043ce90(void) {
    return *(void**)FUN_0043f320();
}

// FUNCTION: SpinTires.exe 0x0043d1a0 _FUN_0043d1a0 size=15
extern "C" bool __cdecl FUN_0043d1a0(void) {
    return *(void**)FUN_0043f530() != 0;
}

// FUNCTION: SpinTires.exe 0x0043d1b0 _FUN_0043d1b0 size=8
extern "C" void* __cdecl FUN_0043d1b0(void) {
    return *(void**)FUN_0043f530();
}

extern "C" __declspec(noinline) static unsigned int W30_Getter_0043f530(void) { return 0x00ccf05cu; }
extern "C" unsigned int __cdecl W30_Getter_0043f530();
// FUNCTION: SpinTires.exe 0x0043d1c0 _FUN_0043d1c0 size=22
// RELOC: 0x1 REL32 _FUN_0043f530
extern "C" void __cdecl FUN_0043d1c0(void) {
    struct SlotVtbl { void (__thiscall *Call)(void* self, int); };
    struct Slot { SlotVtbl* m_vtbl; };
    Slot* slot = *(Slot**)W30_Getter_0043f530();
    if (slot != 0) {
        slot->m_vtbl->Call(slot, 1);
    }
}

// FUNCTION: SpinTires.exe 0x0043d1e0 _FUN_0043d1e0 size=15
extern "C" bool __cdecl FUN_0043d1e0(void) {
    return *(void**)FUN_0043f540() != 0;
}

extern "C" __declspec(noinline) static unsigned int W30_Getter_0043f540(void) { return 0x00ccf060u; }
extern "C" unsigned int __cdecl W30_Getter_0043f540();
// FUNCTION: SpinTires.exe 0x0043d1f0 _FUN_0043d1f0 size=22
// RELOC: 0x1 REL32 _FUN_0043f540
extern "C" void __cdecl FUN_0043d1f0(void) {
    struct SlotVtbl { void (__thiscall *Call)(void* self, int); };
    struct Slot { SlotVtbl* m_vtbl; };
    Slot* slot = *(Slot**)W30_Getter_0043f540();
    if (slot != 0) {
        slot->m_vtbl->Call(slot, 1);
    }
}

// FUNCTION: SpinTires.exe 0x0043d210 _FUN_0043d210 size=15
extern "C" bool __cdecl FUN_0043d210(void) {
    return *(void**)FUN_0043f550() != 0;
}

// FUNCTION: SpinTires.exe 0x0043d220 _FUN_0043d220 size=8
extern "C" void* __cdecl FUN_0043d220(void) {
    return *(void**)FUN_0043f550();
}

extern "C" __declspec(noinline) static unsigned int W30_Getter_0043f550(void) { return 0x00ccf064u; }
extern "C" unsigned int __cdecl W30_Getter_0043f550();
// FUNCTION: SpinTires.exe 0x0043d230 _FUN_0043d230 size=22
// RELOC: 0x1 REL32 _FUN_0043f550
extern "C" void __cdecl FUN_0043d230(void) {
    struct SlotVtbl { void (__thiscall *Call)(void* self, int); };
    struct Slot { SlotVtbl* m_vtbl; };
    Slot* slot = *(Slot**)W30_Getter_0043f550();
    if (slot != 0) {
        slot->m_vtbl->Call(slot, 1);
    }
}

// FUNCTION: SpinTires.exe 0x0043d250 _FUN_0043d250 size=15
extern "C" bool __cdecl FUN_0043d250(void) {
    return *(void**)FUN_0043f560() != 0;
}

// FUNCTION: SpinTires.exe 0x0043d260 _FUN_0043d260 size=8
extern "C" void* __cdecl FUN_0043d260(void) {
    return *(void**)FUN_0043f560();
}

extern "C" __declspec(noinline) static unsigned int W30_Getter_0043f560(void) { return 0x00ccf068u; }
extern "C" unsigned int __cdecl W30_Getter_0043f560();
// FUNCTION: SpinTires.exe 0x0043d270 _FUN_0043d270 size=22
// RELOC: 0x1 REL32 _FUN_0043f560
extern "C" void __cdecl FUN_0043d270(void) {
    struct SlotVtbl { void (__thiscall *Call)(void* self, int); };
    struct Slot { SlotVtbl* m_vtbl; };
    Slot* slot = *(Slot**)W30_Getter_0043f560();
    if (slot != 0) {
        slot->m_vtbl->Call(slot, 1);
    }
}

// FUNCTION: SpinTires.exe 0x0043d290 _FUN_0043d290 size=15
extern "C" bool __cdecl FUN_0043d290(void) {
    return *(void**)FUN_0043f570() != 0;
}

extern "C" __declspec(noinline) static unsigned int W30_Getter_0043f570(void) { return 0x00ccf06cu; }
extern "C" unsigned int __cdecl W30_Getter_0043f570();
// FUNCTION: SpinTires.exe 0x0043d2b0 _FUN_0043d2b0 size=22
// RELOC: 0x1 REL32 _FUN_0043f570
extern "C" void __cdecl FUN_0043d2b0(void) {
    struct SlotVtbl { void (__thiscall *Call)(void* self, int); };
    struct Slot { SlotVtbl* m_vtbl; };
    Slot* slot = *(Slot**)W30_Getter_0043f570();
    if (slot != 0) {
        slot->m_vtbl->Call(slot, 1);
    }
}

// FUNCTION: SpinTires.exe 0x0043d2d0 _FUN_0043d2d0 size=15
extern "C" bool __cdecl FUN_0043d2d0(void) {
    return *(void**)FUN_0043f580() != 0;
}

// FUNCTION: SpinTires.exe 0x0043d2e0 _FUN_0043d2e0 size=8
extern "C" void* __cdecl FUN_0043d2e0(void) {
    return *(void**)FUN_0043f580();
}

extern "C" __declspec(noinline) static unsigned int W30_Getter_0043f580(void) { return 0x00ccf070u; }
extern "C" unsigned int __cdecl W30_Getter_0043f580();
// FUNCTION: SpinTires.exe 0x0043d2f0 _FUN_0043d2f0 size=22
// RELOC: 0x1 REL32 _FUN_0043f580
extern "C" void __cdecl FUN_0043d2f0(void) {
    struct SlotVtbl { void (__thiscall *Call)(void* self, int); };
    struct Slot { SlotVtbl* m_vtbl; };
    Slot* slot = *(Slot**)W30_Getter_0043f580();
    if (slot != 0) {
        slot->m_vtbl->Call(slot, 1);
    }
}

extern "C" unsigned int __cdecl FUN_00414c10();
// FUNCTION: SpinTires.exe 0x0043d340 _FUN_0043d340 size=22
extern "C" void __cdecl FUN_0043d340(void) {
    struct SlotVtbl { void (__thiscall *Call)(void* self, int); };
    struct Slot { SlotVtbl* m_vtbl; };
    Slot* slot = *(Slot**)FUN_00414c10();
    if (slot != 0) {
        slot->m_vtbl->Call(slot, 1);
    }
}

// FUNCTION: SpinTires.exe 0x0043d360 _FUN_0043d360 size=15
extern "C" bool __cdecl FUN_0043d360(void) {
    return *(void**)FUN_0043f590() != 0;
}

extern "C" __declspec(noinline) static unsigned int W30_Getter_0043f590(void) { return 0x00ccf074u; }
extern "C" unsigned int __cdecl W30_Getter_0043f590();
// FUNCTION: SpinTires.exe 0x0043d390 _FUN_0043d390 size=22
// RELOC: 0x1 REL32 _FUN_0043f590
extern "C" void __cdecl FUN_0043d390(void) {
    struct SlotVtbl { void (__thiscall *Call)(void* self, int); };
    struct Slot { SlotVtbl* m_vtbl; };
    Slot* slot = *(Slot**)W30_Getter_0043f590();
    if (slot != 0) {
        slot->m_vtbl->Call(slot, 1);
    }
}

extern "C" unsigned int __cdecl FUN_00414c20();
// FUNCTION: SpinTires.exe 0x0043d410 _FUN_0043d410 size=22
extern "C" void __cdecl FUN_0043d410(void) {
    struct SlotVtbl { void (__thiscall *Call)(void* self, int); };
    struct Slot { SlotVtbl* m_vtbl; };
    Slot* slot = *(Slot**)FUN_00414c20();
    if (slot != 0) {
        slot->m_vtbl->Call(slot, 1);
    }
}

extern "C" unsigned int __cdecl FUN_00440210();
// FUNCTION: SpinTires.exe 0x0043db80 _FUN_0043db80 size=15
extern "C" bool __cdecl FUN_0043db80(void) {
    return *(void**)FUN_00440210() != 0;
}

extern "C" unsigned int __cdecl FUN_00440210();
// FUNCTION: SpinTires.exe 0x0043dbb0 _FUN_0043dbb0 size=22
extern "C" void __cdecl FUN_0043dbb0(void) {
    struct SlotVtbl { void (__thiscall *Call)(void* self, int); };
    struct Slot { SlotVtbl* m_vtbl; };
    Slot* slot = *(Slot**)FUN_00440210();
    if (slot != 0) {
        slot->m_vtbl->Call(slot, 1);
    }
}

// === WAVE 30 END ===

// ===========================================================================
// Wave 39 exact-twin harvest: overflow-checked vector allocators
// (exe_w38::AllocChecked<Stride, Tag>::Alloc from exe/exe_w38_misc.h).
// ===========================================================================
#include "exe/exe_w38_misc.h"

// FUNCTION: SpinTires.exe 0x00426f50 ?Alloc@?$AllocChecked@$0M@$0DPA@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<12, 1008>;
// FUNCTION: SpinTires.exe 0x00427400 ?Alloc@?$AllocChecked@$0JI@$0DPB@@exe_w38@@SIPAXI@Z size=81
template struct exe_w38::AllocChecked<152, 1009>;
// FUNCTION: SpinTires.exe 0x00427500 ?Alloc@?$AllocChecked@$03$0DPC@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 1010>;
// FUNCTION: SpinTires.exe 0x00427560 ?Alloc@?$AllocChecked@$0BI@$0DPD@@exe_w38@@SIPAXI@Z size=82
template struct exe_w38::AllocChecked<24, 1011>;
// FUNCTION: SpinTires.exe 0x004275e0 ?Alloc@?$AllocChecked@$03$0DPE@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 1012>;
// FUNCTION: SpinTires.exe 0x00427650 ?Alloc@?$AllocChecked@$03$0DPF@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 1013>;
// FUNCTION: SpinTires.exe 0x004276c0 ?Alloc@?$AllocChecked@$03$0DPG@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 1014>;
// FUNCTION: SpinTires.exe 0x004277b0 ?Alloc@?$AllocChecked@$03$0DPH@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 1015>;
// FUNCTION: SpinTires.exe 0x00427890 ?Alloc@?$AllocChecked@$03$0DPI@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 1016>;
// FUNCTION: SpinTires.exe 0x00427920 ?Alloc@?$AllocChecked@$01$0DPJ@@exe_w38@@SIPAXI@Z size=76
template struct exe_w38::AllocChecked<2, 1017>;
// FUNCTION: SpinTires.exe 0x00427a10 ?Alloc@?$AllocChecked@$03$0DPK@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 1018>;
// FUNCTION: SpinTires.exe 0x00427b50 ?Alloc@?$AllocChecked@$0BEA@$0DPL@@exe_w38@@SIPAXI@Z size=81
template struct exe_w38::AllocChecked<320, 1019>;
// FUNCTION: SpinTires.exe 0x00427bf0 ?Alloc@?$AllocChecked@$03$0DPM@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 1020>;
// FUNCTION: SpinTires.exe 0x00427c60 ?Alloc@?$AllocChecked@$0DI@$0DPN@@exe_w38@@SIPAXI@Z size=88
template struct exe_w38::AllocChecked<56, 1021>;
// FUNCTION: SpinTires.exe 0x00427ce0 ?Alloc@?$AllocChecked@$0DE@$0DPO@@exe_w38@@SIPAXI@Z size=76
template struct exe_w38::AllocChecked<52, 1022>;
// FUNCTION: SpinTires.exe 0x00427df0 ?Alloc@?$AllocChecked@$0HI@$0DPP@@exe_w38@@SIPAXI@Z size=86
template struct exe_w38::AllocChecked<120, 1023>;
// FUNCTION: SpinTires.exe 0x00427ec0 ?Alloc@?$AllocChecked@$0ME@$0EAA@@exe_w38@@SIPAXI@Z size=81
template struct exe_w38::AllocChecked<196, 1024>;
// FUNCTION: SpinTires.exe 0x00427ff0 ?Alloc@?$AllocChecked@$0CE@$0EAB@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<36, 1025>;
// FUNCTION: SpinTires.exe 0x00428100 ?Alloc@?$AllocChecked@$0BOM@$0EAC@@exe_w38@@SIPAXI@Z size=81
template struct exe_w38::AllocChecked<492, 1026>;
// FUNCTION: SpinTires.exe 0x00428210 ?Alloc@?$AllocChecked@$0IEI@$0EAD@@exe_w38@@SIPAXI@Z size=81
template struct exe_w38::AllocChecked<2120, 1027>;
// FUNCTION: SpinTires.exe 0x00428320 ?Alloc@?$AllocChecked@$0IEI@$0EAE@@exe_w38@@SIPAXI@Z size=81
template struct exe_w38::AllocChecked<2120, 1028>;
// FUNCTION: SpinTires.exe 0x00428410 ?Alloc@?$AllocChecked@$0FI@$0EAF@@exe_w38@@SIPAXI@Z size=76
template struct exe_w38::AllocChecked<88, 1029>;
// FUNCTION: SpinTires.exe 0x00428520 ?Alloc@?$AllocChecked@$0GEI@$0EAG@@exe_w38@@SIPAXI@Z size=81
template struct exe_w38::AllocChecked<1608, 1030>;
// FUNCTION: SpinTires.exe 0x00428620 ?Alloc@?$AllocChecked@$0DM@$0EAH@@exe_w38@@SIPAXI@Z size=84
template struct exe_w38::AllocChecked<60, 1031>;
// FUNCTION: SpinTires.exe 0x00428700 ?Alloc@?$AllocChecked@$0DE@$0EAI@@exe_w38@@SIPAXI@Z size=76
template struct exe_w38::AllocChecked<52, 1032>;
// FUNCTION: SpinTires.exe 0x00428810 ?Alloc@?$AllocChecked@$07$0EAJ@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<8, 1033>;
// FUNCTION: SpinTires.exe 0x00428870 ?Alloc@?$AllocChecked@$03$0EAK@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 1034>;
// FUNCTION: SpinTires.exe 0x004289a0 ?Alloc@?$AllocChecked@$0BM@$0EAL@@exe_w38@@SIPAXI@Z size=86
template struct exe_w38::AllocChecked<28, 1035>;
// FUNCTION: SpinTires.exe 0x00428ac0 ?Alloc@?$AllocChecked@$07$0EAM@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<8, 1036>;
// FUNCTION: SpinTires.exe 0x00428bf0 ?Alloc@?$AllocChecked@$0EI@$0EAN@@exe_w38@@SIPAXI@Z size=82
template struct exe_w38::AllocChecked<72, 1037>;
// FUNCTION: SpinTires.exe 0x00428d40 ?Alloc@?$AllocChecked@$0EA@$0EAO@@exe_w38@@SIPAXI@Z size=76
template struct exe_w38::AllocChecked<64, 1038>;
// FUNCTION: SpinTires.exe 0x00428dc0 ?Alloc@?$AllocChecked@$0BE@$0EAP@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<20, 1039>;
// FUNCTION: SpinTires.exe 0x00428e20 ?Alloc@?$AllocChecked@$0BE@$0EBA@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<20, 1040>;
// FUNCTION: SpinTires.exe 0x00428f70 ?Alloc@?$AllocChecked@$0BI@$0EBB@@exe_w38@@SIPAXI@Z size=82
template struct exe_w38::AllocChecked<24, 1041>;
// FUNCTION: SpinTires.exe 0x00429060 ?Alloc@?$AllocChecked@$0CM@$0EBC@@exe_w38@@SIPAXI@Z size=76
template struct exe_w38::AllocChecked<44, 1042>;
// FUNCTION: SpinTires.exe 0x004290d0 ?Alloc@?$AllocChecked@$0CM@$0EBD@@exe_w38@@SIPAXI@Z size=76
template struct exe_w38::AllocChecked<44, 1043>;
// FUNCTION: SpinTires.exe 0x00429140 ?Alloc@?$AllocChecked@$0DE@$0EBE@@exe_w38@@SIPAXI@Z size=76
template struct exe_w38::AllocChecked<52, 1044>;
// FUNCTION: SpinTires.exe 0x004291b0 ?Alloc@?$AllocChecked@$0DA@$0EBF@@exe_w38@@SIPAXI@Z size=79
template struct exe_w38::AllocChecked<48, 1045>;
// FUNCTION: SpinTires.exe 0x00429220 ?Alloc@?$AllocChecked@$0BI@$0EBG@@exe_w38@@SIPAXI@Z size=82
template struct exe_w38::AllocChecked<24, 1046>;
// FUNCTION: SpinTires.exe 0x00430450 ?Alloc@?$AllocChecked@$07$0EBH@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<8, 1047>;
// FUNCTION: SpinTires.exe 0x00437a50 ?Alloc@?$AllocChecked@$0BA@$0EBI@@exe_w38@@SIPAXI@Z size=76
template struct exe_w38::AllocChecked<16, 1048>;
// FUNCTION: SpinTires.exe 0x00437b30 ?Alloc@?$AllocChecked@$0BE@$0EBJ@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<20, 1049>;
// FUNCTION: SpinTires.exe 0x00437c30 ?Alloc@?$AllocChecked@$0EI@$0EBK@@exe_w38@@SIPAXI@Z size=82
template struct exe_w38::AllocChecked<72, 1050>;
// FUNCTION: SpinTires.exe 0x00437d30 ?Alloc@?$AllocChecked@$0BA@$0EBL@@exe_w38@@SIPAXI@Z size=76
template struct exe_w38::AllocChecked<16, 1051>;
// FUNCTION: SpinTires.exe 0x00437e50 ?Alloc@?$AllocChecked@$0IA@$0EBM@@exe_w38@@SIPAXI@Z size=78
template struct exe_w38::AllocChecked<128, 1052>;
// FUNCTION: SpinTires.exe 0x00437f60 ?Alloc@?$AllocChecked@$07$0EBN@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<8, 1053>;
// FUNCTION: SpinTires.exe 0x00438050 ?Alloc@?$AllocChecked@$03$0EBO@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<4, 1054>;
// FUNCTION: SpinTires.exe 0x004380e0 ?Alloc@?$AllocChecked@$0BE@$0EBP@@exe_w38@@SIPAXI@Z size=80
template struct exe_w38::AllocChecked<20, 1055>;

// Wave 39 exact-twin harvest: std::_Tree::_Buynode() instantiations
// (exe_w38::TreeBuynode from exe/exe_w38_misc.h).
// FUNCTION: SpinTires.exe 0x004221e0 ?Buynode@?$TreeBuynode@$0BE@$1?Alloc@?$AllocChecked@$0BI@$0EBB@@exe_w38@@SIPAXI@Z$0GE@@exe_w38@@SAPAU?$RbNode@$0BE@@2@XZ size=55
template struct exe_w38::TreeBuynode<0x14, &exe_w38::AllocChecked<24, 1041>::Alloc, 100>;
// FUNCTION: SpinTires.exe 0x00422550 ?Buynode@?$TreeBuynode@$0BA@$1?Alloc@?$AllocChecked@$0BE@$0EAP@@exe_w38@@SIPAXI@Z$0GF@@exe_w38@@SAPAU?$RbNode@$0BA@@2@XZ size=55
template struct exe_w38::TreeBuynode<0x10, &exe_w38::AllocChecked<20, 1039>::Alloc, 101>;
// FUNCTION: SpinTires.exe 0x004228c0 ?Buynode@?$TreeBuynode@$0BA@$1?Alloc@?$AllocChecked@$0BE@$0EBA@@exe_w38@@SIPAXI@Z$0GG@@exe_w38@@SAPAU?$RbNode@$0BA@@2@XZ size=55
template struct exe_w38::TreeBuynode<0x10, &exe_w38::AllocChecked<20, 1040>::Alloc, 102>;
// FUNCTION: SpinTires.exe 0x00422ff0 ?Buynode@?$TreeBuynode@$0CI@$1?Alloc@?$AllocChecked@$0CM@$0EBC@@exe_w38@@SIPAXI@Z$0GH@@exe_w38@@SAPAU?$RbNode@$0CI@@2@XZ size=55
template struct exe_w38::TreeBuynode<0x28, &exe_w38::AllocChecked<44, 1042>::Alloc, 103>;
// FUNCTION: SpinTires.exe 0x004242a0 ?Buynode@?$TreeBuynode@$0BE@$1?Alloc@?$AllocChecked@$0BI@$0EBG@@exe_w38@@SIPAXI@Z$0GI@@exe_w38@@SAPAU?$RbNode@$0BE@@2@XZ size=55
template struct exe_w38::TreeBuynode<0x14, &exe_w38::AllocChecked<24, 1046>::Alloc, 104>;
// FUNCTION: SpinTires.exe 0x00436d90 ?Buynode@?$TreeBuynode@$0BA@$1?Alloc@?$AllocChecked@$0BE@$0EBP@@exe_w38@@SIPAXI@Z$0GJ@@exe_w38@@SAPAU?$RbNode@$0BA@@2@XZ size=55
template struct exe_w38::TreeBuynode<0x10, &exe_w38::AllocChecked<20, 1055>::Alloc, 105>;

// Wave 39 exact-twin harvest: EH-frame singleton initialiser (11 B).
extern "C" void FUN_00433f20(void);
extern "C" char g_exe_b_00CCDE24;

// FUNCTION: SpinTires.exe 0x00432720 _FUN_00432720 size=11
// RELOC: 0x6 DIR32 _g_exe_b_00CCDE24
extern "C" void* FUN_00432720(void) { FUN_00433f20(); return &g_exe_b_00CCDE24; }

// Wave 39 exact-twin harvest: global vector teardown (49 B).
extern "C" s32 g_EB_Ccdde8, g_EB_Ccdde8_1, g_EB_Ccdde8_2, g_EB_Ccdde8_3;
extern "C" void FUN_00593f9a(void*);

// FUNCTION: SpinTires.exe 0x00433880 _FUN_00433880 size=49
// RELOC: 0x1 DIR32 _g_EB_Ccdde8
// RELOC: 0x14 DIR32 _g_EB_Ccdde8_1
// RELOC: 0x1e DIR32 _g_EB_Ccdde8_2
// RELOC: 0x28 DIR32 _g_EB_Ccdde8_3
extern "C" void __cdecl FUN_00433880() {
    if (g_EB_Ccdde8 != 0) {
        FUN_00593f9a((void*)g_EB_Ccdde8);
    }
    g_EB_Ccdde8_1 = 0;
    g_EB_Ccdde8_2 = 0;
    g_EB_Ccdde8_3 = 0;
}

// Wave 39 exact-twin harvest: critical-section wrappers (8 B, 8 B, 10 B).
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);

// FUNCTION: SpinTires.exe 0x00439d70 @FUN_00439d70@4 size=8
// RELOC: 0x3 DIR32 __imp__EnterCriticalSection@4
extern "C" void __fastcall FUN_00439d70(void* cs) { EnterCriticalSection(cs); }

// FUNCTION: SpinTires.exe 0x00439d80 @FUN_00439d80@4 size=8
// RELOC: 0x3 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __fastcall FUN_00439d80(void* cs) { LeaveCriticalSection(cs); }

struct ExeBCsHolder { void* m_cs; };
// FUNCTION: SpinTires.exe 0x00439db0 @FUN_00439db0@4 size=10
// RELOC: 0x5 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __fastcall FUN_00439db0(ExeBCsHolder* self) { LeaveCriticalSection(self->m_cs); }
