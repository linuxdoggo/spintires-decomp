# Terrain materials, block channels, mud and overlays

Static analysis only: Ghidra pseudocode under `analysis/SpinTires.exe`, targeted
disassembly of `Spintires/SpinTires.exe`, and read-only parsing of
`Spintires/Media.zip` (all 512 terrain blocks of `levels/level_proving.stg`,
first block at file offset `11839059`). Nothing from the game was executed.
All addresses below are RVA (`functions.tsv` column 1; VA = RVA + `0x400000`).

## 1. STG header material table

Read by `FUN_00bbdd80` (`pseudocode/007bdd80.c`), resolved at runtime by
`FUN_00ae2a60` (`pseudocode/006e2a60.c`).

After the block-grid dimensions/minXZ, the header stores `u32 numMaterials`,
then `numMaterials` entries. Each entry is a pair of length-prefixed names
(`u16 length` including the trailing NUL, then that many bytes; max 0x40).
At runtime each entry occupies `0x90` bytes and is **two `0x48`-byte
`MaterialType` slots back to back**:

| Entry offset | Slot field | XML source |
|---|---|---|
| `+0x00` | slot 0 name `szGrass` (std::string, 0x1c bytes) | STG string 0 |
| `+0x1c` | slot 0 `Texture*` | `Texture` |
| `+0x20` | slot 0 `float WheelTracks` (default `1.0`) | `WheelTracks` |
| `+0x24` | slot 0 `bool IsExtrudable` (default `true`) | `IsExtrudable` |
| `+0x25` | slot 0 `bool GenerateDust` (default `false`) | `GenerateDust` |
| `+0x28` | slot 0 `std::string GrassBrush` (default `""`, 0x1c bytes) | `GrassBrush` |
| `+0x44` | slot 0 `bool NoGrass` (default `false`) | `NoGrass` |
| `+0x48` | slot 1 name `szDirt` (std::string, 0x1c bytes) | STG string 1 |
| `+0x64` | slot 1 `Texture*` | as above |
| `+0x68` | slot 1 `float WheelTracks` | as above |
| `+0x6c` | slot 1 `bool IsExtrudable` | as above |
| `+0x6d` | slot 1 `bool GenerateDust` | as above |
| `+0x70` | slot 1 `std::string GrassBrush` | as above |
| `+0x8c` | slot 1 `bool NoGrass` | as above |

`FUN_00ae25f0` (`pseudocode/006e25f0.c`, disassembly `0xae25f0..0xae26c5`)
contains the XML attribute parsing and defaults above. `FUN_00ae2a60` resolves
each non-empty slot name as `classes/terrains/<name>.xml`, root
`<MaterialType>`; the disassembly calls the parser for slot 0 (base pointer)
and then for slot 1 (`add esi,0x48`).

`level_proving.stg` header (`offset 115`): `numMaterials = 4`:

| Index | Slot 0 (`szGrass`, primary) | Slot 1 (`szDirt`, secondary) |
|---|---|---|
| 0 | `grass` | `forest_bald` |
| 1 | `grass` | `concrete` |
| 2 | `grass` | `dirt` |
| 3 | `moss` | `soil` |

Material XMLs shipped in `Media.zip` (`classes/terrains/`):

| XML | Attributes |
|---|---|
| `beach.xml` | `NoGrass=true`, `Texture=tiles/beach__d_a.tga` |
| `concrete.xml` | `IsExtrudable=false`, `NoGrass=true`, `Texture=tiles/concrete__d_a.tga`, `WheelTracks=0` |
| `dirt.xml` | `GenerateDust=true`, `NoGrass=true`, `Texture=tiles/dirt__d_a.tga` |
| `forest.xml` | `GrassBrush=GrassShort`, `Texture=tiles/forest__d_a.tga` |
| `forest_bald.xml` | `Texture=tiles/forest__d_a.tga` |
| `grass.xml` | `GrassBrush=GrassMessy`, `Texture=tiles/grass__d_a.tga` |
| `moss.xml` | `GrassBrush=GrassMoss`, `Texture=tiles/moss__d_a.tga` |
| `rough.xml` | `GrassBrush=DebrisChunksSparse`, `NoGrass=true`, `Texture=tiles/rough__d_a.tga` |
| `soil.xml` | `GrassBrush=DebrisChunksSparse`, `Texture=tiles/soil__d_a.tga` |

