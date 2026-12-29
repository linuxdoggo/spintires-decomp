#include "game/dxut_helpers.h"

// ---- Lua 5.1 / runtime non-vtable leaf helpers (0x100d3c30..0x100d7358) ----

// FUNCTION: Game.dll 0x100d3c30 ?lua_range_contains@@YIHPBULuaRange@@PBX@Z size=36
int __fastcall lua_range_contains(const LuaRange* range, const void* target) {
    const LuaTValue* p = range->begin;
    const LuaTValue* end = range->end;
    while (p < end) {
        if (target == p) {
            return 1;
        }
        ++p;
    }
    return 0;
}

// FUNCTION: Game.dll 0x100d3c90 ?lua_check_reg@@YIHHPBULuaProto@@H@Z size=85
int __fastcall lua_check_reg(int arg, const LuaProto* proto, int mode) {
    switch (mode) {
    case 0:
        return arg == 0;
    case 2:
        return arg < proto->maxstacksize;
    case 3:
        if (arg & BITRK) {
            return (arg & ~BITRK) < proto->sizek;
        }
        return arg < proto->maxstacksize;
    default:
        return 1;
    }
}

// Lua 5.1 iscleared() helper (lgc.c) inlined into lua_cleartable.
static inline int lua_iscleared(const LuaTValue* o, int iskey) {
    if (o->tt < LUA_TSTRING) {
        return 0;
    }
    if (o->tt == LUA_TSTRING) {
        o->value.gc->marked &= (u8)~0x03;
        return 0;
    }
    u8 m = o->value.gc->marked;
    if ((m & 0x03) != 0 || (o->tt == 7 && !iskey && (m & 0x08) != 0)) {
        return 1;
    }
    return 0;
}

// FUNCTION: Game.dll 0x100d4a30 ?lua_cleartable@@YAXPAULuaTable@@@Z size=231
void __cdecl lua_cleartable(LuaTable* t) {
    while (t != 0) {
        int i = t->sizearray;
        if ((t->marked & 0x10) != 0) {
            while (i != 0) {
                LuaTValue* o = &t->array[--i];
                if (lua_iscleared(o, 0)) {
                    o->tt = 0;
                }
            }
        }
        int n = 1 << t->lsizenode;
        while (n != 0) {
            LuaNode* node = &t->node[--n];
            if (node->i_val.tt != 0 && (lua_iscleared(&node->i_key.tvk, 1) || lua_iscleared(&node->i_val, 0))) {
                node->i_val.tt = 0;
                if (node->i_key.nk.tt >= LUA_TSTRING) {
                    node->i_key.nk.tt = 11;
                }
            }
        }
        t = reinterpret_cast<LuaTable*>(t->gclist);
    }
}

// FUNCTION: Game.dll 0x100d5920 ?luaO_int2fb@@YIHI@Z size=37
int __fastcall luaO_int2fb(unsigned int x) {
    int e = 0;
    while (x >= 16) {
        x = (x + 1) >> 1;
        ++e;
    }
    if (x < 8) {
        return (int)x;
    }
    return ((e + 1) << 3) | (int)(x - 8);
}

// FUNCTION: Game.dll 0x100d5cc0 ?lua_slot_take_value@@YAIHPAULuaSlot@@PAI@Z size=33
unsigned int __cdecl lua_slot_take_value(int unused, LuaSlot* slot, unsigned int* out) {
    (void)unused;
    unsigned int val = slot->m_val;
    if (val == 0) {
        return 0;
    }
    *out = val;
    slot->m_val = 0;
    return slot->m_ret;
}

// FUNCTION: Game.dll 0x100d6010 ?count@LuaBufSlice@@QBEHXZ size=10
int LuaBufSlice::count() const {
    return (int)(m_end - m_beg);
}

// FUNCTION: Game.dll 0x100d65c0 ?prevNonNil@LuaNodeIter@@QAEPAULuaNode@@XZ size=39
LuaNode* LuaNodeIter::prevNonNil() {
    while (m_cur > m_begin) {
        --m_cur;
        if (m_cur->i_key.nk.tt == 0) {
            return m_cur;
        }
    }
    --m_cur;
    return 0;
}

