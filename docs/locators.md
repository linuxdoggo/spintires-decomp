# STG locators (garages, fuel stations, missions and zones)

> Historical note: references to a standalone `src/` C++23 port describe retired code. The recovered constants and behavior remain evidence for the byte-exact decompilation in `decomp/`.

`src/locators.hpp` / `src/locators.cpp` provide a standalone, bounds-checked
decoder for the gameplay locator table that follows the model placements in
every `.stg`.

```cpp
#include "locators.hpp"

auto locators = spin::decodeLocators(data.subspan(afterModelsOffset));
for (const auto& locator : locators) {
    // locator.type, locator.x, locator.z, locator.dirX, locator.dirZ,
    // locator.width, locator.length, locator.id
}
```

`decodeLocators` expects the stream to begin at the `u32 numLocators` field,
immediately after `DeserializeSTGModels` (`007bd520`) returns at the end of
`decodeScenery` (`007bdd80`). It consumes only `numLocators` and its records;
it does not require the following `numLights` section or the end of the file,
so the caller may pass the entire remaining slice.

## Evidence and record layout

In `analysis/SpinTires.exe/pseudocode/007bdd80.c` (loader, after the
`FUN_00bbd520` model call at line 1169), each locator is allocated as `0x78`
bytes and read field-by-field:

| Order | Serialized bytes | Runtime field | Meaning |
|---:|---:|---|---|
| 1 | 4 | `+0x00` `eType` | `u32` locator type enum |
| 2 | 8 | `+0x04` `xzOrg` | two `f32`: world `(x, z)` |
| 3 | 8 | `+0x0c` `xzDir` | two `f32`: XZ direction vector `(dirX, dirZ)` |
| 4 | 4 | `+0x14` `fWidth` | `f32` width |
| 5 | 4 | `+0x18` `fLength` | `f32` length |
| 6 | 2 + N | `+0x5c` `szId` | `u16` byte count (max `0x40`, includes NUL) + N bytes |

`numLocators` is a leading `u32`. There is no Y coordinate in a locator; only
XZ origin plus an XZ direction are stored. `Game.dll`'s parallel reader
(`FUN_100a1960`, struct stride `0x98`) resizes its vector through
`FUN_100a2150`, then performs five scalar reads per record before reading
`locator.strID` with `FUN_100a0a70`, matching the same field order.

## Type enum

The base name table is `PTR_s_garage_station_00cb7d6c` in `SpinTires.exe`
(`FUN_00ad71d0`, `006d71d0`), and the extended table is
`PTR_s_garage_station_1013da84` in `Game.dll` (`FUN_10097280`, `00097280`):

| `eType` | `locatorTypeName` | Gameplay meaning |
|---:|---|---|
| 0 | `garage_station` | Garage / receiving station |
| 1 | `fuel_station` | Fuel station |
| 2 | `lumber_station` | Lumber loading station |
| 3 | `objective_station` | Mission / objective station |
| 4 | `cloaking` | Cloaking / hidden-area rectangle |
| 5 | `spawn` | Spawn point (Proving Grounds / Chernobyl proving) |
| 6 | `logs_kiosk` | Logs kiosk (no occurrences in the supplied stages) |
| 7 | `none` | Inert/no-op locator |
| 8 | `radiation_disc` | Chernobyl DLC radiation disc |
| 9 | `radiation_rectangle` | Chernobyl DLC radiation rectangle |

Types 0..6 are present in `SpinTires.exe`; 7..9 are only resolved by the newer
`Game.dll` table (its loop returns 7 when no name matches). The supplied
Chernobyl DLC stages use 7, 8 and 9. The base executable's table has garbage
past index 6, so names for 7..9 come from `Game.dll` (`"none"`,
`"radiation_disc"`, `"radiation_rectangle"` at `0x1010038c`, `0x1010037c`,
`0x10100368`). `SpinTires.exe`'s `00765af0` gameplay loader selects
`&PTR_s_garage_station_00cb7d6c[type]` to decide locator behavior and reads the
XML `[Locator]` section from the locator object.

## Validation

`decodeLocators` throws `std::runtime_error` for a truncated count or record,
impossible count (`count > remaining / 30`), unknown type (`> 9`), non-finite
origin/direction/dimension floats, string counts over `0x40`, and non-NUL-
terminated non-empty strings. A zero-length `szId` is accepted as empty,
matching the STG loader (`007bdd80` checks only `> 0x40`).

