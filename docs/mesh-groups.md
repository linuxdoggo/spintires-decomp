# Recovered mesh material groups

> Historical note: references to a standalone `src/` C++23 port describe retired code. The recovered constants and layouts remain evidence for the byte-exact decompilation in `decomp/`.

`src/model.cpp` / `src/model.hpp` decode all render streams and separate
collision shapes in the mounted caches. Each stream has `Mesh::groups`:

```cpp
struct MeshGroup {
    uint32_t firstFace;  // first triangle index, zero based
    uint32_t faceCount;  // number of triangles in the group
    uint32_t material;   // local slot, remapped to a Part material by loadPart
};
```

`firstFace`/`faceCount` address triangles (three indices per face), matching the
`indices[face*3 + k]` layout used by the renderer.

## Evidence

Addresses are RVA / absolute VA in the supplied `SpinTires.exe` (SHA-256
`30a68bf819f9f88e769d3c01b5142b800af918b31037aab35d7ecf23a65c9257`), as used in
`docs/formats.md`.

| Item | Address | Evidence |
|---|---|---|
| Cache stream parser | RVA `00670b30` (VA `00a70b30`) | `analysis/SpinTires.exe/pseudocode/00670b30.c`, lines 597-636 |
| Range AttribId validation | RVA `0066fea0` (VA `00a6fea0`) | Checks every range's `AttribId` against mesh material count at object `+0x14` (`piVar3[5]`) |
| XML `MeshParts` material binding | RVA `00672a60` (VA `00a72a60`) | Parses `<Material MeshParts="...">`, resolves frame name + local material index, fills frame mesh material array at `+0x24 + index*4` |
| Default material fill | RVA `0066ee20` (VA `00a6ee20`) | Copies the default material pointer into null local material slots |

### Binary stream layout

After the cache XML and version dword `0x01337b44`, each bone/mesh record has a
name, 64-byte transform matrix, vertex/face counts, mesh-resource name,
material count, bone/skin data, and then the D3DX mesh payload:

1. `u32 rangeCount`
2. `rangeCount * 20`-byte `D3DXATTRIBUTERANGE` records:
   `AttribId`, `FaceStart`, `FaceCount`, `VertexStart`, `VertexCount`
3. `u32 declarationCount`
4. `declarationCount * 8`-byte `D3DVERTEXELEMENT9` entries
5. 8-byte terminator `(stream=255, type=17)`
6. vertex buffer (`vertexCount * stride` bytes)
7. 16-bit triangle index buffer (`faceCount * 3 * 2` bytes)

`decodeModel` walks the records sequentially. Rigid streams take the ranges
above. Skinned streams instead take the material IDs and face spans from
the preceding bone-combination table, with a separate vertex interval and
palette per combination. The decoder validates contiguous face coverage and
complete skinned vertex coverage, and checks triangle indices against vertex
counts. The frame name is read directly from the record header.

### Mapping `AttribId` to the XML material index

`AttribId` is a **local material slot within the mesh/frame**, not necessarily
the XML `<Material>` element order. `00672a60` parses each XML
`<Material MeshParts="...">` attribute as a comma-separated list of
`<frame name> [local index]` tokens (local index defaults to 0 when omitted),
finds the frame by name, and stores that XML material at the local index in the
frame's mesh container. A `<Material>` without `MeshParts` is the default
material; `0066ee20` fills any unassigned local slot with it.

The decoder therefore maps each range `AttribId` as follows:

1. Find the XML `<Material>` element having a `MeshParts` token for the stream's
    frame with local index equal to `AttribId` (exact name match). Its zero-based XML element position is
   the group `material`.
2. Otherwise use the last XML `<Material>` with no `MeshParts` (the default
   material).
3. Otherwise, if the XML has one material, use index `0`. Reject unresolved
   multi-material bindings. Plant billboard frames use separate billboard DDS images.

Geometry confirms this is not a direct `AttribId -> XML order` mapping. In
`trucks_b131_spare`, `AttribId 0` covers a wheel-shaped region
(~`0.30 x 1.14 x 1.14` at `z = -0.59`), and its XML material is index `1`
(`trucks_b131_wheel__d_a.tga`, `MeshParts="addon 0"`); `AttribId 1` covers the
longer mount/body region (~`0.52 x 0.86 x 2.19`) and maps to XML index `0`
(`trucks_b131__d.tga`, `MeshParts="addon 1"`). `trucks_ural_backup_wheel` and
`trucks_c4310_spare` have the same reversed XML ordering. Single-range
`trucks_trailer_tent_cart` and `trucks_trailer_utility_cart` map local slot 0
to XML index `2`.

### Original first-stream survey

- Every supplied truck/wheel cache entry's first textured stream decoded
  successfully: 78 entries have one D3DX range, 11 have multiple ranges
  (`trucks_b131_spare` 2, `trucks_b131_ultilty` 2, `trucks_c4310_spare` 2,
  `trucks_gaz_backup_wheel` 2, `trucks_gaz_utility` 2,
  `trucks_kraz_backup_wheel` 2, `trucks_kraz_roofpack` 2, `trucks_kraz_utility`
  2, `trucks_uaz_trunk` 5, `trucks_ural_backup_wheel` 2,
  `wheels_zil_double_chained` 2).
- A single valid range covering `[0, faces)` is emitted as one group with its
  mapped XML material (which may be nonzero due to `MeshParts`); it is not
  forced to material 0.
- The sequential decoder rejects gaps and overlaps. An empty range table
  defaults to a single `{0, faceCount, 0}` group.

## Limitations

- The cache sometimes exposes a material slot count larger than the D3DX
  range list. For example `trucks_maz7310` has three XML `MeshParts` slots
  (`truck 0..2`) and three local material slots, but only one
  `D3DXATTRIBUTERANGE` (`AttribId 0`, covering all faces). The recovered model
  faithfully reports one group mapped by the rules above; it cannot invent
  per-face splits absent from the range table.
- `loadPart` parses the XML prefix with pugixml. The software renderer uses
  diffuse textures, alpha kill, alpha blending and tinted additive effects.
  Normal/specular maps and the original shader pipeline remain outstanding.
