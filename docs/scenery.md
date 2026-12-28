# STG scenery placement

> Historical note: references to a standalone `src/` C++23 port describe retired code. The recovered constants and behavior remain evidence for the byte-exact decompilation in `decomp/`.

`src/scenery.hpp` / `src/scenery.cpp` expose:

```cpp
struct Instance {
    std::string mesh; // Media cache key: "plants_<brand>" or "models_<brand>"
    float x, y, z;
    float yaw;        // radians, atan2(forward.x, forward.z)
    float scale;
    std::array<float,9> basis;
};
std::vector<Instance> decodeScenery(std::span<const std::uint8_t> terrain, Stage& stage);
```

All findings below are from the supplied `Spintires/Media.zip`,
`ChernobylDLC.zip`, `AftermathDLC.zip` stages and `analysis/SpinTires.exe`
pseudocode/disassembly. No placement data is synthesized. Malformed or
truncated streams throw `std::runtime_error`. Pass the STG subspan starting at
`decodeSpawns(data).terrainOffset`. The renderer uses the full basis including
scale, pitch and bank.

## Placement records

### Plants (forest, bushes, rocks, stumps, chunks)

`007bdd80` loads `numPlantsChunks` placements after the plant-brand list, the
geometric-overlay curves, and before waters/terrain blocks/models. Each chunk
is `u32 count` followed by `count` 22-byte records. A zero count is rejected by
the original loader.

| Record bytes | Meaning |
|---|---|
| `0..1` | `u16 nType`, index into the STG `plantBrands` list (`classes/plants/<name>.xml`) |
| `2..5` | `f32 x` (world X) |
| `6..9` | `f32 y` (world Y) |
| `10..13` | `f32 z` (world Z) |
| `14..17` | packed quaternion, 4 bytes |
| `18..20` | not decoded into `Instance` (present in stream) |
| `21` | `u8 scaleByte` |

The 20-byte serialized plant static data is copied into the in-memory
`0x1c`-byte runtime plant record at `+8..+0x1b`; `nType` is at runtime `+6`.
Grass/plant brand names in STG are length-prefixed NUL-terminated strings
(`u16 count` including NUL, max `0x40`).

#### Plant orientation (quaternion)

`00430f50` reads the little-endian dword at static data `+0xc` (record bytes
`14..17`) and calls `00430e20`. Disassembly of `00430e20` shows:

```
b0=byte14, b1=byte15, b2=byte16, b3=byte17
qx = (b2 / 255.0 - 0.5) * 2.0
qy = (b1 / 255.0 - 0.5) * 2.0
qz = (b0 / 255.0 - 0.5) * 2.0
qw = (b3 / 255.0 - 0.5) * 2.0
```

Constants: `0xc56d80 = 255.0`, `0xc56d68 = 0.5`, `0xc56da0 = 2.0`.
`00430f50` normalizes the quaternion (`D3DXQuaternionNormalize`), builds
`D3DXMatrixRotationQuaternion`, applies uniform scale, and writes
`(x,y,z)` into matrix elements `12..14` (D3DX row-major, translation in the
last row). The decoder normalizes the four components before extracting yaw.

#### Plant scale

Both `007a9e80` and `00430f50` compute scale from record byte `21`
(memory `+0x1b` / static `+0x13`):

```
scale = (scaleByte / 255.0) * 3.75 + 0.25      // 0.25 .. 4.0
```

Constants: `0xc56e68 = 0.25`, `0xc56e70 = 3.75`.

#### Plant Media key

`006a1c80` loads `classes/plants/<brand>.xml` and looks up the cached mesh as
`plants/<brand>.x`; `MeshCache` stores it flattened as `plants_<brand>`
(e.g. `plants_pine_a`, `plants_mud_chunk_a`).

### Models (buildings, bridges, poles, props)

`DeserializeSTGModels` at `007bd520`, called from `007bdd80` after the terrain
block table and `mapGeometry`, reads:

1. `u32 numModelBrands`; each brand:
   - `szModelBrand`: `u16 count` (including NUL, max `0x40`) + bytes
   - `aabbLocal`: 24 bytes (6 floats), skipped
   - `tmRootInv`: 64 bytes (16 floats), skipped
2. `u32 numModels`; each placement:
   - `u32 iBrand`
   - `tmWorld`: 64 bytes, 16 little-endian floats in D3DX row-major order

`tmWorld` layout observed in every stage:

```
[ m0  m1  m2  0 ]      rows 0..2 are the local X/Y/Z axes
[ m4  m5  m6  0 ]      times scale/orientation
[ m8  m9  m10 0 ]
[ m12 m13 m14 1 ]      world translation (x,y,z)
```

