# Truck unlocking, vehicle locks and change-truck selection

Recovered from the supplied `Spintires/SpinTires.exe` (image base `0x400000`)
and `Spintires/Game.dll` (image base `0x10000000`), using the local
`analysis/<module>/pseudocode/` listings, `analysis/functions.sqlite` and direct
`objdump -d -Mintel` inspection. Addresses below are **RVAs** (the pseudocode
filename is the RVA in hex; VA = RVA + module image base). No original module
was loaded, run or patched. Garage/objective delivery itself is documented in
[garage.md](garage.md) and [objectives.md](objectives.md); this note focuses on
truck proximity unlocking, lock predicates/messages and which trucks the game
lets the player switch to.

## 1. Constants

| Module | VA | RVA | Type | Value | Use |
|---|---:|---:|---|---:|---|
| `SpinTires.exe` | `0x00c4fa44` | `0x84fa44` | `float` | `20.0` | Truck proximity-unlock radius in `FUN_00b8dfb0` (RVA `0x78dfb0`); also the enlarged interaction radius while `game_advanced_change_truck` is active |
| `SpinTires.exe` | `0x00c50b50` | `0x850b50` | `float` | `12.0` | Smaller interaction-prompt radius used when change-truck mode is not active |
| `SpinTires.exe` | `0x00c57190` | `0x857190` | `double` | `20.0` | Half-extent of the candidate-actor XZ query box around the active truck (`0xcb38f0`/`0xcb38f4` default `1.0` basis) |
| `SpinTires.exe` | `0x00c56d68` | `0x856d68` | `double` | `0.5` | General half constant; also used for bounding-box/marker midpoint math, not an unlock radius |
| `Game.dll` | `0x10106290` | `0x106290` | `float` | `400.0` | Squared 3D unlock radius in `FUN_1003b8f0` (RVA `0x3b8f0`), i.e. strict distance `< 20.0` |
| `Game.dll` | `0x10106084` | `0x106084` | `float` | `1.4e-14` | Near-zero guard in locator/transform normalisation, not unlock-related |

The two 20.0 radii are deliberately equal, but the checks differ:

* `SpinTires.exe`: **horizontal (X/Z) distance, strict `< 20.0`** for unlocking;
  `<= 20.0` for the change-truck prompt list.
* `Game.dll`: **3D distance, strict squared distance `< 400.0`** (X/Y/Z).

Strings used by the paths below:

| Module | String | VA | RVA |
|---|---|---:|---:|
| `SpinTires.exe` | `game/unlock_truck` | `0x00c4e660` | `0x84e660` |
| `SpinTires.exe` | `game_item_unlocked` | `0x00c4e64c` | `0x84e64c` |
| `SpinTires.exe` | `game_cant_drive_locked` | `0x00c4db40`, `0x00c4db78` | `0x84db40`, `0x84db78` |
| `SpinTires.exe` | `game_cant_drive_trailer` | `0x00c4db28`, `0x00c4db60` | `0x84db28`, `0x84db60` |
| `SpinTires.exe` | `game_item_locked` | `0x00c4dc10`, `0x00c4ea30` | `0x84dc10`, `0x84ea30` |
| `SpinTires.exe` | `game/change_truck` | `0x00c4e974` | `0x84e974` |
| `SpinTires.exe` | `game_advanced_change_truck` | `0x00c40c50` | `0x840c50` |
| `Game.dll` | `game/unlock_truck` | `0x100fcaa0` | `0xfcaa0` |
| `Game.dll` | `game_item_unlocked` | `0x100fca68` | `0xfca68` |
| `Game.dll` | `game_cant_drive_locked` | `0x100fcb5c` | `0xfcb5c` |
| `Game.dll` | `game_cant_drive_trailer` | `0x100fcb44` | `0xfcb44` |
| `Game.dll` | `PointsToUnlock` | `0x10100474` | `0x100474` |
| `Game.dll` | `PointsToComplete` | `0x10100484` | `0x100484` |
| `Game.dll` | `HideFromSelectionMenu` | `0x100fc9b8` | `0xfc9b8` |

## 2. Unlocked-vehicle set (the lock predicate)

Both modules use a per-player map (not a per-truck world flag) as the authority
for whether a truck has been unlocked/found:

* SpinTires.exe player context (`*FUN_004136d0()`, object also used at `+4` for
  the active actor): `std::map` at **`player+0x9c`**, end/header dword at
  **`player+0xb4`**. `FUN_0040efa0` (RVA `0xefa0`) inserts, `FUN_0040f0a0`
  (RVA `0xf0a0`) looks up, `FUN_0040bc10` (RVA `0xbc10`) is the wrapper that
  inserts an actor into `player+0x9c`, and `FUN_0040bc30` (RVA `0xbc30`)
  returns true iff the actor is **present** in that map (unlocked).
* Game.dll uses the same layout on its local player/context object in
  `FUN_1003b8f0` (`param_1+0x9c`, end sentinel at `param_1+0xb4`);
  `FUN_1003c8e0` (RVA `0x3c8e0`) looks up and `FUN_1003c820` (RVA `0x3c820`)
  inserts into it.

Writers of the SpinTires unlocked map:

| Site | RVA | Condition |
|---|---:|---|
| STG load `FUN_00b65af0` | `0x765af0` (compare at VA `0xb66716` / RVA `0x766716`, insert call at VA `0xb6673a` / RVA `0x76673a`; pseudocode lines 629-632) | If spawn record byte `isLocked` (`record+0x9c` in the 0xa0-byte spawn struct parsed from STG) is `0`, insert the newly spawned actor into `player+0x9c`. If `isLocked != 0`, leave it absent (locked). |
| STG active truck / `FUN_00b8d9a0` | `0x78d9a0` (call to `FUN_0040efa0` at pseudocode line 128) | Every successful change/initial selection of an actor inserts it into `player+0x9c`, so the active truck is always unlocked. |
| Proximity unlock | `0x78dfb0` -> `FUN_0040bc10` (`0xbc10`) | Inserts each driveable actor found within `< 20.0` XZ of the active truck. |
| Spawn/truck-add dialog `FUN_00b33520` | `0x733520` (line 313) | Inserts a newly created truck into the player map. |
| Save load `FUN_00765af0`/`FUN_00761250` | — | Per-truck save data persists this unlocked state (the `isUnlocked` save checks referenced from `docs/garage.md`; distinct from garages, whose state is `GaragePoints`). |

Consequences:

* A fresh STG truck with `isLocked == 0` is selectable immediately; one with
  `isLocked != 0` starts locked and is absent from the map.
* The STG `nDriveTruck` active truck is selected through `FUN_00b8d9a0`, which
  inserts it into the map regardless of its `isLocked` byte.
* There is no separate world-level lock byte consulted by the map/selection
  code: the map membership is the runtime lock state.

## 3. Truck proximity unlocking (distance behavior)

### 3.1 Single-player / per-frame path: `SpinTires.exe FUN_00b8dfb0` (RVA `0x78dfb0`)

`FUN_00b8dfb0` is the gameplay interaction/HUD update. Proximity unlocking runs
while the map dialog is closed (`*FUN_00414690() == 0`, i.e. no modal map
object at global `0x00cceff0`) and while an active truck exists
(`*(game+4) != 0`). Evidence: pseudocode lines 222-380; disassembly
`0x00b8e3a4`–`0x00b8e5c0` (RVA `0x78e3a4`–`0x78e5c0`).

1. `FUN_00ae7bb0(*(game+4), local_860)` gets the active truck's 4×4 world
   matrix; `local_830` and `local_828` are translation X (`matrix+0x30`) and Z
   (`matrix+0x38`). Y is ignored.
2. `FUN_00ae62a0` fills the candidate vector (`pvStack_92c`) with actors whose
   AABB overlaps a square around the active truck of half-extent
   `1.0 * 20.0` (`0x00cb38f0 * 20.0` / `0x00cb38f4 * 20.0`). This is only a
   coarse prefilter; the actual circle check follows.
3. For each candidate actor:
   * Read gear/part vector at `actor+0xc` -> `+0x48` begin / `+0x4c` end.
     Let `count = (end-begin)/4`. **If `count == 0` or `count == 2`, skip the
     actor** (these are non-driveable/trailer entries; the STG post-spawn
     special case for empty/2-gear trucks in `FUN_00b65af0` uses the same
     classification).
   * If `FUN_0040bc30(actor)` is true (already in the unlocked map), skip.
   * `FUN_00ae7bb0(actor, ...)` gets the actor's world translation
     (`+0x30` X, `+0x38` Z).
   * Compute horizontal distance
     `sqrt((actor.x - active.x)^2 + (actor.z - active.z)^2)` (`FUN_00404520`
     is `sqrt`).
   * Compare against `float 20.0` at VA `0x00c4fa44` (RVA `0x84fa44`) using
     `fcomp`/`fnstsw` at VA `0x00b8e40c` (RVA `0x78e40c`):
     * **distance `< 20.0`** (strict; equal/larger goes to the marker branch):
       display floating label `game_item_unlocked` + `assets_<name>`, dispatch
       `game/unlock_truck` with the actor's 3-float world position, then call
       `FUN_0040bc10(actor)` to insert it into `player+0x9c`.
     * **distance `>= 20.0`**: only creates a floating/offscreen label for the
       truck (`FUN_00b85c60` with radius 20.0); no unlock, no map insert.
