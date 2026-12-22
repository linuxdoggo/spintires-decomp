# Objective delivery targets and lumber-mission logic

Recovered from `analysis/SpinTires.exe/pseudocode`, `analysis/Game.dll/pseudocode`,
the exported RTTI/function tables, direct `objdump` disassembly, and the XML
files in `Media.zip`, `ChernobylDLC.zip` and `AftermathDLC.zip`. No code was
run or patched.

## 1. Summary of the recovered rules

1. **Log cargo is the only cargo in the supplied game files.**
   `lumber_station` (locator type `2`, and `logs_kiosk` type `6`) is a source,
   not a delivery target. `objective_station` (type `3`) is the delivery target.
2. **Delivery value is the loaded cargo addon's `LoadPoints`, not the number of
   physical logs/spawns.** In the shipped XML there are only three log-cargo
   point values: short = 2, medium = 4, long = 6, plus the Aftermath B-133
   log addon = 3 (see section 2).
3. **Default objective target is 8 points per objective locator**; default
   garage target is 4 points. Completion is tested by crossing the target
   (`old < target && old + added >= target`).
4. **Progress is per locator**, stored cumulatively in a game-state map
   (`state + 0x5c`, key = locator pointer; garages use `state + 0x3c`). It is
   not stored in the STG locator record and is not derived from cargo types.
5. **Single-player (`SpinTires.exe`) is fixed at target 8 / clamp 8** and does
   not filter cargo against an allowed list: every active-truck/trailer addon
   with non-zero `LoadPoints` contributes and is unloaded.
6. **`Game.dll` supports per-locator ID overrides** parsed from the STG locator
   `szId` string (custom target points + allowed cargo list) and filters
   delivery to addons whose cargo type is in the allowed list. Shipped STGs do
   not use the custom syntax for objectives, so every shipped objective is
   target 8 with allowed `{logs_short, logs_medium, logs_long}`.
7. There are two behavioural differences worth preserving/deciding explicitly:
   * `SpinTires.exe` clamps delivered points to 8 (objective) / 4 (garage);
     `Game.dll` adds without clamping, so it can exceed the target.
   * `Game.dll`'s "all objectives complete" scan appears inverted/bugged in
     disassembly (section 5); `SpinTires.exe`'s scan is correct.

## 2. Carriers / points table from XML

`LoadPoints` is read from the resolved `GameData` node (single-player
`FUN_00b06050` / RVA `0x706050`: parses XML attribute `"LoadPoints"`).
`GaragePoints` is read by `FUN_00b05fe0` / RVA `0x705fe0` and is unrelated to
objective progress (it is for garage unlocking, target 4).

| Addon template | Source | `LoadPoints` | `ManualLoads` | Notes |
|---|---|---:|---:|---|
| `load_logs_short` | Media | 2 | 4 | base short |
| `load_logs_short_short` | Media | 2 (inherited) | 4 | `_parent="load_logs_short"` |
| `load_logs_short_trailer` | Media | 2 (inherited) | 4 | trailer variant |
| `load_logs_short_crane` | Media | 2 | 4 | crane variant |
| `load_logs_medium` | Media | 4 | 3 | base medium |
| `load_logs_medium_wide` | Media | 4 | 3 | explicit override |
| `load_logs_long` | Media | 6 | 2 | only long loader |
| `b130_log_load` | Media | 2 | 4 | parent `load_logs_short_short` |
| `b157_log_load` | Chernobyl | 2 | 4 | parent `load_logs_short_short` |
| `b505_log_load` | Chernobyl | 2 | 4 | parent `load_logs_short_short` |
| `b133_log_load` | Aftermath | 3 | 4 | parent `load_logs_medium`, explicit 3 |

Cargo-type XML (`classes/cargo types/*.xml`) maps each cargo to its addon:

| Cargo type | `BaseAddon` | `SpawnCount` |
|---|---|---:|
| `logs_short` | `load_logs_short` | 2 |
| `logs_medium` | `load_logs_medium` | 1 |
| `logs_long` | `load_logs_long` | 1 |

Model-brand XML (`classes/models/log_*_a.xml`) supplies the `LoadAddons`
attribute:

