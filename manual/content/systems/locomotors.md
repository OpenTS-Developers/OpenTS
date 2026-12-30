---
title: Locomotors
summary: "How to make hover units, jumpjets, subterranean units, levitating units and ships, and which locomotor and other settings each of them needs."
category: units-movement
keys:
  - Acceleration
  - AccelerationDuration
  - AccelerationProbability
  - AllowShroudedSubteranneanMoves
  - Climb
  - CruiseHeight
  - Dig
  - DigSound
  - Drag
  - HoverAcceleration
  - HoverBob
  - HoverBoost
  - HoverBrake
  - HoverDampen
  - HoverHeight
  - InitialBoost
  - IntentionalDeacceleration
  - IntentionalDriftVelocity
  - Jellyfish
  - JumpJet
  - Locomotor
  - MaxVelocityWhenFollowing
  - MaxVelocityWhenHappy
  - MaxVelocityWhenPissedOff
  - Naval
  - PropulsionSoundEffect
  - ProximityDistance
  - Speed
  - TunnelSpeed
  - TurnRate
  - Wake
  - WobbleDeviation
  - WobblesPerSecond
related:
  - type: system
    id: movement-and-terrain
  - type: system
    id: aircraft-operations
  - type: system
    id: drop-pods
  - type: enum
    id: SpeedType
  - type: enum
    id: MZoneType
  - type: internal
    id: locomotion
---

A unit's locomotor determines how it moves, such as by driving, walking, hovering or digging. Hover units, jumpjets, subterranean units and levitating units also have settings that apply to all units of their type together.

## Choosing a locomotor

Every vehicle, infantry unit and aircraft needs a locomotor, and other settings that fit it:

```ini title="rules.ini"
[SOMETECHNO]            ; vehicle, infantry or aircraft
Locomotor=              ; ID from the table below, default is Teleport
SpeedType=              ; SpeedType, vehicles only, default depends on Crusher
MovementZone=Normal     ; one of the zones in the second table
```

These are the IDs:

| Locomotor | For | ID |
| --- | --- | --- |
| Drive | Vehicles on wheels or tracks, ships | `{4A582741-9839-11D1-B709-00A024DDAFD1}` |
| Mech | Walking vehicles, which stop to turn | `{55D141B8-DB94-11D1-AC98-006008055BB5}` |
| Walk | Infantry | `{4A582744-9839-11D1-B709-00A024DDAFD1}` |
| Fly | Aircraft | `{4A582746-9839-11D1-B709-00A024DDAFD1}` |
| Hover | Vehicles that float over land and water | `{4A582742-9839-11D1-B709-00A024DDAFD1}` |
| Jumpjet | Infantry that flies | `{92612C46-F71F-11D1-AC9F-006008055BB5}` |
| Tunnel | Vehicles that dig | `{4A582743-9839-11D1-B709-00A024DDAFD1}` |
| Levitate | Vehicles that drift through the air in thrusts | `{3DC0B295-6546-11D3-80B0-00902792494C}` |
| Ship | Ships, works like Drive | `{2BEA74E1-7CCA-11D3-BE14-00104B62A16C}` |
| Teleport | Units that jump to their destination immediately, without an animation or a sound | `{4A582747-9839-11D1-B709-00A024DDAFD1}` |

Use them together with these settings:

