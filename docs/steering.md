# Wheel steering recovery (`src/steering.hpp`)

> Historical note: references to a standalone `src/` C++23 port describe retired code. The recovered constants and behavior remain evidence for the byte-exact decompilation in `decomp/`.

Static recovery from `Spintires/SpinTires.exe` and `Spintires/Game.dll` using
the supplied Ghidra exports plus direct `objdump` and PE byte checks. No
original code was executed or patched, and no project build was run.

Address convention: `SpinTires.exe` base `0x00400000`; `Game.dll` base
`0x10000000`. All two-module calls such as `0x76b0c0` are shared addresses in
the host `SpinTires.exe` image.

## Evidence map

| Topic | Function / site | Evidence |
|---|---|---|
| XML steering angle | `SpinTires.exe` `FUN_006a9fc0` | `0xaaa04b..0xaaa08b`: `RightSide` -> wheel`+0x70`; `SteeringAngle` (`0xc34418`) parsed as float, `* 0.01745329238474369` (`0xc57458`), stored at wheel`+0x78` |
| Casual steering angle override | `Game.dll` `FUN_100539b0` | `0x100539d2..0x10053a35`: if `[0x00ccf03c]+0x8a == 0` and value exists, overwrite wheel`+0x78` with `SteeringAngleCasual * 0.0174532924` (`0x10105ff4`) |
| Truck XML control tuning | `SpinTires.exe` `FUN_006ebaf0` | `0xaed3e5..0xaed466`: `SteerSpeed` -> `+0x3bc`, `SteerResponsiveness` -> `+0x3c0`, `BackSteerSpeed` -> `+0x3c4` (strings `0xc3d72c`, `0xc3d73c`, `0xc3d74c`) |
| Steering input / return | `SpinTires.exe` `FUN_00717c50` | `0xb199d0..0xb19dc0`, especially `0xb19a00..0xb19c70` |
| Rate scaling helper | `SpinTires.exe` `FUN_00ad73a0` | `0xad73a0..0xad73ff`; constants `0xc56f98`, `0xc4ef10`, `0xc4ef14` |
| Active wheel angle | `Game.dll` `FUN_100aa9b0` | `0x100aab04..0x100aab23`: `-(wheel+0x78 * action+0x1c)` passed to `0x76b0c0`; installed over SpinTires action vtable slot `0xc52fd4` at `0x100504f3..0x100504fb` |
| Wheel basis steering rotation | `SpinTires.exe` `FUN_0076b0c0` | `0x76b0c0..0x76b258`; angle input is used by `sin`/`sqrt` rotation of wheel direction/spin axis |
| Legacy action steering | `SpinTires.exe` `FUN_006a6010` | `0xaa6250..0xaa62eb`: old per-wheel formula with `0.8` (`0xc57028`) side scaling; overwritten by Game.dll slot install |
| Havok speed-limited steering | `SpinTires.exe` `RVA 0x003ff0e0`, `0x003ff140` | wrapper `0x7ff0e0..0x7ff130`; implementation `0x7ff140..0x7ff1e3` |
| Wheel `+0x9c` smoothing | `Game.dll` `FUN_100ba0a0` | `0x100ba0a0` updates wheel`+0x9c` in `[0,1]` from per-wheel/average drivetrain-wheel values; exact gameplay name unconfirmed |

The wheel loader string refs and constants were checked in `SpinTires.exe`:
`0xc34418 = "SteeringAngle"`, `0xc3440c = "RightSide"`, `0xc57458` double
`0.01745329238474369`, `0xc57028` double `0.800000011920929`. `Game.dll`
`0x10105ff4` is float `0.017453292f`.

## XML inputs

`classes/trucks/b131.xml` (`Media.zip`):

```xml
<FrontWheel ... SteeringAngle="24" SteeringAngleCasual="28" SteeringCastor="12" ... />
<TruckData ... BackSteerSpeed="0.0085" SteerResponsiveness="0.025" SteerSpeed="0.03" ...>
```