## Recovered placements (all 12 supplied STGs)

All 12 STGs were parsed from the three archives (`Media.zip`,
`ChernobylDLC.zip`, `AftermathDLC.zip`) by skipping the spawn and scenery
sections through the model records using the same layout as `decodeScenery`.
There are 190 locators in total; every stage decodes and the record stream
ends at the following `numLights` count. `menu#0` is `Media.zip`'s
`level_menu.stg`; `menu#1` is `ChernobylDLC.zip`'s.

| Stage | garage_station | fuel_station | lumber_station | objective_station | cloaking | spawn | logs_kiosk | none | radiation_disc | radiation_rectangle | Total |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| `coast` | 3 | 2 | 1 | 2 | 5 | 0 | 0 | 0 | 0 | 0 | 13 |
| `flood` | 1 | 1 | 1 | 1 | 7 | 0 | 0 | 0 | 0 | 0 | 11 |
| `hill` | 2 | 2 | 1 | 1 | 6 | 0 | 0 | 0 | 0 | 0 | 12 |
| `menu#0` | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| `plains` | 2 | 1 | 1 | 1 | 7 | 0 | 0 | 0 | 0 | 0 | 12 |
| `proving` | 1 | 1 | 1 | 0 | 0 | 6 | 0 | 0 | 0 | 0 | 9 |
| `river` | 4 | 2 | 2 | 2 | 7 | 0 | 0 | 0 | 0 | 0 | 17 |
| `volcano` | 2 | 2 | 1 | 1 | 5 | 0 | 0 | 0 | 0 | 0 | 11 |
| `chernobyl` | 2 | 2 | 3 | 2 | 19 | 0 | 0 | 1 | 42 | 4 | 75 |
| `menu#1` | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 1 | 1 | 2 |
| `proving_chernobyl` | 1 | 1 | 1 | 1 | 0 | 1 | 0 | 0 | 4 | 0 | 9 |
| `aftermath` | 3 | 4 | 1 | 2 | 9 | 0 | 0 | 0 | 0 | 0 | 19 |
| **Total** | 21 | 18 | 13 | 13 | 65 | 7 | 0 | 1 | 47 | 5 | 190 |

Observations from the samples:

- Every `garage_station`, `fuel_station`, `lumber_station` and
  `objective_station` has an empty `id`; their footprint is in
  `width`/`length` (for example coast garages are `16 x 24`, fuel stations
  `6 x 10`).
- `spawn` entries occur only on Proving Grounds stages and carry surface IDs:
  `locator_hardened`, `locator_sandy`, `locator_asphalt`, etc.
- `cloaking` entries mostly have zero `width`/`length` and a unit XZ direction;
  Chernobyl also uses large `400 x 400` cloaking rectangles.
- Chernobyl radiation entries carry numeric strings in `id` (e.g. `"10"`,
  `"15"`, `"20"`, `"25"`) and non-zero width; radiation rectangles are long
  `30 x 1100` barriers at the map edges.

## Full locator records

Coordinates and sizes are printed as stored (two decimal places for readability;
raw values are binary floats).

### `coast`

| Type | x (xzOrg.0) | z (xzOrg.1) | dirX | dirZ | width | length | id |
|---|---:|---:|---:|---:|---:|---:|---|
| cloaking (`4`) | -65.27 | -240.40 | 1.000 | 0.000 | 0.00 | 0.00 | `` |
| cloaking (`4`) | -13.05 | 118.72 | 1.000 | 0.000 | 0.00 | 0.00 | `` |
| cloaking (`4`) | -348.05 | -119.27 | 1.000 | 0.000 | 0.00 | 0.00 | `` |
| cloaking (`4`) | -372.42 | 187.00 | 1.000 | 0.000 | 0.00 | 0.00 | `` |
| cloaking (`4`) | -353.39 | -442.86 | 1.000 | 0.000 | 0.00 | 0.00 | `` |
| objective_station (`3`) | -262.04 | -418.45 | 0.905 | -0.425 | 16.00 | 8.00 | `` |
| objective_station (`3`) | -445.88 | 158.77 | -0.228 | 0.974 | 16.00 | 8.00 | `` |
| garage_station (`0`) | -89.96 | -64.59 | -0.198 | -0.980 | 16.00 | 24.00 | `` |
| fuel_station (`1`) | -446.47 | -266.36 | -0.217 | 0.976 | 6.00 | 10.00 | `` |
| garage_station (`0`) | 460.60 | 143.97 | 0.697 | -0.717 | 16.00 | 24.00 | `` |
| garage_station (`0`) | -429.70 | -372.27 | -0.425 | 0.905 | 16.00 | 24.00 | `` |
| lumber_station (`2`) | 449.03 | -278.95 | -0.719 | 0.691 | 14.00 | 24.00 | `` |
| fuel_station (`1`) | 307.55 | -158.14 | -0.819 | 0.574 | 6.00 | 10.00 | `` |