// FUNCTION: Game.dll 0x100d6790 ?lua_numusearray@@YAHPBULuaTable@@PAH@Z size=121
int __cdecl lua_numusearray(const LuaTable* t, int* nums) {
    int lg;
    int ttlg;
    int ause = 0;
    int i = 1;
    for (lg = 0, ttlg = 1; lg <= MAXBITS; lg++, ttlg *= 2) {
        int lc = 0;
        int lim = ttlg;
        if (lim > t->sizearray) {
            lim = t->sizearray;
            if (i > lim) {
                break;
            }
        }
        for (; i <= lim; i++) {
            if (t->array[i - 1].tt != 0) {
                lc++;
            }
        }
        ause += lc;
        nums[lg] += lc;
    }
    return ause;
}

// FUNCTION: Game.dll 0x100d6810 ?lua_computesizes@@YAHPAH0@Z size=125
int __cdecl lua_computesizes(int* nums, int* narray) {
    int i;
    int twotoi;
    int a = 0;
    int na = 0;
    int n = 0;
    for (i = 0, twotoi = 1; twotoi / 2 < *narray; i++, twotoi *= 2) {
        if (nums[i] > 0) {
            a += nums[i];
            if (a > twotoi / 2) {
                n = twotoi;
                na = a;
            }
        }
        if (a == *narray) {
            break;
        }
    }
    *narray = n;
    return na;
}

// FUNCTION: Game.dll 0x100d7310 ?dxut_compare_sort_keys@@YAHPBUDxutSortKey@@0@Z size=73
int __cdecl dxut_compare_sort_keys(const DxutSortKey* a, const DxutSortKey* b) {
    if (a->m_a > b->m_a) return 1;
    if (a->m_a < b->m_a) return -1;
    if (a->m_b > b->m_b) return 1;
    if (a->m_b < b->m_b) return -1;
    if (a->m_d > b->m_d) return 1;
    if (a->m_d < b->m_d) return -1;
    if (a->m_c > b->m_c) return 1;
    if (a->m_c < b->m_c) return -1;
    return 0;
}

// ---- DXUT non-vtable leaf helpers (0x100da350..0x100dc4f3) ----

// FUNCTION: Game.dll 0x100da350 ?findFirstType1@DxutResourceListSlice@@QAEPAXXZ size=49
void* DxutResourceListSlice::findFirstType1() {
    for (int i = 0; i < m_nCount; ++i) {
        DxutResourceEntry* pEntry = m_pItems[i];
        if (pEntry->m_type == 1 && pEntry->m_status == 0) {
            return pEntry->m_data;
        }
    }
    return 0;
}

// FUNCTION: Game.dll 0x100da7f0 ?dxut_str_copy_n_worker_w@@YIJIPA_WPB_WI@Z size=87
HRESULT __fastcall dxut_str_copy_n_worker_w(size_t cchDest, wchar_t* pszDest, const wchar_t* pszSrc, size_t cchToCopy) {
    HRESULT hr = S_OK;
    const wchar_t* src = pszSrc;
    size_t n = cchToCopy;
    while (cchDest && n && (*src != 0)) {
        *pszDest++ = *src++;
        --cchDest;
        --n;
    }
    if (cchDest == 0) {
        --pszDest;
        hr = STRSAFE_E_INSUFFICIENT_BUFFER;
    }
    *pszDest = 0;
    return hr;
}

// FUNCTION: Game.dll 0x100da850 ?dxut_str_length_worker_w@@YIJPB_WI@Z size=35
HRESULT __fastcall dxut_str_length_worker_w(const wchar_t* psz, size_t cchMax) {
    HRESULT hr = S_OK;
    while (cchMax != 0 && *psz != 0) {
        ++psz;
        --cchMax;
    }
    if (cchMax == 0) {
        hr = E_INVALIDARG;
    }
    return hr;
}

// FUNCTION: Game.dll 0x100db370 ?cap@CDXUTScrollBar@@QAEXXZ size=55
void CDXUTScrollBar::cap() {
    if (m_nPosition < 0 || m_nEnd <= m_nPageSize) {
        m_nPosition = 0;
    } else if (m_nPosition + m_nPageSize > m_nEnd) {
        m_nPosition = m_nEnd - m_nPageSize;
    }
}

// FUNCTION: Game.dll 0x100db6d0 ?dxut_control_set_text_format@@YIXPAVCDXUTControl@@K@Z size=25
void __fastcall dxut_control_set_text_format(CDXUTControl* pCtrl, DWORD dwFormat) {
    for (u32 i = 0; i < pCtrl->m_Elements.m_nSize; ++i) {
        pCtrl->m_Elements.m_pData[i]->dwTextFormat = dwFormat;
    }
}

