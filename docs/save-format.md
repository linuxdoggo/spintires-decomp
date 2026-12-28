# Original `.sts` user-save format

> Historical note: references to a standalone `src/` C++23 port describe retired code. The recovered format and layout evidence remain reference material for the byte-exact decompilation in `decomp/`.

This document maps the binary user-save format written by
`combine::SaveUserSave` (`00756c40`) and read by `combine::LoadUserSave`
(`00761250`) in the supplied `SpinTires.exe`.

Addresses below are **RVAs** relative to the PE image base `0x00400000`
(so the absolute VA of `00756c40` is `0x00b56c40`). Field names in
backticks are the names used by the original writer/reader error strings
(`Game| Cant write ...` / `Game| Cant read ...`). Evidence is the
decompiled writer/reader in `analysis/SpinTires.exe/pseudocode/00756c40.c`
and `00761250.c`, checked against the corresponding disassembly call sites.

## 1. Container and primitive encodings

* The file is a single little-endian binary stream opened through PHYSFS
  (normally `UserSaves/<level>.sts`). There is no magic, no file header
  size, no alignment/padding and no whole-file checksum.
* Every field is read/written sequentially. Failure of any single
  `PHYSFS_read`/`PHYSFS_write` (or stream-wrapper equivalent) aborts the
  whole operation; the writer returns 0 on failure and 1 on success.
* `u16str` (used for all variable-length strings):
  * `u16 length` = byte length **including the terminating NUL**, then
    `length` bytes (the writer computes `strlen(s)+1`, truncated to 16 bits).
  * The reader rejects `length > 0x40` for every string in this format
    (maximum 63 characters + NUL). For `descAttach` frame names the test is
    `< 0x41`, the same limit.
* `mat4` = 64 bytes = 16 little-endian `f32` (a `D3DXMATRIX`, row-major
  4×4; the matrix helpers force the last element to `1.0`).
* `xzOrg` = 8 bytes = two `f32` world coordinates `(x, z)`.

Stream wrappers observed at the call sites are `FUN_00a1e6a0` (memory/
buffered path), `FUN_00a1edd0` (PHYSFS path), and the virtual
`[stream_vtable+0x3c]` write; the reader uses `FUN_00a1d8f0`,
`FUN_00a1e720`, `PHYSFS_read`, and `[stream_vtable+0x38]`. The RVAs in the
tables are one representative call site per field (the normal write/read
path); the alternate stream path is immediately adjacent.

### Versioning and dispatch

The first dword is the file version. `00756c40` always writes the constant
at RVA `00845fcc`:

| Version | Meaning / handler |
|---|---|
| `0x01337bab` (20151211) | Current version written by `00756c40`; handled by the main path of `00761250`. |
| `0x01337adc` (20151004) | Alternate/older layout; `00761250` dispatches to `FUN_00b5dc00` (RVA `0075dc00`). That loader has extra `dwCRCTruck`/`addonsCRC[i]` fields and no physics-model/wheel blocks. |
| `0x013382b2` (20153010) | Alternate layout; `00761250` dispatches to `FUN_00b5a660` (RVA `0075a660`). |
| Anything else | Reader logs `Info,Terrain| Old file version (%d).` and fails. |

Only the `0x01337bab` layout is emitted by `00756c40` and described below.

## 2. Top-level record order

