# Automatic and manual gear-selector logic

> Historical note: references to a standalone `src/` C++23 port describe retired code. The recovered constants and behavior remain evidence for the byte-exact decompilation in `decomp/`.

Recovered from `Spintires/Game.dll` (image base `0x10000000`) and
`Spintires/SpinTires.exe` (image base `0x400000`), verified against
`analysis/Game.dll/pseudocode/000ac430.c`, `000aa520.c`, `000aa840.c`,
`000aad50.c`, `000aadc0.c`, `000a9dc0.c`, `000aa9b0.c`, `000aa080.c`,
`000aae30.c`, the corresponding disassembly, and the
`SpinTires.exe` gearbox/input functions listed below. All RVAs are
module-relative.

This fills the selector gap left in `docs/drivetrain.md`. The formulas already
implemented in `src/drivetrain.hpp` (`gear_window`, `engine_load_target`,
`engine_rpm_smooth`, `shift_duration_seconds`) are not repeated except where
the selector depends on them.

## Summary of the active architecture

`SpinTires.exe` has its own original `Motor` vtable at VA `0x00c52fcc`
(constructor `RVA 0x006a5f50`) with entries:

| slot | VA | RVA | role |
|---:|---:|---:|---|
| 0 | `0x00509c90` | `0x00109c90` | scalar deleting destructor |
| 1 | `0x005951c0` | `0x001951c0` | returns 0 |
| 2 | `0x00aa6010` | `0x006a6010` | original per-step motor/engine/gear update |
| 3 | `0x00aa5de0` | `0x006a5de0` | wheel-list serialization helper |
| 4 | `0x004012d0` | `0x000012d0` | vtable helper |
| 5 | `0x00aa44c0` | `0x006a44c0` | no-op |
| 6 | `0x00509c80` | `0x00109c80` | vtable helper |

`Game.dll` patches this vtable at startup:

- `Game.dll:RVA 0x0004fae4` writes `0x100aafc0` to exe slot `0x00c52fd8`
  (`vtable[3]`), replacing `0x00aa5de0`.
- `Game.dll:RVA 0x000504fb` writes `0x100aa9b0` to exe slot `0x00c52fd4`
  (`vtable[2]`), replacing `0x00aa6010`.

Therefore the **active** simulation path is `Game.dll:RVA 0x000aa9b0`, which
uses `Game.dll:RVA 0x000ac430` and `0x000aa520` for gear selection. The exe's
original `RVA 0x006a6010` / `0x006a44d0` selector is pre-hook/legacy code
(summarized in section 9). The on-screen gearbox lever and joystick manual
gearbox live in `SpinTires.exe` and override the active `Game.dll` selector by
writing the shared `Motor` object fields directly.

## 1. Shared object fields used by the selector

`M` is the `Motor` object (exe `Q+0x0c`); `M+0x18` is the owning vehicle/actor
`V`. `Wh` is a wheel object (`[wheelComponent+0x138]`).

| offset | type | meaning / selector use |
|---|---|---|
| `M+0x1c` | float | engine/torque state; passed as `abs()` to `000aa120` by `000ab100` |
| `M+0x20` | float | signed normalized vehicle speed. **Sign convention: negative = moving forward, positive = moving backward** (confirmed in exe `RVA 0x00717c50`: accelerate action decreases it; brake action increases it; `Game.dll` `000aa120` branches also match this). |
| `M+0x24` | float | throttle/lever factor used by `000aa840`, `000ab100`, `000ab780` (see section 8) |
| `M+0x2a` | byte | drive-mode-2 / AWD flag; when nonzero, wheel kind 2 is included with kind 1 |
| `M+0x2b` | byte | **automatic-selector enable / normal-orientation flag** (not only a reverse sign). `1` = normal/automatic, `0` = `000ac430` does nothing. Set by the exe manual overrides. |
| `M+0x48`, `M+0x4c` | `float*` | gear `AngVel` vector begin/end; layout `[Reverse, gear1..gearN, HighGear]`, last slot = HighGear |
| `M+0x54` | int32 | current selector: `-1` reverse, `0` neutral, `1..count-1` forward; `count-1` is HighGear |
| `M+0x70` | float | wheel/terrain accumulator reset by `000aa9b0` |
| `M+0x74` | float | engine throttle/output factor written by `000aa120` |
| `M+0x78`, `M+0x7c` | float | idle/choke engine state used by `000aa120` |
| `M+0x80` | float | damage/performance torque multiplier |
| `M+0x84` | float | `clutchGrip` (exported by Lua bridge `0008ecf0`, overwritten by exe every frame) |
| `M+0x88` | float | neutral/start/shift-lock timer, decremented by `dt` at the top of `000ac430`; set to `0.25 s` by `aad50` on every commit and by neutral→gear1 |
| `M+0x8c` | float | pending shift timer |
| `M+0x90` | int32 | previous desired gear, carried across steps |
| `V+0x3e0` | float | engine/choke-related state checked by `000aa120` and manual HUD hint |
| `V+0x3e4` | float | base engine load (`baseLoad`) |
| `V+0x3fc` | byte/bitfield | bit 0 used by idle/choke and HUD hint |
| `V+0x4ec` | `EngineState*` | `+0x1a` engine state byte, `+0x1c` torqueFactor, `+0x20` rpmRatio, `+0x24` accumulator |

Important correction to `docs/drivetrain.md`: `M+0x2b` was described as a
reverse-orientation byte. In the selector it is the master **auto-mode flag**:
the exe clears it to `0` in both manual gearbox paths and restores it to `1`
for automatic mode. It is also checked by `000aa120`, `000ab100`/`000ab780`,
`000aa9b0` and Lua export `0008ecf0` to distinguish automatic reverse (`-1`
with `M+0x2b != 0`) from manual reverse (`-1` with `M+0x2b == 0`).

## 2. Per-step caller `Game.dll:RVA 0x000aa9b0`

`000aa9b0(this=M, ctx)` is the hooked `Motor` update (dt is `*(float*)(ctx+8)`).
For the selector it does the following, after wheel torque/terrain work and
before engine torque application:

1. If `gears.empty()`: calls `000ac340(M)` and returns. Selector is not run.
2. Computes two scalar speeds from `speed = M+0x20`:

```text
autoReverse = (M+0x54 == -1 && M+0x2b != 0)

alignedSpeed   = autoReverse ? max(speed, 0)    : max(-speed, 0)   // positive in selected gear's intended direction
wrongWaySpeed  = autoReverse ? max(-speed, 0)   : max(speed, 0)    // positive when moving opposite to selected gear

// alignedSpeed^3 is passed to 000ab100/000ab780 (engine torque path).
// wrongWaySpeed is passed as ac430's first argument:
000ac430(wrongWaySpeed, dt)
```

   With the sign convention above: forward motion has `speed < 0`, so in a
   forward gear `alignedSpeed = -speed > 0` and `wrongWaySpeed = 0`; rolling
   backward in a forward gear gives `wrongWaySpeed = speed > 0`. In automatic
   reverse, reversing gives `alignedSpeed = speed > 0`, while moving forward
   gives `wrongWaySpeed = -speed > 0`.
3. Calls `0008f090(V)` (damage/performance state; not selector logic).
4. Reads `state = *(byte*)(V->engineState + 0x1a)`. If `state` is 1 or 2 it
   calls `000ab100(M, alignedSpeed^3, dt)`, otherwise
   `000ab780(M, alignedSpeed^3, dt)`. Both call `000ac080` (gear window) and
   `000aa120` (engine load target/rpm smoothing).

