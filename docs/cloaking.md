# Cloaking (locator type 4) and radiation (types 8/9)

Recovered from `analysis/SpinTires.exe` and `analysis/Game.dll` pseudocode and
disassembly. RVAs are module-relative; `SpinTires.exe` is loaded at `0x400000`
(so RVA `0x779730` = VA `0x00b79730`) and `Game.dll` at `0x10000000` (RVA
`0x3b7a0` = VA `0x1003b7a0`).

## Summary

* A `cloaking` locator (type 4) is **not** a rectangle and ignores its own
  `width`, `length` and `id`. Every type-4 locator hides a **disc of radius
  220.0 world units** around its `xzOrg`.
* Cloaking is implemented as a *fog-of-war mask texture* owned by the in-game
  map/UI object (`MapUI`): an `IDirect3DTexture9` with format `D3DFMT_L8`
  (`0x32`), `D3DPOOL_MANAGED` (`1`), one mip level, sized
  `W = 7 * terrain.cellsX + 1`, `H = 7 * terrain.cellsZ + 1`.
  * `byte == 0` at a texel means **cloaked / unexplored**.
  * `byte == 0xb0` (176) means **revealed**.
* The point-in-cloak test is `FUN_00b79730` (RVA `0x779730`): map world `(x,z)`
  into a texel, lock a 1x1 rect, return `*pBits == 0`.
* Cloaking is lifted when the player (single-player) or the server update
  (multiplayer) removes a type-4 locator. Removal stamps a disc of radius
  **228.0** around the locator's `xzOrg` (`0` -> `0xb0`), adds the locator
  pointer to a per-map `std::set<Locator*>` ("removed" set), plays UI / audio
  events, updates the `ACH_LEVEL_CLOAKING_*` achievement check, and is saved
  in user saves as a compact locator list.
* `Game.dll` (the newer gameplay layer) does not duplicate the texture work: it
  queries the **same** `MapUI` layout with `FUN_1003b7a0` (point-in-cloak) and
  `FUN_1003b580` (removed-set contains) and calls back into `SpinTires.exe`
  `0x00783880` to perform the reveal. `Game.dll` additionally parses and
  rasterises radiation locators (types 8 and 9) for the minimap.

## Evidence map

### SpinTires.exe

| RVA | Symbol | Role |
|---:|---|---|
| `0x779730` | `FUN_00b79730` | Point-in-cloak test: world XZ -> fog texel, `pixel == 0` |
| `0x784ca0` | `FUN_00b84ca0` | MapUI constructor: creates fog texture, fills with `0xb0`, punches 220-radius zero discs for every type-4 locator |
| `0x783880` | `FUN_00b83880` | Reveal/remove: stamps 228-radius disc (`pixel <= 0xb0 ? 0xb0`), inserts locator into removed set, runs achievement check, loops type-4 locators |
| `0x784410` | `FUN_00b84410` | Draws pending cloaking-locator markers (records in `DAT_00ccd5b8`), fades by distance, shows `game_cloaking_distance` within 32.0 |
| `0x786070` | `FUN_00b86070` | Map renderer; calls `0x784410` |
| `0x78af10` | `FUN_00b8af10` | Per-frame locator scan: for unremoved type-4 locators, calls `FUN_00b85c60` / `FUN_00b85a70` and pushes a pending record (`FUN_00411ba0`) |
| `0x78dfb0` | `FUN_00b8dfb0` | World/HUD update: pending records within **10.0** units of player trigger `game_cloaking_removed`, `FUN_00b83880(...,0)`, `game/uncloaking` |
| `0x73e320` | `FUN_00b3e320` | `MsgClientServerGameUpdate_t` handler: per-cloak byte flag -> toast `ui_game_cloaking_remove`, Steam name lookup, `game/success`, `FUN_00b83880(...,1)` |
| `0x736a80` | `FUN_00b36a80` | "All cloaking locators removed" check -> level-specific achievement id -> `FUN_00b35e80` |
| `0x735e80` | `FUN_00b35e80` | Achievement unlock helper |
| `0x76f060` | `FUN_00b6f060` | Map/HUD labels & icons; hides type-0 garage entry when progress==0 and cloaked; draws `game_locator_cloaking` entries from separate global list |
| `0x771aa0` | `FUN_00b71aa0` | Map icon renderer; hides type-0 garage and type-1 fuel icons while cloaked; type-4 icon only drawn while locator is **not** in removed set |
| `0x774e00` | `FUN_00b74e00` | HUD/map markers incl. trucks/trailers; hides vehicle marker/labels while their plotted position is cloaked |
| `0x74f6a0` | `FUN_00b4f6a0` | Map/HUD draw orchestrator (calls `0x76f060`, `0x771aa0`) |
| `0x7973e0` | `FUN_00b973e0` | In-game HUD orchestrator (calls `0x774e00`, `0x795110`) |
| `0x795110` | `FUN_00b95110` | Per-frame world/HUD update (calls `0x78dfb0`, `0x40cac0`) |
| `0x756c40` | `FUN_00b56c40` | `SaveUserSave`: writes fog texture W,H,rows and `numCloakings` entries `{xzOrg(8), isRemoved(1)}` |
| `0x761250` | `FUN_00b61250` | `LoadUserSave`: reads fog texture and cloaking entries; replays removed ones through `0x783880` |
| `0x75a660`, `0x75dc00` | `FUN_00b5a660`, `FUN_00b5dc00` | Older/variant save-load paths; also mention `nCloakingWidth/Height` and call `0x783880` |
| `0x765af0` | `FUN_00b65af0` | Stage/game loader; constructs MapUI via `0x784ca0` |
| `0x00bbc0` | `FUN_0040bbc0` | Removed-set contains: `MapUI+0x7c` std::set keyed by locator pointer; returns `node != end` |
| `0x00eda0` | `FUN_0040eda0` | Removed-set insert (lower_bound + `_Tree` insert at `0x013930`) |
| `0x00eea0` | `FUN_0040eea0` | Removed-set find |
| `0x00bae0`, `0x00bb50` | `FUN_0040bae0`, `FUN_0040bb50` | Progress map lookups used by `0x76f060` (garage/objective state) |
| `0x011ba0` | `FUN_00411ba0` | Push pending cloaking record into `DAT_00ccd5b8` vector (stride `0x848`) |
| `0x785c60`, `0x785a70` | `FUN_00b85c60`, `FUN_00b85a70` | World-space marker/effect helpers for pending cloaking locators (radius args 10.0/9.5 and 9.0) |
| `0x00cac0` | `FUN_0040cac0` | Statistics overlay; formats `game_statistics_cloakings` from stats `+0xd4/+0xd8` |
| `0x7bdd80` | `FUN_00bbdd80` | STG reader: locator record layout (see `docs/locators.md`) |
| `0x6d71d0` | `FUN_00ad71d0` | EXE locator type name table (types 0..6 only; no 7..9) |

