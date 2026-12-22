# Garage unlocked status and GaragePoints delivery (`SpinTires.exe`)

Recovered from the single-player `SpinTires.exe` pseudocode, direct `objdump`
disassembly, and shipped XML. All addresses below are **RVAs** relative to
image base `0x400000`. No code was run or patched.

## 1. Summary of the rules

1. **There is no separate garage `isUnlocked` flag in core gameplay.**
   Unlocked status is the derived predicate
   `garagePoints(locator) >= 4` (all checks are of the form `value < 4` or
   `3 < value`). Garage progress is stored per locator pointer in the map at
   `game + 0x3c`; a missing entry reads as `0` (locked).
2. **On a fresh game, a garage starts unlocked when it is close to the active
   starting truck**, specifically horizontal distance `< 64.0` world units, or
   when the level is `level_proving` (subject to an active-truck guard). The
   loader writes `4` directly into the garage map for those locators.
   Every other garage has no map entry and starts at `0` (locked).
3. **On save load the initializer is skipped**; saved `numGaragePoints` values
   are restored and clamped to `4`.
4. **On garage delivery, every main-truck addon with nonzero
   `GameData/GaragePoints` is removed from the truck.** If the attached
   trailer's own template has nonzero `GameData/GaragePoints`, the trailer is
   added to the same total, detached from the truck, and its object is destroyed
   via a virtual call. Non-GaragePoints addons and trailers with zero
   GaragePoints are untouched.
5. Garage delivery clamps stored progress to `4`, but the floating toast shows
   the raw summed amount before clamping. Crossing `4` for the first time
   (`old < 4 && old + total >= 4`) appends `"Garage unlocked!"` and plays
   `"game/unlock"`; otherwise it plays `"game/unload"`.

## 2. Storage and predicate

* Garage map: `game + 0x3c`, keyed by locator pointer (`std::map`-style
  get-or-insert helper `FUN_0043c320` RVA `0x3c320`).
* Reader `FUN_0040bae0` (RVA `0x40bae0`, RVA `0x39ba0` shares the map):
  returns the stored integer or `0` when the locator key is absent.
* Clamp/add helper `FUN_00439ba0` (RVA `0x39ba0`):
  * RVA `0x39bac`: map address `game + 0x3c`.
  * RVA `0x39bb5`: `if (stored >= 4) return`.
  * RVA `0x39bc5`: caps delta to `4 - stored`.
  * RVA `0x39bf1`: adds the capped delta.
  * RVA `0x39bf4`: calls `FUN_00b36490(flag)` (garage achievement/all-garages
    check; `flag = 0` for local delivery, load and initialization; `1` for the
    network delta handler `FUN_00b3e320`).
* Consumers compare against `4`:
  * `FUN_00b8dfb0` (RVA `0x78dfb0`): `3 < garagePoints(locator)` selects the
    unlocked-garage/service path; `< 4` falls back to the locked garage
    receiving panel.
  * `FUN_00b6f060` (RVA `0x76f060`) and `FUN_0077d790` (RVA `0x77d790`): map
    labels/markers use `< 4` and denominator `4`.
  * `FUN_00b36490` (RVA `0x736490`): returns early if any type-0 locator has
    points `< 4`; otherwise runs level-garage achievement handling.
  * `FUN_00b3e320` (RVA `0x73e320`): multiplayer update path applies garage
    deltas through `FUN_00439ba0`.

## 3. Fresh-game initial garage unlocked status

The new-game/spawn loader is `FUN_00b65af0` (RVA `0x765af0`). Flow:

1. **Save check**: if `UserSaves/<level>.sts` exists, it calls
   `FUN_00b61250` at RVA `0x765df9`; on successful load it jumps to RVA
   `0x766ec1`, skipping all new-game spawn and initial-garage initialization.
2. **Active truck selection**: new-game spawn loop selects the STG
   `nDriveTruck` record through `FUN_00b8d9a0` (call at RVA `0x76675a`, with a
   nearest-truck fallback at RVA `0x766984`). The active truck pointer is
   `*(game + 4)`.
3. **Initial garage loop** (RVA `0x7669aa`–`0x766aec`), iterating the locator
   vector at `world + 0x110`:
   * RVA `0x7669d0`: only locators with type `0` (`garage_station`).
   * RVA `0x7669d9`–`0x7669e2`: requires `*(int *)(game + 4) != 0` (active
     truck exists); otherwise the garage is skipped.
   * RVA `0x7669f1`: `FUN_00ae7bb0(activeTruck, matrix)` obtains the truck
     world matrix. Uses translation X (`matrix + 0x30`) and Z (`matrix + 0x38`);
     locator X/Z are at `locator + 4` / `locator + 8`.
   * Computes `dist = sqrt((locator.x - truck.x)^2 + (locator.z - truck.z)^2)`
     (square root call at RVA `0x766a3c`).
   * RVA `0x766a52`: compares the current level name with the literal
     `"level_proving"` at RVA `0x84d79c`. If equal, jumps to the unlock block
     at RVA `0x766a70` regardless of distance.
   * Otherwise RVA `0x766a5f` loads float `64.0f` from RVA `0x84d9dc` and RVA
     `0x766a65` compares it against `dist`; unlock happens only for strict
     `dist < 64.0` (equal or larger skips to RVA `0x766ad2`).
   * Unlock block RVA `0x766a70`–`0x766aca`: get-or-insert the garage map entry
     for the locator pointer (call `FUN_0043c320` at RVA `0x766a81`), then
     inline-clamp/add up to `4` (check at RVA `0x766a86`, add at RVA
     `0x766ac6`) so a missing/`0` entry becomes `4`. Calls `FUN_00b36490(0)`
     at RVA `0x766aca`.
