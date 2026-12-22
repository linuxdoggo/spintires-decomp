#if defined(_MSC_VER)
#pragma optimize("y", off)
#endif
#include "game/gameplay_medium.h"

// Wave 18 polish notes (remaining functions are LTCG custom-cc/inlining blocked):
// - 0x1009bff0 SpringDamper clone (106B, 86.2%): target keeps base-ctor dead store
//   `mov byte [eax+8], 0` at 0x1009c02c before `mov byte [eax+8], 3` at 0x1009c03b
//   and schedules `mov [eax+6], dx` before the field copies; single-TU DSE removes
//   the dead store and reorders the stores.
// - 0x100b32c0 Callback clone (128B, 70.2%): target needs a third callee-saved EBX
//   (`xor ebx,ebx; mov [eax+0x24/0x20/0x1c],ebx` at 0x100b3301..0x100b3309, push ebx
//   at 0x100b32c5) and delays `mov [eax+6],di` to 0x100b3326; single-TU uses EDI for
//   both the zero init and refCount=1 and loads callback args in swapped regs.
// - 0x100ba230 Velocity clone (148B, 93.5%): leftover store-order difference only:
//   target `mov ecx,0x20; mov [eax+4],cx; mov edx,1; mov [eax+6],dx; xor cl,cl;
//   mov [eax+0x1c],cl` at 0x100ba289..0x100ba29d vs single-TU immediate-store order,
//   plus CL vs DL in the trailing bool copy.
// - 0x1009c0c0 Position clone (170B, 84.0%): target keeps dead `mov byte [eax+8],0`
//   at 0x1009c0f5 before `mov [eax+8],dl` at 0x1009c138 and stores refCount at
//   0x1009c0e8; single-TU DSE/scheduler drops and moves them.
// - 0x1000ff80 drawPreview (166B, 82.3%): target calls 0x10010030/0x10010270 with
//   EAX=this, EDX=&pos, stack dev (0x1000ffec/0x1000fff9); standard __stdcall pushes
//   all three args. Frame/stack alignment and tail now match.
// - 0x1001f480 OnReceive (226B, 72.8%): remove_cargo_item (0x10090ce0, ECX=truck +
//   stack index) and update_garage_station (0x1003b400, stack args) already match.
//   Fixed: detach 0xAEEE00 is __stdcall (0x1001f522 has no caller cleanup);
//   refresh_locked_garage (0x1001f830) is ECX=this; m_rack is loaded once. Residual:
//   target keeps `this` in EBP and the total in EBX (base: EBX/EDI), and at
//   0x1001f533 has an extra unexpressible `mov ecx,0x4136d0; call ecx; mov eax,[eax];
//   mov edi,eax` before update_garage_station whose EAX result is dead.
// - 0x100279e0 CanReceive (107B, 77.0%): lookup_level_name (0x10072f20, `ret 4`) takes
//   ONE argument, not two (fixed). check_objective_level (0x10059ca0) reads ESI=list,
//   EDI=&levelId with `ret` (LTCG custom); modelled __fastcall (ECX/EDX), the closest
//   real ABI. Residual is register choice only: target `mov eax,[0xccf03c]` after the
//   levelId load and `push edi` save vs base `mov edx,[...]` hoisted.

extern const char g_provingPrefix[]; // Game.dll 0x100fb950 ("level_proving")
extern u32 g_levelNameTable;         // Game.dll 0x00ccf03c

namespace combine {
void __stdcall draw_vehicle_preview_1(DEFAULT_VEHICLE_CONTROL* self, MediumPoint* pos, MediumD3DDevice* dev);
void __stdcall draw_vehicle_preview_0(DEFAULT_VEHICLE_CONTROL* self, MediumPoint* pos, MediumD3DDevice* dev);
void __stdcall update_garage_station(void* station, u32 points);
void* __stdcall get_achievement_ctx();
void __stdcall notify_garage_unlocked(void* ctx);
void __fastcall refresh_locked_garage(LockedGarageDialog* self);
MediumString* __stdcall lookup_level_name(u32 table);
bool __fastcall check_objective_level(void* list, const u32* levelId);
void* __stdcall get_proving_objective_list();
} // namespace combine

// ---- /Oy region (Havok motor clone() methods: 0x1009bff0, 0x100b32c0, 0x100ba230, 0x1009c0c0) ----
#if defined(_MSC_VER)
#pragma optimize("y", off)
#endif

