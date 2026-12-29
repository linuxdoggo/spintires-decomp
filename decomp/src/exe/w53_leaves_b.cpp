#include "decomp_macros.h"

extern "C" {
u32 g_W53_TlsIndex; // SpinTires.exe 0x00cba834
__declspec(dllimport) void* __stdcall TlsGetValue(u32 dwTlsIndex);
}

namespace w53_leaves {

struct AfTlsArena {
    u8 m_pad00[8];
    u32 m_limit;
    u32 m_cur;
    u32 m_end;
    u32 m_guard;
};
DECOMP_OFFSET_ASSERT(AfTlsArena, m_limit, 0x08);
DECOMP_OFFSET_ASSERT(AfTlsArena, m_cur, 0x0c);
DECOMP_OFFSET_ASSERT(AfTlsArena, m_end, 0x10);

struct Arena105Method { void* Alloc(u32 sz); };

struct ReserveHdr {
    void* m_data;
    u32 m_count;
    u32 m_cap;
    void* m_tail;
    u32 m_n;
};

template<int ElemSize>
static __forceinline void* InitCore(void* self, u32 n) {
    ReserveHdr* h = (ReserveHdr*) self;
    h->m_data = 0; h->m_count = 0; h->m_cap = 0x80000000u; h->m_n = n;
    void* p = 0;
    if (n != 0) {
        AfTlsArena* a = (AfTlsArena*) TlsGetValue(g_W53_TlsIndex);
        u32 sz = (n * ElemSize + 0x7f) & ~0x7fu;
        u32 cur = a->m_cur;
        u32 next = cur + sz;
        if ((s32)sz <= (s32)a->m_limit && next <= a->m_end) {
            a->m_cur = next; p = (void*)cur;
        } else {
            p = ((Arena105Method*)a)->Alloc(sz);
        }
    }
    h->m_cap = n | 0x80000000u;
    h->m_data = p; h->m_tail = p;
    return self;
}

} // namespace w53_leaves

// FUNCTION: SpinTires.exe 0x005b4160 ?Init@RI_005b4160@w53_leaves@@QAEPAXI@Z size=105
// RELOC: 0x1e DIR32 _g_W53_TlsIndex
// RELOC: 0x26 DIR32 __imp__TlsGetValue@4
// RELOC: 0x4f REL32 ?Alloc@Arena105Method@w53_leaves@@QAEPAXI@Z
namespace w53_leaves { struct RI_005b4160 { void* Init(u32 n); }; }
void* __thiscall w53_leaves::RI_005b4160::Init(u32 n) { return w53_leaves::InitCore<4>(this, n); }

// FUNCTION: SpinTires.exe 0x006318a0 ?Init@RI_006318a0@w53_leaves@@QAEPAXI@Z size=105
// RELOC: 0x1e DIR32 _g_W53_TlsIndex
// RELOC: 0x26 DIR32 __imp__TlsGetValue@4
// RELOC: 0x4f REL32 ?Alloc@Arena105Method@w53_leaves@@QAEPAXI@Z
namespace w53_leaves { struct RI_006318a0 { void* Init(u32 n); }; }
void* __thiscall w53_leaves::RI_006318a0::Init(u32 n) { return w53_leaves::InitCore<8>(this, n); }

// FUNCTION: SpinTires.exe 0x00719810 ?Init@RI_00719810@w53_leaves@@QAEPAXI@Z size=108
// RELOC: 0x1e DIR32 _g_W53_TlsIndex
// RELOC: 0x26 DIR32 __imp__TlsGetValue@4
// RELOC: 0x52 REL32 ?Alloc@Arena105Method@w53_leaves@@QAEPAXI@Z
namespace w53_leaves { struct RI_00719810 { void* Init(u32 n); }; }
void* __thiscall w53_leaves::RI_00719810::Init(u32 n) { return w53_leaves::InitCore<12>(this, n); }

// FUNCTION: SpinTires.exe 0x0075da70 ?Init@RI_0075da70@w53_leaves@@QAEPAXI@Z size=105
// RELOC: 0x1e DIR32 _g_W53_TlsIndex
// RELOC: 0x26 DIR32 __imp__TlsGetValue@4
// RELOC: 0x4f REL32 ?Alloc@Arena105Method@w53_leaves@@QAEPAXI@Z
namespace w53_leaves { struct RI_0075da70 { void* Init(u32 n); }; }
void* __thiscall w53_leaves::RI_0075da70::Init(u32 n) { return w53_leaves::InitCore<8>(this, n); }

