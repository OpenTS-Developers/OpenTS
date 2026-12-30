---
title: Power
summary: "How buildings produce and use power, what stops working during low power, and what happens to buildings that are switched off."
category: buildings-economy
keys:
  - BestLowPowerBuildRateCoefficient
  - CloakGenerator
  - ConditionYellow
  - DamageDelay
  - FreeRadar
  - FreeRadarOnLowPower
  - IsPowered
  - LaserFencePost
  - MinProductionSpeed
  - Power
  - Powered
  - Radar
  - SensorArray
  - SensorsSight
  - SpeakDelay
  - TogglePower
  - WorstLowPowerBuildRateCoefficient
related:
  - type: system
    id: emp-pulse
  - type: system
    id: ai-base-building
  - type: event
    id: TEVENT_LOW_POWER
  - type: action
    id: TACTION_TURN_OFF_ATTACHED
  - type: action
    id: TACTION_TURN_ON_ATTACHED
---

Each player has low power when their buildings use more power than they produce. More power than needed doesn't make anything faster, and allies can't use it.

## Power plants

A building with a positive `Power` is a power plant. With a negative one, it uses power:

```ini title="rules.ini"
[SOMEBUILDING]          ; BuildingType
Power=0                 ; integer, power it produces, or uses if below 0
```

A damaged building produces less, in proportion to its health. Damage doesn't change how much a building uses.

