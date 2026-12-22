#pragma once

#include "decomp_macros.h"

// ---------------------------------------------------------------------------
// SpinTires.exe 0x007c0000..0x007dffff leaf helpers (unit exe/exe_ae).
// ---------------------------------------------------------------------------

namespace exe_ae {

// ---------------------------------------------------------------------------
// Array header: { data, count, capacity }. The capacity word carries flags in
// its top two bits; Capacity() strips them.
// ---------------------------------------------------------------------------
struct ArrayA {
    s32* m_data;      // +0x00
    s32 m_count;      // +0x04
    u32 m_capacity;   // +0x08
    ArrayA();
    int Capacity() const;
    int* At(int i);
    void Clear();
    ArrayA(int a, int b, int c);
    void Erase(int i);
    int* Push(const int& v);
};
DECOMP_OFFSET_ASSERT(ArrayA, m_data, 0x00);
DECOMP_OFFSET_ASSERT(ArrayA, m_count, 0x04);
DECOMP_OFFSET_ASSERT(ArrayA, m_capacity, 0x08);
struct ArrayB {
    s32* m_data;      // +0x00
    s32 m_count;      // +0x04
    u32 m_capacity;   // +0x08
    ArrayB();
    int Capacity() const;
    int* At(int i);
    void Clear();
    ArrayB(int a, int b, int c);
    void Erase(int i);
};
DECOMP_OFFSET_ASSERT(ArrayB, m_data, 0x00);
DECOMP_OFFSET_ASSERT(ArrayB, m_count, 0x04);
DECOMP_OFFSET_ASSERT(ArrayB, m_capacity, 0x08);
struct ArrayC {
    s32* m_data;      // +0x00
    s32 m_count;      // +0x04
    u32 m_capacity;   // +0x08
    ArrayC();
    int Capacity() const;
    int* At(int i);
    void Clear();
    ArrayC(int a, int b, int c);
    void Erase(int i);
};
DECOMP_OFFSET_ASSERT(ArrayC, m_data, 0x00);
DECOMP_OFFSET_ASSERT(ArrayC, m_count, 0x04);
DECOMP_OFFSET_ASSERT(ArrayC, m_capacity, 0x08);
struct ArrayD {
    s32* m_data;      // +0x00
    s32 m_count;      // +0x04
    u32 m_capacity;   // +0x08
    ArrayD();
    int Capacity() const;
    int* At(int i);
    void Clear();
    ArrayD(int a, int b, int c);
    void Erase(int i);
};
DECOMP_OFFSET_ASSERT(ArrayD, m_data, 0x00);
DECOMP_OFFSET_ASSERT(ArrayD, m_count, 0x04);
DECOMP_OFFSET_ASSERT(ArrayD, m_capacity, 0x08);
struct ArrayE {
    s32* m_data;      // +0x00
    s32 m_count;      // +0x04
    u32 m_capacity;   // +0x08
    ArrayE();
    int Capacity() const;
    int* At(int i);
    void Clear();
    ArrayE(int a, int b, int c);
    void Erase(int i);
};
DECOMP_OFFSET_ASSERT(ArrayE, m_data, 0x00);
DECOMP_OFFSET_ASSERT(ArrayE, m_count, 0x04);
DECOMP_OFFSET_ASSERT(ArrayE, m_capacity, 0x08);
struct ArrayF {
    s32* m_data;      // +0x00
    s32 m_count;      // +0x04
    u32 m_capacity;   // +0x08
    ArrayF();
    int Capacity() const;
    int* At(int i);
    void Clear();
    ArrayF(int a, int b, int c);
    void Erase(int i);
};
DECOMP_OFFSET_ASSERT(ArrayF, m_data, 0x00);
DECOMP_OFFSET_ASSERT(ArrayF, m_count, 0x04);
DECOMP_OFFSET_ASSERT(ArrayF, m_capacity, 0x08);
struct ArrayG {
    s32* m_data;      // +0x00
    s32 m_count;      // +0x04
    u32 m_capacity;   // +0x08
    ArrayG();
    int Capacity() const;
    int* At(int i);
    void Clear();
    void Erase(int i);
};
DECOMP_OFFSET_ASSERT(ArrayG, m_data, 0x00);
DECOMP_OFFSET_ASSERT(ArrayG, m_count, 0x04);
DECOMP_OFFSET_ASSERT(ArrayG, m_capacity, 0x08);
struct ArrayH {
    s32* m_data;      // +0x00
    s32 m_count;      // +0x04
    u32 m_capacity;   // +0x08
    ArrayH();
    int Capacity() const;
    int* At(int i);
    void Clear();
    void Erase(int i);
};
DECOMP_OFFSET_ASSERT(ArrayH, m_data, 0x00);
DECOMP_OFFSET_ASSERT(ArrayH, m_count, 0x04);
DECOMP_OFFSET_ASSERT(ArrayH, m_capacity, 0x08);
struct ArrayI {
    s32* m_data;      // +0x00
    s32 m_count;      // +0x04
    u32 m_capacity;   // +0x08
    ArrayI();
    int Capacity() const;
    int* At(int i);
    void Clear();
};
DECOMP_OFFSET_ASSERT(ArrayI, m_data, 0x00);
DECOMP_OFFSET_ASSERT(ArrayI, m_count, 0x04);
DECOMP_OFFSET_ASSERT(ArrayI, m_capacity, 0x08);
struct ArrayJ {
    s32* m_data;      // +0x00
    s32 m_count;      // +0x04
    u32 m_capacity;   // +0x08
    ArrayJ();
    int Capacity() const;
    int* At(int i);
    void Clear();
};
DECOMP_OFFSET_ASSERT(ArrayJ, m_data, 0x00);
DECOMP_OFFSET_ASSERT(ArrayJ, m_count, 0x04);
DECOMP_OFFSET_ASSERT(ArrayJ, m_capacity, 0x08);
struct ArrayK {
    s32* m_data;      // +0x00
    s32 m_count;      // +0x04
    u32 m_capacity;   // +0x08
    ArrayK();
    int Capacity() const;
    int* At(int i);
    void Clear();
};
DECOMP_OFFSET_ASSERT(ArrayK, m_data, 0x00);
DECOMP_OFFSET_ASSERT(ArrayK, m_count, 0x04);
DECOMP_OFFSET_ASSERT(ArrayK, m_capacity, 0x08);
struct ArrayL {
    s32* m_data;      // +0x00
    s32 m_count;      // +0x04
    u32 m_capacity;   // +0x08
    ArrayL();
    int Capacity() const;
    int* At(int i);
    void Clear();
};
DECOMP_OFFSET_ASSERT(ArrayL, m_data, 0x00);
DECOMP_OFFSET_ASSERT(ArrayL, m_count, 0x04);
DECOMP_OFFSET_ASSERT(ArrayL, m_capacity, 0x08);
struct ArrayM {
    s32* m_data;      // +0x00
    s32 m_count;      // +0x04
    u32 m_capacity;   // +0x08
    ArrayM();
    int Capacity() const;
    int* At(int i);
    void Clear();
};
DECOMP_OFFSET_ASSERT(ArrayM, m_data, 0x00);
DECOMP_OFFSET_ASSERT(ArrayM, m_count, 0x04);
DECOMP_OFFSET_ASSERT(ArrayM, m_capacity, 0x08);
struct ArrayN {
    s32* m_data;      // +0x00
    s32 m_count;      // +0x04
    u32 m_capacity;   // +0x08
    ArrayN();
    int Capacity() const;
    int* At(int i);
    void Clear();
};
DECOMP_OFFSET_ASSERT(ArrayN, m_data, 0x00);
DECOMP_OFFSET_ASSERT(ArrayN, m_count, 0x04);
DECOMP_OFFSET_ASSERT(ArrayN, m_capacity, 0x08);
struct ArrayO {
    s32* m_data;      // +0x00
    s32 m_count;      // +0x04
    u32 m_capacity;   // +0x08
    ArrayO();
    int Capacity() const;
    int* At(int i);
    void Clear();
};
DECOMP_OFFSET_ASSERT(ArrayO, m_data, 0x00);
DECOMP_OFFSET_ASSERT(ArrayO, m_count, 0x04);
DECOMP_OFFSET_ASSERT(ArrayO, m_capacity, 0x08);
struct ArrayP {
    s32* m_data;      // +0x00
    s32 m_count;      // +0x04
    u32 m_capacity;   // +0x08
    ArrayP();
    int Capacity() const;
    void Clear();
};
DECOMP_OFFSET_ASSERT(ArrayP, m_data, 0x00);
DECOMP_OFFSET_ASSERT(ArrayP, m_count, 0x04);
DECOMP_OFFSET_ASSERT(ArrayP, m_capacity, 0x08);
struct ArrayQ {
    s32* m_data;      // +0x00
    s32 m_count;      // +0x04
    u32 m_capacity;   // +0x08
    ArrayQ();
    int Capacity() const;
    void Clear();
};
DECOMP_OFFSET_ASSERT(ArrayQ, m_data, 0x00);
DECOMP_OFFSET_ASSERT(ArrayQ, m_count, 0x04);
DECOMP_OFFSET_ASSERT(ArrayQ, m_capacity, 0x08);
struct ArrayR {
    s32* m_data;      // +0x00
    s32 m_count;      // +0x04
    u32 m_capacity;   // +0x08
    ArrayR();
    int Capacity() const;
    void Clear();
};
DECOMP_OFFSET_ASSERT(ArrayR, m_data, 0x00);
DECOMP_OFFSET_ASSERT(ArrayR, m_count, 0x04);
DECOMP_OFFSET_ASSERT(ArrayR, m_capacity, 0x08);
struct ArrayS {
    s32* m_data;      // +0x00
    s32 m_count;      // +0x04
    u32 m_capacity;   // +0x08
    ArrayS();
    int Capacity() const;
    void Clear();
};
DECOMP_OFFSET_ASSERT(ArrayS, m_data, 0x00);
DECOMP_OFFSET_ASSERT(ArrayS, m_count, 0x04);
DECOMP_OFFSET_ASSERT(ArrayS, m_capacity, 0x08);
struct ArrayT {
    s32* m_data;      // +0x00
    s32 m_count;      // +0x04
    u32 m_capacity;   // +0x08
    ArrayT();
    int Capacity() const;
    void Clear();
};
DECOMP_OFFSET_ASSERT(ArrayT, m_data, 0x00);
DECOMP_OFFSET_ASSERT(ArrayT, m_count, 0x04);
DECOMP_OFFSET_ASSERT(ArrayT, m_capacity, 0x08);
struct ArrayU {
    s32* m_data;      // +0x00
    s32 m_count;      // +0x04
    u32 m_capacity;   // +0x08
    ArrayU();
    int Capacity() const;
    void Clear();
};
DECOMP_OFFSET_ASSERT(ArrayU, m_data, 0x00);
DECOMP_OFFSET_ASSERT(ArrayU, m_count, 0x04);
DECOMP_OFFSET_ASSERT(ArrayU, m_capacity, 0x08);
struct ArrayV {
    s32* m_data;      // +0x00
    s32 m_count;      // +0x04
    u32 m_capacity;   // +0x08
    ArrayV();
    int Capacity() const;
    void Clear();
};
DECOMP_OFFSET_ASSERT(ArrayV, m_data, 0x00);
DECOMP_OFFSET_ASSERT(ArrayV, m_count, 0x04);
DECOMP_OFFSET_ASSERT(ArrayV, m_capacity, 0x08);
struct ArrayW {
    s32* m_data;      // +0x00
    s32 m_count;      // +0x04
    u32 m_capacity;   // +0x08
    ArrayW();
    int Capacity() const;
    void Clear();
};
DECOMP_OFFSET_ASSERT(ArrayW, m_data, 0x00);
DECOMP_OFFSET_ASSERT(ArrayW, m_count, 0x04);
DECOMP_OFFSET_ASSERT(ArrayW, m_capacity, 0x08);
struct ArrayX {
    s32* m_data;      // +0x00
    s32 m_count;      // +0x04
    u32 m_capacity;   // +0x08
    ArrayX();
    int Capacity() const;
    void Clear();
};
DECOMP_OFFSET_ASSERT(ArrayX, m_data, 0x00);
DECOMP_OFFSET_ASSERT(ArrayX, m_count, 0x04);
DECOMP_OFFSET_ASSERT(ArrayX, m_capacity, 0x08);
struct ArrayY {
    s32* m_data;      // +0x00
    s32 m_count;      // +0x04
    u32 m_capacity;   // +0x08
    ArrayY();
    int Capacity() const;
};
DECOMP_OFFSET_ASSERT(ArrayY, m_data, 0x00);
DECOMP_OFFSET_ASSERT(ArrayY, m_count, 0x04);
DECOMP_OFFSET_ASSERT(ArrayY, m_capacity, 0x08);
struct ArrayZ {
    s32* m_data;      // +0x00
    s32 m_count;      // +0x04
    u32 m_capacity;   // +0x08
    ArrayZ();
    int Capacity() const;
};
DECOMP_OFFSET_ASSERT(ArrayZ, m_data, 0x00);
DECOMP_OFFSET_ASSERT(ArrayZ, m_count, 0x04);
DECOMP_OFFSET_ASSERT(ArrayZ, m_capacity, 0x08);
struct ArrayAA {
    s32* m_data;      // +0x00
    s32 m_count;      // +0x04
    u32 m_capacity;   // +0x08
    ArrayAA();
    int Capacity() const;
};
DECOMP_OFFSET_ASSERT(ArrayAA, m_data, 0x00);
DECOMP_OFFSET_ASSERT(ArrayAA, m_count, 0x04);
DECOMP_OFFSET_ASSERT(ArrayAA, m_capacity, 0x08);
struct ArrayAB {
    s32* m_data;      // +0x00
    s32 m_count;      // +0x04
    u32 m_capacity;   // +0x08
    ArrayAB();
};
DECOMP_OFFSET_ASSERT(ArrayAB, m_data, 0x00);
DECOMP_OFFSET_ASSERT(ArrayAB, m_count, 0x04);
DECOMP_OFFSET_ASSERT(ArrayAB, m_capacity, 0x08);
struct ArrayAC {
    s32* m_data;      // +0x00
    s32 m_count;      // +0x04
    u32 m_capacity;   // +0x08
    ArrayAC();
};
DECOMP_OFFSET_ASSERT(ArrayAC, m_data, 0x00);
DECOMP_OFFSET_ASSERT(ArrayAC, m_count, 0x04);
DECOMP_OFFSET_ASSERT(ArrayAC, m_capacity, 0x08);
struct ArrayAD {
    s32* m_data;      // +0x00
    s32 m_count;      // +0x04
    u32 m_capacity;   // +0x08
    ArrayAD();
};
DECOMP_OFFSET_ASSERT(ArrayAD, m_data, 0x00);
DECOMP_OFFSET_ASSERT(ArrayAD, m_count, 0x04);
DECOMP_OFFSET_ASSERT(ArrayAD, m_capacity, 0x08);
struct ArrayAE {
    s32* m_data;      // +0x00
    s32 m_count;      // +0x04
    u32 m_capacity;   // +0x08
    ArrayAE();
};
DECOMP_OFFSET_ASSERT(ArrayAE, m_data, 0x00);
DECOMP_OFFSET_ASSERT(ArrayAE, m_count, 0x04);
DECOMP_OFFSET_ASSERT(ArrayAE, m_capacity, 0x08);
struct ArrayAF {
    s32* m_data;      // +0x00
    s32 m_count;      // +0x04
    u32 m_capacity;   // +0x08
    ArrayAF();
};
DECOMP_OFFSET_ASSERT(ArrayAF, m_data, 0x00);
DECOMP_OFFSET_ASSERT(ArrayAF, m_count, 0x04);
DECOMP_OFFSET_ASSERT(ArrayAF, m_capacity, 0x08);
struct ArrayAG {
    s32* m_data;      // +0x00
    s32 m_count;      // +0x04
    u32 m_capacity;   // +0x08
    ArrayAG();
};
DECOMP_OFFSET_ASSERT(ArrayAG, m_data, 0x00);
DECOMP_OFFSET_ASSERT(ArrayAG, m_count, 0x04);
DECOMP_OFFSET_ASSERT(ArrayAG, m_capacity, 0x08);
struct ArrayAH {
    s32* m_data;      // +0x00
    s32 m_count;      // +0x04
    u32 m_capacity;   // +0x08
    ArrayAH();
};
DECOMP_OFFSET_ASSERT(ArrayAH, m_data, 0x00);
DECOMP_OFFSET_ASSERT(ArrayAH, m_count, 0x04);
DECOMP_OFFSET_ASSERT(ArrayAH, m_capacity, 0x08);
struct ArrayAI {
    s32* m_data;      // +0x00
    s32 m_count;      // +0x04
    u32 m_capacity;   // +0x08
    ArrayAI();
};
DECOMP_OFFSET_ASSERT(ArrayAI, m_data, 0x00);
DECOMP_OFFSET_ASSERT(ArrayAI, m_count, 0x04);
DECOMP_OFFSET_ASSERT(ArrayAI, m_capacity, 0x08);
struct ArrayAJ {
    s32* m_data;      // +0x00
    s32 m_count;      // +0x04
    u32 m_capacity;   // +0x08
    ArrayAJ();
};
DECOMP_OFFSET_ASSERT(ArrayAJ, m_data, 0x00);
DECOMP_OFFSET_ASSERT(ArrayAJ, m_count, 0x04);
DECOMP_OFFSET_ASSERT(ArrayAJ, m_capacity, 0x08);
struct ArrayAK {
    s32* m_data;      // +0x00
    s32 m_count;      // +0x04
    u32 m_capacity;   // +0x08
    ArrayAK();
};
DECOMP_OFFSET_ASSERT(ArrayAK, m_data, 0x00);
DECOMP_OFFSET_ASSERT(ArrayAK, m_count, 0x04);
DECOMP_OFFSET_ASSERT(ArrayAK, m_capacity, 0x08);
struct ArrayAL {
    s32* m_data;      // +0x00
    s32 m_count;      // +0x04
    u32 m_capacity;   // +0x08
    ArrayAL();
};
DECOMP_OFFSET_ASSERT(ArrayAL, m_data, 0x00);
DECOMP_OFFSET_ASSERT(ArrayAL, m_count, 0x04);
DECOMP_OFFSET_ASSERT(ArrayAL, m_capacity, 0x08);
struct ArrayAM {
    s32* m_data;      // +0x00
    s32 m_count;      // +0x04
    u32 m_capacity;   // +0x08
    ArrayAM();
};
DECOMP_OFFSET_ASSERT(ArrayAM, m_data, 0x00);
DECOMP_OFFSET_ASSERT(ArrayAM, m_count, 0x04);
DECOMP_OFFSET_ASSERT(ArrayAM, m_capacity, 0x08);
struct ArrayAN {
    s32* m_data;      // +0x00
    s32 m_count;      // +0x04
    u32 m_capacity;   // +0x08
    ArrayAN();
};
DECOMP_OFFSET_ASSERT(ArrayAN, m_data, 0x00);
DECOMP_OFFSET_ASSERT(ArrayAN, m_count, 0x04);
DECOMP_OFFSET_ASSERT(ArrayAN, m_capacity, 0x08);
struct ArrayAO {
    s32* m_data;      // +0x00
    s32 m_count;      // +0x04
    u32 m_capacity;   // +0x08
    ArrayAO();
};
DECOMP_OFFSET_ASSERT(ArrayAO, m_data, 0x00);
DECOMP_OFFSET_ASSERT(ArrayAO, m_count, 0x04);
DECOMP_OFFSET_ASSERT(ArrayAO, m_capacity, 0x08);

// ---------------------------------------------------------------------------
// Single word at +0x10.
// ---------------------------------------------------------------------------
struct Slot10 {
    u8 m_pad00[0x10];   // +0x00..+0x0f
    s32 m_field;        // +0x10
    void Clear();
};
DECOMP_OFFSET_ASSERT(Slot10, m_field, 0x10);


// ---------------------------------------------------------------------------
// Iterator-like range comparison: writes (last != first) through a bool out.
// ---------------------------------------------------------------------------
struct RangeCmpA {
    s32 m_first;       // +0x00
    u8 m_pad04[0x08];   // +0x04..+0x0b
    s32 m_last;        // +0x0c
    bool* NotEqual(bool* out) const;
    bool* IsNotEmpty(bool* out) const;
    bool* HasChanged(bool* out) const;
};
DECOMP_OFFSET_ASSERT(RangeCmpA, m_first, 0x00);
DECOMP_OFFSET_ASSERT(RangeCmpA, m_last, 0x0c);

// ---------------------------------------------------------------------------
// 4-byte block fill: value is loaded once, then copied to count elements.
// ---------------------------------------------------------------------------
template <class T>
void Fill(T* dst, int count, const T* value) {
    for (int i = 0; i < count; ++i) {
        dst[i] = *value;
    }
}

// ---------------------------------------------------------------------------
// Forward block copy: dst[i] = src[i].
// ---------------------------------------------------------------------------
void CopyForwardA(int* dst, int count, const int* src);
void CopyForwardB(unsigned* dst, const unsigned* src, int count);
void CopyForwardC(void** dst, void* const* src, int count);

// ---------------------------------------------------------------------------
// 8-byte element copy with a per-element null-destination skip.
// ---------------------------------------------------------------------------
struct Pair8A {
    s32 m_a;           // +0x00
    s32 m_b;           // +0x04
};
struct Pair8B {
    u32 m_x;           // +0x00
    s32 m_y;           // +0x04
};
template <class T>
void CopySkipNull(T* dst, int count, const T* src) {
    if (count > 0) {
        T* d = dst;
        const T* s = src;
        do {
            if (d) {
                *d = *s;
            }
            ++d;
        } while (--count);
    }
}

// ---------------------------------------------------------------------------
// Polymorphic subobject header: the first word is the vtable pointer.
// ---------------------------------------------------------------------------
extern "C" int g_vtbl_c09364;
extern "C" int g_vtbl_c09370;
extern "C" int g_vtbl_c0937c;
extern "C" int g_vtbl_c09438;
extern "C" int g_vtbl_c09444;
extern "C" int g_vtbl_c09450;
extern "C" int g_vtbl_c0947c;
extern "C" int g_vtbl_c0950c;
extern "C" int g_vtbl_c09518;
extern "C" int g_vtbl_c09524;
extern "C" int g_vtbl_c09530;

struct VtObjA {
    void* m_vt;        // +0x00
    VtObjA(int unused);
};
DECOMP_OFFSET_ASSERT(VtObjA, m_vt, 0x00);

struct VtObjB {
    void* m_vt;        // +0x00
    VtObjB(int unused);
};
DECOMP_OFFSET_ASSERT(VtObjB, m_vt, 0x00);

struct VtObjC {
    void* m_vt;        // +0x00
    VtObjC(int unused);
};
DECOMP_OFFSET_ASSERT(VtObjC, m_vt, 0x00);

// Null-checked vtable (re)store, one entry point per class.
struct VtSlotA { void* m_vt; };
struct VtSlotB { void* m_vt; };
struct VtSlotC { void* m_vt; };
struct VtSlotD { void* m_vt; };
struct VtSlotE { void* m_vt; };
struct VtSlotF { void* m_vt; };
struct VtSlotG { void* m_vt; };
struct VtSlotH { void* m_vt; };
struct VtSlotI { void* m_vt; };
struct VtSlotJ { void* m_vt; };
struct VtSlotK { void* m_vt; };
void ResetVtA(VtSlotA* p);
void ResetVtB(VtSlotB* p);
void ResetVtC(VtSlotC* p);
void ResetVtD(VtSlotD* p);
void ResetVtE(VtSlotE* p);
void ResetVtF(VtSlotF* p);
void ResetVtG(VtSlotG* p);
void ResetVtH(VtSlotH* p);
void ResetVtI(VtSlotI* p);
void ResetVtJ(VtSlotJ* p);
void ResetVtK(VtSlotK* p);

// ---------------------------------------------------------------------------
// Misc one-field views.
// ---------------------------------------------------------------------------
struct Slot10B {
    u8 m_pad00[0x10];   // +0x00..+0x0f
    float m_field;     // +0x10
    void Set(int v);
    void SetF(float v);
};
DECOMP_OFFSET_ASSERT(Slot10B, m_field, 0x10);

struct Slot8 {
    u8 m_pad00[0x08];   // +0x00..+0x07
    s32 m_field;       // +0x08
    void Set(int v);
};
DECOMP_OFFSET_ASSERT(Slot8, m_field, 0x08);

struct Slot3C {
    u8 m_pad00[0x3c];   // +0x00..+0x3b
    s32 m_field;       // +0x3c
    void Set(int v);
};
DECOMP_OFFSET_ASSERT(Slot3C, m_field, 0x3c);

struct Slot48 {
    u8 m_pad00[0x48];   // +0x00..+0x47
    float m_field;     // +0x48
    void SetF(float v);
};
DECOMP_OFFSET_ASSERT(Slot48, m_field, 0x48);

struct FirstInt {
    s32 m_first;       // +0x00
    void Set(int v);
    void SetB(int v);
};
DECOMP_OFFSET_ASSERT(FirstInt, m_first, 0x00);


// ---------------------------------------------------------------------------
// Float blocks: two leading floats, a gap, sixteen more floats from +0x10.
// ---------------------------------------------------------------------------
struct ZeroBlockA {
    float m_f00;
    float m_f04;
    u8 m_pad08[0x08];   // +0x08..+0x0f
    float m_f10;
    float m_f14;
    float m_f18;
    float m_f1c;
    float m_f20;
    float m_f24;
    float m_f28;
    float m_f2c;
    float m_f30;
    float m_f34;
    float m_f38;
    float m_f3c;
    float m_f40;
    float m_f44;
    float m_f48;
    float m_f4c;
    ZeroBlockA();
};
DECOMP_OFFSET_ASSERT(ZeroBlockA, m_f00, 0x00);
DECOMP_OFFSET_ASSERT(ZeroBlockA, m_f04, 0x04);
DECOMP_OFFSET_ASSERT(ZeroBlockA, m_f10, 0x10);
DECOMP_OFFSET_ASSERT(ZeroBlockA, m_f4c, 0x4c);

struct CopyBlockA {
    float m_f00;       // +0x00
    float m_f04;       // +0x04
    u8 m_pad08[0x08];   // +0x08..+0x0f
    s32 m_w10;      // +0x10
    s32 m_w14;      // +0x14
    s32 m_w18;      // +0x18
    s32 m_w1c;      // +0x1c
    s32 m_w20;      // +0x20
    s32 m_w24;      // +0x24
    s32 m_w28;      // +0x28
    s32 m_w2c;      // +0x2c
    s32 m_w30;      // +0x30
    s32 m_w34;      // +0x34
    s32 m_w38;      // +0x38
    s32 m_w3c;      // +0x3c
    s32 m_w40;      // +0x40
    s32 m_w44;      // +0x44
    s32 m_w48;      // +0x48
    s32 m_w4c;      // +0x4c
    CopyBlockA(const CopyBlockA& other);
};
DECOMP_OFFSET_ASSERT(CopyBlockA, m_f00, 0x00);
DECOMP_OFFSET_ASSERT(CopyBlockA, m_w10, 0x10);
DECOMP_OFFSET_ASSERT(CopyBlockA, m_w4c, 0x4c);

// Big default-initialised element (0x90 bytes): 18 leading floats, a
// 12-word global default block at +0x50, four floats at +0x80.
struct BigElement {
    float m_f00;       // +0x00
    float m_f04;       // +0x04
    u8 m_pad08[0x08];   // +0x08..+0x0f
    float m_f10;      // +0x10
    float m_f14;      // +0x14
    float m_f18;      // +0x18
    float m_f1c;      // +0x1c
    float m_f20;      // +0x20
    float m_f24;      // +0x24
    float m_f28;      // +0x28
    float m_f2c;      // +0x2c
    float m_f30;      // +0x30
    float m_f34;      // +0x34
    float m_f38;      // +0x38
    float m_f3c;      // +0x3c
    float m_f40;      // +0x40
    float m_f44;      // +0x44
    float m_f48;      // +0x48
    float m_f4c;      // +0x4c
    s32 m_d50;         // +0x50
    s32 m_d54;
    s32 m_d58;
    s32 m_d5c;
    s32 m_d60;
    s32 m_d64;
    s32 m_d68;
    s32 m_d6c;
    s32 m_d70;
    s32 m_d74;
    s32 m_d78;
    s32 m_d7c;
    float m_f80[4];    // +0x80..+0x8c
    BigElement();
};
DECOMP_OFFSET_ASSERT(BigElement, m_f00, 0x00);
DECOMP_OFFSET_ASSERT(BigElement, m_f4c, 0x4c);
DECOMP_OFFSET_ASSERT(BigElement, m_d50, 0x50);
DECOMP_OFFSET_ASSERT(BigElement, m_d7c, 0x7c);
DECOMP_OFFSET_ASSERT(BigElement, m_f80, 0x80);
DECOMP_SIZE_ASSERT(BigElement, 0x90);
void FillBigElements(BigElement* p, int count);


// ---------------------------------------------------------------------------
// Inline-storage arrays: data points at trailing storage, capacity constant
// encodes the storage size in its low bits.
// ---------------------------------------------------------------------------
struct InlineArrayA {
    s32* m_data;       // +0x00
    s32 m_count;       // +0x04
    u32 m_capacity;    // +0x08
    s32 m_storage[1];  // +0x0c
    InlineArrayA(int n);
};
DECOMP_OFFSET_ASSERT(InlineArrayA, m_data, 0x00);
DECOMP_OFFSET_ASSERT(InlineArrayA, m_count, 0x04);
DECOMP_OFFSET_ASSERT(InlineArrayA, m_capacity, 0x08);
DECOMP_OFFSET_ASSERT(InlineArrayA, m_storage, 0x0c);

struct InlineArrayB {
    s32* m_data;       // +0x00
    s32 m_count;       // +0x04
    u32 m_capacity;    // +0x08
    u8 m_pad0C[0x04];   // +0x0c
    s32 m_storage[1];  // +0x10
    InlineArrayB(int n);
};
DECOMP_OFFSET_ASSERT(InlineArrayB, m_data, 0x00);
DECOMP_OFFSET_ASSERT(InlineArrayB, m_storage, 0x10);

struct InlineArrayC {
    s32* m_data;       // +0x00
    s32 m_count;       // +0x04
    u32 m_capacity;    // +0x08
    s32 m_storage[1];  // +0x0c
    InlineArrayC(int n);
};
DECOMP_OFFSET_ASSERT(InlineArrayC, m_storage, 0x0c);

// ---------------------------------------------------------------------------
// Two-word initialiser.
// ---------------------------------------------------------------------------
struct Init8 {
    s32 m_a;           // +0x00
    s32 m_b;           // +0x04
    Init8();
};
DECOMP_OFFSET_ASSERT(Init8, m_a, 0x00);
DECOMP_OFFSET_ASSERT(Init8, m_b, 0x04);

// ---------------------------------------------------------------------------
// Polymorphic header with a pair payload.
// ---------------------------------------------------------------------------
struct VtPairA {
    void* m_vt;        // +0x00
    u16 m_pad4;        // +0x04
    u16 m_flags;       // +0x06
    s32 m_a;           // +0x08
    s32 m_b;           // +0x0c
    s32 m_c;           // +0x10
    VtPairA(const Pair8A* p);
};
DECOMP_OFFSET_ASSERT(VtPairA, m_vt, 0x00);
DECOMP_OFFSET_ASSERT(VtPairA, m_flags, 0x06);
DECOMP_OFFSET_ASSERT(VtPairA, m_a, 0x08);
DECOMP_OFFSET_ASSERT(VtPairA, m_c, 0x10);

struct VtWordA {
    void* m_vt;        // +0x00
    u16 m_pad4;        // +0x04
    u16 m_flags;       // +0x06
    VtWordA();
};
DECOMP_OFFSET_ASSERT(VtWordA, m_vt, 0x00);
DECOMP_OFFSET_ASSERT(VtWordA, m_flags, 0x06);

// ---------------------------------------------------------------------------
// Four-word field blocks.
// ---------------------------------------------------------------------------
struct Fields40 {
    u8 m_pad00[0x40];  // +0x00..+0x3f
    s32 m_v[4];        // +0x40
    void CopyFrom(const s32* src);
};
DECOMP_OFFSET_ASSERT(Fields40, m_v, 0x40);

struct FourF {
    float m_f0;        // +0x00
    float m_f1;        // +0x04
    float m_f2;        // +0x08
    float m_f3;        // +0x0c
    FourF(float a, float b, float c, float d);
};
DECOMP_OFFSET_ASSERT(FourF, m_f0, 0x00);
DECOMP_OFFSET_ASSERT(FourF, m_f3, 0x0c);

struct FourI {
    s32 m_v[4];        // +0x00
    FourI(int a, int b, int c, int d);
};
DECOMP_OFFSET_ASSERT(FourI, m_v, 0x00);

// ---------------------------------------------------------------------------
// Flag-word getters.
// ---------------------------------------------------------------------------
struct Flags36 {
    u8 m_pad00[0x36];  // +0x00..+0x35
    u16 m_flags;       // +0x36
    int Mask4() const;
};
DECOMP_OFFSET_ASSERT(Flags36, m_flags, 0x36);

struct Flags6C {
    u8 m_pad00[0x6c];  // +0x00..+0x6b
    u32 m_flags;       // +0x6c
    u32 MaskHigh() const;
};
DECOMP_OFFSET_ASSERT(Flags6C, m_flags, 0x6c);

// ---------------------------------------------------------------------------
// Inline-storage magic-division accessor (half of the table is in the tail).
// ---------------------------------------------------------------------------
struct SplitTable {
    u8 m_pad00[0x44];  // +0x00..+0x43
    s32 m_split;       // +0x44
    int MapIndex(int i) const;
};
DECOMP_OFFSET_ASSERT(SplitTable, m_split, 0x44);

// ---------------------------------------------------------------------------
// 12-byte-stride tables.
// ---------------------------------------------------------------------------
struct E12 {
    s32 m_v[3];
};
struct Stride12A {
    E12* m_data;       // +0x00
    E12* AtA(int i);
    E12* AtB(int i);
    E12* AtC(int i);
};
DECOMP_OFFSET_ASSERT(Stride12A, m_data, 0x00);

struct Stride12B {
    u8 m_pad00[0x74];  // +0x00..+0x73
    E12* m_data;       // +0x74
    E12* At(int i);
};
DECOMP_OFFSET_ASSERT(Stride12B, m_data, 0x74);

// ---------------------------------------------------------------------------
// 16-bit value comparison.
// ---------------------------------------------------------------------------
struct WordCompare {
    u16 m_value;       // +0x00
    int Equals(u16 v) const;
    int NotEquals(u16 v) const;
};
DECOMP_OFFSET_ASSERT(WordCompare, m_value, 0x00);

// ---------------------------------------------------------------------------
// Bit array: word count at +8 of the pointee, words start at +0xc.
// ---------------------------------------------------------------------------
struct BitArrayA {
    s32* m_data;       // +0x00
    int BitCapacity(int i) const;
    int BitTest(int i) const;
};
DECOMP_OFFSET_ASSERT(BitArrayA, m_data, 0x00);


// ---------------------------------------------------------------------------
// Span tails and strided element tables (stride = sizeof element).
// ---------------------------------------------------------------------------
struct Span4A {
    s32* m_data;       // +0x00
    s32 m_count;       // +0x04
    s32* End();
    s32* EndB();
    void SubA(int n);
    void SubB(int n);
    void EraseFrom(int index);
};
DECOMP_OFFSET_ASSERT(Span4A, m_data, 0x00);
DECOMP_OFFSET_ASSERT(Span4A, m_count, 0x04);

struct E8 {
    s32 m_a;
    s32 m_b;
};
struct Stride8 {
    E8* m_data;        // +0x00
    E8* AtA(int i);
    E8* AtB(int i);
    E8* AtC(int i);
    E8* AtD(int i);
};
DECOMP_OFFSET_ASSERT(Stride8, m_data, 0x00);

struct E16 {
    s32 m_v[4];
};
struct Stride16 {
    E16* m_data;       // +0x00
    s32 m_count;       // +0x04
    E16* AtA(int i);
    E16* AtB(int i);
    E16* End();
};
struct SlotArrayA {
    E16 m_slots[1];    // +0x00
    void SetSlot(int i, const E16& v);
};
DECOMP_OFFSET_ASSERT(Stride16, m_data, 0x00);

struct E40 {
    s32 m_v[10];
};
struct Stride40 {
    E40* m_data;       // +0x00
    E40* At(int i);
};
DECOMP_OFFSET_ASSERT(Stride40, m_data, 0x00);

struct E48 {
    s32 m_v[12];
};
struct Stride48 {
    E48* m_data;       // +0x00
    E48* At(int i);
};
DECOMP_OFFSET_ASSERT(Stride48, m_data, 0x00);

struct E80 {
    s32 m_v[20];
};
struct Stride80 {
    E80* m_data;       // +0x00
    E80* At(int i);
};
DECOMP_OFFSET_ASSERT(Stride80, m_data, 0x00);

struct E128 {
    s32 m_v[32];
};
struct Stride128 {
    E128* m_data;      // +0x00
    E128* At(int i);
};
DECOMP_OFFSET_ASSERT(Stride128, m_data, 0x00);

struct E224 {
    s32 m_v[56];
};
struct Stride224 {
    E224* m_data;      // +0x00
    E224* At(int i);
};
DECOMP_OFFSET_ASSERT(Stride224, m_data, 0x00);

// ---------------------------------------------------------------------------
// Byte views.
// ---------------------------------------------------------------------------
struct ByteCtorA {
    u8 m_b;            // +0x00
    ByteCtorA(u8 v);
};
struct ByteCtorB {
    u8 m_b;            // +0x00
    ByteCtorB(u8 v);
};
struct ByteCtorC {
    u8 m_b;            // +0x00
    ByteCtorC(u8 v);
};
struct ByteCtorD {
    u8 m_b;            // +0x00
    ByteCtorD(u8 v);
};
struct ByteOr {
    u8 m_b;            // +0x00
    void Or(u8 v);
    void And(u8 v);
};
struct ByteFlagsC {
    u8 m_pad00[0x0c];   // +0x00..+0x0b
    u8 m_flags;        // +0x0c
    int Bit0() const;
    int Bit2() const;
};
DECOMP_OFFSET_ASSERT(ByteFlagsC, m_flags, 0x0c);

// ---------------------------------------------------------------------------
// Three-word setter.
// ---------------------------------------------------------------------------
struct ThreeSet {
    s32 m_a;           // +0x00
    s32 m_b;           // +0x04
    s32 m_c;           // +0x08
    void Set(int a, int b, int c);
};
DECOMP_OFFSET_ASSERT(ThreeSet, m_a, 0x00);
DECOMP_OFFSET_ASSERT(ThreeSet, m_c, 0x08);


struct PtrAdd {
    u8* m_ptr;         // +0x00
    u8* AddOffset(int n);
};
DECOMP_OFFSET_ASSERT(PtrAdd, m_ptr, 0x00);

struct ByteSet {
    u8 m_b;            // +0x00
    void Set(u8 v);
};

struct FiveWords {
    s32 m_v[5];        // +0x00
    FiveWords();
};
DECOMP_OFFSET_ASSERT(FiveWords, m_v, 0x00);

struct TripleNeg {
    s32 m_a;           // +0x00
    s32 m_b;           // +0x04
    s32 m_c;           // +0x08
    TripleNeg();
};
DECOMP_OFFSET_ASSERT(TripleNeg, m_a, 0x00);
DECOMP_OFFSET_ASSERT(TripleNeg, m_b, 0x04);
DECOMP_OFFSET_ASSERT(TripleNeg, m_c, 0x08);

struct Cmp8 {
    u8 m_pad00[0x08];   // +0x00..+0x07
    s32 m_field;       // +0x08
    bool* LessEqual(bool* out, int v) const;
};
DECOMP_OFFSET_ASSERT(Cmp8, m_field, 0x08);

// Ring buffer: head at +8, capacity at +4, live count at +0x10.
struct Ring {
    s32* m_data;       // +0x00
    s32 m_capacity;    // +0x04
    s32 m_head;        // +0x08
    u8 m_pad0C[0x04];   // +0x0c
    s32 m_size;        // +0x10
    void Pop(int* out);
};
DECOMP_OFFSET_ASSERT(Ring, m_data, 0x00);
DECOMP_OFFSET_ASSERT(Ring, m_capacity, 0x04);
DECOMP_OFFSET_ASSERT(Ring, m_head, 0x08);
DECOMP_OFFSET_ASSERT(Ring, m_size, 0x10);

struct Triple {
    s32 m_a;           // +0x00
    s32 m_b;           // +0x04
    s32 m_c;           // +0x08
};
void FillTriples(Triple* p, int count);

struct EmptyCheck {
    u8 m_pad00[0x08];   // +0x00..+0x07
    s32 m_field8;      // +0x08
    s32 m_fieldC;      // +0x0c
    int IsEmpty() const;
};
DECOMP_OFFSET_ASSERT(EmptyCheck, m_field8, 0x08);
DECOMP_OFFSET_ASSERT(EmptyCheck, m_fieldC, 0x0c);

struct NotPair {
    u8 m_pad00[0x08];   // +0x00..+0x07
    s32 m_lo;          // +0x08
    s32 m_hi;          // +0x0c
    __int64 Get() const;
};
DECOMP_OFFSET_ASSERT(NotPair, m_lo, 0x08);
DECOMP_OFFSET_ASSERT(NotPair, m_hi, 0x0c);

struct Field0CtorA {
    s32 m_v;           // +0x00
    Field0CtorA(int v);
};
struct Field0CtorB {
    s32 m_v;           // +0x00
    Field0CtorB(int v);
};

struct PadCtor {
    u8 m_pad00[0x04];   // +0x00..+0x03
    s32 m_a;           // +0x04
    s32 m_b;           // +0x08
    u32 m_c;           // +0x0c
    PadCtor();
};
DECOMP_OFFSET_ASSERT(PadCtor, m_a, 0x04);
DECOMP_OFFSET_ASSERT(PadCtor, m_c, 0x0c);

struct MaxWord {
    s32 m_a;           // +0x00
    s32 m_b;           // +0x04
    u32 m_c;           // +0x08
    MaxWord();
};
struct MaxWordNeg {
    s32 m_a;           // +0x00
    s32 m_b;           // +0x04
    u32 m_c;           // +0x08
    MaxWordNeg();
};


// ---------------------------------------------------------------------------
// Table element views.
// ---------------------------------------------------------------------------
struct PairArrayA {
    Pair8A* m_data;    // +0x00
    s32 GetBA(int i) const;
    s32 GetBB(int i) const;
};
DECOMP_OFFSET_ASSERT(PairArrayA, m_data, 0x00);

struct TripleFfA {
    s32 m_a;           // +0x00
    s32 m_b;           // +0x04
    u32 m_c;           // +0x08
    TripleFfA();
};
struct TripleFfB {
    s32 m_a;           // +0x00
    s32 m_b;           // +0x04
    u32 m_c;           // +0x08
    TripleFfB();
};
struct Bits10 {
    u8 m_pad00[0x10];   // +0x00..+0x0f
    s32 m_field;       // +0x10
    bool* IsZero(bool* out) const;
};
struct Has60 {
    u8 m_pad00[0x60];   // +0x00..+0x5f
    s32 m_field;       // +0x60
    bool* Has(bool* out) const;
};
struct Has8 {
    u8 m_pad00[0x08];   // +0x00..+0x07
    s32 m_field;       // +0x08
    bool* Has(bool* out) const;
};
struct TwoF {
    u8 m_pad00[0x10];   // +0x00..+0x0f
    float m_a;         // +0x10
    float m_b;         // +0x14
    TwoF();
};
DECOMP_OFFSET_ASSERT(TwoF, m_a, 0x10);
DECOMP_OFFSET_ASSERT(TwoF, m_b, 0x14);

struct TwoInit {
    u8 m_b0;           // +0x00
    s32 m_d4;          // +0x04
    TwoInit();
};
DECOMP_OFFSET_ASSERT(TwoInit, m_d4, 0x04);

struct BytesInit {
    u8 m_b0;           // +0x00
    u8 m_b1;           // +0x01
    s32 m_d4;          // +0x04
    u8 m_b8;           // +0x08
    u8 m_b9;           // +0x09
    u8 m_bA;           // +0x0a
    BytesInit();
};

// ---------------------------------------------------------------------------
// Polymorphic headers (vtable pointer at +0, flag word at +6).
// ---------------------------------------------------------------------------
struct VtBaseA {
    u16 m_pad4;        // +0x04
    u16 m_flags;       // +0x06
    virtual void V();
    VtBaseA();
};
struct VtBigA : VtBaseA {
    s32 m_8;           // +0x08
    s32 m_C;           // +0x0c
    u32 m_10;          // +0x10
    s32 m_14;          // +0x14
    s32 m_18;          // +0x18
    VtBigA();
};
struct VtBigB {
    u16 m_pad4;        // +0x04
    u16 m_flags;       // +0x06
    s32 m_8;           // +0x08
    s32 m_C;           // +0x0c
    u32 m_10;          // +0x10
    virtual void V();
    VtBigB();
};

struct VtArgA { void* m_vt; VtArgA(int unused); };
struct VtArgB { void* m_vt; VtArgB(int unused); };
struct VtArgC { void* m_vt; VtArgC(int unused); };
struct VtArgD { void* m_vt; VtArgD(int unused); };
struct VtArgE { void* m_vt; VtArgE(int unused); };
struct VtArgF { void* m_vt; VtArgF(int unused); };
struct VtArgG { void* m_vt; VtArgG(int unused); };
struct VtArgH { void* m_vt; VtArgH(int unused); };
struct VtNoArgA { void* m_vt; VtNoArgA(); };

struct VtBigC {
    void* m_vt;        // +0x00
    u16 m_pad4;        // +0x04
    u16 m_flags;       // +0x06
    s32 m_8;           // +0x08
    s32 m_C;           // +0x0c
    u32 m_10;          // +0x10
    u32 m_14;          // +0x14
    VtBigC();
};
struct VtBigD {
    void* m_vt;        // +0x00
    u16 m_pad4;        // +0x04
    u16 m_flags;       // +0x06
    s32 m_8;           // +0x08
    s32 m_C;           // +0x0c
    u32 m_10;          // +0x10
    s32 m_14;          // +0x14
    s32 m_18;          // +0x18
    u32 m_1C;          // +0x1c
    s32 m_20;          // +0x20
    s32 m_24;          // +0x24
    u32 m_28;          // +0x28
    VtBigD();
};

// ---------------------------------------------------------------------------
// Multiple-inheritance style constructors: several vtable slots installed.
// ---------------------------------------------------------------------------
struct MultiVtA {
    void* m_p0;        // +0x00
    u8 m_pad04[0x04];
    void* m_p8;        // +0x08
    void* m_pC;        // +0x0c
    void* m_p10;       // +0x10
    void* m_p14;       // +0x14
    void Reset();
};
struct MB0 { virtual void a(); u32 m_pad; };
struct MB1 { virtual void b(); };
struct MB2 { virtual void c(); };
struct MB3 { virtual void d(); };
struct MB4 { virtual void e(); u32 m_pad[6]; };
struct MB5 { virtual void f(); };
struct MultiVtB : MB0, MB1, MB2, MB3, MB4, MB5 {
    virtual void g();
    MultiVtB(int unused);
};
struct MultiVtC : MB0, MB1, MB2, MB3, MB4 {
    virtual void g();
    MultiVtC(int unused);
};
struct MultiVtD : MB0, MB1, MB2, MB3, MB4, MB5 {
    virtual void g();
    MultiVtD(int unused);
};
struct MultiVtE : MB0, MB1, MB2, MB3 {
    virtual void g();
    MultiVtE(int unused);
};
struct MultiVtC2 : MB0, MB1, MB2, MB3, MB4 {
    virtual void g();
    __forceinline MultiVtC2() {}
};
struct MultiVtPair {
    void* m_p0;        // +0x00
    u8 m_pad04[0x04];
    void* m_p8;        // +0x08
    void* m_pC;        // +0x0c
    void* m_p10;       // +0x10
    void* m_p14;       // +0x14
};
void ResetMultiVtA(MultiVtC2* p);

// ---------------------------------------------------------------------------
// Three-way search over a word array.
// ---------------------------------------------------------------------------
struct FindArray {
    s32* m_data;       // +0x00
    s32 m_count;       // +0x04
    int FindA(const int* value, int start, int end) const;
    int FindB(const int* value, int start, int end) const;
    int FindC(const int* value, int start, int end) const;
};
DECOMP_OFFSET_ASSERT(FindArray, m_data, 0x00);
DECOMP_OFFSET_ASSERT(FindArray, m_count, 0x04);

// ---------------------------------------------------------------------------
// Polymorphic header with two inverted words.
// ---------------------------------------------------------------------------
struct VtNotA {
    void* m_vt;        // +0x00
    u16 m_pad4;        // +0x04
    u16 m_flags;       // +0x06
    u32 m_a;           // +0x08
    u32 m_b;           // +0x0c
    VtNotA(int a, int b);
};
struct VtNotB {
    void* m_vt;        // +0x00
    u16 m_pad4;        // +0x04
    u16 m_flags;       // +0x06
    u32 m_a;           // +0x08
    u32 m_b;           // +0x0c
    VtNotB(int a, int b);
};
struct VtNotC {
    void* m_vt;        // +0x00
    u16 m_pad4;        // +0x04
    u16 m_flags;       // +0x06
    u32 m_a;           // +0x08
    u32 m_b;           // +0x0c
    u8 m_flag10;       // +0x10
    VtNotC(int a, int b);
};


struct ArrAt4 {
    s32 m_head;        // +0x00
    s32 m_arr[1];      // +0x04
    int Get(int i) const;
};
DECOMP_OFFSET_ASSERT(ArrAt4, m_arr, 0x04);

struct Node4 {
    u8 m_pad00[0x04];   // +0x00..+0x03
    u16 m_w;           // +0x04
};
struct Obj28 {
    u8 m_pad00[0x28];   // +0x00..+0x27
    Node4* m_node;     // +0x28
    int GetWord() const;
};
DECOMP_OFFSET_ASSERT(Obj28, m_node, 0x28);

struct Pair32 {
    u32 m_lo;          // +0x00
    u32 m_hi;          // +0x04
};
bool* PairLess(bool* out, const Pair32* a, const Pair32* b);

struct CmpD0 {
    u8 m_pad00[0xd0];   // +0x00..+0xcf
    u32 m_key;         // +0xd0
};
bool* KeyLess(bool* out, const CmpD0* a, const CmpD0* b);

extern "C" __int64 g_table_c0b458[64];
__int64 Lookup(int i);

} // namespace exe_ae
