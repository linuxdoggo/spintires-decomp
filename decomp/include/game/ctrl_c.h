#pragma once

#include "game/game_controls.h"

// ---------------------------------------------------------------------------
// Controller/UI dialog slot code (Wave 49, unit game/ctrl_c).
// ---------------------------------------------------------------------------

// Dialog owner/manager object. 0x1002b5a0 is a 1292 B member that the two
// call sites at 0x10013dcb / 0x10013ddc reach with ECX = the owner (so
// __thiscall) and three stack arguments (callee-clean, no `add esp` in the
// caller).
struct DialogOwner {
    void Send(void* p, void* ctx, int flags);
};

// Singleton slot accessor (defined in game/wave39_leaves.cpp).
extern "C" void** __cdecl GetSlot_10013e10(); // 0x10013e10