## 3. Automatic selector state machine `Game.dll:RVA 0x000ac430`

Signature: `void FUN_100ac430(float wrongWaySpeed, float dt)`, `this` in ESI
(the exe passes `EAX = M`; `Game.dll` keeps `ESI = M` inside the function).

### 3.1 Preconditions and timer

```text
M->timer88 = max(0.0f, M->timer88 - dt);          // always runs, even when disabled
if (gears.empty() || M->autoFlag2b == 0) return;  // manual mode / no gear table
```

The guard uses `(end-begin) & ~3 != 0`, i.e. `gears.size() >= 1`, and
`*(byte*)(M+0x2b) != 0`.

### 3.2 Neutral start (`M->gear54 == 0`)

```text
if (gearCount <= 1) { log "Game| Invalid shifting desired %d, max %d\n"; int3; }
M->gear54  = 1;
M->timer88 = 0.25f;       // 0x10105f64
return;
```

- The count check is `((end-begin) & 0xfffffffc) <= 4`, i.e. `count <= 1`
  (not `count < 5` as the decompiler's warning suggested). A two-gear truck
  (`count == 2`) passes this check.
- This path does not change `M+0x8c` or `M+0x90`; it sets selector directly
  and returns. The first gear is always `1` (forward first gear).

### 3.3 HighGear special path (`M->gear54 == gearCount - 1`)

```text
int target = autoSelectGear(M, dt);   // 000aa520(dt)
M->desired90 = target;
commitGear(M, target);                // 000aad50(EAX=target)
return;
```

- Before `autoSelectGear` the original calls `000aae30(M, 0, 0)` and discards
  its return value; that helper is read-only and has no selector side effect.
- **No shift timer is consulted or set on this path.** Leaving HighGear is
  committed immediately. `commitGear` still sets `M->timer88 = 0.25f`.
- If `autoSelectGear` returns `count-1` again, the commit is a no-op write of
  the same selector value (still resets `timer88` to `0.25`).

### 3.4 Reverse / forward direction logic

```text
int cur = M->gear54;
int target = cur;

if (cur == -1) {
    // Only reached with M->2b != 0 (automatic reverse).
    if (wrongWaySpeed > 0.01f && directionChangeAllowed(M, cur)) {
        target = 1;                       // moving forward while in reverse -> request forward 1
    } // else target stays -1
} else {
    // Forward gear (1..count-2; count-1 handled in 3.3)
    if (wrongWaySpeed <= 0.01f) {
        // stopped, or moving in the selected forward direction
        (void)000aae30(M, 0, 0);          // read-only call, result discarded
        target = autoSelectGear(M, dt);   // 000aa520(dt)
    } else {
        // moving backward while a forward gear is selected
        if (directionChangeAllowed(M, cur)) {
            target = -1;                  // request reverse
        } // else target stays cur
    }
}
```

- Threshold is `0.01f` at `0x10105e88` (same constant as the rpm fall rate).
- `autoSelectGear` only returns candidates `1..count-2` or the current gear;
  it never returns `-1` or `0`.
- Direction-change safety gate `FUN_100aadc0` (RVA `0x000aadc0`): loops over
  all wheels `V->wheels` (`V+0x144..V+0x148`) and returns `true` iff **every**
  wheel passes `FUN_100a9dc0(wheel, arg)` where
  `arg = (M->gear54 != -1)`. An empty wheel list returns `true`.
- `FUN_100a9dc0` (RVA `0x000a9dc0`) takes `Wh` in EAX and `arg` on stack.
  Let `w = Wh->angVel` (`Wh+0xe0`), `rSum = ([Wh+0xc]->+0x10->+0x10) +
  ([Wh+0xc]->+0x10->+0x14)`, `slipOk = (!(Wh->flags168 & 4) &&
  Wh->f15c <= Wh->f154)`. It returns:

```text
if (arg != 0) {                 // current gear is forward: forward -> reverse request
    if (w > 1.0f) return false;
    if (slipOk) return true;
    return (rSum * w <= 0.5f);
} else {                        // current gear is reverse: reverse -> forward request
    if (w < -1.0f) return false;
    if (slipOk) return true;
    return !(rSum * w < -0.5f); // true when rSum*w >= -0.5
}
```

  Note the asymmetric named thresholds (`+1.0`, `+0.5` for the `arg != 0`
  branch; `-1.0`, `-0.5` for the `arg == 0` branch) and the `flags168 bit 2`
  (`0x4`) slip override. Field meanings beyond offsets are inferred (wheel
  angular speed / radius terms).

### 3.5 Timer update, desired gear, and commit

After choosing `target`, `cur = M->gear54`, `old = M->desired90`:

```text
bool sameCategory =
       (old <  cur && target <  cur) ||
       (old == cur && target == cur) ||
       (old >  cur && target >  cur);

if (!sameCategory) {
    if (target == -1 || cur == -1) M->timer8c = 0.5f;   // 0x100fb758
    else if (target < cur)          M->timer8c = 0.75f; // 0x10106064
    else                            M->timer8c = 1.5f;  // 0x100fca00
}
M->desired90 = target;
if (target != cur) {
    if (M->timer8c <= 0.0f) {
        commitGear(M, target);      // 000aad50
        return;
    }
    M->timer8c -= dt;
}
```

Details verified from disassembly `0x100ac554..0x100ac5db`:

- The "same category" skip condition is exactly the three cases above; it is
  how the original avoids resetting the timer while a pending target remains
  on the same side of the current gear across frames.
- Because of this rule, if `old == cur` and `target != cur` the timer is set
  fresh. If `old` and `target` are both on the same side of `cur`, the
  existing timer is preserved. If `target == cur` while `old != cur`, the
  timer can still be rewritten to `1.5 s` even though no shift occurs.
- Duration selection tests reverse first: **any** shift where either
  `target == -1` or `cur == -1` uses `0.5 s`, even if it is otherwise an
  upshift/downshift. Otherwise `target < cur` is `0.75 s`, else `1.5 s`
  (including `target == cur` when the timer block runs).
- The commit test is `timer8c <= 0`. If `timer8c > 0`, `dt` is subtracted and
  the shift remains pending; `M+0x90` already holds `target`. On the next step
  the same `target` from `autoSelectGear` preserves the timer via the
  category rule, and commit happens on the first call where the timer is
  `<= 0` before subtracting.
- `commitGear(M, EAX=gear)` at RVA `0x000aad50`:
  - if `gear < 0`: `M->gear54 = -1`, `M->timer88 = 0.25f`, return;
  - if `gear < gearCount`: `M->gear54 = gear`, `M->timer88 = 0.25f`, return;
  - otherwise logs `Game| Invalid shifting desired %d, max %d\n` and `int3`.
  - It does not clear `timer8c`; it remains `<= 0` after the commit.

## 4. Automatic gear scoring `Game.dll:RVA 0x000aa520`

`FUN_100aa520(float dt)` uses `ESI = M` (called with ESI still holding the
Motor). It returns only a forward candidate or the current selector.

### 4.1 Wheel/chassis traction scalar and demand

Let `powered(Wh) = (Wh->kind7c == 1) || (M->2a != 0 && Wh->kind7c == 2)`.

```text
sum1 = 0.0f; sum2 = 0.0f;
for each wheel Wh in V->wheels (V+0x144..V+0x148):
    if (powered(Wh)) {
        B   = *(void**)(Wh + 0x80);
        idx = *(int*)(B + 0x60);
        arr = *(float**)(B + 0x28);
        X   = arr[idx * 4];                          // 16-byte stride, first float
        C   = *(int*)(Wh + 0xc);
        F   = *(int*)(C + 0x10);
        rSum = *(float*)(F + 0x10) + *(float*)(F + 0x14);

        sum1 += (*(float*)(Wh + 0x180) - X * dt) / rSum;

        coef = *(float*)(C + 0x1ac);
        sum2 += *(float*)(Wh + 0x128) + (coef == 0.0f ? 0.0f : 1.0f / coef);
    }

P = *(int*)(*(int*)(V + 0x08) + 0x150);              // chassis/physics object
scale = *(float*)(P + 0x14c);
dot = scale * (((P+0x140) - (P+0x130)) * (P+0xf0)
             + ((P+0x144) - (P+0x134)) * (P+0xf4)
             + ((P+0x148) - (P+0x138)) * (P+0xf8));
// P+0x14c - P+0x13c is computed into local_30[3] but not used by the 3-term dot loop.

radiusSum = FUN_100aa080(M);                         // see 4.3, -1.0f if no powered wheel
traction  = clamp((dot * sum2 + 0.25f * sum1) / (radiusSum * sum2),
                  -18.5f, +18.5f);                   // -18.5: 0x10105fec, +18.5: 0x10105fe8
demand    = (sum1 / dt) * -1.2f;                     // 0x10106230 = -1.2f
```

All arithmetic is float32 in the original; there is **no zero guard** on
`dt`, `sum2`, or `radiusSum` (divide-by-zero yields inf/NaN, and comparison
semantics are the x86 SSE ones).

### 4.2 Candidate loop

```text
int bestGear  = M->gear54;
float bestScore = demand;
int maxCandidate = gearCount - 2;                    // edi = (end-begin)/4 - 2

for (int g = 1; g <= maxCandidate; ++g) {            // candidate -1 and HighGear are never scored
    float maxTorque = 0.0f;
    float ang = gears[g];
    if (ang > 0.0f) {
        if (g == gearCount - 1) {                    // unreachable for g <= count-2
            maxTorque = M->torque * 1.25f;           // 0x10105f54
        } else {
            float scale = max(1.0f, ang * 0.5f);     // 0.5: 0x100fb758, 1.0: 0x100fcb74
            maxTorque = M->torque / sqrtf(scale);    // M->torque = XML <Motor Torque>
        }
    }
    float score = FUN_100aa840(M, g, traction) * maxTorque;
    if (score > bestScore) {                         // strict '>' (jbe skips)
        bestScore = score;
        bestGear  = g;
    }
}
return bestGear;
```

- If `gearCount - 2 < 1` (count <= 2) the loop is skipped and the current
  selector is returned unchanged.
- `FUN_100aa840` receives the clamped traction value in XMM3 as its "speed"
  argument; candidate `maxTorque` duplicates the regular gear window formula.
- Note that `bestGear` is initialized to the current gear, which may be
  `count-1` (HighGear) when called from section 3.3. The loop never scores
  reverse (`-1`) or HighGear (`count-1`).

### 4.3 Torque-factor curve `Game.dll:RVA 0x000aa840`

`FUN_100aa840(M, gear, x)` returns a dimensionless factor for a speed-like
argument `x` (in `000aa520`, `x = traction`). `x` is first clamped to
`max(x, 0.0f)`.

```text
if (x <= 0.0f) x = 0.0f;

float lo = 0.0f, hi = 0.0f, ang = 0.0f;
if (gear != 0) {
    ang = gears[(gear == -1) ? 0 : gear];       // original has int3 bounds checks
    if (ang > 0.0f) {
        if (gear == gearCount - 1) {            // HighGear
            lo = 0.4f;                          // 0x10105fd0
            hi = ang + 2.0f;                    // 0x100fcd18
        } else {
            lo = ang * 0.5f - 2.0f;             // 0x100fb758, 0x100fcd18
            hi = ang * 2.0f + 5.0f;             // 0x100fcd18, 0x10105ed0
        }
    }
}

float f;
if (lo > x) {
    f = 0.1f;                                   // 0x100fcd0c
} else if (ang > x) {
    float t = (x - lo) / (ang - lo);
    f = (3.0f - 2.0f * t) * t * t;              // 3.0: 0x10105ec4
} else if (hi > x) {
    float t = (x - ang) / (hi - ang);
    f = 1.0f - (3.0f - 2.0f * t) * t * t;       // 1.0: 0x100fcb74
} else {
    f = 0.0f;
}

if (M->f24 < 0.999f) {                          // 0x10105fd4
    float v = x + 1.0f - M->f24 * hi;           // 1.0: 0x100fcb74
    if (v < 0.0f) v = 0.0f;
    if (v > 1.0f) v = 1.0f;
    f *= (1.0f - v);
}
return f;
```

The two smoothstep branches are exact: rising `(3-2t)t²` on `[lo, ang]`,
falling `1-(3-2t)t²` on `[ang, hi]`. If `ang <= 0` the bounds stay zero and
`f` becomes `0.1f` for `x < 0` (after max clamp, `x == 0` so `lo > x` is
false and `hi > x` false -> `f = 0`).

### 4.4 Powered-wheel radius helper `Game.dll:RVA 0x000aa080`

`FUN_100aa080(M)` scans `V->wheels` in order:

- If a wheel has `kind7c == 1`, immediately returns
  `[Wh+0xc]->+0x10->(+0x10 + +0x14)`.
- Otherwise remembers the first wheel with `kind7c == 2` **only if**
  `M->2a != 0`, storing that same radius sum; once set to a positive value,
  later kind-2 wheels do not replace it (the original compares `0 > current`).
- If no qualifying wheel exists, returns `-1.0f` (`0x10105e98`).

### 4.5 Average powered wheel speed helper `Game.dll:RVA 0x000aae30`

Even though `000ac430` discards it, the helper defines the Lua
`averagePoweredWheelSpeed` value and the wheel math used in selection
diagnostics:

```text
factor = FUN_100aa080(M);             // radius sum, or -1 if none
if (factor <= 0.0f) return 0 (and write 0 to non-null outputs)
sum = 0; minimum = FLT_MAX; sum2 = 0; count = 0
for powered wheels Wh:
    rSum = [Wh+0xc]->+0x10->(+0x10 + +0x14)
    term = rSum * Wh->angVel(e0) * (1.0f / factor)
    if (M->gear54 == -1) term = -term
    sum += term
    if (term <= minimum) minimum = term
    sum2 += rSum * (Wh+0x94) * (1.0f / factor)
    count++
out1 = minimum; out2 = sum2 / count; return sum / count
```

## 5. Shift/neutral timing summary

| event | value | source |
|---|---:|---|
| Neutral start/throttle lock timer `M+0x88` | `0.25 s` | `0x10105f64`; written by neutral→1 and `aad50` |
| Reverse↔forward timer `M+0x8c` | `0.5 s` | `0x100fb758` (also gear-curve 0.5) |
| Downshift timer `M+0x8c` (`target < cur`, non-reverse) | `0.75 s` | `0x10106064` |
| Upshift timer `M+0x8c` (`target >= cur`, non-reverse) | `1.5 s` | `0x100fca00` |
| Direction/auto threshold (`wrongWaySpeed`) | `0.01` | `0x10105e88` |
| HighGear exit | immediate (`0` delay) | `000ac430` high-gear branch |
| Neutral start selector change | immediate (`0` delay, resets `timer88=0.25`) | `000ac430` neutral branch |

`M+0x88` is decremented at the top of every `000ac430` call, even when the
auto flag is off or the gear table is empty. `M+0x8c` is only decremented when
`target != cur` and `timer8c > 0`.

## 6. Clutch, throttle, brake and neutral interactions

### 6.1 Selector itself does not read brake/clutch

`000ac430`, `000aa520`, `000aa840`, `000aadc0` and `000a9dc0` do not read
`pedalBrake`, `clutchGrip` or throttle directly. Their inputs are selector,
gear table, torque, `M+0x20` speed, wheel state, chassis dot product, `dt`,
`M+0x2a`, `M+0x2b`, and `M+0x24` (through `000aa840`). Brake/clutch affect the
selector only indirectly through the exe's manual overrides and the physics
fields they alter.

### 6.2 `M+0x88` throttle cut in `Game.dll:RVA 0x000aa120`

At the start of `000aa120`, before computing the load target:

```text
if (M->f78 <= 0.001f) {
    if (M->timer88 > 0.0f ||
        V->f3e0 > 0.001f ||
        (V->fc3fc & 1) == 0) {
        M->f74 = 0.0f;                       // throttle forced to zero during shift/start lock
    } else {
        float old = M->f74;
        float f = FUN_100aa840(M, M->gear54, param1Angular);
        M->f74 = old + (f - old) * 0.2f;     // 0x100fac80 = 0.2
    }
} else {
    // engine choke/rpm oscillation branch (M+0x78 > 0.001):
    // sets M->f74 from M+0x78 * 0.3 / *(-0.3) / 0; updates M+0x7c
}
```

Thus a committed shift (or neutral start) sets `M+0x88 = 0.25 s`, which cuts
`M+0x74` (engine throttle factor) to 0 while `M+0x78 <= 0.001`. During a
pending timed shift (`timer8c > 0`), `M+0x88` is not set; the physics
continues with the old gear until commit.

`000aa120` then computes the load target from the gear window (see
`docs/drivetrain.md`), using `clutchGrip` only in the idle/direct branch
expression `(baseLoad + clutchGrip * signedSpeed * throttle) * 0.1` (the sign
test sends that term to zero in the compiled path) and smoothing
`engineRPMRatio` with `clutchGrip`-dependent fall rate
`min(1, clutchGrip*20)*0.29 + 0.01`. `clutchGrip` is overwritten every frame
by the exe (section 7).

### 6.3 Brake/clutch in Lua

`scripts/truck.lua:IsInNeutralGear` returns true when `gear == 0`,
`pedalBrake > 0.00001`, or `clutchGrip <= 0.00001`; it is used for
sound/auxiliary rev logic (`ProcessTruckSound`/`ProcessTruckEngineSound`) and
is exported to C++ via `Scripts::isInNeutralGear`. It does **not** drive the
selector. In the exe driver, brake action `ui_brake` (action id 1) feeds
deceleration against `M+0x20` in `00717c50`; `M+0x20` is what the selector
reads on the next physics step.

## 7. Player gear input and overrides

There are two player input mechanisms, both in `SpinTires.exe`. Both directly
write `M+0x54` and/or `M+0x84` and control `M+0x2b` to turn `Game.dll`'s
automatic selector on or off.

### 7.1 On-screen 3D gearbox lever (`gui/gearbox`)

**Creation / setup**

- `RVA 0x0071a8b0` (per controlled-truck switch) loads `"gui/gearbox"` and
  allocates the gearbox UI object (`0x450` bytes) via
  `FUN_00b10380` only if `gears` is nonempty and `gearCount != 2`; it stores
  the pointer at controller `+0x30`. When switching trucks it resets
  `M+0x84=1`, `M+0x24=1`, `M+0x2c=0`, `M+0x2b=1` (auto mode).
- `RVA 0x00710380` constructs the gearbox widget:
  - Fetches 9 named transform frames into widget `+0x17c` (stride `0x40`,
    each a 16-float matrix): `pos_rev` (slot 0), `pos_slow` (1),
    `pos_fast` (2), `pos_auto` (3), `pos_node_1..5` (4..8).
  - Fetches `gearboxBase` -> `+0x3fc` and its matrix into `+0x3bc`,
    `gearboxHandle` -> `+0x400`, `pos_handle` transform into `+0x404..`,
    handle subparts at `+0x410/+0x414`, base animation parts at
    `+0x418..+0x42c`.
  - Initializes widget state from current `M+0x54` and `M+0x2b`:
    - if `M+0x2b != 0` (automatic mode): slot `+0x430 = 3` (auto);
    - else (`M+0x2b == 0`, manual) inspect `M+0x54`:
      - `gear54 == -1`: `+0x430 = 0` (reverse);
      - `gear54 == 1`: `+0x430 = 1` (slow/first);
      - `gear54 == gearCount-1`: `+0x430 = 2` (fast/HighGear);
      - else: `+0x430 = 3` (other/manual).
  - Sets `+0x434 = 9` (drag target sentinel), `+0x438 = 0` (dragged flag),
    `+0x43c = 0` (normalized drag progress).

**Opening/closing the lever**

- `RVA 0x00717c50` (main vehicle input/control update) checks action id 4
  `ui_change_gear` via `FUN_00af89e0(4)` (edge-pressed). Default keyboard
  mapping from `RVA 0x006f3c40`: virtual key `0x52` (`R`); default joystick
  `JoyKey` (G+0x5c) = `0x22` (code 34 = button 17).
- If pressed and widget exists:
  - if widget `+0x174` (lever active flag) == 0 and controller `+0x38 == 0`,
    `FUN_00b0dd80` activates it (`+0x174=1`, `+0x438=0`, cursor visible,
    stores cursor position);
  - if already active, `FUN_00b0e850` deactivates it (`+0x174=0`,
    `+0x44c=0`, restores parts/cursor).
- While inactive, `RVA 0x0070ffa0` only animates the visual handle to the
  current gear detent (and switches visible base part); it does not write
  `M+0x54`.
- While active, `0070ffa0` calls `FUN_00b0eb20(widget)` every frame.

**Drag/detent logic (`RVA 0x0070eb20`)**

- Input source: mouse drag deltas when `G+0xd8 != 0` and `|G+0xdc| > 0.0001`
  or `|G+0xe0| > 0.0001` (scaled by 12.0, Y negated), or joystick POV hat
  when `G+0x1c0 == 0`, `G+0x128 != -1`, `G+0x130 != 0`, POV value in
  `G+0x130+0x20` is `>= 0` (angle = pov/36000 rad; constants `36000.0` at
  `0xc56e30`, `12.0` at `0xc57348`). If neither is moving the function returns.
- The widget maintains two slot indices and a normalized progress
  `p = widget+0x43c`:
  - `cur = widget+0x430`, `next = widget+0x434` (`9` = no active segment);
  - when `next == 9` or `next == cur`, it picks the nearest neighbor slot
    from the current slot's allowed graph (`FUN_00b0de00`,
    `FUN_00b0df70`, `FUN_00b0e230`) and returns; otherwise `FUN_00b0e230`
    integrates `p` toward the next slot along the projected cursor vector
    (clamped to `[0,1]`).
  - `widget+0x438` is set to `1` whenever `p > 0.2`.
