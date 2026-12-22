# Cross-module interface inventory: `Game.dll` -> `SpinTires.exe`

Static inventory of hardcoded absolute call references from `Spintires/Game.dll` into `Spintires/SpinTires.exe`. This is a host-interface map for the DLL's dependencies on the EXE; it does not cover EXE-to-DLL calls, imports, Steam authentication, DRM, or any runtime/patching behavior.

## Evidence and method

- **Sources:** `analysis/Game.dll/functions.tsv`, `analysis/Game.dll/pseudocode/*.c`, `analysis/SpinTires.exe/functions.tsv`, and `analysis/SpinTires.exe/pseudocode/*.c`; `analysis/SpinTires.exe/rtti.json` corroborates the Havok constraint vtable/type name.
- **Images:** `Game.dll` image base `0x10000000`; `SpinTires.exe` image base `0x00400000` (derived from the TSV `address - rva` columns).
- **Reference shape:** Ghidra prints DLL-to-EXE calls as `(*(code *)0x004xxxxx)(...)`; the EXE virtual address maps to `exe_rva = exe_va - 0x00400000`.
- **Why `functions.tsv` alone is insufficient:** the `callees` column for `Game.dll` contains only intra-DLL RVAs. Every cross-module target below is an absolute code pointer in pseudocode, so the tool scans pseudocode and joins it to the EXE index.
- **Coverage:** 134 distinct EXE targets, 1003 call expressions, 422 distinct DLL caller routines; 134 targets resolve to indexed EXE functions; missing from `functions.tsv`: 0.
- **Non-goals / limits:** no code was executed; no image was patched. Counts are static pseudocode call-expression counts. Signatures and argument shapes are Ghidra's decompiler output and may hide `thiscall`/register arguments or wrapper layers.

Reproduce both generated artifacts:

```bash
python3 tools/game_interface.py
```

## Reference shape example

```c
// Game.dll pseudocode 00001330.c:200
iVar4 = (*(code *)0xa45100)();
piVar5 = *(int **)(iVar4 + 4);   // engine singleton subobject
// ... vtable dispatch through *piVar5 at +0xb4 ...
```

The same pattern appears with arguments:

```c
// Game.dll pseudocode 00002010.c:21
(*(code *)0xaf7cb0)("game/achievement", &DAT_101219f8, 0, 1);
// Game.dll pseudocode 000121b0.c:39
piVar3 = (int *)(*(code *)0xa8be80)("Ads.xml", 0, 0);
```

## Highest-traffic interfaces

Sorted by number of `Game.dll` call expressions (ties by target VA).

| EXE VA | RVA | Symbol | Sites | DLL callers | EXE callers | Category | Interface |
|---|---|---|---:|---:|---:|---|---|
| `0x00a45100` | `00645100` | `FUN_00a45100` | 302 | 94 | 128 | Global state accessor | Lazy-initialized engine singleton value in `DAT_00ccc654` (guard `_DAT_00ccf5a0`, constructor `FUN_00567ae0`, atexit registration). Callers commonly fetch subobject `[result+4]` and dispatch through its vtable. |
| `0x0040fd90` | `0000fd90` | `FUN_0040fd90` | 122 | 48 | 2 | Global state accessor | Returns `*DAT_00cceffc - 4` through helper `FUN_00414770` (zero when the pointer is null). Used by 45 DLL routines; callers read fields such as `+0x34/+0x38`. |
| `0x004136d0` | `000136d0` | `FUN_004136d0` | 72 | 55 | 81 | Global state accessor | Returns the address of EXE global `DAT_00ccefe8` (6-byte getter). DLL callers read `*result` and fields at `+4` and `+0xf0`. |
| `0x004068e0` | `000068e0` | `FUN_004068e0` | 60 | 38 | 115 | Global state accessor | Returns the address of EXE global `DAT_00ccefc0` (6-byte getter). |
| `0x0042f840` | `0002f840` | `FUN_0042f840` | 42 | 38 | 45 | Global state accessor | Returns the address of EXE global `DAT_00ccf018` (6-byte getter). |
| `0x00402e90` | `00002e90` | `FUN_00402e90` | 35 | 26 | 61 | Global state accessor | Returns the address of EXE global `DAT_00ccefb4` (6-byte getter). |
| `0x005953e0` | `001953e0` | `FUN_005953e0` | 32 | 15 | 677 | Reference counting | Intrusive reference-count decrement (`Release`): returns if `+4 == 0`; calls virtual slot 0 with argument 1 on the last reference, otherwise decrements `+6` under the guard. |
| `0x00af7cb0` | `006f7cb0` | `FUN_00af7cb0` | 31 | 20 | 32 | Audio | Positional audio event dispatcher: takes event name, `float[3]` position, float and flag; loads sound via `FUN_00a657a0`, creates an object/transform via `FUN_00a646c0`, submits via `FUN_004a6d40` and tracks event names. |
| `0x00403b20` | `00003b20` | `FUN_00403b20` | 30 | 30 | 46 | Global state accessor | Returns the address of EXE global `DAT_00ccefb8` (6-byte getter). |
| `0x00ae5c40` | `006e5c40` | `FUN_00ae5c40` | 24 | 15 | 24 | Global state accessor | Lazy-initialized global object at `DAT_00ccf45c` (guard `_DAT_00ccf474`, initializer `FUN_004109d0`, atexit registration). Callers iterate the pointer array at `+0xc..+0x10`. |
| `0x00a8be80` | `0068be80` | `FUN_00a8be80` | 13 | 12 | 24 | Resources/IO | XML document loader/parser: takes a filename (or string object) and returns a parsed-document pointer; callers pass `Ads.xml`, `levels/level_menu.xml`, and other XML paths. |
| `0x00762d00` | `00362d00` | `FUN_00762d00` | 12 | 11 | 8 | Physics/Havok | Transform interpolation wrapper: forwards to `FUN_008c8220` (RVA `0x4c8220`), which interpolates vectors between matrices, normalizes via `FUN_0059b8b0`, and writes an output transform. |
| `0x00767f80` | `00367f80` | `FUN_00767f80` | 9 | 3 | 0 | Engine service | Boolean selector. Disassembly at 0x767f80 dispatches to 0x767f60 for nonzero, 0x767f70 for zero; each passes this and this+8's pointer to a different helper. |
| `0x00a83c40` | `00683c40` | `FUN_00a83c40` | 8 | 5 | 22 | Physics/Havok | Physics/transform propagation helper: iterates pointer vectors (`+0x94..+0x98`), dynamic-casts to Havok type (`PTR_PTR_00caa8f4` -> `PTR_PTR_00caa91c`), recurses and updates transforms. |
| `0x00aeeba0` | `006eeba0` | `FUN_00aeeba0` | 8 | 2 | 11 | Physics/Havok | Vehicle/Havok component setup helper: calls `FUN_00751380`, `FUN_00751390`, `FUN_00751830`, `FUN_00756f90`, `FUN_00757060`, `FUN_0075e920`, `FUN_00a7e9b0`, `FUN_00a7ea40`, `FUN_00aabb50`, `FUN_00ae7460`. |
| `0x0075e920` | `0035e920` | `FUN_0075e920` | 7 | 5 | 60 | Physics/Havok | Havok/physics helper: calls `FUN_00758ae0` and `FUN_0078c660`; often paired with `FUN_00757060`/`FUN_00aeeba0` by DLL callers. |

## Examples by service area

### Engine globals and object roots

Low-cost getters expose EXE-owned globals and lazily constructed singletons. `0xa45100` is by far the dominant boundary (298 call expressions in 90 DLL routines). Several getters are thin wrappers returning `&DAT_...`; `0x40fd90` and `0x4100d0` dereference global pointers and subtract 4.

