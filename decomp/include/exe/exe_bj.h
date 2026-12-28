#pragma once

#include "decomp_macros.h"

// ---------------------------------------------------------------------------
// SpinTires.exe 0x00ba0000..0x00bbffff helpers (unit exe/exe_bj).
//
// This range of the exe is dominated by /GL + /LTCG functions that take
// arguments in custom registers (eax/esi/edi/ebx) or pass the struct-return
// pointer in eax. Those cannot be expressed with a standard C++ ABI in a
// single-TU cl.exe build; the ones surveyed are listed at the bottom of
// exe_bj.cpp. Everything declared here uses a standard ABI.
// ---------------------------------------------------------------------------

namespace exe_bj {

// A "notifier" interface reached through a global pointer (SpinTires.exe
// 0x00ccc628). Only the slots used by this unit are named.
struct Notifier {
    virtual void Slot0();
    virtual void Slot1(void* owner);
    virtual void Slot2(void* owner);
};

extern Notifier* g_notifier;  // SpinTires.exe 0x00ccc628

// A small state object that mirrors two bytes of state into the notifier.
struct StateThing {
    u8 m_pad[0x80];   // +0x00..+0x7F
    u8 m_enabled;     // +0x80
    u8 m_locked;      // +0x81
    void Disable(int);
    void Enable(int);
};
DECOMP_OFFSET_ASSERT(StateThing, m_enabled, 0x80);
DECOMP_OFFSET_ASSERT(StateThing, m_locked, 0x81);

// A 16-byte bump-allocation block: owner pointer at +0, size at +8.
struct BumpBlock {
    void* m_owner;   // +0x00
    u32 m_flags;     // +0x04
    u32 m_size;      // +0x08
    u32 m_pad0C;     // +0x0C
};
DECOMP_SIZE_ASSERT(BumpBlock, 16);
DECOMP_OFFSET_ASSERT(BumpBlock, m_owner, 0x00);
DECOMP_OFFSET_ASSERT(BumpBlock, m_size, 0x08);

// The object a bump arena hands blocks out to; it records one arena at +0x70.
struct BumpOwner {
    u8 m_pad00[0x70];  // +0x00..+0x6F
    void* m_arena;     // +0x70
};
DECOMP_OFFSET_ASSERT(BumpOwner, m_arena, 0x70);

// A two-cursor bump arena (cursor at +0x08, owner at +0x10).
struct BumpArena {
    u8 m_pad00[0x08];    // +0x00..+0x07
    BumpBlock* m_bump;   // +0x08
    u32 m_pad0C;         // +0x0C
    BumpOwner* m_owner;  // +0x10
};
DECOMP_OFFSET_ASSERT(BumpArena, m_bump, 0x08);
DECOMP_OFFSET_ASSERT(BumpArena, m_owner, 0x10);

int Init(BumpArena* a);

// A global array of interface pointers walked with a checked index.
struct Iface {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
};
extern Iface** g_ifaceBegin;            // SpinTires.exe 0x00ccee9c
extern Iface** g_ifaceEnd;              // SpinTires.exe 0x00cceea0
extern void (*const g_checkHandler)();  // SpinTires.exe 0x00beb5ac
void RunAllChecked();

// Reference-counted object released by ReleaseIndexed.
struct RefObj {
    virtual void Release(int mode);
    s32 m_refs;  // +0x04
};
DECOMP_OFFSET_ASSERT(RefObj, m_refs, 0x04);

// Slot in a pointer table; holds an optional RefObj and an OS handle.
struct Slot {
    u8 m_pad00[0x18];   // +0x00..+0x17
    RefObj* m_ref;      // +0x18
    u8 m_pad1C[0x10C];   // +0x1C..+0x127
    long m_handle;      // +0x128
};
DECOMP_OFFSET_ASSERT(Slot, m_ref, 0x18);
DECOMP_OFFSET_ASSERT(Slot, m_handle, 0x128);

// Owns the Slot table (pointer at +0x04).
struct SlotTable {
    u8 m_pad00[0x04];  // +0x00..+0x03
    Slot** m_slots;    // +0x04
};
DECOMP_OFFSET_ASSERT(SlotTable, m_slots, 0x04);

// Cursor object: index at +0x24.
struct Cursor {
    u8 m_pad00[0x24];  // +0x00..+0x23
    s32 m_index;       // +0x24
};
DECOMP_OFFSET_ASSERT(Cursor, m_index, 0x24);

void __stdcall ReleaseIndexed(Cursor* cursor, SlotTable* table);

// Raw 32-bit view of a float (bit-preserving, not a conversion).
inline s32 FloatBits(float f) {
    return *(s32*)&f;
}

// Three 32-bit words.
struct IntVec3 {
    s32 x;  // +0x0
    s32 y;  // +0x4
    s32 z;  // +0x8
};
DECOMP_SIZE_ASSERT(IntVec3, 12);

// Source of a pose copy: two float triplets at +0x20 and +0x30.
struct PoseSrc {
    u8 m_pad00[0x20];         // +0x00..+0x1F
    float m20;               // +0x20
    float m24;               // +0x24
    float m28;               // +0x28
    u8 m_pad2C[0x30 - 0x2C];  // +0x2C..+0x2F
    float m30;               // +0x30
    float m34;               // +0x34
    float m38;               // +0x38
};
DECOMP_OFFSET_ASSERT(PoseSrc, m20, 0x20);
DECOMP_OFFSET_ASSERT(PoseSrc, m30, 0x30);
DECOMP_SIZE_ASSERT(PoseSrc, 0x3C);

// Destination of a pose copy: two 32-bit triplets at +0x48 and +0x54.
struct PoseDst {
    u8 m_pad00[0x48];  // +0x00..+0x47
    IntVec3 m48;      // +0x48
    IntVec3 m54;      // +0x54
    void CopyFrom(PoseSrc* src);
};
DECOMP_OFFSET_ASSERT(PoseDst, m48, 0x48);
DECOMP_OFFSET_ASSERT(PoseDst, m54, 0x54);
DECOMP_SIZE_ASSERT(PoseDst, 0x60);

float SqrtF(float x);
float InvSqrtF(float x);

// Forwarders to a CRT math worker at 0x00404520.
float CallMathWorker(float x);
float ReciprocalOfMathWorker(float x);

// A singleton whose first field is an optional target object.
struct Holder {
    void* m_ptr;  // +0x00
};
DECOMP_OFFSET_ASSERT(Holder, m_ptr, 0x00);

void __stdcall DispatchTwo(int a, int b);
void VerifyInit();

// A 60-byte record compared by CompareRecords (fields used as sort keys).
struct Elem60 {
    u32 m00;        // +0x00
    u32 m04;        // +0x04
    u32 m08;        // +0x08
    u32 m0C;        // +0x0C
    u32 m10;        // +0x10
    u32 m14;        // +0x14
    u32 m18;        // +0x18
    u32 m1C;        // +0x1C
    u32 m20;        // +0x20
    u32 m24;        // +0x24
    u32 m28;        // +0x28
    u32 m2C;        // +0x2C
    s8 m30;         // +0x30
    u8 m31[0x0B];   // +0x31..+0x3B
};
DECOMP_SIZE_ASSERT(Elem60, 60);

// The global record table (pointer at 0x00ccc62c).
struct RecordTable {
    u8 m_pad00[0x0C];   // +0x00..+0x0B
    Elem60* m_begin;    // +0x0C
    Elem60* m_end;      // +0x10
};
DECOMP_OFFSET_ASSERT(RecordTable, m_begin, 0x0C);
DECOMP_OFFSET_ASSERT(RecordTable, m_end, 0x10);
extern "C" RecordTable* g_records;  // SpinTires.exe 0x00ccc62c

bool CompareRecords(u32 i, u32 j);

// A 16-byte runtime stack slot (Lua 5.1 TValue on 32-bit: value + tag).
struct StackSlot {
    u32 m_word[4];
};
DECOMP_SIZE_ASSERT(StackSlot, 16);

// The interpreter state touched by the yield helper at 0x00ba0e10. The
// layout is the Lua 5.1 lua_State prefix: status at +0x06, top/base at
// +0x08/+0x0C, and the nested-call counters as 16-bit fields at +0x34/+0x36.
struct YieldState {
    u8 m_pad00[0x06];      // +0x00..+0x05
    u8 m_status;           // +0x06
    StackSlot* m_top;      // +0x08
    StackSlot* m_base;     // +0x0C
    u8 m_pad10[0x24];      // +0x10..+0x33
    u16 m_nested;          // +0x34
    u16 m_nestedBase;      // +0x36
};
DECOMP_OFFSET_ASSERT(YieldState, m_status, 0x06);
DECOMP_OFFSET_ASSERT(YieldState, m_top, 0x08);
DECOMP_OFFSET_ASSERT(YieldState, m_base, 0x0C);
DECOMP_OFFSET_ASSERT(YieldState, m_nested, 0x34);
DECOMP_OFFSET_ASSERT(YieldState, m_nestedBase, 0x36);

int Yield(YieldState* L);

// A three-float vector (D3DXVECTOR3 layout).
struct Vec3 {
    float x;  // +0x0
    float y;  // +0x4
    float z;  // +0x8
};
DECOMP_SIZE_ASSERT(Vec3, 12);

// A 4x4 row-major matrix (D3DXMATRIX layout).
struct Matrix4 {
    float m[16];
};
DECOMP_SIZE_ASSERT(Matrix4, 64);

// A pose/camera object: position triple at +0x48, look-at target at +0x54.
struct CameraPose {
    u8 m_pad00[0x48];      // +0x00..+0x47
    float m_position[3];  // +0x48..+0x53
    Vec3 m_target;        // +0x54
    Matrix4* BuildLookAt(Matrix4* out);
};
DECOMP_OFFSET_ASSERT(CameraPose, m_position, 0x48);
DECOMP_OFFSET_ASSERT(CameraPose, m_target, 0x54);

extern "C" Vec3 g_BJ_00ccccc0;  // SpinTires.exe 0x00ccccc0 (look-at eye)
extern "C" Vec3 g_BJ_00cb5af8;  // SpinTires.exe 0x00cb5af8 (look-at up)

}  // namespace exe_bj
