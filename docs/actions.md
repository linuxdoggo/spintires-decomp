# In-world action prompts and the advanced-action panel

Implementation spec recovered from `Spintires/SpinTires.exe` (image base
`0x400000`). All addresses are **RVAs** (VA = RVA + `0x400000`); the matching
decompiler listings are `analysis/SpinTires.exe/pseudocode/<rva>.c`.
No original module was executed. x87 `ftol` calls appear in Ghidra output as
`FUN_008bac20()` with no arguments; the real operands were recovered from the
disassembly at the call sites (e.g. `0xb8f1e3..0xb8f212`).

This note covers the two related systems that produce in-world actions:

1. **Advanced-action panel** (`00710880`, `00713030`, `00715cc0`, with
   `00713730`/`00713c00`): a HUD list of buttons opened by the **Advanced**
   control. It selects mechanisms, fuel/repair donors, winch release/steering,
   trailer detach, load drop and change-truck mode.
2. **World prompt cards** (`007813c0` + `0078dfb0`): screen-space prompt cards
   over nearby trucks for fuel, repair and change truck, plus the world-marker
   prompts handled directly in `0078dfb0` (winch sockets, active-truck winch
   release, trailer attach, load pickup, load ownership).

The current native port's convenience keys (`E`, `T`, `Q`, `Shift+Q`, …) are
**not** what these functions use. The original interactions here are the
`Advanced` control plus left-mouse clicks on HUD widgets, prompt cards and
world markers.

## 1. Input triggers and action IDs

`Game.dll`/the EXE control table (`0x00cb5c64`, `0x00cb5c90`,
`0x00cb5cf0`, `0x00cb5d10`) maps input action indices to UI labels. The
relevant action is:

| Input action id | UI label | Control name |
|---:|---|---|
| `0x0e` (14) | `ui_advanced_mode` = "Advanced mode" | `"Advanced"` (`0x00c408a0`, `0x00c408ac`, `0x00c40c80`) |

Triggers recovered in the five functions:

| Trigger | Where | Effect |
|---|---|---|
| `Advanced` input edge (`FUN_00af89e0(0xe)`, `b13d3e`) | `00713c00` | Toggles the master `game_advanced` widget `+0x21` (panel visible/active). |
| Left-click on a widget rectangle | `00715cc0` via `FUN_00a6c060` | Toggles/clicks panel buttons (`+0x29` click flag). |
| Left-click on a world prompt card | `0078dfb0` `0xb8edb6..` | Performs fuel/repair/change-truck for the prompt under the cursor. |
| Left-click on a world marker | `0078dfb0` `0xb8fa89..` | Winch socket selection, active-truck winch release, trailer attach, load pickup, ownership ask. |
| Character keys `'3'`, `'4'`, `'5'`, … | `00713c00` `b13fed`, `b140ed`, `b14290` | Toggles mechanism entries (labels are built as `"3. <name>"`, `"4. <name>"`, …). Scancode/character is stored in each mechanism entry (`+0x28`, `+0x30`, `+0xd`). |
| Wheel/extra input deltas (`input+0xb8+2/+3`) | `00713c00` `b13d59..b13db5`, `b13f59..b13f89` | Increments the mechanism/action selection cursor `manager+0x24c` modulo `manager+0x250`; the second delta/confirm flag toggles the matching mechanism entry. |

No keyboard key is consumed by the fuel/repair/change-truck prompt cards, and
no right-click path exists in these functions. Winch **pulling** uses the
normal `WinchPull` gameplay control (action id `6`, `ui_winch_pull` = "Winch
Pull") outside these five functions.

The default key assigned to the `Advanced` control is user configuration and
is **not present in the supplied workspace files** (`Spintires/User` only has
`BaseConfig.xml` with the System section); only the control name/action id and
the default-less Controls loader (`006f7890`, `006f9120`) are in the binary.
Any port binding for "Advanced" is therefore a chosen key, not a recovered
default.

## 2. Constants, radii and screen-space thresholds

| Constant VA | RVA | Type | Value | Use |
|---:|---:|---|---:|---|
| `0x00c50b50` | `0x850b50` | float | `12.0` | Fuel/repair prompt radius when change-truck mode is off. |
| `0x00c4fa44` | `0x84fa44` | float | `20.0` | Change-truck prompt radius; truck proximity-unlock radius; distant truck label radius. |
| `0x00c57190` | `0x857190` | double | `20.0` | Half-extent multiplier of the candidate query box (`±20 m` around active truck XZ, basis `0x00cb38f0/0x00cb38f4`, default 1.0). |
| `0x00c57028` | `0x857028` | double | `0.8` | Trailer-attach maximum horizontal hitch-point distance (m); also used as UI scale factor. |
| `0x00c56ea0` | `0x856ea0` | double | `0.9` | `*param_8 = 0.9 * radius` when prompts are shown. |
| `0x00c578c0` | `0x8578c0` | double | `0.018` | Cursor hover radius as a fraction of `min(screenW, screenH)` for trailer markers and winch-truck markers. |
| `0x00c578b8` | `0x8578b8` | double | `0.012` | Same for load-area markers. |
| `0x00c572b8`/`0x00c57858` | `0x8572b8`/`0x857858` | float/double | `2.0` / `0.024` | Screen radius for load-area/active-truck winch-release markers (`0.024 * minDim`). |
| `0x00c578b0` | `0x8578b0` | float | `0.72` | UI size scalar used for active-truck winch release marker. |
| `0x00c56f68`, `0x00c575b0`, `0x00c571a8`, `0x00c56eb8` | — | double | `64`, `400`, `200`, `100` | Prompt-card screen-rect culling: skip if width or height `< 64 px`; if width `> 400 px` recenter to `±200`; if height `> 200 px` recenter to `±100` (see §4.3). |
| `0x00c56d68` | `0x856d68` | double | `0.5` | Halving in midpoint math. |
| `0x00c56e64` / `0x00c56e60` | — | float | `FLT_MAX` / `-FLT_MAX` | Screen-rect min/max init and prompt depth init. |
| `0x00c53214` | `0x853214` | float | `10.0` | Separate uncloaking label radius in `0078dfb0` (not an action radius). |
| `0x00c52fb4` | `0x852fb4` | float | `3.0` | Input hold-time / widget repeat threshold; also gates the marker-prompt block in `0078dfb0`. |

Distance rules:

* **World prompt cards (`007813c0`)**: XZ only, `sqrt(dx*dx + dz*dz) <= radius`
  (**inclusive**); Y is ignored. Radius is `20.0` in change-truck mode and
  `12.0` in fuel/repair mode.
* **Proximity unlock (`0078dfb0` `b8e36c..b8e574`)**: XZ only,
  `sqrt(dx*dx + dz*dz) < 20.0` (**strict**). Runs before the prompt block in
  the same frame and inserts every driveable locked truck into the player's
  unlocked map (`player+0x9c`).
* **Candidate vector for all of the above**: `FUN_00ae62a0` around the active
  truck's world XZ with half-extents `±20.0 m` (`0x00cb38f0 * 20.0`,
  `0x00cb38f4 * 20.0`). This is a square prefilter; the circle test above is
  applied later inside `007813c0`. The same vector is reused by `0078dfb0`
  for unlocking, prompt-target lookup by asset id, trailer attach lookup and
  winch-socket actor lookup.

