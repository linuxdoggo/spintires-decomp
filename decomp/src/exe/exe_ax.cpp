#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "exe/exe_ax.h"

extern "C" u8 g_AxBinMap[];                  // SpinTires.exe 0x00c27f5c
extern "C" __declspec(dllimport) int __cdecl _isnan(double);

extern "C" unsigned short g_AxCad164;  // SpinTires.exe 0x00cad164

extern "C" __declspec(dllimport) int __cdecl _finite(double);
extern "C" char g_AxStrZero[];    // SpinTires.exe 0x00c28ce0
extern "C" char g_AxStrNaN[];     // SpinTires.exe 0x00c28ce4
extern "C" char g_AxStrInf[];     // SpinTires.exe 0x00c28ce8
extern "C" char g_AxStrNegInf[];  // SpinTires.exe 0x00c28cf4

extern "C" int PHYSFS_mount(const char*, const char*, int);

namespace exe_ax {

// FUNCTION: SpinTires.exe 0x00a378e0 ?IsEmpty@PredA@exe_ax@@QBE_NXZ size=8
bool PredA::IsEmpty() const {
    return m_value == 0;
}

// FUNCTION: SpinTires.exe 0x00a37a00 ?IsEmpty@PredB@exe_ax@@QBE_NXZ size=8
bool PredB::IsEmpty() const {
    return m_value == 0;
}

// FUNCTION: SpinTires.exe 0x00a381c0 ?IsEmpty@PredC@exe_ax@@QBE_NXZ size=8
bool PredC::IsEmpty() const {
    return m_value == 0;
}

// FUNCTION: SpinTires.exe 0x00a383e0 ?IsEmpty@PredD@exe_ax@@QBE_NXZ size=8
bool PredD::IsEmpty() const {
    return m_value == 0;
}

// FUNCTION: SpinTires.exe 0x00a38450 ?IsEmpty@PredE@exe_ax@@QBE_NXZ size=8
bool PredE::IsEmpty() const {
    return m_value == 0;
}

// FUNCTION: SpinTires.exe 0x00a38540 ?IsEmpty@PredF@exe_ax@@QBE_NXZ size=8
bool PredF::IsEmpty() const {
    return m_value == 0;
}

// FUNCTION: SpinTires.exe 0x00a385d0 ?IsEmpty@PredG@exe_ax@@QBE_NXZ size=8
bool PredG::IsEmpty() const {
    return m_value == 0;
}

// FUNCTION: SpinTires.exe 0x00a36730 ?Size@SpanA@exe_ax@@QBEHXZ size=10
int SpanA::Size() const {
    return (m_end - m_begin) >> 4;
}

// FUNCTION: SpinTires.exe 0x00a37a60 ?Size@SpanB@exe_ax@@QBEHXZ size=10
int SpanB::Size() const {
    return (m_end - m_begin) >> 3;
}

// FUNCTION: SpinTires.exe 0x00a384f0 ?Div20@DivA@exe_ax@@QBEIXZ size=13
u32 DivA::Div20() const {
    return m_value / 20;
}

// FUNCTION: SpinTires.exe 0x00a37dd0 ?NaN_A@exe_ax@@YAMXZ size=13
float NaN_A() {
    u32 bits = 0x7FC00000;
    return *reinterpret_cast<float*>(&bits);
}

// FUNCTION: SpinTires.exe 0x00a38bc0 ?NaN_B@exe_ax@@YAMXZ size=13
float NaN_B() {
    u32 bits = 0x7FC00000;
    return *reinterpret_cast<float*>(&bits);
}

// FUNCTION: SpinTires.exe 0x00a20a50 ?GetBase@FlaggedObj@exe_ax@@QAEPAXXZ size=21
// RELOC: 0xb DIR32 _g_AxBinMap
void* FlaggedObj::GetBase() {
    u32 flags = *reinterpret_cast<u32*>(reinterpret_cast<char*>(this) - 4);
    char* base = reinterpret_cast<char*>(this) - 4;
    if ((g_AxBinMap[flags & 0x3F] & 0x80) == 0) {
        base = reinterpret_cast<char*>(this);
    }
    return base;
}

// FUNCTION: SpinTires.exe 0x00a31fe0 ?Pop@Cursor32@exe_ax@@QAEPAURecord32@2@XZ size=39
Record32* Cursor32::Pop() {
    while (m_cur > m_limit) {
        --m_cur;
        if (m_cur->m_flag == 0) {
            return m_cur;
        }
    }
    --m_cur;
    return 0;
}

// FUNCTION: SpinTires.exe 0x00a20a90 ?Copy@FieldPair@exe_ax@@QAEXXZ size=7
void FieldPair::Copy() {
    m_1c = m_18;
}

// FUNCTION: SpinTires.exe 0x00a37ad0 ?Get@FieldAt0C@exe_ax@@QBEHXZ size=4
s32 FieldAt0C::Get() const {
    return m_value;
}

// FUNCTION: SpinTires.exe 0x00a38640 ?SetTag@Tagged@exe_ax@@QAEXXZ size=7
void Tagged::SetTag() {
    m_value = 0x00c56d14;
}

}  // namespace exe_ax