So the primary texture is the STG `szGrass` slot (`+0x1c`) and the secondary
texture is the STG `szDirt` slot (`+0x64`). Shader global names confirm this:
`Terrain.fx` declares `g_txGrass`, `g_txDirt`; `Mud.fx` declares
`g_txBaseGrass`, `g_txBaseDirt` (`FUN_00bdca20`, `FUN_00bdcbf0`).

### Overlay brands (`classes/overlays/*.xml`)

Read into a separate table (`u32 numOverlays` follows the materials), entry
stride `0x54`. The first `0x48` bytes use the same `MaterialType` layout/parser
(`Texture`, `WheelTracks +0x20`, `IsExtrudable +0x24`, `GenerateDust +0x25`,
`GrassBrush +0x28`, `NoGrass +0x44`), plus:

- `+0x48` `TextureHM*` from `TextureHM` (optional height map texture)
- `+0x4c` `float` = `(texHeight / texWidth) * 2.0`
- `+0x50` `float` = `0.02`

`level_proving.stg` has 4 overlays: `asphalt_road`, `dirt_road`, `grass_road`,
`dirt_path`. Shipped XML attributes (abridged): `asphalt_road`/`asphalt_road_double`
have `WheelTracks=0`, `IsExtrudable=false`; `dirt_road`/`grass_road`/
`dirt_path` have `GenerateDust=true`, `Texture`, `TextureHM`; `grass_road`
has `FlattenPart=1`, `RemoveTint=true`; geometric overlays (`cliff_*`,
`pole_wires*`, `roots`, `asphalt_border`) have `OverlayType="GeometricConform"`
or `"GeometricWire"` instead of a texture.

## 2. Serialized terrain block (confirmed against all 512 blocks)

`FUN_00bbb2c0` (`pseudocode/007bb2c0.c`). The `u32` at block start is the
byte size of the block **excluding that size field**; the next block begins at
`pos + 4 + size`.

| Offset in payload (after size) | Size | Field |
|---|---|---|
| `+0x00` | 1 | `u8 materialIndex` into the `0x90`-byte table |
| `+0x01` | 16 | 4 × f32: `minX, minZ, sizeX, sizeZ` |
| `+0x11` | 16 | 4 × f32 `cornerHeights`: `(minX,minZ)`, `(maxX,minZ)`, `(maxX,maxZ)`, `(minX,maxZ)` (`006dd6e0.c` lines 36–37 interpolate 0→1 and 3→2) |
| `+0x21` | 8 | 2 × f32 `minY, maxY` |
| `+0x29` | 48 | 16 subblocks × 3 bytes |
| `+0x59` | 4 | `u32 baseDdsSize` (4224 on all 512 proving blocks) |
| `+0x5d` | n | base DDS (`32x32` A8R8G8B8) |
| next | 1 | `u8 overlayIndex` (`0xff` = none) |
| if overlay | 16 | 4 dwords copied to block `+0xa4..+0xb0` |
| if overlay | 4+n | `u32 size` + overlay DDS (16x16, 1152 bytes in proving) |
| next | 1 | `u8 isMud` |
| if mud | 625 | `u8 extrudeMap[25][25]` |
| if mud | 32768 | 128×128 texels × 2 bytes (`bTracks`, `bHeightOffset`) |
| next | 1 | `u8 isWater` |
| if water | 1 | `u8 nType` |
| if water | 4+n | `u32 size` + water DDS (32x32, 4224 bytes in proving) |
| if water | 200 | 50 × f32 ("vertices" in reader) |
| if water | 192 | 48 × f32 ("subs" in reader) |
| next | 4 | `u32 numInstances` + that many `u32 plantIndex` |
| next | 4 | `u32 numSplineSegments` + `numSplineSegments * 6` bytes (`u16 nType, u16 nCurveIndex, u16 nSegment`) |
| next | 4 | `u32 numGrassChunks` + `numGrassChunks * 70` bytes (below) |
| last | 16 | 4 × f32 `fSoundForest, fSoundWater, xzSoundWaterOffset.x, .y` |

