# Spintires Decompilation

A matching C++ decompilation of the original 32-bit Windows release of **Spintires**, targeting the retail binaries `SpinTires.exe` and `Game.dll`.

The goal is to reconstruct clean, readable C++ source code — classes, data structures, control flow, and calling conventions — so that compiling it with the original compiler (**Visual Studio 2008 SP1 / MSVC 9.0 SP1**, `cl.exe 15.00.30729.01`) produces object code byte-for-byte identical to the retail binaries, function by function.

Matching bytes are the verification proof, not an end in themselves: reconstructed functions are written as idiomatic C++ with real ABIs and verified struct layouts (`DECOMP_OFFSET_ASSERT` / `DECOMP_SIZE_ASSERT`), without inline assembly, `__emit`, hardcoded machine-code blobs, or artificial compiler tricks. There is no separate from-scratch engine rewrite — decompiling the original game *is* the project.

## Target binaries

Spintires splits its runtime across two 32-bit x86 (`PE32`) modules compiled with MSVC 9.0 SP1:

- **`SpinTires.exe`** (base `0x00400000`) — the main executable and engine host, containing the core runtime, rendering/mesh systems, Havok physics, and host services.
- **`Game.dll`** (base `0x10000000`) — the gameplay and UI library, containing the Direct3D 9 / DXUT interface, menus and dialogs, vehicle and scene logic, and DirectInput / Steam integration, calling back into `SpinTires.exe`.

**No retail binaries or game assets are included in this repository.** You must supply your own copies of `Spintires/SpinTires.exe` and `Spintires/Game.dll`. The verification gate checks both files against the pinned retail SHA-256 hashes defined in [`tools/byte_gate.py`](tools/byte_gate.py).

## How verification works

Matching runs natively on Linux x86_64 without Wine:

1. **Extraction** — [`tools/decomp_extract.py`](tools/decomp_extract.py) slices target functions out of the retail PE binaries into 32-bit x86 COFF `.obj` files with reconstructed `DIR32`/`REL32` relocations.
2. **Compilation** — [`tools/decomp_build.py`](tools/decomp_build.py) compiles each unit in `decomp/units.d/*.json` with MSVC 9.0 SP1 (`cl.exe 15.00.30729.01`) running under `wibo`.
3. **Comparison** — `objdiff-cli` compares each compiled function against its retail counterpart instruction-by-instruction and relocation-by-relocation, writing the report to `decomp/build/report.json`.
4. **Gate** — [`tools/byte_gate.py`](tools/byte_gate.py) validates the retail binary hashes, confirms no matched function has regressed below [`decomp/gate_baseline.json`](decomp/gate_baseline.json), checks for duplicate virtual-address ownership, and prints current coverage directly from the build report.

Standard per-unit verification compiles without `/GL`+`/LTCG`; whole-program optimization flags are used only for isolated probing, never as part of the build or gate.

## Getting started

### Prerequisites

- Linux x86_64 and Python 3
- Your own retail `SpinTires.exe` and `Game.dll` placed under `Spintires/`
- Local analysis and matching tools under `.tools/`:
  - Run `python3 tools/bootstrap.py` to install the pinned analysis tools (`ghidra`, `jdk`, `node`, `llvm-mingw`).
  - Place MSVC 9.0 SP1 in `.tools/msvc9/` (or point `$MSVC9_DIR` at it) alongside `wibo` and `objdiff-cli` in `.tools/decomp/`. See [`decomp/README.md`](decomp/README.md) for toolchain details.

### Common commands

```sh
# Build all units and regenerate decomp/build/report.json
python3 tools/decomp_build.py

# Run the full verification gate (hashes, regression baseline, duplicate VAs, live coverage)
python3 tools/byte_gate.py

# Fast single-unit iteration and assembly diffing
python3 tools/decomp_build.py --unit game/dxut_control
python3 tools/decomp_build.py --unit game/dxut_control --diff-text game/dxut_control '?SetEnabled@CDXUTControl@@UAEX_N@Z'

# Launch the interactive objdiff visual diff GUI
.tools/decomp/objdiff -p decomp

# Inspect retail disassembly, class hierarchies, and unmatched leaf functions
python3 tools/decomp_inspect.py --module SpinTires.exe --func 0x00401000 --size 64
python3 tools/find.py --class-name 'combine::TRUCK'
python3 tools/find_abi_leaves.py --module Game.dll --range 0x10001000 0x100e7000
```

Progress is intentionally not hardcoded in this README — run `python3 tools/byte_gate.py` for live coverage numbers, or see [`PROJECT.md`](PROJECT.md) for detailed status and handoff notes.

## Repository layout

Tracked in git:

- [`decomp/`](decomp/) — reconstructed C++ sources (`src/{exe,game}/`), headers and layout assertions (`include/{exe,game}/`), per-unit build manifests (`units.d/*.json`), and regression baseline (`gate_baseline.json`).
- [`tools/`](tools/) — build driver, COFF extractor, byte gate, disassembly/RTTI/EH analyzers, and search utilities.
- [`docs/`](docs/) — reverse-engineering notes on file formats, engine/game boundaries, class hierarchies, gameplay systems, and compiler behavior.
- [`AGENTS.md`](AGENTS.md) — matching rules, coding standards, and workflow reference.
- [`PROJECT.md`](PROJECT.md) — pinned target metadata, compiler findings, idiom notes, and wave history.

Local and gitignored (user-supplied or generated):

- `Spintires/` — user-supplied retail binaries (`SpinTires.exe`, `Game.dll`).
- `.tools/` — locally installed MSVC 9.0 SP1, `wibo`, `objdiff`, `llvm-mingw`, and Ghidra.
- `analysis/` — offline Ghidra projects, function tables, pseudocode exports, MSVC RTTI/unwind indexes, and `functions.sqlite`.
- `decomp/build/` — compiled object files and `report.json`.

## Reverse-engineering documentation

Notes recovered from static analysis of the retail binaries live under `docs/`:

- **Architecture & analysis:** [analysis workflow](docs/analysis.md), [class & RTTI inventory](docs/rtti.md), [`Game.dll` → `SpinTires.exe` interface](docs/game-interface.md), [compiler & ABI wall taxonomy](docs/walls.md)
- **Formats & assets:** [binary/XML formats](docs/formats.md), [mesh groups](docs/mesh-groups.md), [save format](docs/save-format.md), [terrain materials](docs/terrain-materials.md)
- **Gameplay & vehicle systems:** [drivetrain](docs/drivetrain.md), [steering](docs/steering.md), [fuel](docs/fuel.md), [trailer hitches](docs/hitch.md), [spawn records](docs/spawn.md), [garages](docs/garage.md), [objectives](docs/objectives.md), [unlocks](docs/unlocks.md)

*Historical notes:* Several documents in `docs/` still reference an earlier, retired from-scratch C++23 `src/` port; those files no longer exist, though the recovered constants, struct layouts, and format specifications remain valid reference material for `decomp/`. The `kirovets700` XML is excluded from this build for licensing reasons (Saber Interactive) and may be supplied separately; its inactive slots are skipped when absent.

## License

The decompiled source code, build tooling, and documentation in this repository are released under the [MIT License](LICENSE). Original retail Spintires binaries and game assets are not distributed here and remain the property of their respective copyright holders.
