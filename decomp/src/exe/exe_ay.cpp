#include "exe/exe_ay.h"

// ---------------------------------------------------------------------------
// Referenced globals (SpinTires.exe base 0x00400000; addresses pinned by the
// // RELOC: annotations below).
// ---------------------------------------------------------------------------
extern "C" s32 g_AY_Flag;            // SpinTires.exe 0x00ccc63c
extern "C" exe_ay::State* g_AY_State;  // SpinTires.exe 0x00ccc4d8
extern "C" const double g_AY_Scale;  // SpinTires.exe 0x00c56e78
extern "C" void (__stdcall* g_exe_00ccc648)(int, int);  // SpinTires.exe 0x00ccc648
extern "C" int g_exe_00ccc64c;                        // SpinTires.exe 0x00ccc64c
extern "C" __declspec(dllimport) int __stdcall SetRect(
    exe_ay::RectL* rect, int left, int top, int right, int bottom);
extern "C" __declspec(dllimport) int __stdcall PtInRect(
    const exe_ay::RectL* rect, int x, int y);
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(
    exe_ay::LargeInt* counter);
extern "C" int g_exe_00cadc48;  // SpinTires.exe 0x00cadc48
extern "C" int __stdcall FUN_00a5bd00(int arg);
extern "C" bool FUN_00a436c0();
extern "C" int(__cdecl* g_exe_00ccc6fc)();             // SpinTires.exe 0x00ccc6fc
extern "C" void(__stdcall* g_exe_00ccc6f8)(int);       // SpinTires.exe 0x00ccc6f8
extern "C" int(__cdecl* g_exe_00ccc6f4)();             // SpinTires.exe 0x00ccc6f4
extern "C" void(__stdcall* g_exe_00ccc6f0)(int, int);  // SpinTires.exe 0x00ccc6f0
extern "C" void(__stdcall* g_exe_00ccc6ec)(int, int);  // SpinTires.exe 0x00ccc6ec
extern "C" int(__cdecl* g_exe_00ccc6e8)();             // SpinTires.exe 0x00ccc6e8
extern "C" int(__stdcall* g_exe_00ccc6e4)(int, int);   // SpinTires.exe 0x00ccc6e4
extern "C" int(__stdcall* g_exe_00ccc6e0)(int);        // SpinTires.exe 0x00ccc6e0
extern "C" void* g_exe_00ccf268;                        // SpinTires.exe 0x00ccf268
extern "C" const wchar_t g_exe_00c2b6f4[];              // SpinTires.exe 0x00c2b6f4
extern "C" const char g_exe_00c2b710[];                 // SpinTires.exe 0x00c2b710
extern "C" __declspec(dllimport) void* __stdcall LoadLibraryW(const wchar_t*);
extern "C" __declspec(dllimport) void* __stdcall GetProcAddress(void*, const char*);
extern "C" exe_ay::Iface68* g_exe_00ccc55c;  // SpinTires.exe 0x00ccc55c
extern "C" void* g_exe_00ccc654;             // SpinTires.exe 0x00ccc654
extern "C" __declspec(dllimport) int __stdcall GetClientRect(void* hwnd, exe_ay::RectL* rect);
extern "C" void* FUN_00a44860();
extern "C" void FUN_00567aa0();
extern "C" u8 g_exe_00caab17;  // SpinTires.exe 0x00caab17
extern "C" u8 g_exe_00ccc2d0[];  // SpinTires.exe 0x00ccc2d0 (critical section)
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);
extern "C" u8* FUN_00a45100();
extern "C" void FUN_00a46180();
extern "C" void FUN_008bab28(void*, int, unsigned int);

