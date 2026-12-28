#pragma once

#include "decomp_macros.h"

template <int Stride>
struct W38Item {
    u8 m_pad[Stride];
};

// LTCG-outlined item-array destruction loop (38 B).
#define W38_DESTROY_ITEMS(fn)                       \
    if (n > 0) {                                    \
        do {                                        \
            if (p) (fn)(p);                         \
            ++p;                                    \
        } while (--n);                              \
    }
