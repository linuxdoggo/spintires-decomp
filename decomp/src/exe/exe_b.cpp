#include "exe/exe_b.h"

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
extern "C" float g_fC56E80;               // SpinTires.exe 0x00c56e80
extern "C" double g_fC56E38;              // SpinTires.exe 0x00c56e38
extern "C" float g_fC56E64;               // SpinTires.exe 0x00c56e64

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