| # | Record | Field(s) | Type | Writer RVA | Reader RVA |
|---:|---|---|---|---:|---:|
| 1 | Version | `STS_FILE_VERSION` | `u32` | `00756d29` | `0076153a` |
| 2 | Mods | `numMods` | `u32` | `00756ee8` | `007616cb` |
| 2a | per mod | `nId` (8-byte key) | 8 bytes | `0075702a` | `0076179b` |
| 2b | per mod | `strTitle` length | `u16` | `007570bc` | `007617fc` |
| 2c | per mod | `strTitle` bytes | `length` bytes | `0075710b` | `0076184e` |
| 3 | Session | `isHardcore` | `u8` | `00757382` | `00761b35` |
| 4 | Session | `isAchievementsEnabled` | `u8` | `00757423` | `00761bc7` |
| 5 | Session | `fDayTime` | `f32` | `007574e0` | `00761c6d` |
| 6 | Session | `nDayVariant` | `u8` | `0075756b` | `00761cfe` |
| 7 | Session | `nDayNextVariant` | `u8` | `007575f3` | `00761d8f` |
| 8 | Session | `fDayVariantParam` | `f32` | `0075767e` | `00761e20` |
| 9 | Stats | `stats.fTimePlayed` | `f32` | `0075770f` | `00761ee3` |
| 10 | Stats | `stats.fFuelConsumed` | `f32` | `007577bd` | `00761f72` |
| 11 | Stats | `stats.fDistanceTraveled` | `f32` | `0075783d` | `00762007` |
| 12 | Stats | `stats.numTimesRescued` | `u32` | `0075789a` | `0076208f` |
| 13 | Fleet | `numTrucks` | `u32` | `00757907` | `00762125` |
| 14 | Trucks | `numTrucks` × main truck record (§3) | variable | `00757974`…`00757f7d` | `00762233`…`007629ba` |
| 15 | Trailers | `numTrucks` × trailer-attach record (§4) | variable | `00757fd7`…`0075877d` | `00762a6e`…`00762c51` |
| 16 | Addon models | for each truck: truck + each addon `TruckAddonModel` (§5) | variable | `007587c1`, `00758815` | `00762cb7`, `00762d2b` |
| 17 | Active truck | `nDriveTruck` (`-1` or fleet index) | `i32` | `00758860` | `00762d87` |
| 18 | Cloaking map | `nCloakingWidth`, `nCloakingHeight`, rows (§6) | variable | `00758baf`, `00758bfd`, `00758c87` | `0076395a`, `007639b7`, `00763a97` |
| 19 | Garages | `numGarages` + records (§7) | variable | `00758ea0`…`00758fa5` | `00763aea`…`00763be2` |
| 20 | Objectives | `numObjectives` + records (§7) | variable | `00758fe4`…`007591b3` | `00763cd7`…`00763e52` |
| 21 | Cloakings | `numCloakings` + records (§7) | variable | `00759274`…`00759371` | `00763f47`…`0076407e` |
| 22 | STG CRC | `dwCrcSTG` | `u32` | `007595b1` | `00764175` |
| 23 | STG models | `SerializeSTGModels` / `DeserializeSTGModels` (§8) | variable | `00759621` → `007b69a0` | `007642bc` → `007bd520` |
| 24 | Spawned loads | one `isSpawnedLoad` byte per model | `u8[]` | `007596a5` | `00764304` |
| 25 | User instances | `numUserInstances` + records (§9) | variable | `007597a4`, `00759876`, `007598bb` | `00764375`, `00764435`, `00764456` |
| 26 | Terrain/mud | all blocks row-major, each with `isUserModified` + optional payload (§10) | variable | `007599b4`…`00759f0e` | `00764519`…`007647c2` |

The reader verifies the version before all of this; it also checks that the
out-parameter string collecting unknown mod titles is empty before moving on
(§11).

Writer source objects: settings (`FUN_0043e730`) +0x8a = `isHardcore`,
+0x89/+0x8b = achievements enable/value; game (`FUN_00433120`) +0x14 =
`fDayTime`, +0x270 = `nDayVariant`, +0x271 = `nDayNextVariant`, +0x274 =
`fDayVariantParam`; stats (`FUN_004136d0`) +0xc8 = `fTimePlayed`, +0xcc =
`fFuelConsumed`, +0xd0 = `fDistanceTraveled`, +0xec = `numTimesRescued`;
fleet (`FUN_00ae5c40`) supplies `numTrucks` and the truck order. The reader
reads `isHardcore`/`isAchievements` from request fields +0x1c/+0x1d and
copies them to settings +0x8a/+0x8b.

## 3. Truck main record

Repeated `numTrucks` times in fleet-vector order. The writer builds a
temporary descriptor with `FUN_00aea4c0` (RVA `006ea4c0`) from the truck
and its installed addon list; the reader instantiates the truck after
reading the record and then checks that the addon count matches.

