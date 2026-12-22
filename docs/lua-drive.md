# Lua truck drivetrain subset

The supplied Lua scripts are loaded unmodified from `Spintires/Media.zip`
(`scripts/common.lua`, `scripts/truck.lua`, `scripts/mud.lua`,
`scripts/water.lua`, `scripts/events.lua`, `scripts/game.lua`). The scripts are
kept in `Scripts`' Lua state, and the methods below call the original global
Lua functions rather than reimplementing their equations in C++.

## Findings in the supplied scripts

- **Fuel:** no Lua fuel-consumption, fuel-level, or refuelling mechanic exists
  in these six scripts. `Truck::fuelCapacity` comes from truck XML
  (`FuelCapacity="340"` for B-131, apparently litres), but Lua only receives or
  displays other runtime state. There is no original Lua fuel calculation to
  call, so none was invented.
- **Torque / engine drive:** the actual gear ratios, clutch, wheel torque, and
  engine RPM integration are outside these Lua scripts (engine/runtime side).
  The truck script receives normalized `truckInput.engineRPMRatio`,
  `truckInput.torqueFactor`, `truckInput.clutchGrip`, `truckInput.pedalBrake`,
  and `truckInput.gear`, and uses them for sound, exhaust, and auxiliary
  models. `Truck::torque` (B-131 `54894`) and `Truck::gears` (`AngVel` values)
  are static XML data, not inputs to a Lua torque curve. The most useful
  standalone original engine mechanics found in `scripts/truck.lua` are the
  turbo spool model (`ProcessEngineTurbo`) and the viscous/thermal fan model
  (`ProcessEngineFan`). Both operate on normalized ratios, not raw
  newton-metres or RPM.
- **Shifting:** there is no Lua gear-ratio selection or shift-duration model.
  The script does have the neutral/clutch decision `IsInNeutralGear`, which is
  used by engine rev-up logic and is useful to gate drivetrain torque. Gear
  change sound/time bookkeeping lives in `ProcessTruckSound` and is coupled to
  sound handles and random damage state; it was not wrapped.
- `GetAverageAngVel` was already callable as `Scripts::averageAngVel` and is
  unchanged. `PlayEngineSound` remains callable as `Scripts::engineSound`.

## Callable methods added to `Scripts`

All methods throw `std::runtime_error` if the Lua state/global is missing, the
call fails, or the result has the wrong type. Values are passed to the
original Lua functions using the same field names and argument order.

### `bool isInNeutralGear(int gear, float pedalBrake, float clutchGrip)`

Calls `IsInNeutralGear({gear, pedalBrake, clutchGrip})` from `truck.lua`.
Returns true when `gear == 0`, `pedalBrake > EPSILON`, or
`clutchGrip <= EPSILON`; `EPSILON` is `0.00001` from `common.lua`.

- `gear`: integer selector; `0` neutral, `-1` reverse, positive values forward.
- `pedalBrake`: normalized 0..1 brake-pedal input.
- `clutchGrip`: normalized 0..1 clutch engagement (0 = disengaged).

### `float processEngineFan(float engineRpm, float torqueFactor, float currentFanSpeed, float elapsedTime)`

Calls `ProcessEngineFan(truck, engineRpm, torqueFactor, elapsedTime)` and
returns the updated `truck.engineFanSpeed`. The temporary `truck` table only
contains `engineFanSpeed`; the function's sound calls are no-ops because the
sound handles are nil.

- `engineRpm`: normalized engine RPM ratio 0..1 (the script passes
  `truck.lastEngineRpmRatio`).
- `torqueFactor`: normalized 0..1 engine load/torque factor (the script passes
  `truckInput.torqueFactor`).
- `currentFanSpeed`: previous normalized fan speed (0..1; the script stores
  this in `truck.engineFanSpeed`).
- `elapsedTime`: simulation step in seconds.
- Returns the new normalised fan speed. The original Lua does not clamp the
  final value; only the internal thermal clutch grip is clamped to 0..1.

### `float processEngineTurbo(float engineRpmRatio, float engineTorque, float currentTurboSpeed, float fanSize, std::optional<float> minRpm, std::optional<float> maxRpm, float dynamicFriction, float timeSinceLastRevvUp, float elapsedTime)`

Calls the original `ProcessEngineTurbo(...)` and returns its saturated 0..1
turbo speed. This is the exhaust/turbo spool model; `engineTorque` is the
normalized engine torque/tension used by the Lua script (not raw N·m).

- `engineRpmRatio`: normalized engine RPM ratio 0..1.
- `engineTorque`: normalized 0..1 engine torque factor (`truck.engineTension`
  in `ProcessTruckEngineSound`).
- `currentTurboSpeed`: previous turbo speed ratio 0..1.
- `fanSize`: original dimensionless turbo size parameter (script examples:
  `0.09` low-RPM turbo, `0.35` high-RPM turbo).
- `minRpm` / `maxRpm`: optional normalized RPM bounds 0..1. `std::nullopt`
  maps to Lua `nil` (no bound). Exhaust flow fades over a 0.15 ratio band.
- `dynamicFriction`: dimensionless spool-down damping (script uses `0.03`).
- `timeSinceLastRevvUp`: seconds since the last throttle rev-up; values below
  `0.4` force `engineRpmRatio = 1` inside the script. The initial truck value
  is `3e30`.
- `elapsedTime`: simulation step in seconds.
- Returns the new clamped turbo speed ratio 0..1.

## Lua functions examined but not wrapped

- `DidThrottleUpSharply` / `DidThrottleDownSharply`: operate on a
  `SAMPLE_HISTORY` object populated across frames and only classify throttle
  input for rev-up/afterfire audio; not a torque or shift mechanic.
- `ProcessTruckSound`, `ProcessTruckEngineSound`, `ProcessTruckExhaust`,
  `ProcessTruck`: large per-frame visual/audio state machines requiring truck
  sound handles, particle callbacks, wheel records, exhaust/steam lists and
  random damage state. They are not safe standalone calls with the subset of
  native bindings implemented here. The only physics-adjacent state update in
  `ProcessTruck` is the `engineTension` smoothing toward `torqueFactor` using
  `lerp(..., min(1, 1.5*elapsedTime))` when `elapsedTime > EPSILON`; that is an
  inline operation, not a separate original Lua function, so no synthetic
  global was added.
- `InitTruck`, `StopTruckEngine`, `PlayInterpolatedSound`,
  `IsPointWithinDomain`: setup or sound/domain helpers, not independently
  useful drive mechanics.

All new behavior is additive; existing `averageAngVel` and `engineSound`
behavior is unchanged.
