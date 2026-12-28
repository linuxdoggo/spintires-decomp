#include "exe/exe_bd.h"

#include <math.h>

using namespace exe_bd;

// ---------------------------------------------------------------------------
// Referenced globals (SpinTires.exe base 0x00400000; addresses pinned by the
// // RELOC: annotations below).
// ---------------------------------------------------------------------------
extern "C" SrcString* g_BD_SharedString;  // SpinTires.exe 0x00ccc4e8
extern "C" char g_BD_EmptyString;          // SpinTires.exe 0x00cce5ec
extern "C" IUnknown* g_BD_Unknown;         // SpinTires.exe 0x00ccc4e0

// Threshold constants and names used by the time-of-day picker at 0xaf3300.
extern "C" float g_BD_F1;    // SpinTires.exe 0x00c3e3a4
extern "C" float g_BD_F2;    // SpinTires.exe 0x00c3e3a8
extern "C" float g_BD_F3;    // SpinTires.exe 0x00c3e3ac
extern "C" double g_BD_D1;   // SpinTires.exe 0x00c56e20
extern "C" char g_BD_Str1[]; // SpinTires.exe 0x00c3f258
extern "C" char g_BD_Str2[]; // SpinTires.exe 0x00c3f26c
extern "C" char g_BD_Str3[]; // SpinTires.exe 0x00c3f2a0
extern "C" char g_BD_Str4[]; // SpinTires.exe 0x00c3f27c
extern "C" char g_BD_Str5[]; // SpinTires.exe 0x00c3f290

// Process-wide state: a pointer to BdState lives at 0x00ccf03c and is fetched
// through the small accessor at 0x0043e730.
extern "C" BdState** FUN_0043e730();
extern "C" BdRoot** FUN_00414770();
extern "C" void FUN_004a7a00();
extern "C" void FUN_00a93c60();