// FUNCTION: SpinTires.exe 0x00a27ec0 ?ReportError@@YAHXZ size=8
extern "C" void FUN_00a27d40();
int ReportError() {
    FUN_00a27d40();
    return 0;
}

// FUNCTION: SpinTires.exe 0x00a2c590 ?CopyTriple@@YAHPAUCtx@exe_ax@@@Z size=41
int __cdecl CopyTriple(exe_ax::Ctx* c) {
    int* src = c->m_src + 24;
    int* dst = c->m_out;
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    c->m_out += 4;
    return 1;
}

// Empty bodies (a single `ret`).

// FUNCTION: SpinTires.exe 0x00a378f0 _FUN_00a378f0 size=1
extern "C" void FUN_00a378f0() {}

// FUNCTION: SpinTires.exe 0x00a37aa0 _FUN_00a37aa0 size=1
extern "C" void FUN_00a37aa0() {}

// FUNCTION: SpinTires.exe 0x00a37e90 _FUN_00a37e90 size=1
extern "C" void FUN_00a37e90() {}

// FUNCTION: SpinTires.exe 0x00a37ea0 _FUN_00a37ea0 size=1
extern "C" void FUN_00a37ea0() {}

// FUNCTION: SpinTires.exe 0x00a37eb0 _FUN_00a37eb0 size=1
extern "C" void FUN_00a37eb0() {}

// FUNCTION: SpinTires.exe 0x00a381e0 _FUN_00a381e0 size=1
extern "C" void FUN_00a381e0() {}

// FUNCTION: SpinTires.exe 0x00a381f0 _FUN_00a381f0 size=1
extern "C" void FUN_00a381f0() {}

// FUNCTION: SpinTires.exe 0x00a38250 _FUN_00a38250 size=1
extern "C" void FUN_00a38250() {}

// FUNCTION: SpinTires.exe 0x00a38260 _FUN_00a38260 size=1
extern "C" void FUN_00a38260() {}

// FUNCTION: SpinTires.exe 0x00a382d0 _FUN_00a382d0 size=1
extern "C" void FUN_00a382d0() {}

// FUNCTION: SpinTires.exe 0x00a382e0 _FUN_00a382e0 size=1
extern "C" void FUN_00a382e0() {}

// FUNCTION: SpinTires.exe 0x00a38330 _FUN_00a38330 size=1
extern "C" void FUN_00a38330() {}

// FUNCTION: SpinTires.exe 0x00a38460 _FUN_00a38460 size=1
extern "C" void FUN_00a38460() {}

// FUNCTION: SpinTires.exe 0x00a20640 _PHYSFS_addToSearchPath size=21
extern "C" int PHYSFS_addToSearchPath(const char* dir, int append) {
    return PHYSFS_mount(dir, 0, append);
}

// FUNCTION: SpinTires.exe 0x00a29ff0 ?FixTail@@YIXPAD@Z size=41
// RELOC: 0x12 DIR32 _g_AxCad164
void __fastcall FixTail(char* s) {
    int n = (int)strlen(s);
    char c = s[n - 1];
    *(unsigned short*)(s + n - 1) = g_AxCad164;
    s[n] = c;
    s[n + 1] = 0;
}

