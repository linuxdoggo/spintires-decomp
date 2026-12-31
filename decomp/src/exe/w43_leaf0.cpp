// SpinTires.exe unclaimed standard-ABI leaves, block w43_0 (14,493 B candidate pool).
//
// Source is organized by family: tagged vtable constructors, x87 Vec4/Mat4
// arithmetic, and small integer/container accessors. Every data reference is
// pinned by an explicit // RELOC: derived from the target instruction stream.
//
// Wall ledger for the remaining candidates in leaves_w43_0.tsv (316 total):
//   * LTCG-ABI (documented, stop): ~150 custom-register loop/copy/accessor
//     bodies with EAX/EDX/ESI/EDI/EBX live-ins. Bounded probes:
//       - 0x004090f0 (14x35 B family, 78.6% probe): first differing instruction
//         `cmpl %edx, %eax` (EDX live-in end) vs `__cdecl` probe
//         `movl 0xc(%esp), %edx`.
//       - 0x0040c210 (7x13 B `__stdcall(4)` store family, 0.0% probe):
//         first differing instruction `flds 0x4(%esp)` vs standard-ABI
//         `flds 0x8(%esp)`; target holds dst base in EAX live-in.
//       - 0x0040a870 / 0x0042a440 / 0x0042c640 copy-loop families:
//         EAX=dst, EDX=src/end live-ins with caller-clean `ret`.
//   * FP/frame/EH convention (unwallable per PROJECT.md §5.8): 50 x87
//     `fucomi`/`fcmovnb`/`fcmovb` selects (0x005ef820 27x23 B,
//     0x005a6910 23x23 B, 0x00780df0 4x33 B clamp, 0x005a7a60 2x158 B
//     Vec4 min) and 4x42 B `fxam` NaN tests (0x00597580 family).
//   * Register/schedule residue (near-matches kept as evidence, not claimed):
//       0x005a3f60 99.5%: `flds 0x10(%ecx)` vs `flds 0x10(%eax)`.
//       0x006f6960 96.9%: `flds (%edx)` vs `flds 0x20(%eax)`.
//       0x005b9f60/0x005b9da0 94.1%: `movl 0x4(%esp), %eax` before `flds (%ecx)`.
//       0x005aa7a0 92.8%: `shrl %ecx` vs `andl $0x2, %ecx` schedule.
//       0x007abc10 90.5%: `addl $0x20, %eax` vs `movl %edx, 0x60(%ecx)`.
//       0x005a3f60 (Vec12::Add, 99.47%, 112B): first diff at +0x25 target
//         `flds 0x10(%ecx); fadds 0x10(%eax)` vs base `flds 0x10(%eax);
//         fadds 0x10(%ecx)` (same swap at +0x49); commutative x87 FADD load
//         order is invariant across operand swaps, pointer aliases and locals.
//       0x006eced0 65.7%: `movl %ecx, %eax` vs `movl $0x1, %eax`.
//       0x006f5bc0 64.1%: target caller-clean `ret` with unused ECX spilled.
#include "../include/exe/w43_leaf0.h"

extern "C" char g_w43_00BEFA54;
extern "C" char g_w43_00BEFF14;
extern "C" char g_w43_00BF03F4;
extern "C" w43_u32 g_w43_00CC0CCC;
extern "C" const float g_w43_00C5765C;
extern "C" const float g_w43_00C57660;
extern "C" char g_w43_00C02CF0;
extern "C" char g_w43_00BF81AC;
extern "C" char g_w43_00BFDB80;
extern "C" char g_w43_00C058D0;
extern "C" char g_w43_00C058C0;
extern "C" char g_w43_00C1F668;
extern "C" char g_w43_00C1F658;
extern "C" char g_w43_00C1F88C;
extern "C" const float g_w43_00C56DC8;
extern "C" const double g_w43_00C56D58;

