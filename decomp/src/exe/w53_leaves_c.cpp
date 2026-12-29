#include "decomp_macros.h"

extern "C" {
int __cdecl FUN_005973d0(void* alloc, void* self, int count, int elemSize);
}

namespace w53_leaves {

struct GrowHdr {
    void* m_first;
    int m_count;
    u32 m_cap;
};
DECOMP_OFFSET_ASSERT(GrowHdr, m_count, 0x04);
DECOMP_OFFSET_ASSERT(GrowHdr, m_cap, 0x08);

struct ResizeHdr {
    void* m_pad;
    int m_size;
    u32 m_cap;
};
DECOMP_OFFSET_ASSERT(ResizeHdr, m_size, 0x04);
DECOMP_OFFSET_ASSERT(ResizeHdr, m_cap, 0x08);

template<int Elem>
static __forceinline void ResizeWithCore(void* self, void* alloc, int newSize) {
    ResizeHdr* h = (ResizeHdr*) self;
    int cap = (int)(h->m_cap & 0x3fffffffu);
    if (cap < newSize) {
        int next = cap * 2;
        if (newSize >= next) next = newSize;
        FUN_005973d0(alloc, self, next, Elem);
    }
    h->m_size = newSize;
}

template<int Elem>
static __forceinline int GrowGlobalCore(void* alloc, void* self, int desired) {
    GrowHdr* h = (GrowHdr*) self;
    int cap = (int)(h->m_cap & 0x3fffffffu);
    if (cap < desired) {
        int next = cap * 2;
        if (desired >= next) next = desired;
        return FUN_005973d0(alloc, self, next, Elem);
    }
    return 0;
}

template<int Elem>
static __forceinline int ReserveSimpleGlobalCore(void* alloc, void* self, int count) {
    GrowHdr* h = (GrowHdr*) self;
    int cap = (int)(h->m_cap & 0x3fffffffu);
    if (cap < count) {
        return FUN_005973d0(alloc, self, count, Elem);
    }
    return 0;
}

template<int Elem>
static __forceinline int ReserveSimpleCore(void* alloc, void* self, int count) {
    GrowHdr* h = (GrowHdr*) self;
    int cap = (int)(h->m_cap & 0x3fffffffu);
    if (cap < count) {
        return FUN_005973d0(alloc, self, count, Elem);
    }
    return 0;
}

} // namespace w53_leaves

// FUNCTION: SpinTires.exe 0x00408cf0 ?ResizeWith@O_00408cf0@w53_leaves@@QAEXPAXH@Z size=53
// RELOC: 0x26 REL32 _FUN_005973d0
namespace w53_leaves { struct O_00408cf0 { void ResizeWith(void* alloc, int newSize); }; }
void __thiscall w53_leaves::O_00408cf0::ResizeWith(void* alloc, int newSize) { ResizeWithCore<48>(this, alloc, newSize); }

// FUNCTION: SpinTires.exe 0x006a54b0 ?ResizeWith@O_006a54b0@w53_leaves@@QAEXPAXH@Z size=53
// RELOC: 0x26 REL32 _FUN_005973d0
namespace w53_leaves { struct O_006a54b0 { void ResizeWith(void* alloc, int newSize); }; }
void __thiscall w53_leaves::O_006a54b0::ResizeWith(void* alloc, int newSize) { ResizeWithCore<48>(this, alloc, newSize); }

// FUNCTION: SpinTires.exe 0x007bb680 ?ResizeWith@O_007bb680@w53_leaves@@QAEXPAXH@Z size=53
// RELOC: 0x26 REL32 _FUN_005973d0
namespace w53_leaves { struct O_007bb680 { void ResizeWith(void* alloc, int newSize); }; }
void __thiscall w53_leaves::O_007bb680::ResizeWith(void* alloc, int newSize) { ResizeWithCore<64>(this, alloc, newSize); }

// FUNCTION: SpinTires.exe 0x00889660 ?ResizeWith@O_00889660@w53_leaves@@QAEXPAXH@Z size=53
// RELOC: 0x26 REL32 _FUN_005973d0
namespace w53_leaves { struct O_00889660 { void ResizeWith(void* alloc, int newSize); }; }
void __thiscall w53_leaves::O_00889660::ResizeWith(void* alloc, int newSize) { ResizeWithCore<6>(this, alloc, newSize); }

// FUNCTION: SpinTires.exe 0x00934220 ?ResizeWith@O_00934220@w53_leaves@@QAEXPAXH@Z size=53
// RELOC: 0x26 REL32 _FUN_005973d0
namespace w53_leaves { struct O_00934220 { void ResizeWith(void* alloc, int newSize); }; }
void __thiscall w53_leaves::O_00934220::ResizeWith(void* alloc, int newSize) { ResizeWithCore<64>(this, alloc, newSize); }

