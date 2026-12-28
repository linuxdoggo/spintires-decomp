#ifndef DECOMP_EXE_HK_SYMMETRIC_AGENT_H
#define DECOMP_EXE_HK_SYMMETRIC_AGENT_H

#include "decomp_macros.h"

namespace hk_sym {

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

__declspec(align(16)) struct HkVec4 {
    float x;
    float y;
    float z;
    float w;
};
DECOMP_SIZE_ASSERT(HkVec4, 0x10);
DECOMP_OFFSET_ASSERT(HkVec4, x, 0x00);
DECOMP_OFFSET_ASSERT(HkVec4, y, 0x04);
DECOMP_OFFSET_ASSERT(HkVec4, z, 0x08);
DECOMP_OFFSET_ASSERT(HkVec4, w, 0x0c);

struct HkLinearCastInput {
    u32 m_head[20];
    HkVec4 m_path;
    u32 m_tail[4];
};
DECOMP_SIZE_ASSERT(HkLinearCastInput, 0x70);
DECOMP_OFFSET_ASSERT(HkLinearCastInput, m_path, 0x50);

__declspec(align(16)) struct HkFlipCastCollector {
    void* m_vtbl;
    float m_earlyOutDistance;
    u32 m_pad0[2];
    HkVec4 m_path;
    void* m_collector;
    u32 m_pad1[3];
};
DECOMP_SIZE_ASSERT(HkFlipCastCollector, 0x30);
DECOMP_OFFSET_ASSERT(HkFlipCastCollector, m_vtbl, 0x00);
DECOMP_OFFSET_ASSERT(HkFlipCastCollector, m_earlyOutDistance, 0x04);
DECOMP_OFFSET_ASSERT(HkFlipCastCollector, m_path, 0x10);
DECOMP_OFFSET_ASSERT(HkFlipCastCollector, m_collector, 0x20);

struct HkContactPoint {
    HkVec4 m_pos;
    HkVec4 m_normal;
};
DECOMP_SIZE_ASSERT(HkContactPoint, 0x20);
DECOMP_OFFSET_ASSERT(HkContactPoint, m_pos, 0x00);
DECOMP_OFFSET_ASSERT(HkContactPoint, m_normal, 0x10);

struct HkContactEntry {
    HkContactPoint m_point;
    u32 m_extra[4];
};
DECOMP_SIZE_ASSERT(HkContactEntry, 0x30);
DECOMP_OFFSET_ASSERT(HkContactEntry, m_point, 0x00);

struct HkGskFlagBits {
    u8 m_maxDimA : 4;
    u8 m_maxDimB : 4;
};
DECOMP_SIZE_ASSERT(HkGskFlagBits, 0x01);

struct HkGskCache {
    u16 m_vertices[4];
    u8 m_dimA;
    u8 m_dimB;
    HkGskFlagBits m_gskFlags;
};
DECOMP_OFFSET_ASSERT(HkGskCache, m_vertices, 0x00);
DECOMP_OFFSET_ASSERT(HkGskCache, m_dimA, 0x08);
DECOMP_OFFSET_ASSERT(HkGskCache, m_dimB, 0x09);
DECOMP_OFFSET_ASSERT(HkGskCache, m_gskFlags, 0x0a);

struct HkProcessOutput {
    HkContactEntry* m_firstFree;
    u8 m_pad[0x301c];
    HkVec4 m_separatingNormal;
    float m_toiTime;
    u32 m_pad2[3];
    HkGskCache m_gskCache;
};
DECOMP_OFFSET_ASSERT(HkProcessOutput, m_firstFree, 0x0000);
DECOMP_OFFSET_ASSERT(HkProcessOutput, m_separatingNormal, 0x3020);
DECOMP_OFFSET_ASSERT(HkProcessOutput, m_toiTime, 0x3030);
DECOMP_OFFSET_ASSERT(HkProcessOutput, m_gskCache, 0x3040);

static __forceinline HkVec4 broadcast(float v) {
    HkVec4 r;
    r.x = v;
    r.y = v;
    r.z = v;
    r.w = v;
    return r;
}

static __forceinline void addMul4(HkVec4& dst, const HkVec4& s, const HkVec4& v) {
    float nx = v.x;
    dst.x += nx * s.x;
    float ny = v.y;
    dst.y += ny * s.y;
    float nz = v.z;
    dst.z += nz * s.z;
    dst.w += s.w * v.w;
}

static __forceinline void setNeg3(HkVec4& dst, const HkVec4& src) {
    dst.x = -src.x;
    dst.y = -src.y;
    dst.z = -src.z;
    dst.w = (float)(double)src.w;
}

typedef void (__cdecl *StaticLinearCastFn)(
    const void* bodyB,
    const void* bodyA,
    const HkLinearCastInput* input,
    HkFlipCastCollector* collector,
    HkFlipCastCollector* startCollector);

struct HkAgentBase {
    void __thiscall dummy();
};

typedef void (__thiscall HkAgentBase::*LinearCastMemFn)(
    const void* bodyB,
    const void* bodyA,
    const HkLinearCastInput* input,
    HkFlipCastCollector* collector,
    HkFlipCastCollector* startCollector);

typedef void (__thiscall HkAgentBase::*ProcessCollisionMemFn)(
    const void* bodyB,
    const void* bodyA,
    const void* input,
    HkProcessOutput* output);

struct HkFlipBodyCollector {
    void* m_vtbl;
    u8 m_earlyOut;
    u8 m_pad1;
    u8 m_pad2;
    u8 m_pad3;
    void* m_collector;
};
DECOMP_SIZE_ASSERT(HkFlipBodyCollector, 0x0c);
DECOMP_OFFSET_ASSERT(HkFlipBodyCollector, m_vtbl, 0x00);
DECOMP_OFFSET_ASSERT(HkFlipBodyCollector, m_earlyOut, 0x04);
DECOMP_OFFSET_ASSERT(HkFlipBodyCollector, m_collector, 0x08);

struct HkFlipPointCollector {
    void* m_vtbl;
    float m_earlyOutDistance;
    void* m_collector;
};
DECOMP_SIZE_ASSERT(HkFlipPointCollector, 0x0c);
DECOMP_OFFSET_ASSERT(HkFlipPointCollector, m_vtbl, 0x00);
DECOMP_OFFSET_ASSERT(HkFlipPointCollector, m_earlyOutDistance, 0x04);
DECOMP_OFFSET_ASSERT(HkFlipPointCollector, m_collector, 0x08);

struct HkAllocVtbl {
    void* m00;
    void* m04;
    void* m08;
    void* m0c;
    void (__thiscall *m_free)(void* self, void* ptr, int bytes);
};
DECOMP_OFFSET_ASSERT(HkAllocVtbl, m_free, 0x10);

struct HkTlsFreeVtbl {
    void* m00;
    void* m04;
    void (__thiscall *m_free)(void* self, void* ptr, int bytes);
};
DECOMP_OFFSET_ASSERT(HkTlsFreeVtbl, m_free, 0x08);

struct HkTlsAllocCtx {
    HkTlsFreeVtbl* m_vtbl;
};

struct HkTlsBlock {
    u8 m_pad[0x2c];
    HkTlsAllocCtx* m_ctx;
};
DECOMP_OFFSET_ASSERT(HkTlsBlock, m_ctx, 0x2c);

} // namespace hk_sym