- Detent resolution from `p` and `(cur, next)` (disassembly
  `0x00b0ef09..0x00b0efbf`; constants: `0.4` double `0xc56e90`, `0.6`
  float `0xc536e0`, `0.9` double `0xc56ea0`, `0.1` double `0xc56de0`,
  `0.3` float `0xc40f10`, `0.7` float `0xc57010`):

```text
int detent = 9;                         // no detent -> neutral
if (p < 0.4f) {
    detent = cur;
    if (cur == 3 && p > 0.1f) detent = 9;
} else {
    if (p > 0.6f) {
        detent = next;
        if (next == 3 && p < 0.9f) detent = 9;
    }
}
if (cur == 0 || cur == 1) {
    if (p < 0.7f) detent = next;        // reverse/slow side override
} else if (next == 0 || next == 1) {
    if (p > 0.3f) detent = next;        // entering reverse/slow side
}
```

(some threshold comparisons use double constants, others float; the code
above reflects the actual operand widths/order.)

- `M+0x2b` is set to `(detent == 3)` **before** selecting the gear; all
  other detents disable the `Game.dll` automatic selector.
- Gear written to `M+0x54`:

| detent | `M+0x2b` | `M+0x54` | notes |
|---:|---:|---:|---|
| 0 (`pos_rev`) | 0 | `-1` | manual reverse, auto selector disabled |
| 1 (`pos_slow`) | 0 | `1` | manual first gear |
| 2 (`pos_fast`) | 0 | `FUN_00ae4ae0()+1` = `gearCount-1` (for nonempty table) | HighGear; comment/help says engine stalls if starting in high gear |
| 3 (`pos_auto`) | 1 | initial gear or `0` | auto mode; if `widget+0x438 != 0` compute initial gear (below), otherwise leave `0` so next `000ac430` neutral-start writes `1` |
| 4..8 / 9 | 0 | `0` | in transit / deadband = neutral |

  `FUN_00ae4ae0` returns `gears.empty() ? 0 : gearCount-2`; hence
  `fast` selects the last slot `gearCount-1` (HighGear) for normal trucks.