namespace exe_ay {

// ---------------------------------------------------------------------------
// 0x00a4bd60: clear a global flag and a member.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00a4bd60 ?Reset@ClassA@exe_ay@@QAEXHH@Z size=13
// RELOC: 0x3 DIR32 _g_AY_Flag
void ClassA::Reset(int a, int b) {
    g_AY_Flag = 0;
    m_field20 = 0;
}

// ---------------------------------------------------------------------------
// 0x00a4bae0 / 0x00a4bb00: guarded indexed lookups.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00a4bae0 ?GetEntry@ClassB@exe_ay@@QBEPAUEntry@2@XZ size=20
Entry* ClassB::GetEntry() const {
    s32 index = m_count;
    if (index < 0) {
        return 0;
    }
    return m_array[index];
}

// FUNCTION: SpinTires.exe 0x00a4bb00 ?GetField@ClassB@exe_ay@@QBEHXZ size=23
int ClassB::GetField() const {
    s32 index = m_count;
    if (index < 0) {
        return 0;
    }
    return m_array[index]->m_value;
}

// ---------------------------------------------------------------------------
// 0x00a4f200: size validation (E_INVALIDARG on zero or overflow).
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00a4f200 ?CheckSize@exe_ay@@YIHI@Z size=20
s32 __fastcall CheckSize(unsigned int size) {
    s32 hr = 0;
    if (size == 0 || size > 0x7fffffff) {
        hr = 0x80070057;
    }
    return hr;
}

// ---------------------------------------------------------------------------
// 0x00a4d020: set a field on every element of an array.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00a4d020 ?SetAllNodes@exe_ay@@YIXPAUListHolder@1@H@Z size=25
void __fastcall SetAllNodes(ListHolder* list, s32 value) {
    for (s32 i = 0; i < list->m_count; ++i) {
        list->m_items[i]->m_field4 = value;
    }
}

// ---------------------------------------------------------------------------
// 0x00a4ee50: flag every element of an array.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00a4ee50 ?ClearNodeFlags@exe_ay@@YIXPAUListHolder2@1@@Z size=34
void __fastcall ClearNodeFlags(ListHolder2* list) {
    for (s32 i = 0; i < list->m_count; ++i) {
        list->m_items[i]->m_flag1 = 1;
    }
}

// ---------------------------------------------------------------------------
// 0x00a5a130: release a node slot and account its value.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00a5a130 ?ReleaseNode@exe_ay@@YIXPAUOwner@1@PAPAUNode6@1@@Z size=28
void __fastcall ReleaseNode(Owner* owner, Node6** node) {
    Node6* n = *node;
    if (n != 0) {
        owner->m_counter->m_total += n->m_value;
        n->m_flag8 = 1;
        *node = 0;
    }
}

// ---------------------------------------------------------------------------
// 0x00a5c8f0: global state probe.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00a5c8f0 ?IsReady@exe_ay@@YA_NXZ size=34
// RELOC: 0x1 DIR32 _g_AY_State
bool __cdecl IsReady() {
    if (g_AY_State->m_flag38 != 0 && g_AY_State->m_flag39 == 0) {
        return g_AY_State->m_p18->m_flag30 == 0;
    }
    return true;
}

// ---------------------------------------------------------------------------
// 0x00a5d140: ordering predicate on a key byte.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00a5d140 ?KeyLess@exe_ay@@YA_NPAPAUKeyed@1@0@Z size=32
bool __cdecl KeyLess(Keyed** a, Keyed** b) {
    return (*a)->m_key129 < (*b)->m_key129;
}

// ---------------------------------------------------------------------------
// 0x00a4c1d0: scan a NUL-terminated wide string within a bounded count.
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00a4c1d0 ?ValidateWString@exe_ay@@YIHPB_WI@Z size=35
s32 __fastcall ValidateWString(const wchar_t* str, unsigned int count) {
    s32 result = 0;
    while (count != 0) {
        if (*str == 0) {
            break;
        }
        ++str;
        --count;
    }
    if (count == 0) {
        result = 0x80070057;
    }
    return result;
}

// ---------------------------------------------------------------------------
// 0x00a4c3b0: unpack a colour into a record: four integer fields, the raw
// colour, and four byte-derived floats.
// ---------------------------------------------------------------------------
// Residue (register/schedule wall, 95.6%): identical instruction multiset and
// length (146 B) on both sides; only the scheduling slot of the m08 store
// differs.
//   target: 0xa4c3fd `89 48 08  mov %ecx,0x8(%eax)` immediately before
//           0xa4c400 `c1 e9 18  shr $0x18,%ecx`
//   base:   `89 48 08` at offset 0x2e (right after `fildl 0x14(%esp)`), the
//           target slot left empty.
// Variants tried without moving the store later (percentages are this
// function's match): aggregate Vec4 init 95.6%; chained int stores 92.8%;
// memory-order int stores 73.3%; scale by value 81.3%; `& 0xff` masks 43.6%;
// store between v.z and v.w 50.1%; direct m_color field stores 60.3%;
// `#pragma optimize("t", off)` 51.3%. The placement is a scheduler choice
// (the store uses ecx, which `shr ecx,0x18` destroys), not source-order
// controllable with MSVC 9.0 SP1 in single-TU mode.
// FUNCTION: SpinTires.exe 0x00a4c3b0 ?InitColorOut@exe_ay@@YIXIHPAUColorOut@1@H@Z size=146
// RELOC: 0x33 DIR32 _g_AY_Scale
void __fastcall InitColorOut(u32 color, s32 a2, ColorOut* out, s32 a4) {
    out->m00 = a2;
    out->m0c = a2;
    out->m10 = a2;
    out->m14 = a2;
    out->m04 = a4;
    out->m08 = (s32)color;

    const double& scale = g_AY_Scale;
    Vec4 v;
    v.x = (u8)(color >> 16) * scale;
    v.y = (u8)(color >> 8) * scale;
    v.z = (u8)color * scale;
    v.w = (u8)(color >> 24) * scale;
    out->m_color = v;
}

// ---------------------------------------------------------------------------
// Second pass: compact standard-ABI leaves (this in ECX, stack arguments).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00a4cee0 ?Clear@FlagPair@exe_ay@@QAE_NXZ size=12
bool FlagPair::Clear() {
    m06 = 0;
    m12c = 0;
    return false;
}

// FUNCTION: SpinTires.exe 0x00a4cef0 ?SetBoth@Setter@exe_ay@@QAEXH@Z size=32
void Setter::SetBoth(s32 value) {
    InnerNode* first = m_inner->m00;
    if (first != 0) {
        first->m44 = value;
    }
    InnerNode* second = m_inner->m08;
    if (second != 0) {
        second->m44 = value;
    }
}

// FUNCTION: SpinTires.exe 0x00a4d6c0 ?SetFirst@Setter@exe_ay@@QAEXH@Z size=19
void Setter::SetFirst(s32 value) {
    InnerNode* node = m_inner->m00;
    if (node != 0) {
        node->m44 = value;
    }
}

// FUNCTION: SpinTires.exe 0x00a4cfc0 ?Activate@Activator@exe_ay@@QAEXXZ size=25
// RELOC: 0x1 DIR32 _g_exe_00ccc648
// RELOC: 0xf DIR32 _g_exe_00ccc64c
void Activator::Activate() {
    void(__stdcall* callback)(int, int) = g_exe_00ccc648;
    m05 = 1;
    if (callback != 0) {
        callback(1, g_exe_00ccc64c);
    }
}

// FUNCTION: SpinTires.exe 0x00a4bb70 ?UpdateRect@RectHolder@exe_ay@@QAEXXZ size=33
// RELOC: 0x1b DIR32 __imp__SetRect@20
void RectHolder::UpdateRect() {
    SetRect(&m_rect40, m08, m0c, m10 + m08, m14 + m0c);
}

// FUNCTION: SpinTires.exe 0x00a50930 ?Set@NotifyObj@exe_ay@@QAEXED@Z size=48
void NotifyObj::Set(u8 value, char force) {
    m64 = value;
    NotifySub* sub = m_sub;
    if (sub->m_notify != 0 && (force != 0 || sub->m_flag00 != 0)) {
        sub->m_notify(0x401, m_id, this, sub->m_arg);
    }
}

// FUNCTION: SpinTires.exe 0x00a57570 ?Reset@HolderA@exe_ay@@QAEXXZ size=27
void HolderA::Reset() {
    if (m04 != 0) {
        m04->m_vtbl->m_release(m04);
        m04 = 0;
    }
}

// FUNCTION: SpinTires.exe 0x00a5be10 ?Reset@HolderB@exe_ay@@QAEXXZ size=33
void HolderB::Reset() {
    if (m20 != 0 && m38 == 0) {
        m20->m_vtbl->m_release(m20);
        m20 = 0;
    }
}

// FUNCTION: SpinTires.exe 0x00a5cf60 ?Reset@HolderC@exe_ay@@QAEXXZ size=27
void HolderC::Reset() {
    if (m20 != 0) {
        m20->m_vtbl->m_release(m20);
        m20 = 0;
    }
}

// FUNCTION: SpinTires.exe 0x00a4ba60 _FUN_00a4ba60@12 size=5
extern "C" bool __stdcall FUN_00a4ba60(int, int, int) {
    return false;
}

// FUNCTION: SpinTires.exe 0x00a4ba70 ?HitTestA@RectHolder2@exe_ay@@QAEHHH@Z size=65
// RELOC: 0x8 DIR32 __imp__PtInRect@12
int RectHolder2::HitTestA(int x, int y) {
    if (PtInRect(&m_rect40, x, y) || PtInRect(&m_rect68, x, y)) {
        return 1;
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x00a4bb20 ?HitTestB@RectHolder2@exe_ay@@QAEHHH@Z size=65
// RELOC: 0x8 DIR32 __imp__PtInRect@12
int RectHolder2::HitTestB(int x, int y) {
    if (PtInRect(&m_rect40, x, y) || PtInRect(&m_rect68, x, y)) {
        return 1;
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x00a438f0 _FUN_00a438f0@4 size=40
// RELOC: 0x12 DIR32 __imp__QueryPerformanceCounter@4
extern "C" double __stdcall FUN_00a438f0(int* p) {
    LargeInt counter;
    counter.quad = 0;
    QueryPerformanceCounter(&counter);
    return (double)counter.quad / (double)*(__int64*)((char*)p + 8);
}

// FUNCTION: SpinTires.exe 0x00a5be40 ?Create@DeviceObj@exe_ay@@QAEHXZ size=31
// RELOC: 0xe REL32 _FUN_00a5bd00@4
// RELOC: 0x13 DIR32 _g_exe_00cadc48
int DeviceObj::Create() {
    if (m20 == 0) {
        int result = FUN_00a5bd00(m28);
        g_exe_00cadc48 = result;
        if (result < 0) {
            return result;
        }
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x00a5bc90 ?Set@Bc90@exe_ay@@QAIHH@Z size=25
int __fastcall Bc90::Set(int value) {
    if (m20 == 0) {
        return 0x80004005;
    }
    m24 = value;
    return m20->m_vtbl->m_fn30(m20);
}

// FUNCTION: SpinTires.exe 0x00a5cf80 ?Init@Cf80@exe_ay@@QAIHXZ size=49
// RELOC: 0x1 DIR32 _g_exe_00ccc55c
// RELOC: 0x29 DIR32 _g_exe_00cadc48
int Cf80::Init() {
    int hr = g_exe_00ccc55c->m_vtbl->m_fn68(g_exe_00ccc55c, 0x120000, 0x208, 0, 0, &m20, 0);
    g_exe_00cadc48 = hr;
    return hr & ((hr >= 0) - 1);
}

// FUNCTION: SpinTires.exe 0x00a47160 _FUN_00a47160 size=58
// RELOC: 0x2 REL32 _FUN_00a45100
// RELOC: 0x8 DIR32 _g_exe_00caab17
// RELOC: 0x12 DIR32 _g_exe_00ccc2d0
// RELOC: 0x18 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x1e DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" int __cdecl FUN_00a47160() {
    u8* p = FUN_00a45100();
    if (g_exe_00caab17 != 0) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    int value = *(int*)(p + 0x21c);
    if (g_exe_00caab17 != 0) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return value;
}

// FUNCTION: SpinTires.exe 0x00a47060 _FUN_00a47060 size=60
// RELOC: 0x2 REL32 _FUN_00a45100
// RELOC: 0x8 DIR32 _g_exe_00caab17
// RELOC: 0x12 DIR32 _g_exe_00ccc2d0
// RELOC: 0x18 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x1e DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" int __cdecl FUN_00a47060() {
    Singleton* p = (Singleton*)FUN_00a45100();
    if (g_exe_00caab17 != 0) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    void* value = p->m04;
    if (g_exe_00caab17 != 0) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return value != 0;
}

// FUNCTION: SpinTires.exe 0x00a470a0 _FUN_00a470a0 size=59
// RELOC: 0x2 REL32 _FUN_00a46180
// RELOC: 0x7 REL32 _FUN_00a45100
// RELOC: 0xd DIR32 _g_exe_00caab17
// RELOC: 0x17 DIR32 _g_exe_00ccc2d0
// RELOC: 0x1d DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x23 DIR32 _g_exe_00caab17
// RELOC: 0x2d DIR32 _g_exe_00ccc2d0
// RELOC: 0x33 DIR32 __imp__LeaveCriticalSection@4
extern "C" int __cdecl FUN_00a470a0() {
    FUN_00a46180();
    Singleton* p = (Singleton*)FUN_00a45100();
    if (g_exe_00caab17 != 0) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    s32 value = p->m00;
    if (g_exe_00caab17 != 0) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return value;
}

// FUNCTION: SpinTires.exe 0x00a470e0 _FUN_00a470e0 size=60
// RELOC: 0x3 REL32 _FUN_00a45100
// RELOC: 0x9 DIR32 _g_exe_00caab17
// RELOC: 0x13 DIR32 _g_exe_00ccc2d0
// RELOC: 0x19 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x1f DIR32 _g_exe_00caab17
// RELOC: 0x2d DIR32 _g_exe_00ccc2d0
// RELOC: 0x33 DIR32 __imp__LeaveCriticalSection@4
extern "C" u8 __cdecl FUN_00a470e0() {
    Singleton* p = (Singleton*)FUN_00a45100();
    if (g_exe_00caab17 != 0) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    u8 value = p->m1aa;
    if (g_exe_00caab17 != 0) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return value;
}

// FUNCTION: SpinTires.exe 0x00a47120 _FUN_00a47120 size=60
// RELOC: 0x3 REL32 _FUN_00a45100
// RELOC: 0x9 DIR32 _g_exe_00caab17
// RELOC: 0x13 DIR32 _g_exe_00ccc2d0
// RELOC: 0x19 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x1f DIR32 _g_exe_00caab17
// RELOC: 0x2d DIR32 _g_exe_00ccc2d0
// RELOC: 0x33 DIR32 __imp__LeaveCriticalSection@4
extern "C" u8 __cdecl FUN_00a47120() {
    Singleton* p = (Singleton*)FUN_00a45100();
    if (g_exe_00caab17 != 0) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    u8 value = p->m232;
    if (g_exe_00caab17 != 0) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return value;
}

// FUNCTION: SpinTires.exe 0x00a471a0 _FUN_00a471a0 size=60
// RELOC: 0x3 REL32 _FUN_00a45100
// RELOC: 0x9 DIR32 _g_exe_00caab17
// RELOC: 0x13 DIR32 _g_exe_00ccc2d0
// RELOC: 0x19 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x1f DIR32 _g_exe_00caab17
// RELOC: 0x2d DIR32 _g_exe_00ccc2d0
// RELOC: 0x33 DIR32 __imp__LeaveCriticalSection@4
extern "C" u8 __cdecl FUN_00a471a0() {
    Singleton* p = (Singleton*)FUN_00a45100();
    if (g_exe_00caab17 != 0) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    u8 value = p->m22a;
    if (g_exe_00caab17 != 0) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return value;
}

// FUNCTION: SpinTires.exe 0x00a471e0 _FUN_00a471e0 size=63
// RELOC: 0x2 REL32 _FUN_00a45100
// RELOC: 0x8 DIR32 _g_exe_00caab17
// RELOC: 0x12 DIR32 _g_exe_00ccc2d0
// RELOC: 0x18 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x1e DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" int __cdecl FUN_00a471e0() {
    Singleton* p = (Singleton*)FUN_00a45100();
    if (g_exe_00caab17 != 0) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    s32 value = p->m22c;
    if (g_exe_00caab17 != 0) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return value > 0;
}

// FUNCTION: SpinTires.exe 0x00a47220 _FUN_00a47220 size=58
// RELOC: 0x2 REL32 _FUN_00a45100
// RELOC: 0x8 DIR32 _g_exe_00caab17
// RELOC: 0x12 DIR32 _g_exe_00ccc2d0
// RELOC: 0x18 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x24 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" u8* __cdecl FUN_00a47220() {
    Singleton* p = (Singleton*)FUN_00a45100();
    if (g_exe_00caab17 != 0) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    u8* value = &p->mB64;
    if (g_exe_00caab17 != 0) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return value;
}

// FUNCTION: SpinTires.exe 0x00a47260 _FUN_00a47260 size=58
// RELOC: 0x2 REL32 _FUN_00a45100
// RELOC: 0x8 DIR32 _g_exe_00caab17
// RELOC: 0x12 DIR32 _g_exe_00ccc2d0
// RELOC: 0x18 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x24 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" u8* __cdecl FUN_00a47260() {
    Singleton* p = (Singleton*)FUN_00a45100();
    if (g_exe_00caab17 != 0) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    u8* value = &p->mD64;
    if (g_exe_00caab17 != 0) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return value;
}

// FUNCTION: SpinTires.exe 0x00a472a0 _FUN_00a472a0 size=65
// RELOC: 0x3 REL32 _FUN_00a45100
// RELOC: 0x9 DIR32 _g_exe_00caab17
// RELOC: 0x13 DIR32 _g_exe_00ccc2d0
// RELOC: 0x19 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x1f DIR32 _g_exe_00caab17
// RELOC: 0x32 DIR32 _g_exe_00ccc2d0
// RELOC: 0x38 DIR32 __imp__LeaveCriticalSection@4
extern "C" float __cdecl FUN_00a472a0() {
    Singleton* p = (Singleton*)FUN_00a45100();
    if (g_exe_00caab17 != 0) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    float value = p->m1d4;
    if (g_exe_00caab17 != 0) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return value;
}

// FUNCTION: SpinTires.exe 0x00a472f0 _FUN_00a472f0 size=65
// RELOC: 0x3 REL32 _FUN_00a45100
// RELOC: 0x9 DIR32 _g_exe_00caab17
// RELOC: 0x13 DIR32 _g_exe_00ccc2d0
// RELOC: 0x19 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x1f DIR32 _g_exe_00caab17
// RELOC: 0x32 DIR32 _g_exe_00ccc2d0
// RELOC: 0x38 DIR32 __imp__LeaveCriticalSection@4
extern "C" float __cdecl FUN_00a472f0() {
    Singleton* p = (Singleton*)FUN_00a45100();
    if (g_exe_00caab17 != 0) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    float value = p->m1c0;
    if (g_exe_00caab17 != 0) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return value;
}

// FUNCTION: SpinTires.exe 0x00a473e0 _FUN_00a473e0 size=58
// RELOC: 0x2 REL32 _FUN_00a45100
// RELOC: 0x8 DIR32 _g_exe_00caab17
// RELOC: 0x12 DIR32 _g_exe_00ccc2d0
// RELOC: 0x18 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x1e DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" s32 __cdecl FUN_00a473e0() {
    Singleton* p = (Singleton*)FUN_00a45100();
    if (g_exe_00caab17 != 0) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    s32 value = p->m164;
    if (g_exe_00caab17 != 0) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return value;
}

// FUNCTION: SpinTires.exe 0x00a47420 _FUN_00a47420 size=58
// RELOC: 0x2 REL32 _FUN_00a45100
// RELOC: 0x8 DIR32 _g_exe_00caab17
// RELOC: 0x12 DIR32 _g_exe_00ccc2d0
// RELOC: 0x18 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x1e DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" s32 __cdecl FUN_00a47420() {
    Singleton* p = (Singleton*)FUN_00a45100();
    if (g_exe_00caab17 != 0) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    s32 value = p->m160;
    if (g_exe_00caab17 != 0) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return value;
}

