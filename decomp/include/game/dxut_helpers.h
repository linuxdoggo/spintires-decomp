#pragma once

#include "game/dxut_controls_ext.h"

#define LUA_TBOOLEAN 1
#define LUA_TSTRING  4
#define LUA_TNONE    (-1)

#define LUA_BITS_PER_BYTE 8
#define MAXBITS           26
#define BITRK             (1 << 8)

#define S_OK                         ((HRESULT)0x00000000L)
#define E_INVALIDARG                 ((HRESULT)0x80070057L)
#define STRSAFE_E_INSUFFICIENT_BUFFER ((HRESULT)0x8007007AL)

// ---- Lua 5.1 minimal structs (verified against Game.dll 0x100d3c30..0x100d688c) ----

struct LuaGCObjectHeader {
    LuaGCObjectHeader* next; // +0x00
    u8 tt;                   // +0x04
    u8 marked;               // +0x05
};

DECOMP_OFFSET_ASSERT(LuaGCObjectHeader, marked, 0x05);

struct LuaTValue {
    union {
        LuaGCObjectHeader* gc;
        void* p;
        double n;
    } value; // +0x00..+0x07
    int tt;  // +0x08
    u32 pad; // +0x0C
};

DECOMP_OFFSET_ASSERT(LuaTValue, tt, 0x08);
DECOMP_SIZE_ASSERT(LuaTValue, 0x10);

struct LuaNode {
    LuaTValue i_val; // +0x00..+0x0F
    union {
        LuaTValue tvk;
        struct {
            LuaGCObjectHeader* gc;
            u32 pad;
            int tt;
            LuaNode* next;
        } nk;
    } i_key; // +0x10..+0x1F
};

DECOMP_OFFSET_ASSERT(LuaNode, i_key, 0x10);
DECOMP_SIZE_ASSERT(LuaNode, 0x20);

struct LuaTable {
    LuaGCObjectHeader* next;   // +0x00
    u8 tt;                     // +0x04
    u8 marked;                 // +0x05 (0x100d4a41)
    u8 flags;                  // +0x06
    u8 lsizenode;              // +0x07 (0x100d4a8e)
    LuaTable* metatable;       // +0x08
    LuaTValue* array;          // +0x0C (0x100d4a53, 0x100d67c5)
    LuaNode* node;             // +0x10 (0x100d4aa1)
    LuaNode* lastfree;         // +0x14
    LuaGCObjectHeader* gclist; // +0x18
    int sizearray;             // +0x1C (0x100d4a45, 0x100d67ab)
};

DECOMP_OFFSET_ASSERT(LuaTable, lsizenode, 0x07);
DECOMP_OFFSET_ASSERT(LuaTable, array, 0x0C);
DECOMP_OFFSET_ASSERT(LuaTable, node, 0x10);
DECOMP_OFFSET_ASSERT(LuaTable, sizearray, 0x1C);
DECOMP_SIZE_ASSERT(LuaTable, 0x20);

struct LuaRange {
    const LuaTValue* begin; // +0x00 (0x100d3c30)
    const LuaTValue* cur;   // +0x04
    const LuaTValue* end;   // +0x08 (0x100d3c32)
};

DECOMP_OFFSET_ASSERT(LuaRange, end, 0x08);
DECOMP_SIZE_ASSERT(LuaRange, 0x0C);

struct LuaProto {
    u8 m_pad00[0x28]; // +0x00..+0x27
    int sizek;        // +0x28 (0x100d3cb3)
    u8 m_pad2C[0x1F]; // +0x2C..+0x4A
    u8 maxstacksize;  // +0x4B (0x100d3cbb, 0x100d3cce)
};

DECOMP_OFFSET_ASSERT(LuaProto, sizek, 0x28);
DECOMP_OFFSET_ASSERT(LuaProto, maxstacksize, 0x4B);

struct LuaSlot {
    u32 m_ret; // +0x00 (0x100d5cdd)
    u32 m_val; // +0x04 (0x100d5cc6, 0x100d5cd6)
};

DECOMP_SIZE_ASSERT(LuaSlot, 0x08);

struct LuaBufSlice {
    int count() const; // 0x100d6010

    u8 m_pad00[0x08];       // +0x00..+0x07
    const LuaTValue* m_end; // +0x08 (0x100d6010)
    const LuaTValue* m_beg; // +0x0C (0x100d6013)
};

DECOMP_OFFSET_ASSERT(LuaBufSlice, m_end, 0x08);
DECOMP_OFFSET_ASSERT(LuaBufSlice, m_beg, 0x0C);

struct LuaNodeIter {
    LuaNode* prevNonNil(); // 0x100d65c0

