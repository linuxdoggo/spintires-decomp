#include "game/wave37_vtables.h"

#include <new>
#include <stdexcept>
#include <string>

// ---------------------------------------------------------------------------
// Game.dll Wave 37: unclaimed standard-ABI vtable methods across Game.dll
//   - std::bad_alloc / std::length_error / std::logic_error::what
//   - SINGLETON_OBJECT<T> deleting destructors (9 x /Oy 42B + 1 x /Oy- 45B)
//   - INTRO lifecycle methods (OnLostDevice, OnDestroyDevice)
//   - Steamworks CCallback / CCallResult dispatch thunks
//   - Standard-ABI scalar deleting destructors (/Oy and /Oy-)
// ---------------------------------------------------------------------------

// ===========================================================================
// 1. std::bad_alloc / std::length_error / std::logic_error::what (0x10001e10..)
// ===========================================================================
// FUNCTION: Game.dll 0x10001e10 ??_Gbad_alloc@std@@UAEPAXI@Z size=37
// RELOC: 0x05 DIR32 ??_7bad_alloc@std@@6B@
// RELOC: 0x0b DIR32 __imp_??1exception@std@@UAE@XZ
// RELOC: 0x18 REL32 ??3@YAXPAX@Z
// FUNCTION: Game.dll 0x10001ea0 ?what@logic_error@std@@UBEPBDXZ size=14
// FUNCTION: Game.dll 0x10001eb0 ??_Glength_error@std@@UAEPAXI@Z size=48
// RELOC: 0x08 DIR32 ??_7logic_error@std@@6B@
// RELOC: 0x0e DIR32 __imp_??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
// RELOC: 0x16 DIR32 __imp_??1exception@std@@UAE@XZ
// RELOC: 0x23 REL32 ??3@YAXPAX@Z
void force_std_exceptions(std::bad_alloc* ba, std::length_error* le) {
    std::bad_alloc a;
    std::length_error b(std::string(""));
    (void)a;
    (void)b;
    delete ba;
    delete le;
}

// ===========================================================================
// 2. SINGLETON_OBJECT<T> deleting destructors (/Oy, 9 x 42 B = 378 B)
// ===========================================================================
extern "C" {
void** __cdecl GetSlot_10007880();
void** __cdecl GetSlot_10013c40();
void** __cdecl GetSlot_10018550();
void** __cdecl GetSlot_1001b080();
void** __cdecl GetSlot_10013e90();
void** __cdecl GetSlot_10022410();
void** __cdecl GetSlot_10013e10();
void** __cdecl GetSlot_1001b0a0();
void** __cdecl GetSlot_10034ac0();
void** __cdecl GetSlot_100538e0();
}

// FUNCTION: Game.dll 0x100119c0 ??_G?$SingletonObject@$1?GetSlot_10007880@@YAPAPAXXZ@wave37@@UAEPAXI@Z size=42
// RELOC: 0x05 DIR32 ??_7?$SingletonObject@$1?GetSlot_10007880@@YAPAPAXXZ@wave37@@6B@
// RELOC: 0x0a REL32 _GetSlot_10007880
// RELOC: 0x1d REL32 ??3@YAXPAX@Z
template class wave37::SingletonObject<GetSlot_10007880>;

// FUNCTION: Game.dll 0x10013c10 ??_G?$SingletonObject@$1?GetSlot_10013c40@@YAPAPAXXZ@wave37@@UAEPAXI@Z size=42
// RELOC: 0x05 DIR32 ??_7?$SingletonObject@$1?GetSlot_10013c40@@YAPAPAXXZ@wave37@@6B@
// RELOC: 0x0a REL32 _GetSlot_10013c40
// RELOC: 0x1d REL32 ??3@YAXPAX@Z
template class wave37::SingletonObject<GetSlot_10013c40>;

// FUNCTION: Game.dll 0x10018520 ??_G?$SingletonObject@$1?GetSlot_10018550@@YAPAPAXXZ@wave37@@UAEPAXI@Z size=42
// RELOC: 0x05 DIR32 ??_7?$SingletonObject@$1?GetSlot_10018550@@YAPAPAXXZ@wave37@@6B@
// RELOC: 0x0a REL32 _GetSlot_10018550
// RELOC: 0x1d REL32 ??3@YAXPAX@Z
template class wave37::SingletonObject<GetSlot_10018550>;