// FUNCTION: SpinTires.exe 0x00a47460 _FUN_00a47460 size=58
// RELOC: 0x2 REL32 _FUN_00a45100
// RELOC: 0x8 DIR32 _g_exe_00caab17
// RELOC: 0x12 DIR32 _g_exe_00ccc2d0
// RELOC: 0x18 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x1e DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" s32 __cdecl FUN_00a47460() {
    Singleton* p = (Singleton*)FUN_00a45100();
    if (g_exe_00caab17 != 0) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    s32 value = p->m15c;
    if (g_exe_00caab17 != 0) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return value;
}

// FUNCTION: SpinTires.exe 0x00a474a0 _FUN_00a474a0 size=58
// RELOC: 0x2 REL32 _FUN_00a45100
// RELOC: 0x8 DIR32 _g_exe_00caab17
// RELOC: 0x12 DIR32 _g_exe_00ccc2d0
// RELOC: 0x18 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x1e DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
extern "C" s32 __cdecl FUN_00a474a0() {
    Singleton* p = (Singleton*)FUN_00a45100();
    if (g_exe_00caab17 != 0) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    s32 value = p->m1c4;
    if (g_exe_00caab17 != 0) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return value;
}

// FUNCTION: SpinTires.exe 0x00a474e0 _FUN_00a474e0 size=55
// RELOC: 0x2 REL32 _FUN_00a45100
// RELOC: 0x8 DIR32 _g_exe_00caab17
// RELOC: 0x12 DIR32 _g_exe_00ccc2d0
// RELOC: 0x18 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x21 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" u8* __cdecl FUN_00a474e0() {
    Singleton* p = (Singleton*)FUN_00a45100();
    if (g_exe_00caab17 != 0) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    u8* value = &p->m2c;
    if (g_exe_00caab17 != 0) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return value;
}