### `flood`

| Type | x (xzOrg.0) | z (xzOrg.1) | dirX | dirZ | width | length | id |
|---|---:|---:|---:|---:|---:|---:|---|
| cloaking (`4`) | -310.90 | 440.19 | 1.000 | 0.000 | 0.00 | 0.00 | `` |
| cloaking (`4`) | -24.32 | 384.86 | 1.000 | 0.000 | 0.00 | 0.00 | `` |
| cloaking (`4`) | -465.30 | -349.03 | 1.000 | 0.000 | 0.00 | 0.00 | `` |
| cloaking (`4`) | -374.19 | 159.20 | 1.000 | 0.000 | 0.00 | 0.00 | `` |
| cloaking (`4`) | -178.67 | -335.49 | 1.000 | 0.000 | 0.00 | 0.00 | `` |
| cloaking (`4`) | -99.88 | 34.55 | 1.000 | 0.000 | 0.00 | 0.00 | `` |
| cloaking (`4`) | -443.10 | -108.28 | 1.000 | 0.000 | 0.00 | 0.00 | `` |
| garage_station (`0`) | -409.61 | 430.11 | 1.000 | 0.000 | 16.00 | 24.00 | `` |
| objective_station (`3`) | 384.88 | -444.35 | 0.973 | -0.230 | 16.00 | 8.00 | `` |
| lumber_station (`2`) | -401.14 | -414.64 | -0.943 | -0.326 | 12.00 | 24.00 | `` |
| fuel_station (`1`) | -435.34 | 345.23 | -0.737 | 0.675 | 10.00 | 18.00 | `` |

### `hill`

| Type | x (xzOrg.0) | z (xzOrg.1) | dirX | dirZ | width | length | id |
|---|---:|---:|---:|---:|---:|---:|---|
| cloaking (`4`) | 323.89 | -328.00 | 1.000 | 0.000 | 0.00 | 0.00 | `` |
| cloaking (`4`) | -193.88 | -108.52 | 1.000 | 0.000 | 0.00 | 0.00 | `` |
| cloaking (`4`) | -1.69 | -359.74 | 1.000 | 0.000 | 0.00 | 0.00 | `` |
| cloaking (`4`) | -456.67 | 30.13 | 1.000 | 0.000 | 0.00 | 0.00 | `` |
| cloaking (`4`) | -367.04 | -352.26 | 1.000 | 0.000 | 0.00 | 0.00 | `` |
| cloaking (`4`) | 101.94 | -65.47 | 1.000 | 0.000 | 0.00 | 0.00 | `` |
| fuel_station (`1`) | 202.51 | 472.98 | 0.980 | 0.199 | 6.00 | 10.00 | `` |
| fuel_station (`1`) | -216.78 | -317.44 | -0.969 | -0.249 | 6.00 | 10.00 | `` |
| objective_station (`3`) | 441.34 | -446.72 | 0.628 | -0.779 | 16.00 | 8.00 | `` |
| garage_station (`0`) | 478.39 | 290.47 | 1.000 | 0.000 | 16.00 | 24.00 | `` |
| garage_station (`0`) | 106.95 | 304.34 | -0.914 | 0.406 | 16.00 | 24.00 | `` |
| lumber_station (`2`) | -444.35 | 440.98 | -0.179 | 0.982 | 12.00 | 24.00 | `` |

### `plains`

