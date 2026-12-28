// SpinTires.exe standalone unannotated standard-ABI functions, block w45_solo2.
// Candidate list: /tmp/opencode/solo_w45_2.tsv (210 functions, 21,145 B).
// Every RELOC is pinned from the target instruction stream.
#include "../include/exe/w45_solo2.h"

// 48 B code + 16 B jump table `__cdecl` four-case switch.
// FUNCTION: SpinTires.exe 0x00939f60 _w45_00939f60 size=64
// RELOC: 0x0d DIR32 $LN10
// RELOC: 0x30 DIR32 $LN5
// RELOC: 0x34 DIR32 $LN4
// RELOC: 0x38 DIR32 $LN3
// RELOC: 0x3c DIR32 $LN2
extern "C" int __cdecl w45_00939f60(int n, int v) {
    switch (n) {
    case 1: return v;
    case 2: return v * 2;
    case 3: return v * 3;
    case 4: return v + 2;
    default: return 0;
    }
}

// 77 B `__cdecl` stack-object pipeline with five thiscall methods.
struct W45_Loc36 { unsigned char data[0x24]; };
DECOMP_SIZE_ASSERT(W45_Loc36, 0x24);
struct W45_H5d6d10 { void __thiscall init(); };
struct W45_H5d4720 { void __thiscall init(); };
struct W45_H5d7350 { int __thiscall run(void* a, void* b); };
struct W45_H5d6830 { void __thiscall step(int n, void* a); };
struct W45_H5d6d70 { void __thiscall done(); };

// FUNCTION: SpinTires.exe 0x0091a870 _w45_0091a870 size=77
// RELOC: 0x08 REL32 ?init@W45_H5d6d10@@QAEXXZ
// RELOC: 0x10 REL32 ?init@W45_H5d4720@@QAEXXZ
// RELOC: 0x27 REL32 ?run@W45_H5d7350@@QAEHPAX0@Z
// RELOC: 0x3c REL32 ?step@W45_H5d6830@@QAEXHPAX@Z
// RELOC: 0x45 REL32 ?done@W45_H5d6d70@@QAEXXZ
extern "C" void __cdecl w45_0091a870(void* a, void* b) {
    W45_Loc36 loc;
    ((W45_H5d6d10*)&loc.data[0x10])->init();
    ((W45_H5d4720*)&loc.data[0])->init();
    loc.data[0] = 1;
    int r = ((W45_H5d7350*)&loc.data[0x10])->run(a, &loc.data[0]);
    if (r != -1) {
        ((W45_H5d6830*)&loc.data[0x10])->step(1, b);
    }
    ((W45_H5d6d70*)&loc.data[0x10])->done();
}

// 80 B `__cdecl` hashed scalar x87 Vec3 broadcast.
extern "C" const double w45_g_c10c10[];

// FUNCTION: SpinTires.exe 0x008169a0 _w45_008169a0 size=80
// RELOC: 0x25 DIR32 _w45_g_c10c10
extern "C" void __cdecl w45_008169a0(int a, float b, float c, float* out) {
    int h = 12345 - a * 0x3e39b193;
    float x = (float)(h & 0x7fffffff) * w45_g_c10c10[0];
    float v = (x + b) * (c - b);
    out[0] = v;
    out[1] = v;
    out[2] = v;
}

// 27 B `__cdecl` guarded thiscall dispatch with `-1` sentinel argument.
struct W45_Host5bf130 { int __thiscall find(void* p, int sentinel); };

// FUNCTION: SpinTires.exe 0x008d66c0 _w45_008d66c0 size=27
// RELOC: 0x12 REL32 ?find@W45_Host5bf130@@QAEHPAXH@Z
extern "C" int __cdecl w45_008d66c0(void* p, W45_Host5bf130* host) {
    void* v = *(void**)p;
    if (v) return host->find(v, -1);
    return -1;
}

// 34 B `__cdecl` null-branch string dispatch.
extern "C" const char w45_g_c15b30[];
struct W45_Host5b6b10 { void __thiscall go(const char* s); };
struct W45_Host8cb8e0 { void __thiscall go(void* q); };

// FUNCTION: SpinTires.exe 0x008cbb30 _w45_008cbb30 size=34
// RELOC: 0x0d DIR32 _w45_g_c15b30
// RELOC: 0x12 REL32 ?go@W45_Host5b6b10@@QAEXPBD@Z
// RELOC: 0x1d REL32 ?go@W45_Host8cb8e0@@QAEXPAX@Z
extern "C" void __cdecl w45_008cbb30(void* p, void* q) {
    if (!p) {
        ((W45_Host5b6b10*)q)->go(w45_g_c15b30);
    } else {
        ((W45_Host8cb8e0*)p)->go(q);
    }
}

// 81 B `__cdecl` stack-record initializer followed by two `__thiscall` passes.
struct W45_Rec40 {
    void* m_00;
    void* m_04;
    void* m_08;
    void* m_0c;
    void* m_10;
    unsigned int m_14;
    void* m_18;
    void* m_1c;
    unsigned int m_20;
    void* m_24;
    void __thiscall init();
    void __thiscall finish();
};
DECOMP_SIZE_ASSERT(W45_Rec40, 40);
DECOMP_OFFSET_ASSERT(W45_Rec40, m_14, 0x14);
DECOMP_OFFSET_ASSERT(W45_Rec40, m_20, 0x20);