// FUNCTION: SpinTires.exe 0x005a0320 ?Init@Vt5a0320@w43@@QAEPAU12@I@Z size=11
// RELOC: 0x04 DIR32 _g_w43_00BEFA54
// FUNCTION: SpinTires.exe 0x005a22d0 ?Init@Vt5a22d0@w43@@QAEPAU12@I@Z size=25
// RELOC: 0x08 DIR32 _g_w43_00BEFF14
// FUNCTION: SpinTires.exe 0x005a0730 ?Check@Flag5a0730@w43@@QAEXPAEE@Z size=26
// FUNCTION: SpinTires.exe 0x005a0f90 ?RemoveSwap@Index5a0f90@w43@@QAEXI@Z size=25
// FUNCTION: SpinTires.exe 0x005abf80 ?HasTail@Chain5abf80@w43@@QAE_NXZ size=15
// FUNCTION: SpinTires.exe 0x005a8de0 ?MoveHead@Head5a8de0@w43@@QAEXPAX@Z size=16
// FUNCTION: SpinTires.exe 0x005aca80 ?Set@Fields5aca80@w43@@QAEXII@Z size=23
// FUNCTION: SpinTires.exe 0x005acc80 ?Init@Tagged5acc80@w43@@QAEXI@Z size=29
// RELOC: 0x16 DIR32 _g_w43_00BF03F4
// FUNCTION: SpinTires.exe 0x005b4f50 ?Init@Inline5b4f50@w43@@QAEPAU12@XZ size=30
// FUNCTION: SpinTires.exe 0x005b5d50 ?Walk@Stride5b5d50@w43@@QAEIH@Z size=31
// FUNCTION: SpinTires.exe 0x005b71f0 ?Calc@Stride5b71f0@w43@@QAEIXZ size=17
// FUNCTION: SpinTires.exe 0x005bc6a0 ?Set@Offset5bc6a0@w43@@QAEXPBUBlock5bc6a0@2@@Z size=26
// FUNCTION: SpinTires.exe 0x005bd6d0 ?Reset@Clear5bd6d0@w43@@QAEPAU12@XZ size=13
// FUNCTION: SpinTires.exe 0x005be1c0 ?Test@Mask5be1c0@w43@@QAE_NG@Z size=19
// FUNCTION: SpinTires.exe 0x005be920 ?Addr@Slot5be920@w43@@QAEII@Z size=13
// FUNCTION: SpinTires.exe 0x005b9f60 ?CopyTo@Vec16@w43@@QAEXAAU12@@Z size=101
// FUNCTION: SpinTires.exe 0x005b9da0 ?TransposeTo@Vec16@w43@@QAEXAAU12@@Z size=101
// FUNCTION: SpinTires.exe 0x005a3f60 ?Add@Vec12@w43@@QAEXABU12@@Z size=112
// FUNCTION: SpinTires.exe 0x006eeb40 ?Sub@Vec12@w43@@QAEXABU12@0@Z size=116
// FUNCTION: SpinTires.exe 0x006f6960 ?Mul@Vec12@w43@@QAEXABU12@ABUVec4B@2@@Z size=114
// FUNCTION: SpinTires.exe 0x005a45d0 ?LerpAdd@Vec12@w43@@QAEXABU12@0@Z size=182
// FUNCTION: SpinTires.exe 0x005bae60 ?ScaleBroadcast@Vec16@w43@@QAEXPBMABU12@@Z size=185
// FUNCTION: SpinTires.exe 0x005bd6c0 _w43_5bd6c0 size=10
// RELOC: 0x05 DIR32 _g_w43_00CC0CCC
// FUNCTION: SpinTires.exe 0x005a36b0 _w43_5a36b0 size=45
// FUNCTION: SpinTires.exe 0x005a3b20 _w43_5a3b20 size=40
// FUNCTION: SpinTires.exe 0x005befe0 _w43_5befe0 size=22
// FUNCTION: SpinTires.exe 0x005aa550 ?Set@Tag5aa550@w43@@QAEXI@Z size=22
// FUNCTION: SpinTires.exe 0x005aa590 ?Set@Tag5aa590@w43@@QAEXI@Z size=18
// FUNCTION: SpinTires.exe 0x005aa7a0 _w43_5aa7a0 size=66
// FUNCTION: SpinTires.exe 0x005abff0 ?Total@Chain5abff0@w43@@QAEIXZ size=27
// FUNCTION: SpinTires.exe 0x005b1fe0 ?Eq@Float5b1fe0@w43@@QAE_NABU12@@Z size=32
// FUNCTION: SpinTires.exe 0x006fbec0 ?Set@Slot6fbec0@w43@@QAEXII@Z size=35
// FUNCTION: SpinTires.exe 0x006fbf90 ?Copy@Pair6fbf90@w43@@QAEXXZ size=24
// FUNCTION: SpinTires.exe 0x007fdcd0 _w43_7fdcd0 size=23
// FUNCTION: SpinTires.exe 0x007fe620 _w43_7fe620 size=31
// FUNCTION: SpinTires.exe 0x009106f0 ?Set@Store9106f0@w43@@QAEXII@Z size=10
// FUNCTION: SpinTires.exe 0x009120c0 _w43_9120c0 size=14
// FUNCTION: SpinTires.exe 0x009120d0 _w43_9120d0 size=17
// FUNCTION: SpinTires.exe 0x00986d00 ?Reset@Flag986d00@w43@@QAEXXZ size=10
// FUNCTION: SpinTires.exe 0x007825b0 ?Init@Init7825b0@w43@@QAEPAU12@XZ size=52
// RELOC: 0x02 DIR32 _g_w43_00C5765C
// RELOC: 0x1a DIR32 _g_w43_00C57660
// RELOC: 0x20 DIR32 _g_w43_00C02CF0
// FUNCTION: SpinTires.exe 0x006f6790 ?Copy@Dst6f6790@w43@@QAEXPBI@Z size=77
// FUNCTION: SpinTires.exe 0x007abc10 ?Copy@Dst7abc10@w43@@QAEXABUSrc7abc10@2@@Z size=83
// FUNCTION: SpinTires.exe 0x007bf4e0 ?Copy@Dst7bf4e0@w43@@QAEXABUSrc7bf4e0@2@@Z size=131
// FUNCTION: SpinTires.exe 0x007b5f30 ?Set@Dst7b5f30@w43@@QAEXPBGPBXGE@Z size=78
// FUNCTION: SpinTires.exe 0x00787cf0 ?Set@Dst787cf0@w43@@QAEXIIII@Z size=35
// FUNCTION: SpinTires.exe 0x00789a70 ?Lookup@Dst789a70@w43@@QAEII@Z size=53
// FUNCTION: SpinTires.exe 0x008e3be0 ?Eq@Dst8e3be0@w43@@QAE_NI@Z size=61
// FUNCTION: SpinTires.exe 0x005c21d0 _w43_5c21d0 size=43
// FUNCTION: SpinTires.exe 0x005c2830 _w43_5c2830 size=46
// FUNCTION: SpinTires.exe 0x005d2700 ?Find@Search5d2700@w43@@QAEPAXI@Z size=48
// FUNCTION: SpinTires.exe 0x0065f770 ?Toggle@Xor65f770@w43@@QAEXGIG@Z size=31
// FUNCTION: SpinTires.exe 0x007f7410 _w43_7f7410 size=57
// FUNCTION: SpinTires.exe 0x0085b3f0 ?Set@Swizzle85b3f0@w43@@QAEXPBM@Z size=58
// FUNCTION: SpinTires.exe 0x006eced0 ?Init@Init6eced0@w43@@QAEXXZ size=43
// RELOC: 0x0d DIR32 _g_w43_00BF81AC
// FUNCTION: SpinTires.exe 0x00973270 ?Init@Init973270@w43@@QAEXXZ size=32
// RELOC: 0x0e DIR32 _g_w43_00BFDB80
// RELOC: 0x14 DIR32 _g_w43_00C1F668
// RELOC: 0x1b DIR32 _g_w43_00C1F658
// FUNCTION: SpinTires.exe 0x0079a700 ?Init@Init79a700@w43@@QAEXI@Z size=41
// RELOC: 0x12 DIR32 _g_w43_00BFDB80
// RELOC: 0x18 DIR32 _g_w43_00C058D0
// RELOC: 0x1f DIR32 _g_w43_00C058C0
// FUNCTION: SpinTires.exe 0x00985260 ?Init@Init985260@w43@@QAEXII@Z size=41
// RELOC: 0x06 DIR32 _g_w43_00C56DC8
// RELOC: 0x15 DIR32 _g_w43_00C1F88C
// FUNCTION: SpinTires.exe 0x009121c0 _w43_9121c0 size=144
// FUNCTION: SpinTires.exe 0x006f6360 _w43_6f6360 size=116
// FUNCTION: SpinTires.exe 0x006f6140 _w43_6f6140 size=68
// FUNCTION: SpinTires.exe 0x006f5bc0 ?Compute@Dot5fbc0@w43@@QAEXABUW43Vec4@@0AAU3@@Z size=53
// RELOC: 0x15 DIR32 _g_w43_00C56D58
// FUNCTION: SpinTires.exe 0x008162c0 ?Dot@Dot8162c0@@QAEMABUW43Vec4@@@Z size=103
// RELOC: 0x33 DIR32 _g_w43_00C56D58



