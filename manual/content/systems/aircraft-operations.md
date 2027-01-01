---
title: Aircraft
summary: "How to set up helicopters, bombers, dropships and landing pads, and how aircraft fly, attack, land and reload."
category: units-movement
keys:
  - AttackController
  - AuxSound1
  - AuxSound2
  - Camera
  - CurleyShuffle
  - Dock
  - FlightLevel
  - Helipad
  - HoverPad
  - IsDropship
  - Landable
  - PadAircraft
  - PitchAngle
  - PitchSpeed
  - PoseDir
  - ReloadRate
  - RollAngle
  - Salvo
  - SeparateAircraft
  - UnitReload
related:
  - type: system
    id: repair
---

Aircraft fly over any terrain and land on [landing pads](/systems/aircraft-operations/#landing-pads) to reload. Jumpjets have a different [locomotor](/systems/locomotors/) and don't use these settings.

## Setting up an aircraft

Every aircraft needs a voxel and these settings:

```ini title="rules.ini"
[SOMEAIRCRAFT]          ; AircraftType
Locomotor=              ; has to be {4A582746-9839-11D1-B709-00A024DDAFD1}
Landable=no             ; boolean, yes if players should control it
Speed=0                 ; integer, up to 100, set it above 0
Strength=0              ; integer, health, set it above 0
ROT=0                   ; integer, turn rate, 0 is instant
Primary=                ; WeaponType, for armed aircraft
Ammo=-1                 ; integer, rounds, -1 is unlimited
Dock=                   ; list of BuildingTypes, for armed aircraft
```

```ini title="art.ini"
[SOMEAIRCRAFT]
Voxel=no                ; boolean, yes: uses a voxel model instead of an SHP
```

Players also need a [factory for aircraft](/systems/production/#aircraft) to build it. The other settings depend on what the aircraft should do:

| Aircraft | Settings |
| --- | --- |
| Attack helicopter | A weapon that fires missiles or hits instantly, see [Hovering](/systems/aircraft-operations/#hovering) |
| Bomber | A weapon with a projectile that falls, see [Strafing](/systems/aircraft-operations/#strafing) |
| Transport | [`Passengers`](/keys/passengers/) for infantry or [`Carryall=yes`](/keys/carryall/) for vehicles, see [Transports](/systems/transports/) |
| Dropship | The same as a transport, and [`IsDropship=yes`](/systems/aircraft-operations/#dropships) |

## Flying

Aircraft fly at a fixed height above the ground. In fast flight, they lower their nose, and roll to the side in turns:

```ini title="rules.ini"
[SOMEAIRCRAFT]          ; AircraftType
FlightLevel=-1          ; integer, leptons, -1 uses the global one
PitchAngle=20           ; float, degrees, lowers the nose
RollAngle=30            ; float, degrees, rolls in turns
PitchSpeed=.25          ; float, 0 to 1, share of Speed, both start above it
SlowdownDistance=500    ; integer, leptons, brakes before its destination
AuxSound1=              ; VocType, when it takes off
AuxSound2=              ; VocType, when it is about to land

[General]
FlightLevel=500         ; integer, leptons, for all other aircraft
```

Terrain and slopes don't change the speed of aircraft, but the [`Airspeed`](/keys/airspeed/) of the difficulty level does. In skirmish and multiplayer, the country's `Airspeed` does too. The veteran ability [`FASTER`](/systems/veterancy/#abilities) also works on aircraft.

Players can't send aircraft into the shroud, unless you set [`MoveToShroud=yes`](/keys/movetoshroud/). In missions, their aircraft can then fly there, but not land.

## Dropships

A dropship comes in slowly: it sinks to about a third of its flight height and raises its nose before it lands. It needs these settings:

```ini title="rules.ini"
[SOMEAIRCRAFT]          ; AircraftType
IsDropship=no           ; boolean, yes: lands like a dropship
SlowdownDistance=500    ; integer, leptons, where this begins, set it higher
FlightLevel=-1          ; integer, leptons, -1 uses the global one
PitchAngle=20           ; float, degrees, raises the nose
```

A cell is 256 leptons wide, so with the default `SlowdownDistance` the dropship only starts to sink about 2 cells before its destination, and then comes down steeply. The higher its `FlightLevel`, the more distance it needs.

## Attacking

An aircraft either [hovers](/systems/aircraft-operations/#hovering) near the target, or it [strafes](/systems/aircraft-operations/#strafing), which means that it fires while it flies over the target:

```ini title="rules.ini"
[SOMEAIRCRAFT]          ; AircraftType
Primary=                ; WeaponType, Range above 2 if the aircraft hovers
AttackController=Auto   ; Auto, Hover, Shuffle or Strafe
Salvo=-1                ; integer, shots per round, -1 is 2, or 5 if it strafes
Ammo=-1                 ; integer, rounds, -1 is unlimited
```

| `AttackController` | How the aircraft attacks |
| --- | --- |
| `Auto` | Strafes if the projectile of its weapon has [`ROT`](/keys/rot/#scope-bullettype) `0` or `1` and [`Inviso=no`](/keys/inviso/), otherwise hovers |
| `Hover` | Hovers and stays in the same position while the target is in range |
| `Shuffle` | Hovers and flies to a new position after each salvo |
| `Strafe` | Strafes |

Aircraft only fire their `Primary` weapon, or [`Elite`](/keys/elite/) at elite rank. They can't attack targets in the air, even with [`AA=yes`](/keys/aa/), and can't fire during an [ion storm](/systems/ion-storms/).

A player's aircraft uses up one round of ammo for each salvo. When it has none left, it flies to a [landing pad](/systems/aircraft-operations/#landing-pads). After reloading, it needs a new attack order.

### Hovering

A hovering aircraft normally stops about one cell closer to the target than the `Range` of its weapon, and fires from there. You can let hovering aircraft move after each salvo:

```ini title="rules.ini"
[SOMEAIRCRAFT]          ; AircraftType
Primary=                ; WeaponType
AttackController=Auto   ; Auto, Hover, Shuffle or Strafe

[SOMEWEAPON]            ; WeaponType
Range=0                 ; float, cells, set it above 2

[General]
CurleyShuffle=no        ; boolean, yes to move after each salvo with Auto
```

Otherwise, it only flies to a new position when the target gets out of range.

### Strafing

A strafing aircraft flies straight over its target. After its last shot or attempt to shoot, it continues for about `Range` plus 4 cells, then turns around and attacks again while it has ammo. A bomber needs these settings:

```ini title="rules.ini"
[SOMEAIRCRAFT]          ; AircraftType
Primary=                ; WeaponType
Salvo=-1                ; integer, most bombs per strafing run, -1 is 5
Ammo=-1                 ; integer, number of strafing runs, -1 is unlimited

[SOMEWEAPON]            ; WeaponType
Projectile=             ; BulletType
Range=0                 ; float, cells, 1 or more, where the first bomb drops
ROF=0                   ; integer, frames between two bombs

[SOMEPROJECTILE]        ; BulletType
ROT=0                   ; integer, 0 for bombs
Inviso=no               ; boolean, no for bombs
Arcing=no               ; boolean, no for bombs
```

A bomb starts with the speed and direction of the aircraft, so the `Speed` of the weapon has no effect. If the bombs land beyond the target, raise `Range`. For rockets, set `ROT=1`: they fly toward the target at the `Speed` of the weapon.

A move order ends the strafing run. The aircraft flies straight on for a moment before it turns.

## Landing pads

Aircraft reload on landing pads. Each pad has room for one aircraft:

```ini title="rules.ini"
[SOMEBUILDING]          ; BuildingType
Helipad=no              ; boolean, aircraft can land on it
UnitReload=no           ; boolean, reloads them, needs Helipad=yes

[SOMEAIRCRAFT]          ; AircraftType
Ammo=-1                 ; integer, -1 is unlimited, so it never reloads
Dock=                   ; list of BuildingTypes where it lands by itself
ReloadRate=-1           ; float, minutes at 15 fps per round, -1 is global

[General]
ReloadRate=.05          ; float, minutes at 15 fps per round, for all others
```

When an armed aircraft without passengers is in the air and has no ammo or nothing to do, it flies to a free pad of its owner. It looks for the building types in `Dock`, in this order.

Players can also send aircraft to pads that aren't in `Dock`. If the alliance is mutual, this includes the pads of an ally. If the pad is occupied, the aircraft goes to a free one from `Dock` instead or lands nearby. At an occupied [service depot](/systems/repair/#service-depots), it waits for its turn.

Reloading is free, and the player can send the aircraft away before it has all its ammo. A landing pad doesn't repair aircraft, but a service depot does.

On the ground, aircraft can only see 1 cell away, regardless of their [`Sight`](/keys/sight/). Those of players normally don't attack nearby enemies by themselves, but can return fire.

## Landing without a pad

If no pad from its `Dock` is free, an armed aircraft lands near one of its owner's buildings. It doesn't reload there, and doesn't fly to a pad that becomes free later: the player has to send it.

```ini title="rules.ini"
[SOMEAIRCRAFT]          ; AircraftType
Dock=                   ; list of BuildingTypes, for every armed aircraft

[AudioVisual]
PoseDir=0               ; integer, direction of landed aircraft, always use 0
```

Unarmed aircraft land at the destination of their order and don't need a `Dock`.

Aircraft can only land on free cells that tracked vehicles can drive on. If their destination isn't one, they choose one nearby.

## Free aircraft

A landing pad can come with a free aircraft:

```ini title="rules.ini"
[SOMEBUILDING]          ; BuildingType
HoverPad=no             ; boolean, comes with an aircraft
Helipad=no              ; boolean, yes so that the aircraft can land there
Cost=0                  ; integer, credits, include the cost of the aircraft

[General]
PadAircraft=            ; list of AircraftTypes, the first one is free
SeparateAircraft=no     ; boolean, yes turns off HoverPad for all buildings
```

The aircraft appears on the building when construction is finished. Buildings that are on the map from the start have one too, but capturing a building doesn't give the new owner another one.

All buildings with `HoverPad=yes` come with the same aircraft. For a different one, set it as [`FreeUnit`](/systems/production/#free-units) of the building, which then doesn't need `HoverPad`. This doesn't work for buildings that are on the map from the start.

## Reinforcement aircraft

You can take away the player's control of aircraft that only bring [reinforcements](/mapping/actions/taction-reinforcements/) or attack once. One of these settings is enough:

```ini title="rules.ini"
[SOMEAIRCRAFT]          ; AircraftType
Landable=no             ; boolean, no takes away control

[SOMEWEAPON]            ; WeaponType, Primary of the aircraft
Camera=no               ; boolean, yes takes away control
```

An aircraft that brings the other units of its team is also out of the player's control if the script of the team has an [Unload](/mapping/missions/tmission-unload/) action.

These aircraft don't fly away by themselves. Let the script end with a [move](/mapping/missions/tmission-move/) to a waypoint outside the playable area, where they are removed:

```ini title="map file"
[SOMESCRIPT]            ; ScriptType
0=3,5                   ; move to waypoint 5
1=8,1                   ; unload, only the transport remains in the team
2=3,6                   ; move to waypoint 6, outside the playable area
```

For this, leave [`TransportsReturnOnUnload`](/keys/transportsreturnonunload/) of the team at `no`.

They also don't fly to a landing pad by themselves. An armed one can leave its team when it is out of ammo or has nothing to do, and then skips the rest of the script.

## Losing an aircraft

An aircraft that is destroyed in the air crashes, and its passengers die. When it hits the ground, it explodes and [damages everything](/systems/warheads/#explosion-damage) normally within about 1.5 cells, including units and buildings of its owner. The explosion does 1000 damage with the [`C4Warhead`](/keys/c4warhead/), the same for all aircraft.

When an aircraft is destroyed on the ground, its [passengers](/systems/transports/#losing-a-transport) or [crew](/systems/destruction-and-debris/#vehicle-and-aircraft-crews) can get out instead.

To make crashes almost harmless, set the `Verses` of this warhead to `0%`. This also affects some [other explosions](/keys/c4warhead/), such as exploding Tiberium and barrels, but not demolition charges.

An [ion storm](/systems/ion-storms/) makes airborne aircraft crash, and an [EMP](/systems/emp-pulse/) makes aircraft close to the ground crash.

## Aircraft of the AI

Aircraft of the AI on the `Guard` mission do more by themselves than the players' aircraft:

- At yellow health or below, they fly to a service depot if their owner has at least 100 credits. The depot has to be of the type in [`RepairBay`](/keys/repairbay/), and the AI has to own one.
- Without ammo, they fly to a pad from their `Dock`.
- On a landing pad, they attack enemy vehicles outside the enemy's base, unless the AI's base is under attack.