// FUNCTION: SpinTires.exe 0x00a47520 _FUN_00a47520 size=55
// RELOC: 0x2 REL32 _FUN_00a45100
// RELOC: 0x8 DIR32 _g_exe_00caab17
// RELOC: 0x12 DIR32 _g_exe_00ccc2d0
// RELOC: 0x18 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x21 DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" u8* __cdecl FUN_00a47520() {
    Singleton* p = (Singleton*)FUN_00a45100();
    if (g_exe_00caab17 != 0) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    u8* value = &p->m0c;
    if (g_exe_00caab17 != 0) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return value;
}

// FUNCTION: SpinTires.exe 0x00a47560 _FUN_00a47560 size=62
// RELOC: 0x2 REL32 _FUN_00a45100
// RELOC: 0x8 DIR32 _g_exe_00caab17
// RELOC: 0x12 DIR32 _g_exe_00ccc2d0
// RELOC: 0x18 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x1e DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" int __cdecl FUN_00a47560() {
    Singleton* p = (Singleton*)FUN_00a45100();
    if (g_exe_00caab17 != 0) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    Sub8* sub = p->m08;
    if (g_exe_00caab17 != 0) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return sub->m20 >= 2;
}

// FUNCTION: SpinTires.exe 0x00a47020 _FUN_00a47020 size=57
// RELOC: 0x2 REL32 _FUN_00a45100
// RELOC: 0x8 DIR32 _g_exe_00caab17
// RELOC: 0x12 DIR32 _g_exe_00ccc2d0
// RELOC: 0x18 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x1e DIR32 _g_exe_00caab17
// RELOC: 0x2e DIR32 _g_exe_00ccc2d0
// RELOC: 0x34 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __cdecl FUN_00a47020() {
    Singleton* p = (Singleton*)FUN_00a45100();
    if (g_exe_00caab17 != 0) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m230 = 1;
    if (g_exe_00caab17 != 0) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x00a45330 _FUN_00a45330 size=57
