#pragma once

#include "decomp_macros.h"

// ---------------------------------------------------------------------------
// SpinTires.exe 0x00ae0000..0x00afffff helpers (unit exe/exe_bd).
// ---------------------------------------------------------------------------

namespace exe_bd {

// ---------------------------------------------------------------------------
// One-byte flag setter: the flag lives at +0x88 of the object; the int
// argument is ignored by the body (but still stack-passed, so the callee
// pops it: ret 4).
// ---------------------------------------------------------------------------
struct FlagByte {
    u8 m_pad00[0x88];   // +0x00..+0x87
    u8 m_flag;          // +0x88
    void SetFlag(int value);
};
DECOMP_OFFSET_ASSERT(FlagByte, m_flag, 0x88);

// ---------------------------------------------------------------------------
// Output slot (a single data pointer) filled from a shared string object.
// ---------------------------------------------------------------------------
struct OutPtr {
    char* m_ptr;        // +0x00
    char* GetShared();
};
DECOMP_OFFSET_ASSERT(OutPtr, m_ptr, 0x00);

// ---------------------------------------------------------------------------
// Shared string storage: small-string buffer and the heap pointer share
// +0x20; the capacity sits at +0x34.
// ---------------------------------------------------------------------------
struct SrcString {
    u8 m_pad00[0x20];    // +0x00..+0x1f
    union {
        char* m_heap;   // +0x20
        char m_buf[0x14];
    };
    u32 m_capacity;     // +0x34
};
DECOMP_OFFSET_ASSERT(SrcString, m_heap, 0x20);
DECOMP_OFFSET_ASSERT(SrcString, m_capacity, 0x34);

// ---------------------------------------------------------------------------
// String object with the small-string buffer / heap pointer at +0x04 and
// the capacity at +0x18 (0x44 bytes in total).
// ---------------------------------------------------------------------------
struct BdString {
    u8 m_pad00[0x04];    // +0x00..+0x03
    union {
        char* m_heap;   // +0x04
        char m_buf[0x14];
    };
    u32 m_capacity;     // +0x18
    u8 m_pad1c[0x28];    // +0x1c..+0x43
};
DECOMP_OFFSET_ASSERT(BdString, m_heap, 0x04);
DECOMP_OFFSET_ASSERT(BdString, m_capacity, 0x18);
DECOMP_SIZE_ASSERT(BdString, 0x44);

// ---------------------------------------------------------------------------
// Process-wide state reached through a pointer stored at 0x00ccf03c; the
// accessor functions below index the fields listed here.
// ---------------------------------------------------------------------------
struct BdObj {
    virtual void Release(int mode) = 0;
};

struct BdState {
    u8 m_pad00[0x28];    // +0x00..+0x27
    s32 m_28;           // +0x28
    u8 m_pad2c[0x04];    // +0x2c..+0x2f
    s32 m_30;           // +0x30
    u8 m_pad34[0x04];    // +0x34..+0x37
    s32 m_refcount;     // +0x38
    BdObj* m_3c;        // +0x3c
    u8 m_40;            // +0x40
    u8 m_41;            // +0x41
    u8 m_pad42[0x02];    // +0x42..+0x43
    BdString m_str;     // +0x44
    u8 m_flag88;        // +0x88
    u8 m_flag89;        // +0x89
    u8 m_flag8a;        // +0x8a
    u8 m_flag8b;        // +0x8b
    s32 m_8c;           // +0x8c
};
DECOMP_OFFSET_ASSERT(BdState, m_28, 0x28);
DECOMP_OFFSET_ASSERT(BdState, m_30, 0x30);
DECOMP_OFFSET_ASSERT(BdState, m_refcount, 0x38);
DECOMP_OFFSET_ASSERT(BdState, m_3c, 0x3c);
DECOMP_OFFSET_ASSERT(BdState, m_40, 0x40);
DECOMP_OFFSET_ASSERT(BdState, m_41, 0x41);
DECOMP_OFFSET_ASSERT(BdState, m_str, 0x44);
DECOMP_OFFSET_ASSERT(BdState, m_flag88, 0x88);
DECOMP_OFFSET_ASSERT(BdState, m_flag89, 0x89);
DECOMP_OFFSET_ASSERT(BdState, m_flag8a, 0x8a);
DECOMP_OFFSET_ASSERT(BdState, m_flag8b, 0x8b);
DECOMP_OFFSET_ASSERT(BdState, m_8c, 0x8c);

// ---------------------------------------------------------------------------
// COM-style interface pointer: the vtable pointer is the only member, and
// the vtable's third slot (offset 8) is Release.
// ---------------------------------------------------------------------------
struct IUnknown;

struct IUnknownVtbl {
    long (__stdcall* QueryInterface)(IUnknown* self, const void* iid, void** out);
    long (__stdcall* AddRef)(IUnknown* self);
    long (__stdcall* Release)(IUnknown* self);
};

struct IUnknown {
    IUnknownVtbl* lpVtbl;  // +0x00
};
DECOMP_OFFSET_ASSERT(IUnknown, lpVtbl, 0x00);
DECOMP_OFFSET_ASSERT(IUnknownVtbl, Release, 0x08);

// ---------------------------------------------------------------------------
// Element vector: begin/end int pointers at +0x48/+0x4c.
// ---------------------------------------------------------------------------
struct BdEntryVec {
    u8 m_pad00[0x48];    // +0x00..+0x47
    int* m_begin;        // +0x48
    int* m_end;          // +0x4c
    bool empty() const;
    int size() const;
};
DECOMP_OFFSET_ASSERT(BdEntryVec, m_begin, 0x48);
DECOMP_OFFSET_ASSERT(BdEntryVec, m_end, 0x4c);

// ---------------------------------------------------------------------------
// Container node: child pointers at +0x454 / +0x458, an element vector
// pointer at +0x0c and a cached node at +0x4e8.
// ---------------------------------------------------------------------------
struct BdChild {
    u8 m_pad00[0x0c];    // +0x00..+0x0b
    BdEntryVec* m_vec;   // +0x0c
    u8 m_pad10[0x444];   // +0x10..+0x453
    BdChild* m_454;      // +0x454
    BdChild* m_458;      // +0x458
    u8 m_pad45c[0x8c];   // +0x45c..+0x4e7
    BdChild* m_4e8;      // +0x4e8
    BdChild* Find(char a, char b);
};
DECOMP_OFFSET_ASSERT(BdChild, m_vec, 0x0c);
DECOMP_OFFSET_ASSERT(BdChild, m_454, 0x454);
DECOMP_OFFSET_ASSERT(BdChild, m_458, 0x458);
DECOMP_OFFSET_ASSERT(BdChild, m_4e8, 0x4e8);

// ---------------------------------------------------------------------------
// Global item table: a root pointer, reached through FUN_00414770. The root
// heads a list of nodes (link at +0x04 of the container); the container keeps
// an array of item pointers at +0x14 of its holder. Items carry a value at
// +0x210.
// ---------------------------------------------------------------------------
struct BdItem {
    u8 m_pad00[0x210];  // +0x00..+0x20f
    s32 m_210;          // +0x210
};
DECOMP_OFFSET_ASSERT(BdItem, m_210, 0x210);

struct BdHolder {
    u8 m_pad00[0x14];    // +0x00..+0x13
    BdItem** m_begin;   // +0x14
};
DECOMP_OFFSET_ASSERT(BdHolder, m_begin, 0x14);

struct BdContainer {
    u8 m_pad00[0x0c];     // +0x00..+0x0b
    BdHolder* m_holder;  // +0x0c
};
DECOMP_OFFSET_ASSERT(BdContainer, m_holder, 0x0c);

struct BdListNode {
    BdListNode* m_next;  // +0x00
};
DECOMP_OFFSET_ASSERT(BdListNode, m_next, 0x00);

struct BdRoot {
    BdListNode* m_first; // +0x00
};
DECOMP_OFFSET_ASSERT(BdRoot, m_first, 0x00);

} // namespace exe_bd
