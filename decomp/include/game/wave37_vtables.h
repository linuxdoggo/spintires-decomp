#ifndef DECOMP_GAME_WAVE37_VTABLES_H
#define DECOMP_GAME_WAVE37_VTABLES_H

#include "decomp_macros.h"

namespace wave37 {

typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned __int64 u64;

// ---------------------------------------------------------------------------
// SINGLETON_OBJECT<T> (Game.dll): clears its static instance slot on destroy.
// ---------------------------------------------------------------------------
template <void** (__cdecl *GetSlotFn)()>
class SingletonObject {
public:
    virtual ~SingletonObject() {
        *GetSlotFn() = 0;
    }
};
DECOMP_SIZE_ASSERT(SingletonObject<0>, 0x04);

// ---------------------------------------------------------------------------
// INTRO (Game.dll): COM-backed intro player lifecycle hooks.
// ---------------------------------------------------------------------------
struct IntroDeviceIface {
    virtual void m00() = 0;
    virtual void m04() = 0;
    virtual void m08() = 0;
    virtual void m0c() = 0;
    virtual void m10() = 0;
    virtual void m14() = 0;
    virtual void m18() = 0;
    virtual void m1c() = 0;
    virtual void m20() = 0;
    virtual void m24() = 0;
    virtual void m28() = 0;
    virtual void m2c() = 0;
    virtual void m30() = 0;
    virtual void m34() = 0;
    virtual void m38() = 0;
    virtual void m3c() = 0;
    virtual void __stdcall Reset() = 0; // +0x40
};

struct IntroComObj {
    virtual void __stdcall QueryInterface() = 0;
    virtual u32 __stdcall AddRef() = 0;
    virtual u32 __stdcall Release() = 0; // +0x08
};

struct Intro {
    void* m_vtbl;               // 0x00
    IntroComObj* m_pObj04;      // 0x04
    IntroComObj* m_pObj08;      // 0x08
    IntroDeviceIface* m_pDev0c; // 0x0c
    u8 m_pad10[0x25];           // 0x10..0x34
    u8 m_bActive;               // 0x35

    int __thiscall OnLostDevice();
    void __thiscall OnDestroyDevice();
};
DECOMP_OFFSET_ASSERT(Intro, m_pObj04, 0x04);
DECOMP_OFFSET_ASSERT(Intro, m_pObj08, 0x08);
DECOMP_OFFSET_ASSERT(Intro, m_pDev0c, 0x0c);
DECOMP_OFFSET_ASSERT(Intro, m_bActive, 0x35);

// ---------------------------------------------------------------------------
// Steamworks CCallback / CCallResult (Game.dll)
// ---------------------------------------------------------------------------
struct CallbackBase {
    virtual void Run(void* pvParam) = 0;
    virtual void Run(void* pvParam, bool bIOFailure, u64 hSteamAPICall) = 0;
    virtual int GetCallbackSizeBytes() = 0;

    u8 m_nCallbackFlags; // 0x04
    int m_iCallback;     // 0x08
};
DECOMP_SIZE_ASSERT(CallbackBase, 0x0c);
DECOMP_OFFSET_ASSERT(CallbackBase, m_nCallbackFlags, 0x04);
DECOMP_OFFSET_ASSERT(CallbackBase, m_iCallback, 0x08);

struct SimpleCallbackTarget {
    void* m_dummy;
};

struct CallbackSimple {
    void* m_vtbl;          // 0x00
    u8 m_nCallbackFlags;   // 0x04
    int m_iCallback;       // 0x08
    void* m_pObj;          // 0x0c
    void (__thiscall *m_pFunc)(void*, void*); // 0x10

    void __thiscall RunSimple(void* pvParam);
    void __thiscall RunForward(void* pvParam, bool bIOFailure, u64 hSteamAPICall);
};
DECOMP_OFFSET_ASSERT(CallbackSimple, m_pObj, 0x0c);
DECOMP_OFFSET_ASSERT(CallbackSimple, m_pFunc, 0x10);

struct CallbackMI {
    void* m_vtbl;          // 0x00
    u8 m_nCallbackFlags;   // 0x04
    int m_iCallback;       // 0x08
    void* m_pObj;          // 0x0c
    void (__thiscall *m_pFunc)(void*, void*); // 0x10
    int m_iThisAdj;        // 0x14

    void __thiscall RunMI(void* pvParam);
};
DECOMP_OFFSET_ASSERT(CallbackMI, m_pObj, 0x0c);
DECOMP_OFFSET_ASSERT(CallbackMI, m_pFunc, 0x10);
DECOMP_OFFSET_ASSERT(CallbackMI, m_iThisAdj, 0x14);

struct CallResultMI {
    void* m_vtbl;          // 0x00
    u8 m_nCallbackFlags;   // 0x04
    int m_iCallback;       // 0x08
    u32 m_pad0c;           // 0x0c
    u32 m_hCallLo;         // 0x10
    u32 m_hCallHi;         // 0x14
    void* m_pObj;          // 0x18
    u32 m_pad1c;           // 0x1c
    void (__thiscall *m_pFunc)(void*, void*, bool); // 0x20
    int m_iThisAdj;        // 0x24

    void __thiscall Run1(void* pvParam);
    void __thiscall Run3(void* pvParam, bool bIOFailure, u32 hCallLo, u32 hCallHi);
};
DECOMP_OFFSET_ASSERT(CallResultMI, m_hCallLo, 0x10);
DECOMP_OFFSET_ASSERT(CallResultMI, m_hCallHi, 0x14);
DECOMP_OFFSET_ASSERT(CallResultMI, m_pObj, 0x18);
DECOMP_OFFSET_ASSERT(CallResultMI, m_pFunc, 0x20);
DECOMP_OFFSET_ASSERT(CallResultMI, m_iThisAdj, 0x24);

// ---------------------------------------------------------------------------
// Standard-ABI destructors (/Oy range: 0x1005..0x1009)
// ---------------------------------------------------------------------------
class GameInputManager {
public:
    GameInputManager() {}
    virtual ~GameInputManager();
};

class HkBaseObject {
public:
    virtual ~HkBaseObject() {}
    static void operator delete(void*) {}
};

} // namespace wave37

#endif // DECOMP_GAME_WAVE37_VTABLES_H