- Automatic-position initial gear (only when `+0x438 != 0`):
  - `P = *(int*)(*(int*)(truck+8)+0x150)`;
    `dot = P[0x1b0]*P[0xf0] + P[0x1b4]*P[0xf4] + P[0x1b8]*P[0xf8] + 0.0`.
  - if `dot < 0`: target = `-1`;
  - else the original loop (`0x00b0f077..0x00b0f0c9`) is exactly:

```text
n = gearCount - 2;          // FUN_00ae4ae0()
g = 1; result = 1;
if (n > 2) {                // loop only for count >= 5
    do {
        FUN_00ae4e60(g, 0, 0, 0, 0, &pred);
        // for regular gear:
        // pred = (gears[g]*0.9 + 2.0) * sumW(Wh+0x6c * Wh+0x8c) / sumW(Wh+0x8c)
        // when sumW(Wh+0x8c) > 0.01f
        result = g;
        if (dot < pred * 1.05) break;   // 1.05 double at 0xc574d0
        result = g + 1;
        g = result;
    } while (g + 1 < n);
}
target = result;
```

    The loop tests `gear1` first; if no test breaks, `result` can be one
    above the last tested gear (ending at `gearCount-3` for `count >= 5`,
    and `1` for `count <= 4`);
  - writes `widget+0x44c = 0`.
