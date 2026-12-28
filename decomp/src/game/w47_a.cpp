// Game.dll Wave 47 A: unclaimed standard-ABI functions in 0x10000000..0x1004ffff.

#include "decomp_macros.h"
#include <math.h>
#include <xmmintrin.h>

extern "C" {
__declspec(align(16)) float g_W47_signmask_10105e70[4];
__declspec(align(16)) float g_W47_absmask_10105f40[4];
float g_W47_f001_10105ebc;
float g_W47_f01_100fcd0c;
void* g_W47_cur_101435b8;
void* g_W47_base_101435a0;
void* g_W47_other_101435bc;
int g_W47_scale_1013e4d0;
void (__stdcall* g_W47_fnptr_1013e98c)(void*, int, int, int);
}

extern "C" {
void __fastcall FUN_10087fa0(void*);
void __fastcall FUN_10087fe0(void*);
}
struct W47_Callee_1004b4c0 {
    void __fastcall Call(void*, void*, void*, void*, void*, void*);
};

struct W47_Aligned8 {
    __declspec(align(8)) int m_data;
};

// FUNCTION: Game.dll 0x1004a540 ?W47_Reset_1004a540@@YAXXZ size=146
// RELOC: 0x1f REL32 ?Call@W47_Callee_1004b4c0@@QAIXPAX00000@Z
// RELOC: 0x3c REL32 @FUN_10087fa0@4
// RELOC: 0x53 REL32 @FUN_10087fe0@4
// RELOC: 0x07 DIR32 _g_W47_cur_101435b8
// RELOC: 0x0d DIR32 _g_W47_base_101435a0
// RELOC: 0x25 DIR32 _g_W47_cur_101435b8
// RELOC: 0x43 DIR32 _g_W47_other_101435bc
// RELOC: 0x48 DIR32 _g_W47_cur_101435b8
// RELOC: 0x5a DIR32 _g_W47_other_101435bc
// RELOC: 0x5f DIR32 _g_W47_cur_101435b8
// RELOC: 0x6b DIR32 _g_W47_scale_1013e4d0
// RELOC: 0x7b DIR32 _g_W47_fnptr_1013e98c
// RELOC: 0x85 DIR32 _g_W47_other_101435bc
// RELOC: 0x8a DIR32 _g_W47_cur_101435b8
void __cdecl W47_Reset_1004a540() {
    void* cur = g_W47_cur_101435b8;
    void* base = g_W47_base_101435a0;
    void* first = *(void**)cur;
    void* argBase = base;
    void* argCur = cur;
    __declspec(align(8)) int scratch;
    ((W47_Callee_1004b4c0*)argBase)->Call(first, &scratch, argBase, first, argBase, argCur);

    void* raw = g_W47_cur_101435b8;
    u8* aligned = (u8*)((unsigned int)raw & 0xffff0000u);
    if (aligned != 0) {
        unsigned int tag = *(unsigned int*)(aligned + 8);
        if (tag < 0x7e) {
            FUN_10087fa0(aligned);
        } else if (tag == 0x7e) {
            FUN_10087fe0(aligned);
        } else {
            int a = *(int*)(aligned + 0x24);
            int s = g_W47_scale_1013e4d0;
            int x = a * s;
            int y = *(int*)(aligned + 0x34);
            g_W47_fnptr_1013e98c(aligned, x, y, x);
        }
    }
    g_W47_cur_101435b8 = 0;
    g_W47_other_101435bc = 0;
}

struct W47_Sub_1004edb0 {
    u8 pad00[0x1c];   // 0x00..0x1b
    float m1c;        // 0x1c
    float m20;        // 0x20
    u8 pad24[0x2b - 0x24]; // 0x24..0x2a
    u8 m2b;           // 0x2b
    u8 pad2c[0x54 - 0x2c]; // 0x2c..0x53
    s32 m54;          // 0x54
};
DECOMP_OFFSET_ASSERT(W47_Sub_1004edb0, m1c, 0x1c);
DECOMP_OFFSET_ASSERT(W47_Sub_1004edb0, m20, 0x20);
DECOMP_OFFSET_ASSERT(W47_Sub_1004edb0, m2b, 0x2b);
DECOMP_OFFSET_ASSERT(W47_Sub_1004edb0, m54, 0x54);
DECOMP_SIZE_ASSERT(W47_Sub_1004edb0, 0x58);