### Game.dll

| RVA | Symbol | Role |
|---:|---|---|
| `0x3b7a0` | `FUN_1003b7a0` | Point-in-cloak on the shared `MapUI` fog texture (`EDI=MapUI`, `ESI=terrain`, stack arg = `float xz[2]`) |
| `0x3b580` | `FUN_1003b580` | Removed-set contains (`MapUI+0x7c/+0x94`, key = locator pointer) |
| `0x3c8e0` | `FUN_1003c8e0` | Map set iterator/find helper |
| `0x97280` | `FUN_10097280` | Extended locator type-name lookup (returns 8 = `radiation_disc`, 9 = `radiation_rectangle`) |
| `0x963b0` | `FUN_100963b0` | XML/property locator parser: `Type`, `Pos`, `Name`, `Radius`/`Width`/`Length`, `RadiationDPS` (+0x78), `PointsToUnlock`/`PointsToComplete` (+0x7c) |
| `0x79150` | `FUN_10079150` | `MsgClientServerGameUpdate_t` handler (mirror of `0x73e320`); type-4 byte flag -> toast, then calls EXE `0x00783880` through `0xb83880` interface |
| `0x449e0` | `FUN_100449e0` | Positional help overlays (`help_cloaking_area`, `help_garage`, `help_fuel_station`); uses `0x3b7a0`/`0x3b580` |
| `0x45d30` | `FUN_10045d30` | Map locator marker list builder; calls `0x3b7a0` for types 0..3/6 and `0x3b580` for type 4 |
| `0x41470` | `FUN_10041470` | Garage/objective map list; skips cloaked entries with state 0 |
| `0x41c20` | `FUN_10041c20` | Truck map/HUD marker; skips marker when point-in-cloak returns 1 |
| `0x438a0` | `FUN_100438a0` | Rescue/garage marker scan; skips cloaked locators |
| `0x3e860` | `FUN_1003e860` | `combine::DRIVE_NAVIGATION` constructor: cartography mesh, minimap icon textures, calls radiation builder |
| `0x45080` | `FUN_10045080` | Standalone wrapper (no indexed caller; likely vtable/Lua entry): loads current zone/device and calls `0x450d0(eax=DRIVE_NAVIGATION, zone, device)` |
| `0x450d0` | `FUN_100450d0` | Builds the 2048x2048 radiation map render target at `DRIVE_NAVIGATION+0x64`; clears background colour, loops locators and dispatches type 8/9. Called directly by `0x3e860` |
| `0x453e0` | `FUN_100453e0` | Rasterises a `radiation_disc` (16-segment fan) |
| `0x456c0` | `FUN_100456c0` | Rasterises a `radiation_rectangle` (oriented quad) |
| `0x3b5e0` | `FUN_1003b5e0` | Enqueues HUD warning `game_radiation_damage` |
| `0x5b680` | `FUN_1005b680` | Damage-accumulator that calls `0x3b5e0` when vehicle damage is applied |
| `0xa45d0` | `FUN_100a45d0` | Registers `SpinTires/Minimap.fx` parameters: `g_mView`, `g_texCartography`, `g_texFogOfWar`, `g_texRadiationMap`, `g_texRadiationFill`, `g_vMapSize` |
| `0xb4ba0` | `FUN_100b4ba0` | Reads `Radiation` config group (`HarmlessRadiation`, `HugeRadiation` floats) |
| `0xa1d40` | `FUN_100a1d40` | Validation helper: rejects/errors when a locator list contains type 8 or 9 |