// FUNCTION: Game.dll 0x1009bff0 ?clone@hkpSpringDamperConstraintMotor@@UBEPAVhkpConstraintMotor@@XZ size=106
// RELOC: 0x0b DIR32 __imp__TlsGetValue@4
// RELOC: 0x47 DIR32 ??_7hkpSpringDamperConstraintMotor@@6B@
// RELOC: 0x5a DIR32 __mask@@NegFloat@
hkpConstraintMotor* hkpSpringDamperConstraintMotor::clone() const {
    return new (allocMotorMemory<hkpSpringDamperConstraintMotor>())
        hkpSpringDamperConstraintMotor(m_springConstant, m_springDamping, m_maxForce);
}

// FUNCTION: Game.dll 0x100b32c0 ?clone@hkpCallbackConstraintMotor@@UBEPAVhkpConstraintMotor@@XZ size=128
// RELOC: 0x0d DIR32 __imp__TlsGetValue@4
// RELOC: 0x21 DIR32 __real@c9742400
// RELOC: 0x3d DIR32 __real@49742400
// RELOC: 0x53 DIR32 ??_7hkpCallbackConstraintMotor@@6B@
hkpConstraintMotor* hkpCallbackConstraintMotor::clone() const {
    hkpCallbackConstraintMotor* m = new (allocMotorMemory<hkpCallbackConstraintMotor>())
        hkpCallbackConstraintMotor(m_callbackType, m_callbackFunc);
    m->m_userData0 = m_userData0;
    m->m_userData1 = m_userData1;
    m->m_userData2 = m_userData2;
    return m;
}

// FUNCTION: Game.dll 0x100ba230 ?clone@hkpVelocityConstraintMotor@@UBEPAVhkpConstraintMotor@@XZ size=148
// RELOC: 0x0b DIR32 __imp__TlsGetValue@4
// RELOC: 0x1f DIR32 __real@c9742400
// RELOC: 0x2c DIR32 __real@49742400
// RELOC: 0x39 DIR32 __real@3f800000
// RELOC: 0x46 DIR32 __real@3f4ccccd
// RELOC: 0x4c DIR32 ??_7hkpVelocityConstraintMotor@@6B@
hkpConstraintMotor* hkpVelocityConstraintMotor::clone() const {
    hkpVelocityConstraintMotor* m = new (allocMotorMemory<hkpVelocityConstraintMotor>())
        hkpVelocityConstraintMotor();
    m->m_memSizeAndFlags = 0x20;
    m->m_useVelocityTargetFromConstraintTargets = false;
    m->setMinMaxForces(m_minForce, m_maxForce);
    m->m_velocityTarget = m_velocityTarget;
    m->m_tau = m_tau;
    m->m_useVelocityTargetFromConstraintTargets = m_useVelocityTargetFromConstraintTargets;
    return m;
}

// FUNCTION: Game.dll 0x1009c0c0 ?clone@hkpPositionConstraintMotor@@UBEPAVhkpConstraintMotor@@XZ size=170
// RELOC: 0x0b DIR32 __imp__TlsGetValue@4
// RELOC: 0x1f DIR32 __real@c9742400
// RELOC: 0x42 DIR32 __real@49742400
// RELOC: 0x4f DIR32 __real@3f4ccccd
// RELOC: 0x5c DIR32 __real@3f800000
// RELOC: 0x6e DIR32 __real@40000000
// RELOC: 0x74 DIR32 ??_7hkpPositionConstraintMotor@@6B@
hkpConstraintMotor* hkpPositionConstraintMotor::clone() const {
    hkpPositionConstraintMotor* m = new (allocMotorMemory<hkpPositionConstraintMotor>())
        hkpPositionConstraintMotor();
    m->setMinMaxForces(m_minForce, m_maxForce);
    m->m_damping = m_damping;
    m->m_tau = m_tau;
    m->m_constantRecoveryVelocity = m_constantRecoveryVelocity;
    m->m_proportionalRecoveryVelocity = m_proportionalRecoveryVelocity;
    return m;
}