* `log_short_a.xml` → `GameData LoadAddons="load_logs_short"`
* `log_medium_a.xml` → `GameData LoadAddons="load_logs_medium"`
* `log_long_a.xml` → `GameData LoadAddons="load_logs_long"`

Thus a short delivery is worth 2 objective points, medium 4, long 6. With the
default target of 8: four short loads, two medium loads, one long + one short,
or a single long+medium (10) all complete a station; B-133's 3-point addon is
Aftermath-only.

## 3. Single-player `SpinTires.exe` evidence

Image base `0x400000`; addresses below are RVAs.

### 3.1 Target constants, clamp and completion

`FUN_0049a840` (RVA `0x9a840`, event `0x101`/subtype `2` unload handler):

* Objective branch (`**(int **)(param_1 + 0x28) == 3`) loops over the active
  truck and its attached trailer (`truck + 0x458`), summing `FUN_00b06050()`
  for every addon. No cargo-type check exists.
* For each addon it calls `FUN_00b36f70` (RVA `0x736f70`, Steam log-delivery
  stat tracking; compares addon strings at `+0x2e0/+0x2fc` with
  `"load_logs_short"` / `"load_logs_long"`), then removes the addon with
  `FUN_00ae7300(index)`.
* Reads prior progress with `FUN_0040bb50(locator)` (RVA `0xbb50`, map lookup in
  `global_state+0x5c` keyed by locator pointer), adds the delivered sum via
  `FUN_00439c10(global_state, locator, amount)` (RVA `0x39c10`).
* **Clamp 8:** `FUN_00439c10` at `0x439c25` compares `[eax]` with `8` and at
  `0x439c35` uses `edx = 8`; it clamps the map value to 8.
* **Completion threshold 8:** in `FUN_0049a840` disassembly at
  `0x49acb1: cmp edi, 8` (old >= 8 skips toast) and `0x49acc0: cmp edi, 8`
  (old+added crosses 8). The exact test is
  `old < 8 && old + added >= 8`.
* When crossed, it checks every locator in the world locator vector
  (`state+0x110`): if any type `3` locator still has
  `FUN_0040bb50(loc) < 8`, it appends `game_objective_complete`
  (`"Objective complete!"`); otherwise `game_objective_complete_all`
  (`"All objectives complete!"`). It plays positional sound
  `"game/rejoice"`. Otherwise it plays `"game/unload"`.
* It always displays a floating text line `"+%d %s"` with
  `game_load_points` (`"load points"`).

Garage analogue (for contrast): `FUN_00439ba0` (RVA `0x39ba0`) clamps the
garage map at `0x439bb5/0x439bc5/0x439bdb` to **4**, and `FUN_0049a840`
crossing checks at `0x49adf2` / `0x49adfd` use `4`.

`FUN_00b6f060` (RVA `0x76f060`, map/world marker pass):

* For objective locators (`type == 3`), `FUN_0040bb50(loc)` gives points; if
  `>= 8` (`cmp eax, 8` at `0xb70091`) the marker is drawn disabled grey
  `0xff808080` (otherwise normal). Label is formatted with
  `game_items_delivered` and hard-coded denominator 8
  (`push 0x8` at `0xb7009b`), i.e. `(%s %d/%d)`.
* Garage markers similarly use denominator **4**.
* Objective/lumber types map to `game_locator_objective` /
  `game_locator_lumber`.

### 3.2 Progress save/load

`combine::SaveUserSave` (documented absolute `0x00b56c40`, RVA `0x756c40`)
writes after the garage section:

* `u32 numObjectives`, then per objective locator:
  * 8 bytes `xzOrg` (`x,z` floats) copied from locator `+4`
  * 4 bytes `numObjectivePoints` read with `FUN_0040bb50(locator)`
* then `u32 numCloakings`, etc.

`combine::LoadUserSave` (RVA `0x761250`) reads the same records back
(`"Game| Cant read numObjectives."` / `"numObjectivePoints."` around lines
1456–1595 of `00761250.c`), matches a type-3 locator by `xzOrg` distance
below epsilon (`_DAT_00c532c4`), and restores points through the clamp helper
`FUN_00439c10`. Garage records are the same format restored via
`FUN_00439ba0`. So saved progress is keyed by locator world XZ, not by a
locator index or ID string.

### 3.3 Lumber station loading (`lumber_station` / `logs_kiosk`)

