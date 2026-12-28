#ifndef DECOMP_GAME_WAVE38_HELPERS_H
#define DECOMP_GAME_WAVE38_HELPERS_H

#include "decomp_macros.h"

struct _RTL_CRITICAL_SECTION;
typedef _RTL_CRITICAL_SECTION CRITICAL_SECTION;
typedef CRITICAL_SECTION* LPCRITICAL_SECTION;

struct tagRECT {
    long left;
    long top;
    long right;
    long bottom;
};
typedef tagRECT RECT;
typedef RECT* LPRECT;

struct tagPOINT {
    long x;
    long y;
};
typedef tagPOINT POINT;

struct tagKBDLLHOOKSTRUCT {
    unsigned long vkCode;
    unsigned long scanCode;
    unsigned long flags;
    unsigned long time;
    unsigned long dwExtraInfo;
};
typedef tagKBDLLHOOKSTRUCT KBDLLHOOKSTRUCT;

extern "C" {
__declspec(dllimport) void __stdcall EnterCriticalSection(LPCRITICAL_SECTION lpCriticalSection);
__declspec(dllimport) void __stdcall LeaveCriticalSection(LPCRITICAL_SECTION lpCriticalSection);
__declspec(dllimport) long __stdcall CallNextHookEx(void* hhk, int nCode, unsigned int wParam, long lParam);
__declspec(dllimport) void* __stdcall LoadLibraryW(const wchar_t* lpLibFileName);
__declspec(dllimport) void* __stdcall GetModuleHandleW(const wchar_t* lpModuleName);
__declspec(dllimport) void* __stdcall GetProcAddress(void* hModule, const char* lpProcName);
__declspec(dllimport) int __stdcall QueryPerformanceCounter(__int64* lpPerformanceCount);
__declspec(dllimport) int __cdecl _strnicmp(const char* s1, const char* s2, unsigned int n);
}

namespace wave38 {

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int i32;
typedef long HRESULT;
typedef void* HWND;
typedef void* HHOOK;
typedef void* HMONITOR;
typedef void* HMENU;

struct D3DSURFACE_DESC_LITE {
    u32 Format;
    u32 Type;
    u32 Usage;
    u32 Pool;
    u32 MultiSampleType;
    u32 MultiSampleQuality;
    u32 Width;
    u32 Height;
};
DECOMP_SIZE_ASSERT(D3DSURFACE_DESC_LITE, 0x20);

struct IDirect3DSurface9Lite {
    struct Vtbl {
        void* slots[0x34 / 4];
    };
    Vtbl* lpVtbl;

    u32 Release() {
        typedef u32 (__stdcall *Fn)(IDirect3DSurface9Lite*);
        return reinterpret_cast<Fn>(lpVtbl->slots[0x08 / 4])(this);
    }
    HRESULT GetDesc(D3DSURFACE_DESC_LITE* pDesc) {
        typedef HRESULT (__stdcall *Fn)(IDirect3DSurface9Lite*, D3DSURFACE_DESC_LITE*);
        return reinterpret_cast<Fn>(lpVtbl->slots[0x30 / 4])(this, pDesc);
    }
};

struct IDirect3DDevice9Lite {
    struct Vtbl {
        void* slots[0x4C / 4];
    };
    Vtbl* lpVtbl;

