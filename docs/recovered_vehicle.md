# Recovered vehicle-wheel behavior (`src/recovered_vehicle.hpp`)

> Historical note: references to a standalone `src/` C++23 port describe retired code. The recovered constants and behavior remain evidence for the byte-exact decompilation in `decomp/`.

Static recovery from `analysis/Game.dll` (Ghidra pseudocode plus direct `objdump`
verification of `Spintires/Game.dll`). No original code is executed or patched.
All recovered symbols live in `spin::recovered` and use only the C++23 standard
library.

## Evidence map

| Recovered item | Symbol / RVA | Evidence |
|---|---|---|
| Wheel debug/state inspection (`isPointInside`, friction, muddiness, torque type, flags) | `FUN_100a6660` @ RVA `0x000a6660`, size 2602 | `pseudocode/000a6660.c`; disassembly `0x100a6660..0x100a7083`; debug keys at `0x10103dec..0x10103f3c` |
| `suspStressFactor` | `FUN_100a9e70` @ RVA `0x000a9e70`, size 355 | Called at `0x100a6a15`; disassembly `0x100a9e70..0x100a9fd2`; key string `0x10103e5c` |
| Affine transform composition used by `suspStressFactor` | `FUN_1009c170` @ RVA `0x0009c170`, size 758 | Called at `0x100a9f00`; disassembly `0x1009c170..0x1009c465` |
| Steering/control helper context (not reimplemented) | `FUN_1004ee60` @ RVA `0x0004ee60` (steering lever sockets) and `FUN_10093b50` @ RVA `0x00093b50` (control curve names) | Used only to confirm vehicle/steering context |

Debug keys recovered from `.rdata` around `0x10103dec`:
`radius`, `width`, `isRightSided`, `org`, `axleDir`, `wheelDir`, `suspDir`,
`linVel`, `angVel`, `angVelDamped`, `linVelVector`, `suspStressFactor`,
`isPointInside`, `contactFriction`, `waterDepth`, `wetnessCoef`,
`waterVelVector`, `waterColor`, `mudDepth`, `mudCoef`, `torqueType`, `dustCoef`,
`debrisCoef`, `terrainMuddiness`.

Recovered constants (values read from the PE image at the referenced VAs):

| VA | Float value | Use |
|---|---|---|
| `0x10105f7c` | `0.15707963705062866` (`pi/20`, 9 degrees) | sector dead zone |
| `0x100f9f40` | `3.1415927410125732` (`pi`) | opposite-direction dead zone / range bound |
| `0x10105f40` | bit mask `0x7fffffff` | `andps` absolute value in the sector test |
| `0x100fcb74` | `1.0` | clamp upper bound / wet friction override |
| `0x100fce00` | `4.0` | `mudDepth -> contactFriction` gain |
| `0x10105ed0` | `5.0` | `mudDepth -> terrainMuddiness` gain |
| `0x10105e94` | `2^32` | signed-int to unsigned-int float conversion adjustment for `torqueType` |

## Recovered formulas

### 1. Sector test (`compute_is_point_inside`)

Source: `FUN_100a6660`, disassembly `0x100a6a9f..0x100a6b66`.

- `wheelDir` is a `float[3]` at wheel params `+0xbc` (`x=+0xbc`, `z=+0xc4`).
- A reference/velocity vector is read from the wheel wrapper path at
  `0x100a6a1a..0x100a6a9f` (three branches depending on pointers at
  `[object+0xc]+8` and `[object+0x8]+8`; all branches produce a 3-float vector).
- Two `__libm_sse2_atan2` calls (`0x100eac80`) compute
  `atan2(wheelDir.x, wheelDir.z)` and `atan2(ref.x, ref.z)`; SSE `xmm0` is the
  first (`y`) argument.
- `delta = aWheel - aRef`.
- Original `comiss; jbe` tests require `abs(delta) > pi/20` and
  `abs(delta - pi) > pi/20`; otherwise result is `false`.
- `inside = (delta > 0) && (delta < pi)`.
- If `params[+0x70]` (`isRightSided`) is nonzero, invert `inside`
  (`0x100a6b45..0x100a6b54`).
- If `wrapper[+0x13c]` (`angVelDamped`) is strictly negative, invert `inside`
  (`0x100a6b58..0x100a6b66`).

Output is written to debug key `isPointInside` at `0x10103e70` via
`FUN_100962b0` (`0x100a6bb1..0x100a6bb8`).

