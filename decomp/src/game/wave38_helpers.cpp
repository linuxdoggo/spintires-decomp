#include "game/wave38_helpers.h"
#include <string.h>
#include <string>

// ---------------------------------------------------------------------------
// Game.dll Wave 38: DXUTState thread-safe accessors, DXUT Core API, and
// DXUT Dynamic/Control helpers (x87 / no_sse2, /Oy- & /Oy sections).
// ---------------------------------------------------------------------------

// Global flag at Game.dll 0x1013eb3a controlling DXUTLock critical section
static bool g_bDXUTThreadSafe = true;
void __cdecl wave38_set_dxut_thread_safe(bool v) { g_bDXUTThreadSafe = v; }

namespace wave38 {

namespace {

typedef DXUTState* (__cdecl *GetDXUTStateFn)();

const unsigned long kGetDXUTStateAddr = 0x00A45100;
const unsigned long kDXUTCsAddr = 0x00CCEDA0;

struct DXUTLock {
    __forceinline DXUTLock() {
        if (g_bDXUTThreadSafe) {
            EnterCriticalSection(reinterpret_cast<LPCRITICAL_SECTION>(kDXUTCsAddr));
        }
    }
    __forceinline ~DXUTLock() {
        if (g_bDXUTThreadSafe) {
            LeaveCriticalSection(reinterpret_cast<LPCRITICAL_SECTION>(kDXUTCsAddr));
        }
    }
};

__forceinline DXUTState* GetDXUTState() {
    return reinterpret_cast<GetDXUTStateFn>(kGetDXUTStateAddr)();
}

} // namespace

// ===========================================================================
// 1. DXUTState SET_ACCESSOR / GET_ACCESSOR / GETP_ACCESSOR (0x100c0670..0x100c1690)
//    64 methods, 3,798 bytes (/Oy-)
//    Note: 0x100c0e30 (96B, GetStartupStickyKeys/etc.) uses LTCG edi/esi ABI -> skipped.
// ===========================================================================

// FUNCTION: Game.dll 0x100c0670 ?SetCurrentDeviceSettings@DXUTState@wave38@@QAGXPAUDXUTDeviceSettings@2@@Z size=56
void __stdcall DXUTState::SetCurrentDeviceSettings(DXUTDeviceSettings* val) {
    DXUTLock l;
    m_CurrentDeviceSettings = val;
}

// FUNCTION: Game.dll 0x100c06b0 ?GetCurrentDeviceSettings@DXUTState@wave38@@QAGPAUDXUTDeviceSettings@2@XZ size=57
DXUTDeviceSettings* __stdcall DXUTState::GetCurrentDeviceSettings() {
    DXUTLock l;
    return m_CurrentDeviceSettings;
}

// FUNCTION: Game.dll 0x100c06f0 ?SetD3D9@DXUTState@wave38@@QAGXPAUIDirect3D9Lite@2@@Z size=55
void __stdcall DXUTState::SetD3D9(IDirect3D9Lite* val) {
    DXUTLock l;
    m_D3D9 = val;
}

// FUNCTION: Game.dll 0x100c0730 ?GetD3D9@DXUTState@wave38@@QAGPAUIDirect3D9Lite@2@XZ size=56
IDirect3D9Lite* __stdcall DXUTState::GetD3D9() {
    DXUTLock l;
    return m_D3D9;
}

// FUNCTION: Game.dll 0x100c0770 ?ClearHWNDFocus@DXUTState@wave38@@QAGXXZ size=60
void __stdcall DXUTState::ClearHWNDFocus() {
    DXUTLock l;
    m_HWNDFocus = 0;
}

// FUNCTION: Game.dll 0x100c07b0 ?ClearHWNDDeviceFullScreen@DXUTState@wave38@@QAGXXZ size=60
void __stdcall DXUTState::ClearHWNDDeviceFullScreen() {
    DXUTLock l;
    m_HWNDDeviceFullScreen = 0;
}

// FUNCTION: Game.dll 0x100c07f0 ?ClearHWNDDeviceWindowed@DXUTState@wave38@@QAGXXZ size=60
void __stdcall DXUTState::ClearHWNDDeviceWindowed() {
    DXUTLock l;
    m_HWNDDeviceWindowed = 0;
}

// FUNCTION: Game.dll 0x100c0830 ?SetAdapterMonitor@DXUTState@wave38@@QAGXPAX@Z size=59
void __stdcall DXUTState::SetAdapterMonitor(HMONITOR val) {
    DXUTLock l;
    m_AdapterMonitor = val;
}

// FUNCTION: Game.dll 0x100c0870 ?GetAdapterMonitor@DXUTState@wave38@@QAGPAXXZ size=60
HMONITOR __stdcall DXUTState::GetAdapterMonitor() {
    DXUTLock l;
    return m_AdapterMonitor;
}

// FUNCTION: Game.dll 0x100c08b0 ?SetWinStyle@DXUTState@wave38@@QAGXI@Z size=59
void __stdcall DXUTState::SetWinStyle(u32 val) {
    DXUTLock l;
    m_WinStyle = val;
}

// FUNCTION: Game.dll 0x100c08f0 ?GetWinStyle@DXUTState@wave38@@QAGIXZ size=60
u32 __stdcall DXUTState::GetWinStyle() {
    DXUTLock l;
    return m_WinStyle;
}

// FUNCTION: Game.dll 0x100c0930 ?SetClientWidth@DXUTState@wave38@@QAGXH@Z size=59
void __stdcall DXUTState::SetClientWidth(i32 val) {
    DXUTLock l;
    m_ClientWidth = val;
}

// FUNCTION: Game.dll 0x100c0970 ?SetClientHeight@DXUTState@wave38@@QAGXH@Z size=59
void __stdcall DXUTState::SetClientHeight(i32 val) {
    DXUTLock l;
    m_ClientHeight = val;
}

// FUNCTION: Game.dll 0x100c09b0 ?GetWindowPlacementPtr@DXUTState@wave38@@QAGPAXXZ size=60
void* __stdcall DXUTState::GetWindowPlacementPtr() {
    DXUTLock l;
    return &m_WindowPlacement;
}

// FUNCTION: Game.dll 0x100c09f0 ?SetMenu@DXUTState@wave38@@QAGXPAX@Z size=59
void __stdcall DXUTState::SetMenu(HMENU val) {
    DXUTLock l;
    m_Menu = val;
}

// FUNCTION: Game.dll 0x100c0a30 ?GetMenu@DXUTState@wave38@@QAGPAXXZ size=60
HMENU __stdcall DXUTState::GetMenu() {
    DXUTLock l;
    return m_Menu;
}

// FUNCTION: Game.dll 0x100c0a70 ?SetTopmostWhileWindowed@DXUTState@wave38@@QAGX_N@Z size=59
void __stdcall DXUTState::SetTopmostWhileWindowed(bool val) {
    DXUTLock l;
    m_TopmostWhileWindowed = val;
}

// FUNCTION: Game.dll 0x100c0ab0 ?GetTopmostWhileWindowed@DXUTState@wave38@@QAG_NXZ size=60
bool __stdcall DXUTState::GetTopmostWhileWindowed() {
    DXUTLock l;
    return m_TopmostWhileWindowed;
}

// FUNCTION: Game.dll 0x100c0af0 ?SetMinimized@DXUTState@wave38@@QAGX_N@Z size=59
void __stdcall DXUTState::SetMinimized(bool val) {
    DXUTLock l;
    m_Minimized = val;
}

// FUNCTION: Game.dll 0x100c0b30 ?GetMinimized@DXUTState@wave38@@QAG_NXZ size=60
bool __stdcall DXUTState::GetMinimized() {
    DXUTLock l;
    return m_Minimized;
}

// FUNCTION: Game.dll 0x100c0b70 ?SetMaximized@DXUTState@wave38@@QAGX_N@Z size=59
void __stdcall DXUTState::SetMaximized(bool val) {
    DXUTLock l;
    m_Maximized = val;
}

// FUNCTION: Game.dll 0x100c0bb0 ?GetMaximized@DXUTState@wave38@@QAG_NXZ size=60
bool __stdcall DXUTState::GetMaximized() {
    DXUTLock l;
    return m_Maximized;
}

// FUNCTION: Game.dll 0x100c0bf0 ?SetMinimizedWhileFullscreen@DXUTState@wave38@@QAGX_N@Z size=59
void __stdcall DXUTState::SetMinimizedWhileFullscreen(bool val) {
    DXUTLock l;
    m_MinimizedWhileFullscreen = val;
}

// FUNCTION: Game.dll 0x100c0c30 ?GetMinimizedWhileFullscreen@DXUTState@wave38@@QAG_NXZ size=60
bool __stdcall DXUTState::GetMinimizedWhileFullscreen() {
    DXUTLock l;
    return m_MinimizedWhileFullscreen;
}

// FUNCTION: Game.dll 0x100c0c70 ?SetIgnoreSizeChange@DXUTState@wave38@@QAGX_N@Z size=59
void __stdcall DXUTState::SetIgnoreSizeChange(bool val) {
    DXUTLock l;
    m_IgnoreSizeChange = val;
}

// FUNCTION: Game.dll 0x100c0cb0 ?ResetLastStatsUpdateTime@DXUTState@wave38@@QAGXXZ size=58
void __stdcall DXUTState::ResetLastStatsUpdateTime() {
    DXUTLock l;
    m_LastStatsUpdateTime = 0.0;
}

// FUNCTION: Game.dll 0x100c0cf0 ?SetKeyboardHook@DXUTState@wave38@@QAGXPAX@Z size=59
void __stdcall DXUTState::SetKeyboardHook(HHOOK val) {
    DXUTLock l;
    m_KeyboardHook = val;
}

// FUNCTION: Game.dll 0x100c0d30 ?GetKeyboardHook@DXUTState@wave38@@QAGPAXXZ size=60
HHOOK __stdcall DXUTState::GetKeyboardHook() {
    DXUTLock l;
    return m_KeyboardHook;
}

// FUNCTION: Game.dll 0x100c0d70 ?GetAllowShortcutKeysWhenFullscreen@DXUTState@wave38@@QAG_NXZ size=60
bool __stdcall DXUTState::GetAllowShortcutKeysWhenFullscreen() {
    DXUTLock l;
    return m_AllowShortcutKeysWhenFullscreen;
}

// FUNCTION: Game.dll 0x100c0db0 ?GetAllowShortcutKeysWhenWindowed@DXUTState@wave38@@QAG_NXZ size=60
bool __stdcall DXUTState::GetAllowShortcutKeysWhenWindowed() {
    DXUTLock l;
    return m_AllowShortcutKeysWhenWindowed;
}

// FUNCTION: Game.dll 0x100c0df0 ?GetAllowShortcutKeys@DXUTState@wave38@@QAG_NXZ size=60
bool __stdcall DXUTState::GetAllowShortcutKeys() {
    DXUTLock l;
    return m_AllowShortcutKeys;
}

// FUNCTION: Game.dll 0x100c0e90 ?GetClipCursorWhenFullScreen@DXUTState@wave38@@QAG_NXZ size=60
bool __stdcall DXUTState::GetClipCursorWhenFullScreen() {
    DXUTLock l;
    return m_ClipCursorWhenFullScreen;
}

// FUNCTION: Game.dll 0x100c0ed0 ?GetShowCursorWhenFullScreen@DXUTState@wave38@@QAG_NXZ size=60
bool __stdcall DXUTState::GetShowCursorWhenFullScreen() {
    DXUTLock l;
    return m_ShowCursorWhenFullScreen;
}

// FUNCTION: Game.dll 0x100c0f10 ?GetConstantFrameTime@DXUTState@wave38@@QAG_NXZ size=60
bool __stdcall DXUTState::GetConstantFrameTime() {
    DXUTLock l;
    return m_ConstantFrameTime;
}

// FUNCTION: Game.dll 0x100c0f50 ?ClearInsideMainloop@DXUTState@wave38@@QAGXXZ size=57
void __stdcall DXUTState::ClearInsideMainloop() {
    DXUTLock l;
    m_InsideMainloop = false;
}

// FUNCTION: Game.dll 0x100c0f90 ?SetExitCode@DXUTState@wave38@@QAGXH@Z size=59
void __stdcall DXUTState::SetExitCode(i32 val) {
    DXUTLock l;
    m_ExitCode = val;
}

// FUNCTION: Game.dll 0x100c0fd0 ?GetExitCode@DXUTState@wave38@@QAGHXZ size=60
i32 __stdcall DXUTState::GetExitCode() {
    DXUTLock l;
    return m_ExitCode;
}

// FUNCTION: Game.dll 0x100c1010 ?SetDeviceLost@DXUTState@wave38@@QAGX_N@Z size=59
void __stdcall DXUTState::SetDeviceLost(bool val) {
    DXUTLock l;
    m_DeviceLost = val;
}

// FUNCTION: Game.dll 0x100c1050 ?GetDeviceLost@DXUTState@wave38@@QAG_NXZ size=60
bool __stdcall DXUTState::GetDeviceLost() {
    DXUTLock l;
    return m_DeviceLost;
}

// FUNCTION: Game.dll 0x100c1090 ?SetDeviceObjectsReset@DXUTState@wave38@@QAGX_N@Z size=59
void __stdcall DXUTState::SetDeviceObjectsReset(bool val) {
    DXUTLock l;
    m_DeviceObjectsReset = val;
}

// FUNCTION: Game.dll 0x100c10d0 ?SetInsideDeviceCallback@DXUTState@wave38@@QAGX_N@Z size=59
void __stdcall DXUTState::SetInsideDeviceCallback(bool val) {
    DXUTLock l;
    m_InsideDeviceCallback = val;
}

// FUNCTION: Game.dll 0x100c1110 ?GetInsideDeviceCallback@DXUTState@wave38@@QAG_NXZ size=60
bool __stdcall DXUTState::GetInsideDeviceCallback() {
    DXUTLock l;
    return m_InsideDeviceCallback;
}

// FUNCTION: Game.dll 0x100c1150 ?SetDeviceObjectsCreated@DXUTState@wave38@@QAGX_N@Z size=59
void __stdcall DXUTState::SetDeviceObjectsCreated(bool val) {
    DXUTLock l;
    m_DeviceObjectsCreated = val;
}

// FUNCTION: Game.dll 0x100c1190 ?GetDeviceObjectsCreated@DXUTState@wave38@@QAG_NXZ size=60
bool __stdcall DXUTState::GetDeviceObjectsCreated() {
    DXUTLock l;
    return m_DeviceObjectsCreated;
}

// FUNCTION: Game.dll 0x100c11d0 ?SetRenderingPaused@DXUTState@wave38@@QAGX_N@Z size=59
void __stdcall DXUTState::SetRenderingPaused(bool val) {
    DXUTLock l;
    m_RenderingPaused = val;
}

// FUNCTION: Game.dll 0x100c1210 ?SetAutomationTrue@DXUTState@wave38@@QAGXXZ size=57
void __stdcall DXUTState::SetAutomationTrue() {
    DXUTLock l;
    m_Automation = true;
}

// FUNCTION: Game.dll 0x100c1250 ?GetInSizeMove@DXUTState@wave38@@QAG_NXZ size=60
bool __stdcall DXUTState::GetInSizeMove() {
    DXUTLock l;
    return m_InSizeMove;
}

// FUNCTION: Game.dll 0x100c1290 ?SetWindowCreatedWithDefaultPositions@DXUTState@wave38@@QAGX_N@Z size=59
void __stdcall DXUTState::SetWindowCreatedWithDefaultPositions(bool val) {
    DXUTLock l;
    m_WindowCreatedWithDefaultPositions = val;
}

// FUNCTION: Game.dll 0x100c12d0 ?GetWindowCreatedWithDefaultPositions@DXUTState@wave38@@QAG_NXZ size=60
bool __stdcall DXUTState::GetWindowCreatedWithDefaultPositions() {
    DXUTLock l;
    return m_WindowCreatedWithDefaultPositions;
}

// FUNCTION: Game.dll 0x100c1310 ?GetKeyboardFunc@DXUTState@wave38@@QAGPAXXZ size=60
void* __stdcall DXUTState::GetKeyboardFunc() {
    DXUTLock l;
    return m_KeyboardFunc;
}

// FUNCTION: Game.dll 0x100c1350 ?GetFrameMoveFunc@DXUTState@wave38@@QAGPAXXZ size=60
void* __stdcall DXUTState::GetFrameMoveFunc() {
    DXUTLock l;
    return m_FrameMoveFunc;
}

// FUNCTION: Game.dll 0x100c1390 ?GetD3D9DeviceChangingFunc@DXUTState@wave38@@QAGPAXXZ size=60
void* __stdcall DXUTState::GetD3D9DeviceChangingFunc() {
    DXUTLock l;
    return m_D3D9DeviceChangingFunc;
}

// FUNCTION: Game.dll 0x100c13d0 ?GetD3D9DeviceCreatedFunc@DXUTState@wave38@@QAGPAXXZ size=60
void* __stdcall DXUTState::GetD3D9DeviceCreatedFunc() {
    DXUTLock l;
    return m_D3D9DeviceCreatedFunc;
}

// FUNCTION: Game.dll 0x100c1410 ?GetD3D9DeviceResetFunc@DXUTState@wave38@@QAGPAXXZ size=60
void* __stdcall DXUTState::GetD3D9DeviceResetFunc() {
    DXUTLock l;
    return m_D3D9DeviceResetFunc;
}

// FUNCTION: Game.dll 0x100c1450 ?GetD3D9DeviceLostFunc@DXUTState@wave38@@QAGPAXXZ size=60
void* __stdcall DXUTState::GetD3D9DeviceLostFunc() {
    DXUTLock l;
    return m_D3D9DeviceLostFunc;
}

// FUNCTION: Game.dll 0x100c1490 ?GetD3D9DeviceDestroyedFunc@DXUTState@wave38@@QAGPAXXZ size=60
void* __stdcall DXUTState::GetD3D9DeviceDestroyedFunc() {
    DXUTLock l;
    return m_D3D9DeviceDestroyedFunc;
}

// FUNCTION: Game.dll 0x100c14d0 ?GetDeviceRemovedFunc@DXUTState@wave38@@QAGPAXXZ size=60
void* __stdcall DXUTState::GetDeviceRemovedFunc() {
    DXUTLock l;
    return m_DeviceRemovedFunc;
}

// FUNCTION: Game.dll 0x100c1510 ?GetKeyboardFuncUserContext@DXUTState@wave38@@QAGPAXXZ size=60
void* __stdcall DXUTState::GetKeyboardFuncUserContext() {
    DXUTLock l;
    return m_KeyboardFuncUserContext;
}

// FUNCTION: Game.dll 0x100c1550 ?GetD3D9DeviceChangingFuncUserContext@DXUTState@wave38@@QAGPAXXZ size=60
void* __stdcall DXUTState::GetD3D9DeviceChangingFuncUserContext() {
    DXUTLock l;
    return m_D3D9DeviceChangingFuncUserContext;
}

// FUNCTION: Game.dll 0x100c1590 ?GetD3D9DeviceCreatedFuncUserContext@DXUTState@wave38@@QAGPAXXZ size=60
void* __stdcall DXUTState::GetD3D9DeviceCreatedFuncUserContext() {
    DXUTLock l;
    return m_D3D9DeviceCreatedFuncUserContext;
}

// FUNCTION: Game.dll 0x100c15d0 ?GetD3D9DeviceResetFuncUserContext@DXUTState@wave38@@QAGPAXXZ size=60
void* __stdcall DXUTState::GetD3D9DeviceResetFuncUserContext() {
    DXUTLock l;
    return m_D3D9DeviceResetFuncUserContext;
}

// FUNCTION: Game.dll 0x100c1610 ?GetD3D9DeviceLostFuncUserContext@DXUTState@wave38@@QAGPAXXZ size=60
void* __stdcall DXUTState::GetD3D9DeviceLostFuncUserContext() {
    DXUTLock l;
    return m_D3D9DeviceLostFuncUserContext;
}

// FUNCTION: Game.dll 0x100c1650 ?GetD3D9DeviceDestroyedFuncUserContext@DXUTState@wave38@@QAGPAXXZ size=60
void* __stdcall DXUTState::GetD3D9DeviceDestroyedFuncUserContext() {
    DXUTLock l;
    return m_D3D9DeviceDestroyedFuncUserContext;
}

// FUNCTION: Game.dll 0x100c1690 ?GetTimerListPtr@DXUTState@wave38@@QAGPAXXZ size=60
void* __stdcall DXUTState::GetTimerListPtr() {
    DXUTLock l;
    return &m_TimerList;
}

// ===========================================================================
// 2. DXUT Core API (0x100e6590..0x100e7a10)
// ===========================================================================

extern bool __cdecl DXUTLoadD3D9();                          // 0x100d9620
extern void __cdecl DXUTReset3DEnvironment9(int arg);        // 0x100e7740
extern IDirect3D9Lite* (__stdcall *g_pfnDirect3DCreate9)(u32); // 0x1013ec08
extern float g_fElapsedTimeOverride;                         // 0x1013d21c

__declspec(noinline) HRESULT __cdecl DXUTCreateD3D9();
__declspec(noinline) HWND __cdecl DXUTGetHWND();

static __forceinline IDirect3D9Lite* DXUT_Dynamic_Direct3DCreate9(u32 sdkVersion) {
    if (DXUTLoadD3D9() && g_pfnDirect3DCreate9) {
        return g_pfnDirect3DCreate9(sdkVersion);
    }
    return 0;
}

// ---- /Oy- DXUT Core API functions ----

// FUNCTION: Game.dll 0x100e6590 ?DXUTWasKeyPressed@wave38@@YG_NE@Z size=205
bool __stdcall DXUTWasKeyPressed(u8 vKey) {
    bool* pLastKeys;
    {
        DXUTState* s = GetDXUTState();
        DXUTLock l;
        pLastKeys = s->m_KeysPrev;
    }
    bool* pKeys;
    {
        DXUTState* s = GetDXUTState();
        DXUTLock l;
        pKeys = s->m_Keys;
    }
    {
        DXUTState* s = GetDXUTState();
        DXUTLock l;
        s->m_KeyPressed = true;
    }
    return (!pLastKeys[vKey] && pKeys[vKey]);
}

// FUNCTION: Game.dll 0x100e6760 ?DXUTUpdateBackBufferDesc@wave38@@YAXXZ size=192
void __cdecl DXUTUpdateBackBufferDesc() {
    IDirect3DSurface9Lite* pBackBuffer;
    IDirect3DDevice9Lite* pDevice;
    {
        DXUTState* s = GetDXUTState();
        DXUTLock l;
        pDevice = s->m_D3D9Device;
    }
    HRESULT hr = pDevice->GetBackBuffer(0, 0, 0, &pBackBuffer);
    D3DSURFACE_DESC_LITE* pDesc;
    {
        DXUTState* s = GetDXUTState();
        DXUTLock l;
        pDesc = &s->m_BackBufferSurfaceDesc9;
    }
    memset(pDesc, 0, sizeof(D3DSURFACE_DESC_LITE));
    if (hr >= 0) {
        pBackBuffer->GetDesc(pDesc);
        if (pBackBuffer) {
            pBackBuffer->Release();
        }
    }
}

// FUNCTION: Game.dll 0x100e6970 ?LowLevelKeyboardProc@wave38@@YGJHIJ@Z size=181
long __stdcall LowLevelKeyboardProc(int nCode, u32 wParam, long lParam) {
    if (nCode < 0 || nCode != 0) {
        HHOOK hhk;
        {
            DXUTState* s = GetDXUTState();
            DXUTLock l;
            hhk = s->m_KeyboardHook;
        }
        return CallNextHookEx(hhk, nCode, wParam, lParam);
    }
    switch (wParam) {
    case 0x100:
    case 0x101:
        if (!GetDXUTState()->GetAllowShortcutKeys()) {
            KBDLLHOOKSTRUCT* p = reinterpret_cast<KBDLLHOOKSTRUCT*>(lParam);
            if (p->vkCode == 0x5B || p->vkCode == 0x5C) {
                return 1;
            }
        }
        break;
    }
    return CallNextHookEx(GetDXUTState()->GetKeyboardHook(), nCode, wParam, lParam);
}

// FUNCTION: Game.dll 0x100e6df0 ?DXUTSetElapsedTimeFromGlobal@wave38@@YAXXZ size=77
void __cdecl DXUTSetElapsedTimeFromGlobal() {
    float t = g_fElapsedTimeOverride;
    DXUTState* s = GetDXUTState();
    DXUTLock l;
    s->m_ElapsedTime = t;
}

// FUNCTION: Game.dll 0x100e6e40 ?DXUTGetElapsedTime@wave38@@YAMXZ size=73
float __cdecl DXUTGetElapsedTime() {
    DXUTState* s = GetDXUTState();
    DXUTLock l;
    return s->m_ElapsedTime;
}

// FUNCTION: Game.dll 0x100e7150 ?DXUTGetD3D9AdapterMonitor@wave38@@YAPAXPAUDXUTDeviceSettings@1@@Z size=77
HMONITOR __cdecl DXUTGetD3D9AdapterMonitor(DXUTDeviceSettings* pDS) {
    DXUTCreateD3D9();
    IDirect3D9Lite* pD3D;
    {
        DXUTState* s = GetDXUTState();
        DXUTLock l;
        pD3D = s->m_D3D9;
    }
    return pD3D->GetAdapterMonitor(pDS->AdapterOrdinal);
}

// FUNCTION: Game.dll 0x100e7a10 ?DXUTCheckAndResetDevice@wave38@@YAXH@Z size=69
void __cdecl DXUTCheckAndResetDevice(int arg) {
    IDirect3DDevice9Lite* pDev;
    {
        DXUTState* s = GetDXUTState();
        DXUTLock l;
        pDev = s->m_D3D9Device;
    }
    if (pDev) {
        DXUTReset3DEnvironment9(arg);
    }
}

// ===========================================================================
// 3. DXUT Dynamic Loaders & Dialog/Control Helpers (/Oy-)
// ===========================================================================

static void (__stdcall *s_pfnXInputEnable)(int) = 0; // 0x101436bc
static bool s_bMonitorFromWindowLoaded = false;      // 0x101436ac
static HMONITOR (__stdcall *s_pfnMonitorFromWindow)(HWND, u32) = 0; // 0x101436b0

// FUNCTION: Game.dll 0x100d91f0 ?DXUT_Dynamic_XInputEnable@wave38@@YAX_N@Z size=64
void __cdecl DXUT_Dynamic_XInputEnable(bool bEnable) {
    if (!s_pfnXInputEnable) {
        void* hMod = LoadLibraryW(L"xinput1_3.dll");
        if (hMod) {
            s_pfnXInputEnable = reinterpret_cast<void (__stdcall *)(int)>(GetProcAddress(hMod, "XInputEnable"));
        }
    }
    if (s_pfnXInputEnable) {
        s_pfnXInputEnable(bEnable);
    }
}

// FUNCTION: Game.dll 0x100d94a0 ?DXUT_Dynamic_MonitorFromWindow@wave38@@YGPAXPAX@Z size=83
HMONITOR __stdcall DXUT_Dynamic_MonitorFromWindow(HWND hWnd) {
    if (!s_bMonitorFromWindowLoaded) {
        s_bMonitorFromWindowLoaded = true;
        void* hMod = GetModuleHandleW(L"USER32");
        if (hMod) {
            s_pfnMonitorFromWindow = reinterpret_cast<HMONITOR (__stdcall *)(HWND, u32)>(
                GetProcAddress(hMod, "MonitorFromWindow"));
        }
    }
    if (s_pfnMonitorFromWindow) {
        return s_pfnMonitorFromWindow(hWnd, 1);
    }
    return reinterpret_cast<HMONITOR>(0x12340042);
}

// FUNCTION: Game.dll 0x100df490 ?MsgProc@DXUTScrollBarLite@wave38@@QAE_NIIJ@Z size=36
bool __thiscall DXUTScrollBarLite::MsgProc(u32 uMsg, u32 wParam, long lParam) {
    (void)wParam;
    if (uMsg == 0x215) {
        if (reinterpret_cast<HWND>(lParam) != DXUTGetHWND()) {
            m_bDrag = false;
        }
    }
    return false;
}

extern void __cdecl luaC_reallymarkobject(LuaGlobalState* g, LuaGCObject* o); // 0x100d47b0
extern void* __cdecl luaS_newlstr_impl(void* L, const char* str, u32 len);    // 0x100d1280

// FUNCTION: Game.dll 0x100d4910 ?luaC_markmt@wave38@@YAXPAULuaGlobalState@1@@Z size=55
void __cdecl luaC_markmt(LuaGlobalState* g) {
    for (int i = 0; i < 9; ++i) {
        LuaGCObject* mt = g->mt[i];
        if (mt && (mt->marked & 3)) {
            luaC_reallymarkobject(g, mt);
        }
    }
}

// FUNCTION: Game.dll 0x100d6380 ?luaS_newlstr_slice@wave38@@YAPAXPAXPBULuaStringSlice@1@@Z size=27
void* __cdecl luaS_newlstr_slice(void* L, const LuaStringSlice* s) {
    return luaS_newlstr_impl(L, s->ptr, s->len);
}

extern void __cdecl game_free(void* p); // 0x100a5610
void DXUTComboBox::operator delete(void* p) {
    game_free(p);
}

// Global timer state for CDXUTTimer::GetTime (0x100d9710)
extern __int64 g_llQPFTicksPerSec; // 0x101436d0
extern __int64 g_llStopTime;       // 0x101436d8
extern __int64 g_llBaseTime;       // 0x101436e0

// FUNCTION: Game.dll 0x100d9710 ?DXUTTimer_GetTime@wave38@@YANXZ size=91
double __cdecl DXUTTimer_GetTime() {
    __int64 qwTime;
    if (g_llStopTime != 0) {
        qwTime = g_llStopTime;
    } else {
        QueryPerformanceCounter(&qwTime);
    }
    double fTime = static_cast<double>(qwTime - g_llBaseTime) / static_cast<double>(g_llQPFTicksPerSec);
    if (fTime < 0.0) {
        return 0.0;
    }
    return fTime;
}

// NOTE: 0x100c1840 is owned by game/dxut_lists (??_GCDXUTComboBox@@UAEPAXI@Z);
// this local helper is kept unannotated to preserve one VA / one owner.
void force_combobox_dtor(DXUTComboBox* cb) {
    DXUTComboBox local;
    (void)local;
    delete cb;
}

// ===========================================================================
// 4. /Oy section: DXUT Core API Getters & CDXUTCheckBox::OnHotkey
// ===========================================================================
#pragma optimize("y", on)

// FUNCTION: Game.dll 0x100e6b50 ?DXUTCreateD3D9@wave38@@YAJXZ size=106
HRESULT __cdecl DXUTCreateD3D9() {
    IDirect3D9Lite* pD3D;
    {
        DXUTState* s = GetDXUTState();
        DXUTLock l;
        pD3D = s->m_D3D9;
    }
    if (!pD3D) {
        pD3D = DXUT_Dynamic_Direct3DCreate9(32);
        if (!pD3D) {
            return static_cast<HRESULT>(0x80040901);
        }
        GetDXUTState()->SetD3D9(pD3D);
    }
    return 0;
}

// FUNCTION: Game.dll 0x100e6c50 ?DXUTIsDeviceCreated@wave38@@YAHXZ size=62
int __cdecl DXUTIsDeviceCreated() {
    IDirect3DDevice9Lite* pDev;
    {
        DXUTState* s = GetDXUTState();
        DXUTLock l;
        pDev = s->m_D3D9Device;
    }
    return pDev != 0;
}

// FUNCTION: Game.dll 0x100e6c90 ?DXUTGetD3D9Object@wave38@@YAPAUIDirect3D9Lite@1@XZ size=61
IDirect3D9Lite* __cdecl DXUTGetD3D9Object() {
    DXUTCreateD3D9();
    DXUTState* s = GetDXUTState();
    DXUTLock l;
    return s->m_D3D9;
}

// FUNCTION: Game.dll 0x100e6cd0 ?DXUTIsWindowed@wave38@@YA_NXZ size=70
bool __cdecl DXUTIsWindowed() {
    DXUTDeviceSettings* pDS;
    {
        DXUTState* s = GetDXUTState();
        DXUTLock l;
        pDS = s->m_CurrentDeviceSettings;
    }
    if (!pDS) {
        return true;
    }
    return pDS->m_bWindowed ? true : false;
}

// FUNCTION: Game.dll 0x100e6d20 ?DXUTIsActive@wave38@@YA_NXZ size=62
bool __cdecl DXUTIsActive() {
    DXUTState* s = GetDXUTState();
    DXUTLock l;
    return s->m_Active;
}

// FUNCTION: Game.dll 0x100e6d60 ?DXUTIsRenderingPaused@wave38@@YA_NXZ size=62
bool __cdecl DXUTIsRenderingPaused() {
    DXUTState* s = GetDXUTState();
    DXUTLock l;
    return s->m_RenderingPaused;
}

// FUNCTION: Game.dll 0x100e6da0 ?DXUTIsTimePaused@wave38@@YAHXZ size=65
int __cdecl DXUTIsTimePaused() {
    i32 n;
    {
        DXUTState* s = GetDXUTState();
        DXUTLock l;
        n = s->m_PauseTimeCount;
    }
    return n > 0;
}

// FUNCTION: Game.dll 0x100e6f70 ?DXUTGetHWNDDeviceWindowed@wave38@@YAPAXXZ size=60
HWND __cdecl DXUTGetHWNDDeviceWindowed() {
    DXUTState* s = GetDXUTState();
    DXUTLock l;
    return s->m_HWNDDeviceWindowed;
}

// FUNCTION: Game.dll 0x100e6fb0 ?DXUTGetHWNDDeviceFullScreen@wave38@@YAPAXXZ size=60
HWND __cdecl DXUTGetHWNDDeviceFullScreen() {
    DXUTState* s = GetDXUTState();
    DXUTLock l;
    return s->m_HWNDDeviceFullScreen;
}

// FUNCTION: Game.dll 0x100e6ff0 ?DXUTGetHWNDFocus@wave38@@YAPAXXZ size=60
HWND __cdecl DXUTGetHWNDFocus() {
    DXUTState* s = GetDXUTState();
    DXUTLock l;
    return s->m_HWNDFocus;
}

// FUNCTION: Game.dll 0x100e7030 ?DXUTGetHWND@wave38@@YAPAXXZ size=160
HWND __cdecl DXUTGetHWND() {
    if (DXUTIsWindowed()) {
        DXUTState* s = GetDXUTState();
        DXUTLock l;
        return s->m_HWNDDeviceWindowed;
    } else {
        DXUTState* s = GetDXUTState();
        DXUTLock l;
        return s->m_HWNDDeviceFullScreen;
    }
}

// FUNCTION: Game.dll 0x100e70d0 ?DXUTGetD3D9BackBufferSurfaceDesc@wave38@@YAPAUD3DSURFACE_DESC_LITE@1@XZ size=57
D3DSURFACE_DESC_LITE* __cdecl DXUTGetD3D9BackBufferSurfaceDesc() {
    DXUTState* s = GetDXUTState();
    DXUTLock l;
    return &s->m_BackBufferSurfaceDesc9;
}

// FUNCTION: Game.dll 0x100e7110 ?DXUTGetD3D9Device@wave38@@YAPAUIDirect3DDevice9Lite@1@XZ size=57
IDirect3DDevice9Lite* __cdecl DXUTGetD3D9Device() {
    DXUTState* s = GetDXUTState();
    DXUTLock l;
    return s->m_D3D9Device;
}

extern DXUTCheckBoxLite* g_pControlFocus; // 0x1013ebe4

// NOTE: 0x100c1720 is owned by game/dxut_widgets (?OnHotkey@CDXUTCheckBox@@UAEXXZ);
// this local implementation is kept unannotated to preserve one VA / one owner.
void __thiscall DXUTCheckBoxLite::OnHotkey() {
    typedef bool (__thiscall *CanHaveFocusFn)(DXUTCheckBoxLite*);
    typedef void (__thiscall *OnFocusInFn)(DXUTCheckBoxLite*);
    typedef void (__thiscall *OnFocusOutFn)(DXUTCheckBoxLite*);
    typedef void (__thiscall *SetCheckedFn)(DXUTCheckBoxLite*, bool, bool);

    if (m_pDialog->m_bKeyboardInput) {
        if (g_pControlFocus != this) {
            if (reinterpret_cast<CanHaveFocusFn>(lpVtbl->slots[0x1C / 4])(this)) {
                if (g_pControlFocus) {
                    reinterpret_cast<OnFocusOutFn>(g_pControlFocus->lpVtbl->slots[0x24 / 4])(g_pControlFocus);
                }
                reinterpret_cast<OnFocusInFn>(lpVtbl->slots[0x20 / 4])(this);
                g_pControlFocus = this;
            }
        }
    }
    reinterpret_cast<SetCheckedFn>(lpVtbl->slots[0x54 / 4])(this, !m_bChecked, true);
}

// ===========================================================================
// 5. /Oy section: DXUT Dynamic Loaders, Enumeration Cleanup & Game Vtable Methods
// ===========================================================================

extern void* g_hModD3D9;                 // 0x1013ec04
extern void* g_pfnD3DPERF_BeginEvent;    // 0x1013ec0c
extern void* g_pfnD3DPERF_EndEvent;      // 0x1013ec10
extern void* g_pfnD3DPERF_SetMarker;     // 0x1013ec14
extern void* g_pfnD3DPERF_SetRegion;     // 0x1013ec18
extern void* g_pfnD3DPERF_QueryRepeat;   // 0x1013ec1c
extern void* g_pfnD3DPERF_SetOptions;    // 0x1013ec20
extern void* g_pfnD3DPERF_GetStatus;     // 0x1013ec24

// FUNCTION: Game.dll 0x100d9620 ?DXUT_EnsureD3D9APIs@wave38@@YA_NXZ size=202
__declspec(noinline) bool __cdecl DXUT_EnsureD3D9APIs() {
    if (g_hModD3D9) {
        return true;
    }
    g_hModD3D9 = LoadLibraryW(L"d3d9.dll");
    if (g_hModD3D9) {
        g_pfnDirect3DCreate9 = reinterpret_cast<IDirect3D9Lite* (__stdcall *)(u32)>(
            GetProcAddress(g_hModD3D9, "Direct3DCreate9"));
        g_pfnD3DPERF_BeginEvent = GetProcAddress(g_hModD3D9, "D3DPERF_BeginEvent");
        g_pfnD3DPERF_EndEvent = GetProcAddress(g_hModD3D9, "D3DPERF_EndEvent");
        g_pfnD3DPERF_SetMarker = GetProcAddress(g_hModD3D9, "D3DPERF_SetMarker");
        g_pfnD3DPERF_SetRegion = GetProcAddress(g_hModD3D9, "D3DPERF_SetRegion");
        g_pfnD3DPERF_QueryRepeat = GetProcAddress(g_hModD3D9, "D3DPERF_QueryRepeatFrame");
        g_pfnD3DPERF_SetOptions = GetProcAddress(g_hModD3D9, "D3DPERF_SetOptions");
        g_pfnD3DPERF_GetStatus = GetProcAddress(g_hModD3D9, "D3DPERF_GetStatus");
    }
    return g_hModD3D9 != 0;
}

// FUNCTION: Game.dll 0x100d98e0 ?DXUT_Dynamic_Direct3DCreate9_32@wave38@@YAPAUIDirect3D9Lite@1@XZ size=26
IDirect3D9Lite* __cdecl DXUT_Dynamic_Direct3DCreate9_32() {
    if (DXUT_EnsureD3D9APIs() && g_pfnDirect3DCreate9) {
        return g_pfnDirect3DCreate9(32);
    }
    return 0;
}

extern void* g_hModUsp10;                      // 0x1013ec00
extern void* g_pfnScriptApplyDigitSubstitution;// 0x10117aac
extern void* g_pfnScriptStringAnalyse;         // 0x10117ab0
extern void* g_pfnScriptStringCPtoX;           // 0x10117ab4
extern void* g_pfnScriptStringXtoCP;           // 0x10117ab8
extern void* g_pfnScriptStringFree;            // 0x10117abc
extern void* g_pfnScriptString_pLogAttr;       // 0x10117ac0
extern void* g_pfnScriptString_pcOutChars;     // 0x10117ac4

// FUNCTION: Game.dll 0x100d9f50 ?CUniBuffer_Initialize@wave38@@YAXXZ size=199
void __cdecl CUniBuffer_Initialize() {
    if (g_hModUsp10) {
        return;
    }
    g_hModUsp10 = LoadLibraryW(L"usp10.dll");
    if (g_hModUsp10) {
        void* p;
        p = GetProcAddress(g_hModUsp10, "ScriptApplyDigitSubstitution");
        if (p) g_pfnScriptApplyDigitSubstitution = p;
        p = GetProcAddress(g_hModUsp10, "ScriptStringAnalyse");
        if (p) g_pfnScriptStringAnalyse = p;
        p = GetProcAddress(g_hModUsp10, "ScriptStringCPtoX");
        if (p) g_pfnScriptStringCPtoX = p;
        p = GetProcAddress(g_hModUsp10, "ScriptStringXtoCP");
        if (p) g_pfnScriptStringXtoCP = p;
        p = GetProcAddress(g_hModUsp10, "ScriptStringFree");
        if (p) g_pfnScriptStringFree = p;
        p = GetProcAddress(g_hModUsp10, "ScriptString_pLogAttr");
        if (p) g_pfnScriptString_pLogAttr = p;
        p = GetProcAddress(g_hModUsp10, "ScriptString_pcOutChars");
        if (p) g_pfnScriptString_pcOutChars = p;
    }
}

extern void __stdcall DXUTD3D9Enumeration_dtor(void* self); // 0x100d8fd0
struct D3D9Enumeration {
    ~D3D9Enumeration() {
        DXUTD3D9Enumeration_dtor(this);
    }
    static void operator delete(void* p) {
        game_free(p);
    }
};
extern D3D9Enumeration* g_pD3D9Enumeration; // 0x1013ec28

// FUNCTION: Game.dll 0x100d90a0 ?DXUTDestroyD3D9Enumeration@wave38@@YAXXZ size=39
void __cdecl DXUTDestroyD3D9Enumeration() {
    if (g_pD3D9Enumeration) {
        delete g_pD3D9Enumeration;
        g_pD3D9Enumeration = 0;
    }
}

extern bool g_bDisableNetEvent;                                            // 0x1011e378
extern void __stdcall DispatchNetEvent(NetEventTarget* target, u32 code);  // 0x10002010
extern const std::string* __stdcall GetCurrentLevelName(void* ctx);        // 0x10072f20
extern GameSessionInfo* __cdecl GetGameSessionInfo();                      // 0x10062d40

struct GameContextStr44 {
    u8 m_pad00[0x44];
    std::string m_str44; // 0x44
};
DECOMP_OFFSET_ASSERT(GameContextStr44, m_str44, 0x44);

// FUNCTION: Game.dll 0x10005400 ?TryDispatchNetEvent2C@wave38@@YIXPAUNetClockState@1@PAUNetEventTarget@1@G@Z size=56
void __fastcall TryDispatchNetEvent2C(NetClockState* clock, NetEventTarget* target, u16 id) {
    if (!g_bDisableNetEvent && target->m_uId == id) {
        u32 now = clock->m_uTimeMs;
        u32 last = target->m_uLastTimeMs;
        if (now > last && (now - last) > 500) {
            DispatchNetEvent(target, 0x2C);
        }
    }
}

// FUNCTION: Game.dll 0x10053c00 ?IsProvingGroundLevelName@wave38@@YAHPBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z size=41
int __cdecl IsProvingGroundLevelName(const std::string* name) {
    return _strnicmp(name->c_str(), "level_proving", 13) == 0;
}

// FUNCTION: Game.dll 0x10053c60 ?IsNotCurrentProvingGround@wave38@@YAHXZ size=49
int __cdecl IsNotCurrentProvingGround() {
    void* ctx = *reinterpret_cast<void**>(0x00CCF03C);
    return _strnicmp(GetCurrentLevelName(ctx)->c_str(), "level_proving", 13) != 0;
}

// FUNCTION: Game.dll 0x1005bd30 ?OpenAndRecordLevelName@wave38@@YAPAXPBDH@Z size=49
void* __cdecl OpenAndRecordLevelName(const char* name, int arg2) {
    typedef void* (__cdecl *OpenFn)(const char*, int);
    void* res = reinterpret_cast<OpenFn>(0x00AD1320)(name, arg2);
    if (res) {
        GameContextStr44* ctx = *reinterpret_cast<GameContextStr44**>(0x00CCF03C);
        ctx->m_str44 = name;
    }
    return res;
}

// FUNCTION: Game.dll 0x1005c360 ?AppendSaveFileExtension@wave38@@YGXAAV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z size=43
void __stdcall AppendSaveFileExtension(std::string& path) {
    if (GetGameSessionInfo()->m_uFlags & 2) {
        path += ".stmps";
    } else {
        path += ".sts";
    }
}

#pragma optimize("y", off)

} // namespace wave38