| Type | x (xzOrg.0) | z (xzOrg.1) | dirX | dirZ | width | length | id |
|---|---:|---:|---:|---:|---:|---:|---|
| cloaking (`4`) | 98.13 | -174.93 | 1.000 | 0.000 | 0.00 | 0.00 | `` |
| cloaking (`4`) | 437.00 | 327.84 | 1.000 | 0.000 | 0.00 | 0.00 | `` |
| cloaking (`4`) | 236.77 | 384.97 | 1.000 | 0.000 | 0.00 | 0.00 | `` |
| cloaking (`4`) | 416.43 | 37.30 | 1.000 | 0.000 | 0.00 | 0.00 | `` |
| cloaking (`4`) | 450.55 | -226.55 | 1.000 | 0.000 | 0.00 | 0.00 | `` |
| cloaking (`4`) | 299.97 | -364.52 | 1.000 | 0.000 | 0.00 | 0.00 | `` |
| cloaking (`4`) | 87.61 | 181.00 | 1.000 | 0.000 | 0.00 | 0.00 | `` |
| garage_station (`0`) | -459.74 | -442.02 | -0.589 | 0.808 | 16.00 | 24.00 | `` |
| lumber_station (`2`) | -455.78 | 438.48 | -0.179 | 0.982 | 12.00 | 24.00 | `` |
| objective_station (`3`) | 396.24 | -298.17 | 0.901 | -0.434 | 16.00 | 8.00 | `` |
| garage_station (`0`) | 443.20 | 422.05 | 0.001 | -1.000 | 16.00 | 24.00 | `` |
| fuel_station (`1`) | -450.67 | -35.94 | 0.814 | 0.581 | 6.00 | 10.00 | `` |

### `proving`

| Type | x (xzOrg.0) | z (xzOrg.1) | dirX | dirZ | width | length | id |
|---|---:|---:|---:|---:|---:|---:|---|
| fuel_station (`1`) | 26.25 | 69.26 | 0.030 | -1.000 | 6.00 | 12.00 | `` |
| lumber_station (`2`) | 60.58 | 45.96 | 1.000 | 0.000 | 16.00 | 24.00 | `` |
| garage_station (`0`) | 67.60 | 82.10 | 0.000 | -1.000 | 20.00 | 18.00 | `` |
| spawn (`5`) | 35.53 | 51.44 | -1.000 | 0.080 | 28.00 | 28.00 | `locator_hardened` |
| spawn (`5`) | -50.83 | -41.60 | -0.010 | -1.000 | 28.00 | 28.00 | `locator_sandy` |
| spawn (`5`) | 92.74 | -19.89 | 0.220 | -0.980 | 6.00 | 28.00 | `locator_asphalt` |
| spawn (`5`) | -134.68 | -82.75 | -0.930 | -0.380 | 8.00 | 24.00 | `locator_slope` |
| spawn (`5`) | -179.84 | 74.12 | -0.380 | -0.920 | 6.00 | 16.00 | `locator_meadow` |
| spawn (`5`) | 171.38 | -35.66 | 0.750 | 0.660 | 18.00 | 18.00 | `locator_swamp` |

### `river`

| Type | x (xzOrg.0) | z (xzOrg.1) | dirX | dirZ | width | length | id |
|---|---:|---:|---:|---:|---:|---:|---|
| cloaking (`4`) | 305.55 | -442.12 | 1.000 | 0.000 | 0.00 | 0.00 | `` |
| cloaking (`4`) | -364.25 | 354.00 | 1.000 | 0.000 | 0.00 | 0.00 | `` |
| cloaking (`4`) | 5.84 | 456.13 | 0.950 | 0.320 | 0.00 | 0.00 | `` |
| cloaking (`4`) | 340.85 | 165.69 | 1.000 | 0.000 | 0.00 | 0.00 | `` |
| cloaking (`4`) | 29.36 | 199.76 | 1.000 | 0.000 | 0.00 | 0.00 | `` |
| cloaking (`4`) | 412.47 | 471.84 | 1.000 | 0.000 | 0.00 | 0.00 | `` |
| cloaking (`4`) | 411.40 | -152.16 | 1.000 | 0.000 | 0.00 | 0.00 | `` |
| fuel_station (`1`) | -319.44 | -137.17 | 0.910 | -0.400 | 6.00 | 10.00 | `` |
| garage_station (`0`) | -447.58 | -401.61 | -0.389 | 0.921 | 16.00 | 24.00 | `` |
| garage_station (`0`) | -467.37 | 435.84 | 0.909 | 0.417 | 16.00 | 24.00 | `` |
| lumber_station (`2`) | -163.61 | 476.38 | -0.942 | 0.329 | 14.00 | 24.00 | `` |
| objective_station (`3`) | -97.21 | -471.30 | -0.976 | -0.217 | 16.00 | 8.00 | `` |
| garage_station (`0`) | 360.87 | -219.76 | 0.808 | -0.589 | 16.00 | 24.00 | `` |
| objective_station (`3`) | 270.04 | 68.30 | 0.917 | -0.398 | 16.00 | 8.00 | `` |
| fuel_station (`1`) | -228.99 | 255.43 | 0.704 | 0.710 | 10.00 | 18.00 | `` |
| lumber_station (`2`) | -329.03 | 338.42 | 0.965 | -0.250 | 14.00 | 24.00 | `` |
| garage_station (`0`) | 335.22 | 318.05 | -0.069 | -0.998 | 16.00 | 24.00 | `` |