    u8 m_pad00[0x10]; // +0x00..+0x0F
    LuaNode* m_begin; // +0x10 (0x100d65c8)
    LuaNode* m_cur;   // +0x14 (0x100d65c0, 0x100d65d0)
};

DECOMP_OFFSET_ASSERT(LuaNodeIter, m_begin, 0x10);
DECOMP_OFFSET_ASSERT(LuaNodeIter, m_cur, 0x14);

// ---- DXUT helper structs (verified against Game.dll 0x100d7310..0x100dc4f3) ----

struct DxutSortKey {
    u32 m_a; // +0x00 (0x100d7319)
    u32 m_b; // +0x04 (0x100d7332)
    u32 m_c; // +0x08 (0x100d734a)
    s32 m_d; // +0x0C (0x100d733e)
};

DECOMP_OFFSET_ASSERT(DxutSortKey, m_c, 0x08);
DECOMP_OFFSET_ASSERT(DxutSortKey, m_d, 0x0C);
DECOMP_SIZE_ASSERT(DxutSortKey, 0x10);

struct DxutResourceEntry {
    int m_type;   // +0x00 (0x100da365)
    int m_status; // +0x04 (0x100da36a)
    u8 m_data[4]; // +0x08 (0x100da37c)
};

DECOMP_OFFSET_ASSERT(DxutResourceEntry, m_data, 0x08);

struct DxutResourceListSlice {
    void* findFirstType1(); // 0x100da350

    u8 m_pad00[0xA0];             // +0x00..+0x9F
    DxutResourceEntry** m_pItems; // +0xA0 (0x100da35d)
    int m_nCount;                 // +0xA4 (0x100da351)
};

DECOMP_OFFSET_ASSERT(DxutResourceListSlice, m_pItems, 0xA0);
DECOMP_OFFSET_ASSERT(DxutResourceListSlice, m_nCount, 0xA4);

struct DxutChildDialogSlice {
    u8 m_pad00;            // +0x00
    bool m_bKeyboardInput; // +0x01 (0x100dc258)
};

DECOMP_OFFSET_ASSERT(DxutChildDialogSlice, m_bKeyboardInput, 0x01);

struct DxutDialogListSlice {
    void enableAllKeyboard(); // 0x100dc240

    u8 m_pad00[0x08];                // +0x00..+0x07
    DxutChildDialogSlice** m_pItems; // +0x08 (0x100dc250)
    int m_nCount;                    // +0x0C (0x100dc242)
};

DECOMP_OFFSET_ASSERT(DxutDialogListSlice, m_pItems, 0x08);
DECOMP_OFFSET_ASSERT(DxutDialogListSlice, m_nCount, 0x0C);

// ---- Additional Lua 5.1 structs (verified against Game.dll 0x100d0800..0x100d1826) ----

struct LuaCallInfo {
    LuaTValue* base; // +0x00 (0x100d09d4)
    LuaTValue* func; // +0x04 (0x100d09e5)
    LuaTValue* top;  // +0x08 (0x100d09c0)
    u32 pad0C[3];    // +0x0C..+0x17
};

DECOMP_OFFSET_ASSERT(LuaCallInfo, top, 0x08);
DECOMP_SIZE_ASSERT(LuaCallInfo, 0x18);

struct LuaUpVal {
    LuaUpVal* next; // +0x00 (0x100d09b1, 0x100d17c0)
    u8 tt;          // +0x04 (0x100d17d3)
    u8 marked;      // +0x05 (0x100d17e3, 0x100d1809)
    u8 pad06[2];    // +0x06..+0x07
    LuaTValue* v;   // +0x08 (0x100d09a0, 0x100d17b7)
    u32 pad0C;      // +0x0C
    union {
        struct {
            LuaUpVal* prev; // +0x10 (0x100d17ef, 0x100d17fb)
            LuaUpVal* next; // +0x14 (0x100d17f8)
        } l;
        LuaTValue value;
    } u; // +0x10..+0x1F
};

DECOMP_OFFSET_ASSERT(LuaUpVal, v, 0x08);
DECOMP_OFFSET_ASSERT(LuaUpVal, u, 0x10);
DECOMP_SIZE_ASSERT(LuaUpVal, 0x20);

struct LuaTString {
    LuaTString* next; // +0x00 (0x100d08a4)
    u8 tt;            // +0x04
    u8 marked;        // +0x05 (0x100d08c8, 0x100d08e0)
    u8 reserved;      // +0x06
    u8 pad07;         // +0x07
    u32 hash;         // +0x08
    size_t len;       // +0x0C (0x100d0856)
};

DECOMP_OFFSET_ASSERT(LuaTString, len, 0x0C);
DECOMP_SIZE_ASSERT(LuaTString, 0x10);

struct LuaStringTable {
    LuaTString** hash; // +0x00 (0x100d084a)
    u32 nuse;          // +0x04
    int size;          // +0x08 (0x100d0847)
};

