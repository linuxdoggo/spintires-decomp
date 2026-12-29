#ifndef DECOMP_GAME_W53_GAME_SINGLETON_DTORS_H
#define DECOMP_GAME_W53_GAME_SINGLETON_DTORS_H

#include "decomp_macros.h"

namespace wave53 {

// SINGLETON_OBJECT<T> base: non-deleting destructor clears the static slot.
template <void** (__cdecl *GetSlotFn)()>
class SingletonObject {
public:
    virtual ~SingletonObject() {
        *GetSlotFn() = 0;
    }
};
DECOMP_SIZE_ASSERT(SingletonObject<0>, 0x04);

} // namespace wave53

#endif
