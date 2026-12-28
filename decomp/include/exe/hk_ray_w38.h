#ifndef DECOMP_EXE_HK_RAY_W38_H
#define DECOMP_EXE_HK_RAY_W38_H

#include "decomp_macros.h"
#include <math.h>

extern "C" {
    extern const float g_HkZero_becf90;
    float __cdecl FUN_00404520(float x);
}

namespace hk_hf {

struct HkSimdReal {
    float v;
};

__declspec(align(16)) struct HkVec4 {
    float v[4];

    __forceinline void set(float vx, float vy, float vz, float vw) {
        v[0] = vx;
        v[1] = vy;
        v[2] = vz;
        v[3] = vw;
    }

    __forceinline void setAdd4(const HkVec4& a, const HkVec4& b) {
        for (int i = 0; i < 4; ++i) {
            v[i] = a.v[i] + b.v[i];
        }
    }

    __forceinline void setSub4(const HkVec4& a, const HkVec4& b) {
        for (int i = 0; i < 4; ++i) {
            v[i] = a.v[i] - b.v[i];
        }
    }

    __forceinline void setMul4(const HkVec4& a, const HkVec4& b) {
        for (int i = 0; i < 4; ++i) {
            v[i] = a.v[i] * b.v[i];
        }
    }

    __forceinline void mul4(const HkVec4& a) {
        for (int i = 0; i < 4; ++i) {
            v[i] *= a.v[i];
        }
    }

    __forceinline void mul4(const HkSimdReal& s) {
        for (int i = 0; i < 4; ++i) {
            v[i] = s.v * v[i];
        }
    }

    __forceinline float dot3(const HkVec4& a) const {
        float s = 0.0f;
        for (int i = 0; i < 3; ++i) {
            s += v[i] * a.v[i];
        }
        return s;
    }
};
DECOMP_SIZE_ASSERT(HkVec4, 0x10);
DECOMP_OFFSET_ASSERT(HkVec4, v, 0x00);

struct HkCollideSpheresInput {
    const HkVec4* m_spheres;
    int m_numSpheres;
};
DECOMP_SIZE_ASSERT(HkCollideSpheresInput, 0x08);
DECOMP_OFFSET_ASSERT(HkCollideSpheresInput, m_spheres, 0x00);
DECOMP_OFFSET_ASSERT(HkCollideSpheresInput, m_numSpheres, 0x04);

struct HkIntVec4 {
    int x;
    int y;
    int z;
    int w;

    union FloatBits {
        float f;
        unsigned int u;
    };

    static inline unsigned int readBits(const FloatBits* p) {
        return p->u;
    }

    static __forceinline void convertElem(int& dst, const FloatBits* fp) {
        unsigned int bits = readBits(fp);
        int exp = (int)((bits >> 23) & 0xffu) - 127;
        if (exp < 0) {
            dst = 0;
            return;
        }
        int mantissa = (int)((bits & 0x7fffffu) | 0x800000u);
        int sign = (bits & 0x80000000u) ? -1 : 1;
        if (exp > 23) {
            mantissa <<= (exp - 23);
        } else {
            mantissa >>= (23 - exp);
        }
        int res = sign * mantissa;
        dst = (res & 0x7fffffff) | (int)(readBits(fp) & 0x80000000u);
    }

    static __forceinline void convertF32toS32(const HkVec4& in, int& rx, int& ry, int& rz, int& rw) {
        FloatBits u0; u0.f = in.v[0]; convertElem(rx, &u0);
        FloatBits u1; u1.f = in.v[1]; convertElem(ry, &u1);
        FloatBits u2; u2.f = in.v[2]; convertElem(rz, &u2);
        FloatBits u3; u3.f = in.v[3]; convertElem(rw, &u3);
    }
};
DECOMP_SIZE_ASSERT(HkIntVec4, 0x10);

struct HkSampledHeightFieldHeader {
    virtual void vslot00() = 0;
    virtual void vslot04() = 0;
    virtual void vslot08() = 0;
    virtual void vslot0c() = 0;
    virtual void vslot10() = 0;
    virtual void vslot14() = 0;
    virtual void vslot18() = 0;
    virtual void vslot1c() = 0;
    virtual void vslot20() = 0;
    virtual void vslot24() = 0;
    virtual void vslot28() = 0;
    virtual void vslot2c() = 0;
    virtual void vslot30() = 0;
    virtual float getHeightAtImpl(int x, int z) const = 0;
    virtual void getTriangleFlipImpl(unsigned char& flip) const = 0;