namespace w43 {

// ---------------------------------------------------------------------------
// Tagged vtable / small-object initializers (__thiscall, returning this)
// ---------------------------------------------------------------------------

struct Vt5a0320 {
    w43_u32 m_vt;
    Vt5a0320* Init(w43_u32);
};
DECOMP_OFFSET_ASSERT(Vt5a0320, m_vt, 0x00);
DECOMP_SIZE_ASSERT(Vt5a0320, 0x04);

Vt5a0320* Vt5a0320::Init(w43_u32) {
    Vt5a0320* self = this;
    m_vt = (w43_u32)&g_w43_00BEFA54;
    return self;
}

struct Vt5a22d0 {
    w43_u32 m_vt;
    w43_u32 m_count;
    w43_u32 m_arg;
    Vt5a22d0* Init(w43_u32);
};
DECOMP_OFFSET_ASSERT(Vt5a22d0, m_count, 0x04);
DECOMP_OFFSET_ASSERT(Vt5a22d0, m_arg, 0x08);
DECOMP_SIZE_ASSERT(Vt5a22d0, 0x0c);

Vt5a22d0* Vt5a22d0::Init(w43_u32 arg) {
    Vt5a22d0* self = this;
    m_vt = (w43_u32)&g_w43_00BEFF14;
    m_count = 0;
    m_arg = arg;
    return self;
}

struct Flag5a0730 {
    w43_u8 m_flag;
    void Check(w43_u8* out, w43_u8 v);
};

void Flag5a0730::Check(w43_u8* out, w43_u8 v) {
    *out = (w43_u8)((m_flag != 0) == (w43_u32)v);
}

// ---------------------------------------------------------------------------
// Container / integer helpers
// ---------------------------------------------------------------------------

struct Index5a0f90 {
    w43_u32* m_data;
    w43_u32 m_count;
    void RemoveSwap(w43_u32);
};
DECOMP_OFFSET_ASSERT(Index5a0f90, m_count, 0x04);

void Index5a0f90::RemoveSwap(w43_u32 slot) {
    w43_u32 last = --m_count;
    if (last != slot) {
        m_data[slot] = m_data[last];
    }
}

struct Chain5abf80 {
    Chain5abf80* m_next;
    bool HasTail();
};
DECOMP_OFFSET_ASSERT(Chain5abf80, m_next, 0x00);

bool Chain5abf80::HasTail() {
    Chain5abf80* p = this;
    w43_u32 n = 0;
    if (p) {
        p = p->m_next;
        ++n;
        while (p) {
            p = p->m_next;
        }
    }
    return n != 0;
}

struct Head5a8de0 {
    void* m_head;
    w43_u8 m_pad[0x30];
    w43_u32 m_count;
    void MoveHead(void*);
};
DECOMP_OFFSET_ASSERT(Head5a8de0, m_count, 0x34);

void Head5a8de0::MoveHead(void* out) {
    void* h = m_head;
    ++m_count;
    *(void**)out = h;
    m_head = out;
}

struct Fields5aca80 {
    w43_u32 m_tag;
    w43_u8 m_pad[0x0c];
    w43_u32 m_a;
    w43_u32 m_b;
    void Set(w43_u32, w43_u32);
};
DECOMP_OFFSET_ASSERT(Fields5aca80, m_a, 0x10);
DECOMP_OFFSET_ASSERT(Fields5aca80, m_b, 0x14);
DECOMP_SIZE_ASSERT(Fields5aca80, 0x18);

void Fields5aca80::Set(w43_u32 a, w43_u32 b) {
    m_tag = 0x14;
    m_a = a;
    m_b = b;
}

struct Tagged5acc80 {
    w43_u32 m_vt;
    w43_u16 m_pad;
    w43_u16 m_kind;
    w43_u32 m_mask;
    void Init(w43_u32);
};
DECOMP_OFFSET_ASSERT(Tagged5acc80, m_kind, 0x06);
DECOMP_OFFSET_ASSERT(Tagged5acc80, m_mask, 0x08);

void Tagged5acc80::Init(w43_u32 v) {
    Tagged5acc80* self = this;
    w43_u32 m = ~v;
    w43_u16 k = 1;
    self->m_kind = k;
    self->m_mask = m;
    self->m_vt = (w43_u32)&g_w43_00BF03F4;
}

struct InlineNode5b4f50 {
    w43_u8 m_byte;
};

struct Inline5b4f50 {
    w43_u32 m_link;
    w43_u32 m_count;
    w43_u32 m_tag;
    InlineNode5b4f50 m_inline;
    Inline5b4f50* Init();
};
DECOMP_OFFSET_ASSERT(Inline5b4f50, m_link, 0x00);
DECOMP_OFFSET_ASSERT(Inline5b4f50, m_count, 0x04);
DECOMP_OFFSET_ASSERT(Inline5b4f50, m_tag, 0x08);
DECOMP_OFFSET_ASSERT(Inline5b4f50, m_inline, 0x0c);

Inline5b4f50* Inline5b4f50::Init() {
    Inline5b4f50* self = this;
    InlineNode5b4f50* node = &self->m_inline;
    self->m_link = (w43_u32)node;
    self->m_tag = 0x80000080u;
    self->m_count = 1;
    node->m_byte = 0;
    *(w43_u8*)self->m_link = 0;
    return self;
}

struct Stride5b5d50 {
    w43_u32* m_table;
    w43_u32 Walk(int);
};
DECOMP_OFFSET_ASSERT(Stride5b5d50, m_table, 0x00);

w43_u32 Stride5b5d50::Walk(int n) {
    w43_u32 count = 0;
    if (n > 0) {
        w43_u32* p = m_table;
        do {
            n = (int)p[n * 5 + 1];
            ++count;
        } while (n > 0);
    }
    return count;
}

struct Stride5b71f0 {
    w43_u32 m_a;
    w43_u32 m_b;
    w43_u32 m_pad[1];
    w43_u32 m_c;
    w43_u32 m_pad2[1];
    w43_u32 m_d;
    w43_u32 Calc();
};
DECOMP_OFFSET_ASSERT(Stride5b71f0, m_c, 0x0c);
DECOMP_OFFSET_ASSERT(Stride5b71f0, m_d, 0x14);

w43_u32 Stride5b71f0::Calc() {
    return (m_d - 1 + m_c) * m_a + m_b;
}

struct Offset5bc6a0;
struct Block5bc6a0 {
    w43_u32 m_pad[2];
    w43_u32 m_8;
    w43_u32 m_c;
};
DECOMP_OFFSET_ASSERT(Block5bc6a0, m_8, 0x08);
DECOMP_OFFSET_ASSERT(Block5bc6a0, m_c, 0x0c);

struct Offset5bc6a0 {
    w43_u32 m_pad;
    w43_u32 m_stride;
    w43_u8 m_pad2[0x18];
    w43_u32 m_20;
    w43_u32 m_24;
    void Set(const Block5bc6a0*);
};
DECOMP_OFFSET_ASSERT(Offset5bc6a0, m_stride, 0x04);
DECOMP_OFFSET_ASSERT(Offset5bc6a0, m_20, 0x20);
DECOMP_OFFSET_ASSERT(Offset5bc6a0, m_24, 0x24);

void Offset5bc6a0::Set(const Block5bc6a0* b) {
    m_20 = b->m_8;
    m_24 = b->m_c * m_stride + b->m_8;
}

struct Clear5bd6d0 {
    w43_u8 m_0;
    w43_u8 m_pad[3];
    w43_u32 m_4;
    w43_u8 m_8;
    Clear5bd6d0* Reset();
};
DECOMP_OFFSET_ASSERT(Clear5bd6d0, m_4, 0x04);
DECOMP_OFFSET_ASSERT(Clear5bd6d0, m_8, 0x08);

Clear5bd6d0* Clear5bd6d0::Reset() {
    m_4 = 0;
    m_0 = 0;
    m_8 = 0;
    return this;
}

struct Mask5be1c0 {
    w43_u16 m_0;
    bool Test(w43_u16);
};

bool Mask5be1c0::Test(w43_u16 mask) {
    return (m_0 & mask) != 0;
}

struct Slot5be920 {
    w43_u32 m_pad;
    w43_u32 m_4;
    w43_u32 Addr(w43_u32);
};
DECOMP_OFFSET_ASSERT(Slot5be920, m_4, 0x04);

w43_u32 Slot5be920::Addr(w43_u32 i) {
    return m_4 + i * 8;
}

// ---------------------------------------------------------------------------
// x87 Vec4 / Mat4 arithmetic (no_sse2, /fp:precise)
// ---------------------------------------------------------------------------

struct Vec4B {
    float x, y, z, w;
};
DECOMP_SIZE_ASSERT(Vec4B, 0x10);

struct Vec12 {
    float v0, v1, v2, v3, v4, v5, v6, v7, v8, v9, v10, v11;
    void Add(const Vec12&);                   // 0x005a3f60
    void LerpAdd(const Vec12&, const Vec12&); // 0x005a45d0
    void Sub(const Vec12&, const Vec12&);     // 0x006eeb40
    void Mul(const Vec12&, const Vec4B&);     // 0x006f6960
};
DECOMP_SIZE_ASSERT(Vec12, 0x30);

void Vec12::Add(const Vec12& s) {
    const float* p1 = &v4;
    const float* p2 = &s.v4;
    const float* p3 = &v8;
    const float* p4 = &s.v8;
    v0 += s.v0; v1 += s.v1; v2 += s.v2; v3 += s.v3;
    v4 = *p1 + *p2; v5 += s.v5; v6 += s.v6; v7 += s.v7;
    v8 = *p3 + *p4; v9 += s.v9; v10 += s.v10; v11 += s.v11;
}

void Vec12::Sub(const Vec12& a, const Vec12& b) {
    v0 = a.v0 - b.v0; v1 = a.v1 - b.v1; v2 = a.v2 - b.v2; v3 = a.v3 - b.v3;
    v4 = a.v4 - b.v4; v5 = a.v5 - b.v5; v6 = a.v6 - b.v6; v7 = a.v7 - b.v7;
    v8 = a.v8 - b.v8; v9 = a.v9 - b.v9; v10 = a.v10 - b.v10; v11 = a.v11 - b.v11;
}

void Vec12::Mul(const Vec12& a, const Vec4B& b) {
    v0 = a.v0 * b.x; v1 = a.v1 * b.y; v2 = a.v2 * b.z; v3 = a.v3 * b.w;
    v4 = a.v4 * b.x; v5 = a.v5 * b.y; v6 = a.v6 * b.z; v7 = a.v7 * b.w;
    const float* pa = &a.v8;
    const float* pb = &b.x;
    v8 = *pb * *pa; v9 = a.v9 * b.y; v10 = a.v10 * b.z; v11 = a.v11 * b.w;
}

void Vec12::LerpAdd(const Vec12& a, const Vec12& b) {
    float t = a.v0;
    float k0 = t * b.v0;
    v0 += t;
    v1 += b.v1 * k0;
    v2 += b.v2 * k0;
    v3 += b.v3 * k0;
    t = a.v0;
    float k1 = t * b.v0;
    v4 += t;
    v5 += b.v5 * k1;
    v6 += b.v6 * k1;
    v7 += b.v7 * k1;
    t = a.v0;
    float k2 = t * b.v0;
    v8 += t;
    v9 += b.v9 * k2;
    v10 += b.v10 * k2;
    v11 += b.v11 * k2;
}

struct Vec16 {
    float v[16];
    void CopyTo(Vec16&);                       // 0x005b9f60
    void TransposeTo(Vec16&);                  // 0x005b9da0
    void ScaleBroadcast(const float*, const Vec16&); // 0x005bae60
};
DECOMP_SIZE_ASSERT(Vec16, 0x40);

void Vec16::CopyTo(Vec16& out) {
    float* p = out.v;
    p[0] = v[0];   p[1] = v[1];   p[2] = v[2];   p[3] = v[3];
    p[4] = v[4];   p[5] = v[5];   p[6] = v[6];   p[7] = v[7];
    p[8] = v[8];   p[9] = v[9];   p[10] = v[10]; p[11] = v[11];
    p[12] = v[12]; p[13] = v[13]; p[14] = v[14]; p[15] = v[15];
}

void Vec16::TransposeTo(Vec16& out) {
    float* p = out.v;
    p[0] = v[0];  p[4] = v[1];  p[8] = v[2];  p[12] = v[3];
    p[1] = v[4];  p[5] = v[5];  p[9] = v[6];  p[13] = v[7];
    p[2] = v[8];  p[6] = v[9];  p[10] = v[10]; p[14] = v[11];
    p[3] = v[12]; p[7] = v[13]; p[11] = v[14]; p[15] = v[15];
}

void Vec16::ScaleBroadcast(const float* ap, const Vec16& b) {
    float t = *ap;
    v[0] = b.v[0] * t; v[1] = b.v[1] * t; v[2] = b.v[2] * t; v[3] = b.v[3] * t;
    t = *ap;
    v[4] = b.v[4] * t; v[5] = b.v[5] * t; v[6] = b.v[6] * t; v[7] = b.v[7] * t;
    t = *ap;
    v[8] = b.v[8] * t; v[9] = b.v[9] * t; v[10] = b.v[10] * t; v[11] = b.v[11] * t;
    t = *ap;
    v[12] = b.v[12] * t; v[13] = b.v[13] * t; v[14] = b.v[14] * t; v[15] = b.v[15] * t;
}

} // namespace w43

