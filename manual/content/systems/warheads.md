---
title: Warheads
summary: "How much damage warheads do, what is immune to it, and what else their explosions do."
category: weapons-projectiles
keys:
  - AffectsAllies
  - AircraftModifier
  - AnimList
  - Armor
  - BaseArmor
  - Bright
  - BuildingDamagePerCell
  - BuildingModifier
  - CellAnim
  - CellAnimChance
  - CellAnimPercentAtMax
  - CellSpread
  - Conventional
  - CraterChance
  - CraterPercentAtMax
  - Damage
  - Deform
  - DeformThreshhold
  - ForceFire
  - Immune
  - Inert
  - InfantryModifier
  - IsWebImmune
  - MaxDamage
  - MinDamage
  - Modifier
  - Particle
  - PassiveAcquire
  - PercentAtMax
  - ProneDamage
  - Retaliate
  - Rocker
  - ScorchChance
  - ScorchPercentAtMax
  - SnapToCellCenter
  - SplashList
  - Spread
  - Strength
  - TerrainModifier
  - TypeImmune
  - VehicleModifier
  - Verses
  - VeteranArmor
  - Volumetric
  - Wall
  - Warhead
  - WebbedInfantry
  - Webby
  - WebDuration
  - WebDurationVariation
  - WebRadius
  - Weight
  - Wood
related:
  - type: system
    id: projectile-flight
  - type: system
    id: weapons
  - type: system
    id: destruction-and-debris
  - type: system
    id: target-selection
  - type: system
    id: veterancy
  - type: system
    id: difficulty
  - type: system
    id: emp-pulse
  - type: enum
    id: ArmorType
---

When a shot hits, its warhead determines how much damage each target takes, and what else the explosion does:

```ini title="rules.ini"
[SOMEWEAPON]            ; WeaponType
Damage=0                ; integer, full damage of a shot
Warhead=                ; WarheadType, the section below

[SOMEWARHEAD]           ; WarheadType, registered in [Warheads]
Verses=                 ; list of floats, damage to each armor type
Spread=1                ; integer, higher does more damage farther away
AnimList=               ; list of AnimTypes, the explosion
```

Some things without a weapon have a warhead too, such as [demolition charges](/keys/c4warhead/) and the [ion cannon](/keys/ioncannonwarhead/).

