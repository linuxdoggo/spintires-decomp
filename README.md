# Spintires native reconstruction

**Status: partial but playable reconstruction.** `analysis/` holds Ghidra/
REA decompiler output for both original modules; `src/` is a from-scratch
C++23 port that reads the supplied game files at runtime. Generated listings
are evidence, not compilable source. No original Windows module is loaded
into either build. This is not the completed original game: vehicle physics,
the Havok solver, menus and several gameplay systems are faithful where
recovered and explicitly provisional where noted below.

![Ural-4320 with crane, cistern and trailer_cart on Coast](build/linux/haul.png)

## Run

With no arguments the game opens the stage-selection menu (original menu
artwork, stage list, casual/hardcore fuel toggle). From this directory, with
the supplied `Spintires/` folder in place:

```sh
./build/linux/spin-native
./build/linux/spin-native --truck b131 --level coast --addon kraz_carriage --addon load_logs_short
./build/linux/spin-native --level proving            # KrAZ-255 fallback spawn
./build/linux/spin-native --level coast --spawn 2    # Ural-4320 + trailer_cart
./build/linux/spin-native --level coast --at fuel_station --map
```

On Windows put `SDL3.dll` next to the executable, then from PowerShell:

```powershell
.\build\windows\spin-native.exe --truck b131 --level proving
```

The last argument may be a different game directory containing
`User/MediaPaths.xml` and the archives. Both builds are x86-64; Linux needs
SDL3, a modern glibc and libstdc++.

**Controls:** WASD drive/steer, Space brake, mouse-drag orbit, wheel zoom,
Q front winch (Shift+Q rear), hold F to pull, T attach/detach trailer,
E service at stations (Shift+E fill tank), M map (click sets a waypoint;
right-click an available truck to switch), Tab/Shift+Tab switch truck while
stopped, R reset to spawn, F5 native checkpoint save, F9 load, Esc quit.

CLI: `--level`, `--spawn N`, `--truck`, repeated `--addon`, `--trailer`,
`--at <locator>`, `--map`, `--hardcore`, `--menu`, `--once`, `--verify`
(media/Lua/render checks, writes `native-frame.bmp`), `--verify-route`
(Coast gameplay fixture). Stages: `proving`, `coast`, `flood`, `hill`,
`plains`, `river`, `volcano`, `chernobyl`, `proving_chernobyl`, `aftermath`.

## Scope

Recovered and integrated:

- Media mounting (loose dirs + stored ZIPs, first mount wins), DDS decoding,
  multi-stream meshes with frame hierarchies and weighted skinning, material
  groups, collision geometry, glass/foliage/additive effects.
- STG parsing: truck spawns (with wheel sets, addons, trailers, lock flags),
  terrain heights and material blending, overlays, water grids, mud blocks
  with 128×128 tread/offset channels, scenery placement, locators.
- Truck XML inheritance, wheel sets, addon sockets/requirements/conflicts,
  mass, winch sockets, occlusion-map ground shadows, steering tuning
  (`SteerSpeed`, `BackSteerSpeed`, `SteerResponsiveness`, `SteeringAngle` /
  `SteeringAngleCasual`) with the recovered rate limit, responsiveness
  filter and auto-return shape.
- Trailer hitches: STG `szTrailer` matched by XML socket names; initial
  placement from the tractor/trailer pivot offsets (SpinTires.exe `00765af0`);
  planar follow constraint, detach rules, trailer mass and mud stamping.
- Missions: log pickup/delivery with per-objective 8-point clamping,
  garage points (target 4) consuming `GaragePoints` addons and whole
  trailers, initial garage unlock within 64 m of the active truck
  (`level_proving` creates its truck after that check), fuel stations,
  unlocked-garage repair/refuel, 20 m truck-proximity unlocking, per-truck
  fleet state and Tab/map switching.
- Recovered drivetrain torque windows, RPM/load smoothing and shift timing;
  fuel consumption; original Lua 5.1.4 scripts (neutral gear, engine fan,
  turbo) and SDL engine/winch/effect audio.
- Native F5/F9 checkpoints (own format in the SDL preference directory):
  fleet, cargo, fuel, damage, locks, objectives, garages, consumed
  addons/trailers and modified mud blocks, validated before commit.

Still provisional or missing: Havok-accurate suspension/contact physics and
dynamic obstacles, full articulated animation, cloaking/radiation gameplay,
complete advanced-action HUD prompts, networking/multiplayer, SteamLeaderboards,
original `.sts` save compatibility, and faithful Direct3D shaders (the CPU
rasterizer is an approximation). The `kirovets700` XML is absent from the
supplied archives, so its inactive slots are skipped.

## Rebuild

```sh
python3 tools/bootstrap.py     # pinned tools into .tools/ (once)
bash tools/build.sh linux
bash tools/build.sh windows
env -u LD_LIBRARY_PATH .tools/python/cmake/data/bin/ctest --test-dir build/linux --output-on-failure
env SDL_VIDEO_DRIVER=dummy SDL_AUDIO_DRIVER=dummy ./build/linux/spin-native --once --level coast
```

`--verify` on Linux and Windows produces byte-identical `native-frame.bmp`
(SHA-256 `6d0d8381…edb8` for the current proving-grounds frame).

## Explore the decompilation

```sh
python3 tools/find.py 'cornerHeights'
python3 tools/find.py --class-name 'combine::TRUCK'
python3 tools/find.py SpinTires.exe:006dd6e0
python3 tools/find.py Game.dll:000a9e70
```

See [analysis workflow](docs/analysis.md), [coverage and switch recovery](docs/analysis.md),
[formats](docs/formats.md), [spawn records](docs/spawn.md),
[trailer hitches](docs/hitch.md), [objectives](docs/objectives.md),
[garages](docs/garage.md), [unlocks](docs/unlocks.md),
[steering](docs/steering.md), [fuel](docs/fuel.md),
[drivetrain](docs/drivetrain.md), [terrain materials](docs/terrain-materials.md),
[mesh groups](docs/mesh-groups.md), [class inventory](docs/rtti.md) and
[module boundaries](docs/game-interface.md).
