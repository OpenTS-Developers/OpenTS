---
title: Deploying
summary: "How vehicles deploy into buildings and turn back into vehicles, which settings each kind needs, and how to make limpet drones."
category: units-movement
keys:
  - Artillary
  - BuildingDrop
  - DeploysInto
  - DeploySound
  - DeployToFire
  - ICBMLauncher
  - IsCoreDefender
  - IsJuggernaut
  - IsLimpetDrone
  - IsLimpetMine
  - IsMobileWar
  - LimpetFactor
  - StartFacing
  - StartPitch
  - TickTank
  - UndeploysInto
  - UndeploySound
related:
  - type: system
    id: transports
  - type: system
    id: cloaking
  - type: system
    id: production
  - type: system
    id: emp-pulse
  - type: command
    id: DeployObject
  - type: mission
    id: TMISSION_DEPLOY
---

A vehicle can deploy into a building, and the building can turn back into a vehicle, such as an MCV or artillery. The vehicle and the building are two separate types, and each one has its own settings.

## Deploying

A vehicle with `DeploysInto` turns into this building when the player deploys it:

```ini title="rules.ini"
[SOMEVEHICLE]           ; UnitType
DeploysInto=            ; BuildingType

[SOMEBUILDING]          ; BuildingType that it deploys into
DeploySound=            ; VocType, when its Buildup starts, default is AuxSound1

[AudioVisual]
BuildingDrop=           ; VocType, when one of the player's vehicles deploys
DeploySound=            ; VocType, for the Deploy Object hotkey
```

Players deploy a single selected vehicle by clicking it, or all selected ones with the [Deploy Object](/commands/deployobject/) hotkey.