| Order | Field | Type | Writer RVA | Reader RVA | Notes |
|---:|---|---|---:|---:|---|
| 1 | `desc.strType` length | `u16` | `007579d0` | `00762233` | NUL-terminated template name. |
| 1 | `desc.strType` bytes | `length` | `007579f2` | `00762285` | |
| 2 | `desc.nWheelsSet` | `u32` | `00757a17` | `007622d1` | From truck+0x30 in `FUN_00aea4c0`; reader reads it into a scratch slot. |
| 3 | `numAddons` | `u32` | `00757a4a` | `0076231a` | Number of installed addon descriptors. |
| 4 | addon descriptor | `numAddons` × §3.1 | variable | `00757a80`…`00757c9e` | `00762372`…`00762582` |
| 5 | `desc.fFuel` | `f32` | `00757ccc` | `007625e4` | Descriptor fuel value (writer descriptor+0x38). |
| 6 | `desc.nDamage` | `u32` | `00757cf1` | `00762609` | Writer descriptor+0x3c. |
| 7 | `nRepairs` | `u32` | `00757d2b` | `0076262e` | Writer template+0x320. |
| 8 | `tmTruck` | `mat4` (0x40) | `00757d5f` | `00762653` | Built by `FUN_00ae7bb0` (`truck+0x150` × selected frame world matrix). |
| 9 | `fDistanceTraveled` | `f32` | `00757d91` | `007626de` | Per-truck odometer (`truck+0xe8`). |
| 10 | `pTruck->GetInput().fSteer` | `f32` | `00757db6` | `00762703` | `truck->input+0x1c`. |
| 11 | `isUnlocked` | `u8` | `00757de7` | `00762731` | Writer `FUN_0040bc30(truck)`; reader calls `FUN_0040bc10(truck)` when nonzero. |
| 12 | `dwTruckCRC` | `u32` | `00757e22` | `0076276a` | `FUN_00a8ccd0()` content CRC of the truck template. |
| 13 | `PhysicsModel` (truck) | §3.2 | `00757e40` → `00753500` | `007627d8` → `00752fc0` | `SerializePhysicsModel` / `DeserializePhysicsModel`. |
| 14 | `numWheels` | `u32` | `00757e6d` | `0076280f` | `(truck+0x148 - truck+0x144)>>2`. |
| 15 | `tmCurrent` per wheel | `numWheels` × `mat4` | `00757ecc` | `00762846` | Writer builds with `FUN_00a86cc0` + `FUN_00595f00`; reader applies with `FUN_00595fe0` + `FUN_00761ca0`. |
| 16 | per addon: `dwCRC` | `u32` | `00757f45` | `00762940` | `FUN_00a8ccd0()` content CRC of the addon template. |
| 17 | per addon: `PhysicsModel` | §3.2 | `00757f60` → `00753500` | `007629ba` → `00752fc0` | One model per addon, in the same order as the addon list. |

### 3.1 Addon descriptor (0x98 bytes in memory, stream fields below)

| Order | Field | Type | Writer RVA | Reader RVA |
|---:|---|---|---:|---:|
| 1 | `addonDesc.strType` `u16str` | variable | `00757abf`, `00757ae1` | `00762394`, `007623ce` |
| 2 | `addonDesc.strParentFrame` `u16str` | variable | `00757b2b`, `00757b4d` | `00762409`, `00762443` |
| 3 | `addonDesc.tm` | `mat4` (0x40) | `00757b6e` | `0076247e` |
| 4 | `numExtraParents` | `u32` | `00757ba6` | `007624a0` |
| 5 | `addonDesc.extraParents[i]` | `numExtraParents` × `u16str` | `00757c0b`, `00757c2d` | `007624dd`, `00762514` |
| 6 | `addonDesc.fFuel` | `f32` | `00757c69` | `0076255d` |
| 7 | `addonDesc.nRepairs` | `u32` | `00757c8d` | `00762582` |

Writer object offsets: `strType` +0x00, `strParentFrame` +0x1c, `tm` +0x50,
extra-parent vector +0x38, `fFuel` +0x90, `nRepairs` +0x94.