// FUNCTION: Game.dll 0x100db8f0 ?dxut_control_set_element_font@@YIXPAVCDXUTControl@@I@Z size=25
void __fastcall dxut_control_set_element_font(CDXUTControl* pCtrl, UINT iFont) {
    for (u32 i = 0; i < pCtrl->m_Elements.m_nSize; ++i) {
        pCtrl->m_Elements.m_pData[i]->iFont = iFont;
    }
}

// FUNCTION: Game.dll 0x100dc240 ?enableAllKeyboard@DxutDialogListSlice@@QAEXXZ size=34
void DxutDialogListSlice::enableAllKeyboard() {
    for (int i = 0; i < m_nCount; ++i) {
        m_pItems[i]->m_bKeyboardInput = true;
    }
}

// FUNCTION: Game.dll 0x100dc4e0 ?dxut_validate_cch@@YIJI@Z size=20
HRESULT __fastcall dxut_validate_cch(size_t cchMax) {
    HRESULT hr = S_OK;
    if (cchMax == 0 || cchMax > 0x7FFFFFFF) {
        hr = E_INVALIDARG;
    }
    return hr;
}

// ---- Additional Lua 5.1 & DXUT helpers (0x100d0800..0x100dc135) ----

extern "C" {
LuaTString* __cdecl lua_newlstr(LuaState* L, const char* str, size_t l, u32 h); // 0x100d0750
void* __cdecl luaM_realloc_(LuaState* L, void* block, size_t osize, size_t nsize); // 0x100eab40
__declspec(dllimport) void __cdecl qsort(void* base, size_t num, size_t width, int (__cdecl* compare)(const void*, const void*));
__declspec(dllimport) int __stdcall QueryPerformanceCounter(long long* lpPerformanceCount);
}

// Lua 5.1 string comparison helper (lstring.c)
static inline int lua_memcmp(const void* a, const void* b, size_t n) {
    const unsigned char* pa = (const unsigned char*)a;
    const unsigned char* pb = (const unsigned char*)b;
    while (n >= 4) {
        if (*(const u32*)pa != *(const u32*)pb) {
            return 1;
        }
        pa += 4;
        pb += 4;
        n -= 4;
    }
    if (n == 0) return 0;
    if (pa[0] != pb[0]) return 1;
    if (n <= 1) return 0;
    if (pa[1] != pb[1]) return 1;
    if (n <= 2) return 0;
    return pa[2] != pb[2];
}

// FUNCTION: Game.dll 0x100d0800 ?luaS_newlstr@@YAPAULuaTString@@PAULuaState@@PBDI@Z size=232
// RELOC: 0xb4 REL32 _lua_newlstr
LuaTString* __cdecl luaS_newlstr(LuaState* L, const char* str, size_t l) {
    u32 h = (u32)l;
    size_t step = (l >> 5) + 1;
    size_t l1;
    for (l1 = l; l1 >= step; l1 -= step) {
        h = h ^ ((h << 5) + (h >> 2) + (unsigned char)str[l1 - 1]);
    }
    LuaStringTable* st = &L->l_G->strt;
    LuaTString* o;
    for (o = st->hash[h & (st->size - 1)]; o != 0; o = o->next) {
        if (o->len == l && lua_memcmp(str, o + 1, l) == 0) {
            if (((o->marked ^ 0) & (~L->l_G->currentwhite & 0x03)) != 0) {
                o->marked ^= 0x03;
            }
            return o;
        }
    }
    return lua_newlstr(L, str, l, h);
}

// FUNCTION: Game.dll 0x100d0980 ?luaD_correctstack@@YIXPAULuaState@@PAULuaTValue@@@Z size=142
void __fastcall luaD_correctstack(LuaState* L, LuaTValue* oldstack) {
    L->top = (L->top - oldstack) + L->stack;
    for (LuaUpVal* up = L->openupval; up != 0; up = up->next) {
        up->v = (up->v - oldstack) + L->stack;
    }
    for (LuaCallInfo* ci = L->base_ci; ci <= L->ci; ci++) {
        ci->top = (ci->top - oldstack) + L->stack;
        ci->base = (ci->base - oldstack) + L->stack;
        ci->func = (ci->func - oldstack) + L->stack;
    }
    L->base = (L->base - oldstack) + L->stack;
}