Relevant strings: `ui_game_cloaking_remove`, `game_cloaking_removed`,
`game/uncloaking`, `game/success`, `game_locator_cloaking`,
`game_locator_garage`, `game_locator_fuel`, `game_cloaking_distance`,
`game_statistics_cloakings`, `help_cloaking_area`, `game_radiation_damage`,
`RadiationDPS`, `radiation_disc`, `radiation_rectangle`, `cloaking`,
`env/icon_cloaking`, `gui/radiation__d_a.tga`,
`ACH_LEVEL_CLOAKING_{COAST,FLOOD,HILL,PLAINS,RIVER,VOLCANO,CHERNOBYL,CHINA_CAN,CHINA_VIL,URAL}`.

## Data model

### Locator (STG record, both modules)

```
+0x00 u32  eType          4 = cloaking, 8 = radiation_disc, 9 = radiation_rectangle
+0x04 f32  xzOrg.x        world X
+0x08 f32  xzOrg.z        world Z
+0x0c f32  xzDir.x        XZ direction (used by radiation_rectangle; ignored by cloaking)
+0x10 f32  xzDir.z
+0x14 f32  fWidth         type 9: width; type 8: radius; cloaking: ignored
+0x18 f32  fLength        type 9: length; type 8: ignored; cloaking: ignored
+0x5c ...  szId           cloaking: ignored; radiation: numeric id string in DLC data
```

`Game.dll`'s parsed runtime locator (`0x963b0`, stride `0x98`) keeps the same
position fields at `+0x04/+0x08` after `Pos` transform, direction at
`+0x0c/+0x10`, `Radius`/`Width` at `+0x14`, `Length` at `+0x18`, and adds:

```
+0x5c char[0x1c] Name
+0x78 f32        fRadiationDPS   (types 8/9 only; default 10.0 at 0x10105f10)
+0x7c u32        PointsToUnlock / PointsToComplete
```

### Terrain/Zone object used by fog mapping (SpinTires.exe)

```
+0x04 u32  cellsX         terrain grid cells X -> fog W = cellsX*7 + 1
+0x08 u32  cellsZ         terrain grid cells Z -> fog H = cellsZ*7 + 1
+0x0c f32  minX           world X of texture left edge
+0x10 f32  minZ           world Z of texture top edge
+0x14 f32  sizeX          world X extent
+0x18 f32  sizeZ          world Z extent
+0x110 Locator** begin    (vector of locator pointers)
+0x114 Locator** end
```

(`0x771aa0` and `0x774e00` also read `+0x7` = `1.0 / (something)` for map
projection; unrelated to fog.)

### MapUI object (SpinTires.exe, shared with Game.dll)

```
+0x7c std::set<Locator*>  removed/uncloaked set, key = 4-byte locator pointer
+0x94 ...                 set end/header field used by 0x00bbc0/0x00eea0
+0xbc IDirect3DTexture9*  fog-of-war mask (null if map texture unavailable)
```

### Constants

| Constant | SpinTires.exe VA | Value | Use |
|---|---|---:|---|
| Cloak disc radius | `0xc57768` (double) | `220.0` | Constructor zero-disc radius; 0x783880 bounding-box margin |
| Reveal radius | `0xc57760` (double) | `228.0` | 0x783880 distance test for clearing pixels |
| Pending-record trigger distance | `0xc53214` (float) | `10.0` | 0x78dfb0 removal distance; also passed to 0x785c60 |
| Pending-marker fade distance | `0xc4fa74` (float) | `32.0` | 0x784410 shows `game_cloaking_distance` label |
| Base revealed texel | code | `0xb0` | constructor `memset`; reveal clamps `<=0xb0` to `0xb0` |
| Cloaked texel | code | `0x00` | constructor disc `memset(...,0,...)`; 0x779730 tests `==0` |
| Game.dll texel half offset | `0x100fb758` (float) | `0.5` | `0x3b7a0` coordinate rounding; `0x456c0` half-size factor |
| Game.dll segment step | `0x1010605c` (float) | `pi/8` (`0.3926991`) | 16-segment disc fan |
| Game.dll RadiationDPS default | `0x10105f10` (float) | `10.0` | `0x963b0` when `RadiationDPS` missing |

Note: `0xc57768` (220) and `0xc57760` (228) are adjacent 8-byte doubles in
`.rdata`; they are easy to swap by accident.

## Algorithms

### 1. Point-in-cloak test — `0x779730` (SpinTires.exe)

Calling convention is custom: `EAX = Terrain/Zone*`, `[esp+4] = MapUI*`,
`[esp+8] = const float* xz`, `ret 8`. Returns `char`:
`1` = cloaked, `0` = revealed/no map texture.