### `volcano`

| Type | x (xzOrg.0) | z (xzOrg.1) | dirX | dirZ | width | length | id |
|---|---:|---:|---:|---:|---:|---:|---|
| cloaking (`4`) | -237.43 | 316.48 | 1.000 | 0.000 | 0.00 | 0.00 | `` |
| cloaking (`4`) | 37.93 | 263.32 | 1.000 | 0.000 | 0.00 | 0.00 | `` |
| cloaking (`4`) | 302.77 | 50.26 | 1.000 | 0.000 | 0.00 | 0.00 | `` |
| cloaking (`4`) | 332.72 | -246.25 | 1.000 | 0.000 | 0.00 | 0.00 | `` |
| cloaking (`4`) | 366.25 | 365.20 | 1.000 | 0.000 | 0.00 | 0.00 | `` |
| fuel_station (`1`) | 23.73 | 207.76 | -0.744 | 0.668 | 6.00 | 10.00 | `` |
| lumber_station (`2`) | 370.17 | -409.45 | 0.201 | -0.978 | 12.00 | 24.00 | `` |
| garage_station (`0`) | 437.02 | -79.34 | -0.724 | -0.690 | 16.00 | 24.00 | `` |
| objective_station (`3`) | 380.58 | 358.20 | 0.000 | 1.000 | 16.00 | 8.00 | `` |
| garage_station (`0`) | -336.48 | -110.36 | 0.961 | 0.276 | 16.00 | 24.00 | `` |
| fuel_station (`1`) | -366.30 | 367.04 | -0.797 | 0.604 | 10.00 | 18.00 | `` |

### `chernobyl`

