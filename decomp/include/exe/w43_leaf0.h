// SpinTires.exe 0x0040..0x00bc clean standard-ABI leaves (w43_leaf0).
#ifndef W43_LEAF0_H
#define W43_LEAF0_H

#include "decomp_macros.h"

typedef unsigned char w43_u8;
typedef unsigned short w43_u16;
typedef unsigned int w43_u32;

struct W43Vec3 {
    float x, y, z;
};
DECOMP_SIZE_ASSERT(W43Vec3, 0x0c);

struct W43Vec4 {
    float x, y, z, w;
};
DECOMP_SIZE_ASSERT(W43Vec4, 0x10);

struct W43Mat3 {
    W43Vec4 r[3];
};
DECOMP_SIZE_ASSERT(W43Mat3, 0x30);

struct W43Mat4 {
    W43Vec4 r[4];
};
DECOMP_SIZE_ASSERT(W43Mat4, 0x40);

#endif