// FUNCTION: SpinTires.exe 0x008b2010 _w45_008b2010 size=81
// RELOC: 0x41 REL32 ?init@W45_Rec40@@QAEXXZ
// RELOC: 0x49 REL32 ?finish@W45_Rec40@@QAEXXZ
extern "C" void __cdecl w45_008b2010(void* a, void* b, void* c) {
    W45_Rec40 r;
    r.m_00 = a;
    r.m_04 = b;
    r.m_08 = c;
    r.m_0c = 0;
    r.m_10 = 0;
    r.m_14 = 0x80000000u;
    r.m_18 = 0;
    r.m_1c = 0;
    r.m_20 = 0x80000000u;
    r.m_24 = 0;
    r.init();
    r.finish();
}

// 46 B `__cdecl` composite subobject receiver call.
struct W45_Pair { int a; int b; };
struct W45_Composite { W45_Pair p0; W45_Pair p1; unsigned char tail[8]; };
DECOMP_SIZE_ASSERT(W45_Composite, 24);
DECOMP_OFFSET_ASSERT(W45_Composite, p1, 8);
struct W45_Rec20 { unsigned char pad[0x20]; unsigned int m_20; };
DECOMP_SIZE_ASSERT(W45_Rec20, 0x24);
DECOMP_OFFSET_ASSERT(W45_Rec20, m_20, 0x20);
struct W45_Host96f7f0 { void __thiscall go(int* p, unsigned int v); };

// FUNCTION: SpinTires.exe 0x00949960 _w45_00949960 size=46
// RELOC: 0x26 REL32 ?go@W45_Host96f7f0@@QAEXPAHI@Z
extern "C" void __cdecl w45_00949960(W45_Rec20* a, int b) {
    W45_Composite c;
    c.p1.a = b;
    c.p0.a = 0;
    c.p0.b = 0;
    ((W45_Host96f7f0*)&c.p1)->go(&c.p0.a, a->m_20);
}

// 28 B `__cdecl` false-flag forwarder.
struct W45_Byte { char c; };
extern "C" void __cdecl FUN_009fd410(void* a, void* b, W45_Byte flag);

// FUNCTION: SpinTires.exe 0x009fd810 _w45_009fd810 size=28
// RELOC: 0x14 REL32 _FUN_009fd410
extern "C" void __cdecl w45_009fd810(void* a, void* b) {
    W45_Byte flag = { 0 };
    FUN_009fd410(a, b, flag);
}

// Wall ledger (bounded probes, exact first differing instruction):
// - 0x0085cc70 (62B, 90.9%): LTCG custom ABI in callee 0x008714d0 (ECX receiver
//   + 4 stack args, caller-clean); first diff at +0x1f `lea edx,[esp+0x14]`
//   vs target `lea eax,[esp+0x14]`, and no `add esp,0x10` after the call.
// - 0x00888a00 (91B, 79.1%): register/schedule; first diff at +0x1a
//   `mov ecx,[esp+0x68]` (target) vs `mov eax,[esp+0x74]` (base).
// - 0x00895a50 (144B, 26.1%): switch-table codegen; first diff at +0x12
//   extra `cmp eax,0x3; ja` before the byte-index jump table.
// - 0x008bc6d0 (124B, 91.4%): register/schedule; first diff at +0x18
//   `mov dword ptr [esp+0xc],0x0` vs target `mov dword ptr [esp+0xc],_FUN_008cb450`
//   (base keeps an extra 8-byte spill slot for `a` across the call).
// - 0x008cd680 / 0x008cd6f0 (112B, 38.6%/41.5%): switch-table codegen;
//   target uses a 14-entry dword jump table at +0x2c, single-TU C2 emits
//   a byte-index table (`movzbl` at +0x0a) even with `#pragma optimize("t", off)`.
// - 0x0091a8c0 (116B, 92.1%): register/schedule; first diff at +0x46
//   `push ecx; mov eax,esp; mov byte ptr [eax],0x0` (target) vs `push 0x0`
//   (base).
// - 0x0091eec0 (33B, 41.4%): register/schedule; first diff at +0x12
//   `sbb eax,eax; neg eax; jns; test; setle` target sequence not emitted by
//   single-TU C2 for any tested comparison spelling.
// - 0x009249a0 (193B, 36.5%): x87 scheduling; first diff at +0x13
//   `flds [ecx+edx+0x8]` vs base `flds [eax+edx]`.
// - 0x00949880 (52B, 82.1%): register/schedule; first diff at +0x09
//   `mov eax,[ebp+0x14]` vs base `mov ecx,[ebp+0x14]`.
// - 0x00949990 (45B, 97.0%): LTCG-ABI; first diff at last instruction
//   `ret` (target, caller-clean callee) vs `ret 0x14` (base, __thiscall callee).
// - 0x0099fdb0 (46B, 27.3%): x87 float-bit scheduling; first diff at +0x00
//   `mov eax,[esp+0x4]` vs base `push ecx`.
// - LTCG custom-register live-ins skipped by triage: ~170 of 210 candidates
//   read EAX/ESI/EDI/EBX/ECX+ESI before definition; 3 use `fucomi`/`fcmov`
//   (0x0091aa20, 0x0092db80, 0x0099fcf0).
// - 0x008bac56 (117B): LTCG FP-arg live-in `fld %st(0)` at +0x09.