- On every active frame after detent resolution, `M+0x54` is written if it
  differs (negative targets written as `-1`).

**Throttle factor `M+0x24` from the lever**

- `RVA 0x00717c50` sets `M+0x24`:
  - `1.0f` if no gearbox widget or `M+0x54 == 0` (neutral) or lever logic's
    `FUN_00481fa0` path; otherwise calls `FUN_00481fa0(gearboxWidget)`
    (`RVA 0x00481fa0`):
    - if `cur` (`+0x430`) is 0 or 1:
      `clamp((1.0 - p - 0.3) / 0.7, 0, 1)` (`0.3` double `0xc56fc0`,
      `0.7` double `0xc56fb8`);
    - else if `next` (`+0x434`) is 0 or 1:
      `clamp((p - 0.3) / 0.7, 0, 1)`;
    - else `1.0f`.
  - `FUN_00403500` is `clamp(x, 0, 1)`, used here.
  - This is the field consumed by `000aa840`'s attenuation branch and by
    `000ab100`/`000ab780` torque logic.
- While the on-screen gearbox lever is not the joystick manual mode,
  `00717c50` forces `M+0x84 = 1.0f` every frame; the on-screen lever
  therefore has **no separate clutch pedal model**.

### 7.2 Joystick manual gearbox ("Manual Gearbox with Clutch")

Config/option names: `JoystickManualGB` (`strings/en/ui.txt` key
`/manual_gearbox` = "Manual Gearbox with Clutch"). The option is stored in
the input manager `G` (obtained from `*(int*)FUN_00403b20()`, i.e. pointer
slot `0xccefb8`):

- `RVA 0x006f5660` input manager constructor: `G+0x128 = -1` (selected
  joystick device), `G+0x12c = 1`, `G+0x12d = 0` (JoystickManualGB off),
  `G+0x130 = 0` (raw joystick state pointer), etc.
- `RVA 0x006f7890` loads config: matches `"Controls/Joystick"` against
  joystick names in vector `G+0x11c` (stride `0x1c`) -> `G+0x128` index or
  `-1`; parses `"JoystickManualGB"` -> `G+0x12d`.
- `RVA 0x006f9120` saves those keys; `RVA 0x00731440` toggles `+0x12d` when
  the options UI item id `0xe` is changed (`ui_manual_gearbox`).
- `RVA 0x006f3c40` default key/JoyKey assignments. Action ids are mapped in
  the table at `0xcadcf8`/`0xcadd04` (`ui_gearbox_clutch`, `ui_gearbox_gear_1`
  .. `_gear_6`, `ui_gearbox_gear_r` = ids 18..25). Defaults:

| id | action | default `JoyKey` (`G+0x4c+4*id`) | default value interpretation |
|---:|---|---:|---|
| 18 | `ui_gearbox_clutch` | `8` | joystick axis 8 |
| 19 | `ui_gearbox_gear_1` | `0x19` (25) | button 8 |
| 20 | `ui_gearbox_gear_2` | `0x1a` (26) | button 9 |
| 21 | `ui_gearbox_gear_3` | `0x1b` (27) | button 10 |
| 22 | `ui_gearbox_gear_4` | `0x1c` (28) | button 11 |
| 23 | `ui_gearbox_gear_5` | `0x1d` (29) | button 12 |
| 24 | `ui_gearbox_gear_6` | `0x1e` (30) | button 13 |
| 25 | `ui_gearbox_gear_r` | `0x1f` (31) | button 14 |

- `FUN_00af3640(EAX=JoyKeyCode, EDX=outBool*, ESI=G, stackDefault)` decodes
  a JoyKey code against raw joystick state `raw = *(G+0x130)`:
  - code `1..8`: returns `1 - raw.axis[code-1]/65535.0` (signed int32 axis;
    `65535.0` double at `0xc56e38`). Caller does `1 - return` for clutch, so
    `grip = raw.axis/65535.0`.
  - code `9..16`: returns `raw.axis[code-9]/65535.0`; caller `1 - return`
    gives `grip = 1 - raw.axis/65535.0`.
  - code `17..144`: button index `code-17`, reads byte
    `raw+0x30+(code-17)`; writes 1/0 to EDX output (if non-null) and when
    `EDI` output is supplied also requires `G+0x123+code == 0` (not blocked);
    returns the stack default (`0.0` for gear queries, `0.5` for clutch).
  - `G+0x1c0 != 0` returns immediately (input modal lock; output untouched).