```c
bool IsPointCloaked(const MapUI* map, const float* xz, const Zone* zone) {
    if (!map->texture) return false;                  // [map+0xbc] == 0
    D3DSURFACE_DESC desc;
    map->texture->GetLevelDesc(0, &desc);             // vtable +0x44
    const int W = (int)desc.Width;                    // desc+0x18
    const int H = (int)desc.Height;                   // desc+0x1c

    // __ftol at 0x8bac20 is truncation toward zero (cvttsd2si)
    int cx = (int)(((xz[0] - zone->minX) / zone->sizeX) * (float)W);
    if (cx < 0) cx = 0;
    else if (cx > W - 2) cx = W - 2;
    int cz = (int)(((xz[1] - zone->minZ) / zone->sizeZ) * (float)H);
    if (cz < 0) cz = 0;
    else if (cz > H - 2) cz = H - 2;

    D3DLOCKED_RECT lr;
    RECT r = { cx, cz, cx + 1, cz + 1 };              // single texel (x=col, z=row)
    map->texture->LockRect(0, &lr, &r, 0);            // vtable +0x4c, 5 pushed args
    // D3DLOCKED_RECT on 32-bit: { int Pitch at +0; void* pBits at +4; }
    bool cloaked = (*(const uint8_t*)lr.pBits == 0);
    map->texture->UnlockRect(0);                      // vtable +0x50
    return cloaked;
}
```

Exact details from disassembly:

* `W`/`H` come straight from `GetLevelDesc`; **no `-1`** is used in the forward
  mapping in this function.
* The rect is `{ left=cx, top=cz, right=cx+1, bottom=cz+1 }`.
* `LockRect` arguments are `(texture, 0, &lockedRect, &rect, 0)`. The HRESULT
  is stored in global `0xcadc48` and ignored.
* If `GetLevelDesc`/`LockRect` fail, the function still reads the stack output
  buffer; real callers only reach it when the map texture exists.

`Game.dll` mirror `FUN_1003b7a0` (RVA `0x3b7a0`): `EDI = MapUI`,
`ESI = Terrain`, stack arg = `float xz[2]`, `ret 4`:

* Same `GetLevelDesc` -> `W,H`; same single-texel `LockRect` with flags
  `0x8010`; reads `pBits[0]`; `UnlockRect`; returns `pBits[0] == 0`.
* Coordinate mapping uses `worldX = terrain.cellsX * terrain.cellSize`
  (`terrain[+4] * terrain[+0x1c]`) and the half-texel constant `0.5`
  (`0x100fb758`), rounded with `fistp`/`ROUND`. It clamps to `W-2`/`H-2` and
  treats `[MapUI+0xbc] == 0` as "not cloaked" (`return 0`).

### 2. Fog texture construction — `0x784ca0` (SpinTires.exe)

Called once from stage/game loader `0x765af0`. Creates the texture via
`IDirect3DDevice9::CreateTexture(W, H, 1, 0, D3DFMT_L8=0x32,
D3DPOOL_MANAGED=1, &tex, 0)` and stores it at `MapUI+0xbc`.

```c
void InitFog(MapUI* map, const Zone* zone) {
    const int W = zone->cellsX * 7 + 1;
    const int H = zone->cellsZ * 7 + 1;
    map->texture = CreateTexture(device, W, H, 1, 0, D3DFMT_L8, D3DPOOL_MANAGED);
    D3DLOCKED_RECT lr;
    map->texture->LockRect(0, &lr, NULL, 0);

    for (int row = 0; row < H; ++row) {
        memset((uint8_t*)lr.pBits + row * lr.Pitch, 0xb0, W);   // whole row revealed

        // world Z represented by this row (uses H-1)
        float wz = ((float)row / (float)(H - 1)) * zone->sizeZ + zone->minZ;

        for (Locator* L : zone->locators) {              // vector +0x110..+0x114
            if (L->type != 4) continue;
            float dz = fabsf(L->z - wz);
            if (dz > 220.0f) continue;

            // chord half-width = cos(acos(dz / 220)) * 220  == sqrt(220^2 - dz^2)
            float chord = cosf(acosf(dz / 220.0f)) * 220.0f;

            int x0 = (int)(((L->x - chord - zone->minX) / zone->sizeX) * (float)W);
            if (x0 < 0) x0 = 0; else if (x0 > W - 1) x0 = W - 1;
            int x1 = (int)(((L->x + chord - zone->minX) / zone->sizeX) * (float)W);
            if (x1 < 0) x1 = 0; else if (x1 > W) x1 = W;

            if (x1 > x0)
                memset((uint8_t*)lr.pBits + row * lr.Pitch + x0, 0, x1 - x0);
        }
    }
    map->texture->UnlockRect(0);
}
```

Notes:

* Type-4 locators contribute **nothing except their `xzOrg`**; every disc has
  the same radius 220.
* The row loop uses world-Z `(row / (H-1)) * sizeZ + minZ`, while the X chord
  conversion multiplies by `W` (not `W-1`).
* Initial texture state is therefore: `0` inside one or more 220-radius
  cloaking discs, `0xb0` everywhere else.