// 97.81% (132/135 B) LTCG custom-ABI wall: target takes L in EDX and level at
// [ebp+8] and ends `ret` (caller-clean), calling custom allocator 0x100eab40 at
// 0x100d17ce; base __fastcall takes unused in ECX, ends `ret 4`, and calls
// _luaM_realloc_. First differing instruction: 0x100d17ce `call FUN_100eab40`.
// FUNCTION: Game.dll 0x100d17a0 ?luaF_findupval@@YIPAULuaUpVal@@HPAULuaState@@PAULuaTValue@@@Z size=135
// RELOC: 0x2f REL32 _luaM_realloc_
LuaUpVal* __fastcall luaF_findupval(int unused, LuaState* L, LuaTValue* level) {
    (void)unused;
    LuaGlobalState* g = L->l_G;
    LuaUpVal** pp = &L->openupval;
    LuaUpVal* p;
    while (*pp != 0 && (p = *pp)->v >= level) {
        if (p->v == level) {
            if ((p->marked & (~g->currentwhite & 0x03)) != 0) {
                p->marked ^= 0x03;
            }
            return p;
        }
        pp = &p->next;
    }
    LuaUpVal* uv = (LuaUpVal*)luaM_realloc_(L, 0, 0, sizeof(LuaUpVal));
    uv->tt = 10;
    uv->marked = g->currentwhite & 0x03;
    uv->v = level;
    uv->next = *pp;
    *pp = uv;
    uv->u.l.prev = &g->uvhead;
    uv->u.l.next = g->uvhead.u.l.next;
    uv->u.l.next->u.l.prev = uv;
    g->uvhead.u.l.next = uv;
    return uv;
}

#pragma pack(push, 4)
struct TimerQuery {
    long long qwTime;
    u32 reserved;
};
DECOMP_SIZE_ASSERT(TimerQuery, 0x0c);
#pragma pack(pop)

// FUNCTION: Game.dll 0x100d9770 ?dxut_timer_get_abs_time@@YGNPBUDxutTimerSlice@@@Z size=41
// RELOC: 0x14 DIR32 __imp__QueryPerformanceCounter@4
double __stdcall dxut_timer_get_abs_time(const DxutTimerSlice* timer) {
    TimerQuery query;
    query.qwTime = 0;
    QueryPerformanceCounter(&query.qwTime);
    return (double)query.qwTime / (double)timer->m_llTicksPerSec;
}

struct LocalD3DXCOLOR {
    float r, g, b, a;
    inline LocalD3DXCOLOR(u32 dw) {
        const float f = 1.0f / 255.0f;
        r = f * (float)(u8)(dw >> 16);
        g = f * (float)(u8)(dw >> 8);
        b = f * (float)(u8)(dw >> 0);
        a = f * (float)(u8)(dw >> 24);
    }
};

// FUNCTION: Game.dll 0x100dab80 ?dxut_elem_color_init@@YIXIIPAUDxutElemColor@@I@Z size=131
void __fastcall dxut_elem_color_init(u32 dwColor, u32 zero, DxutElemColor* out, u32 val2) {
    out->m_a = zero;
    out->m_c = zero;
    out->m_d = zero;
    out->m_e = zero;
    out->m_b = val2;
    out->m_dwColor = dwColor;
    LocalD3DXCOLOR c(dwColor);
    *(LocalD3DXCOLOR*)&out->m_fR = c;
}

// FUNCTION: Game.dll 0x100db230 ?dxut_listbox_sort_items@@YIXPAUDxutListBoxSortSlice@@P6AHPBX1@Z@Z size=35
void __fastcall dxut_listbox_sort_items(DxutListBoxSortSlice* lb, int (__cdecl* cmp)(const void*, const void*)) {
    if (cmp && lb->m_nCount != 0) {
        qsort(lb->m_pItems, lb->m_nCount, 4, cmp);
    }
}

// FUNCTION: Game.dll 0x100dc110 ?dxut_dialog_send_event@@YIXPAUDxutDialogEventSlice@@PAVCDXUTControl@@I_N@Z size=40
void __fastcall dxut_dialog_send_event(DxutDialogEventSlice* dlg, CDXUTControl* ctrl, UINT nEvent, bool bTriggeredByUser) {
    if (!dlg->m_pCallback) {
        return;
    }
    if (!bTriggeredByUser && !dlg->m_bNonUserEvents) {
        return;
    }
    dlg->m_pCallback(nEvent, ctrl->m_ID, ctrl, dlg->m_pCallbackUserContext);
}