    HRESULT GetBackBuffer(u32 iSwapChain, u32 iBackBuffer, u32 Type, IDirect3DSurface9Lite** ppBackBuffer) {
        typedef HRESULT (__stdcall *Fn)(IDirect3DDevice9Lite*, u32, u32, u32, IDirect3DSurface9Lite**);
        return reinterpret_cast<Fn>(lpVtbl->slots[0x48 / 4])(this, iSwapChain, iBackBuffer, Type, ppBackBuffer);
    }
};

struct IDirect3D9Lite {
    virtual HRESULT __stdcall QueryInterface(const void*, void**) = 0; // +0x00
    virtual u32 __stdcall AddRef() = 0;                                // +0x04
    virtual u32 __stdcall Release() = 0;                               // +0x08
    virtual HRESULT __stdcall RegisterSoftwareDevice(void*) = 0;       // +0x0C
    virtual u32 __stdcall GetAdapterCount() = 0;                       // +0x10
    virtual HRESULT __stdcall GetAdapterIdentifier(u32, u32, void*) = 0; // +0x14
    virtual u32 __stdcall GetAdapterModeCount(u32, u32) = 0;           // +0x18
    virtual HRESULT __stdcall EnumAdapterModes(u32, u32, u32, void*) = 0; // +0x1C
    virtual HRESULT __stdcall GetAdapterDisplayMode(u32, void*) = 0;   // +0x20
    virtual HRESULT __stdcall CheckDeviceType(u32, u32, u32, u32, int) = 0; // +0x24
    virtual HRESULT __stdcall CheckDeviceFormat(u32, u32, u32, u32, u32, u32) = 0; // +0x28
    virtual HRESULT __stdcall CheckDeviceMultiSampleType(u32, u32, u32, int, u32, u32*) = 0; // +0x2C
    virtual HRESULT __stdcall CheckDepthStencilMatch(u32, u32, u32, u32, u32) = 0; // +0x30
    virtual HRESULT __stdcall CheckDeviceFormatConversion(u32, u32, u32, u32) = 0; // +0x34
    virtual HRESULT __stdcall GetDeviceCaps(u32, u32, void*) = 0;      // +0x38
    virtual HMONITOR __stdcall GetAdapterMonitor(u32 Adapter) = 0;     // +0x3C
};

struct DXUTDeviceSettings {
    u32 AdapterOrdinal; // +0x00
    u8 m_pad04[0x2C];
    i32 m_bWindowed;    // +0x30 (d3d9.pp.Windowed)
};
DECOMP_OFFSET_ASSERT(DXUTDeviceSettings, AdapterOrdinal, 0x00);
DECOMP_OFFSET_ASSERT(DXUTDeviceSettings, m_bWindowed, 0x30);

// ---------------------------------------------------------------------------
// DXUTState (Game.dll 0x100c0670..0x100c1690 & 0x100e6540..0x100e7a10)
// Matches Microsoft DirectX SDK DXUTState::STATE layout byte-for-byte.
// ---------------------------------------------------------------------------
struct DXUTState {
    IDirect3D9Lite* m_D3D9;                      // 0x000
    IDirect3DDevice9Lite* m_D3D9Device;          // 0x004
    DXUTDeviceSettings* m_CurrentDeviceSettings; // 0x008
    D3DSURFACE_DESC_LITE m_BackBufferSurfaceDesc9; // 0x00C (0x20 B)
    u8 m_Caps[0x130];                            // 0x02C (D3DCAPS9)
    HWND m_HWNDFocus;                            // 0x15C
    HWND m_HWNDDeviceFullScreen;                 // 0x160
    HWND m_HWNDDeviceWindowed;                   // 0x164
    HMONITOR m_AdapterMonitor;                   // 0x168
    u32 m_WinStyle;                              // 0x16C
    i32 m_ClientWidth;                           // 0x170
    i32 m_ClientHeight;                          // 0x174
    HMENU m_Menu;                                // 0x178
    u8 m_WindowPlacement[0x2C];                  // 0x17C (WINDOWPLACEMENT)
    bool m_TopmostWhileWindowed;                 // 0x1A8
    bool m_Minimized;                            // 0x1A9
    bool m_Maximized;                            // 0x1AA
    bool m_MinimizedWhileFullscreen;             // 0x1AB
    bool m_IgnoreSizeChange;                     // 0x1AC
    u8 m_pad1AD[3];
    double m_Time;                               // 0x1B0
    double m_AbsoluteTime;                       // 0x1B8
    float m_ElapsedTime;                         // 0x1C0
    u32 m_pad1C4;
    double m_LastStatsUpdateTime;                // 0x1C8
    u8 m_pad1D0[0x1DC - 0x1D0];
    HHOOK m_KeyboardHook;                        // 0x1DC
    bool m_AllowShortcutKeysWhenFullscreen;      // 0x1E0
    bool m_AllowShortcutKeysWhenWindowed;        // 0x1E1
    bool m_AllowShortcutKeys;                    // 0x1E2
    u8 m_pad1E3[0x20E - 0x1E3];
    bool m_ClipCursorWhenFullScreen;             // 0x20E
    bool m_ShowCursorWhenFullScreen;             // 0x20F
    u8 m_pad210[2];
    bool m_ConstantFrameTime;                    // 0x212
    u8 m_pad213[6];
    bool m_InsideMainloop;                       // 0x219
    u8 m_pad21A[2];
    i32 m_ExitCode;                              // 0x21C
    u8 m_pad220[2];
    bool m_DeviceLost;                           // 0x222
    u8 m_pad223[3];
    bool m_InsideDeviceCallback;                 // 0x226
    bool m_DeviceObjectsCreated;                 // 0x227
    bool m_DeviceObjectsReset;                   // 0x228
    u8 m_pad229;
    bool m_RenderingPaused;                      // 0x22A
    u8 m_pad22B;
    i32 m_PauseTimeCount;                        // 0x22C
    bool m_Automation;                           // 0x230
    bool m_InSizeMove;                           // 0x231
    bool m_Active;                               // 0x232
    bool m_WindowCreatedWithDefaultPositions;    // 0x233
    u8 m_pad234[0x46D - 0x234];
    bool m_KeyPressed;                           // 0x46D
    u8 m_pad46E[2];
    void* m_KeyboardFunc;                        // 0x470
    u8 m_pad474[0x488 - 0x474];
    void* m_MouseFunc;                           // 0x488
    void* m_FrameMoveFunc;                       // 0x48C
    void* m_D3D9FrameRenderFunc;                 // 0x490
    void* m_D3D9DeviceChangingFunc;              // 0x494
    void* m_D3D9DeviceCreatedFunc;               // 0x498
    void* m_D3D9DeviceResetFunc;                 // 0x49C
    void* m_D3D9DeviceLostFunc;                  // 0x4A0
    void* m_D3D9DeviceDestroyedFunc;             // 0x4A4
    void* m_DeviceRemovedFunc;                   // 0x4A8
    u8 m_pad4AC[0x4B4 - 0x4AC];
    void* m_KeyboardFuncUserContext;             // 0x4B4
    u8 m_pad4B8[0x4C0 - 0x4B8];
    void* m_D3D9FrameRenderFuncUserContext;      // 0x4C0
    void* m_D3D9DeviceChangingFuncUserContext;   // 0x4C4
    void* m_D3D9DeviceCreatedFuncUserContext;    // 0x4C8
    void* m_D3D9DeviceResetFuncUserContext;      // 0x4CC
    void* m_D3D9DeviceLostFuncUserContext;       // 0x4D0
    void* m_D3D9DeviceDestroyedFuncUserContext;  // 0x4D4
    bool m_Keys[256];                            // 0x4D8
    bool m_KeysPrev[256];                        // 0x5D8
    bool m_MouseButtons[5];                      // 0x6D8
    u8 m_pad6DD[7];
    void* m_TimerList;                           // 0x6E4