### 3. Reveal / removal — `0x783880` (`FUN_00b83880`)

Calling convention: `ECX = MapUI*`, stack `[esp+4] = Zone*`,
`[esp+8] = Locator* target`, `[esp+0xc] = char flag`, `ret 0xc`.
Callers pass `target` as a type-4 locator whose `xzOrg` is at `target+4/+8`.

```c
void RevealAndRemove(MapUI* map, Zone* zone, Locator* target, bool flag) {
    if (MapSetContains(map, (uint32_t)target)) return;   // 0x00bbc0

    if (map->texture) {
        D3DSURFACE_DESC desc;
        map->texture->GetLevelDesc(0, &desc);
        const int W = desc.Width, H = desc.Height;

        // bounding rectangle: pad 220.0 in world space, then -/+1 texel,
        // clamp to [0, W-1] and [0, H-1]
        int c0 = (int)(((target->x - 220.0f - zone->minX) / zone->sizeX) * W) - 1;
        int c1 = (int)(((target->x + 220.0f - zone->minX) / zone->sizeX) * W) + 1;
        int r0 = (int)(((target->z - 220.0f - zone->minZ) / zone->sizeZ) * H) - 1;
        int r1 = (int)(((target->z + 220.0f - zone->minZ) / zone->sizeZ) * H) + 1;
        c0 = clamp(c0, 0, W - 1); c1 = clamp(c1, 0, W - 1);
        r0 = clamp(r0, 0, H - 1); r1 = clamp(r1, 0, H - 1);

        D3DLOCKED_RECT lr;
        map->texture->LockRect(0, &lr, NULL, 0);          // full texture lock
        for (int row = r0; row <= r1; ++row) {
            float wz = ((float)row / (float)(H - 1)) * zone->sizeZ + zone->minZ;
            for (int col = c0; col <= c1; ++col) {
                float wx = ((float)col / (float)(W - 1)) * zone->sizeX + zone->minX;
                float dx = target->x - wx, dz = target->z - wz;
                if (sqrtf(dx * dx + dz * dz) < 228.0f) {
                    uint8_t* p = (uint8_t*)lr.pBits + row * lr.Pitch + col;
                    if (*p <= 0xb0) *p = 0xb0;            // clamp up to 0xb0
                }
            }
        }
        map->texture->UnlockRect(0);
    }

    MapSetInsert(map, target);          // 0x00eda0 inserts key = locator pointer
    CheckAllCloaksRemoved(flag);        // 0x736a80(flag)

    // Final propagation loop (as compiled):
    for (Locator* L : zone->locators) {
        if (L->type == 4 && MapSetContains(map, L) &&
            !IsPointCloaked(map, &L->xz, zone)) {
            RevealAndRemove(map, zone, target, flag);     // identical args
        }
    }
}
```

Important observations:

* The stamp radius is **228.0** while the bounding box is padded by **220.0**
  and the pixel->world inverse uses `W-1`/`H-1`; this is exactly what the
  binary does (there are small off-by-one / 8-unit margin inconsistencies
  between `0x784ca0`, `0x779730` and `0x783880`).
* `*p <= 0xb0 ? 0xb0` means any value 0..0xb0 becomes 0xb0; values >0xb0 are
  preserved.
* The recursive call at `0x783bd8` reloads the original `target` and `flag`
  from the stack (not `L`), and `target` is already in the removed set, so the
  recursive invocation returns immediately at the top guard. It has no
  observable effect.
* If the fog texture is null, the pixel pass is skipped but the locator is
  still inserted into the removed set.

### 4. Removal triggers

#### Single-player world trigger (`0x78af10`, `0x78dfb0`)

1. `0x78dfb0` (called from per-frame `0x795110`) computes the player/reference
   position (`local_830`, `local_828`) and calls
   `0x78af10(zone, actor)`.
2. `0x78af10` obtains nearby locators from `FUN_00ae1ad0(...)` and loops them.
   For each type-4 locator not already in the removed set (`0x00bbc0 == 0`):
   * calls `FUN_00b85c60(pos, 10.0, 9.5, ...)` and `FUN_00b85a70(pos, 9.0)`
     (pending marker/effect setup),
   * pushes the locator pointer into the pending vector `DAT_00ccd5b8` via
     `FUN_00411ba0` (record stride `0x848`, first dword = locator pointer).
3. `0x78dfb0` then loops over `DAT_00ccd5b8` records: for each record, let
   `L = *(Locator**)record`. It computes planar distance between `L->xz`
   (`L+4`, `L+8`) and the player position (`local_830`, `local_828`). When
   `distance <= 10.0`:
   * formats the red HUD text `game_cloaking_removed` at the locator position,
   * calls `RevealAndRemove(zone, L, /*flag=*/0)` (`0x783880`),
   * fires positional audio event `game/uncloaking` via `FUN_00af7cb0`,
   * in multiplayer updates the Steam user stat (`SteamUser` vtable +8 -> `FUN_00b3c1e0`).