Other examples: `gaz66` `23/25`, `BackSteerSpeed=0.0065`,
`SteerResponsiveness=0.04`, `SteerSpeed=0.03`; `uaz469`
`SteeringAngle=40` (no casual), `BackSteerSpeed=0.015`,
`SteerResponsiveness=1.0`, `SteerSpeed=0.02`; Aftermath `b133` casual `28`
with `BackSteerSpeed=0.01`, `SteerResponsiveness=1.0`, `SteerSpeed=0.02`.
Missing `SteeringAngleCasual` keeps the hardcore/base `SteeringAngle`.

`wheel_max_steer_angle_rad()` converts the chosen XML degree value to radians:
`base = SteeringAngle * pi/180`; if casual mode and `SteeringAngleCasual`
exists, `base = SteeringAngleCasual * pi/180`. A wheel with angle `0` is a
non-steering wheel in the return loop (`0x78 <= 0` is skipped).

## 1. Rate scaling helper (`0x006d73a0`)

For any configured rate `r` (the XML values are written as per-60-Hz-frame
increments) and tick `dt`:

```
x = float(double(r) / 0.01666666753590107)   // 0xc56f98, ~r * 60
if (x < 0.25) x = 0.25                       // 0xc4ef10
else if (x > 4.0) x = 4.0                    // 0xc4ef14
return x * dt
```

Verified from the x87 branch sequence at `0xad73b8..0xad73f7`: the `0.25`
path pops the test value and stores `0.25`; the `4.0` path stores `4.0`.
The `0.25` lower bound is important: calling the helper with rate `0` still
returns `0.25 * dt`, not zero.

## 2. Steering input, auto-return, and responsiveness (`0x00717c50`)

State: `steering` = truck inputState`+0x1c`, clamped `[-1,+1]`;
`filtered_delta` = controller`+0x0c` (initialized `0` in the constructor).

Normal update (`0xb199d0..0xb19dc0`; global `DAT_00ccf0fd == 0` path):

```
steer_dt = rate_delta(SteerSpeed, dt)

desired = 0
if neither steering action (2, 3) is held:
    return_factor = max over wheels with wheel+0x78 > 0 of
        clamp((abs(wheel.linVel+0xe4) - 0.2) * 0.25, 0, 1)
        * wheel.factor_0x9c
    back_dt  = rate_delta(BackSteerSpeed * return_factor, dt)
    desired  = -steering * back_dt

if analog axis object exists:
    desired -= abs(axis) * axis * steer_dt * 1.6

if action 2 ("BrakeSteering") held:        desired += steer_dt
if action 3 ("BrakeInverseSteering") held: desired -= steer_dt

resp = clamp(SteerResponsiveness, 0, 1)
if abs(desired) <= abs(filtered_delta):
    delta = desired                                  // immediate, including reversal
else:
    delta = (1 - resp) * filtered_delta + desired * resp
filtered_delta = delta
steering = clamp(steering + delta, -1, 1)
```

Details verified in assembly:

- Action IDs come from `Game.dll` `FUN_10093b50` control-name mapping:
  `Accelerator=0`, `Brake=1`, `BrakeSteering=2`, `BrakeInverseSteering=3`,
  `Steering=4`, `Clutch=5`, `RPM=6`, `EngineFan=7`. The steering branches in
  `0x717c50` use `FUN_00af8a60(2)` (`+`) and `FUN_00af8a60(3)` (`-`).
- Auto-center is computed only when both actions are released. The wheel loop
  at `0xb19a00..0xb19a99` checks `0 < wheel+0x78`, computes
  `abs(wheel+0xe4)`, subtracts `0.2`, multiplies `0.25`, clamps to `[0,1]`,
  then multiplies wheel`+0x9c` and takes the maximum.
