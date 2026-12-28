# Native decoder evidence

> Historical note: references to a standalone `src/` C++23 port describe retired code. The recovered constants, layouts and format evidence remain reference material for the byte-exact decompilation in `decomp/`.

Addresses below are RVAs in the supplied `SpinTires.exe`. The executable's
SHA-256 is `30a68bf819f9f88e769d3c01b5142b800af918b31037aab35d7ecf23a65c9257`.

## Combine mesh cache

`00670b30` checks the binary version `0x01337b44` (20151108). Cache entries
start with a little-endian 32-bit XML length, followed by the `CombineXMesh`
document and then the version. `decodeModel` walks the frame hierarchy,
collision shapes, optional skin palettes and Direct3D 9 declarations
sequentially. Each nonempty frame supplies the vertex and face counts.
After the eight-byte terminator the vertex buffer is
followed by 16-bit triangle indices. Bounds and all referenced indices are checked.

| Key | Vertex offset | Stride | Vertices | Triangles |
|---|---:|---:|---:|---:|
| `trucks_b131` | 2443 | 36 | 50844 | 50025 |
| `wheels_b131` | 475 | 32 | 3324 | 3181 |

Rigid vertices use their frame-to-world matrix. Skinned vertices use the
palette's inverse bind times the corresponding frame-to-world matrix;
the four weights at byte 28 are BGRA-packed and the four indices at byte
32 are UBYTE4. This yields the bind pose, not dynamic articulation.
[Material groups](mesh-groups.md) bind streams to XML. Material paths
are flattened and remapped to `.dds`.
The decoder reads only the top mip, first face and first slice.

## Stage terrain

The original stage loader `007bdd80` checks `0x01337aec` and calls
`007bad90` to load length-prefixed block resources in row-major order.
`007bb2c0` identifies the material byte, min XZ, size XZ, corner heights,
min/max Y, 48-byte subblock payload and embedded DDS resource. `006ddae0`
copies the top-left 25×25 texels from a 32×32 BGRA map. `006dd6e0` computes
the height from the red-channel residual and bilinear interpolation:

```
u = x / 24
v = z / 24
north = lerp(corner0, corner1, u)
south = lerp(corner3, corner2, u)
height = red / 255 * 16 + lerp(north, south, v)
```

The constants are doubles at VAs `00c56fa0`, `00c56fa8`, `00c56d80` and
`00c56e40`. Each 16-unit square shares its last sample row and column with
neighbors. Proving Grounds starts its block table at byte 11839059 and
contains 32×16 blocks, giving 769×385 samples. The port follows the STG
[spawn](spawn.md) and [scenery](scenery.md) sections to this table and
validates every block position, dimension, length and format. The supplied
maps are centered. `Stage` retains material pairs, overlay masks, a 25×25
extrusion field, 128×128 track/offset bytes and 5×5 water heights per
applicable block. Tread sampling and water shading are approximations.

## Lua

`006cc3c0` registers native callbacks and loads common, truck, mud, water and
events in order. `006fb560` adds game.lua and the camera/water callbacks.
`006cb5c0` dispatches sound playback; `006cb420` bounds the multiplier;
`006cb280` reads it; `006cb1a0` updates the frequency state. The runtime
calls the supplied `PlayEngineSound`, `IsInNeutralGear`, `ProcessEngineFan`
and `ProcessEngineTurbo`. It mixes additional SDL voices for engine load,
fan, turbo, winch and event sounds. `--verify` also exercises `GetAverageAngVel`.

## Checkpoints

The original `SaveUserSave` (`00756c40`) serializes truck transforms, controls,
unlock flags, wheels, addons, fuel, damage, trailer pivots and the active truck.
Objective records use an X,Z float pair and a 32-bit points counter. Modified
mud blocks use a 625-byte extrusion map followed by a length-prefixed texture
written by `D3DXSaveTextureToFileInMemory` (lines 2114–2138).

`src/checkpoint.cpp` implements the native `spin-native-1` format. It matches
the mounted fleet, level and difficulty before restoring, keeps the objective
record layout, and stores the two texture channels directly. It does not import
or overwrite original saves. Trucks resume at rest with the winch detached.