* Station panel creation: `FUN_0049af20` (RVA `0x9af20`) for type 3 objective
  uses caption `game_receiving_load_caption` ("Objective reached - unload
  truck"); it sums `FUN_00b06050()` over truck + trailer addons for the
  "Loaded: %d points" line, shows "No load" if zero, and adds the Unload
  button if non-zero.
* Lumber panel: `FUN_004985f0` / `FUN_00498660` (RVAs `0x985f0`/`0x98660`).
  If `panel+0x2c == 0` it is a normal lumber station using
  `game_lumber_load_up` ("Load up"); non-zero is logs-kiosk/manual mode using
  `game_lumber_spawn` ("Spawn"). Three choices are presented with icons
  `gui/logs_short__a.tga`, `gui/logs_medium__a.tga`, `gui/logs_long__a.tga`.
* Selection data in `.data` at VA `0x00cadd10`:
  * `+0x00`: 3 pointers to model brand names `"log_short_a"`,
    `"log_medium_a"`, `"log_long_a"`.
  * `+0x0c` (`0xcadd1c`): integer spawn counts `{2, 1, 1}` (matches
    `SpawnCount` in the cargo XML); used by kiosk spawn
    `FUN_00b02df0` (RVA `0x702df0`) at `0xb02ec5`.
  * `+0x1c` (`0xcadd28`): clickable row IDs `{1, 2, 3}`.
  * Global selected index `DAT_00cadd0c` (initial `-1`) is set by
    `FUN_004983b0` (RVA `0x983b0`) on click.
* `FUN_00497760` (RVA `0x97760`) resolves the selected model's
  `GameData.LoadAddons` attribute, validates truck compatibility, and fills
  globals `DAT_00cce574` (the addon name string; `+0x14` size at
  `DAT_00cce588`) and the status text.
* Load button event `0x101`/`4` → `FUN_00497480` → `FUN_004974d0`
  (RVA `0x974d0`):
  * If `panel+0x2c != 0` (kiosk/manual): calls `FUN_00b02df0` to spawn loose
    log models using the brand table above and count `{2,1,1}`.
  * Else if not already marked loaded (`panel+0x30 == 0`) and selected addon
    name non-empty: calls `FUN_00b0bb90(truck, addonName, locator)`
    (RVA `0x70bb90`) to install the cargo addon on the truck; on success sets
    `panel+0x30 = 1`, shows `"+%d load points"` from `FUN_00b06050()`, plays
    `"game/logs_load"`; on failure shows `game_position_blocked` and plays
    `"game/error"`.
* Event `0x101`/`5` toggles/rebuilds the lumber panel (`DAT_00ccc492` flag in
  `FUN_00497480`), used for the kiosk-vs-load-area state.
* `ManualLoads` (`4/3/2` in XML) is present on log addons; the supplied
  analysis pass did not trace the loose-log packing/collection implementation
  that consumes it.

### 3.4 World interaction and server/network echo

* `FUN_0049a610` (RVA `0x9a610`) is a per-frame world pass: for garage stations
  (`type 0`) if truck has `GaragePoints` or for objectives (`type 3`) if truck
  has `LoadPoints`, it pushes/updates the locator-associated object transform
  (`FUN_00a83850`).
* `FUN_0049af20` constructs the station interaction panel; the unload button
  invokes event `0x101`/`2` handled above.
* `FUN_00b3e320` (RVA `0x73e320`) is the legacy message applicator for
  `MsgClientServerGameUpdate_t`: it reads byte deltas for garage/objective/
  cloak counts and applies them through `FUN_00439ba0` / `FUN_00439c10` /
  cloak update; objective points are clamped to 8 by the same helper.
* Localisation keys in `strings/en/game.txt`: `game_locator_objective`,
  `game_locator_lumber`, `game_receiving_load_caption`,
  `game_receiving_load_load`, `game_receiving_load_no_loads`,
  `game_receiving_unload`, `game_objective_complete`,
  `game_objective_complete_all`, `game_items_delivered`, `game_load_points`,
  `game/lumber_load_up`, `game/lumber_spawn`, `game/logs_load`,
  `game/unload_logs`, `game/load_points`, `game_load_available_cargoes`.

## 4. `Game.dll` evidence (newer/co-op objective model)

Image base `0x10000000`; addresses below are RVAs.

### 4.1 Locator layout and ID grammar (`FUN_100968f0`, `FUN_10096df0`)

`Game.dll` locators are stride `0x98` (`FUN_100a1960`, RVA `0xa1960`; STG
reader `FUN_100a2150`). Relevant fields:

* `+0x00 u32 type`; `+0x04 x`, `+0x08 z`, `+0x0c dirX`, `+0x10 dirZ`,
  `+0x14 width`, `+0x18 length` (same order as EXE)
* `+0x5c std::string label/ID` (string size at `+0x70`)
* `+0x78 float` radiation intensity for types 8/9 (`FUN_10096df0` `this` is
  `locator+0x78`)
* `+0x7c u32 targetPoints`
* `+0x8c..+0x94` vector of allowed cargo-type handles (begin/end/cap; count is
  `(*(u32*)(loc+0x90) - *(u32*)(loc+0x8c)) >> 2`, used at `FUN_10064f20`
  and `FUN_100273b0`)

`FUN_10096df0` (RVA `0x96df0`, called from `FUN_100968f0` with
`this=loc+0x78`, input/output string at `loc+0x5c`, target out `loc+0x7c`,
cargo-list out vector) parses the STG `szId` string split on `"|"` (delimiter
at VA `0x10100508`; splitter `FUN_100a4130`). First token is parsed base-10
with `strtoul`.

* **Type 3 `objective_station`:**
  * If `token[0] == 1` **and token count >= 4**:
    * `targetPoints = atoi(token[2])` (`0x10096ef1: edi=2`, call at
      `0x10096ef9`)
    * `label = token[1]` (`edi=1` call at `0x10096f2b`)
    * allowed cargo list = `token[3..count-1]` (loop at `0x10096fe8..0x1009700a`;
      each string resolved via `FUN_1009f070`)
    * Syntax: `1|<label>|<points>|<cargo1>[|<cargo2>...]`
  * Otherwise (empty, malformed, token0 != 1, or fewer than 4 tokens):
    * **`targetPoints = 8`** (`mov dword [eax], 8` at `0x10097018`)
    * `label = "locator_objective"` (string at `0x100fcc80`, assigned at
      `0x10097025`)
    * allowed cargo list defaults to **`logs_short`, `logs_medium`,
      `logs_long`** (strings at `0x101004e4`, `0x101004f0`, `0x101004fc`,
      pushed at `0x10097042..0x100970a7`).
* **Type 2 `lumber_station` / type 6 `logs_kiosk`:**
  * If `token[0] == 1` and token count >= 3:
    * `label = token[1]`
    * allowed cargo list = `token[2..count-1]`
    * Syntax: `1|<label>|<cargo1>[|<cargo2>...]` (no points field).
  * Otherwise label is `"locator_lumber"` / `"locator_logs_kiosk"` and cargo
    list defaults to the three log cargoes. No objective target is set for
    these types.
* **Type 0 `garage_station`:**
  * If `token[0] == 1` and token count == 3:
    * `targetPoints = atoi(token[2])`, `label = token[1]`
    * Syntax: `1|<label>|<points>`
  * Otherwise **`targetPoints = 4`** (`mov dword [eax], 4` at `0x10096f63`)
    and label `"locator_garage"` (`0x101004a0`).
* Types 1/5 keep the supplied ID string; types 4/7 ignore it; types 8/9 parse
  the whole string with `atof` into `loc+0x78` (radiation intensity).

`FUN_10096c20` (RVA `0x96c20`) contains a parallel default initializer for
newly created locators that also fills defaults `logs_short`/`logs_medium`/
`logs_long` when the cargo vector is empty.

Shipped STG locator IDs relevant to objectives:

* All `objective_station` IDs are empty **except** `chernobyl`'s second
  objective at `(184.39, -415.34)`, whose STG ID is `"2"`. Since its first
  token is `2` (not `1`), `FUN_10096df0` takes the default branch: target 8,
  all three log cargoes, label `locator_objective`. The `id="2"` carries no
  parsed override in the shipped code.
* All shipped lumber stations have empty IDs, so allowed cargo is all three
  log types.
* No shipped STG uses the `1|...` override syntax.

### 4.2 Cargo loading and delivery (`FUN_100273b0`, RVA `0x273b0`)

* Picks the allowed cargo vector from `current_locator + 0x80`/`+0x8c`
  (observed accesses `puVar5[3]`, `puVar5[4]` = `loc+0x8c`, `loc+0x90`). On
  `level_proving` it instead uses the global default cargo list from
  `FUN_1009efc0()`.
* Iterates the truck's addon vector (`truck+0x12c` .. `truck+0x130`; each item
  is an addon/physics object).