`m12,m13,m14` give `(x,y,z)`. `scale` is the average length of the three basis
rows (uniform in the supplied stages). `yaw` uses the XZ projection of the
local +Z row (`m8,m10`): `atan2(m8, m10)`.

`00ad1da0` loads `classes/models/<brand>.xml` and resolves the cached mesh as
`models/<brand>.x`; `MeshCache` stores it as `models_<brand>` (e.g.
`models_house`, `models_bridge_dirt`, `models_objective`). DLC archives carry
their own top-level `models_*` / `plants_*` cache entries.

## Yaw convention

Both model matrices (`D3DXMatrixRotationY` / `D3DXMatrixRotationQuaternion`,
row-vector convention) and plant rotations use the same convention. For a
quaternion `(qx,qy,qz,qw)`, the local +Z axis is the matrix row:

```
forward = (2*(qx*qz + qy*qw),
           2*(qy*qz - qx*qw),
           1 - 2*(qx*qx + qy*qy))
yaw = atan2(forward.x, forward.z)
```

For a pure yaw quaternion `(0, sin(t/2), 0, cos(t/2))`, `yaw = t` and local
`+Z` becomes `(sin t, 0, cos t)`. Note `rotate(x,z,theta)` in `src/render.cpp`
maps local +Z to `(-sin theta, cos theta)`, so a renderer using that helper
needs `-yaw` if it follows this convention.

## Sections traversed to reach placements

The two decoders traverse, in STG order:

1. STG game data (`007bc980`): truck records (name, 4-byte `nWheelsSet`,
   64-byte `tm`, addons, trailer, damage, fuel, locked) and `nDriveTruck`.
2. Terrain header (`sizeXZ`, `minXZ`), material pairs, overlay names, grass
   brands (`vbSize` + vertex bytes), plant brand names.
3. Geometric overlays: name, `isWire` byte, curve count. Wire curves have
   `u32 nodeCount` and `nodeCount` 64-byte nodes. Non-wire curves are
   `CURVE_2D` (`00659d30`): 4-byte length, `u32 type` (1: 8 bytes; 2: 24
   bytes; 3: two `SPLINE_1D` records from `00659180`, each `n` plus
   `n>0 ? (2*(n+1)+3*n)*4` bytes).
4. Plant chunks (decoded).
5. Water entries: two length-prefixed strings each.
6. `u32 numBlocksX`, `u32 numBlocksZ`; superblock resources
   `(numBlocksX/2)*(numBlocksZ/2)` (each `u32 size` + bytes); terrain block
   resources `numBlocksX*numBlocksZ` (each `u32 size` + bytes); `mapGeometry`
   `((numBlocksX*7+1)*(numBlocksZ*7+1))*4` bytes.
7. Model brands and model placements (decoded).

Terrain blocks, materials, water names and [locators](locators.md) populate
`Stage`. Static lights, grass placement vertex buffers, and geometric overlays
are not returned.

## Output ordering and validation

`decodeScenery` appends all plant-chunk instances in chunk/record order,
followed by all model placements in STG order. Brand strings are stripped at
their NUL terminator; plant type and model brand indices are bounds-checked;
quaternions are normalized (zero-length throws); model transforms must have a
nonzero finite basis.

## Verified data

All 12 supplied STG files were decoded without error (8 in `Media.zip`;
`level_chernobyl.stg`, `level_proving_chernobyl.stg` and a different
`level_menu.stg` in `ChernobylDLC.zip`; and `level_aftermath.stg` in
`AftermathDLC.zip`):

| Stage | Plants | Models |
|---|---:|---:|
| `level_proving.stg` | 16,988 | 20 |
| `level_coast.stg` | 139,974 | 128 |
| `level_flood.stg` | 224,118 | 85 |
| `level_hill.stg` | 199,881 | 132 |
| `level_plains.stg` | 180,994 | 62 |
| `level_river.stg` | 181,266 | 212 |
| `level_volcano.stg` | 121,140 | 79 |
| `level_menu.stg` (Media.zip) | 4,479 | 13 |
| `level_menu.stg` (ChernobylDLC.zip) | 7,226 | 70 |
| `level_chernobyl.stg` | 117,691 | 4,963 |
| `level_proving_chernobyl.stg` | 29,164 | 601 |
| `level_aftermath.stg` | 123,605 | 356 |

Every emitted `mesh` key (240 distinct across all stages) exists as an entry in
`MeshCache.zip` or the corresponding DLC archive.
