#!/usr/bin/env python3
"""Inventory hardcoded Game.dll -> SpinTires.exe call references.

The analysis/Game.dll/functions.tsv call graph is intra-module only.  Game.dll
reaches SpinTires.exe through absolute code-pointer calls that Ghidra prints
as ``(*(code *)0x004xxxxx)(...)``.  This tool scans the exported Game.dll
pseudocode, resolves each target against analysis/SpinTires.exe/functions.tsv
(and its pseudocode), and writes:

  * analysis/interfaces.tsv  -- one machine-readable row per EXE target
  * docs/game-interface.md   -- human-readable summary and examples

It is purely static: it only reads the exported TSV and pseudocode files and
never executes or patches either image.
"""

from __future__ import annotations

import argparse
import csv
import re
import sys
from collections import Counter, defaultdict
from dataclasses import dataclass
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DLL_MODULE = "Game.dll"
EXE_MODULE = "SpinTires.exe"

CALL_RE = re.compile(r"\(\*\(code \*\)(0x[0-9a-fA-F]+)\)\s*\(")
STRING_RE = re.compile(r'"((?:[^"\\]|\\.)*)"')

TSV_COLUMNS = [
    "exe_va",
    "exe_rva",
    "exe_symbol",
    "resolution",
    "target_bytes",
    "dll_call_sites",
    "dll_caller_count",
    "dll_callers",
    "exe_internal_caller_count",
    "category",
    "interface_summary",
    "example_sites",
    "target_signature",
    "target_strings",
    "target_callees",
]

# Categories used by the summary tables and the generated document.
CATEGORY_ORDER = [
    "Global state accessor",
    "Reference counting",
    "Resources/IO",
    "Audio",
    "Rendering",
    "Physics/Havok",
    "Serialization",
    "Gameplay/UI flow",
    "Engine service",
    "Unresolved target",
]

