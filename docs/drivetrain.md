# Drivetrain subset recovered from `Game.dll` / `SpinTires.exe`

All `Game.dll` RVAs are relative to module base `0x10000000` (so RVA
`0x000aa120` is VA `0x100aa120`). All `SpinTires.exe` RVAs are relative to
base `0x400000`. Evidence is from `analysis/Game.dll/pseudocode/*.c`,
`analysis/SpinTires.exe/pseudocode/*.c`, and direct `objdump` verification of
`Spintires/Game.dll`.

## What is confirmed

### 1. Truck XML to runtime fields

`SpinTires.exe` `FUN_00aebaf0` (RVA `0x006ebaf0`) loads `classes/trucks/*.xml`:

- `Motor` node is reached through `truck+0x0c` (`Motor*`).
- `Motor/@MaxDeltaAngVel` is stored at `Motor+0x34` (string VA `0x00c3d1d8`).
- `Motor/@Torque` is stored at `Motor+0x38` (string VA `0x00c3d1e8`).
- Child nodes `ReverseGear`, `Gear`, `HighGear` have `AngVel` parsed with
  defaults `0.0 / 0.1 / 32.0` (string VA `0x00c3d264`, constants at
  `0x00c531f8 = 0.1`, `0x00c4fa74 = 32.0`) and pushed into the float vector at
  `Motor+0x48..0x4c`.
- The parser logs `Game| No engine gears!`, `No engine reverse gears!`, and
  `No engine high gears!` for missing nodes (strings at `0x00c3d1f8`,
  `0x00c3d220`, `0x00c3d248`).

`Game.dll:RVA 0x0008ecf0` (`FUN_1008ecf0`, Lua bridge) confirms the runtime
layout used by the game:

- `Motor+0x54` is the gear selector (`uint`): `0` neutral, `0xffffffff`
  reverse, otherwise a forward index.
- Reverse (`-1`) reads `gears[0]` and negates it (when `Motor+0x2b` sign/state
  matches); forward reads `gears[gear]`.
- `Motor+0x48..0x4c` is the `AngVel` float array exposed as `gearAngVelOpt`.
- `Motor+0x20` is signed vehicle speed used for direction tests.
- `Motor+0x2b` is the reverse-orientation byte used with the `-1` selector.
- `Motor+0x84` is exported as `clutchGrip`.
- Engine state lives at `*(*(truck+0x18)+0x4ec)`; its `+0x20` float is exported
  as `engineRPMRatio` (confirmed in `0008ecf0` and `000aa120`).

### 2. Gear torque / angular-velocity window

Recovered from `Game.dll:RVA 0x000ac080` (`FUN_100ac080`) and duplicated in
`000ab100` (`FUN_100ab100`) and `000aa520` (`FUN_100aa520`):

For gear `g`:

- `g == 0`: invalid/neutral.
- `g == -1`: reads `gears[0]`.
- otherwise reads `gears[g]`.
- If the selected `AngVel <= 0`, the original returns without setting outputs.

For the **last forward slot** (`g == gears.size()-1`, HighGear):

- `maxTorque = truck.torque * 1.25` (constant `0x10105f54 = 1.25`).
- `lowAngVel = 0.4` (constant `0x10105fd0 = 0.4`).
- `highAngVel = AngVel + 2.0` (constant `0x100fcd18 = 2.0`).

For all other gears (including reverse):

- `scale = max(1.0, AngVel * 0.5)` (constants `0x100fb758 = 0.5`,
  `0x100fcb74 = 1.0`).
- `maxTorque = truck.torque / sqrt(scale)`.
- `lowAngVel = AngVel * 0.5 - 2.0`.
- `highAngVel = AngVel * 2.0 + 5.0` (constant `0x10105ed0 = 5.0`).


### 3. Engine load/torque-factor target

Recovered from `Game.dll:RVA 0x000aa120` (`FUN_100aa120`), verified with
disassembly `0x100aa24c..0x100aa3a2`:

State written:

- `engineState+0x1c` = `torqueFactor` target (clamped only to `>= 0` on the
  moving/window path; clamped to `[0,1]` on the idle/direct path).
- `engineState+0x20` = smoothed `engineRPMRatio`.

Constants at `0x100aa...`:

- `0x100fcd0c = 0.1`
- `0x10105ebc = 0.001`
- `0x10105e68 = 0.0`
- `0x100fcb74 = 1.0`
- `0x10105fd0 = 0.4`
- `0x10105ed0 = 5.0`
- `0x100fb758 = 0.5`
- `0x100fcd18 = 2.0`

Logic for `gear`, `speedForward = Motor+0x20`, `reverseSign = Motor+0x2b`,
`param1` (the second argument of `000aa120`), `gears`:

1. `gear == 0`: target `torqueFactor = 0`.
2. If `gear == -1 && reverseSign`: the AngularVel window branch is taken when
   `speedForward >= 0`; otherwise the idle/direct branch is taken.
   If not that special reverse: window branch is taken when
   `speedForward <= 0`; otherwise idle/direct.
3. Window branch:
   - Use same bounds as the gear window above, except if the raw low bound is
     negative while high is positive, low is clamped to `0.0`.
   - `ratio = (param1 - low) / (high - low)`.
   - Target is `max(ratio, 0.0)`, with **no upper clamp** in the original.
4. Idle/direct branch:
   - The speed/clutch term is always rejected by the sign test in this path
     (branches at `0x100aa2b7` and `0x100aa313` go to zero), so the original
     reduces to `clamp(baseLoad * 0.1, 0.0, 1.0)` where `baseLoad` is
     `truckData+0x3e4`.
   - The full original expression is
     `(baseLoad + clutchGrip * signedSpeed * throttle) * 0.1`, clamped to
     `[0,1]`.