4. **Supplied STG check**: for normal stages the STG `nDriveTruck` vehicle is
   parked within 8 world units of one garage, so exactly that garage starts at
   `4` and all others start absent/`0`. Examples: `coast` drive index 0 is at
   `(464.1, 136.5)`, 8.3 units from garage `(460.60, 143.97)`; `hill`
   `(472.9, 290.7)` is 5.5 units from `(478.39, 290.47)`; `plains`, `river`,
   `volcano` and `aftermath` similarly unlock the garage at their active
   truck's spawn. `flood`'s active truck at `(450.3, -404.8)` is far from its
   only garage `(-409.61, 430.11)`, so no garage is pre-unlocked there.
   `level_proving`'s sole STG spawn record is empty (`szType=""`); because of
   the `*(game + 4) != 0` guard, the garage loop does not execute before the
   later Proving Grounds fallback creates/selects `kraz255` (fallback spawn
   block occurs later in the same function, after locator creation).

## 4. Save / load

* `combine::SaveUserSave` (`FUN_00b56c40`, RVA `0x756c40`) writes each type-0
  locator's `xzOrg` (8 bytes) and `numGaragePoints` (4 bytes read through
  `FUN_0040bae0` at RVA `0x758f71`). There is **no garage unlocked byte**.
  The `"Game| Cant write isUnlocked."` check in the same function belongs to
  per-truck save records (`FUN_0040bc30`), not garages.
* `combine::LoadUserSave` (`FUN_00b61250`, RVA `0x761250`) reads the same
  records, finds type-0 locators by `xzOrg` distance below epsilon, and calls
  `FUN_00439ba0` (RVA `0x763c92` for garages) with the saved point amount,
  clamping to `4`. It does not rerun the new-game proximity initialization.

## 5. Garage receiving panel / delivery trigger

* The locked-garage interaction panel is built by `FUN_00b02c00` (RVA
  `0x702c00`) -> `FUN_0049af20` (RVA `0x9af20`) for type `0` (and type `3`).