The vehicle first turns to a [fixed direction](/systems/deploying/#special-types). Then the building appears in its place and plays its construction animation. It has the same experience, control group, target, attached trigger and percentage of health as the vehicle. Enemies that were attacking the vehicle go on attacking the building if their weapons can hit it.

The weapons, armor, [`Strength`](/keys/strength/) and other settings come from the building, and so does the [turret](/systems/building-turrets/). Set [`TechLevel=-1`](/keys/techlevel/) on it if players should only get it by deploying the vehicle.

## Special types

Some settings change where the building stands and which way the vehicle turns before it deploys:

```ini title="rules.ini"
[SOMEBUILDING]          ; BuildingType that the vehicle deploys into
Artillary=no            ; boolean, for artillery
TickTank=no             ; boolean, for tick tanks
ICBMLauncher=no         ; boolean, only does what the table says
IsJuggernaut=no         ; boolean, for artillery that faces south
IsMobileWar=no          ; boolean, for mobile war factories, not a special type
```

| Setting of the building | The vehicle turns | The building stands |
| --- | --- | --- |
| `Artillary=yes` | North, up and right on the screen | On the cell of the vehicle |
| `TickTank=yes`, `ICBMLauncher=yes`, [`SensorArray=yes`](/keys/sensorarray/) | East, down and right | On the cell of the vehicle |
| `IsJuggernaut=yes`, [`IsMobileStealth=yes`](/keys/ismobilestealth/), [`IsLimpetMine=yes`](/keys/islimpetmine/), [`IsCoreDefender=yes`](/keys/iscoredefender/#scope-buildingtype) | South, down and left | On the cell of the vehicle |
| `IsMobileWar=yes`, or none of these settings | South, down and left | One cell farther up on the screen |

The buildings in the first three rows are the special types. If one of them is larger than one cell, the top corner of its foundation is on the cell of the vehicle.

A normal 3x3 Construction Yard is centered on its MCV. A building with `Foundation=1x1` would appear next to its vehicle, so make it a special type.

Special types and mobile war factories can also [undeploy](/systems/deploying/#undeploying) in every type of game, unless they have [`ConstructionYard=yes`](/keys/constructionyard/).

## Placement

A vehicle can only deploy where there is room for the whole building. Every cell of its foundation has to be free, except for the vehicle itself, and has to be [ground](/systems/base-adjacency/#ground) on which the building could be placed. The vehicle doesn't have to be in the player's build area.

If there isn't enough room, the vehicle doesn't deploy, and the player gets a message from EVA.

Players also can't deploy a vehicle in a tunnel, near a tunnel entrance, or while it is disabled by an EMP.

## Deploying to fire

A vehicle can deploy automatically when it attacks. Then only the building fires, never the vehicle:

```ini title="rules.ini"
[SOMEVEHICLE]           ; UnitType
DeployToFire=no         ; boolean
DeploysInto=            ; BuildingType, required
Primary=                ; WeaponType, required, its range is used

[SOMEBUILDING]          ; BuildingType that it deploys into
Primary=                ; WeaponType, at least the range of the vehicle's
```

The vehicle deploys as soon as its own weapon could fire at the target. The building then attacks the same target.

The simplest way is to give both the same weapon. If the building's weapon can't hit the target from there, for example because the target is closer than the weapon's [`MinimumRange`](/keys/minimumrange/), the building doesn't attack it.

A player's building doesn't undeploy automatically when the target is destroyed or drives away. The [AI](/systems/deploying/#ai-and-scripts) undeploys artillery and tick tanks for a new target.

## Turret and barrel

When the construction animation of a building ends, its turret points in the direction of `StartFacing`:

```ini title="rules.ini"
[SOMEBUILDING]          ; BuildingType with a turret
StartFacing=0           ; integer, 0 to 7, direction of the turret
StartPitch=2            ; integer, 0 to 7, for undeploying, 2 is level
IsJuggernaut=no         ; boolean, turns back before the animation
Artillary=no            ; boolean, turns back after the animation
```

If the animation shows the turret, draw it in this direction and with a level barrel in the last frame, or the turret seems to jump.

The same animation plays backward when the building undeploys. The turret can point in any direction by then. With `IsJuggernaut=yes`, it first turns back to `StartFacing` and the barrel to `StartPitch`, and the animation starts after that. With `Artillary=yes`, they turn back at the end of the animation, just before the vehicle appears. In both cases, the barrel of the vehicle starts at `StartPitch`.

## Undeploying

A building with `UndeploysInto` can turn into a vehicle:

```ini title="rules.ini"
[SOMEBUILDING]          ; BuildingType
UndeploysInto=          ; UnitType, normally the vehicle that deployed
UndeploySound=          ; VocType, when it undeploys or is sold, default AuxSound2
```

```ini title="art.ini"
[SOMEBUILDING]
Buildup=                ; filename, without extension, SHP, required
```

Players select the building and click a cell that the vehicle can enter. The vehicle then drives there, or to the nearest free cell that it can reach. If the building can have a [rally point](/systems/production/#rally-points), they have to hold the force-move key while they click, unless [`AltToRally=yes`](/keys/alttorally/) is set.

[Special types](/systems/deploying/#special-types) and mobile war factories without [`ConstructionYard=yes`](/keys/constructionyard/) can undeploy in every type of game. No building can while a [demolition charge](/systems/capture/#demolition-charges) is on it. Construction Yards and all other buildings only do this for players, not for the AI, and only in skirmish and multiplayer games in which the option to redeploy MCVs is on.

The vehicle has the same experience, control group, attached trigger and percentage of health as the building. Enemies that were attacking the building go on attacking the vehicle if their weapons can hit it.

## Deployed vehicles

A building with [`UndeploysInto`](/keys/undeploysinto/) and without [`ConstructionYard=yes`](/keys/constructionyard/) is treated as a vehicle in many ways:

- Players can't sell it, repair it in Repair Mode or switch it off in Power Mode. Units that [heal vehicles](/systems/repair/#healing-weapons) can repair it.
- Players can select it by drawing a box, except with [`IsMobileWar=yes`](/keys/ismobilewar/).
- With Short Game, it doesn't keep a player in the match.
- EVA doesn't report an attack on the base when it is hit, and the AI doesn't send units to defend it.
- Weapons that only look for vehicles, such as those with [`AV=yes`](/keys/av/), can choose it as a target.
- Triggers that count the vehicles or buildings of a house count it as a vehicle. Where a trigger asks for one type, it is still the `BuildingType`.
- With [`Capturable=yes`](/keys/capturable/), a single [engineer](/systems/capture/#engineers) can take it over, even with Multi Engineer on.

## AI and scripts

The AI only treats a vehicle as an MCV if its building is in [`BuildConst`](/keys/buildconst/). In skirmish and multiplayer games, an AI without a Construction Yard looks for a place with enough room nearby if its MCV can't deploy where it is.

The AI normally deploys its other vehicles only when they attack a target. To make it deploy something else, such as a sensor array or a mobile cloak generator, use the team mission [Deploy](/mapping/missions/tmission-deploy/). The script only continues when every vehicle in the team with [`DeploysInto`](/keys/deploysinto/) has deployed, so send the team to a place with enough room first, with a free cell on each side of the building.

There is no team mission to undeploy. By itself, the AI only undeploys buildings with [`Artillary=yes`](/keys/artillary/), [`TickTank=yes`](/keys/ticktank/) or [`IsJuggernaut=yes`](/keys/isjuggernaut/), when they get a new target that is out of range. Like a player's buildings, they need [`UndeploysInto`](/systems/deploying/#undeploying) and a `Buildup` for this. If the projectile of their `Primary` has [`AA=yes`](/keys/aa/), they stay deployed.

## Limpet drones

A limpet drone is a vehicle that deploys into a mine. The mine attaches itself to a unit that comes close. This makes vehicles slower, and the owner of the mine sees what the unit sees, unless it is an aircraft:

```ini title="rules.ini"
[SOMEVEHICLE]           ; UnitType, the drone
DeploysInto=            ; BuildingType, the mine
IsLimpetDrone=no        ; boolean, yes to loop its first 10 SHP frames

[SOMEBUILDING]          ; BuildingType, the mine
UndeploysInto=          ; UnitType, the drone, optional, needs a Buildup
IsLimpetMine=no         ; boolean, yes to let vehicles drive over it
Primary=                ; WeaponType, required

[SOMEWEAPON]            ; WeaponType of the mine
Range=0                 ; float, cells, above 1.4 to reach the next cell
Report=                 ; list of VocTypes, when it attaches itself
Projectile=             ; BulletType, required, should have AV=yes
Warhead=                ; WarheadType, required

[SOMEWARHEAD]           ; WarheadType
LimpetFactor=0          ; integer, 0 to 100, percent of the speed lost
```

The mine is used up when it attaches itself, and does no damage. The same happens to every unit or building whose weapon has a `LimpetFactor`, so don't use it for normal weapons. If the target already has a limpet of the same player, nothing happens.

Without [`AV=yes`](/keys/av/) on the projectile, the mine is also used up on infantry, which doesn't get slower. To hide the mine from enemies, set [`Cloakable=yes`](/keys/cloakable/) on the building.

## Core Defender

With `IsCoreDefender`, a vehicle or building is immune to EMPs by default, and the vehicle has the selection brackets of a building:

```ini title="rules.ini"
[SOMEVEHICLE]           ; UnitType
IsCoreDefender=no       ; boolean
ImmuneToEMP=            ; boolean, default is the value of IsCoreDefender

[SOMEBUILDING]          ; BuildingType, if the vehicle can deploy
IsCoreDefender=no       ; boolean, yes also makes it a special type
ImmuneToEMP=            ; boolean, default is the value of IsCoreDefender
```

The strength, weapons and everything else come from the usual settings. A vehicle that never deploys doesn't need the building.