| Unit | Locomotor | `SpeedType` | `MovementZone` |
| --- | --- | --- | --- |
| Land vehicle | Drive or Mech | `Track` or `Wheel` | `Normal`, `Crusher` or `Destroyer` |
| Amphibious vehicle | Drive | `Amphibious` | `Amphibious`, `AmphibiousCrusher` or `AmphibiousDestroyer` |
| [Hover unit](/systems/locomotors/#hover-units) | Hover | `Hover` | As for an amphibious vehicle |
| [Subterranean unit](/systems/locomotors/#subterranean-units) | Tunnel | `Track` or `Wheel` | `Subterannean` |
| [Levitating unit](/systems/locomotors/#levitating-units) | Levitate | `Hover` | As for an amphibious vehicle |
| [Ship](/systems/locomotors/#naval-units) | Drive or Ship | `Float` | `Water` |
| Infantry | Walk | Not needed | `Infantry` or `InfantryDestroyer` |
| [Jumpjet](/systems/locomotors/#jumpjets) | Jumpjet | Not needed | `Fly` |
| Aircraft | Fly | Not needed | `Fly` |

`SpeedType` determines which [terrain](/systems/movement-and-terrain/) a vehicle can enter, and `MovementZone` where a move order can take it. If only one of them allows water, the vehicle doesn't cross it.

All units except levitating and teleporting ones also need a [`Speed`](/keys/speed/#scope-aircrafttype). Only units with the Drive or Ship locomotor, and subterranean units while they drive, are slower on difficult terrain.

## Hover units

A hover unit floats over land, water and beaches. It needs these settings:

```ini title="rules.ini"
[SOMEVEHICLE]           ; UnitType
Locomotor={4A582742-9839-11D1-B709-00A024DDAFD1} ; Hover
SpeedType=Hover
MovementZone=AmphibiousDestroyer ; or Amphibious, AmphibiousCrusher

[Water]                 ; the same for [Beach]
Hover=                  ; float, above 0, speed on water, such as 100%
```

Weapons never treat a hover unit as an airborne target, regardless of its height. Weapons need a projectile for [targets on land or on water](/systems/projectile-flight/#projectile-targets) to hit it.

### Hover height

Hover units float a little above the ground and bob up and down, even while they stand still. These settings apply to all of them, and to [levitating units](/systems/locomotors/#levitating-units):

```ini title="rules.ini"
[General]
HoverHeight=120         ; integer, leptons
HoverDampen=.8          ; float, above 0 and below 1, higher bounces more
HoverBob=30             ; float, minutes at 15 fps, 0.0012 or more, for one bob
```

They are usually lower than `HoverHeight`, because `HoverDampen` and [`Gravity`](/keys/gravity/) also affect how high they float.

### Hover speed

A hover unit's top speed is its [`Speed`](/keys/speed/#scope-aircrafttype), with the usual bonuses, such as from veterancy. Terrain, slopes and damage don't slow it down. How quickly hover units start and stop is the same for all of them:

```ini title="rules.ini"
[General]
HoverAcceleration=.03   ; float, minutes at 15 fps, above 0, to full speed
HoverBrake=.03          ; float, minutes at 15 fps, above 0, to a stop
HoverBoost=1.3          ; float, above 0, below 1 is slower on straight routes
```

Hover units slide through turns: the direction in which they move changes twice as fast as the direction in which they face, which depends on [`ROT`](/keys/rot/#scope-aircrafttype). They brake for turns of more than 45 degrees, and in the last cell before their destination.

### Ion storms and EMP

An [ion storm](/systems/ion-storms/) or an [EMP](/systems/emp-pulse/) disables a hover unit. It spins, sinks to the ground and can't move until the storm or the EMP is over. **Above water, it is usually destroyed when it comes down,** but not on a bridge.

Hover units that are just leaving a war factory are safe from ion storms, but not from an EMP. [`ImmuneToEMP=yes`](/keys/immunetoemp/) only protects against the EMP.

## Jumpjets

Jumpjets are infantry that walks short distances and flies long ones. A jumpjet needs all of these settings:

```ini title="rules.ini"
[SOMEINFANTRY]          ; InfantryType
JumpJet=yes             ; boolean, default is no
Locomotor={92612C46-F71F-11D1-AC9F-006008055BB5} ; Jumpjet
MovementZone=Fly
```

Its animations in the air are part of its [`Sequence`](/keys/sequence/) in `art.ini`.

### Flying or walking

A jumpjet normally flies in these cases:

- The destination is 12 or more cells away on the X or Y axis.
- It can't get there on foot, or the way is longer than about 15 cells. If the way leads past obstacles, a shorter one is enough.
- It is already in the air.

Otherwise, it walks like any other infantry, with its own [`Speed`](/keys/speed/#scope-aircrafttype).

When it is at least 104 leptons above the ground, only weapons with [`AA=yes`](/keys/aa/) on their projectile can target it. It lands when it arrives and has no target. If the landing spot is taken, it looks for another one nearby. If there is none within about 30 cells, such as in the middle of a large lake, it is destroyed.

**An [ion storm](/systems/ion-storms/) destroys every jumpjet in the air.** The ones on the ground only walk until it ends.

### Flight

All jumpjets fly with the same settings. Their own `Speed` and `ROT` and bonuses, such as from veterancy, have no effect in the air:

```ini title="rules.ini"
[JumpjetControls]
CruiseHeight=400        ; integer, leptons, above 0, over the ground or roof
Climb=5                 ; float, leptons per frame, 1 or more, up and down
Speed=30                ; integer, leptons per frame, 10 or more, top speed
Acceleration=.25        ; float, leptons per frame, gained each frame
TurnRate=3              ; integer, 1/256 turn per frame, up to 127, 0 is instant
```

A jumpjet first rises to a quarter of `CruiseHeight` before it moves forward, and it is slow until it reaches half of it. If your jumpjets are slow over hills and buildings, raise `Climb`. A jumpjet slows down over the last two cells before its destination.

### Bobbing

In flight, jumpjets bob up and down:

```ini title="rules.ini"
[JumpjetControls]
WobbleDeviation=40      ; integer, leptons, well below CruiseHeight, 0 is off
WobblesPerSecond=.25    ; float, bobs per second at 15 fps, 0 is off
```

They don't bob while they take off or land.

## Subterranean units

A subterranean unit drives short distances and digs for long ones. It can pass below water, cliffs and buildings:

```ini title="rules.ini"
[SOMEVEHICLE]           ; UnitType
Locomotor={4A582743-9839-11D1-B709-00A024DDAFD1} ; Tunnel
MovementZone=Subterannean ; spelled like this

[General]
TunnelSpeed=1           ; float, above 0, for digging in and surfacing
AllowShroudedSubteranneanMoves=no ; boolean, orders to targets in the shroud

[AudioVisual]
Dig=                    ; AnimType, when it digs in and surfaces, required
DigSound=               ; VocType, when it digs in and surfaces
```

It also needs a [`Speed`](/keys/speed/#scope-aircrafttype) and a [`ROT`](/keys/rot/#scope-aircrafttype) above `0`, because they affect how fast it digs in. Underground, all subterranean units move at 19 leptons per frame, and no setting changes that.

### Digging or driving

A subterranean unit drives if its destination is less than 12 cells away on both the X and Y axes, and the way there is no longer than about 15 cells. Otherwise it digs.

It can only fire while it stands or drives on the surface. If the player stops it underground, it surfaces at the nearest possible place.

### Digging terrain

Subterranean units can't dig in or surface in these places:

- tiles of a tile set with [`AllowBurrowing=no`](/keys/allowburrowing/)
- slopes
- cells with a building, a tree or another terrain object
- on or below a bridge, even after it was destroyed

If the unit is in such a place, it normally first drives to one where it can dig in. If its destination is such a place, it surfaces nearby and drives the rest of the way.

If something else is at its destination when it arrives, it surfaces nearby. If there is no free place within about 30 cells, it is destroyed.

### Subterranean reinforcements

Reinforcements that consist only of subterranean units surface near their destination instead of driving in from the edge of the map. If the group contains another land unit, all of them normally come from the edge.

## Levitating units

Vehicles with the levitate locomotor, such as the Tiberium Floater, float over land and water in short thrusts. They need these values:

```ini title="rules.ini"
[SOMEVEHICLE]           ; UnitType
Locomotor={3DC0B295-6546-11D3-80B0-00902792494C} ; Levitate
SpeedType=Hover
MovementZone=Amphibious ; or AmphibiousCrusher or AmphibiousDestroyer

[Water]                 ; the same for [Beach]
Hover=                  ; float, above 0, or it can't cross water

[ParticleSystems]
50=GasPuffSys           ; any free number, but exactly this name

[GasPuffSys]            ; ParticleSystemType, the cloud behind each thrust
HoldsWhat=              ; ParticleType, required
BehavesLike=WeakGas
Lifetime=3              ; integer, frames, always set it above 0
```

The game creates `GasPuffSys` with every thrust, and crashes if it is missing. Without a `Lifetime`, the clouds never disappear.

How these units move is set in `[LEVITATION]`, for all of them together. Their own [`Speed`](/keys/speed/) has no effect, and neither do veteran ranks and speed crates. The game only uses `[LEVITATION]` if the same file also has a `[General]` section with at least one setting, so add one to a map that changes these values.

[`HoverHeight`](/keys/hoverheight/), [`HoverBob`](/keys/hoverbob/) and [`HoverDampen`](/keys/hoverdampen/) work as for [hover units](/systems/locomotors/#hover-units). But at 104 leptons above the ground or higher, levitating units are [targets in the air](/systems/target-selection/), and only weapons with [`AA=yes`](/keys/aa/) on the projectile can be fired at them. Because their height goes up and down, a weapon needs both `AA=yes` and [`AG=yes`](/keys/ag/), and no [`AN=no`](/keys/an/), to work on them all the time.

Ion storms don't affect levitating units.

### Thrust

A unit with the [levitate locomotor](/systems/locomotors/#levitating-units) accelerates for a moment and then coasts:

```ini title="rules.ini"
[LEVITATION]            ; only used if the file has a [General] section
InitialBoost=1.5        ; float, leptons per frame, speed gained immediately
Acceleration=.5         ; float, leptons per frame, gained each frame
AccelerationDuration=20 ; integer, frames, length of a thrust
Drag=.05                ; float, leptons per frame, lost in every frame
PropulsionSoundEffect=  ; list of VocTypes, plays with every 4th thrust
```

`Drag` slows the unit down while it coasts, and also during the thrust. After a thrust from a standstill, it has about this speed:

```text
speed = InitialBoost + AccelerationDuration × (Acceleration − Drag)
```

There is no setting for the top speed, so change these values to make levitating units faster or slower.

### Wandering

A [levitating unit](/systems/locomotors/#levitating-units) without a target or destination wanders around, with thrusts in random directions:

```ini title="rules.ini"
[LEVITATION]                 ; only used if the file has a [General] section
AccelerationProbability=.01  ; float, 0 to 1, chance of a thrust per frame
MaxVelocityWhenHappy=4       ; float, leptons per frame, slower units can thrust
```

After a thrust, it coasts until it is slower than `MaxVelocityWhenHappy`. From then on, it can start the next thrust, even when it stands still.

To place a levitating unit on a map without having it wander off, give it the `Sticky` mission.

### Approach

A [levitating unit](/systems/locomotors/#levitating-units) with a target or destination thrusts toward it, coasts, brakes to a stop and starts again. When it has stopped close enough to it, it drifts the rest of the way:

```ini title="rules.ini"
[LEVITATION]                  ; only used if the file has a [General] section
MaxVelocityWhenFollowing=5    ; float, leptons per frame, above 0, then brakes
MaxVelocityWhenPissedOff=6.5  ; float, the same when it has a target
IntentionalDeacceleration=.15 ; float, leptons per frame, above 0, lost per frame
ProximityDistance=1.5         ; float, cells, above 0.5, close enough to drift
IntentionalDriftVelocity=.3   ; float, leptons per frame, set it to 1.5 or more
```

If your units fly past their destination, they are too fast to stop within `ProximityDistance`. Raise it, or raise `IntentionalDeacceleration`.

A unit with a target flies right up to it, even if its weapon has a long range. It flies in a straight line and only looks for a way around when something blocks it.

### Jellyfish

A vehicle with `Jellyfish=yes` doesn't fire its weapon. Instead, it damages enemies next to it, again and again:

```ini title="rules.ini"
[SOMEVEHICLE]           ; UnitType
Jellyfish=no            ; boolean, yes: damages enemies next to it
Primary=                ; WeaponType, required

[SOMEWEAPON]            ; WeaponType
Damage=0                ; integer, set it above 0
Warhead=                ; WarheadType, required
Projectile=             ; BulletType, required, but only used to find targets
ROF=0                   ; integer, frames, set it above 0
Range=0                 ; float, cells, how far it looks for targets
Report=                 ; list of VocTypes, always set one
```

It hits buildings, units on the ground and other levitating units in its own cell and the 8 cells around it, if the ground there isn't much higher or lower. Visceroids are immune. The weapon's [`ROF`](/keys/rof/) and [`Range`](/keys/range/#scope-weapontype) don't change how often and how far away it does damage.

`Jellyfish` also works with other locomotors, and levitating units can have normal weapons.

## Naval units

Ships normally use the drive locomotor, like tanks. `SpeedType` and `MovementZone` put them on water instead of land:

```ini title="rules.ini"
[SOMEVEHICLE]           ; UnitType, the rest as for any other vehicle
Naval=yes               ; boolean, default is no, built at a naval yard
Locomotor={4A582741-9839-11D1-B709-00A024DDAFD1} ; Drive
SpeedType=Float
MovementZone=Water

[Water]
Float=                  ; float, above 0, speed of ships on water, such as 100%
```

For a ship that can also drive onto beaches, use `SpeedType=FloatBeach` and `MovementZone=WaterBeach`, and set `FloatBeach` in both `[Water]` and `[Beach]`.

Passengers can't enter a [vehicle](/systems/transports/) that stands on water or a beach. So a naval transport has to be able to drive onto land: make it a [hover unit](/systems/locomotors/#hover-units), or set `SpeedType=Amphibious` and `MovementZone=Amphibious`.

In missions, vehicles with `MovementZone=Water` or `WaterBeach` count as ships, regardless of `Naval`: as reinforcements, they arrive at the edge of the map on water, and [trigger events](/mapping/events/tevent-naval-units-destroyed/) for naval units count them.

Whether a ship sinks or explodes when it is destroyed depends on [`Sinks`](/keys/sinks/).

### Naval yards

A naval yard is a vehicle factory that normally only builds vehicles with `Naval=yes`:

```ini title="rules.ini"
[SOMEBUILDING]          ; BuildingType
Factory=                ; has to be UnitType
Naval=no                ; boolean, yes: builds naval vehicles
WaterBound=no           ; boolean, yes to place it on water
```

Don't set `WeaponsFactory=yes`, so that the ships appear [on the water beside the building](/systems/production/#vehicles).

Players can build a ship and a tank at the same time, because `Naval=yes` puts ships in their own [production category](/systems/production/#production-categories).

### Wake

Vehicles that drive, hover or levitate on water leave a trail of animations behind them:

```ini title="rules.ini"
[AudioVisual]
Wake=                   ; AnimType, always set one
```

The animation also plays around a sinking ship, and when a unit or debris falls into water or ice breaks below a unit.