### 3.2 Physics model (`FUN_00b53500` writer / `FUN_00b52fc0` reader)

This block is embedded once for the truck template and once per addon
template.

| Order | Field | Type | Writer RVA | Reader RVA | Notes |
|---:|---|---|---:|---:|---|
| 1 | `dwMeshHash` | `u32` | `0075355a` | `0075300a` | `FUN_00a6d1b0(template+0x50)`. Reader compares; mismatch sets the apply flag to 0. |
| 2 | `numBodies` | `u32` | `00753628` | `007530dd` | Count of `(template+0x168 - template+0x164)>>2`. |
| 3 | body matrices | `numBodies` × `mat4` | `00753729` | `0075319f` | Reader applies each with `FUN_00595fe0`/`FUN_00761ca0` only if the apply flag is set. |
| 4 | `numFrames` | `u32` | `00753876` | `007532cd` | Count of frames whose `+0x8c` field is nonzero (active frames), not total frame count. |
| 5 | frame matrices | `numFrames` × `mat4` | `007539d9` (world, `+0x48`), `00753a86` (local, `+0x08`) | `0075339b` | No discriminator on disk: writer emits world matrix when frame+0x90 == 0, else local matrix. Reader reads one `mat4` per active frame and applies it according to the frame's own `+0x90` flag. |

## 4. Trailer-attach record

Repeated `numTrucks` times after all main truck records. The writer scans
the fleet for `truck+0x458` (the towed trailer object); the reader uses the
saved fleet index.

| Order | Field | Type | Writer RVA | Reader RVA | Notes |
|---:|---|---|---:|---:|---|
| 1 | `nTrailerTruck` | `i32` | `0075860c` | `00762a6e` | Fleet index of the trailer, or `-1` if none. |
| 2 | `descAttach.vPivotTractor` | 12 bytes (3 × `f32`) | `0075863e` | `00762ae5` | Present only when `nTrailerTruck != -1`. |
| 3 | `descAttach.strTractorFrame` | `u16str` | `0075868b`, `007586ad` | `00762b07`, `00762b3e` | Present only when attached. |
| 4 | `descAttach.vPivotTrailer` | 12 bytes (3 × `f32`) | `007586d2` | `00762b79` | Present only when attached. |
| 5 | `descAttach.strTrailerFrame` | `u16str` | `0075871b`, `0075873d` | `00762b9e`, `00762bd8` | Present only when attached. |

The source descriptor is copied from `truck+0x404` by `FUN_0040eb70`;
in-memory layout is `vPivotTractor` +0x00, `strTractorFrame` +0x0c,
`vPivotTrailer` +0x28, `strTrailerFrame` +0x34 (std::string objects are
28 bytes here). `FUN_0040bd50` initializes defaults.

## 5. Truck/addon model state (`FUN_00b53b80` / `FUN_00b55940`)

After the trailer-attach loop, the writer calls
`combine::SerializeTruckAddonModel` for every truck template and then for
each addon template of that truck; the reader calls
`combine::DeserializeTruckAddonModel` in the same order.

| Order | Field | Type | Writer RVA | Reader RVA | Notes |
|---:|---|---|---:|---:|---|
| 1 | `numCurrents` | `u32` | `00753bda` | `00755986` | `(obj+0x130 - obj+0x12c)>>2`. |
| 2 | per current: `fCurrent` | `f32` | `00753ce1` | `00755a4b` | |
| 3 | per current: `isActive` | `u8` | `00753d24` | `00755a90` | |
| 4 | `numEngaged` | `u32` | `00753e94` | `00755c38` | `(obj+0x1b4 - obj+0x1b0)/0x3c`. |
| 5 | per engaged: `isEngaged` | `u8` | `00753f90` | `00755d10` | From record+0x38. |
| 6 | `numControlled` | `u32` | `00754085` | `00755e84` | `(obj+0x1cc - obj+0x1c8)/0x4c`. |
| 7 | per controlled: `fCurrentPosition` | `f32` | `00754168` | `00755f5b` | From record+0x40. |

## 6. Active truck and cloaking map