- `wheel+0xe4` is verified as `linVel` by the debug dump `Game.dll`
  `FUN_100a6660`; `wheel+0x78` is `SteeringAngle` in radians. Because
  `rate_delta` has a `0.25` floor, auto-centering still returns at
  `0.25 * dt` when `return_factor == 0` (including standstill). Speed and
  wheel `+0x9c` increase the rate above that floor only once
  `BackSteerSpeed * factor * 60 > 0.25`.
- Analog steering is quadratic with sign: `abs(axis) * axis * steer_dt * 1.6`
  (`0xb19b27..0xb19b50`). An active analog axis (`abs(axis) > 0.0001`) also
  clears the special `DAT_00ccf0fd` path.
- Responsiveness is asymmetric: it filters only when `abs(desired)` grows;
  when `abs(desired) <= abs(filtered_delta)` the desired delta is used
  directly (`0xb19bf2..0xb19c28`). Example: `b131` `0.025` heavily filters
  increases, while `b130`/`uaz469` `1.0` is immediate. `resp == 0` with a
  zero initial `filtered_delta` would never build steering while desired grows.
- The special `DAT_00ccf0fd` branch at `0xb199d0..0xb19b72` is not modeled.
  It appears to be a debug/attract override which writes
  `2 * (value - 0.5)` into steering.

Example effective rates at `b131`: `SteerSpeed 0.03` gives `1.8/s`; maximum
`BackSteerSpeed` gives `0.0085 * 60 = 0.51/s`, so return stays at the
`0.25/s` floor until `return_factor > 0.49`.

## 3. Active wheel steering angle (`Game.dll 0x000aa9b0`)

`Game.dll` module init replaces the `combineTruckAction` vtable slot at
`0xc52fd4` (original `SpinTires.exe 0xaa6010`) with `0x100aa9b0`:

```
wheel_angle = -(wheel.maxSteerAngle_rad(+0x78) * actionSteering(+0x1c))
FUN_0076b0c0(wheelGeometry+0x10, wheel_angle)
```

Assembly: `0x100aab04` loads `[edi+0x78]`, `0x100aab09` multiplies
`[ebx+0x1c]`, `0x100aab0e` XORs with `[-0.0]` at `0x10105e70`, then calls
`0x76b0c0`. `wheel_angle` is therefore signed opposite to the normalized
command. `0x76b0c0` consumes the angle to rotate the wheel direction and spin
axis (the steering geometry, e.g. with `SteeringCastor`).

The active path has **no per-wheel left/right 0.8 reduction** and **no
vehicle-speed-dependent angle reduction**. Its only limits are:

- normalized `steering` saturation to `[-1, +1]` from `0x717c50`;
- the per-wheel angular limit `wheel+0x78` (from XML);
- input rate limits `[0.25, 4.0]` pre-`dt` and optional responsiveness filtering.

Limitation: `0x100aa9b0` reads `action+0x1c`. `SpinTires.exe 0xaa5f50`'s
constructor initializes that field to `0` (`0xaa5f88`), and `Game.dll
0x100ab100` resets it to `0` at `0x100ab20b` when action byte `+0x29 == 0`.
The normal writer of a nonzero `action+0x1c` was not isolated. The separate
controller in `0x717c50` writes truck inputState`+0x1c`; the copy/consumer
between inputState`+0x1c` and action`+0x1c` (and exact left/right sign) is
inferred, not proven. `active_wheel_steer_angle_rad()` takes the normalized
command as an explicit parameter for this reason.

## 4. Legacy `SpinTires.exe` action steering (`0x006a6010`)

Before Game.dll overwrites the slot, `0xaa6010` computes:

```
angle = -(wheel+0x78 * normalized_input)        // inputState+0x1c
if (!wheel.isRightSided(+0x70)) { if (angle > 0) angle *= 0.8; }
else                           { if (angle < 0) angle *= 0.8; }
```