struct W47_Inner_1004edb0 {
    u8 pad00[0xc];    // 0x00..0x0b
    W47_Sub_1004edb0* m_c; // 0x0c
};
DECOMP_OFFSET_ASSERT(W47_Inner_1004edb0, m_c, 0x0c);
DECOMP_SIZE_ASSERT(W47_Inner_1004edb0, 0x10);

struct W47_Slot_1004edb0 {
    u8 pad00[0x68];   // 0x00..0x67
    s32 m68;          // 0x68
};
DECOMP_OFFSET_ASSERT(W47_Slot_1004edb0, m68, 0x68);
DECOMP_SIZE_ASSERT(W47_Slot_1004edb0, 0x6c);

struct W47_Obj_1004edb0 {
    W47_Inner_1004edb0* m0; // 0x00
    u8 pad04[0x5c8 - 0x04]; // 0x04..0x5c7
    u8 m5c8;          // 0x5c8
    u8 m5c9;          // 0x5c9
    u8 pad5ca[2];     // 0x5ca..0x5cb
};
DECOMP_OFFSET_ASSERT(W47_Obj_1004edb0, m5c8, 0x5c8);
DECOMP_OFFSET_ASSERT(W47_Obj_1004edb0, m5c9, 0x5c9);
DECOMP_SIZE_ASSERT(W47_Obj_1004edb0, 0x5cc);

// FUNCTION: Game.dll 0x1004edb0 ?W47_Probe_1004edb0@@YI_NPA_NPAUW47_Obj_1004edb0@@@Z size=173
// RELOC: 0x28 DIR32 __mask@@NegFloat@
// RELOC: 0x37 DIR32 __real@3a83126f
// RELOC: 0x54 DIR32 __mask@@AbsFloat@
// RELOC: 0x5e DIR32 __real@3dcccccd
bool __fastcall W47_Probe_1004edb0(bool* out, W47_Obj_1004edb0* self) {
    __declspec(align(8)) int frameAnchor[2];
    frameAnchor[0] = (int)out;
    frameAnchor[1] = (int)self;
    W47_Sub_1004edb0* s = self->m0->m_c;
    if (self->m5c9) {
        float v = s->m20;
        if (s->m54 == -1 && s->m2b != 0) {
            v = -v;
        }
        if (v < 0.0f) {
            goto check2;
        }
        if (v > 0.001f) {
            goto setTrue;
        }
    }
check2:
    if (self->m5c8) {
        float y = fabsf(s->m1c);
        if (y > 0.1f) {
            goto setTrue;
        }
    }
    goto check3;
setTrue:
    if (out != 0) *out = true;
    return false;
check3:
    if (out != 0) *out = false;
    int i = 0;
    for (;;) {
        W47_Slot_1004edb0* slot;
        if (i == 9) {
            slot = (W47_Slot_1004edb0*)((char*)self + 0xc0);
        } else {
            int off = (i * 16 - i) * 8;
            slot = (W47_Slot_1004edb0*)((char*)self + 0x150 + off);
        }
        if (slot->m68 != 0) {
            return false;
        }
        if ((unsigned)++i >= 9) {
            return true;
        }
    }
}


// ---------------------------------------------------------------------------
// Blocked witnesses (no MATCH claim). Both annotated functions below are
// near-match evidence only; single-TU MSVC 9 /O2 /Oi /Gy /GR /EHsc /MD
// /arch:SSE2 /fp:fast /GS- cannot emit their target forms:
//
// * 0x1004a540 (146 B, 90.5%): register/schedule wall. First differing
//   instruction at +0x32: target `movl 0x8(%ecx), %edx; cmpl $0x7e, %edx`
//   vs single-TU `movl 0x8(%ecx), %eax; cmpl $0x7e, %eax`; downstream at
//   +0x67 target `movl 0x24(%ecx), %edx; movl 0x1013e4d0, %eax;
//   imull %edx, %eax` vs `movl 0x24(%ecx), %eax; imull 0x1013e4d0, %eax`
//   (folded memory operand). Invariant under operand-order, non-CSE view,
//   hoisted-local, branch-layout and /Og-off probes.
// * 0x1004edb0 (173 B, 75.8%): LTCG-inlined aligned-frame wall. First
//   differing instruction at +0x00: target `pushl %ebp; movl %esp, %ebp;
//   andl $-0x8, %esp` (zero-size aligned frame, 6 B) vs single-TU
//   `cmpb $0x0, 0x5c9(%edx)` (FPO, no frame). Target also reloads
//   `self->m0->m_c` at +0x3d and carries a dead `jge`/`xorl %ecx,%ecx`
//   index-wrap branch at +0x87/+0x99 from the inlined helper. Probe of
//   align(8)/align(16) locals (/Oy on/off, initialized/uninitialized,
//   address-taken) confirms any live aligned local adds a stack read that
//   the target does not contain.
//
// Remaining 91 unannotated candidates (exact first differing live-in or
// callee-ABI instruction; LTCG custom-register ABI and FS:[0] EH walls):