4. While the locator is still pending, `0x784410` (through map renderer
   `0x786070`) draws its marker geometry using per-record vertex colours in
   `record+0x14` (`0x62` dwords) and `record+0x634` (`0x22` dwords), fades alpha
   by distance to the local vehicle, and shows `game_cloaking_distance` when
   within 32.0 units.

#### Multiplayer / server update trigger (`0x73e320`, Game.dll `0x79150`)

`FUN_00b3e320` handles `MsgClientServerGameUpdate_t`. For each type-4 locator
in the terrain locator vector it consumes one byte from the message (the
"cloak removed" bitfield entry). If the byte is non-zero and the locator is not
yet in the removed set:

* builds a toast from Steam friend name + `ui_game_cloaking_remove`, shows it
  with `FUN_00b7b8c0`,
* plays HUD sound/event `game/success` via `FUN_00af7cb0`,
* calls `FUN_00b61a20` (network/audio feedback),
* calls `RevealAndRemove(zone, locator, /*flag=*/1)`.

`Game.dll`'s `FUN_10079150` is the newer protocol version of the same handler
(`help_cloaking_area` path unrelated); it shows the same
`ui_game_cloaking_remove` toast and calls EXE `0x00783880` through the indexed
interface at `0xb83880`.

#### Save-load replay (`0x761250`; variants `0x75a660`, `0x75dc00`)

`LoadUserSave` restores the fog texture bytes (`nCloakingWidth`,
`nCloakingHeight`, raw rows) and reads `numCloakings` entries of
`{ float x, float z, uint8_t isRemoved }`. For each entry it searches the
terrain locator vector for a type-4 locator whose `xzOrg` is within `0.5`
(compare constant `0xc532c4` = `0.5f`) of the saved `(x,z)`. If `isRemoved` is
non-zero it calls `RevealAndRemove(zone, locator, 0)`; if zero the locator
stays cloaked (texture was restored from disk).

#### Save format (`0x756c40`)

Immediately after some statistics fields, when `MapUI+0xbc` exists:

```
u32   nCloakingWidth          (GetLevelDesc.Width)
u32   nCloakingHeight         (GetLevelDesc.Height)
u8    rows[nCloakingHeight][nCloakingWidth]   // LockRect full, raw pBits per row
u32   numCloakings
repeat numCloakings times:
    f32  xzOrg.x              // 8 bytes copied directly from locator +4
    f32  xzOrg.z
    u8   isRemoved            // FUN_0040bbc0(locator) != 0
```

`numCloakings` comes from the list of type-4 locators (same vector also used
for progress maps). The fog texture itself is saved even if zero type-4
locators exist.

### 5. Achievement check and stats

* `FUN_00b36a80(flag)` (RVA `0x736a80`) is called at the end of every
  `RevealAndRemove`. It:
  1. Early-outs if `DAT_00ccc4ac == NULL`, or game state flags at
     `[DAT_00ccc4ac]+0x89/0x8b` are zero, or `DAT_00ccc477 == 0`.
  2. If `flag != 0`, waits for the "clean run / no damage" conditions
     (`DAT_00ccc4c0 >= ...`, `DAT_00ccc483`, `DAT_00c43988 >= ...`); network
     removal passes `flag = 1`, world/save removal passes `0`.
  3. Counts every type-4 locator in the current zone and checks
     `FUN_0040bbc0(locator) != 0` (in removed set); if **all** are removed,
     maps the current level name to an achievement id
     (`level_coast` -> 2, `level_hill` -> 6, `level_plains` -> 10,
     `level_river` -> 14, `level_volcano` -> 18, `level_flood` -> 0x35, ...)
     and calls `FUN_00b35e80(id)`.
  4. Also bumps `DAT_00ccf0bc` when the player vehicle is `uaz469` (unrelated
     stat quirk in the same routine).
* `FUN_0040cac0` (RVA `0x00cac0`) displays `game_statistics_cloakings` using
  two counters at statistics object `+0xd4` and `+0xd8`.

### 6. What cloaking hides

Point-in-cloak is only consulted by map/HUD marker code (plus
`RevealAndRemove`). Terrain, cartography mesh and the world itself are never
hidden by the fog texture.

| Renderer | RVA | Hidden while cloaked |
|---|---|---|
| Map icon loop (`0x771aa0`) | `0x771aa0` | Icons for `garage_station` (type 0) and `fuel_station` (type 1). Type-4 `cloaking` icon is drawn only while the locator is **not** in the removed set (i.e. while still cloaked). |
| Map/HUD label loop (`0x76f060`) | `0x76f060` | Type-0 `garage_station` entry only when progress value `FUN_0040bae0(locator) == 0` and locator origin is cloaked. Fuel (type 1), lumber, objective, logs kiosk labels are not gated by `0x779730`. A separate global list (stride `0x10`, `DAT_00ccde00`) draws `game_locator_cloaking` icon/label entries. |
| HUD/map vehicle markers (`0x774e00`) | `0x774e00` | Truck/trailer markers and their labels/prompts when their plotted position is cloaked. It tests the current position, and in the "last known / stateful" branch re-tests the stored marker position before going to `LAB_00b7614e`. Both paths share the same skip target (`LAB_00b761e0`). |
| Pending cloaking markers (`0x784410`) | `0x784410` | Not hidden by the mask; drawn for pending (detected but not yet removed) cloaking locators with distance fade and `game_cloaking_distance` within 32 units. |

