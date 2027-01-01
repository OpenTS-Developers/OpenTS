---
title: Cloaking
summary: "How units and buildings cloak, what uncloaks them, and how to set up submarines, cloak generators and detectors."
category: combat-targeting
keys:
  - Cloakable
  - CloakDelay
  - CloakDetectionRadius
  - CloakGenerator
  - CloakingSpeed
  - CloakingStages
  - CloakRadiusInCells
  - CloakSound
  - CloakStop
  - DecloakToFire
  - HasRadialIndicator
  - Invisible
  - InvisibleInGame
  - IsMobileStealth
  - RadialColor
  - SensorArray
  - Sensors
  - SensorsSight
  - UncloakSound
  - Underwater
related:
  - type: system
    id: emp-pulse
  - type: system
    id: power
  - type: system
    id: veterancy
---

Enemies normally can't see or attack a cloaked unit or building. It can cloak:

- with [`Cloakable=yes`](/keys/cloakable/)
- with the ability `CLOAK`, once it has the [rank](/systems/veterancy/) for it
- after a cloak [crate](/systems/crates/) was picked up near it while it was on the ground
- in the field of its owner's [cloak generator](/systems/cloaking/#cloak-generators)

To find cloaked enemies, a player needs [detectors](/systems/cloaking/#detectors) or [sensor coverage](/systems/cloaking/#sensor-coverage).

## Cloaking

A unit or building with `Cloakable=yes` cloaks automatically when it isn't fighting:

```ini title="rules.ini"
[SOMETECHNO]            ; TechnoType
Cloakable=no            ; boolean
CloakingSpeed=7         ; integer, frames per stage, at least 1, only units
CloakStop=no            ; boolean, yes: only cloaked while standing still, only units

[General]
CloakingStages=9        ; integer, at least 1, length of the fade, only units
CloakDelay=0            ; float, minutes at 15 fps, wait before it cloaks again
```

It can start to cloak when its weapon has reloaded, no target is in range, and `CloakDelay` is over. It also can't cloak while an enemy [detector](/systems/cloaking/#detectors) is next to it, unless it is in the air. Moving only uncloaks units with `CloakStop=yes`.

Units at red health ([`ConditionRed`](/keys/conditionred/)) usually take longer to start, and often become visible again before they are fully cloaked.

A player's units that can cloak without a generator don't look for [targets](/systems/target-selection/) in the `Guard` mission, the mission of units without orders. They only return fire when they are hit. This doesn't apply to buildings or to the AI.

### Uncloaking

A cloaked unit or building uncloaks when a target is in range and the [weapon for this target](/systems/weapons/#secondary-weapon) has reloaded, unless you turn this off for the weapon:

```ini title="rules.ini"
[SOMEWEAPON]            ; WeaponType
DecloakToFire=yes       ; boolean, no to stay cloaked while firing
```

It also uncloaks when:

- it is hit, healed by a weapon or caught in a [web](/systems/warheads/#webs)
- it is disabled by an [EMP](/systems/emp-pulse/), unless it has the ability `CLOAK` or is in the field of a cloak generator
- an enemy [detector](/systems/cloaking/#detectors) or any jumpjet finds it
- a vehicle or infantry that isn't allied tries to enter its cell
- it crushes something or plants C4
- it leaves the field of a [cloak generator](/systems/cloaking/#cloak-generators), or the field disappears, and it can't cloak without it

### Cloak sounds

The sounds can give a unit or building away, because enemies hear them too:

```ini title="rules.ini"
[AudioVisual]
CloakSound=             ; VocType, for both cloaking and uncloaking

[SOMETECHNO]            ; TechnoType
CloakSound=             ; VocType, only for cloaking, default is the global one
UncloakSound=           ; VocType, default is the global CloakSound
```

To replace the global sound completely, set both keys on the unit or building.

### Visibility

Enemies without [sensor coverage](/systems/cloaking/#sensor-coverage) can't see, select or attack a fully cloaked unit or building. It isn't on their radar either, unless it has [`RadarVisible=yes`](/keys/radarvisible/). Explosions still damage it.

While it fades in or out, enemies can normally still attack it. But those who were already attacking it lose their target when it starts to cloak, unless they have sensor coverage there. Homing projectiles that are already in flight normally lose it even with sensor coverage.

In skirmish and multiplayer, allies see each other's cloaked units and buildings as translucent and can click them. In missions, they don't see them.

Fully cloaked infantry and vehicles don't set off cell tags, unless you set [`CellTagsIgnoreStealth=no`](/keys/celltagsignorestealth/).

## Submarines

A cloaked submarine is submerged, so only projectiles with [`AS=yes`](/keys/as/), such as torpedoes, can hit it:

```ini title="rules.ini"
[SOMEVEHICLE]           ; UnitType
Cloakable=no            ; boolean, yes: cloaks automatically
Underwater=no           ; boolean, yes: is submerged while it is cloaked

[SOMEWEAPON]            ; WeaponType
DecloakToFire=yes       ; boolean, no to stay submerged while firing
```

It also needs the settings of any other [ship](/systems/locomotors/).

It is submerged from the moment it starts to cloak until it has fully uncloaked. Then it can be hit like any other ship. With `DecloakToFire=yes`, it has to surface before it can fire.

To attack a fully cloaked submarine, a player needs both a weapon whose projectile has `AS=yes` and [sensor coverage](/systems/cloaking/#sensor-coverage), such as from a ship with `SensorsSight`. [Detectors](/systems/cloaking/#detectors) and jumpjets make submarines surface instead.

## Cloak generators

A cloak generator cloaks itself and all units and buildings of its owner in its field, even without `Cloakable=yes`:

```ini title="rules.ini"
[SOMEBUILDING]          ; BuildingType
CloakGenerator=no       ; boolean
CloakRadiusInCells=20   ; integer, cells, 0 to 127, up to 17 for a round field
```

Buildings are cloaked if their center is in the field. Units and buildings of allies stay visible.

Defenses in the field [uncloak to fire](/systems/cloaking/#uncloaking).

The field disappears while the generator is switched off or disabled by an [EMP](/systems/emp-pulse/). If low power should stop it too, set [`Powered=yes`](/keys/powered/) and a negative [`Power`](/keys/power/#scope-buildingtype), and leave [`TogglePower`](/keys/togglepower/) at `yes`.

### Mobile generators

Only buildings can have a cloak field, so a mobile cloak generator is a vehicle that [deploys](/systems/deploying/) into a building:

```ini title="rules.ini"
[SOMEVEHICLE]           ; UnitType
DeploysInto=            ; BuildingType, the generator

[SOMEBUILDING]          ; BuildingType
CloakGenerator=no       ; boolean, yes: creates the cloak field
UndeploysInto=          ; UnitType, the vehicle
IsMobileStealth=no      ; boolean, yes to undeploy in every type of game
```

The building also needs a [`Buildup`](/keys/buildup/) in `art.ini`, or it can't undeploy.

The vehicle has no field while it drives. To cloak it, set `Cloakable=yes` on it.

## Detectors

Detectors uncloak units and buildings for everyone. [Sensor coverage](/systems/cloaking/#sensor-coverage) only shows them to one player. Units and buildings with `Sensors=yes` are detectors, and so are all jumpjets:

```ini title="rules.ini"
[SOMETECHNO]            ; TechnoType
Sensors=no              ; boolean, default is yes for infantry

[JumpjetControls]
CloakDetectionRadius=0  ; integer, cells, for all jumpjets
```

`Sensors=yes` only works on enemies directly next to the detector:

- **Units** uncloak when they move into a cell next to a detector. It doesn't find units that stand still or fly past.
- **Buildings** uncloak while a detector is next to them.

A jumpjet in the air uncloaks everything below it, including the units and buildings of its own player, and they can't cloak again until it is gone. `CloakDetectionRadius` sets how far around it this works.

`Sensors` and `SensorsSight` are independent of each other, and a unit or building can have both.

### Sensor coverage

In the area covered by their sensors, players see cloaked units and buildings as translucent and can select and attack them:

```ini title="rules.ini"
[SOMETECHNO]            ; TechnoType
SensorsSight=0          ; integer, cells, range of its sensors

[SOMEBUILDING]          ; BuildingType
SensorArray=no          ; boolean, has sensors even without SensorsSight
CloakRadiusInCells=20   ; integer, cells, 0 to 127, range if SensorsSight is 0
```

The enemy stays cloaked for everyone else, even for allies. It appears on the player's radar, and the player's units and defenses can attack it automatically. EVA can announce it too. A [submarine](/systems/cloaking/#submarines) can still only be hit by projectiles with `AS=yes`.

Set `SensorsSight` on units and normal buildings, and `SensorArray=yes` on a building that is a deployed vehicle.

A building has no coverage while it is switched off or disabled by an [EMP](/systems/emp-pulse/). Low power can [stop it too](/systems/power/#buildings-that-need-power).

Sensors don't reveal the shroud. They do show the health bars of vehicles that move underground, but these can't be attacked there.

### Radius ring

A cloak generator or sensor array can show its range as a ring while it is selected:

```ini title="rules.ini"
[SOMEBUILDING]          ; BuildingType
HasRadialIndicator=no   ; boolean, needs CloakGenerator or SensorArray
RadialColor=0,0,0       ; RGB color
```

Without a `RadialColor`, the ring is black. Only the player who controls the building sees it.

## Invisible objects

These settings hide a unit or building all the time. Neither detectors nor sensors make it visible:

```ini title="rules.ini"
[SOMETECHNO]            ; TechnoType
Invisible=no            ; boolean, only its owner sees it

[SOMEBUILDING]          ; BuildingType
InvisibleInGame=no      ; boolean, nobody sees it
```

`InvisibleInGame=yes` is for buildings that only have an effect on the map, such as light posts.