- `RVA 0x00795110` manual block (`0x00b95637..0x00b95bcd`) runs **before**
  `00717c50` when:
  - `truckWrapper+4 != 0`, `G+0x128 != -1`, `G+0x12d != 0` (JoystickManualGB
    enabled with a valid joystick).
- Exact behavior:

```text
// 1. clutch
M->clutchGrip84 = 1.0f - FUN_00af3640(G->joyKey18, null, null, G, 0.5f);
// default axis 8 => raw.axis/65535

// 2. gear button scan (only when G+0x1c0 == 0)
int desired = 0;                    // neutral default
if (G+0x1c0 == 0) {
    bool hit;
    hit = FUN_00af3640(G->joyKey19, &out, null, G, 0.0f), out; // gear1 -> desired=1
    if (!hit && G+0x1c0 == 0) { ... gear2 -> desired=2; }
    ... gear3..gear6 ...
    if (none && G+0x1c0 == 0) { ... reverse -> desired=-1; }
}
// priority: gear1,2,3,4,5,6,reverse; first pressed wins.
// (af3640 only writes out for button codes >=17; axis-mapped gear controls never trigger)

// 3. clamp to manual range
int maxFwd = (gearCount == 0) ? 0 : gearCount - 2;
if (desired >= maxFwd) desired = maxFwd;
// for normal trucks: -1 (reverse), 0 (neutral), 1..count-2; HighGear count-1 is not manually selectable

// 4. optional HUD hint block (no physics effect):
// if (V->f3e0 <= 0.0 && (V->f3fc & 1) != 0 && desired != M->gear54)
//    updates localized HUD messages/achievement hints (game_clutch_gears, game_accel_gears, game_engine_stalled)

// 5. apply
M->gear54 = (desired < 0) ? -1 : desired;
```

- In `00717c50` (`RVA 0x00717c50`, around lines 519-543 of the pseudocode):
  - when JoystickManualGB is **active** (`G+0x128 != -1 && G+0x12d != 0`):
    sets `M+0x2b = 0` every frame and records global `DAT_00ccf0f5 = 1`. It
    does not overwrite `M+0x54` or `M+0x84`, leaving the manual block's
    values in place. With `M+0x2b == 0`, `000ac430` immediately returns, so
    the manual gear stays fixed until the player presses another gear
    button (including neutral via moving the lever/on-screen was not used).
  - when JoystickManualGB is **inactive**:
    - if `DAT_00ccf0f5 != 0` (previous frame was joystick manual): sets
      `M+0x2b = 1` (auto mode) and `M+0x54 = 1` (first gear), then clears
      `DAT_00ccf0f5`.
    - forces `M+0x84 = 1.0f` every frame.
    - other logic updates `M+0x29` under hardcore settings and checks
      `M+0x2b`/truck flags (lines 525-535); exact gameplay meaning uncertain.
- As with the on-screen lever, while `M+0x2b == 0` the `Game.dll` automatic
  selector, torque windows and `000aa120` reverse branch all see manual
  state; the gear selector only changes on the next player input.

### 7.3 Input/override precedence summary

| mode | trigger | `M+0x2b` | `M+0x54` writer | `M+0x84` writer |
|---|---|---:|---|---|
| Default automatic | JoystickManualGB off, lever not in manual detent | `1` | `Game.dll 000ac430` (via `aad50`, with timers; neutral start immediate; HighGear exit immediate) | forced `1.0` by exe `00717c50` |
| On-screen lever manual | action 4 opens widget (`+0x174=1`), lever in rev/slow/fast/neutral detent | `0` | exe `0070eb20` | forced `1.0` by exe `00717c50` |
| On-screen lever auto | action 4 lever in `pos_auto` detent | `1` | initial gear by `0070eb20` (if dragged), then `Game.dll 000ac430` | forced `1.0` by exe `00717c50` |
| Joystick manual | `Controls/JoystickManualGB=true` + valid joystick | `0` (set by `00717c50`) | exe `00795110` button scan | exe `00795110` lever axis (`af3640`) |

Both exe manual writers run in the exe frame update before the `Game.dll`
physics step or set fields that persist to it. When both are present the
JoystickManualGB manual block runs earlier in `00795110` than `00717c50`, and
`00717c50` preserves its gear while setting `M+0x2b=0`; the on-screen gearbox
widget is still updated by its own HUD callback (`0070ffa0`), so if both are
active each can write `M+0x54` in the same frame (last writer wins; see
uncertainties).

## 8. Implementation-ready reference sketch (active Game.dll selector)

```cpp
// All offsets are from the recovered Motor/vehicle/wheel objects.
struct SelectorMotor {
    int gear54 = 0;
    int desired90 = 0;
    float timer88 = 0.0f;
    float timer8c = 0.0f;
    float speed20 = 0.0f;        // negative = forward, positive = backward
    float f24 = 0.0f;
    bool autoFlag2b = true;
    bool driveMode2A = false;
    float torque38 = 0.0f;
    const float* gears = nullptr;
    int gearCount = 0;
};

static inline void commit_gear(SelectorMotor& m, int gear) {
    if (gear < 0) m.gear54 = -1;
    else if (gear < m.gearCount) m.gear54 = gear;
    else { /* log + int3 in original */ }
    m.timer88 = 0.25f;
}

// FUN_100aa840
float torque_factor(const SelectorMotor& m, int gear, float x) {
    if (x <= 0.0f) x = 0.0f;
    float lo = 0.0f, hi = 0.0f, ang = 0.0f;
    if (gear != 0) {
        ang = m.gears[(gear == -1) ? 0 : gear];
        if (ang > 0.0f) {
            if (gear == m.gearCount - 1) { lo = 0.4f; hi = ang + 2.0f; }
            else { lo = ang * 0.5f - 2.0f; hi = ang * 2.0f + 5.0f; }
        }
    }
    float f;
    if (lo > x) f = 0.1f;
    else if (ang > x) { float t = (x - lo) / (ang - lo); f = (3.0f - 2.0f*t)*t*t; }
    else if (hi > x) { float t = (x - ang) / (hi - ang); f = 1.0f - (3.0f - 2.0f*t)*t*t; }
    else f = 0.0f;
    if (m.f24 < 0.999f) {
        float v = x + 1.0f - m.f24 * hi;
        v = std::clamp(v, 0.0f, 1.0f);
        f *= (1.0f - v);
    }
    return f;
}

// FUN_100aa520 (traction/wheel physics inputs supplied by caller)
int auto_select_gear(const SelectorMotor& m, float dt,
                     float sum1, float sum2, float dot,
                     float poweredRadiusSum) {
    float traction = (dot * sum2 + 0.25f * sum1) /
                     (poweredRadiusSum * sum2);
    traction = std::clamp(traction, -18.5f, 18.5f);
    float demand = (sum1 / dt) * -1.2f;

    int bestGear = m.gear54;
    float bestScore = demand;
    int maxCand = m.gearCount - 2;
    for (int g = 1; g <= maxCand; ++g) {
        float ang = m.gears[g];
        float maxTorque = 0.0f;
        if (ang > 0.0f) {
            if (g == m.gearCount - 1) maxTorque = m.torque38 * 1.25f; // unreachable
            else maxTorque = m.torque38 / std::sqrt(std::max(1.0f, ang * 0.5f));
        }
        float score = torque_factor(m, g, traction) * maxTorque;
        if (score > bestScore) { bestScore = score; bestGear = g; }
    }
    return bestGear;
}

// FUN_100ac430
void step_selector(SelectorMotor& m, float wrongWaySpeed, float dt,
                   const WheelGateInputs& wheels /*for aadc0/a9dc0*/,
                   const AutoSelectInputs& autoInputs) {
    m.timer88 = std::max(0.0f, m.timer88 - dt);
    if (m.gearCount == 0 || !m.autoFlag2b) return;

    int cur = m.gear54;
    if (cur == 0) {
        if (m.gearCount <= 1) { /* log + int3 */ return; }
        m.gear54 = 1;
        m.timer88 = 0.25f;
        return;
    }

    if (cur == m.gearCount - 1) {
        int target = auto_select_gear(m, dt, autoInputs.sum1,
                                      autoInputs.sum2, autoInputs.dot,
                                      autoInputs.poweredRadiusSum);
        m.desired90 = target;
        commit_gear(m, target);
        return;
    }

    int target = cur;
    if (cur == -1) {
        if (wrongWaySpeed > 0.01f && all_wheels_allow_direction(m, cur, wheels))
            target = 1;
    } else {
        if (wrongWaySpeed <= 0.01f) {
            target = auto_select_gear(m, dt, autoInputs.sum1,
                                      autoInputs.sum2, autoInputs.dot,
                                      autoInputs.poweredRadiusSum);
        } else if (all_wheels_allow_direction(m, cur, wheels)) {
            target = -1;
        }
    }

    int old = m.desired90;
    bool sameCategory = (old < cur && target < cur) ||
                        (old == cur && target == cur) ||
                        (old > cur && target > cur);
    if (!sameCategory) {
        if (target == -1 || cur == -1) m.timer8c = 0.5f;
        else if (target < cur)         m.timer8c = 0.75f;
        else                           m.timer8c = 1.5f;
    }
    m.desired90 = target;
    if (target != cur) {
        if (m.timer8c <= 0.0f) commit_gear(m, target);
        else                   m.timer8c -= dt;
    }
}
```