// FUNCTION: SpinTires.exe 0x00a37b00 ?StrHash@@YIHHPBD@Z size=58
// 98.9%: only a register-allocation residue remains in the hash step -
// target `add eax,ecx; imul eax,eax,0x401; mov ecx,eax` vs base
// `add ecx,eax; imul ecx,0x401; mov eax,ecx` (same instructions, swapped h/c).
int __fastcall StrHash(int, const char* s) {
    unsigned h = 0;
    char c;
    while ((c = *s++) != 0) {
        h = (h + c) * 0x401;
        h ^= h >> 6;
    }
    h *= 9;
    return (h ^ (h >> 11)) * 0x8001;
}

// FUNCTION: SpinTires.exe 0x00a37d40 ?Classify@@YAPADN@Z size=98
// RELOC: 0x25 DIR32 _g_AxStrZero
// RELOC: 0x45 DIR32 _g_AxStrNaN
// RELOC: 0x56 DIR32 _g_AxStrInf
// RELOC: 0x5d DIR32 _g_AxStrNegInf
char* __cdecl Classify(double x) {
    if (_finite(x) != 0) {
        if (x == 0.0) {
            return g_AxStrZero;
        }
        return 0;
    }
    if (_isnan(x) != 0) {
        return g_AxStrNaN;
    }
    if (x > 0.0) {
        return g_AxStrInf;
    }
    return g_AxStrNegInf;
}

// FUNCTION: SpinTires.exe 0x00a38f60 ?IsNonZeroFinite@@YAHN@Z size=47
int IsNonZeroFinite(double x) {
    if (x == 0.0 || _isnan(x)) {
        return 0;
    }
    return 1;
}

// FUNCTION: SpinTires.exe 0x00a350f0 ?ReallocBlock@@YAPAXHPAXHI@Z size=41
void* __cdecl ReallocBlock(int, void* p, int, unsigned n) {
    if (n == 0) {
        free(p);
        return 0;
    }
    return realloc(p, n);
}

// FUNCTION: SpinTires.exe 0x00a38690 ?Write@AxStream@exe_ax@@QAEXPBXI@Z size=28
void exe_ax::AxStream::Write(const void* p, unsigned n) {
    fwrite(p, 1, n, (FILE*)m_file);
}

// FUNCTION: SpinTires.exe 0x00a3aaa0 ?GetIntOrDefault@@YGHH@Z size=23
// RELOC: 0x01 REL32 FUN_00a391a0
int __stdcall GetIntOrDefault(int def) {
    int r = FUN_00a391a0();
    if (r != 0) {
        int v = *(int*)(r + 0xc);
        if (v != 0) {
            return v;
        }
    }
    return def;
}

// FUNCTION: SpinTires.exe 0x00a3aac0 ?GetCStrOrDefault@@YAPADXZ size=22
// RELOC: 0x01 REL32 FUN_00a391a0
char* GetCStrOrDefault() {
    int r = FUN_00a391a0();
    if (r != 0) {
        char* p = *(char**)(r + 0xc);
        if (p != 0) {
            return p;
        }
    }
    return (char*)0x00c21857;
}

// FUNCTION: SpinTires.exe 0x00a3ab00 ?GetMaskOrZero@@YAHXZ size=15
// RELOC: 0x01 REL32 FUN_00a391a0
int GetMaskOrZero() {
    return FUN_00a391a0() != 0 ? 0xa38330 : 0;
}

// FUNCTION: SpinTires.exe 0x00a3aae0 ?TwinA@@YAHXZ size=11
// RELOC: 0x01 REL32 FUN_00a391a0
int TwinA() {
    return FUN_00a391a0() == 0;
}

// FUNCTION: SpinTires.exe 0x00a3aaf0 ?TwinB@@YAHXZ size=11
// RELOC: 0x01 REL32 FUN_00a391a0
int TwinB() {
    return FUN_00a391a0() == 0;
}

// FUNCTION: SpinTires.exe 0x00a36b20 _QueryType8 size=17
// RELOC: 0x01 REL32 FUN_00a367f0
extern "C" int QueryType8() {
    exe_ax::Node* n = FUN_00a367f0();
    switch (n->m_type) {
    case 8:
        return (int)n->m_value;
    default:
        return 0;
    }
}