## 3. Advanced-action panel

### 3.1 Object model

`00713730` constructs the action-manager object (`manager`, `this` in
`00710880`/`00715cc0`). Important state:

| Field | Meaning |
|---:|---|
| `manager+0x1a4` | Master `game_advanced` button (`- Advanced -`). `+0x21` = panel open/active. |
| `manager+0x1a0` | `game_start_engine` hint button (shown only while engine off). |
| `manager+0x298` | `game_stop_engine` button (shown only while engine running). |
| `manager+0x28c` | `game_advanced_change_truck` button (always created; `+0x21` toggle). |
| `manager+0x290` | `game_advanced_load_drop` button (exists if truck/trailer has load addon). |
| `manager+0x294` | `game_advanced_trailer_detach` button. |
| `manager+0x234` | `game_winch_release` button ("Release"). |
| `manager+0x238/23c/240/244` | Winch-truck steering: left, right, auto, mode toggle. |
| `manager+0x260..0x26c` | Fuel donor widget vector (`stride 0xc`, `+0x26c` header y). |
| `manager+0x27c..0x288` | Repair donor widget vector (`stride 0xc`, `+0x288` header y). |
| `manager+0x1e8/1ec` | Mechanism action entries (`stride 0x30`; widget, label, hotkey `+0x28`, unique id `+0x2c`). |
| `manager+0x204/208` | Mechanism radio entries (`stride 0x14`; hotkey `+0xd`, unique id `+0x10`). |
| `manager+0x220/224` | Mechanism action+restore entries (`stride 0x38`; hotkey `+0x30`, unique id `+0x34`). |
| `manager+0x24c` | Selected/hotkey mechanism index; `manager+0x250` count. |
| `manager+0x19c` | Winch-truck mode: `1` = acceleration, `0` = pull. |
| `manager+0x19d` | Winch-truck auto-steer toggle (default `1`). |
| `manager+0x2c0` | Start-engine button cooldown timer (seconds, decremented by dt). |
| `manager+0x50` | Control-map pointer used by `FUN_00a6f560(controlMap, "Advanced")`. |

Widget structure (`0x34` bytes, `FUN_00a6a560`):

| Offset | Meaning |
|---:|---|
| `+0x10..+0x1c` | Screen rect: left, top, right, bottom (hit test inclusive). |
| `+0x20` | Visible. |
| `+0x21` | Toggled/active state (the byte read by `00713030` and written by `00713c00`/`00715cc0`). |
| `+0x22` | Enabled/clickable (`FUN_00a6c060` ignores disabled widgets). |
| `+0x24` | Text colour (`0xffff0000` for red/disabled, `0x00ff0000`? see layout). |
| `+0x28` | Hovered, set by hit test. |
| `+0x29` | Clicked (release inside pressed widget), consumed/cleared by `00715cc0`. |
| `+0x2a` | Short-click flag. |
| `+0x2b` | Pressed/down flag. |
| `+0x30` | Held time. |

`FUN_00a6c060(container, cursor, pressPhase, releasePhase)` implements the hit
test: it scans the container's widget vector in order, stops at the first
visible/enabled widget containing the cursor (inclusive rect), sets `+0x28`,
tracks `+0x2b`, and on release inside a previously pressed widget sets
`+0x29`.

### 3.2 Panel builder — `00710880`

Called every frame the panel is active (and also from `00713030`). It walks the
active actor's **equipment list** (`FUN_00ae5d30(activeActor, 1)`): the active
truck's own physics object (`actor+8`), every addon object in `actor+0x12c`,
then the same for the attached trailer (`actor+0x458`) once. This is also the
list indexed by the fuel/repair output indices.

Builder order/sections (bottom-up y layout; heights `0x24`, `0x38`, `0x48`):

1. **Mechanisms / addon controls** (per equipment object):
   * equipment `+0x1b0` vector (stride `0x3c`) → `manager+0x1e8` (stride
     `0x30`): label from `game_<name>` (localized via
     `FUN_00af57d0(name, "game_")`), activated state from entry `+0x38`.
   * equipment `+0x1c8` vector (stride `0x4c`, entries with byte `+0x48 == 0`)
     → `manager+0x204` (stride `0x14`): radio-style widgets; `+0x22` enabled
     when entry `+0x44 != -1`.
   * equipment `+0x1e0` vector (stride `0x54`) → `manager+0x220` (stride
     `0x38`): creates the main `game_<name>` widget and the companion
     `game_mechanism_restore` ("restore") widget. Two widgets are appended to
     the widget list; restore widget stores the main widget's text.
   * Hotkey labels are assigned sequentially from `'3'` upward in reverse
     vector order (`00710880` `b12000..b126c0`).
2. **Engine auxiliary buttons** (`00710880` lines 155-465):
   * `local_315 = (timer<=0.0001) ? (activeActor+0x3fc & 1) : 0`. Here
     `activeActor+0x3fc & 1` is the engine-running/active bit used by both
     engine hints and winch-release teardown.
   * If bit is set: creates `game_stop_engine` widget, stores at
     `manager+0x298`.
   * Else: creates `game_start_engine` widget at `manager+0x1a0` (enabled while
     `manager+0x2c0 <= 0.0001`).
3. **Fuel donor list** (`manager+0x260`, header `game_advanced_fuel` = "Fuel:"):
   for each equipment object that is **not** the active truck's own physics
   object (`equipment != *(activeActor+8)`) and has
   `*(float*)(equipment+0x31c) != 0` (fuel capacity):
   * label = `assets_<name> (%d liters)` where `%d = ROUND(fuel+0x318)`
     (`game_liters` = "liters").
   * entry `{widget*, equipment_index, rounded_units}` in the `+0x260` vector
     (stride `0xc`). Entries are created bottom-up.
4. **Repair donor list** (`manager+0x27c`, header `game_advanced_repair` =
   "Repair:"): same equipment walk, excluding active truck's own object,
   requiring `*(uint*)(equipment+0x324) != 0` (repair capacity):
   * label = `assets_<name> (%d pts)` where `%d = *(uint*)(equipment+0x320)`
     (`game_points` = "pts").
   * entry `{widget*, equipment_index, rounded_units}` in `+0x27c`.