| Type | x (xzOrg.0) | z (xzOrg.1) | dirX | dirZ | width | length | id |
|---|---:|---:|---:|---:|---:|---:|---|
| radiation_disc (`8`) | 211.20 | -249.18 | 1.000 | 0.000 | 20.00 | 0.00 | `20` |
| radiation_disc (`8`) | 173.62 | -310.95 | 1.000 | 0.000 | 30.00 | 0.00 | `20` |
| radiation_disc (`8`) | 120.86 | -307.22 | 1.000 | 0.000 | 30.00 | 0.00 | `20` |
| radiation_disc (`8`) | 230.71 | -166.08 | 1.000 | 0.000 | 30.00 | 0.00 | `20` |
| radiation_disc (`8`) | 173.62 | -310.95 | 1.000 | 0.000 | 30.00 | 0.00 | `20` |
| radiation_disc (`8`) | 66.56 | -189.46 | 1.000 | 0.000 | 30.00 | 0.00 | `20` |
| radiation_disc (`8`) | 162.74 | -153.90 | 1.000 | 0.000 | 50.00 | 0.00 | `20` |
| radiation_disc (`8`) | 130.15 | -38.99 | 1.000 | 0.000 | 50.00 | 0.00 | `20` |
| radiation_disc (`8`) | 5.31 | 53.21 | 1.000 | 0.000 | 50.00 | 0.00 | `20` |
| radiation_disc (`8`) | 337.92 | -35.30 | 1.000 | 0.000 | 100.00 | 0.00 | `20` |
| radiation_disc (`8`) | 408.87 | 112.71 | 1.000 | 0.000 | 100.00 | 0.00 | `20` |
| radiation_disc (`8`) | 146.14 | 120.02 | 1.000 | 0.000 | 50.00 | 0.00 | `20` |
| radiation_disc (`8`) | 210.24 | 183.35 | 1.000 | 0.000 | 50.00 | 0.00 | `20` |
| radiation_disc (`8`) | -249.18 | 139.05 | 1.000 | 0.000 | 50.00 | 0.00 | `20` |
| radiation_disc (`8`) | -187.83 | 86.46 | 1.000 | 0.000 | 50.00 | 0.00 | `20` |
| radiation_disc (`8`) | -249.18 | -25.45 | 1.000 | 0.000 | 50.00 | 0.00 | `20` |
| radiation_disc (`8`) | -466.52 | -104.19 | 1.000 | 0.000 | 100.00 | 0.00 | `1` |
| radiation_disc (`8`) | 24.08 | -347.30 | 1.000 | 0.000 | 45.00 | 0.00 | `20` |
| radiation_disc (`8`) | -61.36 | 447.94 | 1.000 | 0.000 | 50.00 | 0.00 | `20` |
| radiation_disc (`8`) | 503.83 | 503.38 | 1.000 | 0.000 | 75.00 | 0.00 | `20` |
| radiation_disc (`8`) | -419.66 | 242.58 | 1.000 | 0.000 | 75.00 | 0.00 | `20` |
| radiation_disc (`8`) | -37.13 | 159.47 | 1.000 | 0.000 | 40.00 | 0.00 | `20` |
| radiation_disc (`8`) | -13.14 | 261.79 | 1.000 | 0.000 | 40.00 | 0.00 | `20` |
| radiation_disc (`8`) | -69.45 | 266.88 | 1.000 | 0.000 | 40.00 | 0.00 | `20` |
| radiation_disc (`8`) | -12.55 | -52.13 | 1.000 | 0.000 | 75.00 | 0.00 | `20` |
| radiation_disc (`8`) | -208.02 | -141.49 | 1.000 | 0.000 | 50.00 | 0.00 | `20` |
| radiation_disc (`8`) | -79.41 | -248.01 | 1.000 | 0.000 | 40.00 | 0.00 | `20` |
| radiation_disc (`8`) | -139.78 | -358.95 | 1.000 | 0.000 | 40.00 | 0.00 | `20` |
| radiation_disc (`8`) | -235.35 | -303.88 | 1.000 | 0.000 | 40.00 | 0.00 | `20` |
| radiation_disc (`8`) | -158.32 | -473.35 | 1.000 | 0.000 | 40.00 | 0.00 | `20` |
| radiation_disc (`8`) | -82.74 | -378.40 | 1.000 | 0.000 | 40.00 | 0.00 | `20` |
| radiation_disc (`8`) | -408.85 | -265.53 | 1.000 | 0.000 | 60.00 | 0.00 | `20` |
| radiation_disc (`8`) | -315.44 | -394.59 | 1.000 | 0.000 | 60.00 | 0.00 | `20` |
| radiation_disc (`8`) | -498.87 | 492.94 | 1.000 | 0.000 | 200.00 | 0.00 | `20` |
| radiation_disc (`8`) | 330.38 | -235.62 | 1.000 | 0.000 | 50.00 | 0.00 | `20` |
| radiation_disc (`8`) | -482.92 | 130.90 | 1.000 | 0.000 | 75.00 | 0.00 | `20` |
| radiation_disc (`8`) | -296.22 | 34.65 | 1.000 | 0.000 | 50.00 | 0.00 | `20` |
| radiation_disc (`8`) | 471.13 | -457.62 | 1.000 | 0.000 | 70.00 | 0.00 | `20` |
| radiation_disc (`8`) | 264.49 | -480.01 | 1.000 | 0.000 | 70.00 | 0.00 | `20` |
| objective_station (`3`) | 298.42 | 328.53 | 1.000 | 0.000 | 15.00 | 20.00 | `` |
| objective_station (`3`) | 184.39 | -415.34 | 1.000 | 0.000 | 20.00 | 15.00 | `2` |
| garage_station (`0`) | 219.76 | -5.10 | 1.000 | 0.000 | 15.00 | 20.00 | `` |
| lumber_station (`2`) | -421.52 | -462.40 | 1.000 | 0.000 | 15.00 | 20.00 | `` |
| lumber_station (`2`) | -151.73 | 453.66 | 1.000 | 0.006 | 15.00 | 20.00 | `` |
| radiation_rectangle (`9`) | 1.92 | 503.51 | 1.000 | 0.000 | 30.00 | 1100.00 | `6` |
| radiation_rectangle (`9`) | 10.49 | -488.11 | 1.000 | 0.000 | 30.00 | 1100.00 | `6` |
| radiation_rectangle (`9`) | -479.15 | 33.56 | 1.000 | 0.000 | 1100.00 | 30.00 | `6` |
| radiation_rectangle (`9`) | 496.80 | 270.27 | 1.000 | 0.000 | 500.00 | 30.00 | `6` |
| cloaking (`4`) | 311.83 | -298.58 | 1.000 | 0.000 | 400.00 | 400.00 | `` |
| cloaking (`4`) | 9.01 | -298.58 | 1.000 | 0.000 | 400.00 | 400.00 | `` |
| cloaking (`4`) | -255.00 | -300.00 | 1.000 | 0.000 | 400.00 | 400.00 | `` |
| radiation_disc (`8`) | -322.99 | -92.64 | 1.000 | 0.000 | 7.00 | 0.00 | `100` |
| radiation_disc (`8`) | -329.15 | -91.92 | 1.000 | 0.000 | 15.00 | 0.00 | `10` |
| cloaking (`4`) | -431.38 | -431.61 | 1.000 | 0.000 | 100.00 | 100.00 | `` |
| cloaking (`4`) | -169.85 | -431.61 | 1.000 | 0.000 | 100.00 | 100.00 | `` |
| cloaking (`4`) | 64.69 | -431.61 | 1.000 | 0.000 | 100.00 | 100.00 | `` |
| cloaking (`4`) | 305.27 | -431.61 | 1.000 | 0.000 | 100.00 | 100.00 | `` |
| cloaking (`4`) | 400.35 | -256.38 | 1.000 | 0.000 | 100.00 | 100.00 | `` |
| cloaking (`4`) | 133.99 | -256.38 | 1.000 | 0.000 | 100.00 | 100.00 | `` |
| cloaking (`4`) | -131.07 | -256.38 | 1.000 | 0.000 | 100.00 | 100.00 | `` |
| cloaking (`4`) | -399.70 | -196.05 | 1.000 | 0.000 | 100.00 | 100.00 | `` |
| cloaking (`4`) | 240.14 | 16.07 | 1.000 | 0.000 | 100.00 | 100.00 | `` |
| cloaking (`4`) | -56.95 | 16.07 | 1.000 | 0.000 | 100.00 | 100.00 | `` |
| cloaking (`4`) | -335.74 | 95.97 | 1.000 | 0.000 | 100.00 | 100.00 | `` |
| cloaking (`4`) | -335.81 | 368.02 | 1.000 | 0.000 | 100.00 | 100.00 | `` |
| cloaking (`4`) | -52.70 | 310.47 | 1.000 | 0.000 | 100.00 | 100.00 | `` |
| cloaking (`4`) | 120.26 | 312.47 | 1.000 | 0.000 | 100.00 | 100.00 | `` |
| cloaking (`4`) | 422.55 | 312.47 | 1.000 | 0.000 | 100.00 | 100.00 | `` |
| cloaking (`4`) | 481.74 | -112.82 | 1.000 | 0.000 | 100.00 | 100.00 | `` |
| radiation_disc (`8`) | 534.10 | -400.03 | 1.000 | 0.000 | 70.00 | 0.00 | `20` |
| none (`7`) | 225.04 | -12.09 | -1.000 | 0.004 | 23.00 | 10.00 | `` |
| fuel_station (`1`) | 147.15 | -276.09 | 0.785 | 0.619 | 15.00 | 10.00 | `` |
| lumber_station (`2`) | -443.35 | 10.72 | 1.000 | 0.000 | 15.00 | 10.00 | `` |
| garage_station (`0`) | -392.02 | 147.98 | 0.001 | 1.000 | 16.00 | 24.00 | `` |
| fuel_station (`1`) | -46.70 | 307.58 | -0.019 | 1.000 | 6.00 | 12.00 | `` |