    // DXUTState SET_ACCESSOR / GET_ACCESSOR / GETP_ACCESSOR methods (0x100c0670..0x100c1690)
    __declspec(noinline) void __stdcall SetCurrentDeviceSettings(DXUTDeviceSettings* val);
    __declspec(noinline) DXUTDeviceSettings* __stdcall GetCurrentDeviceSettings();
    __declspec(noinline) void __stdcall SetD3D9(IDirect3D9Lite* val);
    __declspec(noinline) IDirect3D9Lite* __stdcall GetD3D9();
    __declspec(noinline) void __stdcall ClearHWNDFocus();
    __declspec(noinline) void __stdcall ClearHWNDDeviceFullScreen();
    __declspec(noinline) void __stdcall ClearHWNDDeviceWindowed();
    __declspec(noinline) void __stdcall SetAdapterMonitor(HMONITOR val);
    __declspec(noinline) HMONITOR __stdcall GetAdapterMonitor();
    __declspec(noinline) void __stdcall SetWinStyle(u32 val);
    __declspec(noinline) u32 __stdcall GetWinStyle();
    __declspec(noinline) void __stdcall SetClientWidth(i32 val);
    __declspec(noinline) void __stdcall SetClientHeight(i32 val);
    __declspec(noinline) void* __stdcall GetWindowPlacementPtr();
    __declspec(noinline) void __stdcall SetMenu(HMENU val);
    __declspec(noinline) HMENU __stdcall GetMenu();
    __declspec(noinline) void __stdcall SetTopmostWhileWindowed(bool val);
    __declspec(noinline) bool __stdcall GetTopmostWhileWindowed();
    __declspec(noinline) void __stdcall SetMinimized(bool val);
    __declspec(noinline) bool __stdcall GetMinimized();
    __declspec(noinline) void __stdcall SetMaximized(bool val);
    __declspec(noinline) bool __stdcall GetMaximized();
    __declspec(noinline) void __stdcall SetMinimizedWhileFullscreen(bool val);
    __declspec(noinline) bool __stdcall GetMinimizedWhileFullscreen();
    __declspec(noinline) void __stdcall SetIgnoreSizeChange(bool val);
    __declspec(noinline) void __stdcall ResetLastStatsUpdateTime();
    __declspec(noinline) void __stdcall SetKeyboardHook(HHOOK val);
    __declspec(noinline) HHOOK __stdcall GetKeyboardHook();
    __declspec(noinline) bool __stdcall GetAllowShortcutKeysWhenFullscreen();
    __declspec(noinline) bool __stdcall GetAllowShortcutKeysWhenWindowed();
    __declspec(noinline) bool __stdcall GetAllowShortcutKeys();
    __declspec(noinline) bool __stdcall GetClipCursorWhenFullScreen();
    __declspec(noinline) bool __stdcall GetShowCursorWhenFullScreen();
    __declspec(noinline) bool __stdcall GetConstantFrameTime();
    __declspec(noinline) void __stdcall ClearInsideMainloop();
    __declspec(noinline) void __stdcall SetExitCode(i32 val);
    __declspec(noinline) i32 __stdcall GetExitCode();
    __declspec(noinline) void __stdcall SetDeviceLost(bool val);
    __declspec(noinline) bool __stdcall GetDeviceLost();
    __declspec(noinline) void __stdcall SetDeviceObjectsReset(bool val);
    __declspec(noinline) void __stdcall SetInsideDeviceCallback(bool val);
    __declspec(noinline) bool __stdcall GetInsideDeviceCallback();
    __declspec(noinline) void __stdcall SetDeviceObjectsCreated(bool val);
    __declspec(noinline) bool __stdcall GetDeviceObjectsCreated();
    __declspec(noinline) void __stdcall SetRenderingPaused(bool val);
    __declspec(noinline) void __stdcall SetAutomationTrue();
    __declspec(noinline) bool __stdcall GetInSizeMove();
    __declspec(noinline) void __stdcall SetWindowCreatedWithDefaultPositions(bool val);
    __declspec(noinline) bool __stdcall GetWindowCreatedWithDefaultPositions();
    __declspec(noinline) void* __stdcall GetKeyboardFunc();
    __declspec(noinline) void* __stdcall GetFrameMoveFunc();
    __declspec(noinline) void* __stdcall GetD3D9DeviceChangingFunc();
    __declspec(noinline) void* __stdcall GetD3D9DeviceCreatedFunc();
    __declspec(noinline) void* __stdcall GetD3D9DeviceResetFunc();
    __declspec(noinline) void* __stdcall GetD3D9DeviceLostFunc();
    __declspec(noinline) void* __stdcall GetD3D9DeviceDestroyedFunc();
    __declspec(noinline) void* __stdcall GetDeviceRemovedFunc();
    __declspec(noinline) void* __stdcall GetKeyboardFuncUserContext();
    __declspec(noinline) void* __stdcall GetD3D9DeviceChangingFuncUserContext();
    __declspec(noinline) void* __stdcall GetD3D9DeviceCreatedFuncUserContext();
    __declspec(noinline) void* __stdcall GetD3D9DeviceResetFuncUserContext();
    __declspec(noinline) void* __stdcall GetD3D9DeviceLostFuncUserContext();
    __declspec(noinline) void* __stdcall GetD3D9DeviceDestroyedFuncUserContext();
    __declspec(noinline) void* __stdcall GetTimerListPtr();
};

DECOMP_OFFSET_ASSERT(DXUTState, m_D3D9, 0x000);
DECOMP_OFFSET_ASSERT(DXUTState, m_D3D9Device, 0x004);
DECOMP_OFFSET_ASSERT(DXUTState, m_CurrentDeviceSettings, 0x008);
DECOMP_OFFSET_ASSERT(DXUTState, m_BackBufferSurfaceDesc9, 0x00C);
DECOMP_OFFSET_ASSERT(DXUTState, m_Caps, 0x02C);
DECOMP_OFFSET_ASSERT(DXUTState, m_HWNDFocus, 0x15C);
DECOMP_OFFSET_ASSERT(DXUTState, m_HWNDDeviceFullScreen, 0x160);
DECOMP_OFFSET_ASSERT(DXUTState, m_HWNDDeviceWindowed, 0x164);
DECOMP_OFFSET_ASSERT(DXUTState, m_AdapterMonitor, 0x168);
DECOMP_OFFSET_ASSERT(DXUTState, m_WinStyle, 0x16C);
DECOMP_OFFSET_ASSERT(DXUTState, m_ClientWidth, 0x170);
DECOMP_OFFSET_ASSERT(DXUTState, m_ClientHeight, 0x174);
DECOMP_OFFSET_ASSERT(DXUTState, m_Menu, 0x178);
DECOMP_OFFSET_ASSERT(DXUTState, m_WindowPlacement, 0x17C);
DECOMP_OFFSET_ASSERT(DXUTState, m_TopmostWhileWindowed, 0x1A8);
DECOMP_OFFSET_ASSERT(DXUTState, m_Minimized, 0x1A9);
DECOMP_OFFSET_ASSERT(DXUTState, m_Maximized, 0x1AA);
DECOMP_OFFSET_ASSERT(DXUTState, m_MinimizedWhileFullscreen, 0x1AB);
DECOMP_OFFSET_ASSERT(DXUTState, m_IgnoreSizeChange, 0x1AC);
DECOMP_OFFSET_ASSERT(DXUTState, m_Time, 0x1B0);
DECOMP_OFFSET_ASSERT(DXUTState, m_ElapsedTime, 0x1C0);
DECOMP_OFFSET_ASSERT(DXUTState, m_LastStatsUpdateTime, 0x1C8);
DECOMP_OFFSET_ASSERT(DXUTState, m_KeyboardHook, 0x1DC);
DECOMP_OFFSET_ASSERT(DXUTState, m_AllowShortcutKeysWhenFullscreen, 0x1E0);
DECOMP_OFFSET_ASSERT(DXUTState, m_AllowShortcutKeysWhenWindowed, 0x1E1);
DECOMP_OFFSET_ASSERT(DXUTState, m_AllowShortcutKeys, 0x1E2);
DECOMP_OFFSET_ASSERT(DXUTState, m_ClipCursorWhenFullScreen, 0x20E);
DECOMP_OFFSET_ASSERT(DXUTState, m_ShowCursorWhenFullScreen, 0x20F);
DECOMP_OFFSET_ASSERT(DXUTState, m_ConstantFrameTime, 0x212);
DECOMP_OFFSET_ASSERT(DXUTState, m_InsideMainloop, 0x219);
DECOMP_OFFSET_ASSERT(DXUTState, m_ExitCode, 0x21C);
DECOMP_OFFSET_ASSERT(DXUTState, m_DeviceLost, 0x222);
DECOMP_OFFSET_ASSERT(DXUTState, m_InsideDeviceCallback, 0x226);
DECOMP_OFFSET_ASSERT(DXUTState, m_DeviceObjectsCreated, 0x227);
DECOMP_OFFSET_ASSERT(DXUTState, m_DeviceObjectsReset, 0x228);
DECOMP_OFFSET_ASSERT(DXUTState, m_RenderingPaused, 0x22A);
DECOMP_OFFSET_ASSERT(DXUTState, m_PauseTimeCount, 0x22C);
DECOMP_OFFSET_ASSERT(DXUTState, m_Automation, 0x230);
DECOMP_OFFSET_ASSERT(DXUTState, m_InSizeMove, 0x231);
DECOMP_OFFSET_ASSERT(DXUTState, m_Active, 0x232);
DECOMP_OFFSET_ASSERT(DXUTState, m_WindowCreatedWithDefaultPositions, 0x233);
DECOMP_OFFSET_ASSERT(DXUTState, m_KeyPressed, 0x46D);
DECOMP_OFFSET_ASSERT(DXUTState, m_KeyboardFunc, 0x470);
DECOMP_OFFSET_ASSERT(DXUTState, m_MouseFunc, 0x488);
DECOMP_OFFSET_ASSERT(DXUTState, m_FrameMoveFunc, 0x48C);
DECOMP_OFFSET_ASSERT(DXUTState, m_D3D9FrameRenderFunc, 0x490);
DECOMP_OFFSET_ASSERT(DXUTState, m_D3D9DeviceChangingFunc, 0x494);
DECOMP_OFFSET_ASSERT(DXUTState, m_D3D9DeviceCreatedFunc, 0x498);
DECOMP_OFFSET_ASSERT(DXUTState, m_D3D9DeviceResetFunc, 0x49C);
DECOMP_OFFSET_ASSERT(DXUTState, m_D3D9DeviceLostFunc, 0x4A0);
DECOMP_OFFSET_ASSERT(DXUTState, m_D3D9DeviceDestroyedFunc, 0x4A4);
DECOMP_OFFSET_ASSERT(DXUTState, m_DeviceRemovedFunc, 0x4A8);
DECOMP_OFFSET_ASSERT(DXUTState, m_KeyboardFuncUserContext, 0x4B4);
DECOMP_OFFSET_ASSERT(DXUTState, m_D3D9FrameRenderFuncUserContext, 0x4C0);
DECOMP_OFFSET_ASSERT(DXUTState, m_D3D9DeviceChangingFuncUserContext, 0x4C4);
DECOMP_OFFSET_ASSERT(DXUTState, m_D3D9DeviceCreatedFuncUserContext, 0x4C8);
DECOMP_OFFSET_ASSERT(DXUTState, m_D3D9DeviceResetFuncUserContext, 0x4CC);
DECOMP_OFFSET_ASSERT(DXUTState, m_D3D9DeviceLostFuncUserContext, 0x4D0);
DECOMP_OFFSET_ASSERT(DXUTState, m_D3D9DeviceDestroyedFuncUserContext, 0x4D4);
DECOMP_OFFSET_ASSERT(DXUTState, m_Keys, 0x4D8);
DECOMP_OFFSET_ASSERT(DXUTState, m_KeysPrev, 0x5D8);
DECOMP_OFFSET_ASSERT(DXUTState, m_MouseButtons, 0x6D8);
DECOMP_OFFSET_ASSERT(DXUTState, m_TimerList, 0x6E4);

// ---------------------------------------------------------------------------
// DXUT Control / Dialog structures for control helper matches
// ---------------------------------------------------------------------------
struct DXUTDialogLite {
    u8 m_pad00;                                   // 0x00
    bool m_bKeyboardInput;                        // 0x01
};
DECOMP_OFFSET_ASSERT(DXUTDialogLite, m_bKeyboardInput, 0x01);

struct DXUTCheckBoxLite {
    struct Vtbl {
        void* slots[0x58 / 4];
    };
    Vtbl* lpVtbl;                                 // 0x00
    u8 m_pad04[0x14];                             // 0x04..0x17
    DXUTDialogLite* m_pDialog;                    // 0x18
    u8 m_pad1C[0x48];                             // 0x1C..0x63
    bool m_bChecked;                              // 0x64