//   0x100066b0 (113 B) LTCG-ABI: first live-in at +0x06 `movl 0xc(%edi), %ecx` (edi read before definition).
//   0x100067c0 ( 43 B) LTCG-ABI: first live-in at +0x01 `movl %eax, %esi` (eax read before definition).
//   0x10006c80 (151 B) LTCG-ABI: first live-in at +0x09 `movl %eax, %esi` (eax read before definition).
//   0x10006e50 (128 B) LTCG-ABI: first live-in at +0x06 `movl 0x18(%esi), %eax` (esi read before definition).
//   0x10007320 (128 B) LTCG-ABI: first live-in at +0x06 `movl 0x18(%esi), %eax` (esi read before definition).
//   0x10007650 (128 B) LTCG-ABI: first live-in at +0x06 `movl 0x18(%esi), %eax` (esi read before definition).
//   0x100077f0 (128 B) LTCG-ABI: first live-in at +0x06 `movl 0x18(%esi), %eax` (esi read before definition).
//   0x10008b70 (153 B) FS:[0] EH frame: `movl %fs:0x0,%eax` after `pushl $-0x1; pushl $0x0`; /EHsc /GS- cannot emit.
//   0x10009010 (153 B) FS:[0] EH frame: `movl %fs:0x0,%eax` after `pushl $-0x1; pushl $0x0`; /EHsc /GS- cannot emit.
//   0x10009790 ( 34 B) LTCG-ABI: first live-in at +0x04 `testl %eax, %eax` (eax read before definition).
//   0x1000a7a0 (191 B) LTCG-ABI: first live-in at +0x0a `movl %eax, %esi` (eax read before definition).
//   0x1000ac80 ( 88 B) LTCG-ABI: first live-in at +0x0b `movl %eax, %esi` (eax read before definition).
//   0x1000ad10 ( 88 B) LTCG-ABI: first live-in at +0x07 `movl %eax, %esi` (eax read before definition).
//   0x1000d280 ( 55 B) LTCG-ABI: first live-in at +0x0a `movl %eax, %esi` (eax read before definition).
//   0x1000d5d0 (150 B) LTCG-ABI: first live-in at +0x09 `movl %eax, %esi` (eax read before definition).
//   0x1000d6f0 (194 B) LTCG-ABI: first live-in at +0x0f `movl %eax, %edi` (eax read before definition).
//   0x1000d7c0 ( 39 B) LTCG-ABI: first live-in at +0x01 `movl %eax, %esi` (eax read before definition).
//   0x1000d7f0 ( 39 B) LTCG-ABI: first live-in at +0x01 `movl %eax, %esi` (eax read before definition).
//   0x1000d950 ( 49 B) LTCG-ABI: first live-in at +0x03 `movq (%eax), %xmm0` (eax read before definition).
//   0x1000e4b0 ( 25 B) LTCG-ABI: first live-in at +0x01 `movl %eax, %esi` (eax read before definition).
//   0x1000e6c0 (42 B) LTCG custom callee: `pushl %ecx` at +0x00 pushes incoming ECX as 6th stack arg to 0x1000e930 (EAX/ECX/EDX custom inputs).
//   0x1000e800 ( 36 B) LTCG-ABI: first live-in at +0x06 `movl %eax, %esi` (eax read before definition).
//   0x1000e930 ( 74 B) LTCG-ABI: first live-in at +0x07 `movl %eax, %esi` (eax read before definition).
//   0x1000f040 ( 57 B) LTCG-ABI: first live-in at +0x24 `flds (%edi)` (edi read before definition).
//   0x10012780 (189 B) LTCG-ABI: first live-in at +0x0a `movl %eax, %esi` (eax read before definition).
//   0x10012e50 ( 54 B) LTCG-ABI: first live-in at +0x01 `movl %eax, %esi` (eax read before definition).
//   0x10012fa0 ( 63 B) LTCG-ABI: first live-in at +0x09 `movl %eax, %edi` (eax read before definition).
//   0x10013d00 ( 24 B) LTCG-ABI: first live-in at +0x01 `movl %eax, %esi` (eax read before definition).
//   0x100184d0 ( 80 B) LTCG-ABI: first live-in at +0x05 `movl 0xc(%eax), %esi` (eax read before definition).
//   0x10018560 (153 B) LTCG-ABI: first live-in at +0x09 `movl %eax, %esi` (eax read before definition).
//   0x100199e0 ( 86 B) LTCG-ABI: first live-in at +0x0b `movl 0xc(%eax), %esi` (eax read before definition).
//   0x1001c690 ( 54 B) LTCG-ABI: first live-in at +0x0a `movl %eax, %esi` (eax read before definition).
//   0x1001c6d0 (156 B) LTCG custom ABI: `movl 0xc(%edx),%esi` at +0x06 (EDX=self, ECX=count, callee-clean `retl $0x8`).
//   0x1001c7f0 (150 B) LTCG-ABI: first live-in at +0x09 `movl %eax, %esi` (eax read before definition).
//   0x1001d2f0 (193 B) LTCG-ABI: first live-in at +0x0a `movl %eax, %esi` (eax read before definition).
//   0x1001d7e0 ( 35 B) LTCG-ABI: first live-in at +0x06 `movl %eax, %esi` (eax read before definition).
//   0x1001ed10 (182 B) LTCG-ABI: first live-in at +0x0a `movl %eax, %esi` (eax read before definition).
//   0x10021310 (119 B) LTCG-ABI: first live-in at +0x06 `movl %eax, %esi` (eax read before definition).
//   0x100222c0 (66 B) LTCG custom callee: `leal 0x18(%esp),%esi` at +0x34 passes out pointer in ESI to 0x10022510.
//   0x10022340 (154 B) LTCG-ABI: first live-in at +0x09 `movl %eax, %esi` (eax read before definition).
//   0x100230e0 ( 73 B) LTCG-ABI: first live-in at +0x09 `movl %eax, %edi` (eax read before definition).
//   0x10023130 ( 65 B) LTCG-ABI: first live-in at +0x0a `movl %eax, %edi` (eax read before definition).
//   0x10023180 ( 74 B) LTCG-ABI: first live-in at +0x09 `movl %eax, %edi` (eax read before definition).
//   0x10025c60 ( 55 B) LTCG-ABI: first live-in at +0x0a `movl %eax, %esi` (eax read before definition).
//   0x10025d70 (181 B) LTCG-ABI: first live-in at +0x0a `movl %eax, %esi` (eax read before definition).
//   0x10025f30 (149 B) LTCG-ABI: first live-in at +0x09 `movl %eax, %esi` (eax read before definition).
//   0x100266a0 (26 B) LTCG custom input: `pushl %edx` at +0x0f pushes live-in EDX (format) to vsprintf_s.
//   0x10026780 (41 B) LTCG custom callee: `pushl %ecx` at +0x00 pushes incoming ECX as stack arg to 0x10026a20 (EAX/ECX custom inputs).
//   0x100267e0 ( 47 B) LTCG-ABI: first live-in at +0x06 `movl %eax, %esi` (eax read before definition).
//   0x10026ad0 ( 55 B) LTCG-ABI: first live-in at +0x09 `movl %eax, %edi` (eax read before definition).
//   0x10026c90 ( 56 B) LTCG-ABI: first live-in at +0x09 `movl %eax, %edi` (eax read before definition).
//   0x1002ded0 ( 49 B) LTCG-ABI: first live-in at +0x04 `movl %eax, %esi` (eax read before definition).
//   0x1002e080 ( 16 B) LTCG-ABI: first live-in at +0x01 `movl %eax, %esi` (eax read before definition).
//   0x1002e0e0 ( 16 B) LTCG-ABI: first live-in at +0x01 `movl %eax, %esi` (eax read before definition).
//   0x1002e0f0 ( 16 B) LTCG-ABI: first live-in at +0x01 `movl %eax, %esi` (eax read before definition).
//   0x1002e190 (181 B) LTCG-ABI: first live-in at +0x0a `movl %eax, %esi` (eax read before definition).
//   0x1002e380 ( 42 B) LTCG-ABI: first live-in at +0x06 `movl 0x10(%esi), %eax` (esi read before definition).
//   0x1002e930 ( 67 B) LTCG-ABI: first live-in at +0x09 `movl %eax, %edi` (eax read before definition).
//   0x1002e9e0 ( 68 B) LTCG-ABI: first live-in at +0x09 `movl %eax, %edi` (eax read before definition).
//   0x1002f4c0 (19 B) LTCG custom callee: `movl $0xb1df20,%ecx` at +0x08 / `calll *%ecx` with EAX=this from +0x00.
//   0x10034ad0 (189 B) LTCG-ABI: first live-in at +0x0a `movl %eax, %esi` (eax read before definition).
//   0x100351d0 ( 60 B) LTCG-ABI: first live-in at +0x09 `movl %eax, %edi` (eax read before definition).
//   0x100353b0 (124 B) LTCG custom input: `pushl %eax` at +0x07 pushes live-in EAX (D3DXVec3TransformCoord pV).
//   0x10035430 (124 B) LTCG custom input: `pushl %eax` at +0x07 pushes live-in EAX (D3DXVec3TransformNormal pV).
//   0x1003b730 ( 85 B) LTCG-ABI: first live-in at +0x06 `movb %al, 0x1c(%esi)` (eax read before definition).
//   0x1003c970 (154 B) LTCG custom input: `pushl %ecx` at +0x27 pushes live-in ECX as arg to 0x1003cd70.
//   0x1003cd70 (194 B) LTCG-ABI: first live-in at +0x22 `sarl $0x4, %edx` (edx read before definition).
//   0x1003d4c0 ( 78 B) LTCG-ABI: first live-in at +0x09 `movl %eax, %edi` (eax read before definition).
//   0x1003d7d0 (172 B) LTCG-ABI: first live-in at +0x44 `movl 0x1c(%esi), %edx` (esi read before definition).
//   0x10048d80 ( 86 B) LTCG-ABI: first live-in at +0x01 `movl %eax, %esi` (eax read before definition).
//   0x10048de0 (102 B) LTCG-ABI: first live-in at +0x01 `movl %eax, %esi` (eax read before definition).
//   0x10048e70 ( 42 B) LTCG-ABI: first live-in at +0x04 `movl %eax, %esi` (eax read before definition).
//   0x100491c0 ( 80 B) LTCG-ABI: first live-in at +0x05 `movl 0xc(%eax), %esi` (eax read before definition).
//   0x10049a10 (110 B) LTCG-ABI: first live-in at +0x2b `movw (%esi), %cx` (esi read before definition).
//   0x10049cd0 (185 B) LTCG-ABI: first live-in at +0x0a `movl %eax, %esi` (eax read before definition).
//   0x10049e40 (184 B) LTCG-ABI: first live-in at +0x0b `movl %eax, %edi` (eax read before definition).
//   0x1004a040 (155 B) LTCG-ABI: first live-in at +0x09 `movl %eax, %esi` (eax read before definition).
//   0x1004a0e0 (185 B) LTCG-ABI: first live-in at +0x0a `movl %eax, %esi` (eax read before definition).
//   0x1004a1a0 (151 B) LTCG-ABI: first live-in at +0x09 `movl %eax, %esi` (eax read before definition).
//   0x1004a5e0 (158 B) LTCG custom ABI: `movl 0xc(%edx),%esi` at +0x06 (EDX=self, ECX=count, callee-clean `retl $0x10`).
//   0x1004a680 (153 B) LTCG-ABI: first live-in at +0x09 `movl %eax, %esi` (eax read before definition).
//   0x1004bcc0 (153 B) FS:[0] EH frame: `movl %fs:0x0,%eax` after `pushl $-0x1; pushl $0x0`; /EHsc /GS- cannot emit.
//   0x1004c2a0 ( 33 B) LTCG-ABI: first live-in at +0x06 `movl %eax, %esi` (eax read before definition).
//   0x1004c450 (196 B) LTCG-ABI: first live-in at +0x36 `subl %edx, %eax` (edx read before definition).
//   0x1004c570 ( 78 B) LTCG-ABI: first live-in at +0x0b `movl %eax, %esi` (eax read before definition).
//   0x1004c5f0 ( 74 B) LTCG-ABI: first live-in at +0x07 `movl %eax, %esi` (eax read before definition).
//   0x1004cc10 ( 88 B) LTCG-ABI: first live-in at +0x07 `movl %eax, %esi` (eax read before definition).
//   0x1004cda0 ( 87 B) LTCG-ABI: first live-in at +0x13 `subl %edx, %eax` (edx read before definition).
//   0x1004ce00 ( 96 B) LTCG-ABI: first live-in at +0x01 `movl %eax, %esi` (eax read before definition).
//   0x1004cf10 (158 B) LTCG-ABI: first live-in at +0x09 `comiss 0xc(%eax), %xmm0` (eax read before definition).
//   0x1004cfb0 (157 B) LTCG-ABI: first live-in at +0x06 `movl %eax, %esi` (eax read before definition).