### `menu#1`

| Type | x (xzOrg.0) | z (xzOrg.1) | dirX | dirZ | width | length | id |
|---|---:|---:|---:|---:|---:|---:|---|
| radiation_disc (`8`) | -0.15 | -23.34 | 1.000 | 0.000 | 4.00 | 0.00 | `25` |
| radiation_rectangle (`9`) | -3.84 | -13.74 | 1.000 | 0.000 | 150.00 | 150.00 | `0.5` |

### `proving_chernobyl`

| Type | x (xzOrg.0) | z (xzOrg.1) | dirX | dirZ | width | length | id |
|---|---:|---:|---:|---:|---:|---:|---|
| garage_station (`0`) | 83.64 | -9.14 | -1.000 | 0.004 | 20.00 | 10.00 | `` |
| radiation_disc (`8`) | 104.28 | -41.08 | 0.007 | -1.000 | 19.00 | 0.00 | `10` |
| radiation_disc (`8`) | -106.22 | 7.08 | 1.000 | 0.000 | 41.00 | 0.00 | `15` |
| radiation_disc (`8`) | 13.98 | 51.80 | 1.000 | 0.000 | 30.00 | 0.00 | `15` |
| fuel_station (`1`) | 83.42 | -25.76 | -0.017 | -1.000 | 10.00 | 10.00 | `` |
| spawn (`5`) | 84.21 | 7.00 | -0.999 | 0.032 | 5.00 | 10.00 | `` |
| radiation_disc (`8`) | 14.65 | -15.89 | 1.000 | 0.000 | 10.00 | 0.00 | `15` |
| lumber_station (`2`) | -101.06 | 69.67 | 0.810 | 0.587 | 15.00 | 8.00 | `` |
| objective_station (`3`) | 48.08 | -9.32 | 0.575 | 0.818 | 15.00 | 10.00 | `` |