extern "C" w43_u32 __cdecl w43_5bd6c0(w43_u32 v) {
    g_w43_00CC0CCC = v;
    return v;
}

extern "C" int __cdecl w43_5a36b0(const w43_u8* a, const w43_u8* b) {
    for (;;) {
        w43_u8 c = *a;
        if (c != *b) return (*a < *b) ? -1 : 1;
        if (!c) return 0;
        c = a[1];
        if (c != b[1]) return (c < b[1]) ? -1 : 1;
        a += 2;
        b += 2;
        if (!c) return 0;
    }
}

extern "C" void __cdecl w43_5a3b20(void* dst, int nbytes) {
    int n = nbytes >> 4;
    w43_u32* p = (w43_u32*)dst;
    for (int i = 0; i < n; ++i) {
        p[0] = 0;
        p[1] = 0;
        p[2] = 0;
        p[3] = 0;
        p += 4;
    }
}

extern "C" bool __cdecl w43_5befe0(w43_u32 a, w43_u32 b) {
    if ((a & b) == 0xffffffffu) return false;
    return true;
}

// ---------------------------------------------------------------------------
// Batch B: tagged pointers, small container accessors and x87 member helpers
// ---------------------------------------------------------------------------

extern "C" w43_u32 __cdecl w43_5aa7a0(w43_u32 n) {
    w43_u32 x = n - 1;
    w43_u32 e = (x >> 12) & 0x10;
    x >>= e;
    w43_u32 t = (x >> 5) & 8;
    x >>= t;
    e += t;
    t = (x >> 2) & 4;
    x >>= t;
    e += t;
    t = (x >> 1) & 2;
    x >>= t;
    e += t;
    t = (x >> 1) & 1;
    x >>= t;
    w43_u32 y = e + x;
    return y + t;
}

