#include "game/wheel_listener.h"

// External reference-count release helper in SpinTires.exe (0x005953e0).
static void releaseReferencedObject(void* obj) {
    typedef void (__fastcall *ReleaseFn)(void* ecx);
    ReleaseFn fn = reinterpret_cast<ReleaseFn>(0x005953e0);
    fn(obj);
}

// ---------------------------------------------------------------------------
// hkBaseObject / hkReferencedObject base methods
// ---------------------------------------------------------------------------

// FUNCTION: Game.dll 0x1009c470 ?getClassType@hkReferencedObject@@UBEPBVhkClass@@XZ size=3
const hkClass* hkReferencedObject::getClassType() const {
    return 0;
}

void hkReferencedObject::operator delete(void* p) {
    hkReferencedObject* obj = static_cast<hkReferencedObject*>(p);
    hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(g_hkMemoryRouterTlsIndex));
    router->m_heap->bufFree(obj, obj->m_memSizeAndFlags);
}

void hkReferencedObject::removeReference() const {
    releaseReferencedObject(const_cast<hkReferencedObject*>(this));
}

// ---------------------------------------------------------------------------
// Listener base callbacks
// ---------------------------------------------------------------------------

// FUNCTION: Game.dll 0x100b8a40 ?collisionAddedCallback@hkpContactListener@@UAEXABUhkpCollisionEvent@@@Z size=3
void hkpContactListener::collisionAddedCallback(const hkpCollisionEvent&) {
}

// FUNCTION: Game.dll 0x100b8a10 ?entityShapeSetCallback@hkpEntityListener@@UAEXPAVhkpEntity@@@Z size=40
void hkpEntityListener::entityShapeSetCallback(hkpEntity* entity) {
    if (entity->m_world != 0) {
        entityRemovedCallback(entity);
        entityAddedCallback(entity);
    }
}

// ---------------------------------------------------------------------------
// combine::combineWheelListener
// ---------------------------------------------------------------------------

// Note: Game.dll 0x100b9370 (52B) is the scalar deleting destructor.
// Note: Game.dll 0x100b9b20 (8B), 0x100b9b30 (8B), 0x100b9b40 (8B) are the
//       MSVC-generated multiple-inheritance this-adjustor thunks for:
//         hkpContactListener          (+0x08 -> sub ecx, 8;    jmp 0x100b9370)
//         hkpEntityListener           (+0x0c -> sub ecx, 0xc;  jmp 0x100b9370)
//         hkpEntityActivationListener (+0x10 -> sub ecx, 0x10; jmp 0x100b9370)
// FUNCTION: Game.dll 0x100b93b0 ??1combineWheelListener@combine@@UAE@XZ size=138
// RELOC: 0x06 DIR32 __ehhandler$??1combineWheelListener@combine@@UAE@XZ
// RELOC: 0x21 DIR32 ??_7combineWheelListener@combine@@6BhkReferencedObject@@@
// RELOC: 0x28 DIR32 ??_7combineWheelListener@combine@@6BhkpContactListener@@@
// RELOC: 0x2f DIR32 ??_7combineWheelListener@combine@@6BhkpEntityListener@@@
// RELOC: 0x36 DIR32 ??_7combineWheelListener@combine@@6BhkpEntityActivationListener@@@
// RELOC: 0x5c DIR32 __imp__DeleteCriticalSection@4
// RELOC: 0x66 DIR32 ??_7hkpEntityActivationListener@@6B@
// RELOC: 0x6d DIR32 ??_7hkpEntityListener@@6B@
// RELOC: 0x74 DIR32 ??_7hkpContactListener@@6B@
// RELOC: 0x7a DIR32 ??_7hkBaseObject@@6B@
// FUNCTION: Game.dll 0x100b9370 ??_GcombineWheelListener@combine@@UAEPAXI@Z size=52
// RELOC: 0x07 REL32 ??1combineWheelListener@combine@@UAE@XZ
// RELOC: 0x19 DIR32 __imp__TlsGetValue@4
// FUNCTION: Game.dll 0x100b9b20 ??_EcombineWheelListener@combine@@W7AEPAXI@Z size=8
// RELOC: 0x04 REL32 ??_EcombineWheelListener@combine@@UAEPAXI@Z
// FUNCTION: Game.dll 0x100b9b30 ??_EcombineWheelListener@combine@@WM@AEPAXI@Z size=8
// RELOC: 0x04 REL32 ??_EcombineWheelListener@combine@@UAEPAXI@Z
// FUNCTION: Game.dll 0x100b9b40 ??_EcombineWheelListener@combine@@WBA@AEPAXI@Z size=8
// RELOC: 0x04 REL32 ??_EcombineWheelListener@combine@@UAEPAXI@Z
combine::combineWheelListener::~combineWheelListener() {
    cleanup();
}