| EXE VA | Sites | Example call site | Target role |
|---|---:|---|---|
| `0x00a45100` | 302 | `00001330:200` `(*(code *)0xa45100)()` | Lazy-initialized engine singleton value in `DAT_00ccc654` (guard `_DAT_00ccf5a0`, constructor `FUN_00567ae0`, atexit registration). Callers commonly fetch subobject `[result+4]` and dispatch through its vtable. |
| `0x0040fd90` | 122 | `00001330:188` `(*(code *)0x40fd90)()` | Returns `*DAT_00cceffc - 4` through helper `FUN_00414770` (zero when the pointer is null). Used by 45 DLL routines; callers read fields such as `+0x34/+0x38`. |
| `0x004136d0` | 72 | `000020c0:23` `(*(code *)0x4136d0)()` | Returns the address of EXE global `DAT_00ccefe8` (6-byte getter). DLL callers read `*result` and fields at `+4` and `+0xf0`. |
| `0x004068e0` | 60 | `00003d20:112` `(*(code *)0x4068e0)()` | Returns the address of EXE global `DAT_00ccefc0` (6-byte getter). |
| `0x00ae5c40` | 24 | `000039d0:157` `(*(code *)0xae5c40)()` | Lazy-initialized global object at `DAT_00ccf45c` (guard `_DAT_00ccf474`, initializer `FUN_004109d0`, atexit registration). Callers iterate the pointer array at `+0xc..+0x10`. |
| `0x00a92bc0` | 2 | `000a45d0:54` `(*(code *)0xa92bc0)()` | Lazy-initialized minimap/global render state at `DAT_00ccf3f4` (guard `_DAT_00ccf40c`, initializer `FUN_005181a0`). Caller code references `SpinTires/Minimap.fx` and map texture globals. |

### Reference counting and object lifetime

`0x595340`/`0x5953e0` are intrusive AddRef/Release helpers operating on 16-bit reference counts and a virtual deleter. They are shared by physics objects, resource objects and gameplay components.

| EXE VA | Sites | Example call site | Target role |
|---|---:|---|---|
| `0x00595340` | 3 | `0009a9d0:46` `(*(code *)0x595340)()` | Intrusive reference-count increment (`AddRef`): if the count at `+4` is nonzero, increments the 16-bit count at `+6` under a global critical-section/TLS guard. |
| `0x005953e0` | 32 | `0000c6e0:88` `(*(code *)0x5953e0)()` | Intrusive reference-count decrement (`Release`): returns if `+4 == 0`; calls virtual slot 0 with argument 1 on the last reference, otherwise decrements `+6` under the guard. |

### Audio, UI, save and gameplay flows

These targets carry the clearest gameplay semantics: positional event audio, sound-resource loading, localized dialog labels, user-save writing, rescue prompts, level load points, truck capacities, ambience and horn events.

| EXE VA | Sites | Example call site | Target role |
|---|---:|---|---|
| `0x00af7cb0` | 31 | `00002010:21` `(*(code *)0xaf7cb0)("game/achievement",&DAT_101219f8,0,1)` | Positional audio event dispatcher: takes event name, `float[3]` position, float and flag; loads sound via `FUN_00a657a0`, creates an object/transform via `FUN_00a646c0`, submits via `FUN_004a6d40` and tracks event names. |
| `0x00a657a0` | 5 | `0005bde0:77` `(*(code *)0xa657a0)(pppuVar7,0)` | Loads/caches a sound resource by name; diagnostic `Sound\| Sound files '%s' not found!`. Called by the positional-audio dispatcher `FUN_00af7cb0`. |
| `0x00af9560` | 1 | `000601e0:5` `(*(code *)0xaf9560)()` | Localization/UI label setup: references `ui_yes`, `ui_no`, `ui_ok`, `ui_cancel`, `CurrentLanguage` and calls UI/audio helpers. |
| `0x00b56c40` | 1 | `0005c420:92` `(*(code *)0xb56c40)(*(undefined4 *)(param_1 + 0x10))` | User-save writer (`combine::SaveUserSave`): writes stats/counters and save fields, logs PHYSFS write failures; caller code uses `UserSaves/`, `.sts`, `.stmps`, `TimePlayed`, `LastPlayed`. |
| `0x00b741f0` | 2 | `0003dac0:14` `(*(code *)0xb741f0)(param_2,1)` | Rescue/garage gameplay flow: reads `LoadPoints` and triggers `game/rescue`; caller uses `game_garage_locked`, `game_rescue_prompt`, `game_rescue_load_warning`, `game_rescue_fuel_warning`. |
| `0x00b03be0` | 1 | `0006b780:26` `(*(code *)0xb03be0)(iVar5,param_2)` | Level addon/load loader: reads `LoadAddons`, `ManualLoads`, `SpawnLoadOrigin`, coordinate triples, clamps values and loads branded models. |
| `0x00b0a660` | 1 | `00033c80:43` `(*(code *)0xb0a660)(0)` | Truck data/load-point loader: reads `LoadPoints`, `TruckData/FuelCapacity`, `TruckData/RepairsCapacity`, `TruckData/Motor`, and reads mod XML through `FUN_00a8be80`. |
| `0x00b5a230` | 1 | `0005b000:48` `(*(code *)0xb5a230)(param_1)` | Environment ambience/sound setup for a level: references `env/env_day`, `env/env_night`, `env/env_plains`, `env/water_flow`, `env/frogs`. |
| `0x00b852d0` | 1 | `00079830:20` `(*(code *)0xb852d0)(*(undefined4 *)(iVar1 + 0xc),&local_c)` | Ambient wildlife/bird spawn and sound trigger: references `env/bird`, `SmallTree`, `BigTree`, `game/bird_takeoff`. |
| `0x00b91f80` | 1 | `0005c060:5` `(*(code *)0xb91f80)(param_1)` | Truck horn audio trigger: references `truck/honk_light` and `truck/honk_heavy`. |

### XML, meshes, rendering and terrain

Resource and rendering boundaries consume filenames/paths (`Ads.xml`, `levels/level_menu.xml`, `classes/trucks/`, `MeshCache/`), shader keys and terrain globals. Their strings make them useful host-service anchors even when the decompiled signature is noisy.

| EXE VA | Sites | Example call site | Target role |
|---|---:|---|---|
| `0x00a8be80` | 13 | `000121b0:39` `(*(code *)0xa8be80)("Ads.xml",0,0)` | XML document loader/parser: takes a filename (or string object) and returns a parsed-document pointer; callers pass `Ads.xml`, `levels/level_menu.xml`, and other XML paths. |
| `0x00a79390` | 6 | `0000d020:59` `(*(code *)0xa79390)(*puVar6,ppppuVar9)` | Mesh resource loader/cache (`MeshCache/`, `meshes/`, `combine::RESOURCES::LoadMesh`): reads and caches mesh files and logs open/read/size/write failures. |
| `0x00a78a00` | 2 | `0003fb50:301` `(*(code *)0xa78a00)()` | Shader/render-path lookup or configuration: references `WORLD_MATRIX`, `INSTANCING`, `SKINNING`, `SHADER_LOD_FAR`; caller code uses `SpinTires/Terrain` and `SpinTires/Minimap`. |
| `0x00acfa60` | 1 | `000ac7e0:7` `(*(code *)0xacfa60)(param_1,param_2,param_3,param_4,param_5,param_6,param_7)` | Terrain/map setup: references `SpinTires/Terrain`, `SpinTires/Plants`, external map/heightmap/water/mud modes and texture globals (`g_fUseExternMap`, `g_fExternWaterMapMode`, etc.). |
| `0x00aebaf0` | 1 | `00090e60:39` `(*(code *)0xaebaf0)(param_1,param_2)` | Truck template/model loader: reads `classes/trucks/` XML and references wheel skid/spin/steer/water effects (`env/wheel_skid`, `env/wheel_spining`, `env/wheel_steer`, `env/wheel_water`). |
| `0x00a7c5a0` | 4 | `0004e020:462` `(*(code *)0xa7c5a0)(param_1[0xe],4,param_1[0x15])` | Randomized visual/particle parameter update: copies 64-byte state from object `+0x4c`, uses `rand()`, and updates graphics slots through `FUN_00a7a860`, `FUN_00a7b2c0`, `FUN_00a7be30`, `FUN_00a87310`. DLL passes object handle, count 2/4, and value/float bits. |
| `0x00bb1f90` | 1 | `000a7310:7` `(*(code *)0xbb1f90)(param_1,param_2,param_3,param_4)` | Four-argument rendering/geometry helper; calls `FUN_0043f520`, `FUN_004c3210`, `FUN_004c3230`, `FUN_004f9f60`, `FUN_004fa4b0`, `FUN_004fa520`, `FUN_004fa5b0`, `FUN_00593dba`, `FUN_00bb14a0`. |
| `0x00bbd200` | 1 | `000b7e70:21` `(*(code *)0xbbd200)(((uint)*(ushort *)((int)in_EAX + 6) * piVar2[1] + (uint)*puVar1) * 0x58 + *piVar2,...` | Terrain block deserializer: decodes 0x58-byte blocks and logs `Terrain\| Cant deserialize block`. |

