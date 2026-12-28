// SpinTires.exe shape twins of already-MATCH templates, block w50_twins_a.
// Scanner: python3 tools/twin_scan.py 0x00400000 0x00700000 /tmp/opencode/w50_a.tsv
//
// Every function below is a full-body REL32-masked byte match of a 100% MATCH
// template (the only differing bytes are masked call/immediate fields), so the
// template's source is reused and the per-site referents are re-pinned from
// the target instruction stream.
//
// Screening ledger for 0x00400000..0x006fffff (19 claimed, 1,093 B):
//   * tools/twin_scan.py: 963 candidates over 28 distinct templates. 540 x 7 B
//     (0x005243e0 push-ecx family, template 45.0%), 235 x 32 B (0x00402c60,
//     20.0%, LTCG-ABI live-in EDI/ESI) and 45 x 23 B (fucomi/fcmov min/max)
//     match templates that are themselves documented walls, not 100%.
//     100 x 6 B MSVCP90 std::string dtor `jmp [IAT]` thunks excluded.
//   * Re-scan against the full 100%-MATCH template set (26,244 functions,
//     report sizes so functions.tsv truncation cannot hide twins): 206 distinct
//     unclaimed VAs -> 121 jmp/tail thunks (excluded), 26 byte-identical
//     /OPT:ICF aliases (excluded, e.g. 0x006b3130 == 0x007659a0), 19 claimed
//     here, 40 masked twins deferred (residue is only the address-relative
//     call encoding; same source shape, no new referent).
//
// std::_Tree::_Erase recursive subtree deallocator instantiations
// (exe_w38::TreeErase<ColorOff, Tag> from exe/exe_w38_misc.h). The masked
// residue of every site is exactly the self-call rel32; the tag parameter
// never reaches the code and only disambiguates the COMDAT.
#include "../include/exe/w50_twins_a.h"

// FUNCTION: SpinTires.exe 0x00425690 ?Erase@?$TreeErase@$0BE@$0GE@@exe_w38@@QAEXPAU?$RbNode@$0BE@@2@@Z size=53
template struct exe_w38::TreeErase<0x14, 100>;

// FUNCTION: SpinTires.exe 0x00425cf0 ?Erase@?$TreeErase@$0BE@$0GF@@exe_w38@@QAEXPAU?$RbNode@$0BE@@2@@Z size=53
template struct exe_w38::TreeErase<0x14, 101>;

// FUNCTION: SpinTires.exe 0x004cd040 ?Erase@?$TreeErase@$0BE@$0GG@@exe_w38@@QAEXPAU?$RbNode@$0BE@@2@@Z size=53
template struct exe_w38::TreeErase<0x14, 102>;

// FUNCTION: SpinTires.exe 0x004d4bf0 ?Erase@?$TreeErase@$0BE@$0GH@@exe_w38@@QAEXPAU?$RbNode@$0BE@@2@@Z size=53
template struct exe_w38::TreeErase<0x14, 103>;

// FUNCTION: SpinTires.exe 0x00425760 ?Erase@?$TreeErase@$0BA@$0GE@@exe_w38@@QAEXPAU?$RbNode@$0BA@@2@@Z size=53
template struct exe_w38::TreeErase<0x10, 100>;

// FUNCTION: SpinTires.exe 0x00425820 ?Erase@?$TreeErase@$0BA@$0GF@@exe_w38@@QAEXPAU?$RbNode@$0BA@@2@@Z size=53
template struct exe_w38::TreeErase<0x10, 101>;

// FUNCTION: SpinTires.exe 0x00437380 ?Erase@?$TreeErase@$0BA@$0GG@@exe_w38@@QAEXPAU?$RbNode@$0BA@@2@@Z size=53
template struct exe_w38::TreeErase<0x10, 102>;

// FUNCTION: SpinTires.exe 0x0049e460 ?Erase@?$TreeErase@$0BA@$0GH@@exe_w38@@QAEXPAU?$RbNode@$0BA@@2@@Z size=53
template struct exe_w38::TreeErase<0x10, 103>;

// FUNCTION: SpinTires.exe 0x005230c0 ?Erase@?$TreeErase@$0BA@$0GI@@exe_w38@@QAEXPAU?$RbNode@$0BA@@2@@Z size=53
template struct exe_w38::TreeErase<0x10, 104>;

// FUNCTION: SpinTires.exe 0x0052d0a0 ?Erase@?$TreeErase@$0BA@$0GJ@@exe_w38@@QAEXPAU?$RbNode@$0BA@@2@@Z size=53
template struct exe_w38::TreeErase<0x10, 105>;

// ---------------------------------------------------------------------------
// Ao-style record push-back twins (shapes from exe/exe_ao.cpp).
// ---------------------------------------------------------------------------
extern "C" u32 g_Alloc; // 0x00c9d034 (allocator object)
extern "C" void __cdecl FUN_00597460(void* pool, void* self, int elemSize);

