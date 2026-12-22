#pragma once

#include "decomp_macros.h"

// ---------------------------------------------------------------------------
// SpinTires.exe 0x00520000..0x0053ffff leaf helpers (unit exe/exe_j).
//
// As in the other exe ranges, much of this range consists of whole-program-
// optimized (/GL + /LTCG) block copy/compare helpers taking their inputs in
// custom registers (ecx/edx/eax read before any write). Those are NOT
// annotated here; see the "LTCG custom-register blockers" note at the end of
// exe_j.cpp for per-function evidence. Everything below uses a standard ABI.
//
// This range is dominated by ICF-folded families: the same accessor shape
// appears at many VAs with identical bytes. Each VA still needs its own
// mangled symbol, so each duplicate gets its own struct type.
// ---------------------------------------------------------------------------

namespace exe_j {

// ---------------------------------------------------------------------------
// Guarded reference counters (+0x18 pointer, +0x1c count):
//   if (m_cnt != 0 && --m_cnt == 0) m_ptr = 0;
// 7 ICF copies.
// ---------------------------------------------------------------------------
struct GuardA { u8 m_pad[0x18]; s32 m_ptr; s32 m_cnt; void Release(); };
struct GuardB { u8 m_pad[0x18]; s32 m_ptr; s32 m_cnt; void Release(); };
struct GuardC { u8 m_pad[0x18]; s32 m_ptr; s32 m_cnt; void Release(); };
struct GuardD { u8 m_pad[0x18]; s32 m_ptr; s32 m_cnt; void Release(); };
struct GuardE { u8 m_pad[0x18]; s32 m_ptr; s32 m_cnt; void Release(); };
struct GuardF { u8 m_pad[0x18]; s32 m_ptr; s32 m_cnt; void Release(); };
struct GuardG { u8 m_pad[0x18]; s32 m_ptr; s32 m_cnt; void Release(); };
DECOMP_OFFSET_ASSERT(GuardA, m_ptr, 0x18);
DECOMP_OFFSET_ASSERT(GuardA, m_cnt, 0x1C);
DECOMP_OFFSET_ASSERT(GuardG, m_ptr, 0x18);
DECOMP_OFFSET_ASSERT(GuardG, m_cnt, 0x1C);

// ---------------------------------------------------------------------------
// Zero checks on a count at +0x1c: return m_cnt == 0. 5 ICF copies.
// ---------------------------------------------------------------------------
struct ZeroA { u8 m_pad[0x1C]; s32 m_cnt; int IsZero() const; };
struct ZeroB { u8 m_pad[0x1C]; s32 m_cnt; int IsZero() const; };
struct ZeroC { u8 m_pad[0x1C]; s32 m_cnt; int IsZero() const; };
struct ZeroD { u8 m_pad[0x1C]; s32 m_cnt; int IsZero() const; };
struct ZeroE { u8 m_pad[0x1C]; s32 m_cnt; int IsZero() const; };
DECOMP_OFFSET_ASSERT(ZeroA, m_cnt, 0x1C);
DECOMP_OFFSET_ASSERT(ZeroE, m_cnt, 0x1C);

// ---------------------------------------------------------------------------
// Intrusive-list splice helpers (identical to the exe_e Node11/Node29 pair,
// but with the sentinel flag at different offsets). The node keeps a primary
// ring (m_prev/m_next) plus a secondary link (m_alt); the owner exposes the
// ring root at +0x18. Sentinel offsets: 0x11, 0x11, 0x49, 0x2d, 0x35, 0x31,
// 0x5d.
// ---------------------------------------------------------------------------
struct Owner11a;
struct Node11a {
    Node11a* m_alt;     // +0x00
    Node11a* m_prev;    // +0x04
    Node11a* m_next;    // +0x08
    u8 m_pad0C[0x05];   // +0x0C..+0x10
    u8 m_isnil;         // +0x11
    void SpliceAlt(Owner11a* owner);
    void SpliceNext(Owner11a* owner);
};
DECOMP_OFFSET_ASSERT(Node11a, m_alt, 0x00);
DECOMP_OFFSET_ASSERT(Node11a, m_prev, 0x04);
DECOMP_OFFSET_ASSERT(Node11a, m_next, 0x08);
DECOMP_OFFSET_ASSERT(Node11a, m_isnil, 0x11);
struct Owner11a { u8 m_pad00[0x18]; Node11a* m_root; };
DECOMP_OFFSET_ASSERT(Owner11a, m_root, 0x18);

struct Owner11b;
struct Node11b {
    Node11b* m_alt;
    Node11b* m_prev;
    Node11b* m_next;
    u8 m_pad0C[0x05];
    u8 m_isnil;         // +0x11
    void SpliceAlt(Owner11b* owner);
    void SpliceNext(Owner11b* owner);
};
DECOMP_OFFSET_ASSERT(Node11b, m_isnil, 0x11);
struct Owner11b { u8 m_pad00[0x18]; Node11b* m_root; };
DECOMP_OFFSET_ASSERT(Owner11b, m_root, 0x18);

struct Owner49;
struct Node49 {
    Node49* m_alt;
    Node49* m_prev;
    Node49* m_next;
    u8 m_pad0C[0x3D];
    u8 m_isnil;         // +0x49
    void SpliceAlt(Owner49* owner);
    void SpliceNext(Owner49* owner);
};
DECOMP_OFFSET_ASSERT(Node49, m_isnil, 0x49);
struct Owner49 { u8 m_pad00[0x18]; Node49* m_root; };
DECOMP_OFFSET_ASSERT(Owner49, m_root, 0x18);

struct Owner2d;
struct Node2d {
    Node2d* m_alt;
    Node2d* m_prev;
    Node2d* m_next;
    u8 m_pad0C[0x21];
    u8 m_isnil;         // +0x2d
    void SpliceAlt(Owner2d* owner);
    void SpliceNext(Owner2d* owner);
};
DECOMP_OFFSET_ASSERT(Node2d, m_isnil, 0x2D);
struct Owner2d { u8 m_pad00[0x18]; Node2d* m_root; };
DECOMP_OFFSET_ASSERT(Owner2d, m_root, 0x18);

struct Owner35;
struct Node35 {
    Node35* m_alt;
    Node35* m_prev;
    Node35* m_next;
    u8 m_pad0C[0x29];
    u8 m_isnil;         // +0x35
    void SpliceAlt(Owner35* owner);
    void SpliceNext(Owner35* owner);
};
DECOMP_OFFSET_ASSERT(Node35, m_isnil, 0x35);
struct Owner35 { u8 m_pad00[0x18]; Node35* m_root; };
DECOMP_OFFSET_ASSERT(Owner35, m_root, 0x18);

struct Owner31;
struct Node31 {
    Node31* m_alt;
    Node31* m_prev;
    Node31* m_next;
    u8 m_pad0C[0x25];
    u8 m_isnil;         // +0x31
    void SpliceAlt(Owner31* owner);
    void SpliceNext(Owner31* owner);
};
DECOMP_OFFSET_ASSERT(Node31, m_isnil, 0x31);
struct Owner31 { u8 m_pad00[0x18]; Node31* m_root; };
DECOMP_OFFSET_ASSERT(Owner31, m_root, 0x18);

struct Owner5d;
struct Node5d {
    Node5d* m_alt;
    Node5d* m_prev;
    Node5d* m_next;
    u8 m_pad0C[0x51];
    u8 m_isnil;         // +0x5d
    void SpliceAlt(Owner5d* owner);
    void SpliceNext(Owner5d* owner);
};
DECOMP_OFFSET_ASSERT(Node5d, m_isnil, 0x5D);
struct Owner5d { u8 m_pad00[0x18]; Node5d* m_root; };
DECOMP_OFFSET_ASSERT(Owner5d, m_root, 0x18);

// ---------------------------------------------------------------------------
// 4-float vector subtract: this -= v (x87, /fp:precise roundtrips).
// 2 ICF copies.
// ---------------------------------------------------------------------------
struct SubVecA { float m_x; float m_y; float m_z; float m_w; void Sub(const SubVecA* v); };
struct SubVecB { float m_x; float m_y; float m_z; float m_w; void Sub(const SubVecB* v); };
DECOMP_SIZE_ASSERT(SubVecA, 0x10);
DECOMP_SIZE_ASSERT(SubVecB, 0x10);

// ---------------------------------------------------------------------------
// Memberwise copies: 4 int dwords; a 3-element 16-byte array; and variants
// whose +0x10 field is a float (flds/fstps roundtrip in the middle).
// ---------------------------------------------------------------------------
struct Copy16 {
    s32 m_00; s32 m_04; s32 m_08; s32 m_0c;
    void CopyFrom(const Copy16* v);
};
DECOMP_SIZE_ASSERT(Copy16, 0x10);

struct Elem16 { s32 m_0; s32 m_4; s32 m_8; s32 m_c; };
DECOMP_SIZE_ASSERT(Elem16, 0x10);
struct Copy48 {
    Elem16 m_e[3];
    Copy48* CopyFrom(const Copy48* v);
};
DECOMP_SIZE_ASSERT(Copy48, 0x30);

struct Copy28 {
    s32 m_00; s32 m_04; s32 m_08; s32 m_0c;
    float m_f10;
    s32 m_14; s32 m_18; s32 m_1c;
    Copy28* CopyFrom(const Copy28* v);
};
DECOMP_SIZE_ASSERT(Copy28, 0x20);
DECOMP_OFFSET_ASSERT(Copy28, m_f10, 0x10);

struct Copy68 {
    s32 m_00; s32 m_04; s32 m_08; s32 m_0c;
    float m_f10;
    s32 m_14; s32 m_18; s32 m_1c;
    s32 m_20; s32 m_24; s32 m_28; s32 m_2c;
    s32 m_30; s32 m_34; s32 m_38; s32 m_3c;
    s32 m_40;
    Copy68* CopyFrom(const Copy68* v);
};
DECOMP_SIZE_ASSERT(Copy68, 0x44);
DECOMP_OFFSET_ASSERT(Copy68, m_f10, 0x10);

// ---------------------------------------------------------------------------
// Walk a next-ring at +0x0c down to the node whose m_next is null.
// ---------------------------------------------------------------------------
struct TailNode {
    u8 m_pad00[0x0C];
    TailNode* m_next;   // +0x0C
    TailNode* GetTail();
};
DECOMP_OFFSET_ASSERT(TailNode, m_next, 0x0C);

// ---------------------------------------------------------------------------
// Table/element accessors (all __thiscall).
// ---------------------------------------------------------------------------
struct Arr6c { u8 m_pad00[0x6C]; s32* m_arr; int GetAt(int i); };
DECOMP_OFFSET_ASSERT(Arr6c, m_arr, 0x6C);

struct Slots18Elem { s32 m_value; u8 m_pad[0x0C]; };
DECOMP_SIZE_ASSERT(Slots18Elem, 0x10);
struct Slots18 { u8 m_pad00[0x18]; Slots18Elem* m_slots; int GetFlag(int i); };
DECOMP_OFFSET_ASSERT(Slots18, m_slots, 0x18);

struct SlotsB8 { u8 m_pad00[0xB8]; u8* m_base; void* GetAt(int i); };
DECOMP_OFFSET_ASSERT(SlotsB8, m_base, 0xB8);

struct Base16 { u8* m_base; void* GetAt(int i); };
struct PtrBase { u8* m_base; u8* GetAt(int off); };
struct Arr4b { u8* m_base; void* GetAt(int i); };
struct Arr2b { u8* m_base; void* GetAt(int i); };
struct Base70 { u8* m_base; void* GetAt(int i); };
struct Base16b { u8* m_base; void* GetAt(int i); };

// ---------------------------------------------------------------------------
// Byte setters: m_b = v. 7 copies at +0, one at +0x24, one at +0x25.
// ---------------------------------------------------------------------------
struct SetB0a { u8 m_b; void Set(u8 v); };
struct SetB0b { u8 m_b; void Set(u8 v); };
struct SetB0c { u8 m_b; void Set(u8 v); };
struct SetB0d { u8 m_b; void Set(u8 v); };
struct SetB0e { u8 m_b; void Set(u8 v); };
struct SetB0f { u8 m_b; void Set(u8 v); };
struct SetB0g { u8 m_b; void Set(u8 v); };
struct SetB24 { u8 m_pad00[0x24]; u8 m_b; void Set(u8 v); };
DECOMP_OFFSET_ASSERT(SetB24, m_b, 0x24);
struct SetB25 { u8 m_pad00[0x25]; u8 m_b; void Set(u8 v); };
DECOMP_OFFSET_ASSERT(SetB25, m_b, 0x25);

// ---------------------------------------------------------------------------
// Dword clears at +4 (void), 5 ICF copies, plus one returning this.
// ---------------------------------------------------------------------------
struct ClearD4a { u8 m_pad00[0x04]; s32 m_d; void Clear(); };
struct ClearD4b { u8 m_pad00[0x04]; s32 m_d; void Clear(); };
struct ClearD4c { u8 m_pad00[0x04]; s32 m_d; void Clear(); };
struct ClearD4d { u8 m_pad00[0x04]; s32 m_d; void Clear(); };
struct ClearD4e { u8 m_pad00[0x04]; s32 m_d; void Clear(); };
struct ClearD4f { u8 m_pad00[0x04]; s32 m_d; ClearD4f* Clear(); };
DECOMP_OFFSET_ASSERT(ClearD4a, m_d, 0x04);
DECOMP_OFFSET_ASSERT(ClearD4f, m_d, 0x04);

// ---------------------------------------------------------------------------
// {0, 0, 0x80000000} triple init, returning this. 6 ICF copies.
// ---------------------------------------------------------------------------
struct Init3a { s32 m_a; s32 m_b; s32 m_c; Init3a* Init(); };
struct Init3b { s32 m_a; s32 m_b; s32 m_c; Init3b* Init(); };
struct Init3c { s32 m_a; s32 m_b; s32 m_c; Init3c* Init(); };
struct Init3d { s32 m_a; s32 m_b; s32 m_c; Init3d* Init(); };
struct Init3e { s32 m_a; s32 m_b; s32 m_c; Init3e* Init(); };
struct Init3f { s32 m_a; s32 m_b; s32 m_c; Init3f* Init(); };
DECOMP_SIZE_ASSERT(Init3a, 0x0C);

// ---------------------------------------------------------------------------
// Array empty checks over (first +0x0c, last +0x10):
//   ((m_last - m_first) & ~(elemsize-1)) == 0
// ---------------------------------------------------------------------------
struct EmpA { u8 m_pad00[0x0C]; s32 m_first; s32 m_last; int IsEmpty() const; };
struct EmpB { u8 m_pad00[0x0C]; s32 m_first; s32 m_last; int IsEmpty() const; };
struct EmpC { u8 m_pad00[0x0C]; s32 m_first; s32 m_last; int IsEmpty() const; };
struct EmpD { u8 m_pad00[0x0C]; s32 m_first; s32 m_last; int IsEmpty() const; };
struct EmpE { u8 m_pad00[0x0C]; s32 m_first; s32 m_last; int IsEmpty() const; };
struct EmpF { u8 m_pad00[0x0C]; s32 m_first; s32 m_last; int IsEmpty() const; };
struct EmpG { u8 m_pad00[0x0C]; s32 m_first; s32 m_last; int IsEmpty() const; };
DECOMP_OFFSET_ASSERT(EmpA, m_first, 0x0C);
DECOMP_OFFSET_ASSERT(EmpA, m_last, 0x10);

// ---------------------------------------------------------------------------
// Element counts over (first +0x0c, last +0x10): (last - first) >> k.
// ---------------------------------------------------------------------------
struct SzA { u8 m_pad00[0x0C]; s32 m_first; s32 m_last; int Size() const; };
struct SzB { u8 m_pad00[0x0C]; s32 m_first; s32 m_last; int Size() const; };
struct SzC { u8 m_pad00[0x0C]; s32 m_first; s32 m_last; int Size() const; };
struct SzD { u8 m_pad00[0x0C]; s32 m_first; s32 m_last; int Size() const; };
struct SzE { u8 m_pad00[0x0C]; s32 m_first; s32 m_last; int Size() const; };
struct SzF { u8 m_pad00[0x0C]; s32 m_first; s32 m_last; int Size() const; };
struct SzG { u8 m_pad00[0x0C]; s32 m_first; s32 m_last; int Size() const; };
struct SzH { u8 m_pad00[0x0C]; s32 m_first; s32 m_last; int Size() const; };
struct SzI { u8 m_pad00[0x0C]; s32 m_first; s32 m_last; int Size() const; };
struct SzJ { u8 m_pad00[0x0C]; s32 m_first; s32 m_last; int Size() const; };
struct SzK { u8 m_pad00[0x0C]; s32 m_first; s32 m_last; int Size() const; };
struct SzL { u8 m_pad00[0x0C]; s32 m_first; s32 m_last; int Size() const; };
DECOMP_OFFSET_ASSERT(SzA, m_first, 0x0C);
DECOMP_OFFSET_ASSERT(SzA, m_last, 0x10);

// ---------------------------------------------------------------------------
// Guarded magic-division counts over (first +0x0c, last +0x14):
//   first == 0 ? 0 : (last - first) / N
// N = 148, 24, 28, 40, 20, 100.
// ---------------------------------------------------------------------------
struct CntA { u8 m_pad00[0x0C]; s32 m_first; u8 m_pad10[0x04]; s32 m_last; int GetCount() const; };
struct CntB { u8 m_pad00[0x0C]; s32 m_first; u8 m_pad10[0x04]; s32 m_last; int GetCount() const; };
struct CntC { u8 m_pad00[0x0C]; s32 m_first; u8 m_pad10[0x04]; s32 m_last; int GetCount() const; };
struct CntD { u8 m_pad00[0x0C]; s32 m_first; u8 m_pad10[0x04]; s32 m_last; int GetCount() const; };
struct CntE { u8 m_pad00[0x0C]; s32 m_first; u8 m_pad10[0x04]; s32 m_last; int GetCount() const; };
struct CntF { u8 m_pad00[0x0C]; s32 m_first; u8 m_pad10[0x04]; s32 m_last; int GetCount() const; };
DECOMP_OFFSET_ASSERT(CntA, m_first, 0x0C);
DECOMP_OFFSET_ASSERT(CntA, m_last, 0x14);

// ---------------------------------------------------------------------------
// Bitmask getter at +8: return m_v & 0x3fffffff. 6 ICF copies.
// ---------------------------------------------------------------------------
struct MaskA { u8 m_pad00[0x08]; s32 m_v; int Get() const; };
struct MaskB { u8 m_pad00[0x08]; s32 m_v; int Get() const; };
struct MaskC { u8 m_pad00[0x08]; s32 m_v; int Get() const; };
struct MaskD { u8 m_pad00[0x08]; s32 m_v; int Get() const; };
struct MaskE { u8 m_pad00[0x08]; s32 m_v; int Get() const; };
struct MaskF { u8 m_pad00[0x08]; s32 m_v; int Get() const; };
DECOMP_OFFSET_ASSERT(MaskA, m_v, 0x08);

// ---------------------------------------------------------------------------
// Byte getter at +0xe8, dword setter at +0x2c, float setters at +0xbc/+0x12c,
// byte out-getter at +0xb2.
// ---------------------------------------------------------------------------
struct GetBe8 { u8 m_pad00[0xE8]; u8 m_b; int Get() const; };
DECOMP_OFFSET_ASSERT(GetBe8, m_b, 0xE8);
struct SetD2c { u8 m_pad00[0x2C]; s32 m_d; void Set(s32 v); };
DECOMP_OFFSET_ASSERT(SetD2c, m_d, 0x2C);
struct SetFbc { u8 m_pad00[0xBC]; float m_f; void Set(float v); };
DECOMP_OFFSET_ASSERT(SetFbc, m_f, 0xBC);
struct SetF12c { u8 m_pad00[0x12C]; float m_f; void Set(float v); };
DECOMP_OFFSET_ASSERT(SetF12c, m_f, 0x12C);
struct GetB2 { u8 m_pad00[0xB2]; u8 m_b; u8* Get(u8* out) const; };
DECOMP_OFFSET_ASSERT(GetB2, m_b, 0xB2);

// ---------------------------------------------------------------------------
// Vtable/pointer inits. The +0 stores are raw .rdata addresses (no PE
// .reloc); they are pinned with explicit RELOC annotations in exe_j.cpp.
// ---------------------------------------------------------------------------
struct VTInit1 { s32 m_p0; float m_f4; VTInit1* Init(); };
DECOMP_OFFSET_ASSERT(VTInit1, m_p0, 0x00);
DECOMP_OFFSET_ASSERT(VTInit1, m_f4, 0x04);
struct VTInit2 { s32 m_p0; VTInit2* Init(); };
DECOMP_OFFSET_ASSERT(VTInit2, m_p0, 0x00);

// 3-field clear at +0x20/+0x24/+0x28, returning this.
struct Clear3 {
    u8 m_pad00[0x20];
    u8 m_b;             // +0x20
    s32 m_d24;          // +0x24
    s32 m_d28;          // +0x28
    Clear3* Clear();
};
DECOMP_OFFSET_ASSERT(Clear3, m_b, 0x20);
DECOMP_OFFSET_ASSERT(Clear3, m_d24, 0x24);
DECOMP_OFFSET_ASSERT(Clear3, m_d28, 0x28);

// Wide init: vptr at +0, float at +4 (stored last), 1.0f stored twice at
// +0x20, -1 at +0x24/+0x28/+0x30, 0 at +0x50/+0x60.
struct GGInit {
    s32 m_p0;           // +0x00
    float m_f4;         // +0x04
    u8 m_pad08[0x18];   // +0x08..+0x1F
    float m_f20;        // +0x20
    s32 m_i24;          // +0x24
    s32 m_i28;          // +0x28
    s32 m_pad2c;        // +0x2C
    s32 m_i30;          // +0x30
    u8 m_pad34[0x1C];   // +0x34..+0x4F
    s32 m_i50;          // +0x50
    u8 m_pad54[0x0C];   // +0x54..+0x5F
    s32 m_i60;          // +0x60
    GGInit* Init();
};
DECOMP_OFFSET_ASSERT(GGInit, m_p0, 0x00);
DECOMP_OFFSET_ASSERT(GGInit, m_f4, 0x04);
DECOMP_OFFSET_ASSERT(GGInit, m_f20, 0x20);
DECOMP_OFFSET_ASSERT(GGInit, m_i24, 0x24);
DECOMP_OFFSET_ASSERT(GGInit, m_i28, 0x28);
DECOMP_OFFSET_ASSERT(GGInit, m_i30, 0x30);
DECOMP_OFFSET_ASSERT(GGInit, m_i50, 0x50);
DECOMP_OFFSET_ASSERT(GGInit, m_i60, 0x60);

// ---------------------------------------------------------------------------
// Widget: 0x70-byte block with byte/word/dword flags, eight 0.0f floats at
// +0x30..+0x4C, four dwords copied from a .rdata constant at +0x50..+0x5C and
// four 1.0f floats at +0x60..+0x6C.
// ---------------------------------------------------------------------------
struct Widget {
    u8 m_b0;            // +0x00
    u8 m_b1;            // +0x01
    u16 m_w2;           // +0x02
    s32 m_d4;           // +0x04
    u16 m_w8;           // +0x08
    u16 m_wa;           // +0x0A
    s32 m_dc;           // +0x0C
    s32 m_d10;          // +0x10
    u8 m_pad14[0x1B];   // +0x14..+0x2E
    u8 m_b2f;           // +0x2F
    float m_f30;        // +0x30
    float m_f34;        // +0x34
    float m_f38;        // +0x38
    float m_f3c;        // +0x3C
    float m_f40;        // +0x40
    float m_f44;        // +0x44
    float m_f48;        // +0x48
    float m_f4c;        // +0x4C
    s32 m_x50;          // +0x50
    s32 m_x54;          // +0x54
    s32 m_x58;          // +0x58
    s32 m_x5c;          // +0x5C
    float m_f60;        // +0x60
    float m_f64;        // +0x64
    float m_f68;        // +0x68
    float m_f6c;        // +0x6C
    Widget* Init(u8 v);
    Widget* Reset();
};
DECOMP_SIZE_ASSERT(Widget, 0x70);
DECOMP_OFFSET_ASSERT(Widget, m_b0, 0x00);
DECOMP_OFFSET_ASSERT(Widget, m_b1, 0x01);
DECOMP_OFFSET_ASSERT(Widget, m_w2, 0x02);
DECOMP_OFFSET_ASSERT(Widget, m_d4, 0x04);
DECOMP_OFFSET_ASSERT(Widget, m_w8, 0x08);
DECOMP_OFFSET_ASSERT(Widget, m_wa, 0x0A);
DECOMP_OFFSET_ASSERT(Widget, m_dc, 0x0C);
DECOMP_OFFSET_ASSERT(Widget, m_d10, 0x10);
DECOMP_OFFSET_ASSERT(Widget, m_b2f, 0x2F);
DECOMP_OFFSET_ASSERT(Widget, m_f30, 0x30);
DECOMP_OFFSET_ASSERT(Widget, m_f4c, 0x4C);
DECOMP_OFFSET_ASSERT(Widget, m_x50, 0x50);
DECOMP_OFFSET_ASSERT(Widget, m_x5c, 0x5C);
DECOMP_OFFSET_ASSERT(Widget, m_f60, 0x60);
DECOMP_OFFSET_ASSERT(Widget, m_f6c, 0x6C);

// ---------------------------------------------------------------------------
// Triple setter: (a, b, c | 0x80000000) into +0/+4/+8. 2 ICF copies.
// ---------------------------------------------------------------------------
struct Set3a { s32 m_0; s32 m_4; s32 m_8; Set3a* Set(s32 a, s32 b, s32 c); };
struct Set3b { s32 m_0; s32 m_4; s32 m_8; Set3b* Set(s32 a, s32 b, s32 c); };
DECOMP_SIZE_ASSERT(Set3a, 0x0C);

// ---------------------------------------------------------------------------
// x87 dot-style accumulate with a .rdata double addend (pinned via RELOC):
//   t = v.y*m_y; t += (float)(v.x*m_x + K); t += v.z*m_z; t += v.w*m_w;
//   *out = t;
// ---------------------------------------------------------------------------
struct DotV { float m_x; float m_y; float m_z; float m_w; void Dot(float* out, const DotV* v); };
DECOMP_SIZE_ASSERT(DotV, 0x10);

// ---------------------------------------------------------------------------
// Constant/zero returns and 4-byte byte clears.
// ---------------------------------------------------------------------------
struct RetOneA { int Value(int x) const; };
struct RetOneB { int Value(int x) const; };
struct ClearByte { void Clear(u8* p) const; };

// ---------------------------------------------------------------------------
// TLS index accessors (call through the TlsGetValue IAT slot).
// ---------------------------------------------------------------------------
struct TlsKey { unsigned long m_key; void* Get() const; };

// ---------------------------------------------------------------------------
// One-argument forwarders: call a cdecl helper with `this` on the stack.
// ---------------------------------------------------------------------------
struct WrapA { void Invoke(); };
struct WrapB { void Invoke(); };
struct WrapC { void Invoke(); };

} // namespace exe_j

// Free functions with standard C ABIs (annotated in exe_j.cpp).
extern "C" void __fastcall FUN_00524c30(const unsigned char* p, int pad, unsigned char* out, unsigned char v);
extern "C" void __cdecl FUN_0052b880(unsigned int* dst, int count, const unsigned int* src);
