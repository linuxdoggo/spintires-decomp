# Trailer hitches and initial trailer placement

> Historical note: references to a standalone `src/` C++23 port describe retired code. The recovered constants and behavior remain evidence for the byte-exact decompilation in `decomp/`.

`src/hitch.hpp` is a standalone header-only reader/helper for the trailer hitch
XML and the initial attached-trailer transform used by the STG spawn path. It
depends only on the C++23 standard library, `src/media.hpp` (`spin::Media`), and
pugixml. No other project file is required or modified.

All RVAs below are relative to `SpinTires.exe` image base `0x00400000`.
Integer and float decoding and the placement matrix are little-endian /
row-vector `D3DXMATRIX`.

## API overview

Everything lives in `namespace spin::hitch`.

| Item | Purpose |
|---|---|
| `Vec3`, `Mat4` | 3-float vectors and row-major row-vector 4x4 D3DX matrices. |
| `Socket` | One `InstallSocket` or one token from a `Socket/@Names` list: `name`, `offset`, `parentFrame`, `extraParents`, `namesBlock`. |
| `TruckHitches` | `sockets` (flattened tractor `AddonSockets/Socket` entries), `excludeAddons`, `name`. |
| `TrailerHitches` | `installSockets`, `requiredAddons` groups, `canDetach`, `name`. |
| `HitchMatch` | Matched tractor `Socket` and trailer `InstallSocket`. |
| `parseAddonSockets`, `parseInstallSockets`, `parseRequiredAddons`, `parseTruckHitches`, `parseTrailerHitches` | Node-level readers for an already-resolved `<Truck>` / `<GameData>` node. They do not resolve `_parent` or `_template`. |
| `loadTruckHitches(media, name)`, `loadTrailerHitches(media, name)` | Load `classes/trucks/<name>.xml` through `Media`, resolving `_parent` inheritance and `_templates` attributes. |
| `matchHitch(tractor, trailer, trailerName)` | Reproduces the runtime `InstallSocket` / `AddonSockets` match and `ExcludeAddons` rejection. |
| `requiredAddonsSatisfied(trailer, installed)` | Interprets each `RequiredAddon` `Types` list as "at least one installed". |
| `initialTrailerTransform(truckTransform, match)` | Returns `Translation(tractorOffset - trailerOffset) * truckTransform`. |
| `placementFromHeading(x, y, z, heading)` | Builds a horizontal row-vector matrix matching the STG conj convention (does not include terrain pitch/roll). |

```cpp
#include "hitch.hpp"

auto tractor = spin::hitch::loadTruckHitches(media, "ural4320");
auto trailer = spin::hitch::loadTrailerHitches(media, "trailer_utility");
auto match = spin::hitch::matchHitch(tractor, trailer, "trailer_utility");
if (match) {
    // truckTm is the row-major 16-float STG tm (or placementFromHeading(...)).
    spin::hitch::Mat4 trailerTm =
        spin::hitch::initialTrailerTransform(truckTm, *match);
    // trailerTm.m[0..2] = world forward, .m[12..14] = world position.
}
```

`loadTruckHitches` / `loadTrailerHitches` also accept full
`classes/trucks/<name>.xml` paths and set `result.name` to the canonical
basename without directory or `.xml`.

## XML schemas recovered

### Trailer `<GameData>/<InstallSocket>`

`FUN_00b080a0` (RVA `007080a0`) walks direct children named `InstallSocket`
and builds a 0x5c-byte record per element:

| Attribute | Handling in `007080a0` |
|---|---|
| `Type` | Required string; missing is logged and stored empty. It becomes the hitch type matched by tractors. |
| `Offset` | `sscanf_s("(%f; %f; %f)")`; defaults to a shared static value if absent. This becomes `vPivotTrailer` (`0070caa0`, disassembly `0x00b0cbfa`). |
| `ParentFrame` | Optional string, default `""`. This becomes `strTrailerFrame` (`0x00b0cbd5`, string copy from descAttach `+0x34`). |

`ExtraParent` is not read for `InstallSocket`. `src/hitch.hpp` uses `(0,0,0)`
when `Offset` is absent (see uncertainties) and throws `std::runtime_error` if
an explicit `Offset` is malformed or non-finite.

### Tractor `<GameData>/<AddonSockets>/<Socket>`

`FUN_00b082d0` (RVA `007082d0`) iterates `AddonSockets` groups and their
`Socket` children:

- `Names` is split on `,` by `FUN_00a94410(..., ",")`. One 0x5c record is
  appended per name token, all sharing the same offset/frame data.