extern "C" w43_u32 __cdecl w43_7fdcd0(void* p) {
    struct Outer { w43_u8 pad[0x7c]; void* inner; };
    struct Inner { w43_u8 pad[0x20]; w43_u32 m_20; };
    Outer* o = (Outer*)p;
    Inner* in = (Inner*)o->inner;
    return ((w43_u32)(in->m_20 != 2) - 1) & 0x100;
}

extern "C" w43_u32 __cdecl w43_7fe620(void* p) {
    struct Outer { void* m_0; };
    struct Mid { w43_u8 pad[0x3c]; void* m_3c; };
    struct Info { w43_u8 pad[9]; w43_u8 m_9; };
    Outer* o = (Outer*)p;
    Mid* m = (Mid*)o->m_0;
    Info* i = (Info*)m->m_3c;
    w43_u32 k = (w43_u32)i->m_9 - 2;
    return k ? 0x0c : 0x06;
}

extern "C" w43_u32 __cdecl w43_9120c0(void*, void* p) {
    w43_u32* q = (w43_u32*)p;
    return (*q & 0x7ffffffcu) + (w43_u32)q;
}

extern "C" w43_u32 __cdecl w43_9120d0(void*, void* p) {
    w43_u32* q = (w43_u32*)p;
    return (*q & 0x7ffffffcu) + (w43_u32)q + 8;
}