// FUNCTION: Game.dll 0x1001b050 ??_G?$SingletonObject@$1?GetSlot_1001b080@@YAPAPAXXZ@wave37@@UAEPAXI@Z size=42
// RELOC: 0x05 DIR32 ??_7?$SingletonObject@$1?GetSlot_1001b080@@YAPAPAXXZ@wave37@@6B@
// RELOC: 0x0a REL32 _GetSlot_1001b080
// RELOC: 0x1d REL32 ??3@YAXPAX@Z
template class wave37::SingletonObject<GetSlot_1001b080>;

// FUNCTION: Game.dll 0x10022310 ??_G?$SingletonObject@$1?GetSlot_10013e90@@YAPAPAXXZ@wave37@@UAEPAXI@Z size=42
// RELOC: 0x05 DIR32 ??_7?$SingletonObject@$1?GetSlot_10013e90@@YAPAPAXXZ@wave37@@6B@
// RELOC: 0x0a REL32 _GetSlot_10013e90
// RELOC: 0x1d REL32 ??3@YAXPAX@Z
template class wave37::SingletonObject<GetSlot_10013e90>;

// FUNCTION: Game.dll 0x10025d40 ??_G?$SingletonObject@$1?GetSlot_10022410@@YAPAPAXXZ@wave37@@UAEPAXI@Z size=42
// RELOC: 0x05 DIR32 ??_7?$SingletonObject@$1?GetSlot_10022410@@YAPAPAXXZ@wave37@@6B@
// RELOC: 0x0a REL32 _GetSlot_10022410
// RELOC: 0x1d REL32 ??3@YAXPAX@Z
template class wave37::SingletonObject<GetSlot_10022410>;

// FUNCTION: Game.dll 0x1002e160 ??_G?$SingletonObject@$1?GetSlot_10013e10@@YAPAPAXXZ@wave37@@UAEPAXI@Z size=42
// RELOC: 0x05 DIR32 ??_7?$SingletonObject@$1?GetSlot_10013e10@@YAPAPAXXZ@wave37@@6B@
// RELOC: 0x0a REL32 _GetSlot_10013e10
// RELOC: 0x1d REL32 ??3@YAXPAX@Z
template class wave37::SingletonObject<GetSlot_10013e10>;

// FUNCTION: Game.dll 0x10033200 ??_G?$SingletonObject@$1?GetSlot_1001b0a0@@YAPAPAXXZ@wave37@@UAEPAXI@Z size=42
// RELOC: 0x05 DIR32 ??_7?$SingletonObject@$1?GetSlot_1001b0a0@@YAPAPAXXZ@wave37@@6B@
// RELOC: 0x0a REL32 _GetSlot_1001b0a0
// RELOC: 0x1d REL32 ??3@YAXPAX@Z
template class wave37::SingletonObject<GetSlot_1001b0a0>;

// FUNCTION: Game.dll 0x10034a90 ??_G?$SingletonObject@$1?GetSlot_10034ac0@@YAPAPAXXZ@wave37@@UAEPAXI@Z size=42
// RELOC: 0x05 DIR32 ??_7?$SingletonObject@$1?GetSlot_10034ac0@@YAPAPAXXZ@wave37@@6B@
// RELOC: 0x0a REL32 _GetSlot_10034ac0
// RELOC: 0x1d REL32 ??3@YAXPAX@Z
template class wave37::SingletonObject<GetSlot_10034ac0>;

// ===========================================================================
// 3. INTRO methods + Steamworks CCallback / CCallResult + /Oy dtors
// ===========================================================================
extern "C" void __cdecl FUN_1005ff30();