// RELOC: 0x2 REL32 _FUN_00a45100
// RELOC: 0x8 DIR32 _g_exe_00caab17
// RELOC: 0x12 DIR32 _g_exe_00ccc2d0
// RELOC: 0x18 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x1e DIR32 _g_exe_00caab17
// RELOC: 0x2e DIR32 _g_exe_00ccc2d0
// RELOC: 0x34 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __cdecl FUN_00a45330() {
    Singleton* p = (Singleton*)FUN_00a45100();
    if (g_exe_00caab17 != 0) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m219 = 0;
    if (g_exe_00caab17 != 0) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x00a46c60 _FUN_00a46c60 size=60
// RELOC: 0x2 REL32 _FUN_00a45100
// RELOC: 0x8 DIR32 _g_exe_00caab17
// RELOC: 0x12 DIR32 _g_exe_00ccc2d0
// RELOC: 0x18 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x1e DIR32 _g_exe_00caab17
// RELOC: 0x31 DIR32 _g_exe_00ccc2d0
// RELOC: 0x37 DIR32 __imp__LeaveCriticalSection@4
extern "C" void __cdecl FUN_00a46c60() {
    Singleton* p = (Singleton*)FUN_00a45100();
    if (g_exe_00caab17 != 0) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m48c = 0xa92060;
    if (g_exe_00caab17 != 0) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x00a45210 _FUN_00a45210@4 size=65
// RELOC: 0x2 REL32 _FUN_00a45100
// RELOC: 0x8 DIR32 _g_exe_00caab17
// RELOC: 0x12 DIR32 _g_exe_00ccc2d0
// RELOC: 0x18 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x1e DIR32 _g_exe_00caab17
// RELOC: 0x34 DIR32 _g_exe_00ccc2d0
// RELOC: 0x3a DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00a45210(float value) {
    Singleton* p = (Singleton*)FUN_00a45100();
    if (g_exe_00caab17 != 0) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m214 = value;
    if (g_exe_00caab17 != 0) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x00a45260 _FUN_00a45260@4 size=65
// RELOC: 0x2 REL32 _FUN_00a45100
// RELOC: 0x8 DIR32 _g_exe_00caab17
// RELOC: 0x12 DIR32 _g_exe_00ccc2d0
// RELOC: 0x18 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x1e DIR32 _g_exe_00caab17
// RELOC: 0x34 DIR32 _g_exe_00ccc2d0
// RELOC: 0x3a DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00a45260(u8 value) {
    Singleton* p = (Singleton*)FUN_00a45100();
    if (g_exe_00caab17 != 0) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m1e3 = value;
    if (g_exe_00caab17 != 0) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x00a46ca0 _FUN_00a46ca0@4 size=65
// RELOC: 0x2 REL32 _FUN_00a45100
// RELOC: 0x8 DIR32 _g_exe_00caab17
// RELOC: 0x12 DIR32 _g_exe_00ccc2d0
// RELOC: 0x18 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x1e DIR32 _g_exe_00caab17
// RELOC: 0x34 DIR32 _g_exe_00ccc2d0
// RELOC: 0x3a DIR32 __imp__LeaveCriticalSection@4
extern "C" void __stdcall FUN_00a46ca0(s32 value) {
    Singleton* p = (Singleton*)FUN_00a45100();
    if (g_exe_00caab17 != 0) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    p->m488 = value;
    if (g_exe_00caab17 != 0) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
}

// FUNCTION: SpinTires.exe 0x00a448d0 _FUN_00a448d0 size=55
// RELOC: 0x2 REL32 _FUN_00a45100
// RELOC: 0x8 DIR32 _g_exe_00caab17
// RELOC: 0x12 DIR32 _g_exe_00ccc2d0
// RELOC: 0x18 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x1e DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" void* __cdecl FUN_00a448d0() {
    Singleton* p = (Singleton*)FUN_00a45100();
    if (g_exe_00caab17 != 0) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    void* value = p->m04;
    if (g_exe_00caab17 != 0) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    return value;
}

