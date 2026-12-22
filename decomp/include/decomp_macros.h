#pragma once

#include <stddef.h>

#if defined(_MSC_VER) && _MSC_VER < 1600
// MSVC 9.0 (VS 2008) predates C++11 static_assert
#define DECOMP_CONCAT_IMPL(a, b) a##b
#define DECOMP_CONCAT(a, b) DECOMP_CONCAT_IMPL(a, b)
#define DECOMP_STATIC_ASSERT(expr, msg) \
    typedef char DECOMP_CONCAT(decomp_static_assert_, __LINE__)[(expr) ? 1 : -1]
#else
#define DECOMP_STATIC_ASSERT(expr, msg) static_assert((expr), msg)
#endif

#define DECOMP_SIZE_ASSERT(type, expected) \
    DECOMP_STATIC_ASSERT(sizeof(type) == (expected), "Unexpected size for " #type)

#define DECOMP_OFFSET_ASSERT(type, field, expected) \
    DECOMP_STATIC_ASSERT(offsetof(type, field) == (expected), "Unexpected offset for " #type "::" #field)

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