### 4. Engine RPM-ratio smoothing

Recovered from `Game.dll:RVA 0x000aa120`, disassembly
`0x100aa3a2..0x100aa426`:

```text
target = torqueFactor (engineState+0x1c)
current = engineRPMRatio (engineState+0x20)
if current <= target:
    rate = 0.3                       // 0x10105f58
else:                                // falling
    if gear == 0:
        rate = 0.01                  // 0x10105e88
    else if gear == -1 && reverseSign:
        rate = (speedForward < 0) ? 0.01 : clutch_rate
    else:
        rate = (speedForward > 0) ? 0.01 : clutch_rate
    clutch_rate = min(1.0, clutchGrip * 20.0) * 0.29 + 0.01
                   // 0x10105ed8 = 20, 0x10106198 = 0.29
engineRPMRatio += (target - current) * rate
```

The original applies this blend once per call with no explicit `dt` factor.

### 5. Shift timing and direction constants

Recovered from `Game.dll:RVA 0x000ac430` (`FUN_100ac430`), disassembly and
pseudocode:

- `g == 0` start: validates gear count >= 5 (logs
  `Game| Invalid shifting desired %d, max %d\n`), sets selector to `1` and
  neutral-start timer (`+0x88`) to `0.25` (`0x10105f64`).
- Changing between reverse (`-1`) and any gear (either side is `-1`): shift
  timer `+0x8c = 0.5` (`0x100fb758`).
- Downshift (`newGear < currentGear`, non-reverse): `0.75` (`0x10106064`).
- Upshift (`newGear > currentGear`): `1.5` (`0x100fca00`).
- Direction thresholds use `0.01` (`0x10105e88`).

## What is NOT yet recovered

The following areas were not fully isolated in this pass:

1. **Exact automatic gear selection helper**
   `FUN_100aa520` (`Game.dll:RVA 0x000aa520`) is only partially decompiled: it
   combines wheel traction/load, terrain/longitudinal force, gear torque
   windows, and a reverse/forward candidate loop, and has missing incoming
   register arguments (`unaff_ESI`, `extraout_ECX`). The gear-window helper it
   uses (`000ac080`) is documented above; see `docs/selector.md` for full
   selector details.
2. **Shift commit helper** `FUN_100aad50` / reverse request helpers
   `FUN_100aadc0`, `FUN_100aae30`, `FUN_100aa040` are referenced by
   `000ac430` but not fully recovered beyond the confirmed timer values.
3. **Complete torque application/impulse path** `FUN_100ab100`,
   `FUN_100ab780`, `FUN_100aabb20`, `FUN_100a8c70`, `FUN_100a8d20`,
   `FUN_100aa440`, `FUN_100ac340` couple wheel/terrain physics, per-wheel
   torque ratios, and boost/load state. The constants and gear torque scaling
   in `000ab100` match the gear window above; the full impulse integration is
   not fully recovered here.
4. **Choke / stall / engine start state machine** (`engineState+0x1a`,
   `Motor+0x74/+0x78/+0x7c`, `TruckData+0x3e0/+0x3fc`) is observed inside
   `000aa120` and `000ab100` but its complete external inputs are not fully
   resolved. `Motor+0x74` behaves as a throttle factor in `000aa120`; its
   update rules are only partially recovered.
5. **`Motor+0x84` (`clutchGrip`) population**: `FUN_100a9470`
   (`Game.dll:RVA 0x000a9470`) initializes it from XML/truck layout and has
   fallback `(Motor.torque / count) * 3.0` (`0x10105ec4 = 3.0`) branches; the
   exact `count`/override path was not fully traced.
6. **`param1` upstream meaning**: `000aa120` compares `param1` against the
   XML gear `AngVel` window, so it must be in the same angular-velocity domain
   as the XML gear table. The two callers differ: `000ab100` passes
   `abs(Motor+0x1c)` while `000ab780` derives it from `000ac080`'s upper
   window bound and `Motor+0x24`.
7. **Havok classes** in `SpinTires.exe` (`hkpVehicleDefaultEngine` vtable VA
   `0x00c0da6c`, `calcEngineTorque` RVA `0x003fc8f0`; default fields
   `minRPM=1000`, `optRPM=4000`, `maxRPM=6000`, `maxTorque=800`,
   `clutchSlipRPM=2000`; `hkpVehicleDefaultTransmission` vtable VA
   `0x00c0dbfc`, RVAs `0x003ff320/3a0/3e0/280/540/2d0`) contain a complete
   generic Havok engine/transmission model, but Spintires' truck XML uses
   `Motor/Torque` + `Gear AngVel` and the `Game.dll` Lua/vehicle path above,
   not those default RPM fields. They are documented here only to avoid
   confusing them with the active truck drivetrain.

## XML and Lua field mapping

- The gear `AngVel` vector preserves XML order: index `0` is `ReverseGear
  AngVel`, forward gears follow, and the final element is `HighGear AngVel`.
  This matches `SpinTires.exe` loader `0x006ebaf0` and `Game.dll` consumers
  `0x0008ecf0`, `0x000ac080`, `0x000ac430`, `0x000aa120`.
- `Motor/@Torque` from XML (e.g. `54894` for B-131) is used directly as the
  motor torque value in `000ac080`/`000ab100`.
- `engineState+0x1c` (`torqueFactor`) and `engineState+0x20` (`engineRPMRatio`)
  are exported to Lua by `0008ecf0`.