// FUNCTION: SpinTires.exe 0x00a45500 _FUN_00a45500 size=73
// RELOC: 0x2 REL32 _FUN_00a45100
// RELOC: 0x8 DIR32 _g_exe_00caab17
// RELOC: 0x12 DIR32 _g_exe_00ccc2d0
// RELOC: 0x18 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x1e DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" bool __cdecl FUN_00a45500() {
    Singleton* p = (Singleton*)FUN_00a45100();
    if (g_exe_00caab17 != 0) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    Sub8* sub = p->m08;
    if (g_exe_00caab17 != 0) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    if (sub != 0) {
        return sub->m44 != (s32)0x80000000;
    }
    return 1;
}

// FUNCTION: SpinTires.exe 0x00a44810 _FUN_00a44810 size=68
// RELOC: 0x2 REL32 _FUN_00a45100
// RELOC: 0x8 DIR32 _g_exe_00caab17
// RELOC: 0x12 DIR32 _g_exe_00ccc2d0
// RELOC: 0x18 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x1e DIR32 _g_exe_00caab17
// RELOC: 0x29 DIR32 _g_exe_00ccc2d0
// RELOC: 0x2f DIR32 __imp__LeaveCriticalSection@4
extern "C" bool __cdecl FUN_00a44810() {
    Singleton* p = (Singleton*)FUN_00a45100();
    if (g_exe_00caab17 != 0) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    Sub8* sub = p->m08;
    if (g_exe_00caab17 != 0) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    if (sub == 0) {
        return true;
    }
    return sub->m30;
}