extern "C" {
extern const float g_HkRealMax_c56dc8;
extern void* g_HkFlipCastCollectorVtbl_bf663c;
extern void* g_HkFlipBodyCollectorVtbl_bf664c;
extern void* g_HkFlipPointCollectorVtbl_bf662c;
extern void* g_HkCollVtbl_bf665c;
extern void* g_HkBaseVtbl_bece58;
extern void* g_HkAlloc_c9d034;
extern unsigned int g_HkTlsIdx_cba834;
__declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
}

namespace hk_sym {

template <StaticLinearCastFn InnerFn>
void __cdecl SymmetricStaticLinearCast(
    const void* bodyA,
    const void* bodyB,
    const HkLinearCastInput* input,
    void* collector,
    void* startCollector)
{
    HkLinearCastInput flipped = *input;
    flipped.m_path.x = -input->m_path.x;
    flipped.m_path.y = -input->m_path.y;
    flipped.m_path.z = -input->m_path.z;
    flipped.m_path.w = -input->m_path.w;

    HkFlipCastCollector flipCol;
    flipCol.m_vtbl = &g_HkFlipCastCollectorVtbl_bf663c;
    flipCol.m_earlyOutDistance = g_HkRealMax_c56dc8;
    flipCol.m_path = input->m_path;
    flipCol.m_collector = collector;

    if (startCollector) {
        HkFlipCastCollector flipStart;
        flipStart.m_vtbl = &g_HkFlipCastCollectorVtbl_bf663c;
        flipStart.m_earlyOutDistance = g_HkRealMax_c56dc8;
        flipStart.m_path = input->m_path;
        flipStart.m_collector = startCollector;
        InnerFn(bodyB, bodyA, &flipped, &flipCol, &flipStart);
    } else {
        InnerFn(bodyB, bodyA, &flipped, &flipCol, 0);
    }
}

template <typename InnerAgent>
struct HkSymmetricAgent : InnerAgent {
    static void __cdecl staticLinearCast(
        const void* bodyA,
        const void* bodyB,
        const HkLinearCastInput* input,
        void* collector,
        void* startCollector)
    {
        HkLinearCastInput flipped = *input;
        flipped.m_path.x = -input->m_path.x;
        flipped.m_path.y = -input->m_path.y;
        flipped.m_path.z = -input->m_path.z;
        flipped.m_path.w = -input->m_path.w;

        HkFlipCastCollector flipCol;
        flipCol.m_vtbl = &g_HkFlipCastCollectorVtbl_bf663c;
        flipCol.m_earlyOutDistance = g_HkRealMax_c56dc8;
        flipCol.m_path = input->m_path;
        flipCol.m_collector = collector;

        if (startCollector) {
            HkFlipCastCollector flipStart;
            flipStart.m_vtbl = &g_HkFlipCastCollectorVtbl_bf663c;
            flipStart.m_earlyOutDistance = g_HkRealMax_c56dc8;
            flipStart.m_path = input->m_path;
            flipStart.m_collector = startCollector;
            InnerAgent::innerStaticLinearCast(bodyB, bodyA, &flipped, &flipCol, &flipStart);
        } else {
            InnerAgent::innerStaticLinearCast(bodyB, bodyA, &flipped, &flipCol, 0);
        }
    }