namespace exe_bd {

// ---------------------------------------------------------------------------
// Compiled copy of the CRT sqrtf: an 8-byte-aligned double temporary feeds
// the x87 sqrt helper, so the frame is realigned with `and esp,-8` and the
// float result round-trips through [esp+4].
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00ae4990 _FUN_00ae4990 size=29
// RELOC: 0xd REL32 __CIsqrt
extern "C" float __cdecl FUN_00ae4990(float x) {
    __declspec(align(8)) double d = (double)x;
    return (float)sqrt(d);
}

// ---------------------------------------------------------------------------
// Flag byte at +0x88: the int argument is unused, but it is still passed on
// the stack, so the callee pops it (ret 4).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00afb5c0 ?SetFlag@FlagByte@exe_bd@@QAEXH@Z size=10
void FlagByte::SetFlag(int) {
    m_flag = 1;
}

// ---------------------------------------------------------------------------
// Fill *this with the shared string's data pointer (null when there is no
// shared string) and return the static empty string.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00af3360 ?GetShared@OutPtr@exe_bd@@QAEPADXZ size=43
// RELOC: 0x1 DIR32 _g_BD_SharedString
// RELOC: 0x1b DIR32 _g_BD_EmptyString
// RELOC: 0x26 DIR32 _g_BD_EmptyString
char* OutPtr::GetShared() {
    SrcString* s = g_BD_SharedString;
    m_ptr = 0;
    if (s != 0) {
        if (s->m_capacity >= 8) {
            m_ptr = s->m_heap;
            return &g_BD_EmptyString;
        }
        m_ptr = s->m_buf;
    }
    return &g_BD_EmptyString;
}

// ---------------------------------------------------------------------------
// Wide-character bounded copy: copies at most `capacity` units from `src`
// (stopping at a null or after `srcLen` units), always null-terminates, and
// reports the number of units written. Returns 0 on success or
// 0x8007007a (ERROR_INSUFFICIENT_BUFFER) when the destination filled up.
// ---------------------------------------------------------------------------

// NEAR MISS (documented residue, not annotated): SpinTires.exe 0x00af3880,
// 85B, best 90.0%. Identical in structure to the matched copy at 0xb1ec90 in
// unit exe/exe_be; only the prologue loads differ (target loads src into EBX
// and max into EBP before the loop test, this build sinks both loads below
// `test ecx, ecx`).
s32 __fastcall CopyWideN(u32 count, wchar_t* dst, u32* out, const wchar_t* src, u32 max) {
    s32 hr = 0;
    u32 copied = 0;
    while (count && max && *src != 0) {
        *dst++ = *src++;
        --count;
        --max;
        ++copied;
    }
    if (count == 0) {
        --dst;
        --copied;
        hr = 0x8007007a;
    }
    *dst = 0;
    if (out) {
        *out = copied;
    }
    return hr;
}

bool BdEntryVec::empty() const {
    return ((m_end - m_begin) & 0xfffffffc) == 0;
}

int BdEntryVec::size() const {
    return (m_end - m_begin) >> 2;
}

// NEAR MISS (documented residue, not annotated): SpinTires.exe 0x00ae4c20,
// 92B, best 56.5%. The target shares one epilogue and compares the first
// argument against AL (`cmp [esp+8], al`); this build pushes ESI late and
// folds the vector size test into `and ecx, 0xfffffff0; cmp ecx, 0x20`
// instead of the target's `sar esi, 2; sub esi, 2`.
BdChild* BdChild::Find(char a, char b) {
    BdChild* result = m_4e8;
    if (result == 0) {
        BdChild* q = m_458;
        if (q != 0 && a != 0) {
            result = q->Find(0, 0);
        }
    }
    if (result != 0) {
        if (b != 0) {
            BdChild* child = result->m_454;
            if (child != 0) {
                BdEntryVec* v = child->m_vec;
                if (!v->empty() && v->size() != 2) {
                    result = child;
                }
            }
        }
    }
    return result;
}

// ---------------------------------------------------------------------------
// Clears the owned object pointer and reports success (char result, two
// stack arguments).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00afb660 _FUN_00afb660@8 size=19
// RELOC: 0x1 REL32 _FUN_0043e730
extern "C" char __stdcall FUN_00afb660(int, int) {
    (*FUN_0043e730())->m_3c = 0;
    return 0;
}

// ---------------------------------------------------------------------------
// Time-of-day name picker: compares a float time against threshold
// constants (one of them a double) and returns one of five string literals.
// ---------------------------------------------------------------------------

// NEAR MISS (documented residue, not annotated): SpinTires.exe 0x00af3300,
// 92B, best 60.0%. Target compares the running ST(0) directly against the
// F2/F3 memory operands (`fcomp dword ptr [...]`); this build reloads them
// (`fld [...]; fcompp`), and the F3 tail is if-converted instead of branched.
extern "C" char* __cdecl FUN_00af3300(float t) {
    if (g_BD_F1 < t) {
        if (t < g_BD_F2) {
            return g_BD_Str1;
        }
        return g_BD_Str2;
    }
    if (!(t < g_BD_D1)) {
        return g_BD_Str3;
    }
    if (g_BD_F3 < t) {
        return g_BD_Str4;
    }
    return g_BD_Str5;
}

} // namespace exe_bd

// ---------------------------------------------------------------------------
// Empty functions: a bare ret (or ret 4 for the one-argument stdcall stub).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00af3290 _FUN_00af3290 size=1
extern "C" void FUN_00af3290() {}

// FUNCTION: SpinTires.exe 0x00af32a0 _FUN_00af32a0 size=1
extern "C" void FUN_00af32a0() {}

// FUNCTION: SpinTires.exe 0x00af32b0 _FUN_00af32b0 size=1
extern "C" void FUN_00af32b0() {}

// FUNCTION: SpinTires.exe 0x00af32c0 _FUN_00af32c0 size=1
extern "C" void FUN_00af32c0() {}