// FUNCTION: SpinTires.exe 0x00a45d70 _FUN_00a45d70 size=72
// RELOC: 0x2 REL32 _FUN_00a45100
// RELOC: 0x8 DIR32 _g_exe_00caab17
// RELOC: 0x12 DIR32 _g_exe_00ccc2d0
// RELOC: 0x18 DIR32 __imp__EnterCriticalSection@4
// RELOC: 0x24 DIR32 _g_exe_00caab17
// RELOC: 0x2c DIR32 _g_exe_00ccc2d0
// RELOC: 0x32 DIR32 __imp__LeaveCriticalSection@4
// RELOC: 0x3f REL32 _FUN_008bab28
extern "C" void __cdecl FUN_00a45d70() {
    Singleton* p = (Singleton*)FUN_00a45100();
    if (g_exe_00caab17 != 0) {
        EnterCriticalSection(g_exe_00ccc2d0);
    }
    u8* dst = p->m4d8;
    if (g_exe_00caab17 != 0) {
        LeaveCriticalSection(g_exe_00ccc2d0);
    }
    FUN_008bab28(dst, 0, 0x100);
}

// FUNCTION: SpinTires.exe 0x00a44fa0 _FUN_00a44fa0 size=31
// RELOC: 0x8 REL32 _FUN_00a44860
// RELOC: 0xf DIR32 __imp__GetClientRect@8
extern "C" int __cdecl FUN_00a44fa0() {
    RectL rect;
    GetClientRect(FUN_00a44860(), &rect);
    return rect.bottom - rect.top;
}

// FUNCTION: SpinTires.exe 0x00a44fc0 _FUN_00a44fc0 size=30
// RELOC: 0x8 REL32 _FUN_00a44860
// RELOC: 0xf DIR32 __imp__GetClientRect@8
extern "C" int __cdecl FUN_00a44fc0() {
    RectL rect;
    GetClientRect(FUN_00a44860(), &rect);
    return rect.right - rect.left;
}

// FUNCTION: SpinTires.exe 0x00a450e0 _FUN_00a450e0 size=28
// RELOC: 0x3 DIR32 _g_exe_00ccc654
// RELOC: 0xc REL32 _FUN_00567aa0
// RELOC: 0x12 DIR32 _g_exe_00ccc654
extern "C" void __cdecl FUN_00a450e0() {
    void* p = g_exe_00ccc654;
    if (p != 0) {
        FUN_00567aa0();
        g_exe_00ccc654 = 0;
    }
}

// FUNCTION: SpinTires.exe 0x00a423e0 _FUN_00a423e0 size=61
// RELOC: 0x1 DIR32 _g_exe_00ccf268
// RELOC: 0xa DIR32 _g_exe_00c2b6f4
// RELOC: 0x10 DIR32 __imp__LoadLibraryW@4
// RELOC: 0x19 DIR32 _g_exe_00c2b710
// RELOC: 0x20 DIR32 __imp__GetProcAddress@8
// RELOC: 0x25 DIR32 _g_exe_00ccf268
// RELOC: 0x2c DIR32 _g_exe_00ccf268
extern "C" void __cdecl FUN_00a423e0(u8 enable) {
    if (g_exe_00ccf268 == 0) {
        void* module = LoadLibraryW(g_exe_00c2b6f4);
        if (module != 0) {
            g_exe_00ccf268 = GetProcAddress(module, g_exe_00c2b710);
        }
        if (g_exe_00ccf268 == 0) {
            return;
        }
    }
    ((void(__stdcall*)(int))g_exe_00ccf268)(enable);
}

