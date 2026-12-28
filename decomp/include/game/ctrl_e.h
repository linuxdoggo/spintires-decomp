#pragma once

#include "game/game_controls.h"

// ---------------------------------------------------------------------------
// game/ctrl_e - eight unowned combine:: controller/UI vtable slots.
//
// Seven targets are blocked on the LTCG-ABI wall and the eighth (3133 B) is not
// reconstructed; ctrl_e.cpp carries the per-VA evidence (first differing
// instruction, callee VA, wall class).  The classes are the
// real declarations from game/game_controls.h (GAME_LEVEL_CONTROL vtable
// 0xfd8dc, VEHICLE_PREVIEW_TINY 0xff9cc, VEHICLE_PREVIEW_ANIMATED 0xff954);
// the other three targets belong to classes declared by
// game/gameplay_medium.h (DEFAULT_VEHICLE_CONTROL, 0xfac8c),
// game/dialogs_menu.h (STAR_CONTROL, 0xfe684) and
// game/wheel_listener.h (combineWheelListener, 0x104c08).
// ---------------------------------------------------------------------------