| Field | Type | Writer RVA | Reader RVA | Notes |
|---|---|---:|---:|---|
| `nDriveTruck` | `i32` | `00758860` | `00762d87` | Fleet index of the active truck, or `-1`. Reader validates `< numTrucks`; invalid index aborts. |
| `nCloakingWidth` | `u32` | `00758baf` | `0076395a` | From the game's cloaking interface (`game+0xbc`). Writer emits 0 if the interface is null. |
| `nCloakingHeight` | `u32` | `00758bfd` | `007639b7` | |
| row bytes | `nCloakingHeight` × `nCloakingWidth` × `u8` | `00758c87` | `00763a97` | Row-major, pitch stripped, no padding. Reader creates a texture only when both dimensions are nonzero. |

Writing width = height = 0 and no rows is accepted by the reader (it skips
the texture block) and is the natural representation if the port does not
model cloaking.

## 7. Locator progress records

The writer partitions all type-0, type-3 and type-4 locators from
`world+0x110` into three vectors and writes garages, objectives, then
cloakings. Every record is keyed by the locator's world `xzOrg` (two
`f32`, copied from locator+4).

| Record | Field | Type | Writer RVA | Reader RVA | Reader action |
|---|---|---:|---:|---:|---|
| Garages | `numGarages` | `u32` | `00758ea0` | `00763aea` | |
| Garage entry | `xzOrg` | 2 × `f32` | `00758f83` | `00763bbd` | Match type-0 locator with XZ distance `< 1.0` (`008532c4` = `1.0f`, via `FUN_00403e30`). |
| Garage entry | `numGaragePoints` | `u32` | `00758fa5` | `00763be2` | Writer `FUN_0040bae0`; reader `FUN_00439ba0` (clamps to 4). No unlocked byte. |
| Objectives | `numObjectives` | `u32` | `00758fe4` | `00763cd7` | |
| Objective entry | `xzOrg` | 2 × `f32` | `00759189` | `00763e2d` | Match type-3 locator within 1.0 XZ. |
| Objective entry | `numObjectivePoints` | `u32` | `007591b3` | `00763e52` | Writer `FUN_0040bb50`; reader `FUN_00439c10` (clamps to 8). |
| Cloakings | `numCloakings` | `u32` | `00759274` | `00763f47` | |
| Cloaking entry | `xzOrg` | 2 × `f32` | `0075932e` | `0076405d` | Match type-4 locator within 1.0 XZ. |
| Cloaking entry | `isRemoved` | `u8` | `00759371` | `0076407e` | Writer `FUN_0040bbc0`; reader removes the locator (`FUN_00b83880`) when nonzero. |

## 8. STG models, spawned-load flags and user instances

### 8.1 `SerializeSTGModels` (`007b69a0`) / `DeserializeSTGModels` (`007bd520`)

Called at writer `00759621` and reader `007642bc` immediately after
`dwCrcSTG`.

| Order | Field | Type | Notes |
|---:|---|---|---|
| 1 | `numModelBrands` | `u32` | `(world+0x18c - world+0x188)>>2`. |
| 2 | per brand: `pszModelsBrand` | `u16str` | Brand alias string; reader rejects length 0 or > 0x40 and checks aliases against the currently loaded brands. |
| 3 | per brand: `aabbLocal` | 0x18 bytes (6 × `f32`) | Local bounds. |
| 4 | per brand: `tmRootInv` | `mat4` (0x40) | Inverse root transform. |
| 5 | `numModels` | `u32` | `(world+0xe4 - world+0xe0)>>2`. |
| 6 | per model: `nBrand` | `u32` | Index into the brand list (reader rejects `>= numModelBrands`). |
| 7 | per model: `tmWorld` | `mat4` (0x40) | World transform. |

### 8.2 Spawned-load flags

Immediately after the model list, the writer writes one `u8 isSpawnedLoad`
per model in the same order (`numModels` bytes), computed by
`FUN_00446230` (membership in the spawned-load set). Writer RVA
`007596a5`, reader RVA `00764304`. Reader sets the model's spawned-load
state via `FUN_00447640` when nonzero.

### 8.3 User instances