namespace combine {

// ---- /Oy region (0x1000ff80) ----
#if defined(_MSC_VER)
#pragma optimize("y", on)
#endif

// FUNCTION: Game.dll 0x1000ff80 ?drawPreview@DEFAULT_VEHICLE_CONTROL@combine@@UAEXXZ size=166
// RELOC: 0x6d REL32 ?draw_vehicle_preview_1@combine@@YGXPAVDEFAULT_VEHICLE_CONTROL@1@PAUMediumPoint@@PAUMediumD3DDevice@@@Z
// RELOC: 0x7a REL32 ?draw_vehicle_preview_0@combine@@YGXPAVDEFAULT_VEHICLE_CONTROL@1@PAUMediumPoint@@PAUMediumD3DDevice@@@Z
void DEFAULT_VEHICLE_CONTROL::drawPreview() {
    int x = m_pDialog->m_x;
    int y = m_pDialog->m_y;
    if (m_pDialog->m_caption) {
        y += m_pDialog->m_captionHeight;
    }
    MediumPoint pos;
    pos.y = y + m_y;
    pos.x = x + m_x;

    MediumD3DDevice* dev = m_pDialog->m_manager->m_device;
    MediumSurface* prevRT = 0;
    dev->getRenderTarget(0, &prevRT);
    dev->setRenderTarget(0, 0);

    if (m_mode == 1) {
        draw_vehicle_preview_1(this, &pos, dev);
    } else {
        draw_vehicle_preview_0(this, &pos, dev);
    }

    dev->setRenderTarget(0, prevRT);
    if (prevRT != 0) {
        prevRT->Release();
    }
}
// FUNCTION: Game.dll 0x1001f480 ?OnReceive@LockedGarageDialog@combine@@UAEXPAUMediumTruck@@@Z size=226
// RELOC: 0x4d REL32 ?remove_cargo_item@MediumTruck@@QAEXI@Z
// RELOC: 0xc5 REL32 ?update_garage_station@combine@@YGXPAXI@Z
// RELOC: 0xca REL32 ?get_achievement_ctx@combine@@YGPAXXZ
// RELOC: 0xd0 REL32 ?notify_garage_unlocked@combine@@YGXPAX@Z
// RELOC: 0xd7 REL32 ?refresh_locked_garage@combine@@YIXPAVLockedGarageDialog@1@@Z
void LockedGarageDialog::OnReceive(MediumTruck* truck) {
    u32 totalPoints = 0;
    for (u32 i = 0; i < static_cast<u32>(truck->m_cargoLast - truck->m_cargoFirst); ) {
        if (i >= static_cast<u32>(truck->m_cargoLast - truck->m_cargoFirst)) {
            __debugbreak();
        }
        u32 pts = truck->m_cargoFirst[i]->m_garagePoints;
        if (pts != 0) {
            totalPoints += pts;
            truck->remove_cargo_item(i);
            i = 0;
        } else {
            ++i;
        }
    }

    MediumRackInfo* rack = truck->m_rack;
    if (rack == 0 || static_cast<u32>(rack->m_last - rack->m_first) == 0) {
        u32 pts = truck->m_body->m_garagePoints;
        if (pts != 0) {
            totalPoints += pts;
            if (truck->m_parent->m_trailer != 0) {
                typedef void (__stdcall *DetachFn)(MediumTruckParent*);
                reinterpret_cast<DetachFn>(0x00AEEE00)(truck->m_parent);
            }
            truck->destroySelf(1);
        }
    }

    if (totalPoints != 0) {
        update_garage_station(m_station, totalPoints);
        notify_garage_unlocked(get_achievement_ctx());
        refresh_locked_garage(this);
    }
}

// FUNCTION: Game.dll 0x100279e0 ?CanReceive@ObjectiveDialog@combine@@UAE_NPAUMediumTruck@@@Z size=107
// RELOC: 0x19 REL32 ?lookup_level_name@combine@@YGPAUMediumString@@I@Z
// RELOC: 0x2e DIR32 ?g_provingPrefix@@3QBDB
// RELOC: 0x35 DIR32 __imp___strnicmp
// RELOC: 0x41 REL32 ?get_proving_objective_list@combine@@YGPAXXZ
// RELOC: 0x4c REL32 ?check_objective_level@combine@@YI_NPAXPBI@Z
// RELOC: 0x62 REL32 ?check_objective_level@combine@@YI_NPAXPBI@Z
bool ObjectiveDialog::CanReceive(MediumTruck* truck) {
    u32 levelId = truck->m_levelId;
    MediumString* name = lookup_level_name(g_levelNameTable);
    if (_strnicmp(name->c_str(), g_provingPrefix, 13) == 0) {
        return check_objective_level(get_proving_objective_list(), &levelId);
    }
    return check_objective_level(m_station + 0x80, &levelId);
}

} // namespace combine

// ---- /Oy- region (0x100b3230) at end of TU so MSVC emits ??_G with frame pointer ----
#if defined(_MSC_VER)
#pragma optimize("y", off)
#endif

// FUNCTION: Game.dll 0x100b3230 ??_GhkMotorReferencedObject@@UAEPAXI@Z size=53
// RELOC: 0x0c DIR32 ??_7hkMotorReferencedObject@@6B@
// RELOC: 0x1a DIR32 __imp__TlsGetValue@4
hkMotorReferencedObject::~hkMotorReferencedObject() {
}