### Physics/Havok helpers

Havok-facing wrappers cover penetration queries, transform interpolation, physics-system initialization, rigid-body/constraint XML loading, wheel setup, and winch-rope objects. `0x755fc0` is explicitly named by its embedded trace strings (`LthkpWorld::getPenetrations`, `Stbroadphase`, `Stnarrowphase`).

| EXE VA | Sites | Example call site | Target role |
|---|---:|---|---|
| `0x00755fc0` | 3 | `0009ce70:6` `(*(code *)0x755fc0)(param_1,*(undefined4 *)(param_2 + 0x78),this)` | Havok collision penetration query (`LthkpWorld::getPenetrations`; `Stbroadphase`, `Stnarrowphase`): computes sweep distance, runs broadphase/narrowphase virtual calls and dispatches a hit callback. |
| `0x00762d00` | 12 | `0000f080:48` `(*(code *)0x762d00)(*(undefined4 *)(*(int *)(iVar1 + 8) + 0x14),&local_90)` | Transform interpolation wrapper: forwards to `FUN_008c8220` (RVA `0x4c8220`), which interpolates vectors between matrices, normalizes via `FUN_0059b8b0`, and writes an output transform. |
| `0x00a87fc0` | 1 | `00097c50:5` `(*(code *)0xa87fc0)(param_1,param_2)` | Havok physics-system initializer: stores itself in the global exposed by `FUN_00402e90`, installs vtable `PTR_FUN_00c533c8`, logs `Info,Havok\| Havok initialized.`, and initializes subsystems. |
| `0x00a7fde0` | 1 | `000b3b10:13` `(*(code *)0xa7fde0)(param_1,param_2,param_3,param_4,param_5,param_6)` | Physics constraint/ragdoll description loader: parses `Ragdoll`, `PlaneAxisLocal`, `Hinge`, `UnlimitedHinge`, `Prismatic`, `MinLimit`, `PivotOffset` nodes. |
| `0x00a81c70` | 1 | `000b3d20:9` `(*(code *)0xa81c70)(param_1,param_2,param_3,param_4,param_5,param_6)` | Havok rigid-body/model-frame loader: reads `ModelFrame`, `cdt_mesh`, `CenterOfMassOffset`; reports missing shapes/meshes and zero-mass bodies. |
| `0x00a82ef0` | 1 | `000b3a40:9` `(*(code *)0xa82ef0)(param_1,param_2,param_3,param_4,param_5,0)` | Physics model loader: requires a `Body` node, handles `ModelFrameParent`/`ModelFrameChild`, and loads extra constraints between bodies. |
| `0x00aa9710` | 1 | `000a5f80:84` `(*(code *)0xaa9710)(piVar2,iVar5,iVar6)` | Wheel/physics component constructor path: calls base constructor `FUN_00a849e0`, installs vtable `PTR_FUN_00c52e50`, and copies tuning constants. Caller is wheel XML loader code. |
| `0x00aa9fc0` | 1 | `000a9470:33` `(*(code *)0xaa9fc0)(param_1)` | Wheel/physics object loader: parses `default`/`full` quality fields and floats; calls `FUN_00595340`, `FUN_005953e0`, `FUN_00595fe0`, `FUN_005965f0`, `FUN_00597800`, `FUN_006c2d30`, `FUN_00760bf0`, `FUN_00761ef0`, `FUN_00767980`. |
| `0x00ab7db0` | 1 | `000bdf40:17` `(*(code *)0xab7db0)(piVar2,param_3,param_1,param_2,param_4)` | Winch-rope entity/effect constructor: references `env/rope_winch__d_a.tga` and calls rope/physics helpers `FUN_00ba6120`, `FUN_00ba68b0`, `FUN_00a76910`. |

### Havok generic-constraint command writer

These eleven targets implement the Havok generic-constraint command-writer family. `0x77c7b0` initializes the object and installs the vtable matched by `analysis/SpinTires.exe/rtti.json` to `hkpGenericConstraintData`; `0x77d790` sets up the command-buffer context; `0x77de80..0x77ea70` append opcodes 1, 2, 5, 8, 9, 0xe, 0xf and 0x14 with selector/float payloads.

| EXE VA | Sites | Example call site | Target role |
|---|---:|---|---|
| `0x0077c7b0` | 3 | `000ba2d0:45` `(*(code *)0x77c7b0)()` | Havok `hkpGenericConstraintData` initializer: installs vtable `PTR_FUN_00c0533c` (RTTI type `hkpGenericConstraintData`), clears fields and calls `FUN_00783ad0`. |
| `0x0077d790` | 3 | `000ba2d0:46` `(*(code *)0x77d790)(puVar8)` | Generic-constraint command-buffer context initializer: calls `FUN_0077bcb0`, stores the parent pointer and zeroes flags/counts. |
| `0x0077dca0` | 3 | `000ba2d0:111` `(*(code *)0x77dca0)()` | Appends a zero entry to the Havok constraint command buffer (`buffer[+0x1c]`). |
| `0x0077de80` | 4 | `000bc490:30` `(*(code *)0x77de80)(&DAT_100f9e00,0)` | Appends constraint command opcode `5` plus selector and 4-float payload to the Havok command buffer; marks per-slot flags. |
| `0x0077df60` | 2 | `000ba2d0:48` `(*(code *)0x77df60)(&DAT_100f9e00)` | Appends constraint command opcode `8` plus 4-float payload to the Havok command buffer. |
| `0x0077e090` | 2 | `000ba2d0:89` `(*(code *)0x77e090)(&local_a0)` | Appends constraint command opcode `9` plus 4-float payload to the Havok command buffer. |
| `0x0077e1c0` | 3 | `000ba2d0:47` `(*(code *)0x77e1c0)(&DAT_100f9c90)` | Appends constraint command opcode `1` plus 4-float payload to the Havok command buffer. |
| `0x0077e260` | 3 | `000ba2d0:87` `(*(code *)0x77e260)(local_70)` | Appends constraint command opcode `2` plus 4-float payload to the Havok command buffer. |
| `0x0077e7f0` | 1 | `000ba2d0:107` `(*(code *)0x77e7f0)(2,puVar12)` | Appends constraint command opcode `0xe` plus byte selector and scalar (read from object `+0x38`) to the Havok command buffer. |
| `0x0077e930` | 4 | `000bc490:48` `(*(code *)0x77e930)(0,puVar6)` | Appends constraint command opcode `0xf` plus byte selector and scalar (read from object `+0x38`) to the Havok command buffer. |
| `0x0077ea70` | 2 | `000ba2d0:91` `(*(code *)0x77ea70)(2,param_2)` | Appends constraint command opcode `0x14` plus byte selector and float payload to the Havok command buffer. |

## Low-frequency and one-off references

81 targets have exactly one DLL call expression and 32 targets have 2-4 expressions. Most are narrow helpers (constructors, wrappers or subsystem updates) whose role is recorded in `analysis/interfaces.tsv` with target signature, callees and example site. Selected notables:

- **`0x004887e0` `FUN_004887e0`** (1 site): Game-post/attached-content UI flow: resets menu state, reads `assets_`, and invokes localization keys `game_post_installed`, `game_post_unavailable`, `game_post_attached`, `game_post_current`, `game_`, `ui_default`.
- **`0x004a6540` `FUN_004a6540`** (1 site): Constructor/initializer for a small object: stores parameters, sets count `-1`, flags, byte fields and calls `FUN_006b2f80`. DLL passes result pointer, source pointer and 0.
- **`0x004c3770` `FUN_004c3770`** (1 site): Getter: returns cached float at `this+0x20`, otherwise calls `FUN_007694b0` with object fields (`+4`, `+8`, `+0x14`, `+0x140`).
- **`0x00514f00` `FUN_00514f00`** (1 site): Destructor/cleanup path: installs vtable `PTR_FUN_00c5323c`, calls `FUN_00767290`, and conditionally frees through a TLS-allocator virtual call.
- **`0x006b0800` `FUN_006b0800`** (1 site): Initializes a refcounted record (vtable `PTR_FUN_00bf62b4`): stores four source floats and writes the minimum of the first three to field `+0x2c` (bounds/radius helper).
- **`0x00ad51c0` `FUN_00ad51c0`** (1 site): Configuration/value loader returning float: parses strings, booleans, floats and vectors (`true`, `false`, `%f`, `(%f; %f; %f)`) and calls the `FUN_004d7xxx` helper family.
- **`0x00afddb0` `FUN_00afddb0`** (2 sites): Loading/update presentation flow: references `IsVideoPlaying`, `ui_loading_loading`, `ui_loading_ready`, camera-flare/texture-cache assets and version/update diagnostics.
- **`0x00afc9e0` `FUN_00afc9e0`** (1 site): Mod/package and `ModStrings` XML loading path: references PHYSFS mount, `Steam|` item/archive diagnostics, `.xml`/`.zip` names and CRC checks (static inventory only).
- **`0x00b83880` `FUN_00b83880`** (1 site): Server/game update message handler for garages and objectives: caller logs `MsgClientServerGameUpdate_t` and triggers `ui_game_garage_unlocked` / `game/success`.
- **`0x00acfa60` `FUN_00acfa60`** (1 site): Terrain/map setup: references `SpinTires/Terrain`, `SpinTires/Plants`, external map/heightmap/water/mud modes and texture globals (`g_fUseExternMap`, `g_fExternWaterMapMode`, etc.).

## Unresolved EXE target

- None; all observed targets resolve to indexed EXE functions.

## Inventory summary by category

| Category | Targets | DLL call expressions |
|---|---:|---:|
| Global state accessor | 10 | 694 |
| Reference counting | 2 | 35 |
| Resources/IO | 9 | 26 |
| Audio | 5 | 39 |
| Rendering | 11 | 18 |
| Physics/Havok | 41 | 93 |
| Serialization | 12 | 31 |
| Gameplay/UI flow | 17 | 19 |
| Engine service | 27 | 48 |

## Complete target index

Full per-target details (caller lists, up to three call-site examples, target signature, notable strings and target callees) are in `analysis/interfaces.tsv`. The compact index below has one row per EXE target.