Exe inputs needed before `step_selector`:

- `M+0x20`: update from player throttle/brake (`00717c50`): accelerate action
  decreases speed toward negative (forward), brake increases toward positive
  (reverse/stop); sign flips reset speed to 0 when gear crosses reverse
  status (`param_1+8` previous gear vs current gear, lines 544-551).
- `M+0x2b`: auto flag = `1` unless on-screen lever detent ∈ {0,1,2,4..9} or
  JoystickManualGB enabled.
- `M+0x84`: `1.0` in auto/on-screen-lever mode; `raw.axis/65535` (or inverse
  for axis codes 9..16) in joystick-manual mode.
- `M+0x54`: direct gear writes from the active manual override as specified
  in section 7.

## 9. Legacy `SpinTires.exe` motor/selector code (inactive after hook)

For completeness, the original exe vtable[2] `RVA 0x006a6010` and its helpers
are still present:

- `RVA 0x006a6010` (original motor update) calls `RVA 0x006a44d0` (legacy
  automatic selector), `RVA 0x006a4980` (wheel torque/engine integration) and
  `RVA 0x006a4780` (wheel damping). It uses the same broad gear table layout
  on a transmission/motor subobject, with timer fields at update-object
  `+0x88/+0x8c/+0x90`.
- `RVA 0x006a44d0` (688 bytes) is a simpler legacy automatic selector:
  - decrements `+0x88` by dt, returns if the gear table is empty, has size 2,
    or `M+0x2b == 0`;
  - if selector `+0x54 == 0`, sets it to `1` (no 0.25 timer write here);
  - samples average wheel speed `RVA 0x006ae5150` and forward chassis velocity
    dot product `P+0x1b0..b8 · P+0xf0..f8` (`P = [[truck+0x18]+8]+0x150` in
    that object layout);
  - calls `RVA 0x006ae4e60(gear, outMaxTorque, outLow, outAngVel, outHigh,
    outProxy)` for the current gear (legacy gear window uses double
    constants `0.4` high low bound, `2.0` high offset, `1.25` high torque,
    `0.5`/`2.0`/`5.0` regular bounds, same shape as the active `000ac080`
    window);
  - reverse->forward condition uses thresholds `-0.5` (`0xc57098`) for
    velocity, `0.01` (`0xc4f6d4`) for second scalar, and average wheel speed
    `< 1.0`;
  - forward gear changes use the legacy window proxy: upshift if
    `velocity > local_14` (else range 0.0001), downshift loop while
    `(proxy * 0.8 - 0.2) >= velocity`; clamps upshift to `gearCount-2` from
    `RVA 0x006e4ae0`; requests reverse if `velocity < 0.5`,
    `param_2 > 0.01`, average wheel speed `< 1.0`;
  - pending target change stores timers `1.5 s` (`0xc50b6c`) for non-first
    upshift, `0.2 s` (`0xc524b4`) for downshift, and `0.5 s` (`0xc532c0`) for
    reverse/zero; on expiry writes selector (negative -> `-1`) and sets
    `+0x88 = 0.25` (`0xc4ef10`).
- These exe routines are superseded by the Game.dll hook at `0xc52fd4`; they
  are not implementation targets unless running without `Game.dll` loaded.
  The exact ABI/register inputs of some legacy helpers were not fully
  reconstructed, so the legacy section is summary-only.

## 10. Constants and RVA map

### Game.dll

| RVA / VA | value | use |
|---|---:|---|
| `000aa9b0` | — | hooked motor update; builds `wrongWaySpeed`/`alignedSpeed`, calls `000ac430` |
| `000ac430` | — | automatic selector state machine |
| `000aa520` | — | automatic candidate scoring |
| `000aa840` | — | gear torque-factor curve |
| `000aa080` | — | powered-wheel radius helper |
| `000aad50` | — | commit gear + set `timer88=0.25` |
| `000aadc0` | — | all-wheels direction-change gate |
| `000a9dc0` | — | per-wheel direction gate |
| `000aae30` | — | average powered wheel speed (Lua export) |
| `000aa120` | — | engine load/rpm smoothing, uses `timer88`, `M+0x74` |
| `000ab100`, `000ab780` | — | wheel torque paths, call `000ac080`/`000aa120` |
| `0x10105f64` | `0.25f` | neutral/commit timer |
| `0x100fb758` | `0.5f` | reverse shift timer / gear window factor |
| `0x10106064` | `0.75f` | downshift timer |
| `0x100fca00` | `1.5f` | upshift timer |
| `0x10105e88` | `0.01f` | wrong-way speed threshold / rpm fall rate |
| `0x100fcb74` | `1.0f` | clamp/unit constant |
| `0x10105f54` | `1.25f` | HighGear torque multiplier |
| `0x10105fd0` | `0.4f` | HighGear low band bound |
| `0x100fcd18` | `2.0f` | gear band offsets |
| `0x10105ed0` | `5.0f` | gear band offset |
| `0x10105ec4` | `3.0f` | smoothstep constant |
| `0x100fcd0c` | `0.1f` | below-low torque factor |
| `0x10105fd4` | `0.999f` | throttle attenuation threshold |
| `0x10105fec` / `0x10105fe8` | `-18.5f` / `+18.5f` | traction clamp |
| `0x10106230` | `-1.2f` | demand scale |
| `0x10105eb0` | `FLT_MAX` | min init in `000aae30` |
| `0x10105e98` | `-1.0f` | no-wheel radius default |