namespace wave37 {

// FUNCTION: Game.dll 0x1005fc70 ?OnLostDevice@Intro@wave37@@QAEHXZ size=8
// RELOC: 0x01 REL32 _FUN_1005ff30
int Intro::OnLostDevice() {
    FUN_1005ff30();
    return 0;
}

// FUNCTION: Game.dll 0x1005fc80 ?OnDestroyDevice@Intro@wave37@@QAEXXZ size=64
void Intro::OnDestroyDevice() {
    m_bActive = 0;
    m_pDev0c->Reset();
    if (m_pObj08) {
        m_pObj08->Release();
        m_pObj08 = 0;
    }
    if (m_pObj04) {
        m_pObj04->Release();
        m_pObj04 = 0;
    }
}

// FUNCTION: Game.dll 0x1007c050 ?RunSimple@CallbackSimple@wave37@@QAEXPAX@Z size=10
void CallbackSimple::RunSimple(void* pvParam) {
    m_pFunc(m_pObj, pvParam);
}

// FUNCTION: Game.dll 0x10077580 ?RunForward@CallbackSimple@wave37@@QAEXPAX_N_K@Z size=15
void CallbackSimple::RunForward(void* pvParam, bool, u64) {
    typedef void (__thiscall *Run1Fn)(void*, void*);
    void** vt = *reinterpret_cast<void***>(this);
    reinterpret_cast<Run1Fn>(vt[1])(this, pvParam);
}

// FUNCTION: Game.dll 0x1002df60 ?RunMI@CallbackMI@wave37@@QAEXPAX@Z size=13
void CallbackMI::RunMI(void* pvParam) {
    m_pFunc(reinterpret_cast<char*>(m_pObj) + m_iThisAdj, pvParam);
}

// FUNCTION: Game.dll 0x1002e100 ?Run1@CallResultMI@wave37@@QAEXPAX@Z size=30
void CallResultMI::Run1(void* pvParam) {
    m_hCallLo = 0;
    m_hCallHi = 0;
    m_pFunc(reinterpret_cast<char*>(m_pObj) + m_iThisAdj, pvParam, false);
}

// FUNCTION: Game.dll 0x1002e120 ?Run3@CallResultMI@wave37@@QAEXPAX_NII@Z size=52
void CallResultMI::Run3(void* pvParam, bool bIOFailure, u32 hCallLo, u32 hCallHi) {
    if (hCallLo == m_hCallLo && hCallHi == m_hCallHi) {
        m_hCallLo = 0;
        m_hCallHi = 0;
        m_pFunc(reinterpret_cast<char*>(m_pObj) + m_iThisAdj, pvParam, bIOFailure);
    }
}

// FUNCTION: Game.dll 0x10054c40 ??_GGameInputManager@wave37@@UAEPAXI@Z size=30
// RELOC: 0x04 REL32 ??1GameInputManager@wave37@@UAE@XZ
// RELOC: 0x11 REL32 ??3@YAXPAX@Z
// FUNCTION: Game.dll 0x1009bfd0 ??_GHkBaseObject@wave37@@UAEPAXI@Z size=11
// RELOC: 0x04 DIR32 ??_7HkBaseObject@wave37@@6B@
void force_oy_dtors(GameInputManager* gim, HkBaseObject* hb) {
    GameInputManager g1;
    HkBaseObject h2;
    (void)g1;
    (void)h2;
    delete gim;
    delete hb;
}

} // namespace wave37

// ===========================================================================
// 4. /Oy- range (0x1009dc40..0x100c1900): scalar deleting destructors
// ===========================================================================
#pragma optimize("y", off)

