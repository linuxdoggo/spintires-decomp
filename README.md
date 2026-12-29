# Spintires byte-exact decompilation

**Goal:** reconstruct the original MSVC 9.0 SP1 source of `Spintires/SpinTires.exe`
(base `0x00400000`) and `Spintires/Game.dll` (base `0x10000000`) so `cl.exe
15.00.30729.01` with the original flags emits byte-identical object code,
function by function. `analysis/` holds Ghidra/REA decompiler output and RTTI
indexes for both retail modules; `decomp/` holds the reconstructed C++ source,
headers, unit manifests, and build reports. There is no separate from-scratch
playable port — decompilation is the project.

## Build and verify

```sh
python3 tools/decomp_build.py                        # compile all units, refresh decomp/build/report.json
python3 tools/byte_gate.py                           # hash contract, report, no regressions, duplicate VAs, coverage
python3 tools/decomp_build.py --unit exe/exe_x        # single-unit inner loop
python3 tools/decomp_build.py --unit exe/exe_x --diff-text exe/exe_x '<mangled symbol>'
python3 tools/decomp_inspect.py --module SpinTires.exe --func 0x00401000 --size 64
python3 tools/find_abi_leaves.py --module Game.dll --range 0x10001000 0x100e7000
python3 tools/find.py --class-name 'combine::TRUCK'
```

Toolchain: MSVC 9.0 SP1 `cl`/`link` under `wibo` (`.tools/msvc9`,
`.tools/decomp/wibo`) plus `objdiff-cli` 3.8.3. `python3 tools/bootstrap.py`
pins the tools into `.tools/` once. `/GL`+`/LTCG` is a verification mode only,
never part of the build or gate.

## Gated coverage (Wave 53)

| Module | Exact functions | Exact bytes | % of PE `.text` | % of `functions.tsv` |
|---|---:|---:|---:|---:|
| `SpinTires.exe` | 26,713 / 28,028 annotated | 686,851 / 815,463 | **8.277%** | **8.915%** (39.08% of indexed functions) |
| `Game.dll` | 491 / 611 annotated | 22,956 / 36,539 | **2.331%** | **2.430%** (8.29% of indexed functions) |

Zero regressions against `decomp/gate_baseline.json` across 28,639 annotated
functions; zero unexpected duplicate VAs (one known expected `/OPT:ICF` fold at
`0x100b8a40`). All exacts come from pure clean C++ with real ABIs and
`DECOMP_OFFSET_ASSERT` layouts — no `__asm`, `naked`, `__emit`, hardcoded code
byte arrays, or `volatile` carriers. See `AGENTS.md` for the full rules and
`PROJECT.md` §10 for the handoff, idiom catalog, and proven wall ledger.

## Layout

- `decomp/units.d/*.json` — single-TU build manifests (module, source, flags, RELOCs).
- `decomp/src/{game,exe}/*.cpp` — annotated reconstructed source
  (`// FUNCTION: <module> 0x<VA> <mangled symbol> [size=N]`, optional
  `// RELOC: <offset> <DIR32|REL32> <symbol>` lines).
- `decomp/include/{game,exe}/` — reconstructed headers and verified layouts.
- `decomp/build/report.json` — authoritative per-unit MATCH and byte counts.
- `analysis/{module}/` — `functions.tsv` (RVA = pseudocode filename, `address`
  = VA = `rva + 0x400000`), `rtti.json`, and Ghidra listings.
- `tools/` — build, gate, inspection, twin/leaf discovery, and index utilities.

`analysis/SpinTires.exe/functions.tsv` coordinate convention: `.text` RVA
`0x1000`, image base `0x400000`, so PE file offset = `VA - 0x400c00`; valid
VAs end at `0xbfa200` (higher entries are heuristic data outside `.text`).

## Recovery evidence

[Analysis workflow & coverage](docs/analysis.md), [formats](docs/formats.md),
[spawn records](docs/spawn.md), [trailer hitches](docs/hitch.md),
[objectives](docs/objectives.md), [garages](docs/garage.md),
[unlocks](docs/unlocks.md), [steering](docs/steering.md), [fuel](docs/fuel.md),
[drivetrain](docs/drivetrain.md), [terrain materials](docs/terrain-materials.md),
[mesh groups](docs/mesh-groups.md), [class inventory](docs/rtti.md),
[module boundaries](docs/game-interface.md), [save format](docs/save-format.md).

Historical note: several docs still cite a retired from-scratch C++23 `src/`
port. Those files no longer exist; the recovered constants, layouts, and
format evidence they record remain reference material for the decompilation.
The `kirovets700` XML was removed from this build for licensing reasons
(Saber Interactive) and can be supplied separately; its inactive slots are
skipped when absent.