### SpinTires.exe

| RVA / VA | value / purpose |
|---|---:|
| `0x00c52fcc` | original Motor vtable |
| `0x00c52fd4` | hooked vtable[2] pointer (Game.dll writes `0x100aa9b0`) |
| `0x00c52fd8` | hooked vtable[3] pointer (Game.dll writes `0x100aafc0`) |
| `0x006a5f50` | Motor constructor (initializes vtable, flags, timers) |
| `0x006a44d0` | legacy exe automatic selector |
| `0x006a6010` | legacy exe motor update |
| `0x006e4900` | exe set-gear helper (`Q+0xc+0x54`) |
| `0x006e4930` | exe set-clutchGrip helper (`Q+0xc+0x84`) |
| `0x006f3c40` | default keyboard/JoyKey bindings |
| `0x006f3640` | joystick JoyKey decode (`raw` state, axis/button, block flag `G+0x123`) |
| `0x006f5660` | input manager constructor |
| `0x006f7890` / `0x006f9120` | load/save `Controls/Joystick`, `JoystickManualGB` |
| `0x006f89e0` / `0x006f8a60` | edge/held action query (keyboard + JoyKey) |
| `0x00731440` | options UI toggles `G+0x12d` (item `0xe`, `ui_manual_gearbox`) |
| `0x00717c50` | per-frame vehicle controls: action 4 lever toggle, manual mode flag, clutch force, hardcore byte logic |
| `0x0071a8b0` | attaches `gui/gearbox` widget, resets motor to auto on truck switch |
| `0x00710380` | constructs 3D gearbox widget / 9 path nodes / state init |
| `0x0070ffa0` | per-frame gearbox widget update; calls `0070eb20` when active |
| `0x0070eb20` | lever drag/detent state machine; writes `M+0x2b`, `M+0x54` |
| `0x0070de00`, `0x0070df70`, `0x0070e230` | neighbor selection / transform projection / progress integration |
| `0x0070dd80` / `0x0070e850` | activate / deactivate HUD lever interaction |
| `0x00481fa0` | lever throttle factor -> `M+0x24` |
| `0x00795110` | per-frame game update containing joystick-manual block (`0x00b95637..0x00b95bcd`) |
| `0x00c532c0` | `0.5f` (stack default/axis center; lever half-distance in legacy) |
| `0x00c56e38` | `65535.0` double (raw joystick axis divisor) |
| `0x00c56e30` | `36000.0` double (POV divisor) |
| `0x00c56d68` | `0.5` double |
| `0x00c56e88` | `0.0001` double |
| `0x00c56ea8` | `0.2` double (`+0x438` dragged flag threshold) |
| `0x00c56e90` | `0.4` double (detent threshold) |
| `0x00c536e0` | `0.6f` (detent threshold) |
| `0x00c56ea0` | `0.9` double (auto detent hysteresis) |
| `0x00c56de0` | `0.1` double (auto detent hysteresis) |
| `0x00c40f10` | `0.3f` (enter reverse/slow threshold) |
| `0x00c57010` | `0.7f` (leave reverse/slow threshold) |
| `0x00c56fc0` / `0x00c56fb8` | `0.3` / `0.7` doubles (lever throttle curve) |
| `0x00c574d0` | `1.05` double (auto initial gear comparison) |
| `0x00c4f6d4` | `0.01f` (legacy selector threshold) |
| `0x00c57098` | `-0.5f` (legacy selector threshold) |
| `0x00c57028` | `0.8` double (legacy selector downshift scale) |
| `0x00c56da0`, `0x00c56ff0`, `0x00c56ec8` | `2.0`, `5.0`, `1.25` doubles (legacy gear window) |

## 11. Uncertainties and bounded scope

1. **Physical names of wheel/chassis fields in `000aa520`**: The selector
   equations and offsets are verified from disassembly, but the exact
   physical meaning of `Wh+0x180`, `Wh+0x80` contact array (`+0x28/+0x60`),
   `Wh+0x128`, `Wh+0xc->+0x10` radius pair, `Wh+0xc+0x1ac`, and chassis
   `P+0x130..0x14c`/`P+0xf0..0xfc` is inferred only from usage. The formulas
   are implementation-ready if those structs are available; otherwise a
   simplified physics adapter must supply `sum1`, `sum2`, `dot` and
   `poweredRadiusSum`.
2. **Meaning of `M+0x24` vs `M+0x74`**: `M+0x24` is assigned by the exe
   gearbox lever throttle curve (`00481fa0`) and consumed by `000aa840` /
   `000ab100` / `000ab780`; `M+0x74` is written by `000aa120` and called
   "throttle factor" in the engine load expression. Their exact semantic
   names are inferred; offsets and formulas are verified.
3. **`M+0x2b`**: documented as reverse-orientation in
   `docs/drivetrain.md`; code shows it acts as the automatic-selector enable
   flag and is also used in `000aa120`/`000aa9b0`/`0008ecf0` to distinguish
   auto reverse from manual reverse. Both roles are retained in this spec.
4. **HighGear direct commit and timer category quirk**: confirmed directly in
   disassembly (`0x100ac4c0..0x100ac4f5`, `0x100ac554..0x100ac5db`) even
   though it differs from a naive "all shifts timed" model.
5. **`000ac430` `aadc0` args and `aae30` discarded call**: `aadc0`'s argument
   to `a9dc0` is confirmed as `(currentGear != -1)`; the semantic reason for
   its `±1.0` / `±0.5` wheel-speed gates is inferred (direction-change safety).
   The `aae30` call in HighGear and stopped-forward paths is read-only and its
   result is discarded.
6. **On-screen gearbox drag math**: detent thresholds, path node names,
   slot-to-gear mapping and auto initial-gear search are recovered from
   `0070eb20`/`00710380` disassembly/pseudocode, but the full 3D projection
   and neighbor-selection spline math (`0070de00/df70/e230`) is not reduced
   into a portable reimplementation. In particular the exact cursor scaling
   from screen pixels to `p`, and behavior when mouse and joystick POV are
   both active, were not exhaustively simulated.
7. **Simultaneous manual inputs**: ordering of the on-screen widget HUD
   callback (`0070ffa0`, writing `M+0x54` when active) versus the
   JoystickManualGB block (`00795110`) and `00717c50` is not fully traced
   across every frame/render path. Both override the same fields; a port
   should define a single priority (e.g., joystick manual blocks wins while
   enabled, otherwise HUD lever).
8. **Exe legacy selector (`006a44d0`)**: retained only as a summary; its
   calling convention/helper `00ae5150` and some float10 stack paths were
   not fully reduced. It is not active while Game.dll's vtable hooks are
   installed.
9. **Hardcore `M+0x29` handling**: `00717c50` lines 525-535 mutate
   `M+0x29` based on hardcore setting `settings+0x8a`, `M+0x2b`, and a truck
   flag when automatic/manual mode changes; related strings
   (`help_gearbox_auto_hardcore`, `game_hardcore_manual`) indicate
   automatic-mode restrictions, but the exact gameplay flag semantics are not
   fully recovered.
10. **NaN/division edge cases**: `000aa520` has unguarded divisions by `dt`,
    `sum2`, `radiusSum`, and `ang-lo`; the spec follows float32/x86
    comparison behavior but does not claim exact NaN propagation.
