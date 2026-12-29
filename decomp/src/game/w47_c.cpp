// Game.dll Wave 47c: unclaimed standard-prologue functions in 0x100a0000..0x100fffff.
#include "decomp_macros.h"
#include <stdarg.h>

#pragma optimize("y", off)

extern "C" {


__declspec(dllimport) int __cdecl vsprintf_s(char* buffer, unsigned int sizeOfBuffer,
                                             const char* format, va_list argptr);
__declspec(dllimport) void __stdcall OutputDebugStringA(const char* lpOutputString);
__declspec(dllimport) int __cdecl fprintf(void* stream, const char* format, ...);
__declspec(dllimport) void* __cdecl __iob_func();
__declspec(dllimport) int __cdecl sprintf(char* buffer, const char* format, ...);

// ---- 0x100aa040: debug output ----
// FUNCTION: Game.dll 0x100aa040 _FUN_100aa040 size=55
// RELOC: 0x1f DIR32 __imp__vsprintf_s
// RELOC: 0x2f DIR32 __imp__OutputDebugStringA@4
void __cdecl FUN_100aa040(const char* format, ...) {
    char buffer[0xfd8];
    va_list args;
    va_start(args, format);
    vsprintf_s(buffer, 0xfd8, format, args);
    OutputDebugStringA(buffer);
}

// ---- 0x100d5d60: fprintf to stderr ----
char g_fmt_10105500[];
const char* __cdecl FUN_100d6330(int);

// FUNCTION: Game.dll 0x100d5d60 _FUN_100d5d60 size=40
// RELOC: 0x0d DIR32 _g_fmt_10105500
// RELOC: 0x13 DIR32 __imp____iob_func
// RELOC: 0x1d DIR32 __imp__fprintf
int __cdecl FUN_100d5d60(int a) {
    fprintf(reinterpret_cast<char*>(__iob_func()) + 0x40, g_fmt_10105500, FUN_100d6330(a));
    return 0;
}

// ---- 0x100bf650: sprintf into align(64) scratch, then copy ----
char g_fmt_10104cdc[];
void __cdecl FUN_100be760(void*, int, void*);

#pragma optimize("y", on)
// FUNCTION: Game.dll 0x100bf650 _FUN_100bf650 size=60
// RELOC: 0x1a DIR32 _g_fmt_10104cdc
// RELOC: 0x21 DIR32 __imp__sprintf
void __cdecl FUN_100bf650(void* dst, float v) {
    __declspec(align(64)) char scratch[0x80];
    sprintf(scratch, g_fmt_10104cdc, static_cast<double>(v));
    FUN_100be760(dst, 8, scratch);
}
#pragma optimize("y", off)

// ---- 0x100a5610: descriptor dispatch / cleanup ----
long g_val_1013e4d0;
void __fastcall FUN_10087fa0(void*);
void __fastcall FUN_10087fe0(void*);
void (__cdecl *g_fnptr_1013e98c)(void*, unsigned long, unsigned long, unsigned long);

// FUNCTION: Game.dll 0x100a5610 _FUN_100a5610 size=67
// RELOC: 0x1a REL32 @FUN_10087fa0@4
// RELOC: 0x22 REL32 @FUN_10087fe0@4
// RELOC: 0x2a DIR32 _g_val_1013e4d0
// RELOC: 0x3a DIR32 _g_fnptr_1013e98c
void __cdecl FUN_100a5610(void* p) {
    unsigned long addr = reinterpret_cast<unsigned long>(p);
    unsigned long base = addr & 0xffff0000u;
    if (!base) return;
    struct Desc { char pad[8]; unsigned long kind; char pad2[0x18]; unsigned long d24; char pad3[0xc]; unsigned long d34; };
    Desc* d = reinterpret_cast<Desc*>(base);
    unsigned long kind = d->kind;
    if (kind < 0x7e) { FUN_10087fa0(d); return; }
    if (kind == 0x7e) { FUN_10087fe0(d); return; }
    unsigned long mul = g_val_1013e4d0;
    unsigned long d24 = d->d24;
    unsigned long scale = mul * d24;
    g_fnptr_1013e98c(d, scale, d->d34, scale);
}

// ---- 0x100b3a40: indirect thiscall with zero receiver ----
struct Zero4_b3a40 { int m_value; };
typedef int (__thiscall *Fn_b3a40)(void*, int, int, int, int, int, Zero4_b3a40);
DECOMP_SIZE_ASSERT(Zero4_b3a40, 4);

// FUNCTION: Game.dll 0x100b3a40 _FUN_100b3a40 size=53
int __cdecl FUN_100b3a40(int a, int b, int c, int d, int e) {
    Fn_b3a40 fn = reinterpret_cast<Fn_b3a40>(0x00a82ef0);
    Zero4_b3a40 zero = { 0 };
    int result = fn(0, a, b, c, d, e, zero);
    return result;
}

// ---- 0x100b5250: Havok TLS allocator context dispatch ----
// Router vtable +4 -> outer context, +0x2c -> allocator context,
// allocator vtable +4 -> thiscall allocate(0x38).
struct AllocObj_b5250 { char m_pad00[4]; unsigned short m_size; unsigned short m_flags; };
DECOMP_SIZE_ASSERT(AllocObj_b5250, 8);
DECOMP_OFFSET_ASSERT(AllocObj_b5250, m_size, 4);
DECOMP_OFFSET_ASSERT(AllocObj_b5250, m_flags, 6);

struct AllocVt_b5250;
struct AllocCtx_b5250 {
    AllocVt_b5250* m_vt;
    AllocObj_b5250* alloc(unsigned int);
};
struct AllocVt_b5250 {
    char m_pad00[4];
    AllocObj_b5250* (__thiscall AllocCtx_b5250::*m_alloc)(unsigned int);
};
DECOMP_OFFSET_ASSERT(AllocVt_b5250, m_alloc, 4);

typedef char*** (__cdecl *Fn_402e90)();
typedef void (__thiscall *Fn_768b10)(AllocObj_b5250*, int, int, int, unsigned short);

// FUNCTION: Game.dll 0x100b5250 _FUN_100b5250 size=69
void __cdecl FUN_100b5250(int a, int b, int c) {
    char* outer = (*reinterpret_cast<Fn_402e90>(0x00402e90)())[1];
    AllocCtx_b5250* ctx = *reinterpret_cast<AllocCtx_b5250**>(outer + 0x2c);
    AllocObj_b5250* obj = (ctx->*ctx->m_vt->m_alloc)(0x38);
    obj->m_size = 0x38;
    unsigned short flags = 1;
    obj->m_flags = flags;
    reinterpret_cast<Fn_768b10>(0x00768b10)(obj, a, b, c, flags);
}

// ---- 0x100d16b0: thiscall two-branch dispatch ----
void __cdecl FUN_100eab40(void*, void*, unsigned long, int);
struct C16b0 {
    char m_pad00[6];
    unsigned char m_flag;  // +6
    unsigned char m_kind;  // +7
    void __thiscall dispatch(void* a);
};
DECOMP_OFFSET_ASSERT(C16b0, m_flag, 6);
DECOMP_OFFSET_ASSERT(C16b0, m_kind, 7);

// FUNCTION: Game.dll 0x100d16b0 ?dispatch@C16b0@@QAEXPAX@Z size=62
// RELOC: 0x1c REL32 _FUN_100eab40
// RELOC: 0x35 REL32 _FUN_100eab40
void __thiscall C16b0::dispatch(void* a) {
    unsigned long sz;
    if (m_flag) sz = (static_cast<unsigned long>(m_kind) << 4) + 0x18;
    else sz = static_cast<unsigned long>(m_kind) * 4 + 0x14;
    FUN_100eab40(a, this, sz, 0);
}

// ---- 0x100d4510: thiscall ----
struct D4440 { void __thiscall call(char* s); };
char g_str_101055e4[];
struct C4510 {
    char m_pad00[8];
    unsigned long m_kind; // +8
    void __thiscall check(void* a);
};
DECOMP_OFFSET_ASSERT(C4510, m_kind, 8);

// FUNCTION: Game.dll 0x100d4510 ?check@C4510@@QAEXPAX@Z size=34
// RELOC: 0x14 DIR32 _g_str_101055e4
void __thiscall C4510::check(void* a) {
    unsigned long k = m_kind;
    void* self = this;
    if (k == 4 || k == 3) self = a;
    static_cast<D4440*>(self)->call(g_str_101055e4);
}

} // extern "C"