| Order | Field | Type | Writer RVA | Reader RVA |
|---:|---|---|---:|---:|
| 1 | `numUserInstances` | `u32` | `007597a4` | `00764375` |
| 2 | per instance: `nType` | `u16` | `00759876` | `00764435` |
| 3 | per instance: `staticData` | 0x14 bytes | `007598bb` | `00764456` |

Writer iterates `world+0xc8..0xcc`; reader constructs each instance with
`FUN_00439ee0`.

## 9. STG CRC (`dwCrcSTG`)

`u32 dwCrcSTG` at writer `007595b1`, reader `00764175`. The writer copies
its caller-supplied `stgCrc` argument; it does not compute it internally.

Reader behavior is strict and important: if the saved value is 0, the
current level CRC argument is 0, **or** they differ, the reader logs

```
Game,Info| STG crc (%d) is different (%d) while loading save, skipping plants %d
```

and returns success **immediately after the cloaking records**, without
reading or applying the STG models, spawned-load flags, user instances, or
any terrain/mud blocks. The rest of the file is ignored. A nonzero matching
CRC is therefore mandatory for native mud/terrain and model restoration.

## 10. Terrain and mud records

After user instances, the writer walks every terrain block in row-major
order: `y` from 0 to `height-1` (`world+0x08`), `x` from 0 to `width-1`
(`world+0x04`), block pointer = `*(world) + (y*width + x)*0x58`. The
reader performs the identical nested loop over all blocks.

| Order | Field | Type | Writer RVA | Reader RVA | Notes |
|---:|---|---|---:|---:|---|
| 1 | `blockRes.isUserModified` | `u8` | `007599b4` | `00764519` | Written for every block. If 0, the block record ends here. |
| 2 | `numActors` | `u32` | `00759a86` | `00764546` | Only when `isUserModified != 0`; writer reads block+0x2c. |
| 3 | per actor: `plantIndex` | `u32` | `00759b51` | `00764580` | Writer maps actor object with `FUN_00439fc0`; reader resolves with `FUN_0043a040` and aborts on invalid index. |
| 4 | per actor: `numBodies` | `u32` | `00759bc9` | `007645c5` | `(actor+0x20 - actor+0x1c)>>6`. |
| 5 | per actor: bodies | `numBodies` × 0x40 bytes | `00759c61` | `00764615` | 0x40-byte body transform records. |
| 6 | `numInstances` | `u32` | `00759cee` | `00764686` | `(block+0x40 - block+0x3c)>>2`. |
| 7 | per instance: `plantIndex` | `u32` | `00759d8f` | `007646b7` | Same plant-index namespace; reader resolves and registers via `FUN_0043c590`. |
| 8 | `isMud` | `u8` | `00759e03` | `0076471a` | Writer computes `(block+0x48 != 0 && block+0x54 != 0)`. |
| 9 | `userExtrudeMap` | 0x271 bytes (625) | `00759e5a` | `0076475e` | Only when `isMud != 0`; raw 25×25 extrusion map. |
| 10 | `bufferSize` | `u32` | `00759ecc` | `00764783` | Byte length of the following memory image. |
| 11 | texture buffer | `bufferSize` bytes | `00759f0e` | `007647c2` | `D3DXSaveTextureToFileInMemory(..., format=4, ...)`; format 4 is `D3DXIFF_DDS`, so this is a DDS file image. Reader loads it with `D3DXCreateTextureFromFileInMemoryEx`. |

## 11. Checks and failure behavior