- `Offset` and `ParentFrame` are read with the same defaults as above. The
  matched tractor `Offset` becomes `vPivotTractor` and `ParentFrame` becomes
  `strTractorFrame` (`0070caa0`, disassembly `0x00b0cbbb..0x00b0cbdb`).
- `ExtraParent` children are read as `<ExtraParent Frame="...">` into a string
  vector. They are stored on `Socket::extraParents`; the trailer attach path
  did not use them for initial placement.
- `NamesBlock` is not read by `007082d0` (attachment matching ignores it); it
  is read by the UI compatibility lister `FUN_00b08bd0` (RVA `00708bd0`).
  `src/hitch.hpp` exposes the raw attribute as `Socket::namesBlock` for
  callers that want UI checks, but `matchHitch` ignores it.

`TruckHitches::sockets` flattens one `Socket` per name token in XML order.

### `<GameData>/<RequiredAddon>`

`FUN_00b08900` (RVA `00708900`) iterates `RequiredAddon` nodes and splits
`Types` on `,`; each node is one "one of these" group. In the supplied files
`semi-trailer` trailers use `_template="RequiresSemitrailerTractor"` and dollies
use `_template="RequiresDollyHitch"`, resolved from `_templates/trucks.xml`:

- `RequiresSemitrailerTractor`: `Types="c509_tractor,kraz_tractor,maz_big_tractor,maz_tractor,b130_coupler"`
- `RequiresDollyHitch`: `Types="b80_tractor"`

`FUN_00b0b520` / `FUN_00b08bd0` use these groups when building requirement
warning text; `0070caa0` appends such text to its output string but still
returns success. Thus the spawn attach path reports missing requirements
rather than rejecting the attachment. `requiredAddonsSatisfied` is provided
for callers that want the group semantics, not as a claim that spawn enforces
it.

### `<GameData ExcludeAddons="...">` and `<TruckData TrailerCanDetach="...">`

- `FUN_00b09d90` (RVA `00709d90`) reads `ExcludeAddons` from the tractor
  `GameData`, splits it on `,`, and rejects the match when a token equals the
  trailer model name (the routine compares against two input names, the second
  being the lookup alias returned by `FUN_00b047f0`).
- `TrailerCanDetach` occurs in `classes/trucks/trailer_kraz_cart.xml` as
  `<TruckData TrailerCanDetach="false">`; the string pair
  `TrailerConstraint,TrailerCanDetach` also exists in `SpinTires.exe`. The
  attribute is parsed into `TrailerHitches::canDetach` (default `true`); its
  downstream solver behavior was not recovered here.

## Runtime matching order (`00709d90` -> `0070caa0`)

Disassembly of `0x00b0caa0` shows the hidden output pointer (ESI) is the
0x50-byte `descAttach` structure. `FUN_00b09d90` receives the trailer XML
`<GameData>` node, reads `InstallSocket` records from it, and for each trailer
install socket loads tractor `AddonSockets` through `FUN_00b082d0` and compares
`InstallSocket/@Type` with each `Socket/@Names` token.

The first trailer `InstallSocket` (XML order) that has a matching tractor
`Socket` (XML order) wins. The out structure is filled as:

| descAttach offset | Field | Source |
|---:|---|---|
| `+0x00` | `vPivotTractor` (3 floats) | matched tractor `Socket/@Offset` |
| `+0x0c` | `strTractorFrame` (std::string) | matched tractor `Socket/@ParentFrame` |
| `+0x28` | `vPivotTrailer` (3 floats) | matched trailer `InstallSocket/@Offset` |
| `+0x34` | `strTrailerFrame` (std::string) | matched trailer `InstallSocket/@ParentFrame` |

The same descriptor is serialized in `.sts` saves (`00756c40` around
`nTrailerTruck`/`vPivotTractor`/`strTractorFrame`/`vPivotTrailer`/
`strTrailerFrame`, and readers `0075a660`, `0075dc00`, `00761250`):
`i32 nTrailerTruck`, 12-byte `vPivotTractor`, `u16`-prefixed
`strTractorFrame`, 12-byte `vPivotTrailer`, `u16`-prefixed
`strTrailerFrame`.

`matchHitch` mirrors this order and rejects exact `ExcludeAddons` matches. It
splits and trims comma lists consistently with the existing `truck.cpp`
`lists()` helper (the original tokenizer's whitespace behavior was not fully
verified).

## Initial placement transform (`00765af0`)

In the level spawn consumer `FUN_00b65af0` (RVA `00765af0`), when a spawn
record has a non-empty `szTrailer`:

1. `FUN_00aebaf0` creates the trailer object for that name.
2. `FUN_00b0caa0(truck, trailer, ...)` runs the match above and fills
   `descAttach`.
3. Immediately after the call (disassembly `0x00b66585..0x00b66645`):
   - subtracts `descAttach.vPivotTrailer` (`+0x28`) from
     `descAttach.vPivotTractor` (`+0x00`) component-wise;
   - copies the identity matrix at absolute VA `0x00cb3a50` into a local
     `D3DXMATRIX` and replaces translation elements 12..14 with that delta;
   - calls `FUN_00ae7bb0(truck, out)` (RVA `006e7bb0`) to obtain the truck
     matrix `M_truck`;
   - calls `D3DXMatrixMultiply(out, deltaTranslation, M_truck)` (row-vector
     D3DX convention);
   - calls `FUN_00aeaf30(trailer, out, context)` to set the trailer transform;
   - calls `FUN_00aea100(truck, trailer, 1)` (RVA `006ea100`) to store the
     descAttach pivots/frame names and link tractor/trailer.

Therefore, for matched sockets:

```
delta = tractorSocket.offset - trailerSocket.offset
M_trailer = Translation(delta) * M_truck
```

Under row-vector multiplication the trailer keeps the tractor's rotation and
its origin is the tractor-local offset `delta` transformed by `M_truck`.
`initialTrailerTransform` computes exactly this product. Both supplied XML
`Offset` values are used as written, regardless of `ParentFrame`.

`FUN_00ae7bb0` itself does
`D3DXMatrixMultiply(out, truck + 0x150, primaryBody + 0x48)`, where the body
is selected from the primary index of the truck's physics model. At spawn,
`00765af0` first calls `FUN_00aeaf30(truck, stgTm, ...)` so the truck is
teleported to the STG `tm`; the initial trailer calculation then uses the
result of `FUN_00ae7bb0`. `src/hitch.hpp` takes that matrix as
`truckTransform`.

## Supplied trailer XML inventory

After resolving `_parent` inheritance (notably `trailer_tent_cart` and
`trailer_utility_cart` inherit `InstallSocket` from `trailer_short_cart`), the
three supplied archives contain these trailer `InstallSocket` definitions:

| Trailer | InstallSocket `Type` | `Offset` | `ParentFrame` | `RequiredAddon` groups | `TrailerCanDetach` |
|---|---|---|---:|---|---|---|
| `trailer_cart` | `UralCartTrailer` | `(-2.761; 0.942; 0.0)` | — | `ural_cart,kraz_cart` | default |
| `trailer_cistern` | `KamazTrailer` | `(0; 1.06; 0.0)` | — | `RequiresSemitrailerTractor`, `ural_exhaust`, `kraz_markers` | default |
| `trailer_gaz` | `GazTrailer` | `(-2.46; 0.908; 0.0)` | — | none | default |
| `trailer_kraz_cart` | `KrazCartTrailer` | `(-2.33; 1.3; 0.0)` | — | `kraz_cart`, `kraz_markers` | `false` |
| `trailer_short_cart` | `KamazTrailerCart` | `(-1.837; 0.816; 0)` | `BoneHandle_cdt` | `RequiresDollyHitch` | default |
| `trailer_tent` | `KamazTrailer` | `(0; 1.1; 0.0)` | — | `RequiresSemitrailerTractor` | default |
| `trailer_tent_cart` | inherited `KamazTrailerCart` | `(-1.837; 0.816; 0)` | `BoneHandle_cdt` | inherited `RequiresDollyHitch` | default |
| `trailer_utility` | `KamazTrailer` | `(0.5; 1.2; 0.0)` | — | `RequiresSemitrailerTractor` | default |
| `trailer_utility_cart` | inherited `KamazTrailerCart` | `(-1.837; 0.816; 0)` | `BoneHandle_cdt` | inherited `RequiresDollyHitch` | default |

The Aftermath and Chernobyl DLC archives add no new trailer XML classes.

## Recovered placements from supplied STGs

Only `szTrailer` in the truck spawn record identifies an attached trailer; it
stores a name with no separate trailer matrix. Applying the formula above to
the six supplied STG records with non-empty `szTrailer` yields (using the
full stored 64-byte `tm` for each tractor):