namespace w43 {

struct Tag5aa550 {
    w43_u8 m_pad[4];
    w43_u32 m_4;
    void Set(w43_u32);
};
DECOMP_OFFSET_ASSERT(Tag5aa550, m_4, 0x04);

void Tag5aa550::Set(w43_u32 p) {
    w43_u32* q = (w43_u32*)((w43_u8*)this + p + 4);
    w43_u32 t = p | 3;
    m_4 = t;
    *q |= 1;
}

struct Tag5aa590 {
    w43_u8 m_pad[4];
    w43_u32 m_4;
    void Set(w43_u32);
};
DECOMP_OFFSET_ASSERT(Tag5aa590, m_4, 0x04);

void Tag5aa590::Set(w43_u32 p) {
    w43_u32 t = p | 1;
    m_4 = t;
    *(w43_u32*)((w43_u8*)this + p) = p;
}

struct Chain5abff0 {
    w43_u32 m_pad;
    Chain5abff0* m_4;
    w43_u32 m_c;
    w43_u32 Total();
};
DECOMP_OFFSET_ASSERT(Chain5abff0, m_4, 0x04);
DECOMP_OFFSET_ASSERT(Chain5abff0, m_c, 0x08);

w43_u32 Chain5abff0::Total() {
    w43_u32 sum = m_c;
    Chain5abff0* p = m_4;
    if (p) {
        sum += p->m_c;
        p = p->m_4;
        if (p) {
            sum += p->m_c;
            p = p->m_4;
            if (p) return Total();
        }
    }
    return sum;
}

struct Float5b1fe0 {
    float m_4;
    bool Eq(const Float5b1fe0& o);
};
DECOMP_OFFSET_ASSERT(Float5b1fe0, m_4, 0x00);

bool Float5b1fe0::Eq(const Float5b1fe0& o) {
    return m_4 == o.m_4;
}

struct Slot6fbec0 {
    w43_u8 m_pad[0x200];
    w43_u32 m_200;
    w43_u32 m_204;
    w43_u32 m_208;
    void Set(w43_u32, w43_u32);
};
DECOMP_OFFSET_ASSERT(Slot6fbec0, m_200, 0x200);

void Slot6fbec0::Set(w43_u32 a, w43_u32 b) {
    w43_u32 v = b;
    Slot6fbec0* self = this;
    self->m_200 = a;
    self->m_204 = v;
    self->m_208 = 0xffffffffu;
}

struct Pair6fbf90 {
    w43_u8 m_pad[0x408];
    w43_u32* m_408;
    w43_u32 m_40c;
    w43_u32 m_410;
    void Copy();
};
DECOMP_OFFSET_ASSERT(Pair6fbf90, m_408, 0x408);

void Pair6fbf90::Copy() {
    w43_u32* p = m_408;
    m_40c = p[0];
    m_410 = p[1];
}

struct Flag986d00 {
    w43_u8 m_pad[0x0c];
    float m_c;
    w43_u8 m_10;
    void Reset();
};
DECOMP_OFFSET_ASSERT(Flag986d00, m_c, 0x0c);
DECOMP_OFFSET_ASSERT(Flag986d00, m_10, 0x10);

void Flag986d00::Reset() {
    m_10 = 0;
    m_c = 1.0f;
}

struct Store9106f0 {
    w43_u8 m_pad[8];
    w43_u32 m_8;
    void Set(w43_u32, w43_u32);
};
DECOMP_OFFSET_ASSERT(Store9106f0, m_8, 0x08);

void Store9106f0::Set(w43_u32 v, w43_u32) {
    m_8 = v;
}

// ---------------------------------------------------------------------------
// Batch C: RELOC-pinned vtable / float-constant object initializers
// ---------------------------------------------------------------------------

struct Init7825b0 {
    w43_u32 m_vt;
    w43_u16 m_pad;
    w43_u16 m_flags;
    w43_u8 m_kind;
    float m_c;
    float m_10;
    float m_14;
    float m_18;
    Init7825b0* Init();
};
DECOMP_OFFSET_ASSERT(Init7825b0, m_flags, 0x06);
DECOMP_OFFSET_ASSERT(Init7825b0, m_kind, 0x08);
DECOMP_OFFSET_ASSERT(Init7825b0, m_c, 0x0c);
DECOMP_OFFSET_ASSERT(Init7825b0, m_18, 0x18);

Init7825b0* Init7825b0::Init() {
    m_c = g_w43_00C5765C;
    Init7825b0* self = this;
    self->m_flags = 1;
    self->m_kind = 0;
    self->m_vt = (w43_u32)&g_w43_00C02CF0;
    self->m_10 = g_w43_00C57660;
    self->m_kind = 3;
    self->m_14 = 0.0f;
    self->m_18 = 0.0f;
    return self;
}

// ---------------------------------------------------------------------------
// Batch D: explicit fieldwise struct copies / initializers
// ---------------------------------------------------------------------------

struct Dst6f6790 {
    w43_u32 m[12];
    void Copy(const w43_u32* src);
};
DECOMP_SIZE_ASSERT(Dst6f6790, 0x30);

void Dst6f6790::Copy(const w43_u32* s) {
    w43_u32* d = m;
    d[0] = s[0]; d[1] = s[1]; d[2] = s[2]; d[3] = s[3];
    d[4] = s[0]; d[5] = s[1]; d[6] = s[2]; d[7] = s[3];
    d[8] = s[0]; d[9] = s[1]; d[10] = s[2]; d[11] = s[3];
}

struct Src7abc10 {
    w43_u32 m[12];
};
DECOMP_SIZE_ASSERT(Src7abc10, 0x30);

struct Dst7abc10 {
    w43_u8 m_pad[0x40];
    w43_u32 m[12];
    void Copy(const Src7abc10&);
};
DECOMP_OFFSET_ASSERT(Dst7abc10, m, 0x40);

void Dst7abc10::Copy(const Src7abc10& s) {
    const w43_u32* p = s.m;
    w43_u32* d = (w43_u32*)this;
    d[0x10] = p[0]; d[0x11] = p[1]; d[0x12] = p[2]; d[0x13] = p[3];
    d[0x14] = p[4]; d[0x15] = p[5]; d[0x16] = p[6]; d[0x17] = p[7];
    p += 8;
    d += 0x18;
    d[0] = p[0]; d[1] = p[1]; d[2] = p[2]; d[3] = p[3];
}

struct Src7bf4e0 {
    float m_pad;
    float m_4;
    w43_u32 m_8;
    w43_u32 m_c;
    w43_u32 m_10;
    w43_u32 m_14;
    w43_u32 m_18;
    w43_u32 m_1c;
    w43_u32 m_20;
    w43_u32 m_24;
    w43_u32 m_28;
    w43_u32 m_2c;
    w43_u32 m_30;
    w43_u32 m_34;
    w43_u32 m_38;
    w43_u32 m_3c;
    w43_u32 m_40;
    w43_u32 m_44;
};
DECOMP_OFFSET_ASSERT(Src7bf4e0, m_4, 0x04);
DECOMP_OFFSET_ASSERT(Src7bf4e0, m_10, 0x10);
DECOMP_OFFSET_ASSERT(Src7bf4e0, m_44, 0x44);

struct Dst7bf4e0 {
    w43_u32 m_50[8];
    w43_u8 m_pad[0x70];
    float m_90;
    w43_u32 m_94[4];
    void Copy(const Src7bf4e0&);
};
DECOMP_OFFSET_ASSERT(Dst7bf4e0, m_90, 0x90);
DECOMP_OFFSET_ASSERT(Dst7bf4e0, m_94, 0x94);

void Dst7bf4e0::Copy(const Src7bf4e0& s) {
    w43_u32* q = m_50;
    const w43_u32* p = &s.m_10;
    m_90 = s.m_4;
    q[0] = p[0]; q[1] = p[1]; q[2] = p[2]; q[3] = p[3];
    q += 8;
    q[0] = p[4]; q[1] = p[5]; q[2] = p[6]; q[3] = p[7];
}

struct Dst7b5f30 {
    w43_u8 m_0;
    w43_u8 m_1;
    w43_u8 m_2;
    w43_u8 m_3;
    w43_u16 m_4;
    w43_u16 m_6;
    w43_u8 m_pad8[8];
    w43_u16 m_10;
    w43_u16 m_pad12;
    w43_u32 m_14;
    w43_u32 m_18;
    w43_u32 m_1c;
    w43_u32 m_20;
    void Set(const w43_u16*, const void*, w43_u16, w43_u8);
};
DECOMP_OFFSET_ASSERT(Dst7b5f30, m_4, 0x04);
DECOMP_OFFSET_ASSERT(Dst7b5f30, m_6, 0x06);
DECOMP_OFFSET_ASSERT(Dst7b5f30, m_10, 0x10);
DECOMP_OFFSET_ASSERT(Dst7b5f30, m_20, 0x20);

void Dst7b5f30::Set(const w43_u16* a, const void* b, w43_u16 c, w43_u8 d) {
    w43_u16 v = c;
    w43_u8 k = d;
    Dst7b5f30* self = this;
    self->m_0 = k;
    self->m_1 = 0;
    self->m_2 = 2;
    self->m_4 = v;
    self->m_6 = 0xffff;
    self->m_10 = a[0];
    self->m_14 = a[2];
    self->m_18 = a[3];
    self->m_1c = a[4];
    const w43_u32* p = (const w43_u32*)b;
    self->m_20 = p[0x1e];
}

struct Dst787cf0 {
    w43_u32 m_0;
    w43_u8 m_pad[8];
    w43_u32 m_c;
    w43_u8 m_pad2[0x400];
    w43_u32 m_410;
    void Set(w43_u32, w43_u32, w43_u32, w43_u32);
};
DECOMP_OFFSET_ASSERT(Dst787cf0, m_c, 0x0c);
DECOMP_OFFSET_ASSERT(Dst787cf0, m_410, 0x410);

void Dst787cf0::Set(w43_u32 a, w43_u32 b, w43_u32 c, w43_u32 d) {
    w43_u32 v1 = c;
    w43_u32 v2 = d;
    w43_u32 v0 = b;
    Dst787cf0* self = this;
    self->m_0 = v0;
    self->m_c = v1;
    self->m_410 = v2;
}

struct Dst789a70 {
    w43_u32 m_pad[3];
    const w43_u8* m_c;
    w43_u32 m_pad2[6];
    void* m_28;
    w43_u32 Lookup(w43_u32);
};
DECOMP_OFFSET_ASSERT(Dst789a70, m_c, 0x0c);
DECOMP_OFFSET_ASSERT(Dst789a70, m_28, 0x28);

w43_u32 Dst789a70::Lookup(w43_u32 i) {
    w43_u8 v = m_c[i];
    if (v == 0xff) return 0;
    const w43_u8* t = (const w43_u8*)m_28;
    w43_u32 n = t[10];
    return 0x30 + (((n * (w43_u32)v) << 5) + t[6] * (w43_u32)v) + ((w43_u16*)t)[3];
}

struct Dst8e3be0 {
    w43_u32 m_0;
    w43_u32 m_4;
    w43_u32 m_8;
    w43_u32 m_c;
    bool Eq(w43_u32);
};

bool Dst8e3be0::Eq(w43_u32 mask) {
    w43_u32 k = mask | 0xffffffffu;
    if (m_8 == k) {
        if (m_0 == 0 && m_c != k) {
            if (m_4 != 0) return false;
            return true;
        }
    }
    if (m_c == k) {
        if (m_0 == 0) return false;
        if (m_4 == 0) return false;
        return true;
    }
    if (m_0 == 0) return false;
    return true;
}

// ---------------------------------------------------------------------------
// Batch C2: RELOC-pinned vtable / constant initializers (integer fields)
// ---------------------------------------------------------------------------

struct Dot5fbc0 {
    void Compute(const W43Vec4& a, const W43Vec4& b, W43Vec4& out);
};

void Dot5fbc0::Compute(const W43Vec4& a, const W43Vec4& b, W43Vec4& out) {
    double d = (double)(a.x * b.x) + (double)(a.y * b.y) + g_w43_00C56D58;
    float s = (float)d;
    out.x = s + a.z * b.z;
}

struct Init6eced0 {
    w43_u32 m_vt;
    w43_u16 m_pad;
    w43_u16 m_flags;
    w43_u32 m_8;
    w43_u32 m_c;
    w43_u32 m_10;
    w43_u32 m_14;
    w43_u32 m_18;
    w43_u32 m_1c;
    void Init();
};
DECOMP_OFFSET_ASSERT(Init6eced0, m_flags, 0x06);
DECOMP_OFFSET_ASSERT(Init6eced0, m_8, 0x08);
DECOMP_OFFSET_ASSERT(Init6eced0, m_1c, 0x1c);

void Init6eced0::Init() {
    Init6eced0* self = this;
    self->m_flags = 1;
    self->m_vt = (w43_u32)&g_w43_00BF81AC;
    w43_u32 z = 0;
    w43_u32 hi = 0x80000000u;
    self->m_8 = z;
    self->m_c = z;
    self->m_10 = hi;
    self->m_14 = z;
    self->m_18 = z;
    self->m_1c = hi;
}

struct Init973270 {
    w43_u32 m_vt;
    w43_u16 m_pad;
    w43_u16 m_flags;
    w43_u32 m_8;
    void Init();
};
DECOMP_OFFSET_ASSERT(Init973270, m_flags, 0x06);
DECOMP_OFFSET_ASSERT(Init973270, m_8, 0x08);

void Init973270::Init() {
    Init973270* self = this;
    self->m_flags = 1;
    self->m_8 = (w43_u32)&g_w43_00BFDB80;
    self->m_vt = (w43_u32)&g_w43_00C1F668;
    self->m_8 = (w43_u32)&g_w43_00C1F658;
}

struct Init79a700 {
    w43_u32 m_vt;
    w43_u16 m_pad;
    w43_u16 m_flags;
    w43_u32 m_8;
    w43_u32 m_c;
    void Init(w43_u32);
};
DECOMP_OFFSET_ASSERT(Init79a700, m_8, 0x08);
DECOMP_OFFSET_ASSERT(Init79a700, m_c, 0x0c);

void Init79a700::Init(w43_u32 a) {
    w43_u32 v = a;
    Init79a700* self = this;
    self->m_flags = 1;
    self->m_8 = (w43_u32)&g_w43_00BFDB80;
    self->m_vt = (w43_u32)&g_w43_00C058D0;
    self->m_8 = (w43_u32)&g_w43_00C058C0;
    self->m_c = v;
}

struct Init985260 {
    w43_u32 m_vt;
    float m_4;
    w43_u32 m_8;
    w43_u32 m_c;
    w43_u32 m_10;
    void Init(w43_u32, w43_u32);
};
DECOMP_OFFSET_ASSERT(Init985260, m_4, 0x04);
DECOMP_OFFSET_ASSERT(Init985260, m_10, 0x10);

void Init985260::Init(w43_u32 a, w43_u32 b) {
    Init985260* self = this;
    self->m_4 = g_w43_00C56DC8;
    self->m_vt = (w43_u32)&g_w43_00C1F88C;
    self->m_8 = a;
    self->m_c = b;
    self->m_10 = 0;
}

} // namespace w43

