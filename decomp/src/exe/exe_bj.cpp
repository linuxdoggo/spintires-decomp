#include "exe/exe_bj.h"
#include <math.h>

// ---------------------------------------------------------------------------
// SpinTires.exe 0x00ba0000..0x00bbffff (unit exe/exe_bj).
//
// Mostly /GL + /LTCG code. The functions below all use a standard ABI; the
// custom-register ones surveyed in this range are listed at the end.
// ---------------------------------------------------------------------------

namespace exe_bj {

// FUNCTION: SpinTires.exe 0x00ba4260 ?Disable@StateThing@exe_bj@@QAEXH@Z size=42
// RELOC: 0x14 DIR32 g_notifier
void StateThing::Disable(int) {
    m_enabled = 0;
    if (!m_locked && g_notifier)
        g_notifier->Slot2(this);
}

// FUNCTION: SpinTires.exe 0x00ba4290 ?Enable@StateThing@exe_bj@@QAEXH@Z size=42
// RELOC: 0x14 DIR32 g_notifier
void StateThing::Enable(int) {
    m_enabled = 1;
    if (!m_locked && g_notifier)
        g_notifier->Slot1(this);
}

// FUNCTION: SpinTires.exe 0x00ba0d00 ?Init@exe_bj@@YAHPAUBumpArena@1@@Z size=53
int Init(BumpArena* a) {
    BumpBlock* b = a->m_bump;
    b->m_owner = a;
    b->m_size = 8;
    a->m_bump = (BumpBlock*)((char*)a->m_bump + 16);
    if (a->m_owner->m_arena == a) {
        a->m_bump->m_size = 0;
        a->m_bump = (BumpBlock*)((char*)a->m_bump + 16);
    }
    return 1;
}

// FUNCTION: SpinTires.exe 0x00ba5c00 ?RunAllChecked@exe_bj@@YAXXZ size=71
// RELOC: 0x01 DIR32 g_ifaceEnd
// RELOC: 0x07 DIR32 g_ifaceBegin
// RELOC: 0x18 DIR32 g_checkHandler
// RELOC: 0x23 DIR32 g_ifaceBegin
// RELOC: 0x32 DIR32 g_ifaceEnd
// RELOC: 0x38 DIR32 g_ifaceBegin
static inline u32 IfaceCount() {
    return ((char*)g_ifaceEnd - (char*)g_ifaceBegin) >> 2;
}

void RunAllChecked() {
    u32 i = 0;
    if (IfaceCount() <= i)
        return;
    void (*handler)() = g_checkHandler;
    do {
        if (i >= IfaceCount())
            handler();
        g_ifaceBegin[i]->v3();
        i++;
    } while (i < IfaceCount());
}

// FUNCTION: SpinTires.exe 0x00ba7280 ?ReleaseIndexed@exe_bj@@YGXPAUCursor@1@PAUSlotTable@1@@Z size=93
// RELOC: 0x4c DIR32 __imp__InterlockedDecrement@4
extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(long*);

void __stdcall ReleaseIndexed(Cursor* cursor, SlotTable* table) {
    s32 i = cursor->m_index;
    if (i == 0)
        return;
    if (RefObj* r = table->m_slots[i - 1]->m_ref) {
        r->m_refs += -1;
        if (r->m_refs == 0)
            r->Release(1);
        table->m_slots[i - 1]->m_ref = 0;
    }
    InterlockedDecrement(&table->m_slots[i - 1]->m_handle);
    cursor->m_index = 0;
}

// FUNCTION: SpinTires.exe 0x00ba4610 ?CopyFrom@PoseDst@exe_bj@@QAEXPAUPoseSrc@2@@Z size=93
void PoseDst::CopyFrom(PoseSrc* src) {
    IntVec3 t;
    t.x = FloatBits(src->m30);
    t.y = FloatBits(src->m34);
    t.z = FloatBits(src->m38);
    m48 = t;
    t.x = FloatBits(src->m20);
    t.y = FloatBits(src->m24);
    t.z = FloatBits(src->m28);
    m54 = t;
}

// FUNCTION: SpinTires.exe 0x00ba88c0 ?SqrtF@exe_bj@@YAMM@Z size=29
// RELOC: 0xd REL32 __CIsqrt
float SqrtF(float x) {
    __declspec(align(8)) double d = (double)x;
    return (float)sqrt(d);
}

// FUNCTION: SpinTires.exe 0x00ba88e0 ?InvSqrtF@exe_bj@@YAMM@Z size=41
// RELOC: 0xd REL32 __CIsqrt
float InvSqrtF(float x) {
    __declspec(align(8)) double d = (double)x;
    float s = sqrt(d);
    return 1.0f / s;
}

extern "C" float __cdecl FUN_00404520(float x);

// FUNCTION: SpinTires.exe 0x00babd90 ?CallMathWorker@exe_bj@@YAMM@Z size=17
// RELOC: 0x9 REL32 _FUN_00404520
float CallMathWorker(float x) {
    return FUN_00404520(x);
}

// FUNCTION: SpinTires.exe 0x00babdb0 ?ReciprocalOfMathWorker@exe_bj@@YAMM@Z size=30
// RELOC: 0xa REL32 _FUN_00404520
float ReciprocalOfMathWorker(float x) {
    float r = FUN_00404520(x);
    return 1.0f / r;
}

extern "C" Holder* __cdecl FUN_0043f580();
extern "C" void __stdcall FUN_00bb6080(void* p, int b, int a);

// Residue: target `push ecx` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x00bb65a0 ?DispatchTwo@exe_bj@@YGXHH@Z size=33
// RELOC: 0x2 REL32 _FUN_0043f580
// RELOC: 0x19 REL32 _FUN_00bb6080
void __stdcall DispatchTwo(int a, int b) {
    Holder* h = FUN_0043f580();
    if (h->m_ptr)
        FUN_00bb6080(h->m_ptr, b, a);
}

extern "C" bool __cdecl FUN_00bbb080();
extern "C" void __cdecl FUN_00a93890(const char* msg);
extern "C" const char g_BJ_00c3629c[];

// Residue: target `push ecx` vs base `<nop>` (register/schedule).
// FUNCTION: SpinTires.exe 0x00bbc960 ?VerifyInit@exe_bj@@YAXXZ size=25
// RELOC: 0x2 REL32 _FUN_00bbb080
// RELOC: 0xb DIR32 g_BJ_00c3629c
// RELOC: 0x10 REL32 _FUN_00a93890
void VerifyInit() {
    if (!FUN_00bbb080())
        FUN_00a93890(g_BJ_00c3629c);
}

// Residue: target `<nop>` vs base `mov ecx, [_g_records]` (register/schedule).
// FUNCTION: SpinTires.exe 0x00ba2e30 ?CompareRecords@exe_bj@@YA_NII@Z size=206
// RELOC: 0x09 DIR32 g_checkHandler
// RELOC: 0x10 DIR32 g_records
// RELOC: 0x38 DIR32 g_records
bool CompareRecords(u32 i, u32 j) {
    void (*handler)() = g_checkHandler;
    if (i >= (u32)(g_records->m_end - g_records->m_begin))
        handler();
    Elem60& a = g_records->m_begin[i];
    if (j >= (u32)(g_records->m_end - g_records->m_begin))
        handler();
    Elem60& b = g_records->m_begin[j];
    if (a.m30 != b.m30)
        return a.m30 < b.m30;
    if (a.m00 != b.m00)
        return a.m00 < b.m00;
    if (a.m04 != b.m04)
        return a.m04 < b.m04;
    if (a.m14 != b.m14)
        return a.m14 < b.m14;
    if (a.m20 != b.m20)
        return false;
    return a.m0C < b.m0C;
}

}  // namespace exe_bj