# Short, evidence-grounded descriptions for every EXE target currently found
# in Game.dll pseudocode.  VA keys are absolute virtual addresses in the EXE
# address space (image base 0x00400000).
INTERFACES: dict[int, tuple[str, str]] = {
    0x781170: ("Physics/Havok", "Initializes hkpRagdollConstraintData (RTTI at vtable 0xc03094), calls 0x781d20 and fills default vectors."),
    0xAD1320: ("Resources/IO", "Terrain plant preloading, including mud, bush, fern and stump chunk assets."),
    0xADA160: ("Resources/IO", "Loads `media.xml` through 0xa8be80 and calls three terrain/media setup helpers."),
    0xAFD460: ("Rendering", "UI resource initialization referencing `SpinTires/Default` and `Calibri`."),
    0xB13730: ("Gameplay/UI flow", "Builds UI state using the localized `game_advanced` label."),
    0xB17C50: ("Gameplay/UI flow", "Per-step gameplay routine referencing engine starting, headlights and achievement state."),
    0xB34690: ("Engine service", "Achievement event callback. Checks game ID and log setting; reports unlock or progress according to the maximum at +0x90."),
    0xB35DB0: ("Engine service", "StoreStats result callback; logs failed validation and other error codes."),
    0xB65490: ("Engine service", "GAME_LOGIC singleton cleanup including reference releases, helper 0xb64f70 and a vtable reset to 0xc4fd04."),
    0xB65AF0: ("Serialization", "Stage/save loading from `.stg` and `.sts` resources, including installation of saved truck addons."),
    0xB67C80: ("Gameplay/UI flow", "Initializes connection options and achievement/finish effects."),
    0xB8D9A0: ("Gameplay/UI flow", "Truck update referencing the `game/stalling` and `game/damage` effects."),
    0xBAEC30: ("Resources/IO", "Loads driver skeleton XML and resolves named inverse-kinematics frames for hands, foot and spine."),
    0xBB64E0: ("Rendering", "Constructs VERTEX_DECALS_SYSTEM; starts 0xbb6350 on a below-normal priority thread and registers callback 0xbb2e10."),
    # --- Global state accessors -------------------------------------------------
    0x402E90: (
        "Global state accessor",
        "Returns the address of EXE global `DAT_00ccefb4` (6-byte getter).",
    ),
    0x403B20: (
        "Global state accessor",
        "Returns the address of EXE global `DAT_00ccefb8` (6-byte getter).",
    ),
    0x4068E0: (
        "Global state accessor",
        "Returns the address of EXE global `DAT_00ccefc0` (6-byte getter).",
    ),
    0x40FD90: (
        "Global state accessor",
        "Returns `*DAT_00cceffc - 4` through helper `FUN_00414770` (zero when the pointer is null). Used by 45 DLL routines; callers read fields such as `+0x34/+0x38`.",
    ),
    0x4100D0: (
        "Global state accessor",
        "Returns `*DAT_00ccf004 - 4` through helper `FUN_00414c00` (zero when the pointer is null). Callers read fields at `+0x290` and `+0x2b8`.",
    ),
    0x4136D0: (
        "Global state accessor",
        "Returns the address of EXE global `DAT_00ccefe8` (6-byte getter). DLL callers read `*result` and fields at `+4` and `+0xf0`.",
    ),
    0x42F840: (
        "Global state accessor",
        "Returns the address of EXE global `DAT_00ccf018` (6-byte getter).",
    ),
    0xA45100: (
        "Global state accessor",
        "Lazy-initialized engine singleton value in `DAT_00ccc654` (guard `_DAT_00ccf5a0`, constructor `FUN_00567ae0`, atexit registration). Callers commonly fetch subobject `[result+4]` and dispatch through its vtable.",
    ),
    0xAE5C40: (
        "Global state accessor",
        "Lazy-initialized global object at `DAT_00ccf45c` (guard `_DAT_00ccf474`, initializer `FUN_004109d0`, atexit registration). Callers iterate the pointer array at `+0xc..+0x10`.",
    ),
    0xA92BC0: (
        "Global state accessor",
        "Lazy-initialized minimap/global render state at `DAT_00ccf3f4` (guard `_DAT_00ccf40c`, initializer `FUN_005181a0`). Caller code references `SpinTires/Minimap.fx` and map texture globals.",
    ),
    # --- Reference counting -----------------------------------------------------
    0x595340: (
        "Reference counting",
        "Intrusive reference-count increment (`AddRef`): if the count at `+4` is nonzero, increments the 16-bit count at `+6` under a global critical-section/TLS guard.",
    ),
    0x5953E0: (
        "Reference counting",
        "Intrusive reference-count decrement (`Release`): returns if `+4 == 0`; calls virtual slot 0 with argument 1 on the last reference, otherwise decrements `+6` under the guard.",
    ),
    # --- Gameplay/UI and audio --------------------------------------------------
    0x4887E0: (
        "Gameplay/UI flow",
        "Game-post/attached-content UI flow: resets menu state, reads `assets_`, and invokes localization keys `game_post_installed`, `game_post_unavailable`, `game_post_attached`, `game_post_current`, `game_`, `ui_default`.",
    ),
    0xAF7CB0: (
        "Audio",
        "Positional audio event dispatcher: takes event name, `float[3]` position, float and flag; loads sound via `FUN_00a657a0`, creates an object/transform via `FUN_00a646c0`, submits via `FUN_004a6d40` and tracks event names.",
    ),
    0xA657A0: (
        "Audio",
        "Loads/caches a sound resource by name; diagnostic `Sound| Sound files '%s' not found!`. Called by the positional-audio dispatcher `FUN_00af7cb0`.",
    ),
    0xAF9560: (
        "Gameplay/UI flow",
        "Localization/UI label setup: references `ui_yes`, `ui_no`, `ui_ok`, `ui_cancel`, `CurrentLanguage` and calls UI/audio helpers.",
    ),
    0xAFC9E0: (
        "Resources/IO",
        "Mod/package and `ModStrings` XML loading path: references PHYSFS mount, `Steam|` item/archive diagnostics, `.xml`/`.zip` names and CRC checks (static inventory only).",
    ),
    0xAFDDB0: (
        "Gameplay/UI flow",
        "Loading/update presentation flow: references `IsVideoPlaying`, `ui_loading_loading`, `ui_loading_ready`, camera-flare/texture-cache assets and version/update diagnostics.",
    ),
    0xB03870: (
        "Gameplay/UI flow",
        "Gameplay error/block event helper called beside `game_position_blocked` and `game_load_points`; invokes `FUN_00ae3470`, `FUN_00ae5d30`, `FUN_00af7550`, `FUN_00b00500` and others.",
    ),
    0xB03BE0: (
        "Gameplay/UI flow",
        "Level addon/load loader: reads `LoadAddons`, `ManualLoads`, `SpawnLoadOrigin`, coordinate triples, clamps values and loads branded models.",
    ),
    0xB0A660: (
        "Gameplay/UI flow",
        "Truck data/load-point loader: reads `LoadPoints`, `TruckData/FuelCapacity`, `TruckData/RepairsCapacity`, `TruckData/Motor`, and reads mod XML through `FUN_00a8be80`.",
    ),
    0xB0BB90: (
        "Gameplay/UI flow",
        "Loads a named addon/model (diagnostic `Game| Load addon '%s' not found`) and resolves related level objects.",
    ),
    0xB0CFE0: (
        "Engine service",
        "Loading operation dispatcher: takes state/uint, a code-pointer callback, and context; routes to `FUN_00b03be0` as a callback and other load helpers. DLL callers handle rescue/winch/trailer events.",
    ),
    0xB0E9C0: (
        "Gameplay/UI flow",
        "Vehicle controls/addons model reader: validates addon and IK descriptions (`Game| Incorrect addons info in controls model`, `Game| Incorrect IK info in controls model`) and updates control objects.",
    ),
    0xB13360: (
        "Gameplay/UI flow",
        "Vehicle controls powered-groups reader: validates powered-group info and triggers `game/action_open` / `game/action_close` audio events.",
    ),
    0xB56C40: (
        "Gameplay/UI flow",
        "User-save writer (`combine::SaveUserSave`): writes stats/counters and save fields, logs PHYSFS write failures; caller code uses `UserSaves/`, `.sts`, `.stmps`, `TimePlayed`, `LastPlayed`.",
    ),
    0xB5A230: (
        "Audio",
        "Environment ambience/sound setup for a level: references `env/env_day`, `env/env_night`, `env/env_plains`, `env/water_flow`, `env/frogs`.",
    ),
    0xB67B70: (
        "Gameplay/UI flow",
        "Single-player/game-mode state update: checks `IsSinglePlayer` and invokes mode/objective helpers.",
    ),
    0xB741F0: (
        "Gameplay/UI flow",
        "Rescue/garage gameplay flow: reads `LoadPoints` and triggers `game/rescue`; caller uses `game_garage_locked`, `game_rescue_prompt`, `game_rescue_load_warning`, `game_rescue_fuel_warning`.",
    ),
    0xB83880: (
        "Gameplay/UI flow",
        "Server/game update message handler for garages and objectives: caller logs `MsgClientServerGameUpdate_t` and triggers `ui_game_garage_unlocked` / `game/success`.",
    ),
    0xB852D0: (
        "Audio",
        "Ambient wildlife/bird spawn and sound trigger: references `env/bird`, `SmallTree`, `BigTree`, `game/bird_takeoff`.",
    ),
    0xB91F80: (
        "Audio",
        "Truck horn audio trigger: references `truck/honk_light` and `truck/honk_heavy`.",
    ),
    # --- Resources, rendering, level/truck loading ------------------------------
    0x4A6540: (
        "Engine service",
        "Constructor/initializer for a small object: stores parameters, sets count `-1`, flags, byte fields and calls `FUN_006b2f80`. DLL passes result pointer, source pointer and 0.",
    ),
    0x4C3770: (
        "Physics/Havok",
        "Getter: returns cached float at `this+0x20`, otherwise calls `FUN_007694b0` with object fields (`+4`, `+8`, `+0x14`, `+0x140`).",
    ),
    0x514F00: (
        "Engine service",
        "Destructor/cleanup path: installs vtable `PTR_FUN_00c5323c`, calls `FUN_00767290`, and conditionally frees through a TLS-allocator virtual call.",
    ),
    0x6B0800: (
        "Physics/Havok",
        "Initializes a refcounted record (vtable `PTR_FUN_00bf62b4`): stores four source floats and writes the minimum of the first three to field `+0x2c` (bounds/radius helper).",
    ),
    0x6E81B0: (
        "Physics/Havok",
        "Container copy/resize helper: grows a destination vector (stride `0x10`) to source count at `+0x44`, copies via `FUN_008c2730`, and uses counts at `+0x40/+0x4c`.",
    ),
    0xA6F320: (
        "Engine service",
        "Rebuilds helper objects between a source pointer list (`+0x88..+0x8c`) and destination 0x18-byte records: allocates 0x60-byte objects through `FUN_00ba68b0` or calls virtual slot `+0xc`.",
    ),
    0xA75A50: (
        "Resources/IO",
        "Named resource lookup by string and index: builds a string key, looks up a registry, and indexes a vector of 0x28-byte records.",
    ),
    0xA78A00: (
        "Rendering",
        "Shader/render-path lookup or configuration: references `WORLD_MATRIX`, `INSTANCING`, `SKINNING`, `SHADER_LOD_FAR`; caller code uses `SpinTires/Terrain` and `SpinTires/Minimap`.",
    ),
    0xA79390: (
        "Resources/IO",
        "Mesh resource loader/cache (`MeshCache/`, `meshes/`, `combine::RESOURCES::LoadMesh`): reads and caches mesh files and logs open/read/size/write failures.",
    ),
    0xA7C5A0: (
        "Rendering",
        "Randomized visual/particle parameter update: copies 64-byte state from object `+0x4c`, uses `rand()`, and updates graphics slots through `FUN_00a7a860`, `FUN_00a7b2c0`, `FUN_00a7be30`, `FUN_00a87310`. DLL passes object handle, count 2/4, and value/float bits.",
    ),
    0xA7FDE0: (
        "Physics/Havok",
        "Physics constraint/ragdoll description loader: parses `Ragdoll`, `PlaneAxisLocal`, `Hinge`, `UnlimitedHinge`, `Prismatic`, `MinLimit`, `PivotOffset` nodes.",
    ),
    0xA81C70: (
        "Physics/Havok",
        "Havok rigid-body/model-frame loader: reads `ModelFrame`, `cdt_mesh`, `CenterOfMassOffset`; reports missing shapes/meshes and zero-mass bodies.",
    ),
    0xA82EF0: (
        "Physics/Havok",
        "Physics model loader: requires a `Body` node, handles `ModelFrameParent`/`ModelFrameChild`, and loads extra constraints between bodies.",
    ),
    0xA83C40: (
        "Physics/Havok",
        "Physics/transform propagation helper: iterates pointer vectors (`+0x94..+0x98`), dynamic-casts to Havok type (`PTR_PTR_00caa8f4` -> `PTR_PTR_00caa91c`), recurses and updates transforms.",
    ),
    0xA849E0: (
        "Physics/Havok",
        "Physics object constructor: installs vtables `PTR_LAB_00c532dc`/`PTR_FUN_00c53488`, copies defaults from `DAT_00cb5498`, and initializes helper containers.",
    ),
    0xA877B0: (
        "Physics/Havok",
        "Havok/physics destructor path: resets vtable `PTR_FUN_00c533c8`, releases subobjects via `FUN_005953e0`, frees through the TLS allocator, and clears the global from `FUN_00402e90`.",
    ),
    0xA878F0: (
        "Physics/Havok",
        "Havok/physics helper taking two object/vector parameters and two extra args; calls `FUN_00402e90`, `FUN_00525e90`, `FUN_00751f00`.",
    ),
    0xA87FC0: (
        "Physics/Havok",
        "Havok physics-system initializer: stores itself in the global exposed by `FUN_00402e90`, installs vtable `PTR_FUN_00c533c8`, logs `Info,Havok| Havok initialized.`, and initializes subsystems.",
    ),
    0xA8BE80: (
        "Resources/IO",
        "XML document loader/parser: takes a filename (or string object) and returns a parsed-document pointer; callers pass `Ads.xml`, `levels/level_menu.xml`, and other XML paths.",
    ),
    0xA93890: (
        "Engine service",
        "Debug/log output helper: formats `%s %s> %s\\n`, reads global `FUN_0042f840`, and writes a log. It has high EXE fan-in (213 internal callers) but one DLL caller.",
    ),
    0xA93A60: (
        "Physics/Havok",
        "Physics transform composition helper: takes two object/transform references and an output matrix, multiplies with `D3DXMatrixMultiply`, updates refcounts, and calls virtual methods.",
    ),
    0xAA86F0: (
        "Physics/Havok",
        "Havok/physics runtime update: calls `FUN_004041b0`, `FUN_005057b0`, `FUN_0059a310`, `FUN_0059a3a0`, `FUN_00a86cc0`.",
    ),
    0xAA9710: (
        "Physics/Havok",
        "Wheel/physics component constructor path: calls base constructor `FUN_00a849e0`, installs vtable `PTR_FUN_00c52e50`, and copies tuning constants. Caller is wheel XML loader code.",
    ),
    0xAA9FC0: (
        "Physics/Havok",
        "Wheel/physics object loader: parses `default`/`full` quality fields and floats; calls `FUN_00595340`, `FUN_005953e0`, `FUN_00595fe0`, `FUN_005965f0`, `FUN_00597800`, `FUN_006c2d30`, `FUN_00760bf0`, `FUN_00761ef0`, `FUN_00767980`.",
    ),
    0xAB6EA0: (
        "Physics/Havok",
        "Physics query/transform helper taking `int*` and two `float*` vectors and returning uint; calls `FUN_00404520`, `FUN_0040f970`, `FUN_004d29e0`, `FUN_00ade450`, `FUN_00ae2fc0`.",
    ),
    0xAB7DB0: (
        "Physics/Havok",
        "Winch-rope entity/effect constructor: references `env/rope_winch__d_a.tga` and calls rope/physics helpers `FUN_00ba6120`, `FUN_00ba68b0`, `FUN_00a76910`.",
    ),
    0xAB8C20: (
        "Physics/Havok",
        "Physics helper taking one object pointer; calls `FUN_0043f550` and `FUN_004fcfa0`.",
    ),
    0xABB950: (
        "Physics/Havok",
        "Physics/math helper with six arguments (four pointers/vectors, int, value); calls `FUN_004c3210`, `FUN_004c3230`, `FUN_004fd870`, `FUN_004fda40`, `FUN_004fdab0`, `FUN_004fe840`, `FUN_008bac20`, `FUN_00ab8eb0`, `FUN_00abacb0`, `FUN_00abafa0`.",
    ),
    0xACFA60: (
        "Rendering",
        "Terrain/map setup: references `SpinTires/Terrain`, `SpinTires/Plants`, external map/heightmap/water/mud modes and texture globals (`g_fUseExternMap`, `g_fExternWaterMapMode`, etc.).",
    ),
    0xAD48D0: (
        "Engine service",
        "Data/config helper taking one object pointer; calls `FUN_004d7760`, `FUN_004d78f0`, `FUN_004d7a40`, `FUN_004d8520`, `FUN_00a39070`, `FUN_00a7c210`, `FUN_00a7f860`, `FUN_00ad25c0`, `FUN_00ad31c0`.",
    ),
    0xAD4F70: (
        "Engine service",
        "Data/config helper taking two arguments; calls `FUN_0044af60`, `FUN_004b1cf0`, and a family of formatting/vector helpers (`FUN_004d72e0..FUN_004d8220`).",
    ),
    0xAD51C0: (
        "Engine service",
        "Configuration/value loader returning float: parses strings, booleans, floats and vectors (`true`, `false`, `%f`, `(%f; %f; %f)`) and calls the `FUN_004d7xxx` helper family.",
    ),
    0xADA410: (
        "Engine service",
        "Eight-argument engine update helper; calls `FUN_00404520`, `FUN_004068e0`, `FUN_0044b3a0`, `FUN_0044d100`, `FUN_0044d180`, `FUN_00487300`, and `FUN_004c6690..FUN_004cce40`.",
    ),
    0xADE9B0: (
        "Physics/Havok",
        "Vehicle/physics helper taking object pointer, output struct and float; calls `FUN_00403500`, `FUN_004041b0`, `FUN_008bac20`, `FUN_00add630`, `FUN_00addd40`, `FUN_00ae0d30`.",
    ),
    0xAE3470: (
        "Engine service",
        "Four-argument subsystem helper; calls `FUN_004c1470`, `FUN_004c1560`, `FUN_004c1650`, `FUN_004c2dd0`, `FUN_0043caa0`, `FUN_0043cbd0`, `FUN_0043ee90`, `FUN_0043efa0`, `FUN_00447640`, `FUN_00a66a00`, `FUN_00a67620`, `FUN_00ae0cb0`.",
    ),
    0xAE6890: (
        "Physics/Havok",
        "Vehicle/physics helper taking object and value; calls `FUN_00761a40`, `FUN_00a833b0`, `FUN_00ad2c90`.",
    ),
    0xAE7300: (
        "Physics/Havok",
        "Physics/gameplay helper taking uint; calls `FUN_004b13b0`, `FUN_00ad2c90`, `FUN_00ae56b0`, `FUN_00ae5dd0`.",
    ),
    0xAE9C30: (
        "Engine service",
        "Object/component initializer taking one pointer; calls many `FUN_0040bxxx`, `FUN_0040fxxx`, `FUN_0043d780`, `FUN_0044af60`, and `FUN_004b0c70..FUN_004b16d0` helpers.",
    ),
    0xAEAF30: (
        "Physics/Havok",
        "Vehicle/physics attachment/update helper; calls `FUN_0075e920`, `FUN_00761ca0`, `FUN_00a7f2a0`, `FUN_00a83c40`, `FUN_00aa86f0`, and body setup helpers.",
    ),
    0xAEBAF0: (
        "Resources/IO",
        "Truck template/model loader: reads `classes/trucks/` XML and references wheel skid/spin/steer/water effects (`env/wheel_skid`, `env/wheel_spining`, `env/wheel_steer`, `env/wheel_water`).",
    ),
    0xAEEBA0: (
        "Physics/Havok",
        "Vehicle/Havok component setup helper: calls `FUN_00751380`, `FUN_00751390`, `FUN_00751830`, `FUN_00756f90`, `FUN_00757060`, `FUN_0075e920`, `FUN_00a7e9b0`, `FUN_00a7ea40`, `FUN_00aabb50`, `FUN_00ae7460`.",
    ),
    0xAEEE00: (
        "Physics/Havok",
        "Vehicle/Havok component update/teardown helper: calls `FUN_00756f90`, `FUN_00a7e9b0`, `FUN_00ae6890`, `FUN_00ae7460`, `FUN_00ae9b90`, `FUN_00aeeba0`; DLL callers handle rescue/winch/trailer events.",
    ),
    0xAEF450: (
        "Engine service",
        "Resource/global-list operation taking a string object; calls singleton `FUN_00ae5c40`, `FUN_00ae5ca0`, `FUN_00ae5dd0`, resource helpers and `FUN_00a7e9b0`.",
    ),
    0xB13470: (
        "Engine service",
        "Two-object helper: calls `FUN_0040c4f0`, `FUN_00431570`, `FUN_00483150`, `FUN_004836c0`, `FUN_0051a860`, `FUN_00a84440`, `FUN_00b0e7a0`.",
    ),
    0xB1DF20: (
        "Engine service",
        "Single-byte mode/initialization helper: calls engine globals `FUN_004068e0`, `FUN_00414bf0`, `FUN_00414c00`, `FUN_00433120`, `FUN_0043f530`, and resource/object helpers.",
    ),
    0xB42180: (
        "Engine service",
        "Object constructor taking an out-pointer: stores the constructed object in the global from `FUN_00402e90` and calls `FUN_0044e4b0`, `FUN_0044f430`.",
    ),
    0xB43C00: (
        "Physics/Havok",
        "Physics/rendering helper taking two temporary vectors; calls `FUN_004041b0`, `FUN_0044e790`, `FUN_0044e8c0`, `FUN_0044f1b0`, `FUN_00754ba0`, `FUN_0075e660`, `FUN_0075e920`, `FUN_00761ca0`, `FUN_00767980`.",
    ),
    0xB43FE0: (
        "Physics/Havok",
        "Physics/vehicle helper with three args; calls `FUN_00a6f320`, `FUN_00a7f5e0`, `FUN_00a83850`, `FUN_00a86df0`, `FUN_00a86e90`, `FUN_005953e0`, `FUN_0075e8b0`, `FUN_00767980`.",
    ),
    0xB45AD0: (
        "Physics/Havok",
        "Small physics/gameplay helper; calls `FUN_0044f430`, `FUN_00b41700`, `FUN_00b44d20`.",
    ),
    0xB4C2F0: (
        "Engine service",
        "Query/update helper taking a local struct and flag; calls global accessor `FUN_00414c00`, `FUN_0043e730`, `FUN_008bac20`, `FUN_00af4870`.",
    ),
    0xB560A0: (
        "Engine service",
        "Three-argument helper; calls `FUN_0043bb80` and `FUN_00440210`.",
    ),
    0xB7B8C0: (
        "Engine service",
        "Wide-string helper taking `wchar_t*`, byte and value; calls `FUN_00402c30`, `FUN_00412680`.",
    ),
    0xB9C840: (
        "Engine service",
        "Object teardown/destructor path: calls `FUN_00402930`, `FUN_00402c30`, `FUN_00402e90`, `FUN_005953e0`, `FUN_00757060`, `FUN_00ad7bd0`.",
    ),
    0xB9EDA0: (
        "Engine service",
        "Object/component constructor path taking an out-pointer and two args; calls `FUN_00401680`, `FUN_004028e0`, `FUN_00402930`, `FUN_00402c30`, `FUN_00402e90`, `FUN_004ad770`, `FUN_00754ba0`, `FUN_00b9bd60`, `FUN_00b9d1f0`.",
    ),
    0xBA2F50: (
        "Physics/Havok",
        "Four-argument physics/gameplay helper; calls `FUN_00451060`, `FUN_00501300`, `FUN_00a91410`, `FUN_00a92620`, `FUN_00ba5e10`.",
    ),
    0xBA76A0: (
        "Rendering",
        "Particle-system helper: caller logs `System,Particles| Cant read updates`; calls `FUN_00403fb0`, `FUN_004041b0`, `FUN_00404460`, `FUN_00404520`, `FUN_004fa1c0`, `FUN_004fbd70`, `FUN_004fbe30`, `FUN_00a5d440`, `FUN_00a5dd50`, `FUN_00a5ded0`, `FUN_00ba75d0`.",
    ),
    0xBB1F90: (
        "Rendering",
        "Four-argument rendering/geometry helper; calls `FUN_0043f520`, `FUN_004c3210`, `FUN_004c3230`, `FUN_004f9f60`, `FUN_004fa4b0`, `FUN_004fa520`, `FUN_004fa5b0`, `FUN_00593dba`, `FUN_00bb14a0`.",
    ),
    0xBB39A0: (
        "Rendering",
        "Terrain/visual update helper taking object and float vector; calls `FUN_004d14b0..FUN_004d1800`, `FUN_008bac20`, `FUN_00a5d4d0`, `FUN_00a5ded0`, `FUN_00a66a00`, `FUN_00a67620`, `FUN_00bb07b0`, `FUN_00bb0900`.",
    ),
    0xBB5470: (
        "Rendering",
        "Rendering/geometry helper taking a pointer; calls `FUN_0043f320`, `FUN_0043f580`, `FUN_004d1460`, `FUN_004d1ea0`, `FUN_00bb3690`.",
    ),
    0xBB6080: (
        "Rendering",
        "Three-argument rendering/geometry helper called in loops; calls `FUN_004d1f30`, `FUN_004d2010`, `FUN_00593dba`, `FUN_00a836d0`, `FUN_00bb5820`.",
    ),
    0xBB65D0: (
        "Rendering",
        "Constructor-style rendering/geometry helper taking out-pointer, input pointer and byte; calls `FUN_004d0370`, `FUN_004d0e20`, `FUN_004d0f40`, `FUN_004d0fe0`.",
    ),
    0xBBD200: (
        "Resources/IO",
        "Terrain block deserializer: decodes 0x58-byte blocks and logs `Terrain| Cant deserialize block`.",
    ),
    # --- Physics/Havok helpers (lower addresses) --------------------------------
    0x7516E0: (
        "Physics/Havok",
        "Havok/physics object helper: calls refcount `FUN_00595340` and transform/action helpers `FUN_007512c0`, `FUN_007512e0`, `FUN_00751360`, `FUN_00758ae0`, `FUN_0075e800`, `FUN_00786690`, `FUN_00789ea0`, `FUN_0078b650`, `FUN_0078cc20`, `FUN_008c58f0`.",
    ),
    0x751830: (
        "Physics/Havok",
        "Havok/physics helper with output byte: calls refcount release `FUN_005953e0`, physics helpers `FUN_007512c0`, `FUN_007512e0`, `FUN_00751360`, `FUN_00786730`, `FUN_00789f50`, `FUN_0078b760`, `FUN_0078cf00`, `FUN_006b3020`.",
    ),
    0x754BA0: (
        "Physics/Havok",
        "Havok/physics object helper: calls `FUN_00595340`, `FUN_007512c0`, `FUN_007512e0`, `FUN_00751360`, `FUN_00786550`, `FUN_0078c6d0`, `FUN_008c8060`.",
    ),
    0x755FC0: (
        "Physics/Havok",
        "Havok collision penetration query (`LthkpWorld::getPenetrations`; `Stbroadphase`, `Stnarrowphase`): computes sweep distance, runs broadphase/narrowphase virtual calls and dispatches a hit callback.",
    ),
    0x756E30: (
        "Physics/Havok",
        "Havok/physics helper: calls `FUN_007512c0`, `FUN_00751360`, `FUN_00754ba0`, `FUN_00768030`, `FUN_0078acb0`.",
    ),
    0x756F90: (
        "Physics/Havok",
        "Havok/physics helper with output byte: calls refcount/protocol helpers `FUN_00595340`, `FUN_005953e0`, `FUN_007512c0`, `FUN_007512e0`, `FUN_00751360`, `FUN_00754d40`, `FUN_00767df0`, `FUN_0078ad40`.",
    ),
    0x757060: (
        "Physics/Havok",
        "Small Havok helper: calls `FUN_00751360` and `FUN_00754d40`.",
    ),
    0x75E920: (
        "Physics/Havok",
        "Havok/physics helper: calls `FUN_00758ae0` and `FUN_0078c660`; often paired with `FUN_00757060`/`FUN_00aeeba0` by DLL callers.",
    ),
    0x761CA0: (
        "Physics/Havok",
        "Havok/physics helper: calls `FUN_00761b10`; takes one argument.",
    ),
    0x762D00: (
        "Physics/Havok",
        "Transform interpolation wrapper: forwards to `FUN_008c8220` (RVA `0x4c8220`), which interpolates vectors between matrices, normalizes via `FUN_0059b8b0`, and writes an output transform.",
    ),
    0x767570: (
        "Engine service",
        "Runtime object helper with five arguments; calls `FUN_005a31b0` and `FUN_007a7110`.",
    ),
    0x767D90: (
        "Engine service",
        "Predicate/query wrapper: calls `FUN_007a79e0(arg, 0x1e)` and writes `result == 0` as a bool to the output pointer.",
    ),
    0x767F80: (
        "Engine service",
        "Boolean selector. Disassembly at 0x767f80 dispatches to 0x767f60 for nonzero, 0x767f70 for zero; each passes this and this+8's pointer to a different helper.",
    ),
    0x768B10: (
        "Physics/Havok",
        "Refcounted physics object initializer: calls `FUN_005952c0`, `FUN_00595310`, `FUN_00595340`, `FUN_00595920`.",
    ),
    0x76B0C0: (
        "Engine service",
        "Single-argument helper taking a bit-mixed uint (call site combines bits of a float product); no indexed callees.",
    ),
    # --- Havok generic-constraint command writer --------------------------------
    0x77C7B0: (
        "Serialization",
        "Havok `hkpGenericConstraintData` initializer: installs vtable `PTR_FUN_00c0533c` (RTTI type `hkpGenericConstraintData`), clears fields and calls `FUN_00783ad0`.",
    ),
    0x77D790: (
        "Serialization",
        "Generic-constraint command-buffer context initializer: calls `FUN_0077bcb0`, stores the parent pointer and zeroes flags/counts.",
    ),
    0x77DCA0: (
        "Serialization",
        "Appends a zero entry to the Havok constraint command buffer (`buffer[+0x1c]`).",
    ),
    0x77DE80: (
        "Serialization",
        "Appends constraint command opcode `5` plus selector and 4-float payload to the Havok command buffer; marks per-slot flags.",
    ),
    0x77DF60: (
        "Serialization",
        "Appends constraint command opcode `8` plus 4-float payload to the Havok command buffer.",
    ),
    0x77E090: (
        "Serialization",
        "Appends constraint command opcode `9` plus 4-float payload to the Havok command buffer.",
    ),
    0x77E1C0: (
        "Serialization",
        "Appends constraint command opcode `1` plus 4-float payload to the Havok command buffer.",
    ),
    0x77E260: (
        "Serialization",
        "Appends constraint command opcode `2` plus 4-float payload to the Havok command buffer.",
    ),
    0x77E7F0: (
        "Serialization",
        "Appends constraint command opcode `0xe` plus byte selector and scalar (read from object `+0x38`) to the Havok command buffer.",
    ),
    0x77E930: (
        "Serialization",
        "Appends constraint command opcode `0xf` plus byte selector and scalar (read from object `+0x38`) to the Havok command buffer.",
    ),
    0x77EA70: (
        "Serialization",
        "Appends constraint command opcode `0x14` plus byte selector and float payload to the Havok command buffer.",
    ),
}