| Stage | Tractor -> trailer | Matched type | Delta `(x; y; z)` | Tractor position | Initial trailer position | Heading change |
|---|---|---|---|---|---:|---:|
| `level_coast.stg` | `ural4320` -> `trailer_cart` | `UralCartTrailer` | `(-0.039; -0.102; 0.000)` | `(416.20, 16.07, -314.91)` | `(416.24, 15.97, -314.91)` | `0°` |
| `level_flood.stg` | `kamaz6522` -> `trailer_tent_cart` | `KamazTrailerCart` | `(-0.600; 0.110; 0.000)` | `(440.33, 26.14, -387.84)` | `(440.64, 26.24, -388.36)` | `0°` |
| `level_flood.stg` | `ural4320` -> `trailer_utility` | `KamazTrailer` | `(-1.700; 0.000; 0.000)` | `(450.26, 27.02, -404.81)` | `(451.11, 27.09, -406.28)` | `0°` |
| `level_hill.stg` | `kamaz6522` -> `trailer_tent` | `KamazTrailer` | `(-0.230; -0.080; 0.000)` | `(472.83, 49.01, 295.25)` | `(473.06, 48.93, 295.26)` | `0°` |
| `level_hill.stg` | `zil130` -> `trailer_utility_cart` | `KamazTrailerCart` | `(-1.251; 0.140; 0.000)` | `(49.20, 26.50, 343.26)` | `(50.44, 26.71, 343.28)` | `0°` |
| `level_plains.stg` | `kamaz6522` -> `trailer_tent` | `KamazTrailer` | `(-0.230; -0.080; 0.000)` | `(-399.68, 20.44, 403.55)` | `(-399.59, 20.37, 403.76)` | `0°` |

No DLC stage and no empty-name spawn record has a non-empty `szTrailer`.

## Uncertainties and limitations

- **Meaning of `M_truck` in `FUN_00ae7bb0`.** It multiplies `truck + 0x150`
  by the selected physics body frame `+0x48`; `FUN_00aeaf30` teleports through
  the physics/Havok path. The decompilation does not prove that the returned
  matrix is byte-for-byte the raw STG `tm` for every truck (especially where
  the root physics body has a non-identity `ModelFrame`). The helper accepts
  `M_truck` directly, so a caller can pass the exact matrix if it resolves the
  body frame; for a fresh spawn the available evidence supports passing the
  STG `tm`.
- **Full STG orientation.** `spin::Spawn` currently keeps only `x`, `y`, `z`
  and `heading`, while the STG `tm` also contains terrain pitch/roll.
  `placementFromHeading` reconstructs the horizontal rotation implied by
  `heading` (`atan2(tm[2], tm[0])`), matching the observed STG convention, but
  drops slope tilt. Retaining/decoding the full 64-byte `tm` is needed for
  exact copies of sloped spawns.
- **`ParentFrame` / `ExtraParent`.** They are read and passed into
  `descAttach` (`strTractorFrame`/`strTrailerFrame`) and the save format, but
  the initial spawn teleport uses only numeric `Offset` differences; no
  skeleton/bone transform is evaluated here. Later solver constraints that
  consume these frame names are not recovered.
- **Default `Offset`.** The original loaders initialize from static values at
  `0x00ccc914..0x00ccc91c` before `sscanf_s`; those raw bytes are not a normal
  zero vector and their runtime initialization was not traced. All supplied
  trailer `InstallSocket` elements have explicit `Offset`; only some
  non-trailer addon sockets omit it. The header defaults a missing `Offset` to
  `(0,0,0)`.
- **String list details.** `ExcludeAddons` is compared by exact token;
  `matchHitch` trims whitespace around comma tokens like existing
  `truck.cpp`, which is a port convenience rather than a verified property of
  `FUN_00a94410`. `00709d90` compares `ExcludeAddons` against two names
  (the model name and the alias returned by `FUN_00b047f0`); the header only
  takes the trailer name.
- **`RequiredAddon` enforcement.** Spawn attachment does not fail on missing
  requirements in `0070caa0`; requirement text is gathered for display. The
  header exposes the groups and an optional `requiredAddonsSatisfied` helper,
  but `matchHitch` intentionally does not filter on them.
- **`TrailerCanDetach`.** Parsed from `<TruckData>` with default `true`; its
  runtime detach/constraint effect (Game.dll/SpinTires.exe string
  `TrailerConstraint,TrailerCanDetach`) was not traced.
- **Inheritance and templates.** `_parent` merging (attributes override,
  children matched by tag and occurrence index, `_inheritRemove`,
  `_noinherit`) and `_templates Include="..."` lookup reimplement the rules in
  `src/truck.cpp`; they were not independently decompiled from the executable.
  Missing/unresolved `RequiredAddon/@Types` groups are skipped by the header.
- **`.sts` save descriptor.** Serialization field order and names are
  documented above from `00756c40`/`0075a660`/`0075dc00`/`00761250`, but the
  header does not parse `.sts` files.