With [`EMEffect=yes`](/keys/emeffect/), projectiles cause an EMP instead of damage, and with [`Webby=yes`](/systems/warheads/#webs), they catch infantry in a web.

## Armor types

A warhead has a damage percentage for each armor type:

```ini title="rules.ini"
[SOMETECHNO]            ; TechnoType
Strength=0              ; integer, above 0, maximum health
Armor=none              ; ArmorType

[SOMEWARHEAD]           ; WarheadType
Verses=                 ; list of floats, one per armor type, default is 100%
```

The values in `Verses` are for `none`, `wood`, `light`, `heavy` and `concrete`, in this order. With `Verses=100%,60%,40%,25%,10%`, the weapon does a quarter of its damage to a tank with `Armor=heavy`.

## New armor types

You can [add armor types](/formats/rules-registries/#armor-types). The section of a new armor type sets its damage for all warheads that have no value for it:

```ini title="rules.ini"
[SOMEARMOR]             ; ArmorType, registered in [ArmorTypes]
BaseArmor=              ; ArmorType, takes the same damage as this one
Modifier=100%           ; float, damage percentage if it has no BaseArmor

[SOMEWARHEAD]           ; WarheadType
Modifier.SOMEARMOR=     ; float, damage percentage of only this warhead
```

The value in the warhead can also be in [`Verses`](/keys/verses/), after the five original ones.

This armor type works like `heavy`, except that the warhead `AP` only does 50% damage to it:

```ini title="rules.ini"
[ArmorTypes]
0=plate                 ; example armor type

[plate]
BaseArmor=heavy

[AP]
Modifier.plate=50%
```

## Targets by armor type

By default, weapons can be fired at all armor types, even those that they do `0%` damage to. You can change this for each armor type:

```ini title="rules.ini"
[SOMEWARHEAD]           ; WarheadType
ForceFire=              ; list of booleans, no: can't be fired at, even by order
PassiveAcquire=         ; list of booleans, no: not attacked automatically
Retaliate=              ; list of booleans, no: units don't fire back at it

[SOMEARMOR]             ; ArmorType, if the warhead has no value for it
ForceFire=yes           ; boolean
PassiveAcquire=yes      ; boolean
Retaliate=yes           ; boolean
```

The lists have the same order as [`Verses`](/keys/verses/). For a single armor type, you can add its name instead, such as `ForceFire.heavy=no`.

For units that should normally only attack an armor type when they are ordered to, set both `PassiveAcquire` and `Retaliate` to `no`.

Explosions still damage all armor types nearby, even with `ForceFire=no`.

## Explosion damage

An explosion normally damages units and buildings in its cell and the eight cells around it, up to 1.5 cells away from its center. The damage drops with the distance:

```ini title="rules.ini"
[SOMEWARHEAD]           ; WarheadType
Spread=1                ; integer, higher does more damage farther away
MinDamage=-1            ; integer, closer than 12 x Spread leptons, -1: global
SnapToCellCenter=no     ; boolean, yes: measures from the center of the cell
Volumetric=no           ; boolean, yes: on the ground, also hits flying units

[CombatDamage]
MinDamage=1             ; integer, for warheads without their own
MaxDamage=1000          ; integer, for each hit
```

`Spread` doesn't change the radius. With the default, only targets right at the center take full damage. With `65` or more, everything in the radius takes full damage. To damage a larger area, use [`CellSpread`](/systems/warheads/#explosion-radius).

Some targets are treated differently:

- A building takes full damage if the explosion is on it and no unit is in the same cell. In all other cases, the distance to the center of the building counts.
- Without `Volumetric=yes`, units in the air are only damaged by explosions above the ground. Without `CellSpread`, they also have to be less than 1 cell away. For aircraft in the air, only half of the distance counts.
- An explosion on a bridge doesn't damage anything on the ground, and one on the ground doesn't damage anything on the bridge, unless the bridge collapses.
- The unit that fired normally isn't damaged by its own shot.

### Explosion radius

To set the radius yourself, use `CellSpread` instead of `Spread`:

```ini title="rules.ini"
[SOMEWARHEAD]           ; WarheadType
CellSpread=-1           ; float, cells, below 0: Spread is used
PercentAtMax=100%       ; float, percentage of the damage at the edge
BuildingDamagePerCell=  ; boolean, default is the global value

[CombatDamage]
BuildingDamagePerCell=no ; boolean, for warheads without their own
```

The damage drops evenly from the center to the edge. With `CellSpread=2` and `PercentAtMax=50%`, a unit on the ground takes 75% of the damage at a distance of 1 cell and 50% at 2 cells.

Apart from the radius, this changes a few things:

- For buildings, the distance to their nearest cell counts. If the explosion is on the building, it takes full damage. With `BuildingDamagePerCell=yes`, a building is damaged once for each of its cells in the radius instead, depending on the distance of the cell. So large buildings take much more damage than small ones.
- [Walls](/systems/warheads/#walls-and-trees) and [Tiberium](/systems/tiberium/#chain-reactions) are hit in all cells of the radius, always with the full damage, but only by explosions close to the ground.
- An explosion on a bridge also damages units next to the bridge. An explosion next to a bridge damages either the units on it or the ones under it, whichever are closer to its height.
- [`MinDamage`](/keys/mindamage/#scope-warheadtype) applies in the whole radius.

The warhead in [`C4Warhead`](/keys/c4warhead/) is used for many other explosions too, such as crashing aircraft. If you give it a `CellSpread`, they all get this radius.

## Damage by type of target

A warhead can also do more or less damage to all infantry, all vehicles and so on, regardless of their armor type:

```ini title="rules.ini"
[SOMEWARHEAD]           ; WarheadType
InfantryModifier=100%   ; float
VehicleModifier=100%    ; float
AircraftModifier=100%   ; float
BuildingModifier=100%   ; float
TerrainModifier=100%    ; float, trees and other terrain objects
```

The percentage is multiplied by the one for the armor type in [`Verses`](/keys/verses/). Even if the result is `0%`, targets close to the center of the explosion still take the [`MinDamage`](/keys/mindamage/#scope-warheadtype).

Jumpjets use `InfantryModifier`, even in the air, and aircraft use `AircraftModifier`, even on the ground.

## Prone infantry

Infantry that is lying down can take less damage from a warhead, or more:

```ini title="rules.ini"
[SOMEWARHEAD]           ; WarheadType
ProneDamage=100%        ; float
```

It is multiplied by the percentages for the [armor type](/systems/warheads/#armor-types) and the [type of target](/systems/warheads/#damage-by-type-of-target).

## Allies

Explosions also damage units and buildings of the attacker and its allies. You can turn this off for a warhead:

```ini title="rules.ini"
[SOMEWARHEAD]           ; WarheadType
AffectsAllies=yes       ; boolean
```

## Immunity

Units and buildings can be immune to damage, either from all weapons or only from the player's other units of the same type:

```ini title="rules.ini"
[SOMETECHNO]            ; TechnoType
Immune=no               ; boolean, to all weapons and most other damage
TypeImmune=no           ; boolean, to the same type of the same player
```

In a mission, the map can also turn off the damage of all weapons:

```ini title="map file"
[SpecialFlags]
Inert=no                ; boolean, ignored in skirmish and multiplayer games
```

## Explosion animations

An explosion plays one of the animations of its warhead. The more damage it does, the later in the list:

```ini title="rules.ini"
[SOMEWARHEAD]           ; WarheadType
AnimList=               ; list of AnimTypes, from the smallest explosion up
Conventional=no         ; boolean, uses SplashList on water
Bright=no               ; boolean, flash of light, not for projectiles
Particle=               ; ParticleSystemType, releases one particle

[CombatDamage]
SplashList=             ; list of AnimTypes, for all warheads
```

The first animation in `AnimList` is for 1 to 24 damage, the second for 25 to 49, and so on in steps of 25. The last one is also used for all higher damage. `SplashList` works the same way, but in steps of 35.

The damage of the shot counts, including [firepower](/keys/damage/#scope-weapontype), not what the target loses. With `Damage=0`, there is no animation.

For a flash where a projectile explodes, set [`Bright`](/keys/bright/#scope-weapontype) on the weapon instead.

## Rocking

An explosion can rock the vehicles around it:

```ini title="rules.ini"
[SOMEWARHEAD]           ; WarheadType
Rocker=no               ; boolean, for weapons with more than 30 damage

[SOMEVEHICLE]           ; UnitType
Weight=1                ; float, higher rocks less, not at all from 16
```

It only works on voxel vehicles, up to 3 cells away from the explosion in each direction. They rock more if they are closer or if the weapon does more damage, up to a limit. Their armor has no effect on it.

## Webs

A web catches infantry, so that it can't move or fire for a while. It does no damage:

```ini title="rules.ini"
[SOMEWARHEAD]           ; WarheadType
Webby=no                ; boolean
Particle=               ; ParticleSystemType, required, one in each cell
WebRadius=2             ; integer, cells
WebDuration=300         ; integer, frames
WebDurationVariation=25 ; integer, frames, less than WebDuration
```

All infantry on the ground within the radius is caught, even the player's own, unless it is [immune](/systems/warheads/#infantry-in-webs) or the ground there is at least three height levels higher or lower. This doesn't depend on [`Verses`](/keys/verses/), [`Spread`](/keys/spread/#scope-warheadtype) or [`AffectsAllies`](/keys/affectsallies/).

Give the unit that fires webs a [second weapon](/systems/weapons/#secondary-weapon) for everything else. It then normally uses the web against infantry that isn't immune or already caught, and the other weapon against all other units and buildings.

### Infantry in webs

Infantry can be immune to webs, and you can change what it looks like while it is caught:

```ini title="rules.ini"
[SOMEINFANTRY]          ; InfantryType
IsWebImmune=no          ; boolean

[AudioVisual]
WebbedInfantry=         ; AnimType, artwork for all caught infantry
```

Caught infantry plays the `Struggle` part of its [`Sequence`](/keys/sequence/), with the artwork from `WebbedInfantry` or, without it, its own.

## Walls and trees

Only some warheads damage walls and trees:

```ini title="rules.ini"
[SOMEWARHEAD]           ; WarheadType
Wall=no                 ; boolean, damages walls, bridges and ice
Wood=no                 ; boolean, damages trees, and walls with Armor=wood
```

Without [`CellSpread`](/systems/warheads/#explosion-radius), an explosion normally damages only the part of a wall in the cell it hits. [`Verses`](/keys/verses/) has no effect on walls: how much they withstand depends on their [`Strength`](/keys/strength/#scope-overlaytype).

If a wall or tree blocks its way, a vehicle attacks it if its weapon can damage it. Infantry only attacks walls, and only with `Wall=yes`. To attack walls, both need the warhead on their primary weapon.

## Craters

An explosion can lower the ground by one height level:

```ini title="rules.ini"
[SOMEWARHEAD]           ; WarheadType
Deform=0                ; float, chance of a crater for 100 damage
DeformThreshhold=0      ; integer, damage, craters only above this value
```

The damage of the weapon counts, regardless of what the target loses.

The ground can only sink on tiles with [`Morphable=yes`](/keys/morphable/), and not below height level 0. There are no craters in cells with a building, a terrain object such as a tree, a landed aircraft, a bridge, or an overlay such as Tiberium or a wall. Cells right next to them only sink partly or not at all.

## Marks and fires

An explosion can leave scorch marks, craters and animations, such as fires, in the cells that it hits:

```ini title="rules.ini"
[SOMEWARHEAD]           ; WarheadType
ScorchChance=0          ; float, 0 to 1 or percentage, for each cell
ScorchPercentAtMax=100% ; float, part of the chance at the edge
CraterChance=0          ; float, if ScorchChance fails
CraterPercentAtMax=100% ; float, part of the chance at the edge
CellAnimChance=0        ; float, for each cell
CellAnimPercentAtMax=100% ; float, part of the chance at the edge
CellAnim=               ; list of AnimTypes, default is OnFire
```

Without [`CellSpread`](/systems/warheads/#explosion-radius), this only affects the cell at the center of the explosion. With it, each cell in the radius has its own chance, which changes evenly from the center to the edge. Explosions in the air and on high bridges leave nothing.

The damage of animations that are already playing, such as fires, leaves none of them, and neither do [animations that make Tiberium explode](/systems/tiberium/#explosion-animations).

Scorch marks and craters only appear where a [smudge](/systems/terrain/#smudges) fits.

## Order of the calculation

For each unit or building, the game starts with the damage of the weapon, including its bonuses, and then:

1. Multiplies it by [`ProneDamage`](/keys/pronedamage/) if the target is infantry that is lying down.
2. Divides it by the `Armor` of the target's [difficulty level](/keys/armor/#scope-difficulty-settings), by the bonus from [armor crates](/systems/crates/) and, outside missions, by the `Armor` of its [country](/keys/armor/#scope-housetype).
3. Divides it by 1 + [`VeteranArmor`](/keys/veteranarmor/) if the target has the `STRONGER` [ability](/keys/veteranabilities/).
4. Multiplies it by the percentage for the armor type ([`Verses`](/keys/verses/)) and the one for the type of target, such as [`InfantryModifier`](/keys/infantrymodifier/).
5. Reduces it by the distance from the center of the explosion, depending on [`Spread`](/keys/spread/#scope-warheadtype). With [`CellSpread`](/systems/warheads/#explosion-radius), this comes before step 4.
6. Raises it to [`MinDamage`](/keys/mindamage/#scope-warheadtype) if it is lower and the target is close enough to the center.
7. Lowers it to [`MaxDamage`](/keys/maxdamage/) if it is higher.

The result is rounded down after each of the first five steps. The first three always leave at least 1 point. Without `CellSpread`, so does the fourth if `MinDamage` is above `0`.

Healing, and [damage that ignores `Immune`](/keys/immune/#scope-aircrafttype), skip all of these steps.