5. **Winch / winch-truck controls** (`00710880` lines 1160-1432):
   * `local_2dc` is resolved from the winch/linked-actor chain:
     `target = activeActor+0x4e8`, or from `FUN_00ae4c20` over the trailer;
     then `local_2dc = target+0x454` if that is a driveable actor (gear count
     not 0/2), otherwise `local_2dc = target`.
   * If winch is attached to the active truck or anywhere in its trailer chain
     (`(actor+0x4e8 || actor+0x4d8)` recursively via `FUN_00ae5ca0`), create
     `game_winch_release` ("Release") at `manager+0x234`.
   * If `local_2dc != 0` and driveable, create Winch-truck section:
     * `manager+0x244`: mode widget, label `game_advanced_mode_pull` ("pull")
       when `manager+0x19c == 0`, else `game_advanced_mode_acceleration`
       ("accel"); starts active (`+0x21 = 1`).
     * `manager+0x234` is re-laid out beside it (width `0xfc`).
     * `manager+0x238` = `game_advanced_steer_left` ("left"),
       `manager+0x23c` = `game_advanced_steer_right` ("right"),
       `manager+0x240` = `game_advanced_steer_auto` ("auto", initial
       `+0x21 = manager+0x19d`).
     * `manager+0x230` stores the section y for the legend label
       `game_advanced_winch_steer` = "steer:".
   * `manager+0x248` = Winch / Winch-truck section header y (the legend picks
     `game_advanced_winch` "Winch:" or `game_advanced_winch_truck`
     "Winch truck:" depending on whether the steering widgets exist).
   * If `activeActor+0x458 != 0` (trailer attached) and
     `*(char*)(*(activeActor+0x458)+0x480) != 0` (trailer allows detaching;
     the `TrailerCanDetach` XML flag): create
     `game_advanced_trailer_detach` ("Detach trailer") at `manager+0x294`.
   * Loop `uVar18 = 0,1` over active actor and its attached trailer
     (`activeActor+0x458`): if any addon instance in `actor+0x12c` has
     `FUN_00b06050(addon) != 0` (reads XML `LoadPoints`), create one
     `game_advanced_load_drop` ("Drop load") at `manager+0x290` and stop
     searching.
   * Always create `game_advanced_change_truck` ("- Change Truck -") at
     `manager+0x28c`.
6. **Section headers** (used by the help legend in `00713c00`):
   `manager+0x1f4 > 0` → `game_advanced_actions` ("Actions:");
   `manager+0x210 > 0` → `game_advanced_move` ("Move:");
   `manager+0x22c > 0` → `game_advanced_mechanisms` ("Mechanisms:");
   `manager+0x230 > 0` → `game_advanced_winch_steer` ("steer:");
   `manager+0x26c > 0` → `game_advanced_fuel` ("Fuel:");
   `manager+0x288 > 0` → `game_advanced_repair` ("Repair:");
   `manager+0x248 > 0` → `game_advanced_winch` ("Winch:") when none of
   `+0x238/23c/240/244` exist, otherwise `game_advanced_winch_truck`
   ("Winch truck:").

If the active mode is off (`*(manager+0x1a4)+0x21 == 0`), or the equipment name
list / `local_315` / flag state matches the cached values in
`manager+0x1cc`, `manager+0x260/27c` and `manager+0x234/238/23c/240/244`,
`00710880` returns early without rebuilding.

### 3.3 Active-action query — `00713030`

Signature: `ecx = manager`, `eax = &changeTruckFlag`, stack args
`&fuelIndex, &repairIndex`. Exact order:

```c
00710880(manager);                 // rebuild panel
*fuelIndex   = -1;
*repairIndex = -1;
*changeFlag  = 0;
if (manager->changeTruckWidget && manager->changeTruckWidget->active) {
    *changeFlag = 1;
    return;                        // fuel/repair outputs remain -1
}
for (entry in manager->fuelWidgets)   // +0x260, stride 0xc
    if (entry.widget->active) *fuelIndex = entry.index;
for (entry in manager->repairWidgets) // +0x27c, stride 0xc
    if (entry.widget->active) *repairIndex = entry.index;
```

Consequences:

* Change-truck mode always has `fuelIndex == repairIndex == -1` and flag `1`.
* Fuel mode has `fuelIndex >= 0`, `repairIndex == -1`, flag `0`.
* Repair mode has `fuelIndex == -1`, `repairIndex >= 0`, flag `0`.
* If both are idle and change-truck is off, all outputs are default and
  `0078dfb0` skips prompt generation.
* If several widgets in one vector are somehow active, the last active entry
  wins (overwrites output in loop order).

### 3.4 Panel click handling — `00715cc0`

`00715cc0(manager)` returns a boolean "cursor consumed by UI" (`local_b5`) and
early-outs if `manager+0x4c == 0`. It performs:

1. Cursor position + UI hit testing on the main panel/overlay containers
   (`FUN_00b0dfd0` + `FUN_00a6c060` with manager `+0x1a8` and `+0x29c`).
2. Master toggle `+0x1a4`: if `+0x29` clicked, toggle `+0x21` and clear
   `+0x29/+0x2a/+0x2b`.
3. Start-engine button `+0x1a0`: if clicked, clear click bytes and call
   `FUN_00b0dd00(manager)` (if timer `<=0.0001` and engine bit clear, set
   `activeActor+0x3cc = 1` and timer `manager+0x2c0 = 1.0`).
4. If master toggle is off or `manager+0x18c == 0`, stop here.
5. Rebuild via `FUN_00b10880(manager)` and hit-test the action widget container
   `manager+0x29c` with `FUN_00b0dfd0/FUN_00a6c060`.