* In the type-0 branch of `FUN_0049af20`:
  * RVA `0x9af20` branch reads current points with `FUN_0040bae0` and formats
    the caption/`(n/4)` denominator as `4`.
  * Sums `FUN_00b05fe0` over the active main truck's addon vector
    (`truck+0x12c..0x130`), then if `truck+0x458` is non-null reads
    `[trailer+8]+0x2e4` name and calls `FUN_00b05fe0` once for the trailer
    template (disassembly RVA `0x9b3d0`–`0x9b3ed`; it does **not** scan the
    trailer's addon vector).
  * If total is `0`, shows `game_receiving_garage_locked`; otherwise shows
    `game_receiving_garage_points` (`"Carrying: %d garage points"`) and adds
    the `game_receiving_unload` button, whose event is `0x101` subtype `2`.
* `GaragePoints` is read from `GameData/@GaragePoints` by `FUN_00b05fe0` (RVA
  `0x705fe0`); `FUN_00b047f0` resolves the template name and `sscanf("%d")`
  parses it, returning `0` when absent. Shipped carriers:

| Template | Kind | `GaragePoints` | Archive |
|---|---|---:|---|
| `b130_utility_load` | truck addon | 1 | Media |
| `kraz_tent` | truck addon | 2 | Media |
| `zil_utility` | truck addon | 1 | Media |
| `b157_garage_load` | truck addon | 2 | Chernobyl |
| `b505_garage_load` | truck addon | 2 | Chernobyl |
| `b133_utility_load` | truck addon | 3 | Aftermath |
| `trailer_gaz` | trailer template | 1 | Media |
| `trailer_tent_cart` | trailer template | 2 | Media |
| `trailer_tent` | trailer template | 4 | Media |

## 6. Delivery handler: `FUN_0049a840` (RVA `0x9a840`)

Handles event `0x101` subtype `2`. The garage branch is selected when
`**(int **)(this + 0x28) == 0` (RVA `0x9a8eb` compares type with `3`; else
RVA `0x9aa03` checks `== 0`).

### 6.1 Main-truck addons (RVA `0x9aa0b`–`0x9aada`)

* Loads active truck `truck = *(game + 4)` and iterates its addon vector
  `truck+0x12c..0x130`.
* For each addon: obtains its stored name at `addon+0x2e4` (SSO threshold
  `+0x2f8`) and calls `FUN_00b05fe0` at RVA `0x9aa69` to get
  `GameData/GaragePoints`.
* If value is `0`: advances to next addon; addon is kept.
* If value is nonzero: adds value to total `local_bc` (RVA `0x9aa72`), then
  removes the addon with `FUN_00ae7300(truck, index)` (call RVA `0x9aab5`,
  helper RVA `0x6e7300`) and resets index to `0` to re-scan the shortened
  vector. `FUN_00ae7300` invokes the addon object's first virtual slot with
  argument `1` and erases it from the vector.
* No cargo-type filter and no `FUN_00b36f70` stat call (that stat helper is
  only in the objective branch). All matching addons are removed even if the
  garage is already at `4`.

### 6.2 Attached trailer (RVA `0x9aada`–`0x9abbe`)

* `trailer = *(int *)(truck + 0x458)`.
* If non-null: RVA `0x9aae4` loads `eax = *(int *)(trailer + 8)`; RVA
  `0x9aae7` calls `FUN_0040c2f0` (RVA `0xc2f0`, returns the template-name
  string pointer at object `+0x2e4`); RVA `0x9aaec` calls `FUN_00b05fe0` to
  read that trailer template's `GameData/GaragePoints`.
* If value is `0`: leave trailer attached and untouched.
* If value is nonzero:
  * Adds value to total (RVA `0x9aaf5`).
  * RVA `0x9ab39` calls `FUN_00aeee00(truck)` (RVA `0xaeee00`) to detach the
    trailer: it clears the hitch/attachment data, resets `truck+0x458 = 0`,
    and restores the tractor's previous attachment state.
  * RVA `0x9ab3e`–`0x9ab47` calls virtual slot `+8` of the trailer object
    with argument `1` (same destroy/release call used when a trailer spawn
    fails), removing/deleting the trailer object.
  * Note: the trailer's own addon vector is **not** scanned for GaragePoints;
    only the trailer template's `GameData` value is counted, and the whole
    trailer is consumed.
* RVA `0x9ab49`–`0x9abbe` contains a second, byte-identical trailer block.
  It is dead in practice: if the first block ran, `FUN_00aeee00` has set
  `truck+0x458 = 0`; if it did not run (no trailer or zero points), the second
  block sees the same false condition.

### 6.3 Totals, toast, completion and clamping

* If `local_bc == 0`: the garage branch does nothing (no toast, sound, map
  write, or addon/trailer removal).
* If `local_bc != 0`:
  * RVA `0x9adb7`–`0x9add1`: formats `L"+%d %s"` with `game_garage_points`
    using the **raw total** `local_bc` (before clamping).
  * RVA `0x9adeb` calls `FUN_0040bae0` for `old` garage points.
  * Completion test (RVA `0x9adf2`–`0x9ae00`): true iff
    `old < 4 && old + local_bc >= 4`. There is no "all garages complete" scan
    in the garage branch.
  * If crossing: appends `L"\r\n"` (RVA `0x9ae02`), formats
    `game_item_unlocked` with `game_locator_garage` (RVA `0x9ae0f`–`0x9ae47`;
    produces `"Garage unlocked!"`), and plays `"game/unlock"` at RVA
    `0x9ae64`/`0x9ae7d`.
  * Otherwise (including already unlocked `old >= 4`): plays `"game/unload"`
    (RVA `0x9ae78`/`0x9ae7d`), still showing the `+N garage points` toast.
  * RVA `0x9ae91` calls `FUN_00439ba0` with `EAX = local_bc`, `ECX = game`,
    arg1 = locator pointer, arg2 = `0`. This adds
    `min(local_bc, 4 - old)` only when `old < 4`, so the stored value never
    exceeds `4`; on a real increment it calls `FUN_00b36490(0)`.
  * RVA `0x9aeb4` displays the toast via `FUN_00b7b8c0(..., 1, 0xff00)`.
  * RVA `0x9aeb9`–`0x9aef1`: if `DAT_00ccc4ac != 0 && *(int *)(DAT_00ccc4ac+8)==1`,
    calls Steam user/session update helper `FUN_00b3c1e0`.
* Sound position is built from the locator's `x/z` at RVA `0x9abc0` onward;
  all toast/sound text is concatenated into one wide string, e.g.
  `"+5 garage points\r\nGarage unlocked!"`.
* Sending more than needed still displays the full raw total, e.g.
  `trailer_tent` (`4`) plus a `zil_utility` addon (`1`) gives `+5 garage
  points` while stored progress becomes `4`.

## 7. Contrast with objective delivery

* Objective branch (type `3`) scans both active truck and attached trailer
  addon vectors for `LoadPoints` (`FUN_00b06050`, RVA `0x706050`) and removes
  those addons; it does not detach/delete the trailer itself and does not look
  at the trailer template's `GaragePoints`.
* Garage branch (type `0`) only removes main-truck addons with `GaragePoints`
  and, separately, consumes an attached trailer whose own template has
  `GaragePoints`; `LoadPoints` log addons and non-GaragePoints trailers are
  left untouched.