// ---------------------------------------------------------------------------
// Batch E: small integer, switch and swizzle helpers
// ---------------------------------------------------------------------------

extern "C" float __cdecl w43_5c21d0(int type, const void* p) {
    switch (type) {
    case 11:
        return *(const float*)p;
    case 32: {
        w43_u32 u = (w43_u32)(*(const short*)p) << 16;
        return *(const float*)&u;
    }
    default:
        return 0.0f;
    }
}

extern "C" void __cdecl w43_5c2830(const void* src, int kind, void* dst) {
    const w43_u32* s = (const w43_u32*)src;
    w43_u32* d = (w43_u32*)dst;
    switch (kind) {
    case 20:
        d[0] = s[0];
        break;
    case 28:
        d[0] = s[0];
        d[1] = s[1];
        break;
    default:
        d[0] = s[0];
        d[1] = s[1];
        break;
    }
}

struct Dot8162c0 {
    W43Vec4 m_v;
    W43Vec4* m_10;
    float Dot(const W43Vec4&);
};
DECOMP_OFFSET_ASSERT(Dot8162c0, m_10, 0x10);

__declspec(align(16)) struct AlignVec {
    float v[4];
};

float Dot8162c0::Dot(const W43Vec4& a) {
    AlignVec d;
    const W43Vec4& b = *m_10;
    d.v[0] = a.x - b.x;
    d.v[1] = a.y - b.y;
    d.v[2] = a.z - b.z;
    float s = (float)((double)(m_v.x * d.v[0]) + g_w43_00C56D58);
    s = (float)((double)s + (double)(m_v.y * d.v[1]));
    s = (float)((double)s + (double)(m_v.z * d.v[2]));
    return s;
}

