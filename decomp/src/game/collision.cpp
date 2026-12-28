#include "game/collision.h"

namespace {

typedef void (__thiscall *GetPenetrationsFn)(
    hkpWorld* world,
    const hkpCollidable* collA,
    const void* input,
    hkpCdBodyPairCollector* collector
);

const unsigned long kHkMemoryRouterTlsIndexAddr = 0x00CBA834;
const unsigned long kGetPenetrationsAddr = 0x00755FC0;

inline hkMemoryRouter* getHkMemoryRouter() {
    return static_cast<hkMemoryRouter*>(
        TlsGetValue(*reinterpret_cast<unsigned long*>(kHkMemoryRouterTlsIndexAddr))
    );
}

inline GetPenetrationsFn getPenetrationsFn() {
    return reinterpret_cast<GetPenetrationsFn>(kGetPenetrationsAddr);
}

static const hkpCdBody* getRootCdBody(const hkpCdBody* body) {
    const hkpCdBody* parent = body->m_parent;
    while (parent != 0) {
        body = parent;
        parent = body->m_parent;
    }
    return body;
}

} // namespace

void hkpCdBodyPairCollector::operator delete(void* p) {
    if (p != 0) {
        hkMemoryRouter* router = getHkMemoryRouter();
        router->m_heap->blockFree(p, sizeof(hkpCdBodyPairCollector));
    }
}

hkpCdBodyPairCollector::hkpCdBodyPairCollector() : m_earlyOut(false) {
}

// FUNCTION: Game.dll 0x1000cf80 ??_GhkpCdBodyPairCollector@@UAEPAXI@Z size=47
// RELOC: 0x0a DIR32 ??_7hkpCdBodyPairCollector@@6B@
// RELOC: 0x18 DIR32 __imp__TlsGetValue@4
hkpCdBodyPairCollector::~hkpCdBodyPairCollector() {
}

// FUNCTION: Game.dll 0x1000aeb0 ?reset@hkpCdBodyPairCollector@@UAEXXZ size=5
void hkpCdBodyPairCollector::reset() {
    m_earlyOut = false;
}

#if defined(_MSC_VER)
#pragma optimize("y", off)
#endif

__declspec(noinline) bool SystemIdVector::contains(const u32& systemId) const {
    const u32 count = static_cast<u32>(m_last - m_first);
    for (u32 i = 0; i < count; ++i) {
        if (m_first[i] == systemId) {
            return true;
        }
    }
    return false;
}

namespace combine {

// FUNCTION: Game.dll 0x1009cea0 ?addCdBodyPair@SINGLE_COLISION_DETECTOR@combine@@UAEXABUhkpCdBody@@0@Z size=7
void SINGLE_COLISION_DETECTOR::addCdBodyPair(const hkpCdBody&, const hkpCdBody&) {
    m_earlyOut = true;
}

// FUNCTION: Game.dll 0x1009ce70 ?checkCollision@SINGLE_COLISION_DETECTOR@combine@@UAE_NPBUhkpCollidable@@PAUhkpWorld@@@Z size=45
bool SINGLE_COLISION_DETECTOR::checkCollision(const hkpCollidable* collidable, hkpWorld* world) {
    reset();
    getPenetrationsFn()(world, collidable, world->m_collisionInput, this);
    return m_earlyOut != 0;
}

#if defined(_MSC_VER)
#pragma optimize("y", on)
#endif

// 98.16% (49/50 B) C2 callee-saved register-coloring wall in a compiler-generated
// deleting dtor: first differing instruction at 0x1000ced0 is `push edi; mov edi,ecx`
// (target) vs `push esi; mov esi,ecx` (base); all later uses of edi/esi match.
// FUNCTION: Game.dll 0x1000ced0 ??_GCOLLISION_DETECTOR_WITH_SYSTEM_ID_WHITELIST@combine@@UAEPAXI@Z size=50
// RELOC: 0x04 REL32 ??1COLLISION_DETECTOR_WITH_SYSTEM_ID_WHITELIST@combine@@UAE@XZ
// RELOC: 0x1b DIR32 __imp__TlsGetValue@4
COLLISION_DETECTOR_WITH_SYSTEM_ID_WHITELIST::~COLLISION_DETECTOR_WITH_SYSTEM_ID_WHITELIST() {
    m_systemIdWhitelist.destroy();
}

#if defined(_MSC_VER)
#pragma optimize("y", off)
#endif

// FUNCTION: Game.dll 0x1009d0c0 ?addCdBodyPair@COLLISION_DETECTOR_WITH_SYSTEM_ID_WHITELIST@combine@@UAEXABUhkpCdBody@@0@Z size=98
void COLLISION_DETECTOR_WITH_SYSTEM_ID_WHITELIST::addCdBodyPair(
    const hkpCdBody& bodyA,
    const hkpCdBody& bodyB
) {
    const hkpCdBody* root = getRootCdBody(&bodyA);
    if (root == m_queryBody) {
        root = getRootCdBody(&bodyB);
    }

    const u32 systemId =
        static_cast<const hkpCollidable*>(root)->m_broadPhaseHandle.m_collisionFilterInfo & 0xFFFF0000;
    if (!m_systemIdWhitelist.contains(systemId)) {
        m_earlyOut = true;
    }
}

// FUNCTION: Game.dll 0x1009d080 ?checkCollision@COLLISION_DETECTOR_WITH_SYSTEM_ID_WHITELIST@combine@@UAE_NPBUhkpCollidable@@PAUhkpWorld@@@Z size=50
bool COLLISION_DETECTOR_WITH_SYSTEM_ID_WHITELIST::checkCollision(
    const hkpCollidable* collidable,
    hkpWorld* world
) {
    m_queryBody = collidable;
    reset();
    getPenetrationsFn()(world, collidable, world->m_collisionInput, this);
    return m_earlyOut != 0;
}

#if defined(_MSC_VER)
#pragma optimize("y", on)
#endif

} // namespace combine