| EXE VA | Symbol | Sites | DLL callers | Category | Role |
|---|---|---:|---:|---|---|
| `0x00402e90` | `FUN_00402e90` | 35 | 26 | Global state accessor | Returns the address of EXE global `DAT_00ccefb4` (6-byte getter). |
| `0x00403b20` | `FUN_00403b20` | 30 | 30 | Global state accessor | Returns the address of EXE global `DAT_00ccefb8` (6-byte getter). |
| `0x004068e0` | `FUN_004068e0` | 60 | 38 | Global state accessor | Returns the address of EXE global `DAT_00ccefc0` (6-byte getter). |
| `0x0040fd90` | `FUN_0040fd90` | 122 | 48 | Global state accessor | Returns `*DAT_00cceffc - 4` through helper `FUN_00414770` (zero when the pointer is null). Used by 45 DLL routines; callers read fields such as `+0x34/+0x38`. |
| `0x004100d0` | `FUN_004100d0` | 5 | 5 | Global state accessor | Returns `*DAT_00ccf004 - 4` through helper `FUN_00414c00` (zero when the pointer is null). Callers read fields at `+0x290` and `+0x2b8`. |
| `0x004136d0` | `FUN_004136d0` | 72 | 55 | Global state accessor | Returns the address of EXE global `DAT_00ccefe8` (6-byte getter). DLL callers read `*result` and fields at `+4` and `+0xf0`. |
| `0x0042f840` | `FUN_0042f840` | 42 | 38 | Global state accessor | Returns the address of EXE global `DAT_00ccf018` (6-byte getter). |
| `0x004887e0` | `FUN_004887e0` | 1 | 1 | Gameplay/UI flow | Game-post/attached-content UI flow: resets menu state, reads `assets_`, and invokes localization keys `game_post_installed`, `game_post_unavailable`, `game_post_attached`, `game_post_current`, `game_`, `ui_default`. |
| `0x004a6540` | `FUN_004a6540` | 1 | 1 | Engine service | Constructor/initializer for a small object: stores parameters, sets count `-1`, flags, byte fields and calls `FUN_006b2f80`. DLL passes result pointer, source pointer and 0. |
| `0x004c3770` | `FUN_004c3770` | 1 | 1 | Physics/Havok | Getter: returns cached float at `this+0x20`, otherwise calls `FUN_007694b0` with object fields (`+4`, `+8`, `+0x14`, `+0x140`). |
| `0x00514f00` | `FUN_00514f00` | 1 | 1 | Engine service | Destructor/cleanup path: installs vtable `PTR_FUN_00c5323c`, calls `FUN_00767290`, and conditionally frees through a TLS-allocator virtual call. |
| `0x00595340` | `FUN_00595340` | 3 | 3 | Reference counting | Intrusive reference-count increment (`AddRef`): if the count at `+4` is nonzero, increments the 16-bit count at `+6` under a global critical-section/TLS guard. |
| `0x005953e0` | `FUN_005953e0` | 32 | 15 | Reference counting | Intrusive reference-count decrement (`Release`): returns if `+4 == 0`; calls virtual slot 0 with argument 1 on the last reference, otherwise decrements `+6` under the guard. |
| `0x006b0800` | `FUN_006b0800` | 1 | 1 | Physics/Havok | Initializes a refcounted record (vtable `PTR_FUN_00bf62b4`): stores four source floats and writes the minimum of the first three to field `+0x2c` (bounds/radius helper). |
| `0x006e81b0` | `FUN_006e81b0` | 2 | 2 | Physics/Havok | Container copy/resize helper: grows a destination vector (stride `0x10`) to source count at `+0x44`, copies via `FUN_008c2730`, and uses counts at `+0x40/+0x4c`. |
| `0x007516e0` | `FUN_007516e0` | 1 | 1 | Physics/Havok | Havok/physics object helper: calls refcount `FUN_00595340` and transform/action helpers `FUN_007512c0`, `FUN_007512e0`, `FUN_00751360`, `FUN_00758ae0`, `FUN_0075e800`, `FUN_00786690`, `FUN_00789ea0`, `FUN_0078b650`, `FUN_0078cc20`, `FUN_008c58f0`. |
| `0x00751830` | `FUN_00751830` | 2 | 2 | Physics/Havok | Havok/physics helper with output byte: calls refcount release `FUN_005953e0`, physics helpers `FUN_007512c0`, `FUN_007512e0`, `FUN_00751360`, `FUN_00786730`, `FUN_00789f50`, `FUN_0078b760`, `FUN_0078cf00`, `FUN_006b3020`. |
| `0x00754ba0` | `FUN_00754ba0` | 1 | 1 | Physics/Havok | Havok/physics object helper: calls `FUN_00595340`, `FUN_007512c0`, `FUN_007512e0`, `FUN_00751360`, `FUN_00786550`, `FUN_0078c6d0`, `FUN_008c8060`. |
| `0x00755fc0` | `FUN_00755fc0` | 3 | 3 | Physics/Havok | Havok collision penetration query (`LthkpWorld::getPenetrations`; `Stbroadphase`, `Stnarrowphase`): computes sweep distance, runs broadphase/narrowphase virtual calls and dispatches a hit callback. |
| `0x00756e30` | `FUN_00756e30` | 4 | 2 | Physics/Havok | Havok/physics helper: calls `FUN_007512c0`, `FUN_00751360`, `FUN_00754ba0`, `FUN_00768030`, `FUN_0078acb0`. |
| `0x00756f90` | `FUN_00756f90` | 3 | 2 | Physics/Havok | Havok/physics helper with output byte: calls refcount/protocol helpers `FUN_00595340`, `FUN_005953e0`, `FUN_007512c0`, `FUN_007512e0`, `FUN_00751360`, `FUN_00754d40`, `FUN_00767df0`, `FUN_0078ad40`. |
| `0x00757060` | `FUN_00757060` | 3 | 2 | Physics/Havok | Small Havok helper: calls `FUN_00751360` and `FUN_00754d40`. |
| `0x0075e920` | `FUN_0075e920` | 7 | 5 | Physics/Havok | Havok/physics helper: calls `FUN_00758ae0` and `FUN_0078c660`; often paired with `FUN_00757060`/`FUN_00aeeba0` by DLL callers. |
| `0x00761ca0` | `FUN_00761ca0` | 1 | 1 | Physics/Havok | Havok/physics helper: calls `FUN_00761b10`; takes one argument. |
| `0x00762d00` | `FUN_00762d00` | 12 | 11 | Physics/Havok | Transform interpolation wrapper: forwards to `FUN_008c8220` (RVA `0x4c8220`), which interpolates vectors between matrices, normalizes via `FUN_0059b8b0`, and writes an output transform. |
| `0x00767570` | `FUN_00767570` | 1 | 1 | Engine service | Runtime object helper with five arguments; calls `FUN_005a31b0` and `FUN_007a7110`. |
| `0x00767d90` | `FUN_00767d90` | 4 | 4 | Engine service | Predicate/query wrapper: calls `FUN_007a79e0(arg, 0x1e)` and writes `result == 0` as a bool to the output pointer. |
| `0x00767f80` | `FUN_00767f80` | 9 | 3 | Engine service | Boolean selector. Disassembly at 0x767f80 dispatches to 0x767f60 for nonzero, 0x767f70 for zero; each passes this and this+8's pointer to a different helper. |
| `0x00768b10` | `FUN_00768b10` | 4 | 2 | Physics/Havok | Refcounted physics object initializer: calls `FUN_005952c0`, `FUN_00595310`, `FUN_00595340`, `FUN_00595920`. |
| `0x0076b0c0` | `FUN_0076b0c0` | 1 | 1 | Engine service | Single-argument helper taking a bit-mixed uint (call site combines bits of a float product); no indexed callees. |
| `0x0077c7b0` | `FUN_0077c7b0` | 3 | 3 | Serialization | Havok `hkpGenericConstraintData` initializer: installs vtable `PTR_FUN_00c0533c` (RTTI type `hkpGenericConstraintData`), clears fields and calls `FUN_00783ad0`. |
| `0x0077d790` | `FUN_0077d790` | 3 | 3 | Serialization | Generic-constraint command-buffer context initializer: calls `FUN_0077bcb0`, stores the parent pointer and zeroes flags/counts. |
| `0x0077dca0` | `FUN_0077dca0` | 3 | 3 | Serialization | Appends a zero entry to the Havok constraint command buffer (`buffer[+0x1c]`). |
| `0x0077de80` | `FUN_0077de80` | 4 | 2 | Serialization | Appends constraint command opcode `5` plus selector and 4-float payload to the Havok command buffer; marks per-slot flags. |
| `0x0077df60` | `FUN_0077df60` | 2 | 2 | Serialization | Appends constraint command opcode `8` plus 4-float payload to the Havok command buffer. |
| `0x0077e090` | `FUN_0077e090` | 2 | 2 | Serialization | Appends constraint command opcode `9` plus 4-float payload to the Havok command buffer. |
| `0x0077e1c0` | `FUN_0077e1c0` | 3 | 3 | Serialization | Appends constraint command opcode `1` plus 4-float payload to the Havok command buffer. |
| `0x0077e260` | `FUN_0077e260` | 3 | 3 | Serialization | Appends constraint command opcode `2` plus 4-float payload to the Havok command buffer. |
| `0x0077e7f0` | `FUN_0077e7f0` | 1 | 1 | Serialization | Appends constraint command opcode `0xe` plus byte selector and scalar (read from object `+0x38`) to the Havok command buffer. |
| `0x0077e930` | `FUN_0077e930` | 4 | 2 | Serialization | Appends constraint command opcode `0xf` plus byte selector and scalar (read from object `+0x38`) to the Havok command buffer. |
| `0x0077ea70` | `FUN_0077ea70` | 2 | 2 | Serialization | Appends constraint command opcode `0x14` plus byte selector and float payload to the Havok command buffer. |
| `0x00781170` | `FUN_00781170` | 1 | 1 | Physics/Havok | Initializes hkpRagdollConstraintData (RTTI at vtable 0xc03094), calls 0x781d20 and fills default vectors. |
| `0x00a45100` | `FUN_00a45100` | 302 | 94 | Global state accessor | Lazy-initialized engine singleton value in `DAT_00ccc654` (guard `_DAT_00ccf5a0`, constructor `FUN_00567ae0`, atexit registration). Callers commonly fetch subobject `[result+4]` and dispatch through its vtable. |
| `0x00a657a0` | `FUN_00a657a0` | 5 | 2 | Audio | Loads/caches a sound resource by name; diagnostic `Sound\| Sound files '%s' not found!`. Called by the positional-audio dispatcher `FUN_00af7cb0`. |
| `0x00a6f320` | `FUN_00a6f320` | 7 | 6 | Engine service | Rebuilds helper objects between a source pointer list (`+0x88..+0x8c`) and destination 0x18-byte records: allocates 0x60-byte objects through `FUN_00ba68b0` or calls virtual slot `+0xc`. |
| `0x00a75a50` | `FUN_00a75a50` | 1 | 1 | Resources/IO | Named resource lookup by string and index: builds a string key, looks up a registry, and indexes a vector of 0x28-byte records. |
| `0x00a78a00` | `FUN_00a78a00` | 2 | 2 | Rendering | Shader/render-path lookup or configuration: references `WORLD_MATRIX`, `INSTANCING`, `SKINNING`, `SHADER_LOD_FAR`; caller code uses `SpinTires/Terrain` and `SpinTires/Minimap`. |
| `0x00a79390` | `FUN_00a79390` | 6 | 6 | Resources/IO | Mesh resource loader/cache (`MeshCache/`, `meshes/`, `combine::RESOURCES::LoadMesh`): reads and caches mesh files and logs open/read/size/write failures. |
| `0x00a7c5a0` | `FUN_00a7c5a0` | 4 | 2 | Rendering | Randomized visual/particle parameter update: copies 64-byte state from object `+0x4c`, uses `rand()`, and updates graphics slots through `FUN_00a7a860`, `FUN_00a7b2c0`, `FUN_00a7be30`, `FUN_00a87310`. DLL passes object handle, count 2/4, and value/float bits. |
| `0x00a7fde0` | `FUN_00a7fde0` | 1 | 1 | Physics/Havok | Physics constraint/ragdoll description loader: parses `Ragdoll`, `PlaneAxisLocal`, `Hinge`, `UnlimitedHinge`, `Prismatic`, `MinLimit`, `PivotOffset` nodes. |
| `0x00a81c70` | `FUN_00a81c70` | 1 | 1 | Physics/Havok | Havok rigid-body/model-frame loader: reads `ModelFrame`, `cdt_mesh`, `CenterOfMassOffset`; reports missing shapes/meshes and zero-mass bodies. |
| `0x00a82ef0` | `FUN_00a82ef0` | 1 | 1 | Physics/Havok | Physics model loader: requires a `Body` node, handles `ModelFrameParent`/`ModelFrameChild`, and loads extra constraints between bodies. |
| `0x00a83c40` | `FUN_00a83c40` | 8 | 5 | Physics/Havok | Physics/transform propagation helper: iterates pointer vectors (`+0x94..+0x98`), dynamic-casts to Havok type (`PTR_PTR_00caa8f4` -> `PTR_PTR_00caa91c`), recurses and updates transforms. |
| `0x00a849e0` | `FUN_00a849e0` | 3 | 2 | Physics/Havok | Physics object constructor: installs vtables `PTR_LAB_00c532dc`/`PTR_FUN_00c53488`, copies defaults from `DAT_00cb5498`, and initializes helper containers. |
| `0x00a877b0` | `FUN_00a877b0` | 1 | 1 | Physics/Havok | Havok/physics destructor path: resets vtable `PTR_FUN_00c533c8`, releases subobjects via `FUN_005953e0`, frees through the TLS allocator, and clears the global from `FUN_00402e90`. |
| `0x00a878f0` | `FUN_00a878f0` | 1 | 1 | Physics/Havok | Havok/physics helper taking two object/vector parameters and two extra args; calls `FUN_00402e90`, `FUN_00525e90`, `FUN_00751f00`. |
| `0x00a87fc0` | `FUN_00a87fc0` | 1 | 1 | Physics/Havok | Havok physics-system initializer: stores itself in the global exposed by `FUN_00402e90`, installs vtable `PTR_FUN_00c533c8`, logs `Info,Havok\| Havok initialized.`, and initializes subsystems. |
| `0x00a8be80` | `FUN_00a8be80` | 13 | 12 | Resources/IO | XML document loader/parser: takes a filename (or string object) and returns a parsed-document pointer; callers pass `Ads.xml`, `levels/level_menu.xml`, and other XML paths. |
| `0x00a92bc0` | `FUN_00a92bc0` | 2 | 2 | Global state accessor | Lazy-initialized minimap/global render state at `DAT_00ccf3f4` (guard `_DAT_00ccf40c`, initializer `FUN_005181a0`). Caller code references `SpinTires/Minimap.fx` and map texture globals. |
| `0x00a93890` | `FUN_00a93890` | 1 | 1 | Engine service | Debug/log output helper: formats `%s %s> %s\n`, reads global `FUN_0042f840`, and writes a log. It has high EXE fan-in (213 internal callers) but one DLL caller. |
| `0x00a93a60` | `FUN_00a93a60` | 2 | 2 | Physics/Havok | Physics transform composition helper: takes two object/transform references and an output matrix, multiplies with `D3DXMatrixMultiply`, updates refcounts, and calls virtual methods. |
| `0x00aa86f0` | `FUN_00aa86f0` | 1 | 1 | Physics/Havok | Havok/physics runtime update: calls `FUN_004041b0`, `FUN_005057b0`, `FUN_0059a310`, `FUN_0059a3a0`, `FUN_00a86cc0`. |
| `0x00aa9710` | `FUN_00aa9710` | 1 | 1 | Physics/Havok | Wheel/physics component constructor path: calls base constructor `FUN_00a849e0`, installs vtable `PTR_FUN_00c52e50`, and copies tuning constants. Caller is wheel XML loader code. |
| `0x00aa9fc0` | `FUN_00aa9fc0` | 1 | 1 | Physics/Havok | Wheel/physics object loader: parses `default`/`full` quality fields and floats; calls `FUN_00595340`, `FUN_005953e0`, `FUN_00595fe0`, `FUN_005965f0`, `FUN_00597800`, `FUN_006c2d30`, `FUN_00760bf0`, `FUN_00761ef0`, `FUN_00767980`. |
| `0x00ab6ea0` | `FUN_00ab6ea0` | 1 | 1 | Physics/Havok | Physics query/transform helper taking `int*` and two `float*` vectors and returning uint; calls `FUN_00404520`, `FUN_0040f970`, `FUN_004d29e0`, `FUN_00ade450`, `FUN_00ae2fc0`. |
| `0x00ab7db0` | `FUN_00ab7db0` | 1 | 1 | Physics/Havok | Winch-rope entity/effect constructor: references `env/rope_winch__d_a.tga` and calls rope/physics helpers `FUN_00ba6120`, `FUN_00ba68b0`, `FUN_00a76910`. |
| `0x00ab8c20` | `FUN_00ab8c20` | 1 | 1 | Physics/Havok | Physics helper taking one object pointer; calls `FUN_0043f550` and `FUN_004fcfa0`. |
| `0x00abb950` | `FUN_00abb950` | 1 | 1 | Physics/Havok | Physics/math helper with six arguments (four pointers/vectors, int, value); calls `FUN_004c3210`, `FUN_004c3230`, `FUN_004fd870`, `FUN_004fda40`, `FUN_004fdab0`, `FUN_004fe840`, `FUN_008bac20`, `FUN_00ab8eb0`, `FUN_00abacb0`, `FUN_00abafa0`. |
| `0x00acfa60` | `FUN_00acfa60` | 1 | 1 | Rendering | Terrain/map setup: references `SpinTires/Terrain`, `SpinTires/Plants`, external map/heightmap/water/mud modes and texture globals (`g_fUseExternMap`, `g_fExternWaterMapMode`, etc.). |
| `0x00ad1320` | `FUN_00ad1320` | 1 | 1 | Resources/IO | Terrain plant preloading, including mud, bush, fern and stump chunk assets. |
| `0x00ad48d0` | `FUN_00ad48d0` | 1 | 1 | Engine service | Data/config helper taking one object pointer; calls `FUN_004d7760`, `FUN_004d78f0`, `FUN_004d7a40`, `FUN_004d8520`, `FUN_00a39070`, `FUN_00a7c210`, `FUN_00a7f860`, `FUN_00ad25c0`, `FUN_00ad31c0`. |
| `0x00ad4f70` | `FUN_00ad4f70` | 1 | 1 | Engine service | Data/config helper taking two arguments; calls `FUN_0044af60`, `FUN_004b1cf0`, and a family of formatting/vector helpers (`FUN_004d72e0..FUN_004d8220`). |
| `0x00ad51c0` | `FUN_00ad51c0` | 1 | 1 | Engine service | Configuration/value loader returning float: parses strings, booleans, floats and vectors (`true`, `false`, `%f`, `(%f; %f; %f)`) and calls the `FUN_004d7xxx` helper family. |
| `0x00ada160` | `FUN_00ada160` | 1 | 1 | Resources/IO | Loads `media.xml` through 0xa8be80 and calls three terrain/media setup helpers. |
| `0x00ada410` | `FUN_00ada410` | 1 | 1 | Engine service | Eight-argument engine update helper; calls `FUN_00404520`, `FUN_004068e0`, `FUN_0044b3a0`, `FUN_0044d100`, `FUN_0044d180`, `FUN_00487300`, and `FUN_004c6690..FUN_004cce40`. |
| `0x00ade9b0` | `FUN_00ade9b0` | 1 | 1 | Physics/Havok | Vehicle/physics helper taking object pointer, output struct and float; calls `FUN_00403500`, `FUN_004041b0`, `FUN_008bac20`, `FUN_00add630`, `FUN_00addd40`, `FUN_00ae0d30`. |
| `0x00ae3470` | `FUN_00ae3470` | 1 | 1 | Engine service | Four-argument subsystem helper; calls `FUN_004c1470`, `FUN_004c1560`, `FUN_004c1650`, `FUN_004c2dd0`, `FUN_0043caa0`, `FUN_0043cbd0`, `FUN_0043ee90`, `FUN_0043efa0`, `FUN_00447640`, `FUN_00a66a00`, `FUN_00a67620`, `FUN_00ae0cb0`. |
| `0x00ae5c40` | `FUN_00ae5c40` | 24 | 15 | Global state accessor | Lazy-initialized global object at `DAT_00ccf45c` (guard `_DAT_00ccf474`, initializer `FUN_004109d0`, atexit registration). Callers iterate the pointer array at `+0xc..+0x10`. |
| `0x00ae6890` | `FUN_00ae6890` | 2 | 2 | Physics/Havok | Vehicle/physics helper taking object and value; calls `FUN_00761a40`, `FUN_00a833b0`, `FUN_00ad2c90`. |
| `0x00ae7300` | `FUN_00ae7300` | 1 | 1 | Physics/Havok | Physics/gameplay helper taking uint; calls `FUN_004b13b0`, `FUN_00ad2c90`, `FUN_00ae56b0`, `FUN_00ae5dd0`. |
| `0x00ae9c30` | `FUN_00ae9c30` | 1 | 1 | Engine service | Object/component initializer taking one pointer; calls many `FUN_0040bxxx`, `FUN_0040fxxx`, `FUN_0043d780`, `FUN_0044af60`, and `FUN_004b0c70..FUN_004b16d0` helpers. |
| `0x00aeaf30` | `FUN_00aeaf30` | 1 | 1 | Physics/Havok | Vehicle/physics attachment/update helper; calls `FUN_0075e920`, `FUN_00761ca0`, `FUN_00a7f2a0`, `FUN_00a83c40`, `FUN_00aa86f0`, and body setup helpers. |
| `0x00aebaf0` | `FUN_00aebaf0` | 1 | 1 | Resources/IO | Truck template/model loader: reads `classes/trucks/` XML and references wheel skid/spin/steer/water effects (`env/wheel_skid`, `env/wheel_spining`, `env/wheel_steer`, `env/wheel_water`). |
| `0x00aeeba0` | `FUN_00aeeba0` | 8 | 2 | Physics/Havok | Vehicle/Havok component setup helper: calls `FUN_00751380`, `FUN_00751390`, `FUN_00751830`, `FUN_00756f90`, `FUN_00757060`, `FUN_0075e920`, `FUN_00a7e9b0`, `FUN_00a7ea40`, `FUN_00aabb50`, `FUN_00ae7460`. |
| `0x00aeee00` | `FUN_00aeee00` | 2 | 2 | Physics/Havok | Vehicle/Havok component update/teardown helper: calls `FUN_00756f90`, `FUN_00a7e9b0`, `FUN_00ae6890`, `FUN_00ae7460`, `FUN_00ae9b90`, `FUN_00aeeba0`; DLL callers handle rescue/winch/trailer events. |
| `0x00aef450` | `FUN_00aef450` | 1 | 1 | Engine service | Resource/global-list operation taking a string object; calls singleton `FUN_00ae5c40`, `FUN_00ae5ca0`, `FUN_00ae5dd0`, resource helpers and `FUN_00a7e9b0`. |
| `0x00af7cb0` | `FUN_00af7cb0` | 31 | 20 | Audio | Positional audio event dispatcher: takes event name, `float[3]` position, float and flag; loads sound via `FUN_00a657a0`, creates an object/transform via `FUN_00a646c0`, submits via `FUN_004a6d40` and tracks event names. |
| `0x00af9560` | `FUN_00af9560` | 1 | 1 | Gameplay/UI flow | Localization/UI label setup: references `ui_yes`, `ui_no`, `ui_ok`, `ui_cancel`, `CurrentLanguage` and calls UI/audio helpers. |
| `0x00afc9e0` | `FUN_00afc9e0` | 1 | 1 | Resources/IO | Mod/package and `ModStrings` XML loading path: references PHYSFS mount, `Steam\|` item/archive diagnostics, `.xml`/`.zip` names and CRC checks (static inventory only). |
| `0x00afd460` | `FUN_00afd460` | 1 | 1 | Rendering | UI resource initialization referencing `SpinTires/Default` and `Calibri`. |
| `0x00afddb0` | `FUN_00afddb0` | 2 | 1 | Gameplay/UI flow | Loading/update presentation flow: references `IsVideoPlaying`, `ui_loading_loading`, `ui_loading_ready`, camera-flare/texture-cache assets and version/update diagnostics. |
| `0x00b03870` | `FUN_00b03870` | 1 | 1 | Gameplay/UI flow | Gameplay error/block event helper called beside `game_position_blocked` and `game_load_points`; invokes `FUN_00ae3470`, `FUN_00ae5d30`, `FUN_00af7550`, `FUN_00b00500` and others. |
| `0x00b03be0` | `FUN_00b03be0` | 1 | 1 | Gameplay/UI flow | Level addon/load loader: reads `LoadAddons`, `ManualLoads`, `SpawnLoadOrigin`, coordinate triples, clamps values and loads branded models. |
| `0x00b0a660` | `FUN_00b0a660` | 1 | 1 | Gameplay/UI flow | Truck data/load-point loader: reads `LoadPoints`, `TruckData/FuelCapacity`, `TruckData/RepairsCapacity`, `TruckData/Motor`, and reads mod XML through `FUN_00a8be80`. |
| `0x00b0bb90` | `FUN_00b0bb90` | 1 | 1 | Gameplay/UI flow | Loads a named addon/model (diagnostic `Game\| Load addon '%s' not found`) and resolves related level objects. |
| `0x00b0cfe0` | `FUN_00b0cfe0` | 1 | 1 | Engine service | Loading operation dispatcher: takes state/uint, a code-pointer callback, and context; routes to `FUN_00b03be0` as a callback and other load helpers. DLL callers handle rescue/winch/trailer events. |
| `0x00b0e9c0` | `FUN_00b0e9c0` | 1 | 1 | Gameplay/UI flow | Vehicle controls/addons model reader: validates addon and IK descriptions (`Game\| Incorrect addons info in controls model`, `Game\| Incorrect IK info in controls model`) and updates control objects. |
| `0x00b13360` | `FUN_00b13360` | 1 | 1 | Gameplay/UI flow | Vehicle controls powered-groups reader: validates powered-group info and triggers `game/action_open` / `game/action_close` audio events. |
| `0x00b13470` | `FUN_00b13470` | 1 | 1 | Engine service | Two-object helper: calls `FUN_0040c4f0`, `FUN_00431570`, `FUN_00483150`, `FUN_004836c0`, `FUN_0051a860`, `FUN_00a84440`, `FUN_00b0e7a0`. |
| `0x00b13730` | `FUN_00b13730` | 1 | 1 | Gameplay/UI flow | Builds UI state using the localized `game_advanced` label. |
| `0x00b17c50` | `FUN_00b17c50` | 1 | 1 | Gameplay/UI flow | Per-step gameplay routine referencing engine starting, headlights and achievement state. |
| `0x00b1df20` | `FUN_00b1df20` | 1 | 1 | Engine service | Single-byte mode/initialization helper: calls engine globals `FUN_004068e0`, `FUN_00414bf0`, `FUN_00414c00`, `FUN_00433120`, `FUN_0043f530`, and resource/object helpers. |
| `0x00b34690` | `FUN_00b34690` | 1 | 1 | Engine service | Achievement event callback. Checks game ID and log setting; reports unlock or progress according to the maximum at +0x90. |
| `0x00b35db0` | `FUN_00b35db0` | 1 | 1 | Engine service | StoreStats result callback; logs failed validation and other error codes. |
| `0x00b42180` | `FUN_00b42180` | 1 | 1 | Engine service | Object constructor taking an out-pointer: stores the constructed object in the global from `FUN_00402e90` and calls `FUN_0044e4b0`, `FUN_0044f430`. |
| `0x00b43c00` | `FUN_00b43c00` | 1 | 1 | Physics/Havok | Physics/rendering helper taking two temporary vectors; calls `FUN_004041b0`, `FUN_0044e790`, `FUN_0044e8c0`, `FUN_0044f1b0`, `FUN_00754ba0`, `FUN_0075e660`, `FUN_0075e920`, `FUN_00761ca0`, `FUN_00767980`. |
| `0x00b43fe0` | `FUN_00b43fe0` | 2 | 2 | Physics/Havok | Physics/vehicle helper with three args; calls `FUN_00a6f320`, `FUN_00a7f5e0`, `FUN_00a83850`, `FUN_00a86df0`, `FUN_00a86e90`, `FUN_005953e0`, `FUN_0075e8b0`, `FUN_00767980`. |
| `0x00b45ad0` | `FUN_00b45ad0` | 2 | 2 | Physics/Havok | Small physics/gameplay helper; calls `FUN_0044f430`, `FUN_00b41700`, `FUN_00b44d20`. |
| `0x00b4c2f0` | `FUN_00b4c2f0` | 5 | 5 | Engine service | Query/update helper taking a local struct and flag; calls global accessor `FUN_00414c00`, `FUN_0043e730`, `FUN_008bac20`, `FUN_00af4870`. |
| `0x00b560a0` | `FUN_00b560a0` | 1 | 1 | Engine service | Three-argument helper; calls `FUN_0043bb80` and `FUN_00440210`. |
| `0x00b56c40` | `FUN_00b56c40` | 1 | 1 | Gameplay/UI flow | User-save writer (`combine::SaveUserSave`): writes stats/counters and save fields, logs PHYSFS write failures; caller code uses `UserSaves/`, `.sts`, `.stmps`, `TimePlayed`, `LastPlayed`. |
| `0x00b5a230` | `FUN_00b5a230` | 1 | 1 | Audio | Environment ambience/sound setup for a level: references `env/env_day`, `env/env_night`, `env/env_plains`, `env/water_flow`, `env/frogs`. |
| `0x00b65490` | `FUN_00b65490` | 1 | 1 | Engine service | GAME_LOGIC singleton cleanup including reference releases, helper 0xb64f70 and a vtable reset to 0xc4fd04. |
| `0x00b65af0` | `FUN_00b65af0` | 1 | 1 | Serialization | Stage/save loading from `.stg` and `.sts` resources, including installation of saved truck addons. |
| `0x00b67b70` | `FUN_00b67b70` | 1 | 1 | Gameplay/UI flow | Single-player/game-mode state update: checks `IsSinglePlayer` and invokes mode/objective helpers. |
| `0x00b67c80` | `FUN_00b67c80` | 1 | 1 | Gameplay/UI flow | Initializes connection options and achievement/finish effects. |
| `0x00b741f0` | `FUN_00b741f0` | 2 | 2 | Gameplay/UI flow | Rescue/garage gameplay flow: reads `LoadPoints` and triggers `game/rescue`; caller uses `game_garage_locked`, `game_rescue_prompt`, `game_rescue_load_warning`, `game_rescue_fuel_warning`. |
| `0x00b7b8c0` | `FUN_00b7b8c0` | 1 | 1 | Engine service | Wide-string helper taking `wchar_t*`, byte and value; calls `FUN_00402c30`, `FUN_00412680`. |
| `0x00b83880` | `FUN_00b83880` | 1 | 1 | Gameplay/UI flow | Server/game update message handler for garages and objectives: caller logs `MsgClientServerGameUpdate_t` and triggers `ui_game_garage_unlocked` / `game/success`. |
| `0x00b852d0` | `FUN_00b852d0` | 1 | 1 | Audio | Ambient wildlife/bird spawn and sound trigger: references `env/bird`, `SmallTree`, `BigTree`, `game/bird_takeoff`. |
| `0x00b8d9a0` | `FUN_00b8d9a0` | 1 | 1 | Gameplay/UI flow | Truck update referencing the `game/stalling` and `game/damage` effects. |
| `0x00b91f80` | `FUN_00b91f80` | 1 | 1 | Audio | Truck horn audio trigger: references `truck/honk_light` and `truck/honk_heavy`. |
| `0x00b9c840` | `FUN_00b9c840` | 1 | 1 | Engine service | Object teardown/destructor path: calls `FUN_00402930`, `FUN_00402c30`, `FUN_00402e90`, `FUN_005953e0`, `FUN_00757060`, `FUN_00ad7bd0`. |
| `0x00b9eda0` | `FUN_00b9eda0` | 1 | 1 | Engine service | Object/component constructor path taking an out-pointer and two args; calls `FUN_00401680`, `FUN_004028e0`, `FUN_00402930`, `FUN_00402c30`, `FUN_00402e90`, `FUN_004ad770`, `FUN_00754ba0`, `FUN_00b9bd60`, `FUN_00b9d1f0`. |
| `0x00ba2f50` | `FUN_00ba2f50` | 1 | 1 | Physics/Havok | Four-argument physics/gameplay helper; calls `FUN_00451060`, `FUN_00501300`, `FUN_00a91410`, `FUN_00a92620`, `FUN_00ba5e10`. |
| `0x00ba76a0` | `FUN_00ba76a0` | 1 | 1 | Rendering | Particle-system helper: caller logs `System,Particles\| Cant read updates`; calls `FUN_00403fb0`, `FUN_004041b0`, `FUN_00404460`, `FUN_00404520`, `FUN_004fa1c0`, `FUN_004fbd70`, `FUN_004fbe30`, `FUN_00a5d440`, `FUN_00a5dd50`, `FUN_00a5ded0`, `FUN_00ba75d0`. |
| `0x00baec30` | `FUN_00baec30` | 1 | 1 | Resources/IO | Loads driver skeleton XML and resolves named inverse-kinematics frames for hands, foot and spine. |
| `0x00bb1f90` | `FUN_00bb1f90` | 1 | 1 | Rendering | Four-argument rendering/geometry helper; calls `FUN_0043f520`, `FUN_004c3210`, `FUN_004c3230`, `FUN_004f9f60`, `FUN_004fa4b0`, `FUN_004fa520`, `FUN_004fa5b0`, `FUN_00593dba`, `FUN_00bb14a0`. |
| `0x00bb39a0` | `FUN_00bb39a0` | 1 | 1 | Rendering | Terrain/visual update helper taking object and float vector; calls `FUN_004d14b0..FUN_004d1800`, `FUN_008bac20`, `FUN_00a5d4d0`, `FUN_00a5ded0`, `FUN_00a66a00`, `FUN_00a67620`, `FUN_00bb07b0`, `FUN_00bb0900`. |
| `0x00bb5470` | `FUN_00bb5470` | 1 | 1 | Rendering | Rendering/geometry helper taking a pointer; calls `FUN_0043f320`, `FUN_0043f580`, `FUN_004d1460`, `FUN_004d1ea0`, `FUN_00bb3690`. |
| `0x00bb6080` | `FUN_00bb6080` | 3 | 1 | Rendering | Three-argument rendering/geometry helper called in loops; calls `FUN_004d1f30`, `FUN_004d2010`, `FUN_00593dba`, `FUN_00a836d0`, `FUN_00bb5820`. |
| `0x00bb64e0` | `FUN_00bb64e0` | 1 | 1 | Rendering | Constructs VERTEX_DECALS_SYSTEM; starts 0xbb6350 on a below-normal priority thread and registers callback 0xbb2e10. |
| `0x00bb65d0` | `FUN_00bb65d0` | 2 | 1 | Rendering | Constructor-style rendering/geometry helper taking out-pointer, input pointer and byte; calls `FUN_004d0370`, `FUN_004d0e20`, `FUN_004d0f40`, `FUN_004d0fe0`. |
| `0x00bbd200` | `FUN_00bbd200` | 1 | 1 | Resources/IO | Terrain block deserializer: decodes 0x58-byte blocks and logs `Terrain\| Cant deserialize block`. |

## `analysis/interfaces.tsv` columns

- `exe_va`, `exe_rva`, `exe_symbol`, `resolution`, `target_bytes`: EXE target identity and index status.
- `dll_call_sites`, `dll_caller_count`, `dll_callers`: Game.dll reference counts and full caller list.
- `exe_internal_caller_count`: reverse-edge count within the EXE `functions.tsv` call graph.
- `category`, `interface_summary`: interface classification and evidence-grounded role.
- `example_sites`: up to three `caller_rva:line => call-expression` examples.
- `target_signature`, `target_strings`, `target_callees`: decompiled target evidence when available.