4. Every qualifying actor is processed in the same frame (no one-truck-per-frame
   limit). Repeated frames skip already-unlocked actors through `FUN_0040bc30`.

Because `count == 0/2` actors are skipped, loose trailers are never unlocked by
proximity; they remain non-driveable map entries (section 4).

### 3.2 `Game.dll` spawn/update path: `FUN_1000be70` + `FUN_1003b8f0`

`Game.dll` performs the proximity check on receipt/creation of a vehicle
update rather than a per-frame loop over the active truck:

* `FUN_1000be70` (RVA `0xbe70`): creates/updates an actor from a vehicle
  message; copies flag bits from message byte `param_1+0x2e` into actor bytes
  (`bit0 -> actor+0x142`, `bit1 -> +0x2f`, `bit2 -> +0x2d`, `bit3 -> +0x16`,
  `bit4 -> +0x17`). When **bit0 is set and bit3 is clear**
  (`(flags & 1) != 0 && (flags & 8) == 0`) and the local player object exists,
  it calls `FUN_1003b8f0(local_player, actor_position_3f)` with the three floats
  from the actor block (`psVar4 + 0x60` as `short*`, i.e. actor bytes
  `+0xc0..+0xc8`, pseudocode lines 130-135).
* `FUN_1003b8f0` (RVA `0x3b8f0`; disassembly `0x1003b8f0`–`0x1003bb1a`):
  * Iterates every actor in the global actor vector (`FUN_100ae5c40` /
  *`0xae5c40`*) from last to first.
  * Skips actors with `*(actor+0xc) == 0` or an empty vector at
    `+0x48/+0x4c` (`((end-begin) & ~3) == 0`). Unlike SpinTires.exe, the
    `count == 2` case is not excluded in this loop; the caller gates the call
    on message flags bit0 set and bit3 clear (bit3 is copied to actor `+0x16`
    in `FUN_1000be70`).
  * Gets actor world position via `FUN_1008e230(actor, temp)` -> floats
    `+0x30/+0x34/+0x38`.
  * Computes full 3D squared distance to the passed spawn position and compares
    with `float 400.0` from VA `0x10106290` (RVA `0x106290`):
    `distance_squared < 400.0` is required (disassembly
    `0x1003b9b4`–`0x1003b9e0`, `comiss 400.0, d2; jbe skip`). This is strict
    `< 20.0` in 3D.
  * For each actor within radius: looks up the actor in the player map at
    `player+0x9c` (`FUN_1003c8e0`); **unlocks only if absent** (iterator node
    equals the map end sentinel at `player+0xb4`; disassembly `0x1003ba0e`–
    `0x1003ba31`). Present actors are skipped.
  * Unlock action: builds the localised `game_item_unlocked` + `assets_<name>`
    label, shows it via `FUN_1003b5c0` on the actor's HUD label slot
    (`*(actor+8)+0xa0`), dispatches `game/unlock_truck` with the actor position
    (3 floats), and inserts the actor with `FUN_1003c820` at RVA `0x3c820`.
  * In this module the map absence means "not yet unlocked"; insertion marks it
    unlocked, matching SpinTires.exe's map semantics.

## 4. Lock behavior / what a locked or trailer vehicle does

### 4.1 Record flag layout

SpinTires.exe builds one `0x80`-byte vehicle/map record per actor in
`FUN_00b74e00` (RVA `0x774e00`; pseudocode lines 579-714, disassembly
`0xb75e57`–`0xb761e0`). Flags are separate bytes:

| Record offset | Meaning | Set at |
|---:|---|---|
| `+0x78` | `available/unlocked` bool: `1` for normal actors present in `player+0x9c`; `0` for locked normal actors; forced `1` for the non-driveable `count==0/2` class | `0xb76106` (normal), `0xb76091` (special) |
| `+0x79` | `current_or_attached`: actor is the active truck or `*(active+0x458)` (the active truck's attached trailer) | `0xb7614e`–`0xb76162` |
| `+0x7a` | `is_trailer/non-driveable`: true for gear-count `0` or `2` | `0xb76089` (special), forced `0` at `0xb760d1` for normal |
| `+0x7b` | `attached_as_trailer`: `*(actor+0x454) != 0`; entries with this byte set are omitted from the selectable/detail list rebuild at `0xb76730` | `0xb76174`–`0xb7618b` |
| `+0x7c` | hover/selected highlight, reset each frame (`0xb76192`), set to `1` on hovered record at pseudocode line 1785 | |

Other fields: `+0x00` `std::string` asset/name; `+0x1c` `u16` asset id
(`*(u16*)(*(actor+8)+0x48)`); `+0x38` 4×4 world matrix; `+0x68/+0x6c/+0x70` =
world position X/Y/Z (translation copied out of transform).

Game.dll's parallel marker/interaction records use a `0x7c`-stride list and a
packed flag byte at `+0x78` instead:
* bit `0x01` = unlocked/driveable,
* bit `0x04` = trailer,
* bit `0x10` = interaction/hover flag set by the cursor scan in `FUN_100438a0`
  (RVA `0x438a0`, pseudocode line 149).

### 4.2 Driving/selecting a locked or trailer vehicle

* **Game.dll `FUN_1003daf0` (RVA `0x3daf0`)** is the direct gate for "can
  drive/enter this record". Pseudocode lines 41-62:
  * If `(flags+0x78 & 1) != 0 && (flags+0x78 & 4) == 0`: success; copies the
    record's `u16` id at `+0x1c` into `param_1+0xf0` and returns `1`.
  * Otherwise it formats a message:
    * `game_cant_drive_locked` + `assets_<name>` when bit `0x04` is clear
      (locked truck);
    * `game_cant_drive_trailer` + `assets_<name>` when bit `0x04` is set
      (trailer).
  * Creates a message box via `FUN_10023340(..., type 3, 0x12c /*300*/)` and
    stores it at `param_1+0x54`, returning failure (`0` in low byte).
  * Callers: map/selection update `FUN_100435a0` (RVA `0x435a0`, call at
    pseudocode line 74) and `FUN_100438a0` (RVA `0x438a0`, line 153), both
    called from the map/HUD frame `FUN_1003f7d0` (RVA `0x3f7d0`). `FUN_100435a0`
    also clears prompt flags (`+0x2d/+0x2e/+0x2f`) and sets the interaction
    position `param_1+0xf4/+0xf8` before calling the gate.
* **SpinTires.exe map selection `FUN_00b74e00` (RVA `0x774e00`)**:
  * During the vehicle-list/tooltip pass (`LAB_00b77fc4` and the marker pick
    block around pseudocode lines 1623-1667 and 1783-1832), if the hovered
    record has `+0x7a != 0` it displays `game_cant_drive_trailer` + vehicle
    name; if `+0x7a == 0` and `+0x78 == 0` it displays
    `game_cant_drive_locked` + vehicle name.
  * Neither case assigns a switch candidate (`fStack_2bc` remains `-1`); only
    a record with `+0x7a == 0 && +0x78 != 0` sets
    `fStack_2bc = *(u16*)(record+0x1c)`.
  * In the map-marker render pass `FUN_00b6f060` (RVA `0x76f060`) locked
    vehicles draw a lock indicator (uses `gui/lock__d_a.tga` loaded in
    `FUN_00b73710` RVA `0x773710`, map-dialog constructor); gate for drawing
    the locked icon is `record+0x78 == 0`.
  * **Cloaking/fog check `FUN_00b79730` (RVA `0x779730`)**: locked normal
    vehicles and trailer/non-driveable vehicles that return nonzero from this
    point-in-cloak/hidden-map test are omitted from the map record list
    entirely (`0xb76099`/`0xb76141` -> `0xb761e0` skip). Unlocked normal
    trucks skip this test and are always listed.
* **Garage/objective locks in `Game.dll`**:
  * Locator parser `FUN_100963b0` (RVA `0x963b0`; disassembly
    `0x100966eb`–`0x10096717`) reads XML key `PointsToUnlock` for locator type
    `0` (garage) and `PointsToComplete` for type `3` (objective). The lookup
    helpers are called with defaults **4** (pushed at `0x100966f1`) and **8**
    (pushed at `0x100966ff`), and the parsed `u32` is stored at `locator+0x7c`.
    Missing/invalid keys therefore fall back to 4 garage points / 8 objective
    points. (Custom per-locator ID overrides are in `FUN_10096df0`, RVA
    `0x96df0`, documented in `objectives.md`.)
  * `FUN_1003b400` (RVA `0x3b400`): adds `param_2` to garage map at
    `state+0x3c`; reads old value via `FUN_1003b120` (RVA `0x3b120`) and target
    `locator+0x7c`; crossing `old < target && old+delta >= target` appends
    `game_locator_garage` + `game_item_unlocked` and dispatches `game/unlock`,
    otherwise `game/unload`. Unlike the EXE path the map value itself is not
    clamped in `FUN_1003b400` (see `objectives.md` §4).
  * `FUN_100438a0` (RVA `0x438a0`, pseudocode lines 226-255) checks
    `FUN_1003b120(locator) < *(u32*)(locator+0x7c)`; if below target it shows
    `game_garage_locked` with the remaining point count and opens
    `DIALOG_LOCKED_GARAGE` (vtable slots: RVA `0x1f480` init/update,
    `0x1f460`, `0x1f570`; see `Game.dll` RTTI `combine::DIALOG_LOCKED_GARAGE`).
  * Single-player equivalents (`FUN_0040bae0`, `FUN_00439ba0`,
    `FUN_0049a840`, constant 4/8) are covered in `garage.md` and
    `objectives.md`.

## 5. Change-truck selection rules

There are three distinct "select/change active truck" entry points. They share
`FUN_00b8d9a0` (RVA `0x78d9a0`) as the actual active-truck setter.

### 5.1 `FUN_00b8d9a0` — set active truck (RVA `0x78d9a0` / VA `0xb8d9a0`)

* If `*(player+4) == new_actor`, returns immediately (no-op; pseudocode line
  25).
* Otherwise tears down the old active truck's UI/camera/audio state: deletes
  objects at `player+8`, `player+0x178`, `player+0x17c`; clears winch/selection
  globals (`0xcb36d0..d8`, 3-entry winch array via `FUN_00b3bc20`); closes
  dialogs pointed to by `FUN_00414690/6b0/6a0`; decrements old actor refcount
  (including linked actor refs at `+0x454/+0x458`).
* Sets `*(player+4) = new_actor`; increments refcount; creates the player
  camera/controller object via `operator_new(0x140)` / `FUN_00b9eda0`;
  **inserts the new actor into the unlocked map at `player+0x9c`** via
  `FUN_0040efa0` (pseudocode line 128); sets up `game/stalling` and
  `game/damage` audio hooks; clears the four HUD/trailer candidate vectors.
* It does not itself check lock/trailer state; callers are responsible for
  enforcing selection eligibility.

### 5.2 Map screen vehicle selection (`FUN_00b74e00`, RVA `0x774e00`)

The map dialog is created by `FUN_00b73710` (RVA `0x773710`) when the HUD opens
the map (`game/map_open`, `0xb95110` lines 584-603) and is updated/rendered by
`FUN_00b74e00`.

Eligibility rules:

1. Build records for every actor in the global actor vector
   (`FUN_00ae5c40`, begin `0xccf468`).
2. Non-driveable/trailer class (`gear count == 0` or `== 2`): record gets
   `+0x78=1`, `+0x7a=1`; if `FUN_00b79730` reports cloaked/hidden at the
   actor's XZ position, the record is skipped entirely; otherwise it is kept
   but is **not selectable** (shows `game_cant_drive_trailer`).
3. Normal truck: map lookup at `player+0x9c`.
   * Present (unlocked): record `+0x78=1`, always listed.
   * Absent (locked): record `+0x78=0`; if cloaked (`FUN_00b79730` nonzero)
     skipped entirely; otherwise listed but **not selectable** (shows
     `game_cant_drive_locked`).
4. `record+0x7b = (*(actor+0x454) != 0)` marks actors attached as trailers;
   records with `+0x7b != 0` are skipped when rebuilding the detail/list rows
   (`0xb76730`), so attached trailers never appear in the pick list. A loose
   trailer (`+0x454 == 0`) does appear and is rejected via the trailer tooltip.
5. The active truck and its attached trailer are marked `+0x79=1` (current
   group highlight); clicking the active truck is otherwise allowed and
   `FUN_00b8d9a0` no-ops.
6. Only records with `+0x78 != 0 && +0x7a == 0` (and not hidden by `+0x7b`)
   set the pick candidate `fStack_2bc = u16 id` on hover/click. There is **no
   distance limit** for map selection.
7. At the end of `FUN_00b74e00` (pseudocode lines 2292-2318), if a pick
   candidate id exists, the global actor vector is searched for the actor whose
   `*(u16*)(*(actor+8)+0x48)` equals that id and `FUN_00b8d9a0(player, actor, 0)`
   is called. `game/change_truck` is **not** dispatched from this path (the
   string has no reference in this function).

### 5.3 Advanced change-truck HUD action (`0x78dfb0` + `0x710880` + `0x7813c0`)

This is the in-world "change truck" prompt flow, including co-op/station
vehicles.

* `FUN_00b10880` (RVA `0x710880`) builds the advanced-action button list. Near
  the end it unconditionally creates the `game_advanced_change_truck` widget
  (string at `0x840c50`, pseudocode lines 1556-1599) and stores it at
  `action_manager+0x28c`. Adjacent buttons include `game_advanced_load_drop`,
  `game_advanced_trailer_detach`, `game_winch_release`, steering modes.
* `FUN_00b15cc0` (RVA `0x715cc0`, pseudocode lines 287-298) handles clicks on
  that manager: if widget `+0x28c` has click byte `+0x29` set, it clears
  `+0x29/+0x2a/+0x2b` and toggles the button's active byte `+0x21`. Thus
  `game_advanced_change_truck` is a **toggle**.
* `FUN_00b13030` (RVA `0x713030`) calls `FUN_00b10880` and scans the action
  vectors (`+0x260`, `+0x27c`) for active/clicked widgets (`+0x21`); it also
  sets the third output flag when widget `+0x28c` (change-truck) is active.
* In `FUN_00b8dfb0` (RVA `0x78dfb0`, pseudocode lines 531-555, disassembly
  `0xb8ecbf`–`0xb8edb6`):
  * If all three outputs from `FUN_00b13030` are default (`piStack_9b4 == -1`,
    `local_9f4 == -1`, change-truck flag false), the station/change-truck block
    is skipped (`je 0xb8f592`).
  * Otherwise the interaction radius is chosen: **20.0** (`0x00c4fa44`) if the
    change-truck flag is true, else **12.0** (`0x00c50b50`) for fuel/repair
    action prompts (disassembly `0xb8ed33`–`0xb8ed45`).
  * `FUN_00b813c0(current_actor, candidate_vector, radius, action_idx1,
    action_idx2, change_truck_flag)` (RVA `0x7813c0`) builds the prompt cards
    stored in global `DAT_00ccd5e8` (stride `0x58`, pushed by `FUN_00411ff0` at
    RVA `0x11ff0`).
* Candidate filtering inside `FUN_00b813c0`:
  * Loop over `candidate_vector`; skip any actor whose gear table at
    `actor+0xc` has count `0` or `2` (trailers/non-driveable) (pseudocode lines
    208-215).
  * In change-truck mode (`param_4 == -1 && param_5 == -1`, lines 222-266):
    skip the current active actor itself (`iVar7 == param_1`), and require
    horizontal XZ distance from current actor to candidate
    `<= param_3` (`sqrt(dx^2+dz^2) <= radius`; `<=`, not strict `<`). Y is
    ignored. With change-truck active `radius = 20.0`.
  * For fuel/repair modes (`param_4`/`param_5` not `-1`) it filters by
    capacity/fuel amount instead; these are not change-truck selections.
  * Production builds also append prompt rows for vehicles in the up to three
    co-op player slots (`DAT_00ccc4ac`, lines 132-190) when `change_truck_flag
    == 0` (i.e. normal/station mode), carrying a station index in prompt field
    `+0x54`; change-truck mode (`param_6 == 1`) does not add those.
* Click handling in `0x78dfb0` (pseudocode lines 557-593; disassembly starts
  at `0xb8edb6`):
  * Requires cursor inside prompt rect (`+0x3c..+0x44` X, `+0x40..+0x48` Y),
    selects lowest Z prompt (`+0x4c`), requires prompt clickable byte `+0x51`
    `!= 0` and `param_4 != 0` (interact/click input).
  * Resolves the prompt's vehicle `piVar7`: if prompt field `+0x54` is `-1`,
    searches global actor vector for short id `*(u16*)prompt`; otherwise looks
    up the player-slot vehicle list by index.
  * If both fuel/repair action indices are `-1` (change-truck mode) and
    `piVar7 != 0`, sets `local_95c = *(u16*)(*(piVar7+8)+0x48)` (lines
    692-696).
  * After the rest of the frame, lines 1883-1902 (call at VA `0xb91643` /
    RVA `0x791643`; event dispatch at VA `0xb9165a` / RVA `0x79165a`): if
    `local_95c != -1`, searches global actor vector for the matching asset id,
    calls `FUN_00b8d9a0(param_2, actor, 0)`, and dispatches `game/change_truck`
    with `&DAT_00cb3918` (3-float player/camera position).
* Combined rules for this path: toggle `game_advanced_change_truck` on, then
  pick a **non-trailer, non-current** truck within **20.0 m horizontal
  (inclusive)** of the active truck (or a listed co-op vehicle as applicable).
  The candidate filter itself does not consult the unlocked map, but the
  proximity-unlock loop (§3.1) runs earlier in the same update and unlocks any
  driveable truck within strict `< 20.0 m`, so by the time a prompt is clicked
  any in-range candidate is already in the unlocked map.

### 5.4 Initial / fallback truck selection at level load (`FUN_00b65af0`, RVA `0x765af0`)

* For each STG truck record, if `isLocked == 0`, insert into unlocked map.
* If the record index equals STG `nDriveTruck`, call
  `FUN_00b8d9a0(game, actor, 1)` (call at VA `0xb6675a` / RVA `0x76675a`,
  pseudocode line 635). This also inserts the active truck into the unlocked
  map.
* If no truck was selected as active after the loop, scan the global actor
  vector for normal driveable actors (gear count `!= 0` and `!= 2`) and choose
  the one closest (3D distance from spawn transform at record `+0x50/+0x54/+0x58`)
  to the STG spawn position (`local_2e0` initialized to `FLT_MAX`; lines
  650-700; nearest-select call at VA `0xb66984` / RVA `0x766984`), then call
  `FUN_00b8d9a0(..., nearest, 1)`.
* Other spawn fallback paths (empty-name records, proving-ground fallback)
  are described in `spawn.md` / `garage.md`.

### 5.5 `Game.dll` vehicle-selection menu filter (`HideFromSelectionMenu`)

Separate from in-game change-truck, `Game.dll` has `combine::DIALOG_CHOOSE_VEHICLE`
(vtable slots: RVA `0x352c0`, `0x33b10`, `0x346d0`, `0x33c00`):

* Constructor `FUN_10033810` (RVA `0x33810`) sets title `ui_choose_truck`,
  creates a multi-column grid/scroll UI and a search filter (`ui_search_filter`),
  and calls list builder `FUN_10033c80` (RVA `0x33c80`).
* `FUN_10033c80` iterates the global truck element catalog
  (`_DAT_00cce504.._DAT_00cce508`, element stride `0x4c`; loaded by host
  `0x00b0a660`), reading each element's XML node pointer at `element+0x38`.
  For each element it looks up XML attribute **`HideFromSelectionMenu`**
  (string VA `0x100fc9b8`, RVA `0xfc9b8`; disassembly `0x10033d16`–`0x10033d60`):
  * If the property exists and its value begins with one of `'1'`, `'t'`,
    `'T'`, `'y'`, `'Y'`, the element is **excluded** from the list (jumps to
    `0x10033ed6`, skipping the add).
  * Otherwise the XML filename basename (from `_splitpath`, extension stripped)
    is appended as a `0x3c`-byte entry via `FUN_100349e0` (RVA `0x349e0`).
* After collecting entries the list is sorted with `qsort` comparator
  `FUN_100337d0` (RVA `0x337d0`), which calls `_wcsicmp` on the entry's wide
  display string at `+0x20` (case-insensitive alphabetical order).
* `FUN_10034120` (RVA `0x34120`) filters the visible list with
  `StrStrIW(entry_text, search)` (case-insensitive substring) when a non-empty
  `ui_search_filter` string is supplied; otherwise all indices are shown.
* The same `HideFromSelectionMenu` string is not present in `SpinTires.exe`;
  this filter belongs only to the Game.dll dialog path.

## 6. Implementation checklist / edge cases

* **Two different 20 m tests:** SpinTires.exe uses XZ-only
  `dx*dx+dz*dz < 400`; Game.dll uses 3D
  `dx*dx+dy*dy+dz*dz < 400`. Keep strict `<` for auto-unlock; use `<=` for
  the change-truck prompt radius if reproducing that UI.
* **Trailer classification:** gear/part vector at `actor+0xc` -> `+0x48/+0x4c`
  with count `0` or `2` is the non-driveable/trailer class in SpinTires.exe.
  It is excluded from auto-unlock and from change-truck prompts, shown with
  `game_cant_drive_trailer` on the map, and skipped by map list row building
  only when it also has a parent (`actor+0x454 != 0`) or is cloaked.
* **Locked state is per-player map membership** (`player+0x9c`), not a field
  on the world actor. STG `isLocked == 0` preloads the map; proximity/active
  selection inserts entries; map UI/gates read membership.
* **Globals in `0x78dfb0`:** `pvStack_92c` candidate vector is filled by
  `FUN_00ae62a0` using the ±20 m box prefilter; `local_95c` is the pending
  change-truck asset id; `local_830/local_828` are active-truck world X/Z;
  `DAT_00cceff0` is the map dialog pointer (unlock loop only runs when zero).
* **Map click path:** map selection does not emit `game/change_truck`; only
  the station/advanced change-truck click path at RVA `0x78dfb0` lines
  1883-1902 emits it after `FUN_00b8d9a0`.
* **Game.dll locator thresholds:** `PointsToUnlock` default `4` (garage type
  0) and `PointsToComplete` default `8` (objective type 3) at locator `+0x7c`;
  `Game.dll` adds points without clamping (see `objectives.md` and
  `garage.md` for the EXE clamp-to-4/8 behavior and delivery handlers).

## 7. Function / evidence index

| Module | Function (pseudocode RVA) | Role |
|---|---|---|
| `SpinTires.exe` | `0x78dfb0` `FUN_00b8dfb0` | Gameplay update; 20 m proximity unlock loop; HUD prompt hit-test; change-truck id + `game/change_truck` dispatch |
| `SpinTires.exe` | `0x774e00` `FUN_00b74e00` | Map screen vehicle records/list, lock/trailer tooltips, click-to-switch via `FUN_00b8d9a0` |
| `SpinTires.exe` | `0x78d9a0` `FUN_00b8d9a0` | Set active truck; inserts actor into unlocked map at `player+0x9c` |
| `SpinTires.exe` | `0x7813c0` `FUN_00b813c0` | Builds interaction prompt cards (nearby vehicle, 12/20 m radius, trailer/current filters) |
| `SpinTires.exe` | `0x710880` `FUN_00b10880` | Builds HUD advanced-action widgets including `game_advanced_change_truck` at `+0x28c` |
| `SpinTires.exe` | `0x715cc0` `FUN_00b15cc0` | Handles advanced-action clicks; toggles change-truck widget active byte `+0x21` |
| `SpinTires.exe` | `0x713030` `FUN_00b13030` | Collects active fuel/repair indices and change-truck flag from action manager |
| `SpinTires.exe` | `0x765af0` `FUN_00b65af0` | STG spawn: `isLocked` gate for map insert, `nDriveTruck`/nearest-truck selection |
| `SpinTires.exe` | `0xbc10` / `0xbc30` / `0xefa0` / `0xf0a0` | Unlocked-map insert/lookup wrappers |
| `SpinTires.exe` | `0x779730` `FUN_00b79730` | Cloaking/hidden-map point test used when listing locked/trailer vehicles |
| `SpinTires.exe` | `0x76f060` `FUN_00b6f060` | Map marker renderer: lock icon/label (`gui/lock__d_a.tga`, `game_item_locked`) |
| `Game.dll` | `0xbe70` `FUN_1000be70` | Receives vehicle spawn/update; triggers proximity check on active non-trailer flag |
| `Game.dll` | `0x3b8f0` `FUN_1003b8f0` | 3D `< 400.0` squared-distance unlock over global actor vector; map insert/event |
| `Game.dll` | `0x3daf0` `FUN_1003daf0` | Lock/trailer gate; `game_cant_drive_locked` / `game_cant_drive_trailer` message box |
| `Game.dll` | `0x435a0` / `0x438a0` | Map interaction/selection callers of lock gate; garage point check |
| `Game.dll` | `0x33c80` / `0x33810` / `0x337d0` | Choose-vehicle list builder, `HideFromSelectionMenu` filter, `_wcsicmp` sort |
| `Game.dll` | `0x963b0` | Locator XML `PointsToUnlock`/`PointsToComplete` parse with defaults 4/8 |
| `Game.dll` | `0x3b400` / `0x3b120` | Garage points add/read and garage unlock threshold crossing |