extern "C" void __cdecl w43_6f6140(W43Vec4& d, const float* bp, const W43Vec4& c) {
    float s = *bp;
    d.x += s * c.x;
    d.y += s * c.y;
    d.z += s * c.z;
    d.w += s * c.w;
}

extern "C" void __cdecl w43_9121c0(const w43_u16* s, W43Vec4* d0, W43Vec4* d1) {
    d0->x = (float)s[2];
    d0->y = (float)s[4];
    d0->z = (float)s[0];
    d0->w = 0.0f;
    d1->x = (float)s[10];
    d1->y = (float)s[12];
    d1->z = (float)s[8];
    d1->w = 0.0f;
}

extern "C" void __cdecl w43_6f6360(w43::Vec12& d, const w43::Vec12& a, const w43::Vec4B& b) {
    d.v0 = a.v0 * b.x; d.v1 = a.v1 * b.y; d.v2 = a.v2 * b.z; d.v3 = a.v3 * b.w;
    d.v4 = a.v4 * b.x; d.v5 = a.v5 * b.y; d.v6 = a.v6 * b.z; d.v7 = a.v7 * b.w;
    d.v8 = a.v8 * b.x; d.v9 = a.v9 * b.y; d.v10 = a.v10 * b.z; d.v11 = a.v11 * b.w;
}

extern "C" void __cdecl w43_7f7410(void* p) {
    w43_u8* q = (w43_u8*)p;
    w43_u8 a = q[7], b = q[4]; q[4] = a; q[7] = b;
    a = q[6]; b = q[5]; q[5] = a; q[6] = b;
    a = q[11]; b = q[8]; q[8] = a; q[11] = b;
    a = q[10]; b = q[9]; q[9] = a; q[10] = b;
}

namespace w43 {

struct Record5d2700 {
    w43_u32 m_key;
    w43_u32 m_val;
};
DECOMP_OFFSET_ASSERT(Record5d2700, m_key, 0x00);
DECOMP_OFFSET_ASSERT(Record5d2700, m_val, 0x04);
DECOMP_SIZE_ASSERT(Record5d2700, 0x08);

struct Search5d2700 {
    w43_u8 m_pad[0x80];
    const Record5d2700* m_items;
    int m_count;
    void* Find(w43_u32);
};
DECOMP_OFFSET_ASSERT(Search5d2700, m_items, 0x80);
DECOMP_OFFSET_ASSERT(Search5d2700, m_count, 0x84);

void* Search5d2700::Find(w43_u32 key) {
    for (int i = m_count - 1; i >= 0; --i) {
        const Record5d2700& item = m_items[i];
        if (item.m_key == key)
            return reinterpret_cast<void*>(item.m_val);
    }
    return reinterpret_cast<void*>(-1);
}

struct Xor65f770 {
    w43_u32* m_table;
    void* m_pad;
    void Toggle(w43_u16, w43_u32, w43_u16);
};
DECOMP_OFFSET_ASSERT(Xor65f770, m_table, 0x00);

void Xor65f770::Toggle(w43_u16 i, w43_u32, w43_u16 v) {
    w43_u32* p = &m_table[i * 2 + 1];
    w43_u32 x = v ^ *p;
    x &= 0x1fffffu;
    *p = x ^ *p;
}

struct Swizzle85b3f0 {
    float x, y, z, w;
    void Set(const float*);
};
DECOMP_SIZE_ASSERT(Swizzle85b3f0, 0x10);

void Swizzle85b3f0::Set(const float* s) {
    // Read every input before writing, even if the source aliases this vector.
    float fx = s[2];
    float fy = s[1];
    float fz = s[2];
    float fw = s[2];
    x = fx;
    y = fy;
    z = fz;
    w = fw;
}

} // namespace w43