* For each addon compares addon cargo-type handle `*(u32*)(addon+0x3b0)`
  against the allowed list. Only matching addons participate:
  * adds `*(int*)(addon+0x3ac)` (cargo `LoadPoints`) to total
  * calls `FUN_10002330(locator, addon, points)` (Steam achievements)
  * plays the addon's cargo unload sound (name from cargo type object at
    `addon+0x3b0`, string offset `+0xc8`)
  * removes the addon via `FUN_10090ce0()`.
* If total > 0, calls `FUN_1003b220(locator, game_state, total)` and refreshes
  the panel (`FUN_100275a0`). If no allowed cargo is on the truck, nothing is
  unloaded and no points move.
* `Game.dll` local load path `FUN_1001dbb0` (RVA `0x1dbb0`) calls the EXE
  `0xb0bb90` log-addon installer and reads `addon+0x3ac` for the
  `game_load_points` toast, matching the EXE addon points.

### 4.3 Progress update and completion (`FUN_1003b220`, RVA `0x3b220`)

* `FUN_1003b1a0(game_state, locator)` / `FUN_1003b120(game_state, locator)`
  read objective/garage points from maps at `game_state+0x5c` /
  `game_state+0x3c` keyed by locator pointer; `FUN_1003b200` /
  `FUN_1003b180` add un-clamped deltas to those maps; `FUN_1003c700` is the
  insert-or-find used when the key is absent (returns 0 initially).