    void __thiscall OnHotkey();
};
DECOMP_OFFSET_ASSERT(DXUTCheckBoxLite, m_pDialog, 0x18);
DECOMP_OFFSET_ASSERT(DXUTCheckBoxLite, m_bChecked, 0x64);

struct DXUTScrollBarLite {
    void* m_vtbl;                                 // 0x00
    u8 m_pad04[0x4E];                             // 0x04..0x51
    bool m_bDrag;                                 // 0x52

    bool __thiscall MsgProc(u32 uMsg, u32 wParam, long lParam);
};
DECOMP_OFFSET_ASSERT(DXUTScrollBarLite, m_bDrag, 0x52);

// Lua 5.1 GC / string structures (Game.dll 0x100d4910, 0x100d6380)
struct LuaGCObject {
    LuaGCObject* next;  // 0x00
    u8 tt;              // 0x04
    u8 marked;          // 0x05
};
DECOMP_OFFSET_ASSERT(LuaGCObject, marked, 0x05);

struct LuaGlobalState {
    u8 m_pad00[0x98];
    LuaGCObject* mt[9]; // 0x98 (NUM_TAGS = 9)
};
DECOMP_OFFSET_ASSERT(LuaGlobalState, mt, 0x98);

struct LuaStringSlice {
    const char* ptr;    // 0x00
    u32 len;            // 0x04
};
DECOMP_SIZE_ASSERT(LuaStringSlice, 0x08);

// Game.dll session/network helper structs (0x10005400, 0x1005bd30, 0x1005c360)
struct NetClockState {
    u8 m_pad00[0xB0];
    u32 m_uTimeMs;      // 0xB0
};
DECOMP_OFFSET_ASSERT(NetClockState, m_uTimeMs, 0xB0);

struct NetEventTarget {
    u8 m_pad00[0x24];
    u16 m_uId;          // 0x24
    u8 m_pad26[0xBA];
    u32 m_uLastTimeMs;  // 0xE0
};
DECOMP_OFFSET_ASSERT(NetEventTarget, m_uId, 0x24);
DECOMP_OFFSET_ASSERT(NetEventTarget, m_uLastTimeMs, 0xE0);

struct GameSessionInfo {
    u8 m_pad00[0x3C];
    u8 m_uFlags;        // 0x3C (bit 1 = multiplayer save)
};
DECOMP_OFFSET_ASSERT(GameSessionInfo, m_uFlags, 0x3C);

class DXUTComboBox {
public:
    DXUTComboBox() {}
    virtual ~DXUTComboBox();
    static void operator delete(void* p);
};

} // namespace wave38

#endif // DECOMP_GAME_WAVE38_HELPERS_H