// FUNCTION: SpinTires.exe 0x00af32d0 _FUN_00af32d0 size=1
extern "C" void FUN_00af32d0() {}

// FUNCTION: SpinTires.exe 0x00af32e0 _FUN_00af32e0 size=1
extern "C" void FUN_00af32e0() {}

// FUNCTION: SpinTires.exe 0x00af32f0 _FUN_00af32f0 size=1
extern "C" void FUN_00af32f0() {}

// FUNCTION: SpinTires.exe 0x00ae0740 _FUN_00ae0740@4 size=3
extern "C" void __stdcall FUN_00ae0740(int) {}

// ---------------------------------------------------------------------------
// State accessors around FUN_0043e730 (BdState* stored at 0x00ccf03c).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00af3ae0 _FUN_00af3ae0 size=22
// RELOC: 0x1 REL32 _FUN_0043e730
extern "C" void __cdecl FUN_00af3ae0(char flag) {
    BdState* s = *FUN_0043e730();
    if (flag) {
        ++s->m_refcount;
    } else {
        --s->m_refcount;
    }
}

// FUNCTION: SpinTires.exe 0x00af3b00 _FUN_00af3b00 size=13
// RELOC: 0x1 REL32 _FUN_0043e730
extern "C" int* __cdecl FUN_00af3b00() {
    return &(*FUN_0043e730())->m_8c;
}

// FUNCTION: SpinTires.exe 0x00af3b10 _FUN_00af3b10 size=33
// RELOC: 0x1 REL32 _FUN_0043e730
extern "C" char __cdecl FUN_00af3b10(char flag) {
    BdState* s = *FUN_0043e730();
    if (flag && s->m_flag8b == 0) {
        return 0;
    }
    return s->m_flag89;
}

// FUNCTION: SpinTires.exe 0x00af3b40 _FUN_00af3b40 size=17
// RELOC: 0x1 REL32 _FUN_0043e730
extern "C" int __cdecl FUN_00af3b40() {
    return (u32)(*FUN_0043e730())->m_refcount > 0;
}

// FUNCTION: SpinTires.exe 0x00af3b60 _FUN_00af3b60 size=28
// RELOC: 0x1 REL32 _FUN_0043e730
extern "C" void __cdecl FUN_00af3b60(char a, char b) {
    BdState* s = *FUN_0043e730();
    s->m_flag8a = a;
    s->m_flag8b = b;
}

// FUNCTION: SpinTires.exe 0x00af3b80 _FUN_00af3b80 size=14
// RELOC: 0x1 REL32 _FUN_0043e730
extern "C" char __cdecl FUN_00af3b80() {
    return (*FUN_0043e730())->m_flag8a;
}

// FUNCTION: SpinTires.exe 0x00af3b90 _FUN_00af3b90 size=24
// RELOC: 0x1 REL32 _FUN_0043e730
extern "C" char* __cdecl FUN_00af3b90() {
    BdString* str = &(*FUN_0043e730())->m_str;
    if (str->m_capacity >= 0x10) {
        return str->m_heap;
    }
    return str->m_buf;
}

// FUNCTION: SpinTires.exe 0x00af3bb0 _FUN_00af3bb0 size=14
// RELOC: 0x1 REL32 _FUN_0043e730
extern "C" char __cdecl FUN_00af3bb0() {
    return (*FUN_0043e730())->m_flag88;
}

// FUNCTION: SpinTires.exe 0x00af3c20 _FUN_00af3c20 size=11
// RELOC: 0x1 REL32 _FUN_0043e730
extern "C" int __cdecl FUN_00af3c20() {
    return (*FUN_0043e730())->m_30;
}

// FUNCTION: SpinTires.exe 0x00af3c30 _FUN_00af3c30 size=11
// RELOC: 0x1 REL32 _FUN_0043e730
extern "C" int __cdecl FUN_00af3c30() {
    return (*FUN_0043e730())->m_28;
}