// FUNCTION: SpinTires.exe 0x00775f10 ?Init@RI_00775f10@w53_leaves@@QAEPAXI@Z size=101
// RELOC: 0x1e DIR32 _g_W53_TlsIndex
// RELOC: 0x26 DIR32 __imp__TlsGetValue@4
// RELOC: 0x4b REL32 ?Alloc@Arena105Method@w53_leaves@@QAEPAXI@Z
namespace w53_leaves { struct RI_00775f10 { void* Init(u32 n); }; }
void* __thiscall w53_leaves::RI_00775f10::Init(u32 n) { return w53_leaves::InitCore<1>(this, n); }

// FUNCTION: SpinTires.exe 0x00776090 ?Init@RI_00776090@w53_leaves@@QAEPAXI@Z size=105
// RELOC: 0x1e DIR32 _g_W53_TlsIndex
// RELOC: 0x26 DIR32 __imp__TlsGetValue@4
// RELOC: 0x4f REL32 ?Alloc@Arena105Method@w53_leaves@@QAEPAXI@Z
namespace w53_leaves { struct RI_00776090 { void* Init(u32 n); }; }
void* __thiscall w53_leaves::RI_00776090::Init(u32 n) { return w53_leaves::InitCore<4>(this, n); }

// FUNCTION: SpinTires.exe 0x00776190 ?Init@RI_00776190@w53_leaves@@QAEPAXI@Z size=105
// RELOC: 0x1e DIR32 _g_W53_TlsIndex
// RELOC: 0x26 DIR32 __imp__TlsGetValue@4
// RELOC: 0x4f REL32 ?Alloc@Arena105Method@w53_leaves@@QAEPAXI@Z
namespace w53_leaves { struct RI_00776190 { void* Init(u32 n); }; }
void* __thiscall w53_leaves::RI_00776190::Init(u32 n) { return w53_leaves::InitCore<4>(this, n); }

// FUNCTION: SpinTires.exe 0x007b8670 ?Init@RI_007b8670@w53_leaves@@QAEPAXI@Z size=105
// RELOC: 0x1e DIR32 _g_W53_TlsIndex
// RELOC: 0x26 DIR32 __imp__TlsGetValue@4
// RELOC: 0x4f REL32 ?Alloc@Arena105Method@w53_leaves@@QAEPAXI@Z
namespace w53_leaves { struct RI_007b8670 { void* Init(u32 n); }; }
void* __thiscall w53_leaves::RI_007b8670::Init(u32 n) { return w53_leaves::InitCore<8>(this, n); }

// FUNCTION: SpinTires.exe 0x007c11d0 ?Init@RI_007c11d0@w53_leaves@@QAEPAXI@Z size=105
// RELOC: 0x1e DIR32 _g_W53_TlsIndex
// RELOC: 0x26 DIR32 __imp__TlsGetValue@4
// RELOC: 0x4f REL32 ?Alloc@Arena105Method@w53_leaves@@QAEPAXI@Z
namespace w53_leaves { struct RI_007c11d0 { void* Init(u32 n); }; }
void* __thiscall w53_leaves::RI_007c11d0::Init(u32 n) { return w53_leaves::InitCore<4>(this, n); }

// FUNCTION: SpinTires.exe 0x007d9f80 ?Init@RI_007d9f80@w53_leaves@@QAEPAXI@Z size=105
// RELOC: 0x1e DIR32 _g_W53_TlsIndex
// RELOC: 0x26 DIR32 __imp__TlsGetValue@4
// RELOC: 0x4f REL32 ?Alloc@Arena105Method@w53_leaves@@QAEPAXI@Z
namespace w53_leaves { struct RI_007d9f80 { void* Init(u32 n); }; }
void* __thiscall w53_leaves::RI_007d9f80::Init(u32 n) { return w53_leaves::InitCore<4>(this, n); }

