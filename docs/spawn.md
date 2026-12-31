# STG truck spawns

Truck spawn records appear at the start of every STG file. The layout is
established by the original writer `FUN_00bb7d40` (RVA `007b7d40`),
the reader `FUN_00bbc980` (RVA `007bc980`, called by the terrain loader
`FUN_00bbdd80`), and the level spawn consumer `FUN_00b65af0` (RVA `00765af0`).
All integers and floats are little-endian.

## File layout

| Offset / field | Size | Meaning |
|---|---:|---|
| version | 4 | `0x01337aec` |
| numTrucks | 4 | Number of variable-length truck records |
| records | variable | `numTrucks` records, below |
| nDriveTruck | 4 | Zero-based initial truck index |
| terrain data | variable | Materials, blocks, locators, etc. (see `formats.md`) |

Each truck record is serialized as:

| Field | Size | Meaning |
|---|---:|---|
| `szType` | 2 + N | `uint16` byte count including trailing NUL, then N bytes (max count `0x40`) |
| `nWheelsSet` | 4 | Wheel-set selector |
| `tm` | 64 | 4×4 `float32` transform (16 floats, row-major D3DX layout) |
| `numAddons` | 4 | Count of addon strings |
| `szAddon[]` | variable | `numAddons` strings in the same `uint16` + NUL-terminated format |
| `szTrailer` | 2 + N | Trailer string in the same format (`""` when absent) |
| `fDamage` | 4 | Float32 damage percentage |
| `fFuel` | 4 | Float32 fuel percentage |
| `isLocked` | 1 | Byte boolean |

Terrain data begins immediately after `nDriveTruck`. See [fuel.md](fuel.md) for
conversion of `fFuel` and `fDamage` percentages to litres and damage points.

The empty-name records present in several supplied levels (for example
`level_proving.stg`, `level_hill.stg`, `level_plains.stg` and
`level_volcano.stg`) are real records in the `numTrucks` list with `szType ==
""`. The Proving Grounds empty-name record contains `0x26f21a28` in
`nWheelsSet`, so that field is not range-checked by the loader.

Set zero selects the default wheel types, while positive `nWheelsSet` values
index `TruckData/WheelsSets` (for example, Coast slot 1 uses the ZIL-130's
chained rear wheels). Inactive empty slots are skipped, as are `kirovets700`
definitions when its separately supplied XML (omitted from this build for
licensing reasons) is not present.

## Transform and heading

`tm` is a row-vector `D3DXMATRIX`: elements 12, 13 and 14 (`matrix[12..14]`)
are the world position `x`, `y`, `z`. The truck local axes are +X forward, +Y
up, +Z right. The supplied truck XML confirms +X forward (front wheels at
positive `HardpointX`, headlights at positive X, exhaust/rear at negative X).
Under row-vector multiplication the local +X axis maps to the first matrix row:

```
forward_world = (matrix[0], matrix[1], matrix[2])
```

Taking the horizontal direction `(matrix[0], matrix[2])` gives a heading where
world forward is `(cos(heading), 0, sin(heading))`:

```
heading = atan2(matrix[2], matrix[0])
```

The result is in `[-pi, pi]`. This row-axis interpretation is also corroborated
by the supplied terrain: the vertical component of the first row
(`matrix[1]`) matches the terrain gradient along the heading better than the
corresponding column component would, confirming the matrix is row-vector
rather than transposed.

## Loader bounds

The original loader checks the version magic (`0x01337aec`) and enforces the
`0x40`-byte maximum length on NUL-terminated string fields.