@dataclass(frozen=True)
class IndexRow:
    module: str
    rva: int
    va: int
    name: str
    size_text: str
    status: str
    callees: tuple[int, ...]


@dataclass(frozen=True)
class CallSite:
    caller_rva: int
    caller_name: str
    line: int
    expression: str
    offset: int


def load_index(module: str, root: Path) -> tuple[list[IndexRow], dict[int, IndexRow], dict[int, IndexRow]]:
    path = root / "analysis" / module / "functions.tsv"
    if not path.is_file():
        raise SystemExit(f"missing index: {path}")
    rows: list[IndexRow] = []
    by_rva: dict[int, IndexRow] = {}
    by_va: dict[int, IndexRow] = {}
    with path.open("r", encoding="utf-8", newline="") as fh:
        reader = csv.DictReader(fh, delimiter="\t")
        required = {"rva", "address", "name", "bytes", "status", "callees"}
        if not reader.fieldnames or not required.issubset(reader.fieldnames):
            raise SystemExit(f"unexpected columns in {path}: {reader.fieldnames}")
        for raw in reader:
            rva = int(raw["rva"].strip(), 16)
            va = int(raw["address"].strip(), 16)
            callees = tuple(int(x, 16) for x in raw["callees"].strip().split(",") if x.strip())
            row = IndexRow(
                module=module,
                rva=rva,
                va=va,
                name=raw["name"].strip(),
                size_text=raw["bytes"].strip(),
                status=raw["status"].strip(),
                callees=callees,
            )
            rows.append(row)
            by_rva[rva] = row
            by_va[va] = row
    return rows, by_rva, by_va