(`0x76f060` also draws garage/objective/lumber icons and `game_you` labels
from global arrays; those are not tested against the fog texture.)

`Game.dll` performs identical filtering through `FUN_1003b7a0` /
`FUN_1003b580`:

* `0x45d30` map locator marker builder: filters types 0..3/6 with
  `0x3b7a0`, and type 4 with `0x3b580`.
* `0x41470` garage/objective map list: skips type-0 entry when progress state
  is 0 and `0x3b7a0` is true; it also computes a per-marker cloaked flag for
  objective icons (`*(byte*)(widget+0xf) ^= ...`).
* `0x41c20` truck marker: tests vehicle world position and skips building the
  label when cloaked.
* `0x438a0` rescue/garage marker scan: skips cloaked locators.
* `0x449e0` positional help overlay: hides cloaked garage/fuel help prompts and
  suppresses `help_cloaking_area` once the type-4 locator is removed.

## Lua / events

No dedicated Lua binding for creating, querying or clearing cloaking/radiation
zones was found in either module (no `lua_*`/Lua-registered names containing
`cloak` or `radiation`). The interactions are engine events and UI/stat hooks:

| Kind | Name | Site |
|---|---|---|
| Localized HUD toast | `ui_game_cloaking_remove` | `0x73e320`, Game.dll `0x79150` |
| Map/HUD red text | `game_cloaking_removed` | `0x78dfb0` |
| Map/HUD small text | `game_cloaking_distance` | `0x784410` |
| Map marker | `game_locator_cloaking` | `0x76f060` |
| Map icon texture | `env/icon_cloaking` | `0x784ca0` (loaded into MapUI `+0xf4`) |
| Positional audio event | `game/uncloaking` | `0x78dfb0` via `FUN_00af7cb0` |
| UI sound/event | `game/success` | `0x73e320` via `FUN_00af7cb0` |
| Statistics text | `game_statistics_cloakings` | `0x00cac0` |
| Steam achievements | `ACH_LEVEL_CLOAKING_COAST/FLOOD/HILL/PLAINS/RIVER/VOLCANO` (EXE), plus `CHERNOBYL/CHINA_CAN/CHINA_VIL/URAL` in Game.dll | string tables / `0x736a80` |

## Radiation locators (types 8 and 9, Game.dll only)

`SpinTires.exe`'s locator type table only resolves 0..6; it has no radiation
strings or code. The base EXE loads type 8/9 records (via `0x7bdd80`) but
treats them as unknown names and never acts on them. All radiation behaviour
is in `Game.dll`.

### Parsing (`0x963b0`, names `0x97280`)

`FUN_100963b0` parses a locator property node:

* `Type` -> `0x00` via `FUN_10097280` (string table at `0x10100368` has
  `radiation_rectangle`, `0x1010037c` `radiation_disc`, `0x101003a8`
  `cloaking`).
* `Pos` -> transformed into `xzOrg.x` (`+4`), `xzOrg.z` (`+8`); direction at
  `+0xc/+0x10` is normalized.
* `Name` -> `std::string` at `+0x5c`.
* `Radius`: if present (and >= 0) stored at `+0x14`. If absent/negative
  (default `-1.0` at `0x10105e98`), reads `Width` -> `+0x14` and `Length` ->
  `+0x18` instead.
* If type is 8 or 9: reads `RadiationDPS` -> `+0x78` (float, default `10.0`
  at `0x10105f10`).
* Types 0 and 3 read `PointsToUnlock` / `PointsToComplete` -> `+0x7c`.
* **No other code in the analyzed Game.dll/EXE consumes `+0x78`
  (`RadiationDPS`)**; gameplay damage from `RadiationDPS` was not located in
  the recovered pseudocode. The HUD only has the generic warning
  `game_radiation_damage` (`0x3b5e0`, enqueued by damage accumulator
  `0x5b680`) and config group `Radiation` (`0xb4ba0`, `HarmlessRadiation` /
  `HugeRadiation` floats).

### Radiation overlay rasterisation (`0x3e860` -> `0x450d0`; wrapper `0x45080`)

`DRIVE_NAVIGATION` constructor `0x3e860` builds the minimap/cartography mesh
and, if `FUN_1009e8e0()->[0x2d]` is non-zero (radiation-enabled content),
calls `0x450d0` directly (EAX = `DRIVE_NAVIGATION`, stack args = zone, device;
`0x45080` is a separate wrapper that resolves the zone from `FUN_10007870()`
and device from `FUN_100e7110()` and calls the same `0x450d0`):

1. Creates/clears a **2048 x 2048** offscreen render-target texture stored at
   `DRIVE_NAVIGATION + 0x64` (constants `0x10106354 = 2048.0`,
   `0x101060c4 = 1024.0`; `D3DXCreateRenderToSurface`).
   If the radiation flag is zero, `+0x64` is set to 0 and it returns.
