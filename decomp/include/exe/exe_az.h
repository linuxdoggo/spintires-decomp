#pragma once

#include "decomp_macros.h"

// ---------------------------------------------------------------------------
// exe/exe_az: SpinTires.exe reconstructed functions in VA 0x00a60000..0x00a7ffff.
//
// The exe has no PE .reloc section, so every global data reference would be
// pinned with an explicit `// RELOC: <off> DIR32 <symbol>` annotation in the
// .cpp; the reconstructed functions here touch no globals.
//
// Part of this range is /GL+/LTCG code that takes arguments in custom
// registers (EAX/EDX/EDI as live-ins); those are not expressible with a
// standard C++ ABI and are documented as blocked in the .cpp. Everything
// declared here uses a verified real ABI.
// ---------------------------------------------------------------------------

namespace exe_az {

// ---------------------------------------------------------------------------
// 0x00a61800 / 0x00a626b0: release-handler pattern. A handler object starts
// with a pointer to a table of function pointers; slot +0x8 is invoked with
// the handler itself as its one stack argument, then the owning pointer is
// cleared.
// ---------------------------------------------------------------------------
struct Handler;

struct HandlerVtbl {
    void* m_pad0;                        // +0x0
    void* m_pad4;                        // +0x4
    void (__stdcall* m_fn8)(Handler*);    // +0x8
};
DECOMP_OFFSET_ASSERT(HandlerVtbl, m_fn8, 0x8);
DECOMP_SIZE_ASSERT(HandlerVtbl, 0xc);

struct Handler {
    HandlerVtbl* m_vtbl;  // +0x0
};
DECOMP_OFFSET_ASSERT(Handler, m_vtbl, 0x0);
DECOMP_SIZE_ASSERT(Handler, 0x4);

struct Owner {
    u8 m_pad0[0x4];       // +0x0..+0x3
    Handler* m_handler4;  // +0x4
    u32 m_field8;         // +0x8
    void Release();
};
DECOMP_OFFSET_ASSERT(Owner, m_handler4, 0x4);
DECOMP_OFFSET_ASSERT(Owner, m_field8, 0x8);
DECOMP_SIZE_ASSERT(Owner, 0xc);

struct Owner2 {
    u8 m_pad00[0x120];       // +0x00..+0x11f
    Handler* m_handler120;  // +0x120
    Handler* m_handler124;  // +0x124
    Handler* m_handler128;  // +0x128
    void Cleanup();
};
DECOMP_OFFSET_ASSERT(Owner2, m_handler120, 0x120);
DECOMP_OFFSET_ASSERT(Owner2, m_handler128, 0x128);
DECOMP_SIZE_ASSERT(Owner2, 0x12c);

inline void ReleaseHandler(Handler*& p) {
    if (p) {
        p->m_vtbl->m_fn8(p);
        p = 0;
    }
}

// ---------------------------------------------------------------------------
// 0x00a626e0 / 0x00a626f0 / 0x00a62700: trivial vtable-slot stubs.
// ---------------------------------------------------------------------------
extern "C" int zero_a626e0();
extern "C" void empty_a626f0();
extern "C" int zero_a62700();

// ---------------------------------------------------------------------------
// 0x00a62710: two objects ordered by a 32-bit key at +0xc4.
// ---------------------------------------------------------------------------
struct KeyedObject {
    u8 m_pad00[0xc4];  // +0x00..+0xc3
    u32 m_key;         // +0xc4
};
DECOMP_OFFSET_ASSERT(KeyedObject, m_key, 0xc4);
DECOMP_SIZE_ASSERT(KeyedObject, 0xc8);

bool __cdecl KeyLess(KeyedObject* a, KeyedObject* b);

// Bit-preserving float -> s32 view used by the +0x48..+0x5c copies.
inline s32 FloatBits(float f) {
    return *(s32*)&f;
}

struct IntVec3 {
    s32 x;  // +0x0
    s32 y;  // +0x4
    s32 z;  // +0x8
};
DECOMP_SIZE_ASSERT(IntVec3, 0xc);

// ---------------------------------------------------------------------------
// 0x00a62730: copy two float triplets out of a source object, one stack
// argument, this in ecx.
// ---------------------------------------------------------------------------
struct FloatSource {
    u8 m_pad00[0x20];         // +0x00..+0x1f
    float m20;               // +0x20
    float m24;               // +0x24
    float m28;               // +0x28
    u8 m_pad2c[0x30 - 0x2c];  // +0x2c..+0x2f
    float m30;               // +0x30
    float m34;               // +0x34
    float m38;               // +0x38
};
DECOMP_OFFSET_ASSERT(FloatSource, m20, 0x20);
DECOMP_OFFSET_ASSERT(FloatSource, m30, 0x30);
DECOMP_SIZE_ASSERT(FloatSource, 0x3c);

struct FloatTarget {
    u8 m_pad00[0x48];  // +0x00..+0x47
    IntVec3 m48;      // +0x48
    IntVec3 m54;      // +0x54
    void CopyFrom(FloatSource* src);
};
DECOMP_OFFSET_ASSERT(FloatTarget, m48, 0x48);
DECOMP_OFFSET_ASSERT(FloatTarget, m54, 0x54);
DECOMP_SIZE_ASSERT(FloatTarget, 0x60);

// ---------------------------------------------------------------------------
// 0x00a7a230: single-float getter at +0x2c.
// ---------------------------------------------------------------------------
struct FloatHolder {
    u8 m_pad00[0x2c];  // +0x00..+0x2b
    float m_value;    // +0x2c
    float GetValue() const;
};
DECOMP_OFFSET_ASSERT(FloatHolder, m_value, 0x2c);
DECOMP_SIZE_ASSERT(FloatHolder, 0x30);

// ---------------------------------------------------------------------------
// 0x00a7a780 / 0x00a7a920: an object with a byte range at +0x94/+0x98 that is
// linked into a registry list through its +0x84 next pointer.
// ---------------------------------------------------------------------------
struct TrackedBuffer {
    u8 m_pad00[0x84];         // +0x00..+0x83
    TrackedBuffer* m_next;   // +0x84
    u8 m_pad88[0x94 - 0x88];  // +0x88..+0x93
    u32 m_begin;             // +0x94
    u32 m_end;               // +0x98
};
DECOMP_OFFSET_ASSERT(TrackedBuffer, m_next, 0x84);
DECOMP_OFFSET_ASSERT(TrackedBuffer, m_begin, 0x94);
DECOMP_OFFSET_ASSERT(TrackedBuffer, m_end, 0x98);
DECOMP_SIZE_ASSERT(TrackedBuffer, 0x9c);

// item first, list second (register ABI); list first, item second (stack ABI).
bool __fastcall IsIn(TrackedBuffer* item, TrackedBuffer* list);
bool __cdecl Contains(TrackedBuffer* list, TrackedBuffer* item);

}  // namespace exe_az