DECOMP_OFFSET_ASSERT(LuaStringTable, size, 0x08);
DECOMP_SIZE_ASSERT(LuaStringTable, 0x0C);

struct LuaGlobalState {
    LuaStringTable strt; // +0x00..+0x0B (0x100d0844)
    u8 pad0C[0x08];      // +0x0C..+0x13
    u8 currentwhite;     // +0x14 (0x100d08cb, 0x100d17d7)
    u8 pad15[0x63];      // +0x15..+0x77
    LuaUpVal uvhead;     // +0x78..+0x97 (0x100d17ec, 0x100d17f2)
};

DECOMP_OFFSET_ASSERT(LuaGlobalState, currentwhite, 0x14);
DECOMP_OFFSET_ASSERT(LuaGlobalState, uvhead, 0x78);

struct LuaState {
    u8 pad00[0x08];      // +0x00..+0x07
    LuaTValue* top;      // +0x08 (0x100d0980)
    LuaTValue* base;     // +0x0C (0x100d09fb)
    LuaGlobalState* l_G; // +0x10 (0x100d0844, 0x100d17b0)
    LuaCallInfo* ci;     // +0x14 (0x100d09ba)
    u8 pad18[0x08];      // +0x18..+0x1F
    LuaTValue* stack;    // +0x20 (0x100d098b)
    u8 pad24[0x04];      // +0x24..+0x27
    LuaCallInfo* base_ci;// +0x28 (0x100d09b7)
    u8 pad2C[0x3C];      // +0x2C..+0x67
    LuaUpVal* openupval; // +0x68 (0x100d0992, 0x100d17a3)
};

DECOMP_OFFSET_ASSERT(LuaState, top, 0x08);
DECOMP_OFFSET_ASSERT(LuaState, base, 0x0C);
DECOMP_OFFSET_ASSERT(LuaState, l_G, 0x10);
DECOMP_OFFSET_ASSERT(LuaState, ci, 0x14);
DECOMP_OFFSET_ASSERT(LuaState, stack, 0x20);
DECOMP_OFFSET_ASSERT(LuaState, base_ci, 0x28);
DECOMP_OFFSET_ASSERT(LuaState, openupval, 0x68);

// ---- Additional DXUT helper structs (verified against Game.dll 0x100d9770..0x100dc135) ----

struct DxutTimerSlice {
    u8 m_pad00[0x08];       // +0x00..+0x07
    long long m_llTicksPerSec; // +0x08 (0x100d978e)
};

DECOMP_OFFSET_ASSERT(DxutTimerSlice, m_llTicksPerSec, 0x08);

struct DxutElemColor {
    u32 m_a;       // +0x00 (0x100dab89)
    u32 m_b;       // +0x04 (0x100dab97)
    u32 m_dwColor; // +0x08 (0x100dabc9)
    u32 m_c;       // +0x0C (0x100dab8b)
    u32 m_d;       // +0x10 (0x100dab8e)
    u32 m_e;       // +0x14 (0x100dab91)
    float m_fR;    // +0x18 (0x100dabe0)
    float m_fG;    // +0x1C (0x100dabe5)
    float m_fB;    // +0x20 (0x100dabee)
    float m_fA;    // +0x24 (0x100dabfa)
};

DECOMP_OFFSET_ASSERT(DxutElemColor, m_fR, 0x18);
DECOMP_OFFSET_ASSERT(DxutElemColor, m_fA, 0x24);
DECOMP_SIZE_ASSERT(DxutElemColor, 0x28);

struct DxutListBoxSortSlice {
    u8 m_pad00[0x140]; // +0x00..+0x13F
    void** m_pItems;   // +0x140 (0x100db242)
    int m_nCount;      // +0x144 (0x100db234)
};

DECOMP_OFFSET_ASSERT(DxutListBoxSortSlice, m_pItems, 0x140);
DECOMP_OFFSET_ASSERT(DxutListBoxSortSlice, m_nCount, 0x144);

typedef void (__stdcall* DxutEventCallback)(UINT nEvent, int nControlID, CDXUTControl* pControl, void* pUserContext);

struct DxutDialogEventSlice {
    bool m_bNonUserEvents;          // +0x00 (0x100dc120)
    u8 m_pad01[0x6F];               // +0x01..+0x6F
    DxutEventCallback m_pCallback;  // +0x70 (0x100dc113)
    void* m_pCallbackUserContext;   // +0x74 (0x100dc125)
};

DECOMP_OFFSET_ASSERT(DxutDialogEventSlice, m_pCallback, 0x70);
DECOMP_OFFSET_ASSERT(DxutDialogEventSlice, m_pCallbackUserContext, 0x74);
