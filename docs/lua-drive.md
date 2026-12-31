# Lua truck drivetrain subset

Notes on the retail Lua scripts in `Spintires/Media.zip`
(`scripts/common.lua`, `scripts/truck.lua`, `scripts/mud.lua`,
`scripts/water.lua`, `scripts/events.lua`, `scripts/game.lua`).

## Findings in the supplied scripts

- **Fuel:** no Lua fuel-consumption, fuel-level, or refuelling mechanic exists
  in these six scripts. `FuelCapacity` comes from truck XML
  (`FuelCapacity="340"` for B-131, in litres), and Lua only receives or
  displays other runtime state.
- **Torque / engine drive:** the actual gear ratios, clutch, wheel torque, and
  engine RPM integration are outside these Lua scripts (engine/runtime side).
  The truck script receives normalized `truckInput.engineRPMRatio`,
  `truckInput.torqueFactor`, `truckInput.clutchGrip`, `truckInput.pedalBrake`,
  and `truckInput.gear`, and uses them for sound, exhaust, and auxiliary
  models. `Motor/@Torque` (B-131 `54894`) and the XML gear `AngVel` values
  are static XML data, not inputs to a Lua torque curve. The main engine
  mechanics defined in `scripts/truck.lua` are the
  turbo spool model (`ProcessEngineTurbo`) and the viscous/thermal fan model
  (`ProcessEngineFan`). Both operate on normalized ratios, not raw
  newton-metres or RPM.
- **Shifting:** there is no Lua gear-ratio selection or shift-duration model.
  The script does have the neutral/clutch decision `IsInNeutralGear`, which is
  used by engine rev-up logic and is useful to gate drivetrain torque. Gear
  change sound/time bookkeeping lives in `ProcessTruckSound` and is coupled to
  sound handles and random damage state.

## Key functions in `scripts/truck.lua`

### `IsInNeutralGear(truckInput)`

Takes `{gear, pedalBrake, clutchGrip}` and returns true when `gear == 0`,
`pedalBrake > EPSILON`, or `clutchGrip <= EPSILON`; `EPSILON` is `0.00001` from
`common.lua`.

- `gear`: integer selector; `0` neutral, `-1` reverse, positive values forward.
- `pedalBrake`: normalized 0..1 brake-pedal input.
- `clutchGrip`: normalized 0..1 clutch engagement (0 = disengaged).

### `ProcessEngineFan(truck, engineRpm, torqueFactor, elapsedTime)`

Updates `truck.engineFanSpeed` (and invokes fan sound callbacks when present).

- `engineRpm`: normalized engine RPM ratio 0..1 (`truck.lastEngineRpmRatio`).
- `torqueFactor`: normalized 0..1 engine load/torque factor (`truckInput.torqueFactor`).
- `truck.engineFanSpeed`: previous normalized fan speed (0..1).
- `elapsedTime`: simulation step in seconds.
- Does not clamp the final `engineFanSpeed`; only the internal thermal clutch
  grip is clamped to 0..1.

### `ProcessEngineTurbo(engineRpmRatio, engineTorque, currentTurboSpeed, fanSize, minRpm, maxRpm, dynamicFriction, timeSinceLastRevvUp, elapsedTime)`

Exhaust/turbo spool model returning saturated 0..1 turbo speed; `engineTorque`
is the normalized engine torque/tension used by the Lua script (not raw N·m).

- `engineRpmRatio`: normalized engine RPM ratio 0..1.
- `engineTorque`: normalized 0..1 engine torque factor (`truck.engineTension`
  in `ProcessTruckEngineSound`).
- `currentTurboSpeed`: previous turbo speed ratio 0..1.
- `fanSize`: original dimensionless turbo size parameter (script examples:
  `0.09` low-RPM turbo, `0.35` high-RPM turbo).
- `minRpm` / `maxRpm`: optional normalized RPM bounds 0..1 (`nil` = no bound).
  Exhaust flow fades over a 0.15 ratio band.
- `dynamicFriction`: dimensionless spool-down damping (script uses `0.03`).
- `timeSinceLastRevvUp`: seconds since the last throttle rev-up; values below
  `0.4` force `engineRpmRatio = 1` inside the script. The initial truck value
  is `3e30`.
- `elapsedTime`: simulation step in seconds.
- Returns the new clamped turbo speed ratio 0..1.

## Other Lua functions in `scripts/truck.lua`

- `DidThrottleUpSharply` / `DidThrottleDownSharply`: operate on a
  `SAMPLE_HISTORY` object populated across frames and classify throttle input
  for rev-up/afterfire audio; not a torque or shift mechanic.
- `ProcessTruckSound`, `ProcessTruckEngineSound`, `ProcessTruckExhaust`,
  `ProcessTruck`: per-frame visual/audio state machines requiring truck sound
  handles, particle callbacks, wheel records, exhaust/steam lists, and random
  damage state. The only physics-adjacent state update in `ProcessTruck` is the
  `engineTension` smoothing toward `torqueFactor` using
  `lerp(..., min(1, 1.5*elapsedTime))` when `elapsedTime > EPSILON`.
- `InitTruck`, `StopTruckEngine`, `PlayInterpolatedSound`,
  `IsPointWithinDomain`: setup and sound/domain helpers.
- `GetAverageAngVel` and `PlayEngineSound`: wheel angular-velocity average and
  engine sound helpers.