2. Clear colour is packed from globals `0x10126f84..0x10126f90` (four floats,
   background); overlay colour is packed from `0x10126f94..0x10126fa0`. These
   globals are not statically initialised in `.data` and their writers were
   not resolved; the shader consumes the resulting textures as
   `g_texRadiationMap` / `g_texRadiationFill` in `SpinTires/Minimap.fx`
   (registered in `0xa45d0` alongside `g_texFogOfWar`, `g_texCartography`,
   `g_mView`, `g_vMapSize`).
3. Loops every locator in `zone->locators` (`zone+0x110..+0x114`):
   * type 8 -> `FUN_100453e0(device, locator)`
   * type 9 -> `FUN_100456c0(device, locator, ...)`
4. Ends the render-target pass and releases it.

Geometry:

* **`radiation_disc` (type 8) — `0x453e0`**:
  * center = `(locator.x, 0, locator.z)` (`+4`, `+8`), radius =
    `locator[+0x14]` (float).
  * 16-segment triangle fan: angles `k * (pi/8)`, `k = 0..15`; radius offset
    `(cos*a*r, 0, sin*a*r)`, transformed by the current view matrix and drawn
    with `DrawPrimitiveUP(type 6, 0x0e, ..., stride 0x14)`.
* **`radiation_rectangle` (type 9) — `0x456c0`**:
  * center = `(locator.x, 0, locator.z)`, direction = `(dirX, dirZ)` at
    `+0xc/+0x10`, half-extent factors from `+0x14` and `+0x18` multiplied by
    `-0.5` (`0x10105f60`) and transformed by a matrix built from the locator
    direction (matrix template at `0x1013fb30`).
  * Builds four corners and draws two triangles
    (`DrawPrimitiveUP(type 6, 2, ..., stride 0x14)`).

Practical radiation spec for a reimplementation:

```c
// Type 8 (disc) and type 9 (oriented rectangle)
bool InRadiation(Locator* L, float x, float z) {
    float dx = x - L->x, dz = z - L->z;
    if (L->type == 8) {
        float r = L->width;                 // +0x14 (Radius / Width)
        return dx*dx + dz*dz <= r*r;        // 16-gon rasterised in texture
    }
    if (L->type == 9) {
        // dir = (L->dirX, L->dirZ) (+0xc,+0x10)
        // length (+0x18) runs along dir; width (+0x14) runs perpendicular to dir
        // (confirmed by Chernobyl STG data: dir=(1,0), width=30, length=1100 is a
        // long X-aligned barrier; width=1100, length=30 is a long Z-aligned one)
        float d = sqrtf(L->dirX*L->dirX + L->dirZ*L->dirZ);
        float ux = L->dirX / d, uz = L->dirZ / d;
        float along = dx*ux + dz*uz;
        float across = -dx*uz + dz*ux;
        return fabsf(along) <= L->length * 0.5f && fabsf(across) <= L->width * 0.5f;
    }
    return false;
}
```

The coverage texture is a visual overlay only: the fog-of-war cloaking mask
(`MapUI+0xbc`) is a separate L8 texture and is independent of radiation
types 8/9.

## Implementation notes / caveats

* `0x779730` returns "cloaked" as a `char`; most callers test `!= 0` and skip
  drawing. In `0x783880` it is used as `== 0` (point revealed).
* The exact binary has three slightly different world<->texel mappings:
  * `0x784ca0`: X uses `W`, Y uses `H-1`.
  * `0x779730`: X uses `W`, Y uses `H` (both clamped to `[0, dim-2]`).
  * `0x783880`: inverse uses `W-1` and `H-1`.
  A clean reimplementation should pick one convention (e.g. `(dim-1)` both
  ways with center-sampled pixels); if bit-exact parity with the original
  mask matters, mirror each function's formula above.
* Single-texel `LockRect` in `0x779730` / `0x3b7a0` must use
  `{x, z, x+1, z+1}` with `pBits` at `D3DLOCKED_RECT+4` and `Pitch` at `+0`.
* `MapUI+0xbc == NULL` means "no fog texture": point test returns 0 (not
  cloaked) and reveal skips pixel edits but still records removal.
* The removed set is keyed by **locator pointer identity**, not by
  coordinates. In saved games pointer identity is reconstructed during load
  by matching `xzOrg` within 0.5 units (see `0x761250`).
* `0x783880`'s tail recursion is dead code as compiled (passes the original
  `target`/`flag` after inserting `target`); do not rely on it to chain into a
  just-revealed neighbouring locator. The next locator is picked up by the
  normal per-frame scan `0x78af10` once not in the removed set.
* For Game.dll, the 2048x2048 radiation mask is constructed only when the
  global radiation feature flag `FUN_1009e8e0()->[0x2d]` is non-zero; the
  same flag selects `gui/radiation__d_a.tga` vs a cloned texture for the HUD
  icon in `0x3e860`.