// FUNCTION: SpinTires.exe 0x00938dd0 ?ResizeWith@O_00938dd0@w53_leaves@@QAEXPAXH@Z size=53
// RELOC: 0x26 REL32 _FUN_005973d0
namespace w53_leaves { struct O_00938dd0 { void ResizeWith(void* alloc, int newSize); }; }
void __thiscall w53_leaves::O_00938dd0::ResizeWith(void* alloc, int newSize) { ResizeWithCore<7>(this, alloc, newSize); }

// FUNCTION: SpinTires.exe 0x005b2de0 ?GrowGlobal@O_005b2de0@w53_leaves@@QAEHH@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
namespace w53_leaves { struct O_005b2de0 { int GrowGlobal(int desired); }; }
int __thiscall w53_leaves::O_005b2de0::GrowGlobal(int desired) { return GrowGlobalCore<1>((void*)0x00c9d030u, this, desired); }

// FUNCTION: SpinTires.exe 0x006627b0 ?GrowGlobal@O_006627b0@w53_leaves@@QAEHH@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
namespace w53_leaves { struct O_006627b0 { int GrowGlobal(int desired); }; }
int __thiscall w53_leaves::O_006627b0::GrowGlobal(int desired) { return GrowGlobalCore<32>((void*)0x00c9d034u, this, desired); }

// FUNCTION: SpinTires.exe 0x00775190 ?GrowGlobal@O_00775190@w53_leaves@@QAEHH@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
namespace w53_leaves { struct O_00775190 { int GrowGlobal(int desired); }; }
int __thiscall w53_leaves::O_00775190::GrowGlobal(int desired) { return GrowGlobalCore<112>((void*)0x00c9d034u, this, desired); }

// FUNCTION: SpinTires.exe 0x007b8480 ?GrowGlobal@O_007b8480@w53_leaves@@QAEHH@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
namespace w53_leaves { struct O_007b8480 { int GrowGlobal(int desired); }; }
int __thiscall w53_leaves::O_007b8480::GrowGlobal(int desired) { return GrowGlobalCore<8>((void*)0x00c9d02cu, this, desired); }

// FUNCTION: SpinTires.exe 0x008de3e0 ?GrowGlobal@O_008de3e0@w53_leaves@@QAEHH@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
namespace w53_leaves { struct O_008de3e0 { int GrowGlobal(int desired); }; }
int __thiscall w53_leaves::O_008de3e0::GrowGlobal(int desired) { return GrowGlobalCore<1>((void*)0x00c9d02cu, this, desired); }

// FUNCTION: SpinTires.exe 0x008de590 ?GrowGlobal@O_008de590@w53_leaves@@QAEHH@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
namespace w53_leaves { struct O_008de590 { int GrowGlobal(int desired); }; }
int __thiscall w53_leaves::O_008de590::GrowGlobal(int desired) { return GrowGlobalCore<12>((void*)0x00c9d02cu, this, desired); }

// FUNCTION: SpinTires.exe 0x005b37b0 ?GrowGlobal@O_005b37b0@w53_leaves@@QAEHH@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
namespace w53_leaves { struct O_005b37b0 { int GrowGlobal(int desired); }; }
int __thiscall w53_leaves::O_005b37b0::GrowGlobal(int desired) { return GrowGlobalCore<4>((void*)0x00c9d02cu, this, desired); }

// FUNCTION: SpinTires.exe 0x0077b9b0 ?GrowGlobal@O_0077b9b0@w53_leaves@@QAEHH@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
namespace w53_leaves { struct O_0077b9b0 { int GrowGlobal(int desired); }; }
int __thiscall w53_leaves::O_0077b9b0::GrowGlobal(int desired) { return GrowGlobalCore<4>((void*)0x00c9d02cu, this, desired); }

// FUNCTION: SpinTires.exe 0x008dc0f0 ?GrowGlobal@O_008dc0f0@w53_leaves@@QAEHH@Z size=49
// RELOC: 0x22 REL32 _FUN_005973d0
namespace w53_leaves { struct O_008dc0f0 { int GrowGlobal(int desired); }; }
int __thiscall w53_leaves::O_008dc0f0::GrowGlobal(int desired) { return GrowGlobalCore<4>((void*)0x00c9d02cu, this, desired); }

// FUNCTION: SpinTires.exe 0x005b3680 ?ReserveSimpleGlobal@O_005b3680@w53_leaves@@QAEHH@Z size=42
// RELOC: 0x1b REL32 _FUN_005973d0
namespace w53_leaves { struct O_005b3680 { int ReserveSimpleGlobal(int count); }; }
int __thiscall w53_leaves::O_005b3680::ReserveSimpleGlobal(int count) { return ReserveSimpleGlobalCore<4>((void*)0x00c9d034u, this, count); }

