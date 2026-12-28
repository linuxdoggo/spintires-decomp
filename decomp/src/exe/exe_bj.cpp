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
    // Alias m_begin so its address (not just its value) stays live across the
    // handler call; the bounds expressions still re-read the table.
    Elem60*& begin = g_records->m_begin;
    if (i >= (u32)(g_records->m_end - g_records->m_begin))
        g_checkHandler();
    Elem60& a = begin[i];
    if (j >= (u32)(g_records->m_end - g_records->m_begin))
        g_checkHandler();
    Elem60& b = begin[j];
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

// FUNCTION: SpinTires.exe 0x00ba0e10 ?Yield@exe_bj@@YAHPAUYieldState@1@@Z size=60
// RELOC: 0x1a DIR32 g_BJ_00cad754
// RELOC: 0x20 REL32 _FUN_00a344e0
extern "C" void __cdecl FUN_00a344e0(YieldState* L, const char* fmt, ...);
extern "C" const char g_BJ_00cad754[];

int Yield(YieldState* L) {
    int n = L->m_top - L->m_base;
    if (L->m_nested > L->m_nestedBase)
        FUN_00a344e0(L, g_BJ_00cad754);
    L->m_base = L->m_top - n;
    L->m_status = 1;
    return -1;
}

// FUNCTION: SpinTires.exe 0x00ba45d0 ?BuildLookAt@CameraPose@exe_bj@@QAEPAUMatrix4@2@PAU32@@Z size=60
// RELOC: 0x09 DIR32 _g_BJ_00cb5af8
// RELOC: 0x12 DIR32 _g_BJ_00ccccc0
// RELOC: 0x18 REL32 _sub_00594e1c@16
// RELOC: 0x1f REL32 _sub_00594e16@8
extern "C" Matrix4* __stdcall sub_00594e1c(Matrix4* out, const Vec3* eye, const Vec3* at, const Vec3* up);
extern "C" Matrix4* __stdcall sub_00594e16(Matrix4* out, const Matrix4* in);

Matrix4* CameraPose::BuildLookAt(Matrix4* out) {
    sub_00594e1c(out, &g_BJ_00ccccc0, &m_target, &g_BJ_00cb5af8);
    sub_00594e16(out, out);
    out->m[12] = m_position[0];
    out->m[13] = m_position[1];
    out->m[14] = m_position[2];
    return out;
}

}  // namespace exe_bj

// ---------------------------------------------------------------------------
// Near matches (kept, documented, not forced):
//
//   0x00bb65a0 ?DispatchTwo@exe_bj@@YGXHH@Z  33 B  64.1%
//     LTCG home-slot residue.  The target opens with a dead 4-byte slot
//     (`push ecx` ... `pop ecx`) and reaches its own arguments through it
//     (`mov ecx,[esp+8]` / `mov edx,[esp+0xc]` instead of [esp+4]/[esp+8]).
//     It also tests the getter result in memory (`cmp dword ptr [eax],0`)
//     and reloads it for the call (`mov eax,[eax]`), where the base keeps it
//     in a register (`mov eax,[eax]; test eax,eax`).  Ordinary spellings
//     (early return, pointer-to-pointer view, local/struct copy, field
//     reference) all keep the value in a register and allocate no slot.
//
//   0x00bbc960 ?VerifyInit@exe_bj@@YAXXZ  25 B  77.2%
//     Same dead home slot (`push ecx` ... `pop ecx`) plus `add esp,4` after
//     the cdecl error call, where the base folds the cleanup into `pop ecx`.
//     The slot is never stored to; every ordinary source spelling (locals,
//     early return, reference, empty-ctor object) folds it away in a
//     single-TU build, so this is LTCG ABI residue.
//
//   0x00ba2e30 ?CompareRecords@exe_bj@@YA_NII@Z  206 B  50.5%
//     Best source aliases m_begin through a reference so `&table->m_begin`
//     survives the handler call in ebx (target `lea ebx,[edi+0xc]` ...
//     `mov edx,[ebx]`) and keeps the bounds expression re-reading the table.
//     Register/schedule residue: the target keeps the handler in ebp
//     (`mov ebp,[0xbeb5ac]` early, `call ebp`) while the base calls
//     `dword ptr [g_checkHandler]`, and the target holds i in esi and the
//     table in edi where the base swaps those two registers.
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
//
//   0x00ba9c20  97 B  `new` expression with an EH frame.  Standard ABI at
//                      entry (`__thiscall`, one stack arg, `ret 4`), and the
//                      SEH frame itself is reproducible, but the constructor
//                      call is cdecl in the target (`push arg; push p;
//                      call ctor`) because LTCG moved the ctor's `this` to
//                      the stack; a single-TU base always emits `mov
//                      ecx,eax; call ctor`.  Best base (a member factory
//                      returning `new T(arg)`, ctor out of line) reaches
//                      54.5%.  The target has no /GS cookie here, so the
//                      cookie push is a second, separately fixable
//                      difference (it disappears with /GS-) that still
//                      leaves the ctor call unable to match.
// ---------------------------------------------------------------------------