def extract_call_expression(text: str, start: int, args_open: int, limit: int = 320) -> str:
    """Return the full call expression from ``start`` through its argument list."""
    depth = 0
    quote: str | None = None
    escaped = False
    end = None
    for idx in range(args_open, min(len(text), args_open + 1200)):
        ch = text[idx]
        if quote is not None:
            if escaped:
                escaped = False
            elif ch == "\\":
                escaped = True
            elif ch == quote:
                quote = None
            continue
        if ch in ("'", '"'):
            quote = ch
        elif ch == "(":
            depth += 1
        elif ch == ")":
            depth -= 1
            if depth == 0:
                end = idx + 1
                break
    if end is None:
        line_end = text.find("\n", args_open)
        end = len(text) if line_end < 0 else line_end
    expr = re.sub(r"\s+", " ", text[start:end]).strip()
    if len(expr) > limit:
        expr = expr[: limit - 3] + "..."
    return expr


def scan_dll_calls(root: Path, dll_by_rva: dict[int, IndexRow]) -> dict[int, list[CallSite]]:
    pseudo_dir = root / "analysis" / DLL_MODULE / "pseudocode"
    if not pseudo_dir.is_dir():
        raise SystemExit(f"missing pseudocode directory: {pseudo_dir}")
    targets: dict[int, list[CallSite]] = defaultdict(list)
    files = sorted(pseudo_dir.glob("*.c"), key=lambda p: int(p.stem, 16))
    for path in files:
        try:
            caller_rva = int(path.stem, 16)
        except ValueError:
            continue
        text = path.read_text(encoding="utf-8", errors="replace")
        row = dll_by_rva.get(caller_rva)
        caller_name = row.name if row else f"FUN_{0x10000000 + caller_rva:08x}"
        for match in CALL_RE.finditer(text):
            target_va = int(match.group(1), 16)
            line = text.count("\n", 0, match.start()) + 1
            expr = extract_call_expression(text, match.start(), match.end() - 1)
            targets[target_va].append(
                CallSite(
                    caller_rva=caller_rva,
                    caller_name=caller_name,
                    line=line,
                    expression=expr,
                    offset=match.start(),
                )
            )
    for sites in targets.values():
        sites.sort(key=lambda s: (s.caller_rva, s.offset))
    return dict(targets)