// FUNCTION: SpinTires.exe 0x006d76f0 ?ReserveSimpleGlobal@O_006d76f0@w53_leaves@@QAEHH@Z size=42
// RELOC: 0x1b REL32 _FUN_005973d0
namespace w53_leaves { struct O_006d76f0 { int ReserveSimpleGlobal(int count); }; }
int __thiscall w53_leaves::O_006d76f0::ReserveSimpleGlobal(int count) { return ReserveSimpleGlobalCore<4>((void*)0x00c9d02cu, this, count); }

// FUNCTION: SpinTires.exe 0x006d7720 ?ReserveSimpleGlobal@O_006d7720@w53_leaves@@QAEHH@Z size=42
// RELOC: 0x1b REL32 _FUN_005973d0
namespace w53_leaves { struct O_006d7720 { int ReserveSimpleGlobal(int count); }; }
int __thiscall w53_leaves::O_006d7720::ReserveSimpleGlobal(int count) { return ReserveSimpleGlobalCore<4>((void*)0x00c9d02cu, this, count); }

// FUNCTION: SpinTires.exe 0x0075cc20 ?ReserveSimpleGlobal@O_0075cc20@w53_leaves@@QAEHH@Z size=42
// RELOC: 0x1b REL32 _FUN_005973d0
namespace w53_leaves { struct O_0075cc20 { int ReserveSimpleGlobal(int count); }; }
int __thiscall w53_leaves::O_0075cc20::ReserveSimpleGlobal(int count) { return ReserveSimpleGlobalCore<4>((void*)0x00c9d02cu, this, count); }

// FUNCTION: SpinTires.exe 0x0075cc50 ?ReserveSimpleGlobal@O_0075cc50@w53_leaves@@QAEHH@Z size=42
// RELOC: 0x1b REL32 _FUN_005973d0
namespace w53_leaves { struct O_0075cc50 { int ReserveSimpleGlobal(int count); }; }
int __thiscall w53_leaves::O_0075cc50::ReserveSimpleGlobal(int count) { return ReserveSimpleGlobalCore<32>((void*)0x00c9d02cu, this, count); }

// FUNCTION: SpinTires.exe 0x007a8170 ?ReserveSimpleGlobal@O_007a8170@w53_leaves@@QAEHH@Z size=42
// RELOC: 0x1b REL32 _FUN_005973d0
namespace w53_leaves { struct O_007a8170 { int ReserveSimpleGlobal(int count); }; }
int __thiscall w53_leaves::O_007a8170::ReserveSimpleGlobal(int count) { return ReserveSimpleGlobalCore<1>((void*)0x00c9d034u, this, count); }

// FUNCTION: SpinTires.exe 0x008db7c0 ?ReserveSimpleGlobal@O_008db7c0@w53_leaves@@QAEHH@Z size=42
// RELOC: 0x1b REL32 _FUN_005973d0
namespace w53_leaves { struct O_008db7c0 { int ReserveSimpleGlobal(int count); }; }
int __thiscall w53_leaves::O_008db7c0::ReserveSimpleGlobal(int count) { return ReserveSimpleGlobalCore<1>((void*)0x00c9d02cu, this, count); }

// FUNCTION: SpinTires.exe 0x005b2f70 ?ReserveSimple@O_005b2f70@w53_leaves@@QAEHPAXH@Z size=42
// RELOC: 0x1b REL32 _FUN_005973d0
namespace w53_leaves { struct O_005b2f70 { int ReserveSimple(void* alloc, int count); }; }
int __thiscall w53_leaves::O_005b2f70::ReserveSimple(void* alloc, int count) { return ReserveSimpleCore<4>(alloc, this, count); }

// FUNCTION: SpinTires.exe 0x007a80a0 ?ReserveSimple@O_007a80a0@w53_leaves@@QAEHPAXH@Z size=42
// RELOC: 0x1b REL32 _FUN_005973d0
namespace w53_leaves { struct O_007a80a0 { int ReserveSimple(void* alloc, int count); }; }
int __thiscall w53_leaves::O_007a80a0::ReserveSimple(void* alloc, int count) { return ReserveSimpleCore<1>(alloc, this, count); }

// FUNCTION: SpinTires.exe 0x007d03b0 ?ReserveSimple@O_007d03b0@w53_leaves@@QAEHPAXH@Z size=42
// RELOC: 0x1b REL32 _FUN_005973d0
namespace w53_leaves { struct O_007d03b0 { int ReserveSimple(void* alloc, int count); }; }
int __thiscall w53_leaves::O_007d03b0::ReserveSimple(void* alloc, int count) { return ReserveSimpleCore<4>(alloc, this, count); }

// FUNCTION: SpinTires.exe 0x008db6c0 ?ReserveSimple@O_008db6c0@w53_leaves@@QAEHPAXH@Z size=42
// RELOC: 0x1b REL32 _FUN_005973d0
namespace w53_leaves { struct O_008db6c0 { int ReserveSimple(void* alloc, int count); }; }
int __thiscall w53_leaves::O_008db6c0::ReserveSimple(void* alloc, int count) { return ReserveSimpleCore<1>(alloc, this, count); }