// ---------------------------------------------------------------------------
// Near matches (kept, documented, not forced):
//
//   0x00bb65a0 ?DispatchTwo@exe_bj@@YGXHH@Z  33 B  64.1%
//     The target keeps a dead 4-byte frame slot (`push ecx` ... `pop ecx`) and
//     tests the field in memory (`cmp dword ptr [eax],0`) before reloading it
//     (`mov eax,[eax]`).  Base emits `mov eax,[eax]; test eax,eax` and has no
//     frame slot; no source spelling tried (early return, reference to the
//     field, local copy) reproduces either.
//
//   0x00bbc960 ?VerifyInit@exe_bj@@YAXXZ  25 B  77.2%
//     Same dead frame slot (`push ecx` ... `pop ecx`) and a separate
//     `add esp,4` after the cdecl call, where the base folds the cleanup into
//     `pop ecx`.  The slot is never stored to in the target.
//
//   0x00ba2e30 ?CompareRecords@exe_bj@@YA_NII@Z  206 B  35.4%
//     Instruction multiset agrees but the target keeps the invalid-parameter
//     handler in ebp (`mov ebp,[0xbeb5ac]` hoisted before the first check) and
//     caches `&table->m_begin` in ebx (`lea ebx,[edi+0xc]`); the base calls
//     through memory and reloads the table pointer each time.
//
// LTCG custom-register functions surveyed and skipped (arguments arrive in
// eax/esi/edi/ebx or the struct-return pointer arrives in eax, which no
// standard C++ ABI can express in a single-TU cl.exe build):
//
//   0x00ba4200  81 B  out pointer in eax  (`mov ecx,[g]; mov [eax],ecx`)
//   0x00ba4310  88 B  out pointer in eax  (`sub esp,0xc` then direct stores)
//   0x00ba4450 109 B  out pointer in eax  (`flds 0x74(ecx)` ... `fstps (eax)`)
//   0x00ba0a60  20 B  first arg in eax    (`mov eax,[esp+4]; push ...; call`)
//   0x00ba0a80  20 B  first arg in eax
//   0x00ba0d40  86 B  object in esi       (`movzbl 0x6(esi),eax`)
//   0x00ba0da0  34 B  object in eax       (`mov eax,esi; ...`)
//   0x00ba2dc0  25 B  object in edx       (`or [edx+6],al`)
//   0x00ba2f00  75 B  object in eax + esi
//   0x00ba42c0  68 B  two register inputs (`mov eax,esi` / `mov ecx,edi`)
//   0x00ba43e0 101 B  two register inputs
//   0x00ba75d0 205 B  ecx + edx pointers plus stack args, caller-clean
//   0x00ba8970  79 B  index in eax, object in edi
//   0x00ba8910  94 B  index in eax, object in edi
//   0x00babdd0 138 B  object in eax, table in edi
//   0x00ba8ab0 159 B  object in eax
//   0x00ba9c20  97 B  eax input + SEH frame
// ---------------------------------------------------------------------------
