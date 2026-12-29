#include "decomp_macros.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

// Wave 53 leaves f: x87 float getters, setters and simple initializers.

extern "C" {
// FUNCTION: SpinTires.exe 0x00525640 @FUN_00525640@4 size=7
float __fastcall FUN_00525640(void* self) {
    return *(float*)((char*)self + 0xe8);
}

// FUNCTION: SpinTires.exe 0x005257f0 @FUN_005257f0@4 size=6
void __fastcall FUN_005257f0(void* self) {
    *(float*)((char*)self + 4) = 1.0f;
}

// FUNCTION: SpinTires.exe 0x005988b0 @FUN_005988b0@4 size=6
void __fastcall FUN_005988b0(void* self) {
    *(float*)((char*)self + 0xc) = 0.0f;
}

// FUNCTION: SpinTires.exe 0x00661e20 @FUN_00661e20@4 size=7
float __fastcall FUN_00661e20(void* self) {
    return *(float*)((char*)self + 0xe0);
}

// FUNCTION: SpinTires.exe 0x00661e40 @FUN_00661e40@4 size=7
float __fastcall FUN_00661e40(void* self) {
    return *(float*)((char*)self + 0xe8);
}

// FUNCTION: SpinTires.exe 0x00661e60 @FUN_00661e60@4 size=7
float __fastcall FUN_00661e60(void* self) {
    return *(float*)((char*)self + 0xe4);
}

// FUNCTION: SpinTires.exe 0x009f3a00 @FUN_009f3a00@4 size=7
float __fastcall FUN_009f3a00(void* self) {
    return *(float*)((char*)self + 0x13c);
}

// FUNCTION: SpinTires.exe 0x009f3a20 @FUN_009f3a20@4 size=7
float __fastcall FUN_009f3a20(void* self) {
    return *(float*)((char*)self + 0x14c);
}

// FUNCTION: SpinTires.exe 0x007fc310 @FUN_007fc310@4 size=33
void* __fastcall FUN_007fc310(void* self) {
    *(float*)((char*)self + 8) = 0.0f;
    *(float*)((char*)self + 0xc) = 0.0f;
    *(float*)((char*)self + 0x10) = 0.0f;
    *(u16*)((char*)self + 6) = 1;
    *(u32*)self = 0x00c0da4cu;
    *(u8*)((char*)self + 0x14) = 0;
    return self;
}

} // extern "C"

namespace w53f {
// FUNCTION: SpinTires.exe 0x00782820 ?f@S_00782820@w53f@@QAEPAXPAX000@Z size=40
struct S_00782820 { void* f(void* a, void* b, void* c, void* d); };
void* S_00782820::f(void* a, void* b, void* c, void* d) {
    *(float*)((char*)this + 0x10) = 0.0f;
    *(float*)((char*)this + 0x14) = 0.0f;
    *(u32*)((char*)this + 0) = (u32)a;
    *(u32*)((char*)this + 4) = (u32)b;
    *(u32*)((char*)this + 8) = (u32)c;
    *(u32*)((char*)this + 0xc) = (u32)d;
    return this;
}

// FUNCTION: SpinTires.exe 0x006ed8e0 ?f@S_006ed8e0@w53f@@QAEPAXM@Z size=37
struct S_006ed8e0 { void* f(float v); };
void* S_006ed8e0::f(float v) {
    *(float*)((char*)this + 0x10) = v;
    *(u16*)((char*)this + 6) = 1;
    *(u32*)((char*)this + 8) = 0;
    *(u32*)((char*)this + 0xc) = 1;
    *(u32*)this = 0x00bf80ccu;
    return this;
}

} // namespace w53f
