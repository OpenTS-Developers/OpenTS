---
title: Movement
summary: "How fast units move and turn, which terrain they can cross, how they find their way, and what they do when something is in the way."
category: units-movement
keys:
  - Speed
  - ROT
  - Accelerates
  - AccelerationFactor
  - DeaccelerationFactor
  - SlowdownDistance
  - TrackedUphill
  - TrackedDownhill
  - WheeledUphill
  - WheeledDownhill
  - MovementZone
  - SpeedType
  - Crusher
  - Crushable
  - CrushSound
  - TiltsWhenCrushes
  - Crush
  - PathDelay
  - BlockagePathDelay
  - CloseEnough
  - ThreatAvoidanceCoefficient
  - MoveToShroud
  - PlayerScatter
  - Incoming
  - IsTrain
  - MovementRestrictedTo
  - Passive
related:
  - type: enum
    id: LandType
  - type: enum
    id: SpeedType
  - type: enum
    id: MZoneType
  - type: system
    id: locomotors
  - type: system
    id: terrain
  - type: system
    id: walls-and-gates
  - type: system
    id: target-selection
---

Every unit has a [locomotor](/systems/locomotors/), which determines how it moves, such as driving, walking or flying. Most of the settings on this page are for units on the ground. For flying ones, see [Aircraft](/systems/aircraft-operations/).

## Speed

Every unit has a top speed:

```ini title="rules.ini"
[SOMEUNIT]              ; InfantryType, UnitType or AircraftType
Speed=0                 ; integer, 0 to 100, set it above 0
```

With the same `Speed`, vehicles with the drive [locomotor](/systems/locomotors/), the one for wheels and tracks, are about 1.5 times as fast as infantry, mechs and hover units. But only they, ships and subterranean units that are driving are slowed down by:

- **Terrain:** each [land type](/systems/terrain/) has a percentage for every [`SpeedType`](/keys/speedtype/), such as `Track` in `[Rough]`. On bridges, the one in `[Road]` is used.
- **Slopes:** see [Slopes](/systems/movement-and-terrain/#slopes).
- **Damage:** they are slower at [yellow health](/keys/conditionyellow/) or below.

Everything else moves at the same speed on all terrain that it can enter.

The speed also depends on the [difficulty](/systems/difficulty/#multipliers) and, except in missions, on the [country](/systems/countries/#bonuses). A speed [crate](/systems/crates/) and the `FASTER` [ability](/systems/veterancy/) make most units faster, and a [limpet](/keys/limpetfactor/) slows a vehicle down.

## Speeding up and braking

Vehicles with the drive [locomotor](/systems/locomotors/) speed up gradually and brake before they arrive:

```ini title="rules.ini"
[SOMEVEHICLE]             ; UnitType
Accelerates=yes           ; boolean
AccelerationFactor=.03    ; float, share of full speed gained per frame
SlowdownDistance=500      ; integer, leptons, where it starts to brake
DeaccelerationFactor=.002 ; float, higher brakes harder
```

Once the vehicle is within `SlowdownDistance` of its destination, it slows down until it has 30% of its full speed or has arrived.

The two factors also apply when the vehicle gets to faster or slower terrain on the way.

## Slopes

Vehicles with the drive [locomotor](/systems/locomotors/) can have a different speed uphill and downhill:

```ini title="rules.ini"
[General]
TrackedUphill=1         ; float, above 0, for SpeedType=Track
TrackedDownhill=1       ; float, above 0, for SpeedType=Track
WheeledUphill=1         ; float, above 0, for all other SpeedTypes
WheeledDownhill=1       ; float, above 0, for all other SpeedTypes
```

The speed that the [terrain](/systems/movement-and-terrain/#speed) allows is multiplied by these values, so `.5` is half as fast.

A vehicle can't get faster than its full speed. A value above `1` only helps if the terrain or damage slows the vehicle down.

Set all four above `0`. With `0`, vehicles drive at half of their full speed instead of being stopped, and with a negative value, they can get stuck on the slope.

## Turning

`ROT` is the turn rate of vehicles, aircraft and turrets:

```ini title="rules.ini"
[SOMETECHNO]            ; vehicle, aircraft or building with a turret
ROT=0                   ; integer, up to 127, 0 turns immediately
```

How much it matters for the movement of a unit depends on its [locomotor](/systems/locomotors/):

- Vehicles with the drive locomotor can turn by up to 90 degrees while they drive, and `ROT` doesn't change these curves. They stop and turn on the spot for sharper turns, and before they start in another direction.
- Mechs stop for each change of direction until they have turned.
- Hover units change their direction of travel twice as fast as `ROT`.
- Infantry on foot always turns immediately.
- Jumpjets use [`TurnRate`](/keys/turnrate/) in the air instead of `ROT`.

## Where a unit can go

Two settings determine which terrain a unit can cross:

```ini title="rules.ini"
[SOMEUNIT]              ; InfantryType, UnitType or AircraftType
SpeedType=              ; SpeedType, vehicles only, default depends on Crusher
MovementZone=Normal     ; movement zone, use Infantry for most infantry
```

- **[`MovementZone`](/reference/enums/movement-zone/) is for the pathfinding.** It determines where the game looks for a way, such as only on land or also across water.
- **[`SpeedType`](/reference/enums/speed-type/) is for the movement itself.** It determines which terrain the unit can enter, and for most vehicles also their [speed](/systems/movement-and-terrain/#speed) there. It chooses the percentage in the section of each [land type](/systems/terrain/), and terrain with `0%` is impassable. Infantry always uses `Foot`.

A unit can only cross terrain that both of them allow. For example, a hover unit that can cross water:

```ini title="rules.ini"
[Water]
Hover=100%

[HVR]                   ; Hover MLRS
SpeedType=Hover
MovementZone=AmphibiousDestroyer
```

With `MovementZone=Normal`, it would stop at the shore, because an order to a place outside the zone normally sends the unit to a place nearby that it can reach. With `Hover=0%`, it would accept orders across the water, but find no way.

On a bridge, the terrain below doesn't matter. Units on the ground can only get to a different height on slopes, so they can't cross cliffs, regardless of their settings.

To limit a vehicle to a single land type, such as rails, use [`MovementRestrictedTo`](/keys/movementrestrictedto/).

## Obstacles

What a unit does when something is in its way depends on what it is:

| In the way | What the unit does |
| --- | --- |
| Own or allied unit that stands still | Goes around it. If there is no other way, the other unit moves aside. The unit may also stop if it is already near its destination. See [`CloseEnough`](/keys/closeenough/). |
| Own or allied unit that moves | Waits, and [goes around it](/systems/movement-and-terrain/#finding-a-way) if this takes too long |
| Own or allied building | Goes around it. [Gates](/systems/walls-and-gates/#gates) open. |
| Enemy unit or building | [Crushes](/systems/movement-and-terrain/#crushing) it if possible. Otherwise goes around it or attacks it. A unit without a `Primary`, or whose weapons can't hit it, can only go around. |
| [Cloaked](/systems/cloaking/) enemy | Goes around it, even if the player can't see it. If there is no other way, the unit normally stops, and the enemy uncloaks. |
| [Wall](/systems/walls-and-gates/) | Crushes it, or shoots at it if its `Primary` can destroy walls. Otherwise goes around it. |
| Tree or rock | Infantry with [`MovementZone=Infantry`](/keys/movementzone/) or `InfantryDestroyer` walks past it if there is room in the cell. Other infantry goes around it. Vehicles go around it, or shoot at it if they can destroy it, which needs a warhead with [`Wood=yes`](/keys/wood/). |

Vehicles on the `Sleep`, `Sticky` or `Unload` mission don't move aside. If you place one of them in a narrow passage on a map, it blocks the way for its own side.

If there is no way to the destination, the unit normally drops its order and stands still. The player doesn't hear a sound or see a message.

## Crushing

A vehicle with `Crusher=yes` drives over crushable enemies and destroys them immediately, regardless of their health:

```ini title="rules.ini"
[SOMEVEHICLE]           ; UnitType
Crusher=no              ; boolean
MovementZone=Normal     ; Crusher or Destroyer for walls and overlays
TiltsWhenCrushes=yes    ; boolean, tilts when it drives over sandbags

[SOMEOBJECT]            ; unit, building, overlay or TerrainType
Crushable=no            ; boolean, default is yes for infantry
CrushSound=             ; VocType, when it is crushed

[CombatDamage]
Crush=1.5               ; float, cells, distance for AI vehicles
```

Vehicles with the `CRUSHER` [ability](/systems/veterancy/) can crush too. Only [trains](/systems/movement-and-terrain/#trains) also crush units of their owner and allies.

With a `MovementZone` such as `Normal`, vehicles usually go around crushable walls and overlays even with `Crusher=yes`. For vehicles that also cross water, use `AmphibiousCrusher` or `AmphibiousDestroyer`.

AI vehicles with `Crusher=yes` drive at crushable targets that are closer than `Crush`. Vehicles of players only do this automatically with [`AutoCrush=yes`](/keys/autocrush/).

If infantry is allowed to [scatter](/systems/movement-and-terrain/#scattering), it can try to get away from a vehicle with the drive [locomotor](/systems/locomotors/). It doesn't try to avoid mechs and hover units.

## Finding a way

Units look for a way with few cells, not for the fastest one. Roads, slopes and slow terrain make no difference, so a vehicle takes a short way over rough ground instead of a longer one on a road. Units can also avoid areas with dangerous enemies:

```ini title="rules.ini"
[SOMEUNIT]              ; InfantryType or UnitType
ThreatAvoidanceCoefficient=0 ; float, higher makes larger detours

[SOMETECHNO]            ; TechnoType, the enemies
ThreatPosed=0           ; integer, how dangerous they are
```

Units prefer free cells. If they have to go through something, they prefer cells where friendly units stand, then enemies and enemy walls that they can destroy, and their own walls last. They go around cloaked enemies if they can, even if the player can't see them.

The way isn't always the shortest. If a wall is built on the way after the order, the unit only reacts when it gets close.

### Blocked units

Units of the same player and of allies often get in each other's way. These settings determine how long they wait and when they stop trying:

```ini title="rules.ini"
[AI]
PathDelay=.016          ; float, minutes at 15 fps, until it looks for a new way
BlockagePathDelay=60    ; integer, frames, until it takes a long detour

[General]
CloseEnough=2.5         ; float, cells, from the destination
```

- **The other unit is moving:** the blocked unit waits or takes a short detour. After `BlockagePathDelay`, it takes almost any detour.
- **The other unit stands still:** the blocked unit goes around it. If there is no other way, the other unit has to [move aside](/systems/movement-and-terrain/#scattering). But if the blocked unit is already within `CloseEnough` of its destination, it stops there.
- **The other unit stands at the destination:** a unit that is farther away than `CloseEnough` drives to a free cell near the destination instead. That is why a group that is ordered to a single cell spreads out around it.

[Obstacles](/systems/movement-and-terrain/#obstacles) has everything else that can be in the way.

## Several destinations

While the player holds `Q`, each click on the ground adds another destination for the selected vehicles and infantry, and they go to one after the other. An order without `Q` replaces all of them. For routes that several units use again and again, there are [waypoint paths](/systems/waypoint-paths/).

## Orders into the shroud

Players can order units to places that they haven't explored yet:

```ini title="rules.ini"
[SOMEUNIT]              ; InfantryType, UnitType or AircraftType
MoveToShroud=yes        ; boolean, default is no for aircraft
```

A click on the shroud is normally a move order, even if there is an enemy in that place. If the unit can't get there, it normally goes to a place nearby that it can reach.

With `no`, the cursor shows that the unit can't move there, and a click has no effect. Cells under the [fog of war](/systems/map-visibility/) aren't affected.

## Scattering

Units scatter to get out of the way: they move to a free cell nearby. They normally do this for friendly units that have no other way, and for buildings that are placed on their cell. These settings are for threats:

```ini title="rules.ini"
[CombatDamage]
PlayerScatter=no        ; boolean, all units scatter from threats
Incoming=0              ; integer, 0 to 100, for shots by infantry
```

There are three threats that units can scatter from:

- An aircraft fires at their cell.
- Infantry fires at their cell, and the shots of its `Primary` are slower than `Incoming`.
- A vehicle that can [crush](/systems/movement-and-terrain/#crushing) and has the drive [locomotor](/systems/locomotors/) is about to enter a cell with infantry.

They only do so if one of these is true:

- `PlayerScatter=yes` is set.
- The unit has the `SCATTER` [ability](/systems/veterancy/).
- The unit, or another one in its cell, is elite.
- The [`IQ`](/keys/iq/) of its player is at least as high as [`Scatter`](/keys/scatter/#scope-global-rules) in `[IQ]`. This is normally only true for the AI.

Units that are already moving normally don't scatter from threats, and those that do can still be hit or crushed.

Players can also make units scatter with the [Scatter](/commands/scatterobject/) hotkey, which doesn't need any of these settings. It only works on units that stand still.

Trains and vehicles on the missions `Sleep`, `Sticky` and `Unload` never scatter, not even for a friendly unit.

## Trains

A train is an engine with one or more cars behind it. All of them are vehicles with the drive [locomotor](/systems/locomotors/):

```ini title="rules.ini"
[SOMEVEHICLE]           ; UnitType, the engine or a car
IsTrain=no              ; boolean, yes for the engine and the cars
Passive=no              ; boolean, yes for the cars
Speed=0                 ; integer, 0 to 100, above 0, the same for all of them
Accelerates=yes         ; boolean, leave it at yes
MovementRestrictedTo=none ; LandType, Railroad for rails
```

The cars drive as fast as the engine. Without `MovementRestrictedTo`, a train doesn't need rails.

A factory only builds single vehicles and doesn't connect them. Place the vehicles in a map and connect them there:

```ini title="map file"
[Units]
10=GDI,LOCOMOTIVE,256,50,40,64,Guard,None,0,-1,0,1,0,0
11=GDI,TRAINCAR,256,49,40,64,Guard,None,0,-1,0,2,0,0
12=GDI,CARGOCAR,256,48,40,64,Guard,None,0,-1,0,-1,0,0
```

The third number from the end is the [next vehicle](/formats/scenario-objects/#followers) of the train: `1` in the first line, `2` in the second, and `-1` for the last car. The last car always needs `-1`: if it points to another vehicle of the train, the game can freeze. This number is the position of the next vehicle's line in `[Units]`, counted from `0`, and not the number in front of the `=`.

The cars follow the engine and stop when it stops. If a car is destroyed, the cars behind it stop and are no longer part of the train.

Units, even friendly ones, and enemy buildings normally don't stop a train: the engine drives into them and usually destroys them.