Parsing every one of the 512 blocks in `level_proving.stg` with this layout
(including the 70-byte grass chunk stride) consumes each block's declared
`size` exactly (0 leftover bytes).

### 48-byte subblock array

`TERRAIN_BLOCK::SUBBLOCK` is stored as 16 subblocks in 3 bytes each, i.e. a 4×4
grid over the 16×16 block (4×4 world units/subblock). Only byte `+1` of each
3-byte record is used in proving data:

- bit `0x10`: subblock contains mud (`isMud == 1` in 68 of 121 mud-only blocks; when present every nonzero value is a subset of `0x10|0x20`)
- bit `0x20`: subblock contains water
- `0x30`: both

Across all 512 blocks, `(isMud, isWater)` matched the presence of bits
`0x10`/`0x20` in the 16 entries with zero mismatches. All 48 bytes are zero
when neither mud nor water is present.

### Plant instances and grass chunks

- `numInstances` plant indices are passed to `FUN_0043a040`; the returned
  object has flag bit 2 (`0x04`) set at `+2` and is registered through
  `FUN_0043c590`. These are per-block plant instances, separate from grass
  chunks.
- Each serialized grass chunk is 70 (`0x46`) bytes: `u16 nBrand`,
  `u32 nFirstInstance` at `+2` (unaligned), then 64 bytes at `+6..+0x45`
  (per-chunk instance data). Proving blocks have 7 or 8 chunks with brands
  `0..6` / `0..7`. (Reader allocates with stride `0x48`, but stream stride is
  70 bytes; 70-byte parsing is what makes block sizes close exactly.)

### Water block payload

When `isWater=1`: `nType` byte (0 or 1 in proving), texture DDS (32×32 RGB(A)),
then 50 floats and 48 floats. Runtime object (`400` bytes) stores texture
pointer at `+0`, `nType` at `+4`, the 50 floats at `+8`, and the 48 floats at
`+0xd0`.

## 3. Base DDS block map: per-texel channels

DDS header pixel format: uncompressed `D3DFMT_A8R8G8B8` (`flags=0x41`,
`bitCount=32`, masks R `0x00ff0000`, G `0x0000ff00`, B `0x000000ff`,
A `0xff000000`). In file/memory byte order each texel is `[B, G, R, A]`.
DDS size is `128 + 32*32*4 = 4224`; only the top-left **25×25** texels are
used. The remaining 7-pixel border is padding (`B = 0xff` observed on all 512
blocks).

`FUN_00addae0` locks the DDS texture and copies the 25×25 texels into the
block's CPU `texel[25][25]` array at `+0xbc` (stride `+0xc0 = 25`, dims
`+0xbc..+0xc0`/`+0xc4 = 25`). Confirmed channel meanings:

| Byte / channel | Meaning | Evidence |
|---|---|---|
| byte 2 / **R** | Height offset `0..16` world units. `FUN_00add6e0` builds render-height grid `+0xcc` as `cornerHeights bilinear + (R/255)*16.0` (double constant VA `0xc56e40`). Matches `minY/maxY` (block 0: `34.59375..42.75`, `minY + 131/255*16 ≈ 42.81`). | `006dd6e0.c` |
| byte 1 / **G** | Primary↔secondary material blend mask. `t = clamp((G/255 - 0.1) / 0.8, 0, 1)` (`255.0` @ `0xc56d80`, `0.1` @ `0xc56de0`, `0.8` @ `0xc57028`). `t=0` uses slot 0 ("Grass"), `t=1` uses slot 1 ("Dirt"). | `006dde90.c`, disasm `0xade0df..0xade0eb` |
| byte 3 / **A** | Per-texel **mud mask/amount**. Zero on every non-mud block; nonzero only when `isMud=1`. `FUN_00ac26e0` updates it in both the CPU array and the D3D texture using max(old, brushValue) for a 3×3 stamp; padding border is 0. | `006c26e0.c`; all proving blocks |
| byte 0 / **B** | Per-texel surface/particle attenuation mask. Present on all blocks. `FUN_00b923e0` samples it as `t = clamp((B/255 - 0.2) / 0.6, 0, 1)` (`0.2` @ `0xc56ea8`, `0.6` @ `0xc56ee0`) and scales wheel/terrain particle quantity by `(1-t)*0.25 + 0.05` (`0.25` @ `0xc56e68`, `0.05` @ `0xc57118`). CSV data shows it is not slope (correlation with local height gradient ranges negative to weakly positive); treat it as a baked surface-cover/vegetation-like mask used for particle attenuation and likely shader blending. | `007923e0.c` |