    void __thiscall linearCast(
        const void* bodyA,
        const void* bodyB,
        const HkLinearCastInput* input,
        void* collector,
        void* startCollector)
    {
        HkLinearCastInput flipped = *input;
        flipped.m_path.x = -input->m_path.x;
        flipped.m_path.y = -input->m_path.y;
        flipped.m_path.z = -input->m_path.z;
        flipped.m_path.w = -input->m_path.w;

        HkFlipCastCollector flipCol;
        flipCol.m_vtbl = &g_HkFlipCastCollectorVtbl_bf663c;
        flipCol.m_earlyOutDistance = g_HkRealMax_c56dc8;
        flipCol.m_path = input->m_path;
        flipCol.m_collector = collector;

        if (startCollector) {
            HkFlipCastCollector flipStart;
            flipStart.m_vtbl = &g_HkFlipCastCollectorVtbl_bf663c;
            flipStart.m_earlyOutDistance = g_HkRealMax_c56dc8;
            flipStart.m_path = input->m_path;
            flipStart.m_collector = startCollector;
            InnerAgent::innerLinearCast(bodyB, bodyA, &flipped, &flipCol, &flipStart);
        } else {
            InnerAgent::innerLinearCast(bodyB, bodyA, &flipped, &flipCol, 0);
        }
    }

    void __thiscall processCollision(
        const void* bodyA,
        const void* bodyB,
        const void* input,
        HkProcessOutput* out)
    {
        float savedTime = out->m_toiTime;
        HkContactEntry* p = out->m_firstFree;
        InnerAgent::innerProcessCollision(bodyB, bodyA, input, out);
        while (p < out->m_firstFree) {
            HkVec4 dist = broadcast(p->m_point.m_normal.w);
            addMul4(p->m_point.m_pos, dist, p->m_point.m_normal);
            setNeg3(p->m_point.m_normal, p->m_point.m_normal);
            ++p;
        }
        if (savedTime != out->m_toiTime) {
            out->m_separatingNormal.x = -out->m_separatingNormal.x;
            out->m_separatingNormal.y = -out->m_separatingNormal.y;
            out->m_separatingNormal.z = -out->m_separatingNormal.z;
            HkGskCache* c = reinterpret_cast<HkGskCache*>(reinterpret_cast<char*>(out) + 0x3040);
            u8 lo = c->m_gskFlags.m_maxDimA;
            c->m_gskFlags.m_maxDimA = c->m_gskFlags.m_maxDimB;
            c->m_gskFlags.m_maxDimB = lo;
            u8 a = c->m_dimA;
            c->m_dimA = c->m_dimB;
            c->m_dimB = a;
            int idx = (int)c->m_dimA + (int)c->m_dimB - 1;
            u16* verts = reinterpret_cast<u16*>(reinterpret_cast<char*>(out) + 0x3040);
            u16 v0 = verts[0];
            verts[0] = verts[idx];
            verts[idx] = v0;
            if (((u32)c->m_dimA & (u32)c->m_dimB) == 2) {
                u16 v1 = verts[1];
                verts[1] = verts[2];
                verts[2] = v1;
            }
        }
    }

