#include "exe/exe_ax.h"

extern "C" u8 g_AxBinMap[];                  // SpinTires.exe 0x00c27f5c
extern "C" int strcmp(const char*, const char*);  // /Oi intrinsic (inlined)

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

}  // namespace exe_ax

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