6. Process clicked widgets in this order (each clicked widget has
   `+0x29/+0x2a/+0x2b` cleared):
   * **Mechanism action vector `+0x1e8` (stride `0x30`)**: toggle widget
     `+0x21`; call `FUN_00b13360(entry+4, label, newState)` (mechanism
     open/close feedback; emits `game/action_open`/`game/action_close`)—same
     code runs when `00713c00` triggers the entry by hotkey.
   * **Mechanism action/restore vector `+0x220` (stride `0x38`)**: toggle main
     widget; when now active, call `FUN_00b0e9c0(entry[3], label, 1)`; write
     `activeActor+0xe4 = 0`; clear all other main widgets in this vector;
     dispatch `game/rescue` at the active actor position. (Restore widgets are
     the paired child widgets created by `00710880`.)
   * **Mechanism radio vector `+0x204` (stride `0x14`)**: toggle clicked
     widget and force every other widget in this vector to `+0x21 = 0`; also
     reprocess if the radio selection changed elsewhere.
   * **Change-truck `+0x28c`**: if clicked, toggle `+0x21`, set `cVar1` so
     other action clicks this frame are forced inactive.
   * **Fuel vector `+0x260`**: if clicked and no change-truck click already set
     `cVar1`, toggle widget active, set `cVar1 = 1`, record clicked index
     (`local_bc`); otherwise force widget `+0x21 = 0`.
   * **Repair vector `+0x27c`**: same with `local_c0`.
   * If `cVar1 != 0`: clear every fuel widget except `local_bc` and every
     repair widget except `local_c0`. Fuel and repair selections are therefore
     mutually exclusive; change-truck remains a separate toggle (but wins in
     `00713030`).
   * **Winch-truck / steering group `+0x238/+0x23c/+0x240/+0x244`** (only if
     any non-null):
     * `+0x240` clicked: toggle `+0x21`, toggle `manager+0x19d` (auto-steer).
     * `+0x244` clicked: toggle `+0x21`, flip `manager+0x19c`, show message
       `game_advanced_mode_acceleration` ("accel") when now `1`, else
       `game_advanced_mode_pull` ("pull").
     * `+0x238` or `+0x23c` clicked: clear click bytes, set `+0x240` active
       `0`, set `manager+0x19d = 0` (manual steering cancels auto-steer).
   * **Winch release `+0x234`**: if clicked, tear down winch/rope state on the
     active actor (see §5.2) and dispatch `game/winch_remove` at active actor
     position.
   * **Load/drop `+0x290`**: if clicked, for `actor = activeActor` then
     `activeActor+0x458` (if non-null): walk `actor+0x12c` addon instances;
     for each addon with `FUN_00b06050(addon) != 0` (`LoadPoints`), call
     `FUN_00b03be0(addon, dt)` (spawns dropped cargo models from the addon's
     `LoadAddons` XML), call `FUN_00ae7300(actor, index)` (removes the load
     addon/unloads it), reset index to 0, and dispatch `game/logs_load` at
     the actor position.
   * **Trailer detach `+0x294`**: if clicked, call `FUN_00aeee00(activeActor)`
     (detach constraint cleanup), then
     `FUN_00b0cfe0(activeActor, -1, FUN_00b03be0, dt)` (detaches attached
     trailer and invokes the drop callback on the trailer's load addons), and
     dispatch `game/trailer_remove` at active actor position.
   * **Stop engine `+0x298`**: if clicked, if engine bit
     `activeActor+0x3fc & 1` is set clear bit 0, set
     `activeActor+0x3e0 = 0`, `activeActor+0x3cc = 0`; then (if winch attached
     to active actor or chain) tear down winch and dispatch
     `game/winch_remove`; clear click bytes.

### 3.5 Keyboard/panel update — `00713c00` (supporting behavior)

* `FUN_00af89e0(0xe)`: on edge, toggle master widget `manager+0x1a4+0x21`;
  when off, releases the panel's control capture.
* Creates/maintains `game_start_engine` hint (`+0x1a0`) when engine bit is
  clear; timer hides it.
* Rebuilds with `00710880`, then while panel active processes mechanism
  hotkeys: for each mechanism entry if its hotkey byte is non-zero and
  `FUN_00a453c0(hotkey)` reports a key press (or the wheel-selected entry
  matches with the wheel-confirm flag), it toggles widget `+0x21` and runs
  the same `FUN_00b13360`/`FUN_00b0e9c0` call used by mouse clicks.
* Mouse wheel over the input state increments `manager+0x24c` modulo
  `manager+0x250`; a second wheel/confirm edge is stored as byte `[esp+0x2b]`.
* Renders the legend strings `game_advanced_actions` ("Actions:"),
  `game_advanced_move` ("Move:"), `game_advanced_mechanisms` ("Mechanisms:"),
  `game_advanced_winch_steer` ("steer:"), `game_advanced_fuel` ("Fuel:"),
  `game_advanced_repair` ("Repair:"), `game_advanced_winch` ("Winch:") or
  `game_advanced_winch_truck` ("Winch truck:"), each only when the
  corresponding widget/header exists.
* Non-winching `game_advanced_winch` status text and `game_status_winch`
  display are also driven from here (status HUD, not action logic).

## 4. World prompt cards — `007813c0` and `0078dfb0`

### 4.1 Call site and mode selection (`0078dfb0` `b8ecbf..b8edb6`)

Runs while `manager = *(player+0x120)+4`? More precisely `0078dfb0` reads
`manager = *(local_9cc+0xd)` (the same action manager used by `00713700`),
and proceeds only if:

1. `manager != 0` and master widget `*(manager+0x1a4)+0x21 != 0` (panel open),
2. active actor `*(param_1+4) != 0`,
3. the action manager is active for the local player (`*(char*)(local_984+8)==0`,
   `local_984 = *FUN_00402c30()`).

It queries `00713030(&fuelIdx, &repairIdx, &changeFlag)`. If
`fuelIdx == -1 && repairIdx == -1 && changeFlag == 0`, it skips the entire
prompt block.

Otherwise:

```c
float radius = changeFlag ? 20.0f : 12.0f;   // 0x00c4fa44 / 0x00c50b50
*param_8    = 0.9f * radius;                 // 0x00c56ea0
*param_9    = 0.8f * radius;                 // 0x00c57028
*param_10.. = activeActor world position;    // local_830/local_82c/local_828
FUN_00b813c0(activeActor, candidates, radius, fuelIdx, repairIdx, changeFlag);
```

Because `00713030` returns early when the change-truck widget is active,
`changeFlag == 1` implies `fuelIdx == repairIdx == -1`, so modes are disjoint:

| Mode | `fuelIdx` | `repairIdx` | `changeFlag` | Radius |
|---|---:|---:|---:|---:|
| Change truck | `-1` | `-1` | `1` | `20.0 m` |
| Fuel | `>=0` (equipment index) | `-1` | `0` | `12.0 m` |
| Repair | `-1` | `>=0` (equipment index) | `0` | `12.0 m` |

### 4.2 Eligibility inside `007813c0`

Inputs: `param_1 = activeActor`, `param_2 = container with candidate actors`
(filled by `FUN_00ae62a0` ±20 m box), `param_3 = radius`,
`param_4 = fuelIdx`, `param_5 = repairIdx`, `param_6 = changeFlag`.

Candidate pool:

* Vector entries `param_2->vec[0..n-1]` (world actors in the ±20 m box), plus
* if `DAT_00ccc4ac != 0 && param_6 == 0` (not change-truck mode), up to 3
  co-op player slots (`DAT_00ccc4ac` + slot*0x68, structure at `+8` or
  `+0x274` depending on flag). Each slot's vehicle list `+0xc` (stride 4)
  contributes records (`0x68` bytes) that are appended to local arrays with
  their slot index (`0..2`) as station index. Records with int at `+0x184 ==
  0` or byte at `+0x2c != 0` are skipped. Co-op rows are **not** distance
  filtered; `param_6 == 1` omits them entirely.

For each world candidate actor `A`:

1. Reject if `gearCount(A) == 0 || gearCount(A) == 2`, where
   `gearCount = (*(A+0xc)+0x4c - *(A+0xc)+0x48)/4`. These are trailers /
   non-driveable objects.
2. Mode filter (checked in this order):
   * `fuelIdx != -1`: require `floor(*(float*)(*(A+8)+0x31c)) >= 1`
     (candidate fuel capacity at least 1 litre). Skip otherwise.
   * else if `repairIdx != -1`: require `*(int*)(A+0xb4) != 0` (candidate
     structural damage capacity non-zero). Skip otherwise.
   * else (change-truck): require `A != activeActor` (skip current truck).
3. World-distance filter: compute candidate world X/Z from its transform
   (`FUN_00ae7bb0`: `+0x30` X, `+0x38` Z), compare
   `sqrt((Ax - Px)^2 + (Az - Pz)^2) <= radius` using float; Y is ignored.
   Co-op records skip the gear/distance tests and go straight to the prompt
   text/rect build using their own stored transform/box.

Prompt card building (for accepted candidate):

* Copies candidate 8-corner AABB (`*(candidate+8)+0x50` → min/max 6 floats at
  `+0x48..+0x5c`) through the candidate world matrix, projects corners to
  screen (camera transform `FUN_00431090`), tracks screen min/max X/Y and
  depth. If projected width `< 64 px` or height `< 64 px`, the card is
  skipped. Width `> 400 px` is recentered to `±200 px`; height `> 200 px` is
  recentered to `±100 px`.
* Builds text (all labels localized through `FUN_00af5a50`):

| Mode | Main label (`wstring` at card `+0x04`) | Action label (`wstring` at card `+0x20`) | Clickable `+0x51` |
|---|---|---|---|
| Fuel (`fuelIdx != -1`) | `assets_<target> (C/L liters)` where `C=ftol(*(float*)(target+8+0x318))`, `L=ftol(*(float*)(target+8+0x31c))` | donor = equipment list entry `[fuelIdx]`. If `ftol(donor+0x318) < 1`: `assets_<donor> is empty!` (`game_truck_fuel_empty`). Else if target fuel `>=` capacity (`float` compare): `Fully fueled!` (`game_truck_fuel_full`). Else `Fuel up N liters?` (`game_truck_fuel_prompt`) with `N = min(L-C, ftol(donor+0x318))`. | `1` only in the "Fuel up" branch; `0` for empty/full. |
| Repair (`repairIdx != -1`) | `assets_<target> (damaged D/M)` where `D=*(int*)(target+0xb0)`, `M=*(int*)(target+0xb4)` | donor = equipment list entry `[repairIdx]`. If `*(uint*)(donor+0x320) < 1`: `assets_<donor> is empty!` (`game_damage_empty`). Else if target damage `D == 0`: `Fully repaired!` (`game_damage_full`). Else `Repair?` (`game_damage_prompt`). | `1` only in "Repair?" branch; `0` for empty/full. |
| Change truck (`-1,-1`) | `assets_<target>` | empty string | `1` |
| Co-op/player-slot row (`param_6==0`) | Same fuel/repair text using the slot vehicle record's stored fuel/damage/name; change-truck never sees these rows | same rules | same rules; `+0x54 = slot index (0..2)` |

Notes:

* `ftol` is truncation toward zero (`FUN_008bac20`); capacity and current
  values are floats/ints as shown. For fuel clickability this means a truck
  with `<1 L` still reads as empty; for donor fuel the addon's current fuel
  must be `>=1 L`.
* Repair eligibility in step 2 uses the candidate's damage capacity `+0xb4`;
  the donor must separately have repair points (`+0x320 >= 1`) to be clickable.
* For world prompts the card's `+0x54` is `-1`; for co-op/player-slot rows it
  is the player-slot index.
* For world prompt cards the following per-candidate scratch values are built
  during the loop but **not** stored in the 0x58-byte card: fuel current/cap,
  damage current/cap, z-depth, projected rect. The click handler re-reads the
  target actor's fields after resolving the card id.

Card record (`DAT_00ccd5e8` vector, stride `0x58`, pushed via `FUN_00411ff0`;
the vector is rebuilt each frame):

| Offset | Type | Meaning |
|---:|---|---|
| `+0x00` | `u16` | Candidate asset id `*(u16*)(*(actor+8)+0x48)` (or co-op record id) |
| `+0x04` | `std::wstring` (0x1c) | Main label (`assets_<name> …`) |
| `+0x20` | `std::wstring` (0x1c) | Action label (or empty) |
| `+0x3c` | float | Screen rect left |
| `+0x40` | float | Screen rect top |
| `+0x44` | float | Screen rect right |
| `+0x48` | float | Screen rect bottom |
| `+0x4c` | float | Depth/pick key (initialized `FLT_MAX`; lower wins) |
| `+0x50` | `u8` | Hovered flag (set by `0078dfb0` hit test) |
| `+0x51` | `u8` | Clickable flag |
| `+0x52..0x53` | — | padding |
| `+0x54` | int | Station/player slot index (`-1` = in-world actor) |

### 4.3 Prompt hit test and click (`0078dfb0` `b8edbe..b8f58e`)

Hit test (`b8edbe..b8f1b0`):

* If `*param_5 == 0` or `*(char*)(local_984+8) != 0` (cursor not in world /
  UI owns cursor), skip click handling.
* For every card, require cursor **strictly** inside:
  `xmin < cursor.x < xmax` and `ymin < cursor.y < ymax`
  (`b8ee20..b8eeac`). Among containing cards choose the one with the smallest
  `+0x4c` depth (`uStack_9e0` index; initialized `FLT_MAX`).
* Mark the chosen card hovered: `*(u8*)(card+0x50) = 1`.
* If `card+0x51 == 0` or `param_4 == 0` (primary click not pressed): do not
  execute, but still clear `*param_5` if a card was hovered? Actually the
  `+0x51`/click guard branches to `b8f588`/`b8f58e`; if a click happened the
  handler consumes `*param_5 = 0` at entry.

Resolve card target (`b8ef04..b8f1a3`):

* Create a fresh equipment container `FUN_00ae5d30(activeActor, 1)` for the
  donor index lookup.
* If `card+0x54 == -1`: search the ±20 m candidate vector for an actor whose
  short id `*(u16*)(*(actor+8)+0x48) == card.id`. If found (`targetActor`):
  read:
  * world position from target transform `+0xa0..+0xb4` (scratch),
  * target fuel current `*(float*)(target+8+0x318)`, fuel capacity
    `*(float*)(target+8+0x31c)`,
  * target damage current `*(int*)(target+0xb0)`, damage capacity
    `*(int*)(target+0xb4)`.
  If not found, target pointer stays 0 (no local update).
* Else (`card+0x54 >= 0`, co-op/player slot): locate slot record
  `slot*0x68` in `DAT_00ccc4ac` (base `+8` if `*slot == 0`, else `+0x274`),
  iterate its vehicle records at `+0xc` to find id match; copy its stored
  transform/position, fuel cur/cap, damage cur/cap, and set
  `targetActor = 0` (network/station path). If no matching record found jump
  to cleanup (`b8f19f`).

Fuel action (`fuelIdx != -1`, `b8f1e3..b8f35c`):

```
donor   = equipment[fuelIdx]
A       = ftol(donor.fuelCurrent)            // donor+0x318
B       = ftol(target.fuelCurrent)           // from resolved target
C       = ftol(target.fuelCapacity)
amount  = min(A, C - B)
if (amount <= 0) return
if (targetActor != 0) {
    setFuel(targetActor+8, B + amount)       // FUN_00ad2470 clamps to capacity
} else if (card.slotIndex != -1) {
    FUN_00b3bd70(card.slotIndex, card.id, amount, 0)
    FUN_00b36930(amount, 0)
}
setFuel(donor, A - amount)
append "Fueled %d liters" (game_fuel_fueled, amount) to notification buffer
FUN_00b7b8c0(notification, 1, 0xffffff)       // white notification with icon 1
FUN_00b0e850(manager)                         // refresh fuel HUD
if (amount > 5) dispatch game/fuel at active actor position
```

Repair action (`repairIdx != -1`, `b8f364..b8f4cb`):

```
donor   = equipment[repairIdx]
amount  = min(*(uint*)(donor+0x320), target.damageCurrent)
if (amount <= 0) return
if (targetActor != 0) {
    newDamage = target.damageCurrent - amount
    FUN_00ae4b10(targetActor, newDamage)      // stores damage + performance factor
    FUN_00ae6610(targetActor)                 // propagate/update linked state
} else if (card.slotIndex != -1) {
    FUN_00b3bd70(card.slotIndex, card.id, 0, amount)
    FUN_00b36930(0, amount)
}
newDonorPts = donor+0x320 - amount
donor+0x320 = min(newDonorPts, donor+0x324)
append "Repaired %d damage" (game_damage_repaired, amount)
notification + FUN_00b0dbf0(manager)          // refresh damage HUD
dispatch game/repair at active actor position
```

Change-truck action (`fuelIdx == -1 && repairIdx == -1`, `b8f19f..b8f1b5`):

* If `targetActor` (for a world card) is non-zero: store
  `pendingChangeId = (short)*(u16*)(*(targetActor+8)+0x48)` (`local_95c`).
* Co-op rows are never produced in change-truck mode, so no station path here.

Prompt-card notifications/events:

* The notification string buffer `local_954` is appended (`"\n"` between
  entries) and displayed once after all marker prompts via
  `FUN_00b7b8c0(text, 1, 0xffffff)` (`b90...`), then cleared.
* `game/fuel` is only dispatched for fuel transfers `amount > 5`; `game/repair`
  is dispatched for successful repair; both at active actor position with
  zero velocity parameters via `FUN_00af7cb0`.

End-of-frame pending change (`b91643..b9165a`):

```c
if (pendingChangeId != -1) {
    for (actor in candidateVector)
        if (*(u16*)(*(actor+8)+0x48) == pendingChangeId) {
            FUN_00b8d9a0(player, actor, 0);   // set active truck
            FUN_00af7cb0("game/change_truck", &DAT_00cb3918, 0, 0);
            break;
        }
}
```

`FUN_00b8d9a0` inserts the new actor into the unlocked map (`player+0x9c`) and
sets up the player camera/controller; it performs no lock/trailer check itself
(`docs/unlocks.md` §5.1). Since change-truck prompt filter checks only
non-trailer (`gearCount != 0/2`), non-current and `<=20 m`, and does not read
the unlocked map, a locked truck at exactly `20.0 m` (prompt allows `<=20`,
unlock loop requires `<20`) is the one edge where a prompt could exist before
the truck is unlocked.

## 5. Other in-world prompts handled in `0078dfb0`

These blocks share the world-selection gate
`if (*param_5 != 0 && *(char*)(local_984+8) == 0)` and the 3.0 s/flag guard
`if ((3.0f < *(float*)(param_1+0x2c)) || !bVar23) skip markers;`. Each hover
uses cursor distance in screen pixels against `min(screenW, screenH) *
factor`; each click is the primary click (`param_4 != 0`). They are all
skipped for the frame once the click handler consumes `*param_5 = 0`.

### 5.1 Winch socket picking (`b8f8f6..b8fb..`, lists `DAT_00ccd41c`/`DAT_00ccd434`)

* **Source sockets** (`DAT_00ccd41c` vector, stride `0x38`): each record
  carries a u16 asset id, socket index/selection data, a world anchor point,
  a screen marker point (`x,y` in projection space) and a hover byte
  (`+0x30`). Hover radius `0.018 * minDim` (`0x00c578c0`). Hover sets the
  record's hover bool, clears `*param_5`, and shows
  `game_socket_select_winch_source` ("Select winch source"). On click it
  stores source selection globals `DAT_00cb36d0 = id`, `DAT_00cb36d4 = socket
  data`, `DAT_00cb36d8 = field` and clears `param_4` so the same click does
  not also start a rope.
* **Destination sockets** (`DAT_00ccd434` vector, stride `0x34`): hover
  radius same `0.018 * minDim`; shows
  `game_socket_select_winch_destination` ("Select winch destination").
  On click:
  * If the record's slot/status field is `-1` (world/tree socket): reset three winch slots
    (`FUN_00b3bc20`), search candidate vector for actor with matching u16 id
    and call `FUN_00ae9490(...)` to start the winch rope to the anchor; event
    `game/winch_start` at active actor position.
  * Else (slot index): fill winch slot config for the matching index with
    `FUN_00b3bc20` using selected source and destination ids; update
    `_DAT_00cb36e8/e4/DAT_00cb36ec/f0/f4` globals.
* Clicking with no socket under the cursor cancels selection:
  `DAT_00cb36d0/d4/d8 = -1` (`b8fa55`).

### 5.2 Active-truck click winch release (`b8f...` lines 432-525)

* If winch is attached to active truck or via trailer chain
  (`FUN_00ae5ca0(1,...)` resolves rope position), and cursor is within
  `0.024 * minDim` of active truck screen position, a primary click tears down
  the winch (clears `+0x4d8/+0x4dc/+0x4e0/+0x4e1/+0x4e4`, detaches rope
  target `+0x4e8`, resets target engine factor to neutral, frees rope object)
  and dispatches `game/winch_remove` at active actor position.
* This is the direct mouse alternative to the panel's Release button
  (`manager+0x234`), which runs the same teardown code in `00715cc0`.

### 5.3 Trailer attach prompt (`b8fac0..b904a5`, list `DAT_00ccd3e4`, stride `0x140`)

* Each marker holds: u16 trailer id `+0x00`, trailer name string `+0x08`,
  possible required-addon name `+0x74`, conflict flag `+0x84` (when 0 formats
  `game_trailer_conflicts` with two strings), trailer hitch world point
  `+0x114/+0x118/+0x11c`, tractor-side hitch world point
  `+0x120/+0x124/+0x128`, and visibility/hover byte `+0x13c`.
* Hover test uses cursor distance to marker screen point with radius
  `0.018 * minDim`; on hover sets `+0x13c` and clears `*param_5`.
* Horizontal hitch distance:
  `d = sqrt((x1-x2)^2 + (z1-z2)^2)`.
  * `d <= 0.8` (`0x00c57028`): prompt `game_trailer_attach` →
    `"Attach %s"` with trailer name; clickable.
  * `d > 0.8`: prompt `game_trailer_distance` → `"Can't attach %s"` with
    trailer name; clicking does nothing.
  * Conflict formatting (`game_trailer_conflicts` → `"Can't attach %s"` in
    English) is built in the same block when marker `+0x84 == 0`; in the
    supplied binary the attach/distance branch then overwrites `param_6`
    text, so treat conflict as an informational warning check that should
    gate clicking if reproduced.
* On click while attachable: `FUN_00b83130(manager)`, find trailer actor in
  candidate vector by u16 id, call `FUN_00aea100(activeActor, trailerActor, 1)`
  (link trailer), set `activeActor+0xe4 = 0`, dispatch `game/trailer_add` at
  the trailer actor position.
* Attached trailers are not listed as candidate trailer markers; detach uses
  the panel button (§3.4) or the game's trailer-detach flow.

### 5.4 Load pickup / drop-in-world (`b904a5..b90a..`, list `DAT_00ccd464`, stride `0x78`)

* Marker fields used here: u16/string cargo name at `+0x44..`, target trailer
  flag at `+0x1c` (record `piVar9[7]`), required-addon name
  `abStack_81c`, blocked/uninstall flag `iStack_808`/`iStack_96c`, quantity
  target `puVar10[5]`, area availability `puVar10[8]`, screen point
  `puVar10[0x1a/0x1b]`, world position `puVar10[0x17..0x19]`.
* Hover radius `0.012 * minDim` (`0x00c578b8`). Hover clears `*param_5`,
  copies cargo name into global `DAT_00cccd9c`, sets `DAT_00ccc434`.
* Target actor selection: `activeActor`, unless trailer flag `(char)piVar9[7]
  != 0` then `*(activeActor+0x458)`.
* Prompt logic:
  1. If addon requirements not satisfied (`iStack_808 != 0`): text
     `game_need_to_install` ("Need to install") + `" "` + required addon
     name; optionally newline + `game_need_to_uninstall` ("Need to uninstall")
     + installed addon name (`iStack_96c != 0`); not clickable.
  2. Else if load quantity not reached (`FUN_00411420(cargo)` < `puVar10[5]`):
     `game_load_quantity` ("Need to position %d more to load up") with
     `target - have`; not clickable.
  3. Else if truck not positioned properly (`FUN_00b01220 == 0`):
     `game_need_to_position` ("Position your truck properly"); not clickable.
  4. Else if `FUN_00b01220 != 0` and load area ready: `game_load_ready`
     ("Ready to pack!"). The load attempt only runs if the area flag
     `puVar10[8] != -1` and the primary click is pressed (`param_4 != 0`);
     with `puVar10[8] == -1` or no click the marker only displays the text.
* On click in ready state:
  * `FUN_00b0bb90(targetActor, cargoName, player)` attempts the load. If it
    returns 0: show `game_position_blocked` ("Something blocks the area!")
    and dispatch `game/error` at target actor position.
  * If success: clear `activeActor+0xe4 = 0`, `FUN_00b37240(...)`,
    `FUN_00b03870(player)`, reset two list containers, compute
    `FUN_00b06050()` load points, show notification `"%d load points"` with
    icon 1, dispatch `game/logs_load` at target actor position.

### 5.5 Co-op load ownership prompt (`b90af0..`, list `DAT_00ccd514`, stride `0x24`)

* Hover radius `0.04 * minDim` (`0x00c572b8`?; code uses `local_9d8 =
  minDim * 0.04`). Only records with a valid co-op player/state (slot and
  state checks at `b90c..`) are eligible.
* Hover clears `*param_5`; if not click shows `game_ask_for_ownership`
  ("Ask %s to pass this load to you?") with Steam player name; on click sets
  the selected ownership slot(s) (`DAT_00cb36e0`, `DAT_00cb36dc`, etc.) and
  resets other slots.

## 6. Trigger / action matrix

| Action | Where it lives | Shown/eligible when | Trigger | Effect / event |
|---|---|---|---|---|
| Open/close advanced panel | `game_advanced` (`manager+0x1a4`) | always built | `Advanced` control edge (id 14) or left-click widget | toggles panel; controls all builder/prompt processing |
| Fuel nearby truck | `game_advanced_fuel` section + `007813c0` card | panel fuel donor active (`fuelIdx >= 0`); donor is non-own equipment with `fuelCapacity != 0`; target driveable truck within `12 m` XZ, `fuelCapacity >= 1`; card clickable while donor fuel `>=1` and target not full | select donor widget (mouse), then left-click target card | transfer `min(donor_floor, targetCap_floor - targetCur_floor)` L from donor to target; message `Fueled %d liters`; `game/fuel` if `>5`; HUD refresh |
| Repair nearby truck | `game_advanced_repair` section + `007813c0` card | panel repair donor active (`repairIdx >= 0`); donor non-own equipment with `repairCapacity != 0`; target driveable truck within `12 m` XZ, `damageCapacity != 0`; clickable while donor points `>=1` and target damage `>0` | select donor widget, then left-click target card | reduce target damage by `min(donorPoints, targetDamage)`; donor points decremented/clamped; `Repaired %d damage`; `game/repair`; HUD refresh |
| Change truck in world | `game_advanced_change_truck` (`manager+0x28c`) + `007813c0` card | toggle active; candidate driveable (`gearCount != 0/2`), `!= activeActor`, XZ distance `<= 20 m`; co-op rows excluded; no unlocked-map check | toggle widget, left-click target card | pending id applied at end of frame: `FUN_00b8d9a0` + `game/change_truck` |
| Change truck via map | map screen `00774e00` (outside these five) | unlocked, non-trailer, not cloaked; no distance limit | map click/hover | `FUN_00b8d9a0`; does **not** emit `game/change_truck` |
| Load/drop (panel) | `game_advanced_load_drop` (`manager+0x290`) | any addon on active truck or attached trailer has XML `LoadPoints != 0` | left-click widget | drops all load addons on truck+trailer via `FUN_00b03be0` (spawn cargo), removes addon `FUN_00ae7300`, `game/logs_load` |
| Load pickup (world) | `0078dfb0` load-area markers | addons installed, quantity satisfied, truck positioned; cursor within `0.012*minDim` of marker | left-click ready marker | `FUN_00b0bb90` loads cargo; success `game/logs_load` + "%d load points"; failure `game_position_blocked` + `game/error` |
| Trailer detach | `game_advanced_trailer_detach` (`manager+0x294`) | attached trailer exists (`activeActor+0x458`) and `trailer+0x480 != 0` (`TrailerCanDetach`) | left-click widget | `FUN_00aeee00` + `FUN_00b0cfe0(...,-1,dropCallback,dt)` + `game/trailer_remove` |
| Trailer attach | `0078dfb0` trailer markers (`DAT_00ccd3e4`) | cursor within `0.018*minDim` of marker; hitch horizontal distance `<= 0.8 m` | left-click marker | find actor by u16 id, `FUN_00aea100(active,trailer,1)`, `game/trailer_add` |
| Winch release (panel) | `game_winch_release` (`manager+0x234`) | winch attached to active truck or trailer chain (`+0x4e8` or `+0x4d8`, recursive `FUN_00ae5ca0`) | left-click widget | teardown winch/rope, `game/winch_remove` |
| Winch release (world) | `0078dfb0` active-truck screen click | winch attached; cursor within `0.024*minDim` of active truck screen pos | left-click near active truck | same teardown, `game/winch_remove` |
| Winch attach (socket pick) | `0078dfb0` socket lists (`DAT_00ccd41c`/`DAT_00ccd434`) | world-selection active; cursor within `0.018*minDim` of source or destination socket | left-click source socket, then destination socket | sets selected socket globals; starts rope to anchor/vehicle (`game/winch_start`) |
| Winch truck mode | `manager+0x244` | linked/winched truck `local_2dc` exists and driveable | left-click toggles `manager+0x19c` | message `accel`/`pull`, changes winch-truck pulling behavior |
| Winch truck auto/steer | `manager+0x240`, `+0x238`, `+0x23c` | same as above | click auto toggles `manager+0x19d`; click left/right clears auto (`+0x19d=0`) | adjusts steering mode flags |
| Start/stop engine hints | `manager+0x1a0` / `+0x298` | start shown when engine bit clear & timer expired; stop shown when engine bit set | left-click | start sets `activeActor+0x3cc=1`, timer; stop clears engine bit and removes attached winch |
| Mechanism actions | `manager+0x1e8`/`+0x204`/`+0x220` | addon mechanism data present | mouse click or hotkeys `3`,`4`,`5`…/wheel selection | toggles widgets, calls `FUN_00b13360` / `FUN_00b0e9c0`, updates mechanisms |

## 7. Implementation sketch for the native port

A compact, behavior-preserving data flow:

```cpp
// Per frame
struct PanelState {
    bool advancedOpen = false;        // manager+1a4 active
    bool changeTruckMode = false;     // manager+28c active
    int  fuelDonor = -1;              // index into equipment list
    int  repairDonor = -1;
    bool winchAuto = true;            // manager+19d
    bool winchAccel = false;          // manager+19c
};

// Equipment list for active actor+trailers:
// [activeTruckBody, ...activeAddons, trailerBody?, ...trailerAddons]
// activeTruckBody is equipment[0] (actor+8).

if (advancedPressedEdge()) panel.advancedOpen = !panel.advancedOpen;

if (panel.advancedOpen) rebuildPanel(); // 00710880: eligibility + labels
if (panelChangeTruckActive()) { fuelDonor = repairDonor = -1; }
else { fuelDonor = lastActiveFuelDonor(); repairDonor = lastActiveRepairDonor(); }

bool change = panel.changeTruckMode;
if (change || fuelDonor >= 0 || repairDonor >= 0) {
    float radius = change ? 20.0f : 12.0f;
    prompts.clear();
    for (actor : candidatesWithinBox(activeActor, 20.0f)) {
        if (isTrailerOrNonDriveable(actor)) continue;
        if (fuelDonor >= 0) {
            if (floor(actor.truck.fuelCapacity) < 1) continue; // target capacity gate
        } else if (repairDonor >= 0) {
            if (actor.damageCapacity == 0) continue;
        } else {
            if (actor == activeActor) continue;
        }
        if (xzDistance(activeActor, actor) > radius) continue; // <=
        addPromptCard(actor, modeFrom(change, fuelDonor, repairDonor));
    }
    // co-op rows only when !change; same text/click rules; slot index in card+0x54
}

// hit test cards (strict rect, smallest depth), then if click & clickable:
//   resolve target actor from candidate vector by u16 id (-1 -> co-op slot path)
//   apply fuel/repair transfer or queue changeTruckId
//   (co-op cards send station/network transfer instead of local mutation)
// end of frame: apply queued changeTruckId + game/change_truck
```

Notes for porting:

* Keep `<=` for prompt distance and `<` for unlock distance; both are XZ-only.
* Keep the integer/truncating conversion for displayed/transferred litre and
  repair-point amounts (the original truncates through `ftol`).
* Do not merge fuel and repair into one pedestal action: both require an
  active selected donor addon/trailer equipment entry from the advanced panel;
  the active truck's own body tank is excluded from donors.
* Model trailers/non-driveable objects as `gearCount == 0 || gearCount == 2`
  for prompt and unlock filtering.
* `assets_<name>` keys are localization keys resolved to vehicle/addon names;
  `game_liters` = "liters", `game_points` = "pts", `game_advanced_load_drop`
  = "Drop load" (even though the action unloads), `game_advanced_trailer_detach`
  = "Detach trailer", `game_advanced_change_truck` = "- Change Truck -",
  `game_winch_release` = "Release".
* Attach/detach and winch socket picking are inverted from the panel actions:
  attach is a world-marker click when near a trailer hitch (`<= 0.8 m`), while
  detach and winch release are panel buttons (plus click-near-active-truck for
  winch release).

## 8. Evidence index and limitations

| RVA | Function | Role in this note |
|---:|---|---|
| `00710880` | `FUN_00b10880` | Builds all advanced-action widgets, donor lists, labels, winch/trailer/load/change-truck eligibility. |
| `00713030` | `FUN_00b13030` | Rebuilds panel and returns active fuel index, repair index, change-truck flag (change-truck short-circuits fuel/repair). |
| `00715cc0` | `FUN_00b15cc0` | Panel hit testing/click handling; mechanics, radio selection, winch release/steering, load/drop, trailer detach, stop engine. |
| `007813c0` | `FUN_00b813c0` | Builds world prompt cards (fuel/repair/change-truck/co-op rows), filters and text/clickable rules, screen rect projection. |
| `0078dfb0` | `FUN_00b8dfb0` | Per-frame interaction/HUD update: ±20 m candidate query, proximity unlock, calls `00713030`/`007813c0`, prompt hit/click/transfer, pending change-truck application, winch socket picking/release, trailer attach, load pickup, ownership ask, marker list setup. |
| `00713730` | `FUN_00b13730` | Constructs action manager and master `game_advanced` widget/default state (`0x19c=1`, `0x19d=1`). |
| `00713c00` | `FUN_00b13c00` | Panel keyboard (`Advanced` action, mechanism hotkeys), wheel selection, legend rendering, start-engine hint upkeep. |
| `006f89e0` / `0066f560` / `006453c0` | — | Input edge check / control-name lookup / key-press edge helpers used by the panel. |
| `00ae5d30` / `00ae62a0` | — | Convoy equipment enumeration and ±20 m candidate actor query. |
| `00b047f0` / `00b06050` | — | Addon XML lookup and `LoadPoints` parser controlling drop/load button visibility. |
| `00b0cfe0` / `00ae7300` / `00b03be0` | — | Trailer detach/remove plus drop-callback plumbing. |
| `00ae9490` / `00aea100` / `00b3bc20` | — | Winch-start, trailer-attach, winch-slot helpers. |
| `00b7b8c0` / `00af7cb0` | — | Notification display and positional audio event dispatch. |

Known uncertainties / not isolated here:

* The default keyboard binding of the `Advanced` control is stored in user
  configuration (not in the supplied `Spintires/User` files); only control
  name, action id `0xe`, and UI label are fixed in the executable.
* Exact structure/meaning of the three mechanism entry vectors (`+0x1b0`,
  `+0x1c8`, `+0x1e0` on truck/addon objects) is addon-model-driven; their
  widget/event plumbing is described in §3.2/§3.4/§3.5, not the vehicle XML
  schema for mechanisms.
* The co-op player-slot record fields used for prompt cards (`DAT_00ccc4ac`
  slot data, stride `0x68` / record layout with matrix at `+0x90`) are
  documented only as far as the prompt builder/click network calls read them;
  the server-side `FUN_00b3bd70`/`FUN_00b36930` transfer messages were not
  traced into `Game.dll`.
* `0078dfb0`'s marker-prompt blocks are guarded by a frame/input gate
  (`*(float*)(param_1+0x2c)` compared with `3.0f`, plus `bVar23`) whose exact
  UI-state meaning was not isolated from these five functions; the port can
  reproduce the observable behavior by enabling them only while the
  world-selection cursor state is active and no menu/winch-drag is consuming
  input.