* `FUN_1003b220(locator, game_state, delta)`:
  * old = read objective points; adds `delta` into map (no clamp).
  * target = `*(u32*)(locator+0x7c)`.
  * Completion fires iff `old < target && target <= old + delta`
    (`0x1003b29a: cmp old,target; jae ...; 0x1003b2a4: cmp new,target; jb ...`).
  * On completion, logs `"+%d load points"` (`game_load_points`), then decides
    between `game_objective_complete_all` and `game_objective_complete` using
    the scan described below, appends it to the toast text, and plays
    `"game/rejoice"`. On a non-completing delivery it plays `"game/unload"`.
  * Shows the text through `FUN_1003b5c0` into the HUD if local game mode is
    active.
* **All-complete scan (observed bug/inversion):** in `FUN_1003b220`
  disassembly at `0x1003b2e5..0x1003b307`, the loop takes each locator from
  `DAT_1013e314` chain (`+0x110` vector) and does
  `cmp dword [locator], 3; je 0x1003b305` — i.e. it **skips type-3 objective
  locators** and compares other locator types against the *objective* map
  (`FUN_1003b1a0`) and their `+0x7c` target. Garages (`target=4`, objective
  map value 0) therefore keep the flag false on any stage containing a garage.
  Contrast the EXE routine at `0x49acf6`, which correctly skips non-type-3 and
  checks type-3 delivered < 8. Unless there is an unmodeled difference in the
  list source, `game_objective_complete_all` from this path is effectively
  unreachable on normal stages; treat as an original-code bug and decide
  whether the port should emulate it or use the intended EXE rule.
* Helper `FUN_1003c6d0` (RVA `0x3c6d0`) returns `8 if delivered < target else
  0` for objectives; `FUN_1003c670` (RVA `0x3c670`) returns
  `4 if delivered < target else 0` for garages (both use +0x7c target).
* Panel activation `FUN_10064f20` (RVA `0x64f20`): `type 3` station is active
  only while `delivered < target`; type 2/6 are always active. It also sizes
  the wanted-cargo icon row from `(loc+0x90 - loc+0x8c) >> 2` (capped at 10,
  displayed row 5).