    unsigned char m_pad04[0x24];
    int m_xRes;
    int m_zRes;
    int m_pad30;
    unsigned char m_useProjectionBasedHeight;
    unsigned char m_pad35[0x0b];
};
DECOMP_SIZE_ASSERT(HkSampledHeightFieldHeader, 0x40);

struct HkSampledHeightFieldBase : HkSampledHeightFieldHeader {
    HkVec4 m_intToFloatScale;
    HkVec4 m_floatToIntScale;
    HkVec4 m_floatToIntOffsetFloorCorrected;
};
DECOMP_SIZE_ASSERT(HkSampledHeightFieldBase, 0x70);
DECOMP_OFFSET_ASSERT(HkSampledHeightFieldBase, m_xRes, 0x28);
DECOMP_OFFSET_ASSERT(HkSampledHeightFieldBase, m_zRes, 0x2c);
DECOMP_OFFSET_ASSERT(HkSampledHeightFieldBase, m_useProjectionBasedHeight, 0x34);
DECOMP_OFFSET_ASSERT(HkSampledHeightFieldBase, m_intToFloatScale, 0x40);
DECOMP_OFFSET_ASSERT(HkSampledHeightFieldBase, m_floatToIntScale, 0x50);
DECOMP_OFFSET_ASSERT(HkSampledHeightFieldBase, m_floatToIntOffsetFloorCorrected, 0x60);

struct SqrtCallPolicy {
    static __forceinline float doSqrt(float x) {
        return FUN_00404520(x);
    }
};

struct SqrtInlinePolicy {
    static __forceinline float doSqrt(float x) {
        return (float)sqrt((double)x);
    }
};

template <typename SqrtPolicy>
static __forceinline void collideSpheresBody(
    const HkSampledHeightFieldBase* shape,
    const HkCollideSpheresInput& input,
    HkVec4* outputArray)
{
    HkVec4 defaultOut;
    defaultOut.set(0.0f, 1.0f, 0.0f, 3.40282e38f);

    const HkVec4* sphere = input.m_spheres;
    HkVec4* output = outputArray;

    for (int i = input.m_numSpheres - 1; i >= 0; i--) {
        *output = defaultOut;

        HkVec4 p;
        p.setMul4(*sphere, shape->m_floatToIntScale);

        HkVec4 pFloor;
        pFloor.setAdd4(*sphere, shape->m_floatToIntOffsetFloorCorrected);
        pFloor.mul4(shape->m_floatToIntScale);

        int ix, iy, iz, iw;
        HkIntVec4::convertF32toS32(pFloor, ix, iy, iz, iw);

        int x_int = (unsigned short)ix;
        int z_int = (unsigned short)iz;

        if (x_int < shape->m_xRes - 1 && z_int < shape->m_zRes - 1) {
            float xSub = p.v[0] - (float)x_int;
            float zSub = p.v[2] - (float)z_int;

            unsigned char flip;
            shape->getTriangleFlipImpl(flip);

            int cornerX;
            float cornerH;
            float dx;
            float dz;
            float height;

            if (flip) {
                float h00 = shape->getHeightAtImpl(x_int, z_int);
                cornerX = x_int;
                cornerH = h00;
                float h11 = shape->getHeightAtImpl(x_int + 1, z_int + 1);
                if (xSub > zSub) {
                    float h10 = shape->getHeightAtImpl(x_int + 1, z_int);
                    dx = h10 - h00;
                    dz = h11 - h10;
                    height = h00 + dz * zSub + dx * xSub;
                } else {
                    float h01 = shape->getHeightAtImpl(x_int, z_int + 1);
                    dx = h11 - h01;
                    dz = h01 - h00;
                    height = h00 + dz * zSub + dx * xSub;
                }
            } else {
                float h10 = shape->getHeightAtImpl(x_int + 1, z_int);
                cornerX = x_int + 1;
                cornerH = h10;
                float h01 = shape->getHeightAtImpl(x_int, z_int + 1);
                if (zSub + xSub > 1.0) {
                    float h11 = shape->getHeightAtImpl(x_int + 1, z_int + 1);
                    dx = h11 - h01;
                    dz = h11 - h10;
                    height = (float)((h10 + dz * zSub) + dx * (xSub - 1.0));
                } else {
                    float h00 = shape->getHeightAtImpl(x_int, z_int);
                    dx = h10 - h00;
                    dz = h01 - h00;
                    height = h00 + dz * zSub + dx * xSub;
                }
            }

            output->v[0] = -dx;
            output->v[2] = -dz;
            output->mul4(shape->m_floatToIntScale);

            float lenSq = output->dot3(*output);
            HkSimdReal invLen;
            invLen.v = (lenSq == 0.0f) ? g_HkZero_becf90 : (1.0f / SqrtPolicy::doSqrt(lenSq));
            output->mul4(invLen);

            float dist;
            if (!shape->m_useProjectionBasedHeight) {
                dist = (p.v[1] - height) * shape->m_intToFloatScale.v[1] - sphere->v[3];
            } else {
                HkVec4 p0;
                p0.v[0] = (float)cornerX;
                p0.v[1] = cornerH;
                p0.v[2] = (float)z_int;

                HkVec4 diff;
                diff.setSub4(p, p0);
                diff.mul4(shape->m_intToFloatScale);

                dist = diff.dot3(*output) - sphere->v[3];
            }
            output->v[3] = dist;
        }

        sphere++;
        output++;
    }
}

template <typename Tag, typename SqrtPolicy>
struct HkHeightFieldCollideSpheres : HkSampledHeightFieldBase {
    void __thiscall collideSpheres(const HkCollideSpheresInput& input, HkVec4* outputArray) const {
        collideSpheresBody<SqrtPolicy>(this, input, outputArray);
    }

    static void __cdecl collideSpheresImpl(
        const HkSampledHeightFieldBase* shape,
        const HkCollideSpheresInput& input,
        HkVec4* outputArray)
    {
        collideSpheresBody<SqrtPolicy>(shape, input, outputArray);
    }
};

} // namespace hk_hf

#endif // DECOMP_EXE_HK_RAY_W38_H
