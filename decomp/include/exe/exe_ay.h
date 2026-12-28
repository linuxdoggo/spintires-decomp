#pragma once

#include "decomp_macros.h"

// ---------------------------------------------------------------------------
// exe/exe_ay: SpinTires.exe clean standard-ABI leaves in VA 0x00a40000..0x00a5ffff.
//
// The exe has no PE .reloc section, so every global data reference is pinned
// with an explicit `// RELOC: <off> DIR32 <symbol>` annotation in the .cpp.
//
// Part of this range is /GL+/LTCG code that takes arguments in custom
// registers (EAX as a live-in index or as the sret/output pointer); those are
// not expressible with a standard C++ ABI and are documented as blocked in
// the .cpp. Everything declared here uses a verified real ABI.
// ---------------------------------------------------------------------------

namespace exe_ay {

// ---------------------------------------------------------------------------
// 0x00a4bd60: one global flag plus a member at +0x20, both zeroed.
// ---------------------------------------------------------------------------
struct ClassA {
    u8 m_pad00[0x20];  // +0x00..+0x1F
    s32 m_field20;    // +0x20
    void Reset(int a, int b);
};
DECOMP_OFFSET_ASSERT(ClassA, m_field20, 0x20);

// ---------------------------------------------------------------------------
// 0x00a4bae0 / 0x00a4bb00: indexed lookup with a negative-count guard.
// m_count at +0x64, the element-pointer array at +0x170.
// ---------------------------------------------------------------------------
struct Entry {
    u8 m_pad00[0x08];  // +0x00..+0x07
    s32 m_value;      // +0x08
};
DECOMP_OFFSET_ASSERT(Entry, m_value, 0x08);

struct ClassB {
    u8 m_pad00[0x64];          // +0x00..+0x63
    s32 m_count;              // +0x64
    u8 m_pad68[0x170 - 0x68];  // +0x68..+0x16F
    Entry** m_array;          // +0x170
    Entry* GetEntry() const;
    int GetField() const;
};
DECOMP_OFFSET_ASSERT(ClassB, m_count, 0x64);
DECOMP_OFFSET_ASSERT(ClassB, m_array, 0x170);

// ---------------------------------------------------------------------------
// 0x00a4d020: array/count pair at +0x20/+0x24; set a field on every element.
// ---------------------------------------------------------------------------
struct Node4 {
    u8 m_pad00[0x04];  // +0x00..+0x03
    s32 m_field4;     // +0x04
};
DECOMP_OFFSET_ASSERT(Node4, m_field4, 0x04);

struct ListHolder {
    u8 m_pad00[0x20];  // +0x00..+0x1F
    Node4** m_items;  // +0x20
    s32 m_count;      // +0x24
};
DECOMP_OFFSET_ASSERT(ListHolder, m_items, 0x20);
DECOMP_OFFSET_ASSERT(ListHolder, m_count, 0x24);

// ---------------------------------------------------------------------------
// 0x00a4ee50: array/count pair at +0x08/+0x0C; set a byte flag on every
// element.
// ---------------------------------------------------------------------------
struct Node5 {
    u8 m_pad00[0x01];  // +0x00
    u8 m_flag1;       // +0x01
};
DECOMP_OFFSET_ASSERT(Node5, m_flag1, 0x01);

struct ListHolder2 {
    u8 m_pad00[0x08];  // +0x00..+0x07
    Node5** m_items;  // +0x08
    s32 m_count;      // +0x0C
};
DECOMP_OFFSET_ASSERT(ListHolder2, m_items, 0x08);
DECOMP_OFFSET_ASSERT(ListHolder2, m_count, 0x0C);

// ---------------------------------------------------------------------------
// 0x00a5a130: detach a node from a slot, accounting its value into a
// per-owner counter and flagging it.
// ---------------------------------------------------------------------------
struct Counter {
    u8 m_pad00[0x74];  // +0x00..+0x73
    s32 m_total;      // +0x74
};
DECOMP_OFFSET_ASSERT(Counter, m_total, 0x74);

struct Owner {
    u8 m_pad00[0x04];   // +0x00..+0x03
    Counter* m_counter;  // +0x04
};
DECOMP_OFFSET_ASSERT(Owner, m_counter, 0x04);

struct Node6 {
    u8 m_pad00[0x04];  // +0x00..+0x03
    s32 m_value;      // +0x04
    u8 m_flag8;       // +0x08
};
DECOMP_OFFSET_ASSERT(Node6, m_value, 0x04);
DECOMP_OFFSET_ASSERT(Node6, m_flag8, 0x08);

// ---------------------------------------------------------------------------
// 0x00a5c8f0: state probe over a global singleton.
// ---------------------------------------------------------------------------
struct Sub18 {
    u8 m_pad00[0x30];  // +0x00..+0x2F
    u8 m_flag30;      // +0x30
};
DECOMP_OFFSET_ASSERT(Sub18, m_flag30, 0x30);

struct State {
    u8 m_pad00[0x18];          // +0x00..+0x17
    Sub18* m_p18;             // +0x18
    u8 m_pad1c[0x38 - 0x1C];   // +0x1C..+0x37
    u8 m_flag38;              // +0x38
    u8 m_flag39;              // +0x39
};
DECOMP_OFFSET_ASSERT(State, m_p18, 0x18);
DECOMP_OFFSET_ASSERT(State, m_flag38, 0x38);
DECOMP_OFFSET_ASSERT(State, m_flag39, 0x39);

// ---------------------------------------------------------------------------
// 0x00a5d140: ordering predicate on a key byte at +0x129.
// ---------------------------------------------------------------------------
struct Keyed {
    u8 m_pad00[0x129];  // +0x00..+0x128
    s8 m_key129;       // +0x129
};
DECOMP_OFFSET_ASSERT(Keyed, m_key129, 0x129);

// ---------------------------------------------------------------------------
// 0x00a4c3b0: colour unpacking into a 0x28-byte record.
// ---------------------------------------------------------------------------
struct Vec4 {
    float x;  // +0x0
    float y;  // +0x4
    float z;  // +0x8
    float w;  // +0xC
};
DECOMP_SIZE_ASSERT(Vec4, 0x10);

struct ColorOut {
    s32 m00;      // +0x00
    s32 m04;      // +0x04
    s32 m08;      // +0x08
    s32 m0c;      // +0x0C
    s32 m10;      // +0x10
    s32 m14;      // +0x14
    Vec4 m_color;  // +0x18
};
DECOMP_OFFSET_ASSERT(ColorOut, m08, 0x08);
DECOMP_OFFSET_ASSERT(ColorOut, m_color, 0x18);
DECOMP_SIZE_ASSERT(ColorOut, 0x28);

// ---------------------------------------------------------------------------
// 0x00a4cee0: two bytes of a large record cleared, returns false.
// ---------------------------------------------------------------------------
struct FlagPair {
    u8 m_pad00[0x06];          // +0x00..+0x05
    u8 m06;                   // +0x06
    u8 m_pad07[0x12C - 0x07];  // +0x07..+0x12B
    u8 m12c;                  // +0x12C
    bool Clear();
};
DECOMP_OFFSET_ASSERT(FlagPair, m06, 0x06);
DECOMP_OFFSET_ASSERT(FlagPair, m12c, 0x12C);

// ---------------------------------------------------------------------------
// 0x00a4cef0 / 0x00a4d6c0: propagate a value into the records held by an
// inner pair at +0x20 (fields +0x00 and +0x08).
// ---------------------------------------------------------------------------
struct InnerNode {
    u8 m_pad00[0x44];  // +0x00..+0x43
    s32 m44;          // +0x44
};
DECOMP_OFFSET_ASSERT(InnerNode, m44, 0x44);

struct Inner {
    InnerNode* m00;   // +0x00
    u8 m_pad04[4];   // +0x04
    InnerNode* m08;   // +0x08
};
DECOMP_OFFSET_ASSERT(Inner, m00, 0x00);
DECOMP_OFFSET_ASSERT(Inner, m08, 0x08);

struct Setter {
    u8 m_pad00[0x20];  // +0x00..+0x1F
    Inner* m_inner;   // +0x20
    void SetBoth(s32 value);
    void SetFirst(s32 value);
};
DECOMP_OFFSET_ASSERT(Setter, m_inner, 0x20);

// ---------------------------------------------------------------------------
// 0x00a4cfc0: mark active and notify a global callback.
// ---------------------------------------------------------------------------
struct Activator {
    u8 m_pad00[0x05];  // +0x00..+0x04
    u8 m05;           // +0x05
    void Activate();
};
DECOMP_OFFSET_ASSERT(Activator, m05, 0x05);

// ---------------------------------------------------------------------------
// 0x00a50930: set a byte, then forward an event through an interface held at
// +0x18 (callback at +0x70, user argument at +0x74).
// ---------------------------------------------------------------------------
struct NotifySub {
    u8 m_flag00;                                // +0x00
    u8 m_pad01[0x70 - 0x01];                     // +0x01..+0x6F
    void(__stdcall* m_notify)(int, int, void*, int);  // +0x70
    int m_arg;                                  // +0x74
};
DECOMP_OFFSET_ASSERT(NotifySub, m_notify, 0x70);
DECOMP_OFFSET_ASSERT(NotifySub, m_arg, 0x74);

struct NotifyObj {
    u8 m_pad00[0x18];         // +0x00..+0x17
    NotifySub* m_sub;        // +0x18
    u8 m_pad1c[0x2C - 0x1C];  // +0x1C..+0x2B
    int m_id;                // +0x2C
    u8 m_pad30[0x64 - 0x30];  // +0x30..+0x63
    u8 m64;                  // +0x64
    void Set(u8 value, char force);
};
DECOMP_OFFSET_ASSERT(NotifyObj, m_sub, 0x18);
DECOMP_OFFSET_ASSERT(NotifyObj, m_id, 0x2C);
DECOMP_OFFSET_ASSERT(NotifyObj, m64, 0x64);

// ---------------------------------------------------------------------------
// 0x00a57570 / 0x00a5be10 / 0x00a5cf60: null-checked release through the third
// vtable slot (+0x08) of a held interface, then clear the pointer.
// ---------------------------------------------------------------------------
struct ReleaseVtbl {
    void* m_slot0;                        // +0x00
    void* m_slot1;                        // +0x04
    void(__stdcall* m_release)(void*);    // +0x08
};
DECOMP_OFFSET_ASSERT(ReleaseVtbl, m_release, 0x08);

struct ReleaseObj {
    ReleaseVtbl* m_vtbl;  // +0x00
};
DECOMP_OFFSET_ASSERT(ReleaseObj, m_vtbl, 0x00);

struct HolderA {
    u8 m_pad00[0x04];   // +0x00..+0x03
    ReleaseObj* m04;   // +0x04
    void Reset();
};
DECOMP_OFFSET_ASSERT(HolderA, m04, 0x04);

struct HolderB {
    u8 m_pad00[0x20];         // +0x00..+0x1F
    ReleaseObj* m20;         // +0x20
    u8 m_pad24[0x38 - 0x24];  // +0x24..+0x37
    u32 m38;                 // +0x38
    void Reset();
};
DECOMP_OFFSET_ASSERT(HolderB, m20, 0x20);
DECOMP_OFFSET_ASSERT(HolderB, m38, 0x38);

struct HolderC {
    u8 m_pad00[0x20];  // +0x00..+0x1F
    ReleaseObj* m20;  // +0x20
    void Reset();
};
DECOMP_OFFSET_ASSERT(HolderC, m20, 0x20);

// ---------------------------------------------------------------------------
// 0x00a4bb70: refresh a RECT at +0x40 from the box fields at +0x08..+0x14.
// ---------------------------------------------------------------------------
struct RectL {
    long left;    // +0x00
    long top;     // +0x04
    long right;   // +0x08
    long bottom;  // +0x0C
};
DECOMP_SIZE_ASSERT(RectL, 0x10);

struct RectHolder {
    u8 m_pad00[0x08];         // +0x00..+0x07
    s32 m08;                 // +0x08
    s32 m0c;                 // +0x0C
    s32 m10;                 // +0x10
    s32 m14;                 // +0x14
    u8 m_pad18[0x40 - 0x18];  // +0x18..+0x3F
    RectL m_rect40;          // +0x40
    void UpdateRect();
};
DECOMP_OFFSET_ASSERT(RectHolder, m08, 0x08);
DECOMP_OFFSET_ASSERT(RectHolder, m_rect40, 0x40);

// ---------------------------------------------------------------------------
// 0x00a4ba70 / 0x00a4bb20 (ICF pair): hit-test the two RECTs at +0x40/+0x68.
// ---------------------------------------------------------------------------
struct RectHolder2 {
    u8 m_pad00[0x08];         // +0x00..+0x07
    s32 m08;                 // +0x08
    s32 m0c;                 // +0x0C
    s32 m10;                 // +0x10
    s32 m14;                 // +0x14
    u8 m_pad18[0x40 - 0x18];  // +0x18..+0x3F
    RectL m_rect40;          // +0x40
    u8 m_pad50[0x68 - 0x50];  // +0x50..+0x67
    RectL m_rect68;          // +0x68
    int HitTestA(int x, int y);
    int HitTestB(int x, int y);
};
DECOMP_OFFSET_ASSERT(RectHolder2, m_rect40, 0x40);
DECOMP_OFFSET_ASSERT(RectHolder2, m_rect68, 0x68);

// ---------------------------------------------------------------------------
// 0x00a438f0: performance-counter delta scaled by a 64-bit frequency at +0x08.
// ---------------------------------------------------------------------------
union LargeInt {
    struct {
        u32 low;
        s32 high;
    } s;
    __int64 quad;
};
DECOMP_SIZE_ASSERT(LargeInt, 0x08);

// ---------------------------------------------------------------------------
// 0x00a5be40: lazily create a device through an inner helper at +0x28.
// ---------------------------------------------------------------------------
struct DeviceObj {
    u8 m_pad00[0x20];  // +0x00..+0x1F
    void* m20;        // +0x20
    u8 m_pad24[4];    // +0x24
    int m28;          // +0x28
    int Create();
};
DECOMP_OFFSET_ASSERT(DeviceObj, m20, 0x20);
DECOMP_OFFSET_ASSERT(DeviceObj, m28, 0x28);

// ---------------------------------------------------------------------------
// 0x00a5bc90: forward a value to the interface at +0x20 (slot +0x30) and
// return its status.
// ---------------------------------------------------------------------------
struct Vtbl30 {
    void* m_slot00[12];                    // +0x00..+0x2C
    int(__stdcall* m_fn30)(void* self);    // +0x30
};
DECOMP_OFFSET_ASSERT(Vtbl30, m_fn30, 0x30);

struct Iface30 {
    Vtbl30* m_vtbl;  // +0x00
};

struct Bc90 {
    u8 m_pad00[0x20];  // +0x00..+0x1F
    Iface30* m20;     // +0x20
    int m24;          // +0x24
    int __fastcall Set(int value);
};
DECOMP_OFFSET_ASSERT(Bc90, m20, 0x20);
DECOMP_OFFSET_ASSERT(Bc90, m24, 0x24);

// ---------------------------------------------------------------------------
// 0x00a5cf80: create through the global interface (slot +0x68), clamp the
// status to non-negative.
// ---------------------------------------------------------------------------
struct Vtbl68 {
    void* m_slot00[26];  // +0x00..+0x64
    int(__stdcall* m_fn68)(void*, int, int, int, int, void*, int);  // +0x68
};
DECOMP_OFFSET_ASSERT(Vtbl68, m_fn68, 0x68);

struct Iface68 {
    Vtbl68* m_vtbl;  // +0x00
};

struct Cf80 {
    u8 m_pad00[0x20];  // +0x00..+0x1F
    int m20;          // +0x20
    int __fastcall Init();
};
DECOMP_OFFSET_ASSERT(Cf80, m20, 0x20);

// ---------------------------------------------------------------------------
// 0x00a47060..0x00a47560: singleton field accessors guarded by a global
// critical-section flag. The singleton is opaque; only the touched offsets are
// named.
// ---------------------------------------------------------------------------
struct Sub8 {
    u8 m_pad00[0x20];  // +0x00..+0x1F
    s32 m20;          // +0x20
    u8 m_pad24[0x30 - 0x24];
    s32 m30;          // +0x30
    u8 m_pad34[0x44 - 0x34];
    s32 m44;          // +0x44
};
DECOMP_OFFSET_ASSERT(Sub8, m20, 0x20);
DECOMP_OFFSET_ASSERT(Sub8, m30, 0x30);
DECOMP_OFFSET_ASSERT(Sub8, m44, 0x44);

struct Singleton {
    s32 m00;                   // +0x00
    void* m04;                 // +0x04
    Sub8* m08;                 // +0x08
    u8 m0c;                    // +0x0C
    u8 m_pad0d[0x20 - 0x0D];    // +0x0D..+0x1F
    s32 m20;                   // +0x20
    u8 m_pad24[0x2C - 0x24];    // +0x24..+0x2B
    u8 m2c;                    // +0x2C
    u8 m_pad2d[0x15C - 0x2D];   // +0x2D..+0x15B
    s32 m15c;                  // +0x15C
    s32 m160;                  // +0x160
    s32 m164;                  // +0x164
    u8 m_pad168[0x1AA - 0x168]; // +0x168..+0x1A9
    u8 m1aa;                   // +0x1AA
    u8 m_pad1ab[0x1C0 - 0x1AB]; // +0x1AB..+0x1BF
    float m1c0;                // +0x1C0
    s32 m1c4;                  // +0x1C4
    u8 m_pad1c8[0x1D4 - 0x1C8]; // +0x1C8..+0x1D3
    float m1d4;                // +0x1D4
    u8 m_pad1d8[0x1E3 - 0x1D8]; // +0x1D8..+0x1E2
    u8 m1e3;                   // +0x1E3
    u8 m_pad1e4[0x214 - 0x1E4]; // +0x1E4..+0x213
    float m214;                // +0x214
    u8 m_pad218[1];            // +0x218
    u8 m219;                   // +0x219
    u8 m_pad21a[0x21C - 0x21A]; // +0x21A..+0x21B
    s32 m21c;                  // +0x21C
    u8 m_pad220[0x22A - 0x220]; // +0x220..+0x229
    u8 m22a;                   // +0x22A
    u8 m_pad22b[1];            // +0x22B
    s32 m22c;                  // +0x22C
    u8 m230;                   // +0x230
    u8 m_pad231[1];            // +0x231
    u8 m232;                   // +0x232
    u8 m_pad233[0x488 - 0x233]; // +0x233..+0x487
    s32 m488;                  // +0x488
    s32 m48c;                  // +0x48C
    u8 m_pad490[0x4A0 - 0x490]; // +0x490..+0x49F
    s32 m4a0;                  // +0x4A0
    u8 m_pad4a4[0x4D0 - 0x4A4]; // +0x4A4..+0x4CF
    s32 m4d0;                  // +0x4D0
    u8 m_pad4d4[0x4D8 - 0x4D4]; // +0x4D4..+0x4D7
    u8 m4d8[0x100];            // +0x4D8..+0x5D7
    u8 m_pad5d8[0xB64 - 0x5D8]; // +0x5D8..+0xB63
    u8 mB64;                   // +0xB64
    u8 m_padB65[0xD64 - 0xB65]; // +0xB65..+0xD63
    u8 mD64;                   // +0xD64
};
DECOMP_OFFSET_ASSERT(Singleton, m04, 0x04);
DECOMP_OFFSET_ASSERT(Singleton, m0c, 0x0C);
DECOMP_OFFSET_ASSERT(Singleton, m20, 0x20);
DECOMP_OFFSET_ASSERT(Singleton, m2c, 0x2C);
DECOMP_OFFSET_ASSERT(Singleton, m1aa, 0x1AA);
DECOMP_OFFSET_ASSERT(Singleton, m15c, 0x15C);
DECOMP_OFFSET_ASSERT(Singleton, m1c0, 0x1C0);
DECOMP_OFFSET_ASSERT(Singleton, m1c4, 0x1C4);
DECOMP_OFFSET_ASSERT(Singleton, m1d4, 0x1D4);
DECOMP_OFFSET_ASSERT(Singleton, m1e3, 0x1E3);
DECOMP_OFFSET_ASSERT(Singleton, m214, 0x214);
DECOMP_OFFSET_ASSERT(Singleton, m219, 0x219);
DECOMP_OFFSET_ASSERT(Singleton, m21c, 0x21C);
DECOMP_OFFSET_ASSERT(Singleton, m22a, 0x22A);
DECOMP_OFFSET_ASSERT(Singleton, m22c, 0x22C);
DECOMP_OFFSET_ASSERT(Singleton, m230, 0x230);
DECOMP_OFFSET_ASSERT(Singleton, m232, 0x232);
DECOMP_OFFSET_ASSERT(Singleton, m488, 0x488);
DECOMP_OFFSET_ASSERT(Singleton, m48c, 0x48C);
DECOMP_OFFSET_ASSERT(Singleton, m4a0, 0x4A0);
DECOMP_OFFSET_ASSERT(Singleton, m4d0, 0x4D0);
DECOMP_OFFSET_ASSERT(Singleton, mB64, 0xB64);
DECOMP_OFFSET_ASSERT(Singleton, mD64, 0xD64);

// ---------------------------------------------------------------------------
// Free helpers (real ABI: __fastcall / __cdecl).
// ---------------------------------------------------------------------------
s32 __fastcall CheckSize(unsigned int size);
s32 __fastcall ValidateWString(const wchar_t* str, unsigned int count);
void __fastcall SetAllNodes(ListHolder* list, s32 value);
void __fastcall ClearNodeFlags(ListHolder2* list);
void __fastcall ReleaseNode(Owner* owner, Node6** node);
bool __cdecl IsReady();
bool __cdecl KeyLess(Keyed** a, Keyed** b);
void __fastcall InitColorOut(u32 color, s32 a2, ColorOut* out, s32 a4);

} // namespace exe_ay