// FUNCTION: SpinTires.exe 0x00a36b40 _QueryType2Or7 size=30
// RELOC: 0x01 REL32 FUN_00a367f0
extern "C" int QueryType2Or7() {
    exe_ax::Node* n = FUN_00a367f0();
    switch (n->m_type) {
    case 2:
        return (int)n->m_value;
    case 7:
        return (int)n->m_value + 0x18;
    default:
        return 0;
    }
}

// FUNCTION: SpinTires.exe 0x00a36b80 _QueryNonEmpty size=31
extern "C" int QueryNonEmpty() {
    exe_ax::Node* n = FUN_00a367f0();
    int t = n->m_type;
    return t != 0 && (t != 1 || n->m_value != 0);
}

// FUNCTION: SpinTires.exe 0x00a36c80 _QueryType7Or2 size=27
extern "C" int QueryType7Or2() {
    exe_ax::Node* n = FUN_00a367f0();
    int t = n->m_type;
    if (t == 7 || t == 2) {
        return 1;
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x00a36ce0 _QueryIsNonEmpty6 size=28
extern "C" int QueryIsNonEmpty6() {
    exe_ax::Node* n = FUN_00a367f0();
    if (n->m_type == 6 && n->m_value[6] != 0) {
        return 1;
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x00a36d00 _QueryTypeOrMinus1 size=20
// RELOC: 0x01 REL32 FUN_00a367f0
// RELOC: 0x06 DIR32 _g_AxC285c8
extern "C" int QueryTypeOrMinus1() {
    exe_ax::Node* n = FUN_00a367f0();
    if (n == &g_AxC285c8) {
        return -1;
    }
    return n->m_type;
}



// FUNCTION: SpinTires.exe 0x00a37ec0 ?GetFreeHook@@YAP6AXPAX@ZXZ size=6
// RELOC: 0x01 DIR32 _g_AxFree
void (*GetFreeHook())(void*) {
    return g_AxFree;
}

// FUNCTION: SpinTires.exe 0x00a37ed0 ?GetMallocHook@@YAP6APAXI@ZXZ size=6
// RELOC: 0x01 DIR32 _g_AxMalloc
void* (*GetMallocHook())(unsigned) {
    return g_AxMalloc;
}

// FUNCTION: SpinTires.exe 0x00a388b0 ?ReturnOne@@YAHXZ size=6
int ReturnOne() {
    return 1;
}

// FUNCTION: SpinTires.exe 0x00a39ef0 ?ReturnTwo@@YAHXZ size=6
int ReturnTwo() {
    return 2;
}

// FUNCTION: SpinTires.exe 0x00a389d0 ?ReturnTrue@@YA_NXZ size=3
bool ReturnTrue() {
    return true;
}

// FUNCTION: SpinTires.exe 0x00a38610 ?BoolTrue4@@YG_NH@Z size=5
bool __stdcall BoolTrue4(int) {
    return true;
}

// FUNCTION: SpinTires.exe 0x00a38620 ?BoolTrue4B@@YG_NH@Z size=5
bool __stdcall BoolTrue4B(int) {
    return true;
}

// FUNCTION: SpinTires.exe 0x00a37910 ?Zero64@@YIPAHHPAH@Z size=16
int* __fastcall Zero64(int, int* out) {
    for (int i = 0; i < 64; ++i) {
        out[i] = 0;
    }
    return out;
}

// FUNCTION: SpinTires.exe 0x00a37a80 ?Release@Block@exe_ax@@QAEXXZ size=19
// RELOC: 0x0d DIR32 _g_AxFree
void exe_ax::Block::Release() {
    void* p = m_ptr;
    if (p != &m_inline) {
        g_AxFree(p);
    }
}

// FUNCTION: SpinTires.exe 0x00a37db0 ?IsNaN@@YAHN@Z size=26
int IsNaN(double x) {
    return _isnan(x) != 0;
}

// FUNCTION: SpinTires.exe 0x00a29430 ?Now@@YA_JXZ size=12
__int64 Now() {
    return _time64(0);
}

// FUNCTION: SpinTires.exe 0x00a29470 ?DiffTime@@YAN_J0@Z size=30
double DiffTime(__int64 t1, __int64 t2) {
    return _difftime64(t1, t2);
}

// FUNCTION: SpinTires.exe 0x00a389e0 ?WideLen@@YIHPBG@Z size=30
int __fastcall WideLen(const unsigned short* s) {
    const unsigned short* p = s;
    while (*p) {
        ++p;
    }
    return (int)(p - s);
}

// FUNCTION: SpinTires.exe 0x00a367b0 ?Push3@@YIXPAUSrc3@exe_ax@@PAUVec3@2@@Z size=26
void __fastcall Push3(exe_ax::Src3* src, exe_ax::Vec3* vec) {
    exe_ax::Elem16_3* dst = vec->m_end;
    dst->m_a = src->m_a;
    dst->m_b = src->m_b;
    dst->m_c = src->m_c;
    ++vec->m_end;
}

// FUNCTION: SpinTires.exe 0x00a334e0 ?AxRangeContains@@YIHPAURange16@exe_ax@@PAUElem16@2@@Z size=36
int __fastcall AxRangeContains(exe_ax::Range16* range, exe_ax::Elem16* elem) {
    for (exe_ax::Elem16* e = range->m_begin; e < range->m_end; ++e) {
        if (elem == e) {
            return 1;
        }
    }
    return 0;
}

// FUNCTION: SpinTires.exe 0x00a35120 ?AxTakeCount@@YAPAHPAXPAUPtrCount@exe_ax@@PAH@Z size=30
s32* __cdecl AxTakeCount(void*, exe_ax::PtrCount* pc, s32* out) {
    if (pc->m_count == 0) {
        return 0;
    }
    *out = pc->m_count;
    pc->m_count = 0;
    return pc->m_data;
}

// FUNCTION: SpinTires.exe 0x00a388c0 ?AxFindNonAscii@@YIIIPBE@Z size=20
unsigned __fastcall AxFindNonAscii(unsigned n, const u8* p) {
    unsigned i = 0;
    while (i < n) {
        if (p[i] > 0x7F) {
            return i;
        }
        ++i;
    }
    return n;
}

// FUNCTION: SpinTires.exe 0x00a37e70 ?AxPrefixEq@@YI_NPBD0@Z size=27
bool __fastcall AxPrefixEq(const char* a, const char* b) {
    while (*a && *b == *a) {
        ++a;
        ++b;
    }
    return *a == 0;
}

// FUNCTION: SpinTires.exe 0x00a347e0 ?AxBitLen@@YIII@Z size=37
unsigned __fastcall AxBitLen(unsigned n) {
    unsigned e = 0;
    while (n >= 16) {
        n = (n + 1) >> 1;
        ++e;
    }
    if (n < 8) {
        return n;
    }
    return ((e << 3) + 8) | (n - 8);
}

namespace exe_ax {

// Two strings compared for "greater than": the first differing character
// decides, and a shorter prefix is not greater.
// FUNCTION: SpinTires.exe 0x00a37ef0 ?AxStrGreater@exe_ax@@YA_NPAUAxText@1@0@Z size=80
bool AxStrGreater(AxText* a, AxText* b) {
    if (!a->m_str || !b->m_str) {
        return false;
    }
    return strcmp((const char*)a->m_str, (const char*)b->m_str) > 0;
}

}  // namespace exe_ax

// ---------------------------------------------------------------------------
// LTCG custom-ABI blockers (NOT annotated; documented evidence only).
//
// SpinTires.exe was built with /GL + /LTCG, which rewrote the calling
// convention of many internal template instantiations. In single-TU cl.exe
// mode no standard C++ ABI (__cdecl/__stdcall/__thiscall/__fastcall) can
// express these: a register is read before any write, so it is a live-in
// argument the convention would not place there.
//
// Output pointer in eax (hidden sret/out slot rewritten to eax):
//   0x00a2c4b0  eax=char buffer; builds "cr\0"/"r\0"/"l\0" from flag bits
//   0x00a365e0  ecx=out; eax=node; reads node->+0x10 and stores through ecx
//   0x00a386c0  ecx=buffer, eax=index; if ([esp+4]==1) buffer[index]=0, index++
//   0x00a39020  ecx=this; eax=out; walks +0x10/+0x18 chain, stores node in *eax
//   0x00a39430  ecx=this; eax=out; *eax = this->v ? this->v->+0x14 : 0
//   0x00a39460  ecx=this; eax=out; *eax = this->v ? this->v->+0x10 : 0
//   0x00a39490  ecx=this; eax=out; *eax = this->v ? this->v->+0x1c->+0xc : 0
//   0x00a394c0  ecx=this; eax=out; *eax = this->v ? this->v->+0x1c : 0
//   0x00a39530  ecx=this; eax=out; *eax = (this->v & ~0x3f)->v - 0x20 (or 0)
//   0x00a39570  ecx=this; eax=out; *eax = this->v ? this->v->+0x04 : 0
//   0x00a395a0  ecx=this; eax=out; *eax = this->v->+0x14 if its +0x18 else 0
//   0x00a39620  ecx=this; eax=out; *eax = this->v ? this->v->+0x18 : 0
//   0x00a397b0  ecx=this; eax=out pair; writes {this->v->+0x1c, this->v}
//   0x00a397e0  ecx=this; eax=out pair; writes {this->v->+0x10, this->v}
//   0x00a398c0  ecx=this; eax=out; *eax = this->v->+0xc if its +0x10 else 0
//   0x00a398f0  ecx=this; eax=out; *eax = this->v ? this->v->+0x10 : 0
//   0x00a3a080  ecx=this; eax=out; test on pointer-vs-0 mask 0x00a385e0
//   0x00a3a0d0  ecx=this; eax=out; same mask test, then *eax = this->v
//   0x00a3a0f0  eax=out pair, edx=in, [esp+4]=in; ret 4; mask test as above
//
// Other custom register inputs:
//   0x00a33640  ecx, edx args; edi live-in (writes [edi+0x60]); 24-byte nodes
//   0x00a336e0  ecx, edx args; esi live-in (writes [esi] into [eax+0x3c/0x40])
//   0x00a36570  ecx=this, eax=index, esi=out; index table lookup
//   0x00a37e00  edx, esi args; tree walk comparing +0x18 links
//   0x00a39270  fragment (jne into 0x00a39285); eax=key forwarded, ret 8
//   0x00a39285  eax=key input; map find with inlined strcmp (167 bytes)
//   0x00a39330  fragment (jne into 0x00a39345); eax=key forwarded, ret 0xc
//   0x00a39345  eax=key input; map find variant (235 bytes)
//
// ABI hybrid (this in ecx, stack argument, caller-clean ret):
//   0x00a31080  ?Check@BufCheck@exe_ax@@QAE_NH@Z
//               target: `mov eax,[ecx+8] ... cmp dword ptr [esp+4],0 ... ret`
//               source: __thiscall member emits `ret 4` (callee-clean) instead
//               of the target's plain `ret`; no standard member convention is
//               caller-clean while keeping `this` in ecx.
// ---------------------------------------------------------------------------

// === WAVE 31 HARVEST (exe_ax) ===
extern "C" void FUN_00572320();

// FUNCTION: SpinTires.exe 0x00a39e20 _w31_thunk_00a39e20 size=5
// RELOC: 0x1 REL32 _FUN_00572320
extern "C" void w31_thunk_00a39e20(void) {
    FUN_00572320();
}

// === WAVE 31 HARVEST (exe_ax) ===
extern "C" __declspec(dllimport) void __cdecl free(void* p);
extern "C" void FUN_00a39070();

// FUNCTION: SpinTires.exe 0x00a385e0 _FUN_00a385e0 size=1
extern "C" void FUN_00a385e0(void) {}

// FUNCTION: SpinTires.exe 0x00a38a80 _free_thunk size=6
extern "C" void __cdecl free_thunk(void* p) {
    free(p);
}

// FUNCTION: SpinTires.exe 0x00a390e0 _w31_thunk_00a390e0 size=5
// RELOC: 0x1 REL32 _FUN_00a39070
extern "C" void w31_thunk_00a390e0(void) {
    FUN_00a39070();
}
