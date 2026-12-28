#pragma once

#include "decomp_macros.h"

struct W38_CtorObj {
    void* m_ptr;  // +0x00
};
DECOMP_OFFSET_ASSERT(W38_CtorObj, m_ptr, 0x00);

#define W38_DESTROY_OBJ_BODY(data, off, sub, fn)                  \
    if (p != 0) {                                                 \
        p->m_ptr = (void*)(data);                                 \
        ((sub*)((u8*)p + (off)))->fn(arg);                        \
    }