    HkSymmetricAgent* __thiscall construct(
        const void* bodyA,
        const void* bodyB,
        const void* input,
        void* mgr)
    {
        InnerAgent::innerCtor(bodyB, bodyA, input, mgr);
        *reinterpret_cast<void**>(this) = InnerAgent::vtable();
        return this;
    }

    void __thiscall getPenetrations(
        const void* bodyA,
        const void* bodyB,
        const void* input,
        void* collector)
    {
        HkFlipBodyCollector flipCol;
        flipCol.m_earlyOut = 0;
        flipCol.m_vtbl = &g_HkFlipBodyCollectorVtbl_bf664c;
        flipCol.m_collector = collector;
        InnerAgent::innerGetPenetrations(bodyB, bodyA, input, &flipCol);
    }

    void __thiscall getClosestPoints(
        const void* bodyA,
        const void* bodyB,
        const void* input,
        void* collector)
    {
        HkFlipPointCollector flipCol;
        flipCol.m_vtbl = &g_HkFlipPointCollectorVtbl_bf662c;
        flipCol.m_earlyOutDistance = g_HkRealMax_c56dc8;
        flipCol.m_collector = collector;
        InnerAgent::innerGetClosestPoints(bodyB, bodyA, input, &flipCol);
    }
};

template <int Tag>
struct HkOwnedBufObj {
    void* m_vtbl;
    u16 m_memSize;
    u16 m_refCount;
    u32 m_pad08;
    void* m_data;
    u32 m_size;
    u32 m_capFlags;

    void __thiscall destroy() {
        m_vtbl = &g_HkCollVtbl_bf665c;
        u32* capSlot = &m_capFlags;
        u32* const* capView = &capSlot;
        u32 cap = **capView;
        m_size = 0;
        if ((cap & 0x80000000u) == 0) {
            HkAllocVtbl* vt = *reinterpret_cast<HkAllocVtbl**>(&g_HkAlloc_c9d034);
            vt->m_free(&g_HkAlloc_c9d034, m_data, (int)((cap & 0x3fffffffu) * 2));
        }
        m_data = 0;
        m_capFlags = 0x80000000u;
        m_vtbl = &g_HkBaseVtbl_bece58;
    }

    HkOwnedBufObj* __thiscall deletingDestroy(u32 flags) {
        m_vtbl = &g_HkCollVtbl_bf665c;
        u32* capSlot = &m_capFlags;
        u32* const* capView = &capSlot;
        u32 cap = **capView;
        m_size = 0;
        if ((cap & 0x80000000u) == 0) {
            HkAllocVtbl* vt = *reinterpret_cast<HkAllocVtbl**>(&g_HkAlloc_c9d034);
            vt->m_free(&g_HkAlloc_c9d034, m_data, (int)((cap & 0x3fffffffu) * 2));
        }
        m_data = 0;
        m_capFlags = 0x80000000u;
        m_vtbl = &g_HkBaseVtbl_bece58;
        if (flags & 1) {
            HkTlsBlock* tls = reinterpret_cast<HkTlsBlock*>(TlsGetValue(g_HkTlsIdx_cba834));
            HkTlsAllocCtx* ctx = tls->m_ctx;
            ctx->m_vtbl->m_free(ctx, this, m_memSize);
        }
        return this;
    }
};
DECOMP_SIZE_ASSERT(HkOwnedBufObj<0>, 0x18);
DECOMP_OFFSET_ASSERT(HkOwnedBufObj<0>, m_vtbl, 0x00);
DECOMP_OFFSET_ASSERT(HkOwnedBufObj<0>, m_memSize, 0x04);
DECOMP_OFFSET_ASSERT(HkOwnedBufObj<0>, m_data, 0x0c);
DECOMP_OFFSET_ASSERT(HkOwnedBufObj<0>, m_size, 0x10);
DECOMP_OFFSET_ASSERT(HkOwnedBufObj<0>, m_capFlags, 0x14);

} // namespace hk_sym

#endif // DECOMP_EXE_HK_SYMMETRIC_AGENT_H