Verified at `0xaa6250..0xaa62a6`, scale constant `0xc57028 = 0.8`. This path
also tracks the largest absolute angle at action`+0x70`. Provided as
`legacy_wheel_steer_angle_rad()` for comparison/reference; the Game.dll
override is the active runtime behavior when the DLL is loaded.

## 5. Havok `hkpVehicleDefaultSteering` speed limit (`0x003ff140`)

`0x003ff0e0` calls virtual slot `0x003ff140` and expands the main angle to
each wheel using the `doesWheelSteer` byte array:

```
main = inputStatus+0x08 * maxSteeringAngle(+0x08)
if speed > maxSpeedFullSteeringAngle(+0x0c):
    ratio = maxSpeedFullSteeringAngle / speed
    main *= ratio * ratio                         // (maxSpeed / speed)^2
for i:
    wheelsSteeringAngle[i] = doesWheelSteer[i] ? main : 0.0
```

Evidence: `0x7ff149..0x7ff16d` computes `main`; `0x7ff179..0x7ff1db`
computes the projected speed, compares `maxSpeedFullSteeringAngle` against
it, and multiplies by `ratio^2` only when `speed > maxSpeedFullSteeringAngle`;
`0x7ff104..0x7ff12c` performs the per-wheel selection. The additive constant
at `0xc56d58` is `0.0`. `speed` is produced by `FUN_0059a310` on two Havok
transforms (`+0xf0`, `+0x40`), so its exact world/local velocity source is not
resolved to a named vehicle field.

Uncertainty: no direct truck call site to this Havok steering object/class was
found in the Spintires combine-truck path (the custom action above applies
wheel steering directly through `0x76b0c0`). Treat this formula as the Havok
library's steering behavior, not as proven active truck behavior.

## Integration advice

1. Use `wheel_max_steer_angle_rad()` from XML: base `SteeringAngle` always;
   use `SteeringAngleCasual` only when casual mode is active and the attribute
   is present.
2. Run `update_steering_input()` once per physics tick in place of the
   provisional `Pose::steer` integration. Feed actions `BrakeSteering` and
   `BrakeInverseSteering` (not arbitrary bool names if you remap controls),
   with `return_factor = max_steer_return_factor(...)`. Pass `SteerSpeed`,
   `BackSteerSpeed`, `SteerResponsiveness` from `<TruckData>`.
3. Set each wheel's rendered/applied angle to
   `active_wheel_steer_angle_rad(wheel_max_angle, state.steering)` (or keep
   the sign convention of your renderer and verify visually). The normalized
   `state.steering` is also the correct range for a steering-wheel UI angle.
4. Do not apply Havok's speed-squared reduction to custom combine trucks unless
   you deliberately want that extra behavior; it is not present in the active
   Game.dll wheel path recovered here. If you want speed-sensitive steering in
   the port, use `havok_steering_speed_scale()` explicitly and document it as
   an added approximation.
5. For auto-return, supply per-wheel `linVel` and `wheel+0x9c` equivalent. If
   the port lacks `+0x9c`, a value of `1.0` is the natural full-grip upper
   bound; this changes the return speed and should be labelled approximate.

## Remaining uncertainties

- Exact writer of nonzero `action+0x1c` used by `Game.dll 0x100aa9b0`, and
  whether it has any pre-limit/sign conversion before the wheel multiply.
- Gameplay meaning of wheel`+0x9c` (updated by `FUN_100ba0a0`); it is kept as
  an explicit factor rather than renamed.
- `DAT_00ccf0fd` special steering branch in `0x717c50`; normal path only.
- Whether `[0x00ccf03c]+0x8a == 0` is exactly "casual/non-hardcore" mode;
  behavior and angle override are verified, flag name is inferred.
- Havok `hkpVehicleDefaultSteering` activation in Spintires trucks; scalar
  formula is verified, truck call-site usage is not.
- `SteeringCastor`/wheel-basis geometry in `0x76b0c0` was only inspected for
  angle use, not reimplemented as a separate geometry helper.