| Check | Where | Behavior |
|---|---|---|
| Version dword | Reader start (`0076153a`) | Dispatches `0x01337adc`/`0x013382b2` to alternate loaders; rejects any other value except `0x01337bab`. |
| String lengths | Every `u16str` read | Rejects length > 0x40 (brand strings also reject length 0). |
| Mod list | Reader `007616cb`…`00761a63` | Each 8-byte key is matched against two known-mod tables in settings (`+0x8c` stride 0x50 and `+0x2c` stride 0x28). Unknown titles are appended to the caller's error string; if any were appended, load aborts. |
| Addon count / truck creation | Reader after main truck record | Truck template creation (`FUN_00aebaf0`) must succeed and the created truck's addon vector size must equal saved `numAddons`; otherwise abort. |
| `dwTruckCRC` / per-addon `dwCRC` | Reader `0076276a`, `00762940` | Compared to `FUN_00a8ccd0()`. Mismatch sets a per-object "apply" flag to 0 and later logs `Not loading truck %d because XML or mesh has changed` / addon variant. The stream is still consumed; physics/addon-model state is not applied. |
| `dwMeshHash` | `DeserializePhysicsModel` | Compared to `FUN_00a6d1b0(template+0x50)`; mismatch also clears the apply flag. A read/parse failure aborts. |
| `nTrailerTruck` / `nDriveTruck` | Reader | Trailer index must be `< numTrucks`; trailer target must not already have a trailer attachment; active index must be `< numTrucks` when not `-1`; violations abort. |
| `dwCrcSTG` | Reader `00764175` | Must be nonzero and equal the caller's current STG CRC; otherwise logs and returns early after cloaking records (skips §8–§10). |
| STG brand/model checks | `DeserializeSTGModels` | Brand count/aliases checked; invalid brand index or brand alias aborts/logs. |
| Plant indices | Terrain reader | `FUN_0043a040(index)` must resolve; otherwise logs `Game| Incorrect plant index %d` and aborts. |
| Mud DDS creation | Terrain reader | `D3DXCreateTextureFromFileInMemoryEx` failure logs `Game| Cant create loaded texture` and aborts. |
| I/O failures | All reads/writes | Any short read/write logs `Game| Cant read/write ...` and aborts. |

There is **no** file-wide CRC, checksum, trailer, or end marker; the reader
relies on exact sequential parsing and the checks above.

## 12. Feasibility note for native compatibility

### Current port vs native `.sts`

`src/checkpoint.cpp` currently writes its own `spin-native-2` format: a
text setup line, active index, a reduced per-rig pose/state block,
objective records (before garage records), garage records, and modified
mud blocks keyed by block index with raw `extrude`/`tracks`/`offsets`
channels. It has none of the native header/session/stats/mod fields,
truck descriptors/addon descriptors, matrices, wheel/addon model state,
trailer-attach descriptors, cloaking map, STG model records, spawned-load
flags, user instances, actor/instance plant indices, CRCs, or DDS texture
image.

### Reading original `.sts` files in the port

**Feasible.** The format is a straightforward sequential little-endian
stream; a parser can be written directly from §§2–10. Recommended behavior:

* Enforce version `0x01337bab` (or at least fail clearly on the two
  alternate versions unless their loaders are also ported).
* Parse and validate all sections so stream position stays synchronized,
  even for state the port does not simulate (physics model matrices,
  `TruckAddonModel`, STG model transforms, user instances, actor bodies).
* Map the fields the port does model: per-truck template/addon names,
  `desc.fFuel`, `desc.nDamage`, `nRepairs`, `tmTruck`, `fDistanceTraveled`,
  `input.fSteer`, `isUnlocked`, `nDriveTruck`, trailer attach descriptor,
  garage/objective/cloaking locator records (match by XZ within 1.0),
  modified terrain blocks, and the 625-byte extrusion map.
* Decode the mud DDS image to recover the 128×128 `bTracks` and
  `bHeightOffset` channels (the port already stores those two raw channels;
  see `docs/terrain-materials.md` for the channel mapping), or ignore it
  and restore only the extrusion map if texture deformation is not modeled.
* The `dwCrcSTG` early-return behavior means a native save whose STG CRC
  does not match the port's level will not contain terrain/model sections
  in a form the original reader would have applied; the port can still
  decide to parse them if present, but should mirror the native rule when
  comparing against original behavior.

### Writing original `.sts` files from the port

**Byte layout is feasible; full original-game acceptance is conditional.**
The writer is a fixed sequence of fields and strings, so emitting the
layout is mechanical. However, the original reader enforces runtime
identity and checksum constraints that the port does not currently have:

1. **Version** must be `0x01337bab`.
2. **Fleet/addon identity and order** must match the original game's mounted
   fleet. `numTrucks` records are positional; `nTrailerTruck` and
   `nDriveTruck` are fleet indices; each truck's saved `numAddons` must
   equal the addon vector size the original game creates for that template;
   `desc.strType` and every addon `strType`/`strParentFrame` must resolve
   to the same templates/sockets. A port fleet with different ordering or
   addon choices cannot be loaded positionally by the original game without
   adapting it to the original's expected fleet.
3. **`dwCrcSTG`** must be the original game's nonzero STG CRC for the
   level. The writer only copies a caller argument; the port currently has
   no equivalent value. If it writes 0 or a wrong value, the original
   reader returns right after the cloaking records and **skips STG models,
   spawned-load flags, user instances, and all terrain/mud data**, so mud
   deformation will not restore in the original game. Recovering or
   reproducing the original STG CRC is the main blocker for full native
   terrain compatibility.
4. **`dwTruckCRC` / per-addon `dwCRC` / `dwMeshHash`** are computed by the
   engine (`FUN_00a8ccd0`, `FUN_00a6d1b0`) from the template XML/mesh. If
   the port writes zeros or different values, the original reader does not
   abort, but sets the per-object apply flag to 0 and logs that the XML or
   mesh changed; physics/addon-model state for that object is not applied.
   Exact native state restoration requires reproducing those hashes over
   identical template inputs.
5. **Cloaking map** can be omitted cleanly by writing
   `nCloakingWidth = nCloakingHeight = 0` and no row bytes; the original
   reader skips texture creation/read. If cloaking state matters, the port
   must supply the real dimensions and pixel rows.
6. **Mods** can be written as `numMods = 0` if the port has no zip-mod
   identity table. The reader only aborts on *listed* unknown mods; however,
   if the original game's fleet depends on zip mods, template identity/CRC
   checks still apply and the port cannot reproduce the 8-byte mod keys and
   titles without access to the original mod table.
7. **STG model brands/models** are validated by alias name and brand index.
   The port should emit the level's brand list (`pszModelsBrand`,
   `aabbLocal`, `tmRootInv`) and model records (`nBrand`, `tmWorld`) from
   the parsed STG data. Writing zero brands/models is not a proven-safe
   substitute because `DeserializeSTGModels` compares saved brand counts
   and aliases against the loaded level.
8. **Mud texture** must be a DDS image (`D3DXSaveTextureToFileInMemory`
   format 4), length-prefixed by `bufferSize`. The port can synthesize a
   DDS from its raw 128×128 channels using the documented pixel mapping
   (`B=0x80`, `G=0x80`, `R=bHeightOffset`, `A=bTracks`) and parse DDS back
   to those channels. The 625-byte extrusion map is a direct copy.
9. **Optional runtime state** can be reduced without breaking parsing:
   zero actors/instances per modified block, zero user instances, and zero
   spawned-load bytes (one zero per model) are structurally valid as long
   as the model count and all other counts match. This loses fallen-log /
   plant / user-instance state but keeps the stream valid.
10. **Per-truck fields** still require original-compatible values:
    template/addon names, addon frames/extra parents/`tm`/`fFuel`/`nRepairs`,
    `desc.fFuel`, `desc.nDamage`, `nRepairs`, `tmTruck`, `fDistanceTraveled`,
    `fSteer`, `isUnlocked`, wheel matrices and addon CRC/physics blocks.

### Verdict

* **Read-side native compatibility:** practical. The full stream layout is
  mapped; engine-only matrices/models can be validated and skipped, and the
  port's existing checkpoint state maps onto the native truck, locator, and
  mud fields.
* **Write-side byte compatibility:** practical for the layout itself, and
  partial native saves can be produced (empty optional sections, zero
  cloaking, no actors/instances/user instances, raw→DDS mud conversion).
* **Full original-game round trip:** not achievable from the current port
  state alone. It requires (a) the original STG CRC, (b) matching
  truck/addon template content hashes and fleet/addon ordering, (c) STG
  model brand/model data, and (d) plant-index identity for actors/instances.
  Without those, the original loader either skips terrain (CRC gate) or
  marks trucks/addons as changed, and aborts outright on fleet/addon-count
  or index mismatches.