// ---------------------------------------------------------------------------
// Lazy accessor thunks: initialise once, then tail-call a global entry point.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00a43ae0 _FUN_00a43ae0 size=23
// RELOC: 0xa DIR32 _g_exe_00ccc6fc
extern "C" int __cdecl FUN_00a43ae0() {
    if (FUN_00a436c0()) {
        int(__cdecl* fn)() = g_exe_00ccc6fc;
        if (fn != 0) {
            return fn();
        }
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x00a43b00 _FUN_00a43b00@4 size=23
// RELOC: 0xa DIR32 _g_exe_00ccc6f8
extern "C" void __stdcall FUN_00a43b00(int a) {
    if (FUN_00a436c0()) {
        void(__stdcall* fn)(int) = g_exe_00ccc6f8;
        if (fn != 0) {
            fn(a);
        }
    }
}

// FUNCTION: SpinTires.exe 0x00a43b20 _FUN_00a43b20 size=23
// RELOC: 0xa DIR32 _g_exe_00ccc6f4
extern "C" int __cdecl FUN_00a43b20() {
    if (FUN_00a436c0()) {
        int(__cdecl* fn)() = g_exe_00ccc6f4;
        if (fn != 0) {
            return fn();
        }
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x00a43b40 _FUN_00a43b40@8 size=23
// RELOC: 0xa DIR32 _g_exe_00ccc6f0
extern "C" void __stdcall FUN_00a43b40(int a, int b) {
    if (FUN_00a436c0()) {
        void(__stdcall* fn)(int, int) = g_exe_00ccc6f0;
        if (fn != 0) {
            fn(a, b);
        }
    }
}

// FUNCTION: SpinTires.exe 0x00a43b60 _FUN_00a43b60@8 size=23
// RELOC: 0xa DIR32 _g_exe_00ccc6ec
extern "C" void __stdcall FUN_00a43b60(int a, int b) {
    if (FUN_00a436c0()) {
        void(__stdcall* fn)(int, int) = g_exe_00ccc6ec;
        if (fn != 0) {
            fn(a, b);
        }
    }
}

// FUNCTION: SpinTires.exe 0x00a43b80 _FUN_00a43b80 size=24
// RELOC: 0xa DIR32 _g_exe_00ccc6e8
extern "C" int __cdecl FUN_00a43b80() {
    if (FUN_00a436c0()) {
        int(__cdecl* fn)() = g_exe_00ccc6e8;
        if (fn != 0) {
            return fn();
        }
    }
    return -1;
}

// FUNCTION: SpinTires.exe 0x00a43ba0 _FUN_00a43ba0@8 size=26
// RELOC: 0xa DIR32 _g_exe_00ccc6e4
extern "C" int __stdcall FUN_00a43ba0(int a, int b) {
    if (FUN_00a436c0()) {
        int(__stdcall* fn)(int, int) = g_exe_00ccc6e4;
        if (fn != 0) {
            return fn(a, b);
        }
    }
    return -1;
}

// FUNCTION: SpinTires.exe 0x00a43bc0 _FUN_00a43bc0 size=26
// RELOC: 0xa DIR32 _g_exe_00ccc6e0
extern "C" int __cdecl FUN_00a43bc0() {
    if (FUN_00a436c0()) {
        int(__stdcall* fn)(int) = g_exe_00ccc6e0;
        if (fn != 0) {
            return fn(0x20);
        }
    }
    return 0;
}

// ---------------------------------------------------------------------------
// Empty bodies (1-byte `ret`).
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x00a43790 _empty_a43790 size=1
extern "C" void empty_a43790() {
}

// FUNCTION: SpinTires.exe 0x00a437a0 _empty_a437a0 size=1
extern "C" void empty_a437a0() {
}

// FUNCTION: SpinTires.exe 0x00a4b9f0 _empty_a4b9f0 size=1
extern "C" void empty_a4b9f0() {
}

// FUNCTION: SpinTires.exe 0x00a4ba00 _empty_a4ba00 size=1
extern "C" void empty_a4ba00() {
}

} // namespace exe_ay

// ---------------------------------------------------------------------------
// LTCG custom-register blockers in this range (not expressible with a
// standard C++ ABI in single-TU .obj mode; documented, not forced):
//
//   0x00a4c0d0 (92 B)  ecx=colour, eax=out (sret output pointer arrives in
//                      EAX; body does `fstps (%eax)`, `fstps 0x4(%eax)`, ...).
//                      First differing instruction: `fstps (%eax)` - the
//                      output pointer is a live-in EAX, no standard ABI (even
//                      __thiscall sret) places it there.
//   0x00a4cbc0 (63 B)  ecx=this, eax=index (live-in: `incl %eax` before any
//                      write to eax, then used as `[ecx+eax*4]` index).
//                      First differing instruction: `incl %eax`.
//   0x00a5d3c0 (118 B) ecx=src bytes, eax=out, [esp+4]=float scale
//                      (`fstps (%eax)` / `fstps 0x4(%eax)` / `fstps 0x8(%eax)`).
//                      First differing instruction: `fstps (%eax)`.
// ---------------------------------------------------------------------------