def clean_cell(value: object) -> str:
    return re.sub(r"[\t\r\n]+", " ", str(value)).strip()


def extract_signature(pseudocode: str, fallback: str) -> str:
    if not pseudocode:
        return fallback
    lines: list[str] = []
    for raw in pseudocode.splitlines():
        line = raw.strip()
        if not line or line.startswith("/*") or line.startswith("*") or line.startswith("//"):
            continue
        lines.append(line)
        if "{" in line:
            break
        if len(lines) >= 8:
            break
    sig = " ".join(lines)
    sig = sig.split("{", 1)[0].strip()
    sig = re.sub(r"\s+", " ", sig)
    return sig[:260] if sig else fallback


def extract_strings(pseudocode: str, limit: int = 8) -> list[str]:
    result: list[str] = []
    for match in STRING_RE.finditer(pseudocode):
        value = match.group(1)
        if len(value) < 2 or value in result:
            continue
        result.append(value)
        if len(result) >= limit:
            break
    return result


def select_examples(sites: list[CallSite], limit: int = 3) -> list[CallSite]:
    """Pick the first site, then prefer one site per new DLL caller."""
    if not sites:
        return []
    selected = [sites[0]]
    seen_callers = {sites[0].caller_rva}
    for site in sites[1:]:
        if site.caller_rva not in seen_callers:
            selected.append(site)
            seen_callers.add(site.caller_rva)
            if len(selected) >= limit:
                break
    if len(selected) < limit:
        for site in sites[1:]:
            if site not in selected:
                selected.append(site)
                if len(selected) >= limit:
                    break
    return selected


