# Fuel, refuelling and spawn damage

> Historical note: references to a standalone `src/` C++23 port describe retired code. The recovered constants and behavior remain evidence for the byte-exact decompilation in `decomp/`.

Recovered from the supplied `Spintires/SpinTires.exe` (image base `0x400000`)
and `Spintires/Game.dll` (image base `0x10000000`) plus the installed truck and
addon XML. Addresses below are module-relative RVAs, matching the
`analysis/<module>/pseudocode/<rva>.c` names. No original module is loaded,
patched or executed. The standalone implementation is `src/fuel.hpp`
(`namespace spin::fuel`).

## Object fields and XML capacity

All truck/fuel state is on the truck physics object (`truck->8`, reached as
`*(truck+8)` in the pseudocode):

| Offset | Type | Meaning |
|---:|---|---|
| `+0x318` | `float` | current fuel, litres |
| `+0x31c` | `float` | fuel capacity, litres |
| `+0x320` | `uint` | current repair points |
| `+0x324` | `uint` | repair-point capacity |
| truck `+0xb0` | `int` | current structural damage |
| truck `+0xb4` | `int` | structural damage capacity |

`FUN_00ad51c0` (RVA `0x006d51c0`, truck/addon constructor) stores the integer
`TruckData/FuelCapacity` parsed as a float at `+0x31c`, and the integer
`TruckData/RepairsCapacity` at `+0x324`. Missing values read as zero. The
catalog scanner `FUN_00b0a660` (RVA `0x0070a660`) reads the same attributes;
`TruckData/Damage/Capacity` is also present in the binary strings and in truck
XML (e.g. `Damage Capacity="500"` for B-131, `400` for GAZ-66). A fuel addon
is itself a truck-addon object with its own `+0x31c`; `b130_fuel_load.xml`
declares `<TruckData FuelCapacity="1600" />` and `<FuelMass><Body Mass="1600" />`.

The standard setter `FUN_00ad2470` (RVA `0x006d2470`) clamps to
`[0, capacity]`, stores `+0x318`, and then computes the normalized ratio
`fuel / capacity` only when `capacity > 0.0001` (double constant at
`0x00c56e88` = `0.0001`). It feeds that ratio to the linked gauge/part entries.
The Game.dll twin `FUN_10092ed0` (RVA `0x00092ed0`) is the raw setter and does
not clamp; all callers shown clamp before calling it.

## Spawn semantics (STG record)

The STG truck consumer `FUN_00b65af0` (RVA `0x00765af0`) reads each record's
`fDamage` and `fFuel` floats (record offsets `+0x94` and `+0x98`) as
**percentages**, not litres or raw damage points. Both are divided by
`100.0` (double at `0x00c56eb8`) and clamped to `[0, 1]`:

```
fuelFraction   = clamp(fFuel   / 100.0, 0, 1)
damageFraction = clamp(fDamage / 100.0, 0, 1)
fuel           = capacity * fuelFraction
currentDamage  = ROUND(damageCapacity * damageFraction)
```

The fuel value is written with `FUN_00ad2470`. The damage is stored by
`FUN_00ae4b10` (RVA `0x006e4b10`), which also writes a performance factor to
`truck+0xc -> +0x80`:

```
r      = clamp((currentDamage / damageCapacity - 0.7) / 0.2, 0, 1)
factor = 1 - r * 0.5
```

(constants `0x00c56fb8 = 0.7`, `0x00c56ea8 = 0.2`, `0x00c56d68 = 0.5`; when
`damageCapacity == 0` the original returns after storing damage only).

A separate post-spawn loop in `FUN_00b65af0` visits trucks whose gear table at
`truck+0xc` is empty or has size 2, and overwrites fuel with
`capacity * 0.5` and repair points with `repairsCapacity` (the `cap * 0.5`
constant is the double at `0x00c56d68`).

The live spawn save/network path `FUN_005f5690` (RVA `0x005f5690`) copies the
float fuel/capacity pair at `+0x318/+0x31c` at state offsets `+0x238/+0x234`;
`FUN_00b3cb90` (RVA `0x0073cb90`) serializes the current fuel at packet offset
`+0x3c`. `docs/spawn.md` describes the STG file layout itself.

## Continuous fuel consumption

The simulation update `FUN_00b923e0` (RVA `0x007923e0`) subtracts

```
nextFuel = clamp(fuel - fuelRate * difficultyScale * dt, 0, capacity)
```

where `difficultyScale` comes from settings byte `settings+0x8a`
(`isHardcore`): `0.6f` (float at VA `0x00c536e0`) when zero / casual, `1.0f`
when non-zero / hardcore. This matches the `game_casual_fuel` string; the
casual mode burns 60% of the hardcore rate. The update then calls
`FUN_00ad2470`.

`fuelRate = FUN_00ae5450` (RVA `0x006e5450`) is computed on the truck:

```
gearValue = gears[gearIndex]            // gears: +0x48 vector, index: +0x54
                                       // index < 0 uses gears[0]; index == 0 -> rate 0
engine = (gearIndex == gears.size()-1)
             ? engineOutput * 1.25
              : engineOutput / sqrt(max(1, 0.5 * gearValue))
engine *= 2.0e-6
if (engineState+0x2a != 0) engine *= 2.2

wheel = sum over wheels (truck+0x144 vector) whose part kind (+0x7c) == 1:
            pow(wheelPower // part+0x74, 4.0) * abs(wheelSpeed // part+0xe0) * 0.0026
if (truck+0x64 == 2) wheel *= 1.8

rate = (engine + wheel) * loadFactor
```

`engineOutput` is the float at `engineState+0x38` (engine state pointer is
`truck+0xc`). `pow` is the CRT import called through the IAT at
`0x00beb5f4`. Constants are doubles: last-gear gain `0x00c56ec8 = 1.25`,
half `0x00c56d68 = 0.5`, engine coefficient `0x00c57158 = 2.0e-6`,
engine flag scale `0x00c57150 = 2.2`, wheel coefficient
`0x00c57160 = 0.0026`, wheel exponent `0x00c56ee8 = 4.0`, drive-mode-2 scale
`0x00c57130 = 1.8`. `loadFactor` is the value returned by `FUN_00ae52c0`
(RVA `0x006e52c0`, called with `(truck, 0, 1)`); it depends on live engine
input state and is an input to `spin::fuel::fuelRate` rather than a constant.
At VA `00ae55ea–00ae5616`, `fmul st(1),st` halves the angular velocity;
`fcom st(2)` and the two `fstp` paths retain its maximum with 1. The final
`fxch` leaves **0.5 as exponent**, not base, for `_CIpow`. The denominator
is rounded to float before division. The call at `00ae555c` similarly pushes
the wheel value first, then exponent 4.

### Skip-time fuel

When the map/wait time-skip is confirmed, `FUN_00b74e00` (RVA `0x00774e00`)
previews the cost and installs the callback `FUN_00b71830` (RVA `0x00771830`).
The callback recomputes only the engine term and subtracts

```
cost = engineTerm * 6.0e-5 * elapsedSeconds
```

(double `0x00c57640 = 6.0e-5`), skipping trucks whose gear table is empty or
of size 2. Time wrap handling adds the double at `0x00c56fa0 = 24.0` when the
delta is negative. The preview in `FUN_00b74e00` uses the same
`6.0e-5` multiplier.

## Refuelling rules

### Fuel-station dialog

`FUN_0049a010` (RVA `0x0009a010`) constructs `DIALOG_FUEL_STATION`.
`FUN_004996e0` (RVA `0x000996e0`) fills its controls and computes the preset
increment stored at dialog `+0x34`:

```
quarter = ROUND(capacity * 0.25 + 0.5)
```

`FUN_00499380` (RVA `0x00099380`; Game.dll twin `FUN_10018a10`, RVA
`0x00018a10`) handles increments:

* case 4 / 6: `+quarter` / `-quarter`
* case 5 / 7: `+capacity` / `-capacity`
* case 8: cycle target vehicle

The delta is clamped so `fuel + delta` stays in `[0, capacity]`, then
`FUN_00ad2470` stores the result. The UI/sound update and
`game/fuel` vs `game/fuel_drop` selection happen only when
`abs(delta) > 0.0001` (double `0x00c56e88`). `FUN_00499c40` (RVA
`0x00099c40`) merely formats `current / capacity` in whole litres;
`FUN_00099230` / `FUN_10018880` refresh when rounded fuel changes.
Game.dll's `FUN_10019640` (RVA `0x00019640`) uses the same integer display.

### Network/garage refuel request (FuelAndRepair message)

`FUN_00b3d0a0` (RVA `0x0073d0a0`, SpinTires side) and `FUN_10078bf0`
(RVA `0x00078bf0`, Game.dll server side) apply a `MsgClientServerFuelAndRepair`
request. They locate the vehicle by short id (`+0x48` on the truck), verify
the requesting Steam user, then:

* Repairs: requested repair points (message `+0x20`) are capped by the
  vehicle's current damage `truck+0xb0`; `FUN_00ae4b10` stores the reduced
  damage. The Game.dll copy caps by `truck+0xb0` as unsigned.
* Fuel: a **positive** integer request (message `+0x1c`) is required
  (non-positive is ignored; comparison is `<= 0`). The reported/acknowledged
  amount is `min(request, trunc(capacity) - trunc(fuel))` (the binary uses
  `cvttsd2si`, i.e. truncation toward zero, via `FUN_008bac20` RVA
  `0x008bac20`). If that amount is positive, new fuel is
  `min(capacity, fuel + request)`, clamped by `FUN_00ad2470`. Only the main
  vehicle object is targeted by this message; addons have their own fuel
  fields but are not refuelled here.