// FUNCTION: SpinTires.exe 0x007f0300 ?Init@RI_007f0300@w53_leaves@@QAEPAXI@Z size=102
// RELOC: 0x1e DIR32 _g_W53_TlsIndex
// RELOC: 0x26 DIR32 __imp__TlsGetValue@4
// RELOC: 0x4c REL32 ?Alloc@Arena105Method@w53_leaves@@QAEPAXI@Z
namespace w53_leaves { struct RI_007f0300 { void* Init(u32 n); }; }
void* __thiscall w53_leaves::RI_007f0300::Init(u32 n) { return w53_leaves::InitCore<2>(this, n); }

// FUNCTION: SpinTires.exe 0x008f7d60 ?Init@RI_008f7d60@w53_leaves@@QAEPAXI@Z size=101
// RELOC: 0x1e DIR32 _g_W53_TlsIndex
// RELOC: 0x26 DIR32 __imp__TlsGetValue@4
// RELOC: 0x4b REL32 ?Alloc@Arena105Method@w53_leaves@@QAEPAXI@Z
namespace w53_leaves { struct RI_008f7d60 { void* Init(u32 n); }; }
void* __thiscall w53_leaves::RI_008f7d60::Init(u32 n) { return w53_leaves::InitCore<1>(this, n); }

// FUNCTION: SpinTires.exe 0x00906ee0 ?Init@RI_00906ee0@w53_leaves@@QAEPAXI@Z size=101
// RELOC: 0x1e DIR32 _g_W53_TlsIndex
// RELOC: 0x26 DIR32 __imp__TlsGetValue@4
// RELOC: 0x4b REL32 ?Alloc@Arena105Method@w53_leaves@@QAEPAXI@Z
namespace w53_leaves { struct RI_00906ee0 { void* Init(u32 n); }; }
void* __thiscall w53_leaves::RI_00906ee0::Init(u32 n) { return w53_leaves::InitCore<1>(this, n); }

// FUNCTION: SpinTires.exe 0x00935b00 ?Init@RI_00935b00@w53_leaves@@QAEPAXI@Z size=105
// RELOC: 0x1e DIR32 _g_W53_TlsIndex
// RELOC: 0x26 DIR32 __imp__TlsGetValue@4
// RELOC: 0x4f REL32 ?Alloc@Arena105Method@w53_leaves@@QAEPAXI@Z
namespace w53_leaves { struct RI_00935b00 { void* Init(u32 n); }; }
void* __thiscall w53_leaves::RI_00935b00::Init(u32 n) { return w53_leaves::InitCore<4>(this, n); }

// FUNCTION: SpinTires.exe 0x0093a880 ?Init@RI_0093a880@w53_leaves@@QAEPAXI@Z size=105
// RELOC: 0x1e DIR32 _g_W53_TlsIndex
// RELOC: 0x26 DIR32 __imp__TlsGetValue@4
// RELOC: 0x4f REL32 ?Alloc@Arena105Method@w53_leaves@@QAEPAXI@Z
namespace w53_leaves { struct RI_0093a880 { void* Init(u32 n); }; }
void* __thiscall w53_leaves::RI_0093a880::Init(u32 n) { return w53_leaves::InitCore<4>(this, n); }

// FUNCTION: SpinTires.exe 0x0098c900 ?Init@RI_0098c900@w53_leaves@@QAEPAXI@Z size=108
// RELOC: 0x1e DIR32 _g_W53_TlsIndex
// RELOC: 0x26 DIR32 __imp__TlsGetValue@4
// RELOC: 0x52 REL32 ?Alloc@Arena105Method@w53_leaves@@QAEPAXI@Z
namespace w53_leaves { struct RI_0098c900 { void* Init(u32 n); }; }
void* __thiscall w53_leaves::RI_0098c900::Init(u32 n) { return w53_leaves::InitCore<20>(this, n); }

// FUNCTION: SpinTires.exe 0x00a00f80 ?Init@RI_00a00f80@w53_leaves@@QAEPAXI@Z size=102
// RELOC: 0x1e DIR32 _g_W53_TlsIndex
// RELOC: 0x26 DIR32 __imp__TlsGetValue@4
// RELOC: 0x4c REL32 ?Alloc@Arena105Method@w53_leaves@@QAEPAXI@Z
namespace w53_leaves { struct RI_00a00f80 { void* Init(u32 n); }; }
void* __thiscall w53_leaves::RI_00a00f80::Init(u32 n) { return w53_leaves::InitCore<2>(this, n); }