### 2. Suspension stress factor (`compute_suspension_stress_factor`)

Source: `FUN_100a9e70`; transform composition in `FUN_1009c170`.

- Early return `0` if `bound_neg >= bound_pos` (`0x100a9e9e..0x100a9ea2`, fields
  `+0xa4` and `+0xa8` of `[object+0x10]`), or if `[object+0xc]+8 == 0`.
- Builds matrix `a` from the object at `[object+8]` (`+0xf0` copied as 64 bytes
  when `[+8]` is null, otherwise computed through the call at `0x762d00` using
  `+0xe0`; disassembly `0x100a9eb5..0x100a9ef0`).
- Multiplies `a` by matrix `b` at `[object+0x10]+0x60` via `FUN_1009c170`.
  Exact element formulas verified from disassembly `0x1009c170..0x1009c465`:
  - `out[i*4+j] = a[i*4+0]*b[0*4+j] + a[i*4+1]*b[1*4+j] + a[i*4+2]*b[2*4+j]`
    for `i=0..2`, `j=0..3`.
  - `out[12+j] = a[0*4+j]*b[12] + a[1*4+j]*b[13] + a[2*4+j]*b[14] + a[12+j]`
    for `j=0..3`.
  - `b[15]` is never read. The basis sums use component order 0,2,1 and the translation sums 2,1,0.
- `v[i] = position[i] - out[12+i]`, where `position` is at
  `[object+0xc]+0x140` (first three floats; `+0x14c` is loaded but unused in the
  dot product).
- `dot = sum_{i=0..2} out[axis*4 + i] * v[i]`, with `axis` from byte
  `[object+0x10]+0xae`.
- If `dot > 0`: divide by `bound_pos`; else divide by `bound_neg`.
- If the quotient is `<= 0`, result is `0`; otherwise clamp to `[0, 1]` (`1.0`
  loaded from `0x100fcb74` at `0x100a9f9b`).

`0x100a9ef3` passes `[ebp-0x50]` as the matrix destination. At `0x100a9f10`
the subtraction uses `[ebp-0x20]`, i.e. the fourth row, 48 bytes past the base.
`v` occupies separate space at `[ebp-0x10]`. `axis > 3` is out of bounds and is
rejected as `0` in portable code.

### 3. Contact friction (`compute_contact_friction`)

Source: `FUN_100a6660`, `0x100a6bbd..0x100a6c1e`; debug key `contactFriction`.

```
if (params[+0x118] != 0) return 1.0
v = params->mudDepth (+0xec) * 4.0
return (v > 0) ? min(v, 1.0) : 0.0
```

The `+0x118` byte is named `wet_or_override_flag` in the portable header because
the dump does not label that exact byte; the branch and formula are directly
verified from assembly.

### 4. Terrain muddiness (`compute_terrain_muddiness`)

Source: `FUN_100a6660`, `0x100a6fa1..0x100a6fda`; debug key `terrainMuddiness`.

```
v = params->mudDepth (+0xec) * 5.0
return (v > 0) ? min(v, 1.0) : 0.0
```

### 5. Torque type and flags

- `torqueType`: read as signed int at `params+0x7c`; if negative, `+2^32` is
  added before conversion so the value corresponds to `float(uint32_t)`.
  Verified at `0x100a6e45..0x100a6e9e` (`fild`, conditional `fadd 2^32` from
  `0x10105e94`).
- Wheel flag predicate: `((params[+0x168] & 4) != 0) && ((params[+0x168] & 2) == 0)`,
  verified at `0x100a6f81..0x100a6f9c`.

## Assumptions and limitations

- Field **names** such as `wet_or_override_flag` and the exact gameplay meaning
  of the reference vector feeding `isPointInside` are inferred from contiguous
  debug fields and usage; offsets, constants, and arithmetic are verified.
- Matrix storage is kept as raw 16-float element order; the recovered
  composition is **not** a standard full 4x4 multiply because the original
  ignores the 4th component of the left matrix and `b[15]`.
- All inputs are assumed finite. Some `comiss` edge behavior matches documented
  comparisons, but IEEE NaN corner cases in the original compiler output are not
  claimed to be exhaustively reproduced.
- No claim is made that the debug dump function has gameplay side effects; only
  its computed scalar/boolean fields are recovered as pure functions.
