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

// ---------------------------------------------------------------------------
// 0x00a62380: forward `this` to a cdecl helper.
// ---------------------------------------------------------------------------
extern "C" void __stdcall FUN_00a61f80(void* self);
extern "C" void __fastcall fwd_a62380(void* self);

// ---------------------------------------------------------------------------
// 0x00a69100: initialise a global through a cdecl helper, report success.
// ---------------------------------------------------------------------------
extern "C" u8 g_exe_az_00C2E224;
extern "C" void __cdecl FUN_00a93890(void* p);
extern "C" int init_a69100();

// ---------------------------------------------------------------------------
// 0x00a7a210 / 0x00a7a220: invoke the float slot (+0xc) of an object's table.
// ---------------------------------------------------------------------------
struct FloatCallVtbl {
    void* m_pad0;                            // +0x0
    void* m_pad4;                            // +0x4
    void* m_pad8;                            // +0x8
    void (__thiscall* m_fnC)(void*, float);   // +0xc
};
DECOMP_OFFSET_ASSERT(FloatCallVtbl, m_fnC, 0xc);

struct FloatCallObj {
    FloatCallVtbl* m_vtbl;  // +0x0
    void CallC1();
    void CallC2();
};
DECOMP_OFFSET_ASSERT(FloatCallObj, m_vtbl, 0x0);

// ---------------------------------------------------------------------------
// 0x00a7b200: compare against a member, otherwise consult a helper.
// ---------------------------------------------------------------------------
struct Keyed;
struct KeyedHolder {
    u8 m_pad00[0x40];  // +0x00..+0x3f
    Keyed* m_keyed;    // +0x40
    bool Find(Keyed* p);
};
DECOMP_OFFSET_ASSERT(KeyedHolder, m_keyed, 0x40);

struct Keyed {
    bool Contains(void* p);
};

// ---------------------------------------------------------------------------
// 0x00a7ea20 / 0x00a7ec90: CRT sqrt / reciprocal-sqrt copies.
// ---------------------------------------------------------------------------
float __cdecl sqrt_a7ea20(float x);
float __cdecl rsqrt_a7ec90(float x);

// ---------------------------------------------------------------------------
// 0x00a7a740: transform this->m_dir (+0x44) by the matrix at holder+0x40 and
// write the result through the caller's out pointer.
// ---------------------------------------------------------------------------
struct Vec3 {
    float x;  // +0x0
    float y;  // +0x4
    float z;  // +0x8
};
DECOMP_SIZE_ASSERT(Vec3, 0xc);

struct Matrix {
    float m[16];
};
DECOMP_SIZE_ASSERT(Matrix, 0x40);

struct MatrixHolder {
    u8 m_pad00[0x40];  // +0x00..+0x3f
    Matrix m_matrix;   // +0x40
};
DECOMP_OFFSET_ASSERT(MatrixHolder, m_matrix, 0x40);

struct Transformer {
    u8 m_pad00[0x3c];           // +0x00..+0x3b
    MatrixHolder* m_holder;    // +0x3c
    u8 m_pad40[0x44 - 0x40];    // +0x40..+0x43
    Vec3 m_dir;                // +0x44
    Vec3* TransformNormal(Vec3* out, int unused);
};
DECOMP_OFFSET_ASSERT(Transformer, m_holder, 0x3c);
DECOMP_OFFSET_ASSERT(Transformer, m_dir, 0x44);

extern "C" Vec3* __stdcall D3DXVec3TransformNormal(Vec3* out, const Vec3* v, const Matrix* m);

// ---------------------------------------------------------------------------
// 0x00a7b590: largest absolute element of a float span.
// ---------------------------------------------------------------------------
float __fastcall maxabs_a7b590(const float* values, unsigned count);

// ---------------------------------------------------------------------------
// 0x00a69fb0: mode dispatcher over a stored callback and context.
// ---------------------------------------------------------------------------
typedef bool(__stdcall* AzCallback)(int mode, void* context);

struct CallbackOwner {
    u8 m_pad00[0x28];    // +0x00..+0x27
    AzCallback m_fn28;  // +0x28
    void* m_ctx2c;      // +0x2c
    bool Dispatch(int unused1, int mode, int unused2);
};
DECOMP_OFFSET_ASSERT(CallbackOwner, m_fn28, 0x28);
DECOMP_OFFSET_ASSERT(CallbackOwner, m_ctx2c, 0x2c);

// ---------------------------------------------------------------------------
// 0x00a69ff0: three-argument virtual call with a fallback slot.
// ---------------------------------------------------------------------------
struct AzVirtual {
    virtual bool Slot0(int);
    virtual void Slot1();
    virtual bool Slot2(int, int, int);
};

void __stdcall process_a69ff0(int a, int b, int c, AzVirtual* v);

}  // namespace exe_az
