#pragma once

#include "decomp_macros.h"

// ---------------------------------------------------------------------------
// SpinTires.exe 0x00aa0000..0x00abffff helpers (unit exe/exe_bb).
//
// This range is dominated by large /GL + /LTCG compiled game code (water /
// wheel / render subsystems). Most functions take `this` or an output pointer
// in a caller-chosen register (eax/esi/edx read before write), which no real
// C++ calling convention can express in single-TU .obj mode; those are
// documented in exe_bb.cpp and not annotated. Everything declared here uses a
// real, standard ABI.
// ---------------------------------------------------------------------------

namespace exe_bb {

// ---------------------------------------------------------------------------
// Trivial 8-byte POD pair copied by 0x00abd590 (__stdcall, 8 bytes of args).
// ---------------------------------------------------------------------------
struct Pair8 {
    s32 m_first;   // +0x00
    s32 m_second;  // +0x04
};
DECOMP_OFFSET_ASSERT(Pair8, m_first, 0x00);
DECOMP_OFFSET_ASSERT(Pair8, m_second, 0x04);
DECOMP_SIZE_ASSERT(Pair8, 8);

// ---------------------------------------------------------------------------
// Polymorphic object released by 0x00ab63f0: the call goes through vtable
// slot +0x08 (third virtual function), with `this` pushed as a stack
// argument (COM-style __stdcall methods).
// ---------------------------------------------------------------------------
struct Object {
    virtual void __stdcall Slot0();   // +0x00
    virtual void __stdcall Slot1();   // +0x04
    virtual void __stdcall Slot2();   // +0x08
};

// ---------------------------------------------------------------------------
// Factory singleton used by 0x00ab6410. Its vtable slot +0x68 (virtual
// function index 26) creates the object above; the callee cleans the seven
// stack arguments (__stdcall), so `this` is pushed as an ordinary argument.
// ---------------------------------------------------------------------------
struct Factory {
    virtual void __stdcall Slot00();   // +0x00
    virtual void __stdcall Slot01();
    virtual void __stdcall Slot02();
    virtual void __stdcall Slot03();
    virtual void __stdcall Slot04();
    virtual void __stdcall Slot05();
    virtual void __stdcall Slot06();
    virtual void __stdcall Slot07();
    virtual void __stdcall Slot08();
    virtual void __stdcall Slot09();
    virtual void __stdcall Slot10();
    virtual void __stdcall Slot11();
    virtual void __stdcall Slot12();
    virtual void __stdcall Slot13();
    virtual void __stdcall Slot14();
    virtual void __stdcall Slot15();
    virtual void __stdcall Slot16();
    virtual void __stdcall Slot17();
    virtual void __stdcall Slot18();
    virtual void __stdcall Slot19();
    virtual void __stdcall Slot20();
    virtual void __stdcall Slot21();
    virtual void __stdcall Slot22();
    virtual void __stdcall Slot23();
    virtual void __stdcall Slot24();
    virtual void __stdcall Slot25();
    virtual s32 __stdcall Create(s32, s32, s32, s32, void**, s32);   // +0x68
};

// ---------------------------------------------------------------------------
// COM-style reference-counted interface used by the release chains
// (0x00aac760): slot +0x08 is Release and `this` is pushed (__stdcall).
// ---------------------------------------------------------------------------
struct ComUnknown {
    virtual s32 __stdcall QueryInterface(void* riid, void** ppv) = 0;   // +0x00
    virtual u32 __stdcall AddRef() = 0;                                  // +0x04
    virtual u32 __stdcall Release() = 0;                                 // +0x08
};

// ---------------------------------------------------------------------------
// Owner whose interface pointers are released and cleared by 0x00aac760.
// Offsets are pinned by the member accesses in that function.
// ---------------------------------------------------------------------------
struct Chain {
    u8 m_pad00[0x14];        // +0x00..+0x13
    ComUnknown* m_p14;      // +0x14
    u8 m_pad18[0x04];        // +0x18..+0x1b
    ComUnknown* m_p1c;      // +0x1c
    u8 m_pad20[0x4c];        // +0x20..+0x6b
    ComUnknown* m_arr[2];   // +0x6c..+0x73
    u8 m_pad74[0x04];        // +0x74..+0x77
    ComUnknown* m_p78;      // +0x78
    u8 m_pad7c[0x50];        // +0x7c..+0xcb
    ComUnknown* m_pcc;      // +0xcc
    ComUnknown* m_pd0;      // +0xd0
    ComUnknown* m_pd4;      // +0xd4
    ComUnknown* m_pd8;      // +0xd8
    ComUnknown* m_pdc;      // +0xdc
    ComUnknown* m_pe0;      // +0xe0
    u8 m_padE4[0x1c];        // +0xe4..+0xff
    ComUnknown* m_p100;     // +0x100
    void ReleaseAll();
};
DECOMP_OFFSET_ASSERT(Chain, m_p14, 0x14);
DECOMP_OFFSET_ASSERT(Chain, m_p1c, 0x1c);
DECOMP_OFFSET_ASSERT(Chain, m_arr, 0x6c);
DECOMP_OFFSET_ASSERT(Chain, m_p78, 0x78);
DECOMP_OFFSET_ASSERT(Chain, m_pcc, 0xcc);
DECOMP_OFFSET_ASSERT(Chain, m_pd0, 0xd0);
DECOMP_OFFSET_ASSERT(Chain, m_pd4, 0xd4);
DECOMP_OFFSET_ASSERT(Chain, m_pd8, 0xd8);
DECOMP_OFFSET_ASSERT(Chain, m_pdc, 0xdc);
DECOMP_OFFSET_ASSERT(Chain, m_pe0, 0xe0);
DECOMP_OFFSET_ASSERT(Chain, m_p100, 0x100);

} // namespace exe_bb