// FUNCTION: SpinTires.exe 0x0053f2e0 ?Push@Push4B_53f2e0@w50@@QAEXPBUAoRec4@2@@Z size=73
// RELOC: 0x14 DIR32 _g_Alloc
// RELOC: 0x19 REL32 _FUN_00597460
void w50::Push4B_53f2e0::Push(const AoRec4* src) {
    if (m_count == (s32)(m_cap & 0x3fffffff)) {
        FUN_00597460(&g_Alloc, this, 16);
    }
    AoRec4* slot = (AoRec4*)((char*)m_data + m_count * sizeof(AoRec4));
    ((slot->m_0 = src->m_0, slot->m_4 = src->m_4, slot->m_8 = src->m_8, slot->m_c = src->m_c));
    ++m_count;
}

// FUNCTION: SpinTires.exe 0x005d3490 ?Push@Push4B_5d3490@w50@@QAEXPBUAoRec4@2@@Z size=73
// RELOC: 0x14 DIR32 _g_Alloc
// RELOC: 0x19 REL32 _FUN_00597460
void w50::Push4B_5d3490::Push(const AoRec4* src) {
    if (m_count == (s32)(m_cap & 0x3fffffff)) {
        FUN_00597460(&g_Alloc, this, 16);
    }
    AoRec4* slot = (AoRec4*)((char*)m_data + m_count * sizeof(AoRec4));
    ((slot->m_0 = src->m_0, slot->m_4 = src->m_4, slot->m_8 = src->m_8, slot->m_c = src->m_c));
    ++m_count;
}

// FUNCTION: SpinTires.exe 0x005d2f20 ?Push@Push4A_5d2f20@w50@@QAEXPAXPBUAoRec4@2@@Z size=73
// RELOC: 0x19 REL32 _FUN_00597460
void w50::Push4A_5d2f20::Push(void* buf, const AoRec4* src) {
    if (m_count == (s32)(m_cap & 0x3fffffff)) {
        FUN_00597460(buf, this, 16);
    }
    AoRec4* slot = (AoRec4*)((char*)m_data + m_count * sizeof(AoRec4));
    ((slot->m_0 = src->m_0, slot->m_4 = src->m_4, slot->m_8 = src->m_8, slot->m_c = src->m_c));
    ++m_count;
}

// FUNCTION: SpinTires.exe 0x005b3900 ?Push@Push3A_5b3900@w50@@QAEXPAXPBUAoTriple3@2@@Z size=74
// RELOC: 0x19 REL32 _FUN_00597460
void w50::Push3A_5b3900::Push(void* buf, const AoTriple3* src) {
    if (m_count == (s32)(m_cap & 0x3fffffff)) {
        FUN_00597460(buf, this, 12);
    }
    AoTriple3* slot = (AoTriple3*)((char*)m_data + m_count * sizeof(AoTriple3));
    if (slot) {
        ((slot->m_0 = src->m_0, slot->m_4 = src->m_4, slot->m_8 = src->m_8));
    }
    ++m_count;
}

// FUNCTION: SpinTires.exe 0x005b3cd0 ?Push@Push3B_5b3cd0@w50@@QAEXPBUAoTriple3@2@@Z size=74
// RELOC: 0x14 DIR32 _g_Alloc
// RELOC: 0x19 REL32 _FUN_00597460
void w50::Push3B_5b3cd0::Push(const AoTriple3* src) {
    if (m_count == (s32)(m_cap & 0x3fffffff)) {
        FUN_00597460(&g_Alloc, this, 12);
    }
    AoTriple3* slot = (AoTriple3*)((char*)m_data + m_count * sizeof(AoTriple3));
    if (slot) {
        ((slot->m_0 = src->m_0, slot->m_4 = src->m_4, slot->m_8 = src->m_8));
    }
    ++m_count;
}

// ---------------------------------------------------------------------------
// Second-slot pair apply twins (shape from exe/exe_o.cpp).
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x005c7760 ?Apply@?$ZeroPairInto@$0GE@@w50@@QAEPAU12@H@Z size=32
// RELOC: 0x09 REL32 ?Method@SecondSlot@w50@@QAEPAXH@Z
// RELOC: 0x16 REL32 ?Method@SecondSlot@w50@@QAEPAXH@Z
template struct w50::ZeroPairInto<100>;

// FUNCTION: SpinTires.exe 0x005c79b0 ?Apply@?$ZeroPairInto@$0GF@@w50@@QAEPAU12@H@Z size=32
// RELOC: 0x09 REL32 ?Method@SecondSlot@w50@@QAEPAXH@Z
// RELOC: 0x16 REL32 ?Method@SecondSlot@w50@@QAEPAXH@Z
template struct w50::ZeroPairInto<101>;

// ---------------------------------------------------------------------------
// Growable buffer twins (shape from exe/exe_s.cpp).
// ---------------------------------------------------------------------------
// FUNCTION: SpinTires.exe 0x005d2b10 ?GrowCtx@?$GrowT@$07$0GE@@w50@@QAEPAEPAHH@Z size=66
// RELOC: 0x2d REL32 _FUN_005973d0
template u8* w50::GrowT<8, 100>::GrowCtx(int*, int);

// FUNCTION: SpinTires.exe 0x005d2c60 ?GrowGlobal@?$GrowT@$07$0GF@@w50@@QAEPAEH@Z size=66
// RELOC: 0x2d REL32 _FUN_005973d0
template u8* w50::GrowT<8, 101>::GrowGlobal(int);