void combine::combineWheelListener::cleanup() {
    hkReferencedObject* entity = m_contactEntity;
    if (entity != 0) {
        entity->removeReference();
        m_contactEntity = 0;
    }
}

// FUNCTION: Game.dll 0x100b91f0 ?entityAddedCallback@combineWheelListener@combine@@UAEXPAVhkpEntity@@@Z size=15
// RELOC: 0x04 REL32 _Game_GetSimTime
void combine::combineWheelListener::entityAddedCallback(hkpEntity*) {
    m_lastWakeTime = static_cast<float>(Game_GetSimTime());
}

// FUNCTION: Game.dll 0x100b9260 ?entityActivatedCallback@combineWheelListener@combine@@UAEXPAVhkpEntity@@@Z size=15
// RELOC: 0x04 REL32 _Game_GetSimTime
void combine::combineWheelListener::entityActivatedCallback(hkpEntity*) {
    m_lastWakeTime = static_cast<float>(Game_GetSimTime());
}

// FUNCTION: Game.dll 0x100b9200 ?entityDeletedCallback@combineWheelListener@combine@@UAEXPAVhkpEntity@@@Z size=86
// RELOC: 0x17 REL32 ?removeEntityListener@hkpEntity@@QAEXPAVhkpEntityListener@@@Z
// RELOC: 0x2a REL32 ?removeEntityActivationListener@hkpEntity@@QAEXPAVhkpEntityActivationListener@@@Z
// RELOC: 0x3d REL32 ?removeContactListener@hkpEntity@@QAEXPAVhkpContactListener@@@Z
void combine::combineWheelListener::entityDeletedCallback(hkpEntity* entity) {
    entity->removeEntityListener(this);
    entity->removeEntityActivationListener(this);
    entity->removeContactListener(this);
    removeReference();
}

// ---------------------------------------------------------------------------
// combine::EXE_VEHICLE_WHEEL_PARAMS / combine::VEHICLE_WHEEL_PARAMS
// ---------------------------------------------------------------------------

// FUNCTION: Game.dll 0x100b9d70 ??_GEXE_VEHICLE_WHEEL_PARAMS@combine@@UAEPAXI@Z size=34
// RELOC: 0x08 REL32 ??1EXE_VEHICLE_WHEEL_PARAMS@combine@@UAE@XZ
// RELOC: 0x14 REL32 ??3REFERENCED_OBJECT@@SAXPAX@Z
combine::EXE_VEHICLE_WHEEL_PARAMS::~EXE_VEHICLE_WHEEL_PARAMS() {
    if (m_refObj0c != 0) {
        releaseReferencedObject(m_refObj0c);
    }
    if (m_refObj08 != 0) {
        releaseReferencedObject(m_refObj08);
    }
    if (m_refObj14 != 0) {
        releaseReferencedObject(m_refObj14);
    }
    if (m_refObj10 != 0) {
        releaseReferencedObject(m_refObj10);
    }
    if (m_refObj64 != 0) {
        releaseReferencedObject(m_refObj64);
    }
    if (m_refObj80 != 0) {
        releaseReferencedObject(m_refObj80);
    }
    if (m_refObj88 != 0) {
        releaseReferencedObject(m_refObj88);
    }
    if (m_refObj98 != 0) {
        releaseReferencedObject(m_refObj98);
    }
}

// FUNCTION: Game.dll 0x100a9910 ??_GVEHICLE_WHEEL_PARAMS@combine@@UAEPAXI@Z size=40
// RELOC: 0x09 DIR32 ??_7VEHICLE_WHEEL_PARAMS@combine@@6B@
// RELOC: 0x0e REL32 ??1EXE_VEHICLE_WHEEL_PARAMS@combine@@UAE@XZ
// RELOC: 0x1a REL32 ??3REFERENCED_OBJECT@@SAXPAX@Z
combine::VEHICLE_WHEEL_PARAMS::~VEHICLE_WHEEL_PARAMS() {
}