def format_example(site: CallSite) -> str:
    return f"{site.caller_rva:08x}:{site.line} => {site.expression}"


def build_inventory(root: Path) -> tuple[list[dict[str, str]], dict[str, object]]:
    dll_rows, dll_by_rva, _ = load_index(DLL_MODULE, root)
    exe_rows, exe_by_rva, exe_by_va = load_index(EXE_MODULE, root)
    exe_base_values = {row.va - row.rva for row in exe_rows}
    dll_base_values = {row.va - row.rva for row in dll_rows}
    if len(exe_base_values) != 1 or len(dll_base_values) != 1:
        raise SystemExit("index image bases are inconsistent")
    exe_base = next(iter(exe_base_values))
    dll_base = next(iter(dll_base_values))

    exe_reverse: dict[int, set[int]] = defaultdict(set)
    for row in exe_rows:
        for callee_rva in row.callees:
            exe_reverse[callee_rva].add(row.rva)

    targets = scan_dll_calls(root, dll_by_rva)
    records: list[dict[str, str]] = []

    for target_va in sorted(targets):
        sites = targets[target_va]
        target_rva = target_va - exe_base
        target = exe_by_va.get(target_va)
        caller_rvas = sorted({site.caller_rva for site in sites})
        caller_labels = []
        for caller_rva in caller_rvas:
            row = dll_by_rva.get(caller_rva)
            name = row.name if row else f"FUN_{dll_base + caller_rva:08x}"
            caller_labels.append(f"{caller_rva:08x} {name}")

        if target:
            resolution = "indexed_function" if target.status == "ok" else f"indexed_{target.status}"
            symbol = target.name
            size_text = target.size_text
            pseudo_path = root / "analysis" / EXE_MODULE / "pseudocode" / f"{target.rva:08x}.c"
            pseudocode = pseudo_path.read_text(encoding="utf-8", errors="replace") if pseudo_path.is_file() else ""
            signature = extract_signature(pseudocode, f"{symbol} (pseudocode unavailable)")
            strings = extract_strings(pseudocode)
            callee_names = []
            for callee_rva in target.callees:
                callee_row = exe_by_rva.get(callee_rva)
                callee_names.append(callee_row.name if callee_row else f"FUN_{exe_base + callee_rva:08x}")
            callee_text = "; ".join(callee_names)
            internal_callers = len(exe_reverse.get(target.rva, set()))
        else:
            resolution = "missing_from_functions_tsv"
            symbol = f"UNINDEXED_{target_va:08x}"
            size_text = ""
            signature = "No function row/pseudocode in analysis/SpinTires.exe/functions.tsv"
            strings = []
            callee_text = ""
            internal_callers = 0

        category, summary = INTERFACES.get(
            target_va,
            (
                "Engine service",
                "No curated description yet; inspect target signature, strings and callees.",
            ),
        )
        examples = select_examples(sites)
        row = {
            "exe_va": f"0x{target_va:08x}",
            "exe_rva": f"{target_rva:08x}",
            "exe_symbol": symbol,
            "resolution": resolution,
            "target_bytes": size_text,
            "dll_call_sites": str(len(sites)),
            "dll_caller_count": str(len(caller_rvas)),
            "dll_callers": "; ".join(caller_labels),
            "exe_internal_caller_count": str(internal_callers),
            "category": category,
            "interface_summary": summary,
            "example_sites": " || ".join(format_example(site) for site in examples),
            "target_signature": signature,
            "target_strings": " | ".join(strings),
            "target_callees": callee_text,
        }
        records.append({key: clean_cell(value) for key, value in row.items()})

    missing_roles = sorted(set(targets) - set(INTERFACES))
    metadata: dict[str, object] = {
        "targets": targets,
        "records": records,
        "dll_rows": dll_rows,
        "exe_rows": exe_rows,
        "dll_base": dll_base,
        "exe_base": exe_base,
        "missing_roles": missing_roles,
        "total_sites": sum(len(v) for v in targets.values()),
        "distinct_callers": len({site.caller_rva for sites in targets.values() for site in sites}),
    }
    return records, metadata