namespace wave37_oy_off {

class SingletonParticlesCollisionSystem {
public:
    SingletonParticlesCollisionSystem() {}
    virtual ~SingletonParticlesCollisionSystem() {
        *GetSlot_100538e0() = 0;
    }
};

class ReferencedObject { public: virtual ~ReferencedObject() {} };
class Hooker { public: virtual ~Hooker() {} };
class HkpContactListener { public: virtual ~HkpContactListener() {} };
class HkpEntityActivationListener { public: virtual ~HkpEntityActivationListener() {} };
class HkpEntityListener { public: virtual ~HkpEntityListener() {} };

class ParticlesCollisionSystem { public: ParticlesCollisionSystem() {} virtual ~ParticlesCollisionSystem(); };
class DXUTControlScroller { public: DXUTControlScroller() {} virtual ~DXUTControlScroller(); };
class DXUT3StatePictureButton { public: DXUT3StatePictureButton() {} virtual ~DXUT3StatePictureButton(); };

class DXUTControlBase {
public:
    virtual ~DXUTControlBase();
};
class DXUTScrollBar : public DXUTControlBase {
public:
    virtual ~DXUTScrollBar() {}
};

// FUNCTION: Game.dll 0x100b30f0 ??_GSingletonParticlesCollisionSystem@wave37_oy_off@@UAEPAXI@Z size=45
// RELOC: 0x08 DIR32 ??_7SingletonParticlesCollisionSystem@wave37_oy_off@@6B@
// RELOC: 0x0d REL32 _GetSlot_100538e0
// RELOC: 0x1f REL32 ??3@YAXPAX@Z
// FUNCTION: Game.dll 0x1009dc40 ??_GReferencedObject@wave37_oy_off@@UAEPAXI@Z size=34
// RELOC: 0x0c DIR32 ??_7ReferencedObject@wave37_oy_off@@6B@
// RELOC: 0x14 REL32 ??3@YAXPAX@Z
// FUNCTION: Game.dll 0x100b46b0 ??_GHooker@wave37_oy_off@@UAEPAXI@Z size=34
// RELOC: 0x0c DIR32 ??_7Hooker@wave37_oy_off@@6B@
// RELOC: 0x14 REL32 ??3@YAXPAX@Z
// FUNCTION: Game.dll 0x100b8990 ??_GHkpContactListener@wave37_oy_off@@UAEPAXI@Z size=34
// RELOC: 0x0c DIR32 ??_7HkpContactListener@wave37_oy_off@@6B@
// RELOC: 0x14 REL32 ??3@YAXPAX@Z
// FUNCTION: Game.dll 0x100b89d0 ??_GHkpEntityActivationListener@wave37_oy_off@@UAEPAXI@Z size=34
// RELOC: 0x0c DIR32 ??_7HkpEntityActivationListener@wave37_oy_off@@6B@
// RELOC: 0x14 REL32 ??3@YAXPAX@Z
// FUNCTION: Game.dll 0x100b8a50 ??_GHkpEntityListener@wave37_oy_off@@UAEPAXI@Z size=34
// RELOC: 0x0c DIR32 ??_7HkpEntityListener@wave37_oy_off@@6B@
// RELOC: 0x14 REL32 ??3@YAXPAX@Z
// FUNCTION: Game.dll 0x100b2930 ??_GParticlesCollisionSystem@wave37_oy_off@@UAEPAXI@Z size=33
// RELOC: 0x07 REL32 ??1ParticlesCollisionSystem@wave37_oy_off@@UAE@XZ
// RELOC: 0x13 REL32 ??3@YAXPAX@Z
// FUNCTION: Game.dll 0x100c18a0 ??_GDXUTControlScroller@wave37_oy_off@@UAEPAXI@Z size=33
// RELOC: 0x07 REL32 ??1DXUTControlScroller@wave37_oy_off@@UAE@XZ
// RELOC: 0x13 REL32 ??3@YAXPAX@Z
// FUNCTION: Game.dll 0x100c1900 ??_GDXUT3StatePictureButton@wave37_oy_off@@UAEPAXI@Z size=33
// RELOC: 0x07 REL32 ??1DXUT3StatePictureButton@wave37_oy_off@@UAE@XZ
// RELOC: 0x13 REL32 ??3@YAXPAX@Z
// FUNCTION: Game.dll 0x100c1870 ??_GDXUTScrollBar@wave37_oy_off@@UAEPAXI@Z size=39
// RELOC: 0x08 DIR32 ??_7DXUTScrollBar@wave37_oy_off@@6B@
// RELOC: 0x0d REL32 ??1DXUTControlBase@wave37_oy_off@@UAE@XZ
// RELOC: 0x19 REL32 ??3@YAXPAX@Z
void force_oy_off_dtors(
    ReferencedObject* a,
    Hooker* b,
    HkpContactListener* c,
    HkpEntityActivationListener* d,
    HkpEntityListener* e,
    ParticlesCollisionSystem* f,
    DXUTControlScroller* g,
    DXUT3StatePictureButton* h,
    DXUTScrollBar* i,
    SingletonParticlesCollisionSystem* j)
{
    ReferencedObject ra; (void)ra;
    Hooker rb; (void)rb;
    HkpContactListener rc; (void)rc;
    HkpEntityActivationListener rd; (void)rd;
    HkpEntityListener re; (void)re;
    ParticlesCollisionSystem rf; (void)rf;
    DXUTControlScroller rg; (void)rg;
    DXUT3StatePictureButton rh; (void)rh;
    DXUTScrollBar ri; (void)ri;
    SingletonParticlesCollisionSystem rj; (void)rj;
    delete a;
    delete b;
    delete c;
    delete d;
    delete e;
    delete f;
    delete g;
    delete h;
    delete i;
    delete j;
}

} // namespace wave37_oy_off

#pragma optimize("y", on)