The 25×25 texel grid is updated at runtime (G and A are written by mud/track
code; A also written back to the D3D base texture), so a renderer should treat
these channels as live, not immutable file data.

### Material sample (`FUN_00adde90`)

For a world position, `FUN_00adde90(block, outDust, outIsExtrudable, outTracks)`
bilinearly samples the 25×25 grid, computes `t` from **G** as above, and blends
the two material slots of the block's material entry:

- `outDust` (`param_1` → wheel `+0x120`, debug key `dustCoef`) =
  `lerp(slot0.GenerateDust ? 1:0, slot1.GenerateDust ? 1:0, t)`
- `outIsExtrudable` (`param_2` → wheel `+0x124`, debug key `debrisCoef`) =
  `lerp(slot0.IsExtrudable ? 1:0, slot1.IsExtrudable ? 1:0, t)`
- `outTracks` (`param_3` → wheel `+0x11c`) =
  `lerp(slot0.WheelTracks, slot1.WheelTracks, t)`

Then, if `overlayIndex != 0xff`, `FUN_00adde90` bilinearly samples the 16×16
overlay mask and computes `o = clamp((maskByte/255 - 0.1) / 0.8, 0, 1)`, and
blends all three outputs toward the overlay brand's `WheelTracks`,
`IsExtrudable`, and `GenerateDust` by `o`.

Call chain: `FUN_00aab100` (`006ab100.c`) writes the outputs to wheel fields
`+0x120/+0x124/+0x11c`; `Game.dll` `FUN_100a6660` reads `+0x120` as
`dustCoef` and `+0x124` as `debrisCoef`. `WheelTracks=0` (concrete/asphalt)
disables track deposition; `IsExtrudable=false` disables soft-terrain
extrusion/track cutting; `NoGrass=true` keeps grass/plants off that material.

## 4. Overlay layer and 16×16 overlay mask

If `overlayIndex != 0xff`, the block stores the overlay DDS (16×16 A8R8G8B8)
at runtime `+0x94` and extracts its **R channel** (byte `+2` of each texel)
into a `u8[16][16]` mask at `+0x98` (`+0x9c/+0xa0 = 16`), via
`FUN_00add9e0` (`006dd9e0.c`). The same R channel is read in `FUN_00adde90`
for the overlay blend weight. The 4 dwords before the DDS (`+0xa4..+0xb0`) are
kept as overlay transform/parameter data (`g_vOverlayTcData` in `Terrain.fx`,
`g_vBaseOverlayTcData` in `Mud.fx`).

Shader globals from the embedded FX registration strings:

- `Terrain.fx` (`FUN_00bdca20`): `g_txBlockMap`, `g_txOverlayMap`,
  `g_txOverlay`, `g_txOverlayHM`, `g_vOverlayTcData`, `g_vBlockPosData`,
  `g_vBlockHeights`, `g_vParallaxScale`, `g_txGrass`, `g_txDirt`.
- `Mud.fx` (`FUN_00bdcbf0`): `g_vBaseBlockPosData`, `g_vBaseOverlayTcData`,
  `g_vBaseBlockHeights`, `g_vBaseParallaxScale`, `g_vSubBlockPosData`,
  `g_aWheelsPalette`, `g_txMudMap`, `g_txMudDiffuse`, `g_txMudNoise`,
  `g_txFlatMudDiffuse`, `g_txBlockMap`, `g_txBaseOverlayMap`,
  `g_txBaseOverlay`, `g_txBaseOverlayHM`, `g_txBaseGrass`, `g_txBaseDirt`.
- `MudCompute.fx` (`FUN_00bdcbc0`): `g_txBlockMap`, `g_txMudMap`,
  `g_vParams1..3`.