### `aftermath`

| Type | x (xzOrg.0) | z (xzOrg.1) | dirX | dirZ | width | length | id |
|---|---:|---:|---:|---:|---:|---:|---|
| garage_station (`0`) | -423.58 | -431.52 | 0.610 | -0.790 | 15.00 | 22.50 | `` |
| fuel_station (`1`) | -412.17 | -461.08 | -0.160 | -0.990 | 7.00 | 10.00 | `` |
| garage_station (`0`) | 222.77 | 120.89 | 0.930 | 0.370 | 8.00 | 15.00 | `` |
| fuel_station (`1`) | 204.39 | 144.43 | -0.470 | -0.880 | 5.00 | 10.00 | `` |
| fuel_station (`1`) | 159.70 | -390.98 | 0.090 | -1.000 | 5.00 | 10.00 | `` |
| fuel_station (`1`) | -361.09 | 484.43 | -0.060 | -1.000 | 10.00 | 5.00 | `` |
| garage_station (`0`) | -285.82 | 489.33 | 0.160 | 0.990 | 30.00 | 10.00 | `` |
| cloaking (`4`) | -401.85 | -154.26 | 1.000 | 0.000 | 0.00 | 0.00 | `` |
| cloaking (`4`) | -113.54 | -350.00 | 1.000 | 0.000 | 0.00 | 0.00 | `` |
| cloaking (`4`) | 218.17 | -289.88 | 1.000 | 0.000 | 0.00 | 0.00 | `` |
| cloaking (`4`) | -89.59 | -75.70 | 1.000 | 0.000 | 0.00 | 0.00 | `` |
| cloaking (`4`) | -310.51 | 237.16 | 1.000 | 0.000 | 0.00 | 0.00 | `` |
| cloaking (`4`) | 30.12 | 279.45 | 1.000 | 0.000 | 0.00 | 0.00 | `` |
| cloaking (`4`) | 360.07 | 342.85 | 1.000 | 0.000 | 0.00 | 0.00 | `` |
| cloaking (`4`) | 308.32 | 42.69 | 1.000 | 0.000 | 0.00 | 0.00 | `` |
| cloaking (`4`) | -271.15 | 439.49 | 1.000 | 0.000 | 0.00 | 0.00 | `` |
| objective_station (`3`) | -240.23 | -226.10 | 1.000 | -0.006 | 20.00 | 12.00 | `` |
| lumber_station (`2`) | 19.23 | 441.28 | 0.974 | 0.219 | 12.00 | 24.00 | `` |
| objective_station (`3`) | 359.43 | -342.38 | 0.695 | -0.719 | 16.00 | 8.00 | `` |