* Successful repair/fuel emits `game/repair`, `game/fuel`, and displays
  `game_damage_repaired` / `game_fuel_fueled`. Failure to find the user/vehicle
  returns false.

### Garage reset / recovery

`FUN_00765af0`'s post-spawn branch described above also restores every addon
in `truck+0x130` to `0.5 * addonCapacity` fuel and full repair points.
`FUN_00ad2470` is called directly with `capacity * 0.5` (double `0x00c56d68`).
`FUN_007741f0` (RVA `0x007741f0`) calls `FUN_00ad2470(0)` inside its rescue
and zero-load-point handling.

## Integration usage

Include `src/fuel.hpp` (no project dependencies) and use:

```cpp
#include "fuel.hpp"

float capacity = spin::fuel::setFuel(declaredLitres, forAddon); // clamp only

// STG spawn record: fFuel/fDamage are percentages 0..100.
float fuel = spin::fuel::spawnFuelFromPercent(truck.fuelCapacity, spawn.fuel);
int damage = spin::fuel::spawnDamageFromPercent(damageCapacity, spawn.damage);
float perf = spin::fuel::damagePerformanceFactor(damage, damageCapacity);

// Per-frame simulation (dt seconds, hardcore = settings isHardcore).
spin::fuel::RateInputs in;
in.engineOutput = engineState.output38;
in.gearIndex    = engineState.gear54;
in.gearTable    = std::span{gears};          // float vector at +0x48
in.wheels       = std::span{wheelInputs};    // kind/power/speed per wheel
in.driveMode2   = (truck.field64 == 2);
in.engineFlag2A = (engineState.byte2A != 0);
in.loadFactor   = recoveredLoadFactor;       // FUN_00ae52c0(truck,0,1)
float rate = spin::fuel::fuelRate(in);
fuel = spin::fuel::consumeFuel(fuel, capacity, rate, dt, hardcore);

// Skip-time confirmation.
fuel = spin::fuel::consumeSkippedTime(fuel, capacity, in, elapsedSeconds);

// Fuel-station +/- buttons and quarter/full presets.
auto adj = spin::fuel::applyStationPreset(
    fuel, capacity, spin::fuel::StationPreset::Quarter, +1);

// Client/server FuelAndRepair message amount (integer litres).
auto rr = spin::fuel::refuelRequest(fuel, capacity, requestedLitres);
fuel = rr.fuel; // rr.reported is the acknowledged integer litres
int damage = spin::fuel::applyRepairRequest(damage, requestedDamagePoints);
```

The header does not invent default consumption constants beyond the recovered
coefficients. If the reconstruction has no live engine/load model yet, pass a
caller-computed `loadFactor` (0 disables consumption) and populate
`engineOutput`, `gearIndex`, `gears`, wheel `power/speed/kind`, `driveMode2`
and `engineFlag2A` from the truck state; `fuelRate` then applies the exact
recovered scaling. All clamp/refuel/spawn helpers work independently of that
model and are covered by their RVA comments.

## Constant map

| VA (module) | Value | Used by |
|---|---:|---|
| `0x00c56e88` (exe, double) | `0.0001` | setter ratio threshold, UI delta threshold |
| `0x00c56eb8` (exe, double) | `100.0` | STG `fFuel`/`fDamage` percent divisor |
| `0x00c56e68` (exe, double) | `0.25` | station quarter preset |
| `0x00c56d68` (exe, double) | `0.5` | half-tank defaults, pow base, damage factor |
| `0x00c536e0` (exe, float) | `0.6f` | casual consumption scale |
| `0x00c56ec8` (exe, double) | `1.25` | last gear engine term |
| `0x00c57158` (exe, double) | `2.0e-6` | engine fuel coefficient |
| `0x00c57160` (exe, double) | `0.0026` | wheel fuel coefficient |
| `0x00c56ee8` (exe, double) | `4.0` | wheel power exponent |
| `0x00c57130` (exe, double) | `1.8` | drive mode 2 wheel scale |
| `0x00c57150` (exe, double) | `2.2` | engine state `+0x2a` scale |
| `0x00c57640` (exe, double) | `6.0e-5` | time-skip fuel coefficient |
| `0x00c56fb8` (exe, double) | `0.7` | damage performance threshold |
| `0x00c56ea8` (exe, double) | `0.2` | damage performance span |
| `0x00c56fa0` (exe, double) | `24.0` | time delta wrap |

Game.dll fuel constants are the same meaning at its own addresses:
`0x10105ebc` float `0.001`, `0x10105e68` float `0.0`, `0x100fb758` float
`0.5`, `0x10105f64` float `0.25`, `0x100fcd0c` float `0.1`,
`0x100fcb74` float `1.0`.