- `WheelTrackCompute.fx` (`FUN_00bdcd80`): `g_txBlockMap`, `g_txOverlayMap`,
  `g_txOverlay`, `g_vOverlayTcData`, `g_vBlockPosData`, `g_txGrass`,
  `g_txDirt`.
- `Plants.fx` (`FUN_00bdd580`), `LightMapComputeNight.fx` (`FUN_00bdd790`)
  also sample `g_txBlockMap`/`g_vBlockHeights`.

`g_txGrass`/`g_txDirt` correspond directly to the primary/secondary
`MaterialType` textures; G controls their blend. `g_txBlockMap` is the base
32×32 DDS; `g_txMudMap` is the 128×128 mud texture described next.

## 5. Mud fields (`isMud == 1`)

`isMud=1` on 134 of 512 proving blocks; every such block has nonzero base-DDS
A-channel data. The flag gates two per-block arrays:

### 5.1 25×25 byte `extrudeMap` (625 bytes, block `+0xd8`)

- Runtime dims `+0xdc = 25`, `+0xe0 = 25`; `+0xd8` = pointer.
- Values are 0..255; world-space height contribution = `byte/255 * 1.24`
  (double `1.2400000095` at VA `0xc56e00`), bilinearly interpolated.
  `FUN_00ade450` returns terrain height from the `+0xcc` grid and writes the
  interpolated mud displacement to its optional out pointer.
- Wheel/track deformation writes this map in `FUN_00ade9b0`
  (`006de9b0.c`) via `FUN_00addd40`, using up to four bilinear taps; it combines
  material `IsExtrudable` (`+0x24`/`+0x6c`), G-channel thresholds (0.2..0.8
  window), and existing byte values. This is the CPU gameplay/deformation
  height map.

### 5.2 128×128×2-byte mud texel stream → D3D texture (block `+0xe4`)

For each of 128×128 texels row-major the STG stores 2 bytes:

1. `u8 bTracks`
2. `u8 bHeightOffset`

The runtime creates a 128×128 `D3DFMT_A8R8G8B8` dynamic texture
(`D3DXCreateTexture(128,128,1,0,0x15,1)`) and fills each pixel as:

| Memory byte | Channel | Value |
|---|---|---|
| 0 | B | `0x80` |
| 1 | G | `0x80` |
| 2 | R | `bHeightOffset` |
| 3 | A | `bTracks` |

Equivalently `D3DCOLOR = (bTracks << 24) | (bHeightOffset << 16) | 0x8080`.
Disassembly range `0xbbbc8b..0xbbbd54` (RVA `0x7bbc8b..0x7bbd54`) inside `FUN_00bbb2c0`.
This texture is `g_txMudMap` in `Mud.fx`/`MudCompute.fx`; `bTracks` (alpha) is
the wheel-track intensity layer and `bHeightOffset` (red) the fine mud
displacement layer. The 25×25 `extrudeMap` and the 128×128 mud texture are
separate data; both are serialized per muddy block.

## 6. Rendering checklist / semantics summary

1. Material index selects a 0x90-byte pair: slot 0 = primary (`szGrass`) and
   slot 1 = secondary (`szDirt`). Load each slot's `Texture` (`+0x1c`/`+0x64`)
   and flags as in section 1.
2. Upload the 32×32 base DDS as `g_txBlockMap`; sample only its 25×25
   top-left region. R = height delta (`*16`), G = primary/secondary blend
   (`(G/255-0.1)/0.8`), B = surface/particle mask (0.2..0.8 window), A = mud
   mask.
3. If overlay index is valid, bind the 16×16 overlay DDS/mask selected from
   the overlay table; overlay weight uses the same `(R/255-0.1)/0.8` mapping.
4. If `isMud`, bind the 128×128 mud map (R=`bHeightOffset`, A=`bTracks`,
   G=B=0x80) and optionally use the 25×25 `extrudeMap` (`byte/255*1.24`) for
   deformation.
5. `cornerHeights` are bilinearly interpolated over the 25×25 grid plus the
   R-channel delta; `minY/maxY` enclose the resulting heights.
6. There is no slope-driven material field in the block: primary/secondary
   material selection is the G-channel mask, not terrain slope. The 48-byte
   `subBlocks` array is a 4×4 per-subblock flag grid (`0x10` mud, `0x20`
   water), not slope data.