def render_tsv(records: list[dict[str, str]]) -> str:
    lines = ["\t".join(TSV_COLUMNS)]
    for record in records:
        lines.append("\t".join(clean_cell(record.get(column, "")) for column in TSV_COLUMNS))
    return "\n".join(lines) + "\n"


def md_escape(text: str) -> str:
    return str(text).replace("|", "\\|").replace("\n", " ")


def compact_example(site: CallSite, limit: int = 120) -> str:
    expr = site.expression
    if len(expr) > limit:
        expr = expr[: limit - 3] + "..."
    return f"`{site.caller_rva:08x}:{site.line}` `{expr}`"


def render_doc(records: list[dict[str, str]], metadata: dict[str, object]) -> str:
    targets: dict[int, list[CallSite]] = metadata["targets"]  # type: ignore[assignment]
    dll_base = int(metadata["dll_base"])
    exe_base = int(metadata["exe_base"])
    total_sites = int(metadata["total_sites"])
    distinct_callers = int(metadata["distinct_callers"])
    by_va = {int(record["exe_va"], 16): record for record in records}
    indexed = sum(record["resolution"] == "indexed_function" for record in records)
    missing = sum(record["resolution"] == "missing_from_functions_tsv" for record in records)
    category_counts = Counter(record["category"] for record in records)
    site_category_counts: Counter[str] = Counter()
    for record in records:
        site_category_counts[record["category"]] += int(record["dll_call_sites"])

    out: list[str] = []
    add = out.append
    add("# Cross-module interface inventory: `Game.dll` -> `SpinTires.exe`")
    add("")
    add(
        "Static inventory of hardcoded absolute call references from `Spintires/Game.dll` "
        "into `Spintires/SpinTires.exe`. This is a host-interface map for the DLL's "
        "dependencies on the EXE; it does not cover EXE-to-DLL calls, imports, Steam "
        "authentication, DRM, or any runtime/patching behavior."
    )
    add("")
    add("## Evidence and method")
    add("")
    add(
        f"- **Sources:** `analysis/Game.dll/functions.tsv`, "
        f"`analysis/Game.dll/pseudocode/*.c`, `analysis/SpinTires.exe/functions.tsv`, "
        f"and `analysis/SpinTires.exe/pseudocode/*.c`; `analysis/SpinTires.exe/rtti.json` "
        f"corroborates the Havok constraint vtable/type name."
    )
    add(
        f"- **Images:** `Game.dll` image base `{dll_base:#010x}`; `SpinTires.exe` image base "
        f"`{exe_base:#010x}` (derived from the TSV `address - rva` columns)."
    )
    add(
        "- **Reference shape:** Ghidra prints DLL-to-EXE calls as "
        "`(*(code *)0x004xxxxx)(...)`; the EXE virtual address maps to "
        "`exe_rva = exe_va - 0x00400000`."
    )
    add(
        "- **Why `functions.tsv` alone is insufficient:** the `callees` column for `Game.dll` "
        "contains only intra-DLL RVAs. Every cross-module target below is an absolute code "
        "pointer in pseudocode, so the tool scans pseudocode and joins it to the EXE index."
    )
    add(
        f"- **Coverage:** {len(records)} distinct EXE targets, {total_sites} call expressions, "
        f"{distinct_callers} distinct DLL caller routines; {indexed} targets resolve to indexed "
        f"EXE functions; missing from `functions.tsv`: {missing}."
    )
    add(
        "- **Non-goals / limits:** no code was executed; no image was patched. Counts are "
        "static pseudocode call-expression counts. Signatures and argument shapes are "
        "Ghidra's decompiler output and may hide `thiscall`/register arguments or wrapper layers."
    )
    add("")
    add("Reproduce both generated artifacts:")
    add("")
    add("```bash")
    add("python3 tools/game_interface.py")
    add("```")
    add("")
    add("## Reference shape example")
    add("")
    add("```c")
    add("// Game.dll pseudocode 00001330.c:200")
    add("iVar4 = (*(code *)0xa45100)();")
    add("piVar5 = *(int **)(iVar4 + 4);   // engine singleton subobject")
    add("// ... vtable dispatch through *piVar5 at +0xb4 ...")
    add("```")
    add("")
    add("The same pattern appears with arguments:")
    add("")
    add("```c")
    add('// Game.dll pseudocode 00002010.c:21')
    add('(*(code *)0xaf7cb0)("game/achievement", &DAT_101219f8, 0, 1);')
    add("// Game.dll pseudocode 000121b0.c:39")
    add('piVar3 = (int *)(*(code *)0xa8be80)("Ads.xml", 0, 0);')
    add("```")
    add("")
    add("## Highest-traffic interfaces")
    add("")
    add("Sorted by number of `Game.dll` call expressions (ties by target VA).")
    add("")
    add("| EXE VA | RVA | Symbol | Sites | DLL callers | EXE callers | Category | Interface |")
    add("|---|---|---|---:|---:|---:|---|---|")
    top = sorted(
        records,
        key=lambda r: (-int(r["dll_call_sites"]), int(r["exe_va"], 16)),
    )[:16]
    for record in top:
        add(
            "| `{}` | `{}` | `{}` | {} | {} | {} | {} | {} |".format(
                record["exe_va"],
                record["exe_rva"],
                record["exe_symbol"],
                record["dll_call_sites"],
                record["dll_caller_count"],
                record["exe_internal_caller_count"],
                md_escape(record["category"]),
                md_escape(record["interface_summary"]),
            )
        )
    add("")
    add("## Examples by service area")
    add("")
    featured_groups: list[tuple[str, list[int], str]] = [
        (
            "Engine globals and object roots",
            [0xA45100, 0x40FD90, 0x4136D0, 0x4068E0, 0xAE5C40, 0xA92BC0],
            "Low-cost getters expose EXE-owned globals and lazily constructed singletons. "
            "`0xa45100` is by far the dominant boundary (298 call expressions in 90 DLL "
            "routines). Several getters are thin wrappers returning `&DAT_...`; `0x40fd90` and "
            "`0x4100d0` dereference global pointers and subtract 4.",
        ),
        (
            "Reference counting and object lifetime",
            [0x595340, 0x5953E0],
            "`0x595340`/`0x5953e0` are intrusive AddRef/Release helpers operating on 16-bit "
            "reference counts and a virtual deleter. They are shared by physics objects, "
            "resource objects and gameplay components.",
        ),
        (
            "Audio, UI, save and gameplay flows",
            [0xAF7CB0, 0xA657A0, 0xAF9560, 0xB56C40, 0xB741F0, 0xB03BE0, 0xB0A660, 0xB5A230, 0xB852D0, 0xB91F80],
            "These targets carry the clearest gameplay semantics: positional event audio, "
            "sound-resource loading, localized dialog labels, user-save writing, rescue "
            "prompts, level load points, truck capacities, ambience and horn events.",
        ),
        (
            "XML, meshes, rendering and terrain",
            [0xA8BE80, 0xA79390, 0xA78A00, 0xACFA60, 0xAEBAF0, 0xA7C5A0, 0xBB1F90, 0xBBD200],
            "Resource and rendering boundaries consume filenames/paths (`Ads.xml`, "
            "`levels/level_menu.xml`, `classes/trucks/`, `MeshCache/`), shader keys and "
            "terrain globals. Their strings make them useful host-service anchors even when "
            "the decompiled signature is noisy.",
        ),
        (
            "Physics/Havok helpers",
            [0x755FC0, 0x762D00, 0xA87FC0, 0xA7FDE0, 0xA81C70, 0xA82EF0, 0xAA9710, 0xAA9FC0, 0xAB7DB0],
            "Havok-facing wrappers cover penetration queries, transform interpolation, "
            "physics-system initialization, rigid-body/constraint XML loading, wheel setup, "
            "and winch-rope objects. `0x755fc0` is explicitly named by its embedded trace "
            "strings (`LthkpWorld::getPenetrations`, `Stbroadphase`, `Stnarrowphase`).",
        ),
        (
            "Havok generic-constraint command writer",
            [0x77C7B0, 0x77D790, 0x77DCA0, 0x77DE80, 0x77DF60, 0x77E090, 0x77E1C0, 0x77E260, 0x77E7F0, 0x77E930, 0x77EA70],
            "These eleven targets implement the Havok generic-constraint command-writer family. "
            "`0x77c7b0` initializes the object and installs the vtable matched by "
            "`analysis/SpinTires.exe/rtti.json` to `hkpGenericConstraintData`; `0x77d790` sets up "
            "the command-buffer context; `0x77de80..0x77ea70` append opcodes 1, 2, 5, 8, 9, "
            "0xe, 0xf and 0x14 with selector/float payloads.",
        ),
    ]

    for title, vas, prose in featured_groups:
        add(f"### {title}")
        add("")
        add(prose)
        add("")
        add("| EXE VA | Sites | Example call site | Target role |")
        add("|---|---:|---|---|")
        for va in vas:
            record = by_va.get(va)
            if not record:
                continue
            sites = targets.get(va, [])
            example = compact_example(sites[0], 105) if sites else "n/a"
            add(
                f"| `{record['exe_va']}` | {record['dll_call_sites']} | {md_escape(example)} | "
                f"{md_escape(record['interface_summary'])} |"
            )
        add("")

    add("## Low-frequency and one-off references")
    add("")
    one_off = [r for r in records if int(r["dll_call_sites"]) == 1]
    low = [r for r in records if 2 <= int(r["dll_call_sites"]) <= 4]
    add(
        f"{len(one_off)} targets have exactly one DLL call expression and {len(low)} targets "
        "have 2-4 expressions. Most are narrow helpers (constructors, wrappers or subsystem "
        "updates) whose role is recorded in `analysis/interfaces.tsv` with target signature, "
        "callees and example site. Selected notables:"
    )
    add("")
    for va in (0x4887E0, 0x4A6540, 0x4C3770, 0x514F00, 0x6B0800, 0xAD51C0, 0xAFDDB0, 0xAFC9E0, 0xB83880, 0xACFA60):
        record = by_va.get(va)
        if not record:
            continue
        site_word = "site" if record["dll_call_sites"] == "1" else "sites"
        add(f"- **`{record['exe_va']}` `{record['exe_symbol']}`** ({record['dll_call_sites']} {site_word}): {record['interface_summary']}")
    add("")

    add("## Unresolved EXE target")
    add("")
    missing_records = [r for r in records if r["resolution"] == "missing_from_functions_tsv"]
    if missing_records:
        for record in missing_records:
            add(
                f"- **`{record['exe_va']}`** (RVA `{record['exe_rva']}`) has no row in "
                f"`analysis/SpinTires.exe/functions.tsv`, so there is no symbol, size, "
                f"signature or target pseudocode. It is still reached by "
                f"{record['dll_call_sites']} DLL call expressions from "
                f"{record['dll_caller_count']} caller routines: `{record['dll_callers']}`. "
                f"Examples: `{record['example_sites']}`."
            )
    else:
        add("- None; all observed targets resolve to indexed EXE functions.")
    add("")

    add("## Inventory summary by category")
    add("")
    add("| Category | Targets | DLL call expressions |")
    add("|---|---:|---:|")
    for category in CATEGORY_ORDER:
        if category_counts.get(category, 0):
            add(f"| {category} | {category_counts[category]} | {site_category_counts[category]} |")
    add("")

    add("## Complete target index")
    add("")
    add(
        "Full per-target details (caller lists, up to three call-site examples, target "
        "signature, notable strings and target callees) are in `analysis/interfaces.tsv`. "
        "The compact index below has one row per EXE target."
    )
    add("")
    add("| EXE VA | Symbol | Sites | DLL callers | Category | Role |")
    add("|---|---|---:|---:|---|---|")
    for record in sorted(records, key=lambda r: int(r["exe_va"], 16)):
        add(
            "| `{}` | `{}` | {} | {} | {} | {} |".format(
                record["exe_va"],
                record["exe_symbol"],
                record["dll_call_sites"],
                record["dll_caller_count"],
                md_escape(record["category"]),
                md_escape(record["interface_summary"]),
            )
        )
    add("")
    add("## `analysis/interfaces.tsv` columns")
    add("")
    add("- `exe_va`, `exe_rva`, `exe_symbol`, `resolution`, `target_bytes`: EXE target identity and index status.")
    add("- `dll_call_sites`, `dll_caller_count`, `dll_callers`: Game.dll reference counts and full caller list.")
    add("- `exe_internal_caller_count`: reverse-edge count within the EXE `functions.tsv` call graph.")
    add("- `category`, `interface_summary`: interface classification and evidence-grounded role.")
    add("- `example_sites`: up to three `caller_rva:line => call-expression` examples.")
    add("- `target_signature`, `target_strings`, `target_callees`: decompiled target evidence when available.")
    add("")
    return "\n".join(out) + "\n"


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--root", type=Path, default=ROOT, help="repository root (default: %(default)s)")
    parser.add_argument("--check", action="store_true", help="fail if generated files differ instead of writing")
    args = parser.parse_args(argv)

    root = args.root.resolve()
    records, metadata = build_inventory(root)
    tsv_text = render_tsv(records)
    doc_text = render_doc(records, metadata)

    tsv_path = root / "analysis" / "interfaces.tsv"
    doc_path = root / "docs" / "game-interface.md"

    if args.check:
        stale = []
        for path, expected in ((tsv_path, tsv_text), (doc_path, doc_text)):
            if not path.is_file() or path.read_text(encoding="utf-8") != expected:
                stale.append(str(path.relative_to(root)))
        if stale:
            print("stale generated files: " + ", ".join(stale), file=sys.stderr)
            return 1
        print("generated files are up to date")
        return 0

    tsv_path.parent.mkdir(parents=True, exist_ok=True)
    doc_path.parent.mkdir(parents=True, exist_ok=True)
    tsv_path.write_text(tsv_text, encoding="utf-8", newline="\n")
    doc_path.write_text(doc_text, encoding="utf-8", newline="\n")

    missing_roles = metadata["missing_roles"]
    print(
        f"wrote {tsv_path.relative_to(root)} ({len(records)} targets, "
        f"{metadata['total_sites']} call expressions, {metadata['distinct_callers']} DLL callers)"
    )
    print(f"wrote {doc_path.relative_to(root)}")
    if missing_roles:
        print(
            "warning: targets without curated descriptions: "
            + ", ".join(f"0x{va:08x}" for va in missing_roles),
            file=sys.stderr,
        )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