* Labels:
  * `FUN_10064d10` (RVA `0x64d10`): for type 3, if delivered < target →
    `game_receiving_wanted_loads` ("Wanted:"); else
    `game_objective_complete` ("Objective complete!").
  * `FUN_100275a0` (RVA `0x275a0`) objective panel / `FUN_1001f830` garage
    panel format `game_receiving_progress` ("Delivered: %d/%d") from
    delivered and `locator+0x7c`, and set progress-bar fill to
    `clamp(delivered / target, 0.0, 1.0)` (`DAT_100fcb74 = 1.0f`).
  * `FUN_10064b80` (RVA `0x64b80`) writes the same progress string for inline
    markers and computes fill similarly (uses `+0x7c`).
* Network update handler `FUN_10079150` (RVA `0x79150`) receives
  `MsgClientServerGameUpdate_t`: iterates locator types `0` (garage), `3`
  (objective), `4` (cloak), applies deltas via `FUN_1003b180`/`FUN_1003b200`
  (un-clamped), and fires `ui_game_garage_unlocked` /
  `ui_game_objective_points` toasts plus `"game/success"` audio. Sender-side
  packing/message layout is in `FUN_1003e320` (EXE RVA `0x73e320`).
* Cargo-type handles are resolved by `FUN_1009f070` from strings; in the
  supplied archives only `logs_short`, `logs_medium`, `logs_long` cargo types
  exist. Game.dll also references achievement counters `RiceBagsDelivered`,
  `MetalPipesDelivered`, and cargo names `rice_bags`/`metal_pipes`
  (Chernobyl/China-era content), but those cargo XML files/addons are not in
  the supplied archives.

## 5. Ambiguities / decisions for implementation

* **Target source:** For shipped stages the target is always `8`, and for
  single-player it is a literal constant (no STG/XML target field). Only
  `Game.dll` parses an override from the locator ID string. Implement the
  default 8 (and optionally the ID grammar); do not expect target values in
  `decodeLocators` output beyond `id`.
* **Custom ID grammar edge cases:** In `Game.dll`, an objective ID with fewer
  than 4 tokens (e.g. `1|name|12` without a cargo token), or with token0 not
  parseable as decimal 1, silently falls back to target 8 + all log cargo.
  Garage requires exactly 3 tokens; lumber/kiosk requires at least 3. Cargo
  tokens resolve via cargo-type names (`logs_short`, `logs_medium`,
  `logs_long`); an unresolved cargo token is skipped (the append happens only
  if `FUN_1009f070` returns non-null).
* **SP vs DLL cargo filtering:** `SpinTires.exe` unloads all nonzero
  `LoadPoints` addons on the current truck + trailer without checking cargo
  type; `Game.dll` unloads only addons whose cargo type matches the locator's
  allowed list and leaves other addons installed. Since the supplied data only
  gives `LoadPoints` to log addons, both agree for shipped single-cargo trucks
  unless the port adds non-log `LoadPoints` mods.
* **Clamp vs overshoot:** `SpinTires.exe` caps stored objective progress at 8
  (and garage at 4). `Game.dll` stores `old + delta` unbounded, so a long load
  (6) plus medium (4) on a fresh station stores 10/8. Display progress is
  clamped to 100% for the bar, string prints raw values.
* **Completion-all behaviour in `Game.dll` is suspect** (section 4.3). It may
  be an original bug; the EXE rule (all type-3 locators delivered >= 8) is the
  coherent intended semantics.
* **Station reuse after completion:** `FUN_0049a840` itself has no
  "already complete" guard; if invoked it still unloads cargo and calls the
  clamp/add, but produces no completion toast (old >= 8). The map marker
  greys at >=8 (`0xb70096`), and `Game.dll` marks completed objective stations
  inactive (`FUN_10064f20`). A port should disable/normalize unloading at a
  completed station, or mimic the low-level no-progress behaviour.
* **Manual kiosk packing:** `SpawnCount`/table counts `{2,1,1}` and
  `ManualLoads` values (`4/3/2`) are recovered, and `FUN_00b02df0` spawns
  loose log models at the kiosk, but the loose-log pickup/packing loop into a
  truck addon was not traced to completion in this pass. Normal (non-hardcore)
  lumber loading is simply addon installation via `FUN_00b0bb90` with no
  apparent supply limit.
* **Progress identity:** In-memory maps key by locator pointer; save games
  persist `(x, z, points)` per locator and match on `xzOrg` proximity. There
  is no separate progress keyed by cargo type; one total per objective
  locator.
