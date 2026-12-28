// exe/w42_grp1 — unclaimed family representatives from std_grp1.tsv.
//
// Each member forwards its own receiver to an internal stdcall initializer
// and returns the receiver.  The one-register ECX argument is the real
// MSVC 9 __fastcall ABI.

extern "C" void __stdcall FUN_00416610(void*);
extern "C" void __stdcall FUN_00462f00(void*);
extern "C" void __stdcall FUN_00463020(void*);
extern "C" void __stdcall FUN_00463140(void*);
extern "C" void __stdcall FUN_00463260(void*);
extern "C" void __stdcall FUN_00463380(void*);
extern "C" void __stdcall FUN_0040f290(void*);

// Wall ledger (LTCG-ABI custom-register callees / live-ins, verified by
// bounded probes; no standard single-TU MSVC 9 C++ ABI can emit these):
//
// * 0x00402c40 (243 x 32 B, 7776 B): EDI source / ESI destination are live-in
//   custom registers.  Probe with __fastcall(char* src, char* out) differs at
//   offset 0x1: target `mov ebx,[edi+0xc]` vs compiled `push esi` (prologue
//   materializing ECX/EDX into EDI/ESI).  Wall class: LTCG-ABI.
// * 0x004092d0 (69 x 37 B), 0x00409d10 (18 x 41), 0x004465f0 (13 x 37),
//   0x00409e50 (13 x 36), 0x00427b10 (7 x 37) = 4499 B: caller has a standard
//   cdecl entry, but its callee consumes EAX/ECX/EDX arguments rewritten by
//   LTCG.  Probe on 0x004092d0 differs at offset 0: target `push ecx`
//   (zero-initialized 4-byte by-value slot) vs compiled `mov eax,[esp+0x4]`;
//   target's `mov eax,[esp+0x1c]` before the call has no standard-ABI
//   equivalent.  Wall class: LTCG-ABI (callee register parameters).
// * 0x0044ff90 (17 x 176), 0x00436f20 (30 x 68), 0x004137b0 (34 x 56),
//   0x004577d0 (10 x 134), 0x0040a110 (20 x 63), 0x004332d0 (14 x 73),
//   0x00409960 (20 x 40), 0x005f0020 (8 x 98, EAX output pointer with ECX
//   receiver), 0x0040ab70 (17 x 38), 0x00495e40 (9 x 69), 0x00439800 (9 x 60),
//   0x00438370 (7 x 58), 0x00419160 (5 x 73), 0x00461060 (5 x 73),
//   0x00479550 (7 x 42), 0x00403370 (18 x 15), 0x0042f360 (6 x 31),
//   0x004f0e50 (7 x 22), 0x005efff0 (9 x 17): first instruction reading
//   EAX/EDX/EDI/ESI before any defining `mov` (e.g. 0x0044ff90 `mov ecx,[edi+0xc]`,
//   0x005f0020 `fstps (%eax)`), i.e. LTCG custom-register live-ins.
//
// FUNCTION: SpinTires.exe 0x00411410 @FUN_00411410@4 size=13
// RELOC: 0x5 REL32 _FUN_00416610@4
extern "C" void* __fastcall FUN_00411410(void* self) {
    FUN_00416610(self);
    return self;
}

// FUNCTION: SpinTires.exe 0x00461b80 @FUN_00461b80@4 size=13
// RELOC: 0x5 REL32 _FUN_00462f00@4
extern "C" void* __fastcall FUN_00461b80(void* self) {
    FUN_00462f00(self);
    return self;
}

// FUNCTION: SpinTires.exe 0x00461c10 @FUN_00461c10@4 size=13
// RELOC: 0x5 REL32 _FUN_00463020@4
extern "C" void* __fastcall FUN_00461c10(void* self) {
    FUN_00463020(self);
    return self;
}

// FUNCTION: SpinTires.exe 0x00461ca0 @FUN_00461ca0@4 size=13
// RELOC: 0x5 REL32 _FUN_00463140@4
extern "C" void* __fastcall FUN_00461ca0(void* self) {
    FUN_00463140(self);
    return self;
}

// FUNCTION: SpinTires.exe 0x00461d30 @FUN_00461d30@4 size=13
// RELOC: 0x5 REL32 _FUN_00463260@4
extern "C" void* __fastcall FUN_00461d30(void* self) {
    FUN_00463260(self);
    return self;
}

// FUNCTION: SpinTires.exe 0x00461dc0 @FUN_00461dc0@4 size=13
// RELOC: 0x5 REL32 _FUN_00463380@4
extern "C" void* __fastcall FUN_00461dc0(void* self) {
    FUN_00463380(self);
    return self;
}

// FUNCTION: SpinTires.exe 0x004d17f0 @FUN_004d17f0@4 size=13
// RELOC: 0x5 REL32 _FUN_0040f290@4
extern "C" void* __fastcall FUN_004d17f0(void* self) {
    FUN_0040f290(self);
    return self;
}