// ---------------------------------------------------------------------------
// Resets the shared string pointer and tail-calls the cleanup routine.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00af7040 _FUN_00af7040 size=15
// RELOC: 0x2 DIR32 _g_BD_SharedString
// RELOC: 0xb REL32 _FUN_004a7a00
extern "C" void __cdecl FUN_00af7040() {
    g_BD_SharedString = 0;
    FUN_004a7a00();
}

// ---------------------------------------------------------------------------
// Pairs of "release the owned object, remember the new mode" helpers.
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00af3bc0 _FUN_00af3bc0 size=40
// RELOC: 0x2 REL32 _FUN_0043e730
extern "C" void __cdecl FUN_00af3bc0() {
    BdState* s = *FUN_0043e730();
    BdObj* p = s->m_3c;
    s->m_40 = 0;
    s->m_41 = 1;
    if (p != 0) {
        p->Release(1);
        s->m_3c = 0;
    }
}

// FUNCTION: SpinTires.exe 0x00af3bf0 _FUN_00af3bf0 size=40
// RELOC: 0x2 REL32 _FUN_0043e730
extern "C" void __cdecl FUN_00af3bf0() {
    BdState* s = *FUN_0043e730();
    BdObj* p = s->m_3c;
    s->m_40 = 1;
    s->m_41 = 0;
    if (p != 0) {
        p->Release(1);
        s->m_3c = 0;
    }
}

// ---------------------------------------------------------------------------
// Drops the global interface pointer (releasing it) and calls the next
// teardown step. The int argument is unused but stack-passed (ret 4).
// ---------------------------------------------------------------------------

// FUNCTION: SpinTires.exe 0x00afc010 _FUN_00afc010@4 size=35
// RELOC: 0x1 DIR32 _g_BD_Unknown
// RELOC: 0x13 DIR32 _g_BD_Unknown
// RELOC: 0x1c REL32 _FUN_00a93c60
extern "C" void __stdcall FUN_00afc010(int) {
    IUnknown* p = g_BD_Unknown;
    if (p != 0) {
        p->lpVtbl->Release(p);
        g_BD_Unknown = 0;
    }
    FUN_00a93c60();
}

// NEAR MISS (documented residue, not annotated): SpinTires.exe 0x00af40b0,
// 50B, best 91.6%. The target opens with `cmp dword ptr [eax], 0`
// (memory compare of the table pointer) and reloads it before the
// `-4` adjustment; this build loads it once into a register
// (`mov eax, [eax]; test eax, eax`) and reuses it.
extern "C" int __cdecl FUN_00af40b0(int index) {
    BdRoot** g = FUN_00414770();
    if (*g == 0) {
        return 0;
    }
    BdListNode* node = (*g)->m_first;
    BdContainer* c = node != 0 ? (BdContainer*)((char*)node - 4) : 0;
    BdItem* item = c->m_holder->m_begin[index];
    if (item == 0) {
        return 0;
    }
    return item->m_210;
}

// ---------------------------------------------------------------------------
// 16-byte vector forwarded to FUN_0040be70, whose two arguments travel in
// ECX/EDX (__fastcall). The 8-byte-aligned temporary is two doubles.
// ---------------------------------------------------------------------------

extern "C" void __fastcall FUN_0040be70(void* self, void* vec);

struct Vec4 { double m_x; double m_y; };

// FUNCTION: SpinTires.exe 0x00af6050 _FUN_00af6050@12 size=57
// RELOC: 0x2f REL32 @FUN_0040be70@8
extern "C" void __stdcall FUN_00af6050(int unused, void** self, Vec4* v) {
    __declspec(align(8)) Vec4 tmp = *v;
    FUN_0040be70(*self, &tmp);
}

// ---------------------------------------------------------------------------
// Same vector forward, then a "set mode 4 and notify" step on the sub-object
// at +0x08 of the target object.
// ---------------------------------------------------------------------------