// ===========================================================================
// Wall ledger (Wave 47c, 296 unannotated candidates in 0x100a0000..0x100fffff)
//
// 240 standard-prologue bodies + 11 of 12 ABI_LEAF candidates read EAX/ESI/
// EDI/EBX before any write in their entry block: LTCG custom-register live-in
// ABI, unreachable from standard single-TU MSVC 9 C++.  Representative first
// differing instructions:
//   - 0x100a3230: `movl %esi, %ecx` (entry `movl %eax, %esi` / `movl %edi, %eax`)
//   - 0x100b2350: `movl %eax, %esi` (entry EAX/EDI live-ins)
//   - 0x100a34d0: `movl %eax, %esi` (ESI/EDI loop live-ins)
//   - 0x100c1a00: `movl %esi, %edi` (ESI/EAX live-ins)
//   - 0x100ad2b0 (ABI_LEAF): `cmpl %edx, %ecx` with EAX/EDX/EBX live-ins
//   - 0x100b2550 (ABI_LEAF): `cmpl %edx, %ecx` with EAX/EDX/EBX live-ins
//   - 0x100b7120 (ABI_LEAF): `movss 0x4(%ecx), %xmm1` with EAX/ECX live-ins
//   - 0x100be710 (ABI_LEAF): `testb $0x20, %dl` with EDX/EDI live-ins
//   - 0x100db1c0 (ABI_LEAF): `testl %ecx, %ecx` with EAX/ECX/EDX live-ins
//   - 0x100db1f0 (ABI_LEAF): `testb $0x1, 0x130(%ecx)` with EAX/ECX live-ins
//   - 0x100c8599 (ABI_LEAF): `__SEH_epilog4`, `movl -0x10(%ebp), %ecx`
//     followed by `movl %ecx, %fs:0x0` (FS:[0] EH epilogue, no legal C++).
//
// 15 FS:[0] EH frames (`55 8b ec 6a ff 68 ... 64 a1 00 00 00 00` or
// `64 8b 0d 2c 00 00 00` + FS:[0] install): /GS- cookie-free SEH prologue,
// e.g. 0x100a06b0 first diff `pushl $-0x1` / `movl %fs:0x0, %eax`.
//
// FS:[0x2c] TLS-array reads into a non-EAX register:
//   - 0x100d5ea0, 0x100d77d0, 0x100e1ea0: `movl %fs:0x2c, %ecx` first diff
//     vs `__readfsdword(0x2c)`'s mandatory `movl %fs:0x2c, %eax`; legal MSVC
//     intrinsics always return FS reads in EAX, so ECX-destination FS reads
//     are unreachable.  0x100bdf40 and 0x100d5ed0 share the same wall.
//
// Near-matches (documented, not claimed):
//   - 0x100d5d60 (85.7%): first diff +0x06 `calll FUN_100d6330` vs
//     `pushl %eax` -- callee takes its argument in EAX (LTCG ABI).
//   - 0x100bf650 (89.5%): first diff +0x06 `flds 0xc(%ebp)` vs
//     `movss 0xc(%ebp), %xmm0` -- x87 float->double vararg conversion inside
//     an /arch:SSE2 object (FP convention).
//   - 0x100a5610 (85.8%): first diff +0x06 `movl %eax, %ecx` vs
//     `andl $0xffff0000, %eax` -- C2 ECX/EAX coloring residue.
//   - 0x100b5250 (98.9%): first diff +0x0a `movl (%eax), %eax` vs
//     `movl (%eax), %ecx` -- pointer-chain register coloring residue.
//   - 0x100b3a40 (14.5%): first diff +0x03 `subl $0x8, %esp` vs
//     `movl 0x14(%ebp), %ecx`; `xorl %ecx, %ecx` before a __cdecl indirect
//     call is an LTCG custom-register callee requirement.
//   - 0x100d16b0 (95.4%): first diff +0x36 `retl` vs `retl $0x4` -- caller-
//     clean epilogue with ECX receiver + stack arg (LTCG ABI).
//   - 0x100d4510 (87.7%): first diff +0x1d `addl $0x4, %esp` vs `popl %ebp`
//     (same LTCG caller-clean `ret` wall).
//   - 0x100c8de0, 0x100d5ca0, 0x100a34a0, 0x100b6500, 0x100a3380,
//     0x100a33e0, 0x100a3440, 0x100a4340: ECX/EAX/EDI/ESI live-ins with
//     caller-clean `ret` or custom-register callees (LTCG ABI).