A building counts as soon as it is placed, even during its buildup. If it is [switched off](/systems/power/#switched-off-buildings), it neither produces nor uses power. An [EMP](/systems/emp-pulse/) doesn't change how much it produces or uses.

In a mission, the player's buildings only count once the player has discovered them.

Add a new power plant to [`PrerequisitePower`](/keys/prerequisitepower/), or it doesn't count as a `POWER` prerequisite. If the AI should build it when it needs power, set it as the [`RegularPowerPlant`](/keys/regularpowerplant/) or [`AdvancedPowerPlant`](/keys/advancedpowerplant/) of its side.

## Low power

Low power has these effects on a player's base:

| What | During low power |
| --- | --- |
| Production | Usually takes [longer](/systems/power/#build-speed), but never stops |
| Buildings that use power | Slowly [lose health](/systems/power/#damage) |
| Buildings with `Powered=yes` that use power or [produce cash](/systems/produce-cash/) | Defenses can't fire, and [some other functions](/systems/power/#buildings-that-need-power) stop |
| Radar | Goes off, unless the map has [`FreeRadar=yes`](/keys/freeradar/) and [`FreeRadarOnLowPower=yes`](/keys/freeradaronlowpower/) |
| Superweapons from buildings, with [`IsPowered=yes`](/keys/ispowered/) | Stop charging and can't be fired, even if they are charged. With [`UseChargeDrain=yes`](/keys/usechargedrain/), they also lose their charge |
| New superweapons from buildings | Don't start charging, even with `IsPowered=no` |
| Active [firestorm defense](/systems/laser-fences/) | Goes down, if its superweapon has `IsPowered=yes` and `UseChargeDrain=yes` |

Everything else works as usual: refineries, service depots, helipads, hospitals, armories and gates, even with `Powered=yes`.

How much power is missing only changes the build speed.

When there is enough power again, everything normally starts again automatically.

The AI is affected in the same way. In skirmish and multiplayer, it normally [builds a power plant](/systems/ai-base-building/#power-plants) before a building that would use more power than it has.

A trigger can check for low power with the event [Power Low](/mapping/events/tevent-low-power/).

## Buildings that need power

With these settings, low power stops the weapons of a building and some other functions:

```ini title="rules.ini"
[SOMEBUILDING]          ; BuildingType
Powered=no              ; boolean, yes to make it need power
Power=0                 ; integer, set it below 0
TogglePower=yes         ; boolean, with no, fewer functions stop
```

With `Powered=no`, all of this works during low power. With `Powered=yes`, it depends on `TogglePower`:

| Building with `Powered=yes` | `TogglePower=yes` | `TogglePower=no` |
| --- | --- | --- |
| Defense | Can't fire | Can't fire |
| [Produces cash](/systems/produce-cash/) | Payments pause | Payments pause |
| [Laser fence](/systems/walls-and-gates/#fence-power) post | The fence goes down | Works |
| [Cloak generator](/systems/cloaking/) | The field shrinks and disappears | An existing field stays |
| [Sensor array](/systems/cloaking/), or any building with a [`SensorsSight`](/keys/sensorssight/) above `0` | Doesn't detect anything | Works |
| EMP cannon ([`EMPulseCannon=yes`](/keys/empulsecannon/)) | Can't fire | Works, if its superweapon has `IsPowered=no` |
| [Spotlight](/keys/hasspotlight/) | Goes out | Works |
| [Powered animations](/systems/building-animations/#power) | Freeze or disappear | Play as usual |

The glow of a light post ([`LightIntensity`](/keys/lightintensity/)) doesn't go out during low power, even with `Powered=yes`.

## Build speed

During low power, the build speed depends on how much of the used power the player's buildings produce. These settings limit it:

```ini title="rules.ini"
[General]
BestLowPowerBuildRateCoefficient=.75  ; float, set it above the other two
WorstLowPowerBuildRateCoefficient=.3  ; float, lower limit
MinProductionSpeed=.5                 ; float, lower limit, higher one is used
```

A build speed of `1` is normal, and with `.5`, everything takes about twice as long:

```text
build speed = produced power / used power
              at most BestLowPowerBuildRateCoefficient
              at least WorstLowPowerBuildRateCoefficient
              at least MinProductionSpeed
build time  = normal build time / build speed
```

Set at least one of the two lower limits above `0`, and neither above `1`. For the normal build time, see [Production](/systems/production/).

A change also affects what is already being built.

## Damage

During low power, buildings with a negative [`Power`](/keys/power/#scope-buildingtype) lose a little health again and again, until they are at yellow health ([`ConditionYellow`](/keys/conditionyellow/)):

```ini title="rules.ini"
[General]
DamageDelay=1           ; float, minutes at 15 fps
```

Each time, they usually lose 1 point of health.

## Switching buildings off

The player can switch off buildings, so that they no longer use power:

```ini title="rules.ini"
[SOMEBUILDING]          ; BuildingType
TogglePower=yes         ; boolean, no to prevent it
Power=0                 ; integer, set it below 0, or use Powered=yes
Powered=no              ; boolean, yes also allows it without using power
```

To do this, the player clicks on the power button of the sidebar or presses the hotkey for [Power Mode](/commands/togglepower/), and then clicks on the building. The AI never switches its buildings off.

In a mission, the trigger actions [Turn off building](/mapping/actions/taction-turn-off-attached/) and [Turn on building](/mapping/actions/taction-turn-on-attached/) can do this too.

### Switched-off buildings

More of a building's functions stop when it is switched off than during low power, even with `Powered=no`:

| What | While the building is switched off |
| --- | --- |
| Power | It neither produces nor uses any |
| Defense, EMP cannon | Can't fire |
| Laser fence, cloak field, sensors, spotlight | Stop |
| Glow of a light post | Goes out |
| Refinery, service depot, helipad, hospital, armory | No new units can enter or dock |
| Factory | Builds nothing. If no other factory can build the current unit or building, it is normally on hold until a suitable factory is switched on again |
| Radar | Goes off, unless another radar building is switched on or the map has [`FreeRadar=yes`](/keys/freeradar/) |
| Superweapon with `IsPowered=yes` | Stops charging and can't be fired, unless another building with it is switched on |
| Active firestorm defense | Goes down, unless another [`GDIFirestormGenerator`](/keys/gdifirestormgenerator/) is switched on |
| Cash production | Only pauses with `Powered=yes` |

The building still counts as a prerequisite.

It stays off until its owner or a trigger switches it on again, even after it is captured.

## Warnings and displays

EVA normally warns the player when low power begins, and repeats the warning after a while ([`SpeakDelay`](/keys/speakdelay/)). This only happens while the player owns a building from [`BuildConst`](/keys/buildconst/), so there is no warning in a mission without a Construction Yard.

To see the exact numbers, the player can hold the mouse over the [power bar](/systems/sidebar/#power-bar).

A selected power plant shows the same two numbers for the whole base, not for this building. After infiltrating an enemy power plant with a spy, the player can see the enemy's numbers by selecting that plant.