struct BdModeSubVtbl {
    u8 m_pad00[0x0c];   // +0x00..+0x0b
    void (__thiscall* m_notify)(void* self);  // +0x0c
};

struct BdModeSub {
    BdModeSubVtbl* m_vtbl;  // +0x00
    u8 m_pad04[0x1c];       // +0x04..+0x1f
    int m_mode;            // +0x20
};
DECOMP_OFFSET_ASSERT(BdModeSub, m_vtbl, 0x00);
DECOMP_OFFSET_ASSERT(BdModeSub, m_mode, 0x20);

struct BdModeObj {
    u8 m_pad00[0x08];   // +0x00..+0x07
    BdModeSub m_sub;    // +0x08
};
DECOMP_OFFSET_ASSERT(BdModeObj, m_sub, 0x08);

// FUNCTION: SpinTires.exe 0x00af6090 _FUN_00af6090@12 size=86
// RELOC: 0x32 REL32 @FUN_0040be70@8
extern "C" void __stdcall FUN_00af6090(int unused, BdModeObj** self, Vec4* v) {
    __declspec(align(8)) Vec4 tmp = *v;
    FUN_0040be70(*self, &tmp);
    BdModeSub* sub = &(*self)->m_sub;
    if (sub->m_mode != 4) {
        sub->m_mode = 4;
        sub->m_vtbl->m_notify(sub);
    }
}

// ---------------------------------------------------------------------------
// Documented residue for this range (0x00ae0000..0x00afffff, 229 functions in
// analysis/SpinTires.exe/functions.tsv). This unit reconstructs 23 of them
// (571 bytes). The rest are /GL + /LTCG output that a single-TU cl.exe /c
// build cannot express with standard C++ ABIs. Families with concrete
// evidence:
//
// LTCG call sites that only move arguments into ECX/EDX are expressible as
// real __fastcall calls and are reconstructed (0x00af6050, 0x00af6090);
// sites that read EAX/EBX/ESI/EDI/EBP before writing them are not.
//
// LTCG custom-register inputs (a register is read before any write; the
// exe has no PE .reloc, so callers cannot be re-derived either):
//   0x00ae0750  ecx=in, eax=out struct
//   0x00ae0770  eax=object
//   0x00ae1350/0x00ae1370  eax=object (identical bodies, ICF pair)
//   0x00ae2f90  eax=object
//   0x00ae3050  eax=value, esi=out
//   0x00ae48d0..0x00ae4e50 (13 helpers)  eax=object
//   0x00ae49b0  eax=object
//   0x00ae4da0  eax=object, esi=out
//   0x00ae5d30  eax=preserved value
//   0x00af3580  al=cursor value
//   0x00af35a0/0x00af35d0  eax=object, cl=selector
//   0x00af3640  eax=selector, edx=out1, edi=out2, esi=table (x87)
//   0x00af3870  eax=index
//   0x00af4650  eax=value
//
// 8-byte-aligned frames (`push ebp; mov ebp,esp; and esp,-8`) without an
// 8-byte local that would justify them: 0x00ae30e0, 0x00ae5ca0, 0x00af4620,
// 0x00afc290.
//
// x87-convention CRT wrappers (float argument/result travels in st(0),
// argument not pushed): 0x00ae4990 is the reproducible form and is matched;
// the `fcom st(0), mem` selects elsewhere have no C++ spelling.
//
// SEH / compiler-generated frames (static initializers, constructors with
// sub-objects): 0x00ae1a60, 0x00ae5c40, 0x00af40f0, 0x00af90c0. The pushed
// exception handler is a section-relative label, which cannot be named from
// source.
//
// Shared tail: 0x00afbe70 jumps into 0x00afbfff, the middle of another
// function (LTCG tail merge); clean C++ cannot jump across function
// boundaries.
// ---------------------------------------------------------------------------
