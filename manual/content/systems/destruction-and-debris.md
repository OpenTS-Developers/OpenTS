---
title: Destruction
summary: "What happens when units and buildings are damaged or destroyed: explosions, wrecks, sinking ships, burning infantry, survivors, smoke and fires."
category: weapons-projectiles
keys:
  - BlowupSound
  - BuildingFlameSpawnBlockFrames
  - CollateralDamageCoefficient
  - ConditionRed
  - ConditionRedSparkingProbability
  - ConditionYellow
  - ConditionYellowSparkingProbability
  - Crew
  - CrewCount
  - Crewed
  - CrewEscape
  - CrumbleSound
  - DamageParticleSystems
  - DamageSmokeOffset
  - DeadBodies
  - DeathFrameRate
  - DeathFrames
  - Engineer
  - Explodes
  - Explosion
  - ExpSpread
  - Flamer
  - FlamingInfantry
  - InfantryExplode
  - InfDeath
  - IsFlamingGuy
  - LargeFire
  - MaxDeathCounter
  - OnFire
  - RunningFrames
  - ScrapExplosion
  - ScrapMetal
  - ShipSinkingWeight
  - SinkingSound
  - Sinks
  - SmallFire
  - Sparky
  - StartDeathFrame
  - SurvivorDivisor
  - SurvivorRate
  - Technician
  - TreeFire
  - TreeFlammability
  - VoiceSinking
related:
  - type: system
    id: debris
  - type: system
    id: animations
  - type: system
    id: particle-systems
  - type: system
    id: warheads
  - type: system
    id: transports
  - type: system
    id: capture
  - type: system
    id: tiberium
  - type: system
    id: veterancy
---

What the player sees when a unit or building runs out of health depends on its type:

- **Vehicles** explode. They can also leave a [wreck](/systems/destruction-and-debris/#vehicle-wrecks) first, or [sink](/systems/destruction-and-debris/#sinking-ships) on water. Their [passengers](/systems/transports/#losing-a-transport) usually get out, or else sometimes the [crew](/systems/destruction-and-debris/#vehicle-and-aircraft-crews).
- **Aircraft** explode where they are hit. In the air, they then [crash](/systems/aircraft-operations/#losing-an-aircraft). On the ground, passengers or the crew can get out, as with vehicles.
- **Buildings** explode in all of their cells, and [fires](/systems/destruction-and-debris/#fires) appear. [Survivors](/systems/destruction-and-debris/#survivors) can come out.
- **Infantry** [dies in different ways](/systems/destruction-and-debris/#infantry-deaths), depending on the warhead.

All of them can also [damage everything around them](/systems/destruction-and-debris/#exploding-units-and-buildings) and throw [debris](/systems/debris/).

When a vehicle or infantry falls into water, such as from a collapsing bridge, there is normally only a splash.

## Explosions

Vehicles, aircraft and buildings play explosion animations when they are destroyed:

```ini title="rules.ini"
[SOMETECHNO]            ; TechnoType, not for infantry
Explosion=              ; list of AnimTypes
ScrapExplosion=         ; list of AnimTypes, used with ScrapMetal=yes

[AudioVisual]
CrumbleSound=           ; VocType, for all destroyed buildings
```

```ini title="map file"
[SpecialFlags]
ScrapMetal=no           ; boolean, only in campaign missions
```

A vehicle or aircraft normally plays one random animation from the list. A building plays one in each of its cells, together with some [fires](/systems/destruction-and-debris/#fires).

With `ScrapMetal=yes`, everything that has a `ScrapExplosion` uses this list instead of `Explosion`.

The animations are only for show, unless they have a [`Damage`](/keys/damage/#scope-animtype). To damage everything around the unit or building, set [`Explodes=yes`](/keys/explodes/#scope-aircrafttype).

Vehicles and aircraft that are destroyed by a firestorm normally show the particles from [`DefaultFirestormExplosionSystem`](/keys/defaultfirestormexplosionsystem/) instead.

## Exploding units and buildings

A unit or building can damage everything around it when it is destroyed:

```ini title="rules.ini"
[SOMETECHNO]            ; TechnoType
Explodes=no             ; boolean
Primary=                ; WeaponType, required, its warhead is used
CollateralDamageCoefficient=1 ; float, at least 0, .66 for infantry

[CombatDamage]
ExpSpread=.5            ; float, above 0, higher is a smaller radius
```

The damage depends on the full `Strength` of the unit or building, not on the health that it had left:

```text
base damage = Strength × CollateralDamageCoefficient
radius      = (base damage / 100, rounded down) / ExpSpread, at most 3 cells
whole cells = radius, rounded down, at least 1
damage      = base damage × whole cells
```

So a larger radius normally means more damage too. For buildings, [stored Tiberium](/keys/collateraldamagecoefficient/) is added to the base damage. Units and buildings close to it are hit several times, because each cell in the radius explodes separately.

If the warhead has a [`CellSpread`](/systems/warheads/#explosion-radius), there is only one explosion with the radius from `CellSpread`. The damage is still calculated as above, so `ExpSpread` changes it.

The explosion also plays an animation from the [`AnimList`](/systems/warheads/#explosion-animations) of the warhead, in addition to those from [`Explosion`](/keys/explosion/).

The [ability](/systems/veterancy/#abilities) `EXPLODES` works like `Explodes=yes`. If the unit also has a [suicide weapon](/systems/weapons/#suicide-weapons), it explodes when it attacks, unless the weapon has [`DeleteOnSuicide=yes`](/keys/deleteonsuicide/).

### Unarmed units

A unit needs a primary weapon to explode. If it shouldn't be able to attack, set [`NeverUse=yes`](/keys/neveruse/) on this weapon:

```ini title="rules.ini"
[TRUCKA]                ; Truck
Explodes=yes
Primary=TruckExplosion

[TruckExplosion]        ; new WeaponType
NeverUse=yes
Projectile=Invisible
Warhead=HE
```

## Vehicle wrecks

An SHP vehicle can play a death animation before it explodes:

```ini title="art.ini"
[SOMEIMAGE]             ; the Image of the vehicle
DeathFrames=0           ; integer, up to 127, frames in the animation
StartDeathFrame=        ; integer, first frame, default depends on Facings
DeathFrameRate=1        ; integer, 1 to 127, game frames per frame
MaxDeathCounter=        ; integer, game frames to the explosion, set it
```

The wreck blocks the cell where the vehicle was destroyed, but it can't be damaged. After `MaxDeathCounter` game frames, it plays its [`Explosion`](/keys/explosion/) and disappears. The debris and the damage of [`Explodes=yes`](/keys/explodes/#scope-aircrafttype) don't wait for this: they come immediately when the vehicle is destroyed.

Set `MaxDeathCounter` to at least `DeathFrames` × `DeathFrameRate`, or the animation is cut off. With a higher value, the last frame is shown until the wreck explodes.

There is one animation for all directions.

Don't use this for transports, because nobody gets out of a wreck: the passengers die.

## Sinking ships

A vehicle can sink instead of exploding when it is destroyed on water:

```ini title="rules.ini"
[SOMEVEHICLE]           ; UnitType
Sinks=                  ; boolean, default depends on the settings below
Naval=no                ; boolean
Weight=1                ; float
SinkingSound=           ; VocType, default is the one in [AudioVisual]
VoiceSinking=           ; VocType, plays in addition to SinkingSound

[General]
ShipSinkingWeight=3     ; float

[AudioVisual]
SinkingSound=           ; VocType, for vehicles without their own
```

Without `Sinks`, vehicles with `Naval=yes` sink if their `Weight` is at least `ShipSinkingWeight`, but not those with [`Underwater=yes`](/keys/underwater/). As the default `Weight` is lower, a new ship explodes until you set its `Weight` or `Sinks=yes`.

A ship takes about 80 frames to sink. During this time, it can't be attacked, and other ships can already enter its cell. [Debris](/systems/debris/), the damage of [`Explodes=yes`](/keys/explodes/#scope-aircrafttype) and [passengers](/systems/transports/#losing-a-transport) work as on other vehicles.

## Infantry deaths

The warhead that kills infantry determines how it dies:

```ini title="rules.ini"
[SOMEWARHEAD]           ; WarheadType
InfDeath=0              ; integer, 0 to 5

[AudioVisual]
DeadBodies=             ; list of AnimTypes, set at least one
InfantryExplode=        ; AnimType, always set it
```

With `InfDeath=1` or `2`, infantry normally plays a death animation from its [`Sequence`](/keys/sequence/) and leaves a corpse, which is a random animation from `DeadBodies`. With `3`, `InfantryExplode` appears in its place, and with `4`, it [burns](/systems/destruction-and-debris/#burning-infantry). `5` is for electrocution, and with `0`, the infantry disappears immediately.

Jumpjet infantry and [cyborgs](/systems/capture/#cyborgs) normally die with `InfantryExplode`, regardless of the warhead.

### Burning infantry

Infantry that is killed by a warhead with [`InfDeath=4`](/keys/infdeath/) is replaced by an animation, which can run around in flames:

```ini title="rules.ini"
[AudioVisual]
FlamingInfantry=        ; AnimType, always set it
```

```ini title="art.ini"
[SOMEANIM]              ; AnimType, the one in FlamingInfantry
IsFlamingGuy=no         ; boolean, yes to let it run
RunningFrames=0         ; integer, frames per direction, set it to 1 or more
```

It runs up to 8 cells, toward water if there is some nearby, and then dies. Players can't control or attack it. Without `IsFlamingGuy=yes`, the animation plays where the infantry was killed.

## Survivors

Infantry can get out of a vehicle, aircraft or building when it is destroyed, and out of a building when it is sold:

```ini title="rules.ini"
[SOMETECHNO]            ; vehicle, aircraft or building
Crewed=no               ; boolean, yes: survivors can come out
```

The survivors of a destroyed vehicle, aircraft or building of the AI attack its enemies. Those of a player stay near the place.

### Vehicle and aircraft crews

With [`Crewed=yes`](/keys/crewed/), the crew can get out of a destroyed vehicle, or of an aircraft that is destroyed on the ground:

```ini title="rules.ini"
[SOMETECHNO]            ; vehicle or aircraft
CrewCount=1             ; integer, infantry in the crew, 0 is none

[General]
CrewEscape=.5           ; float, 0 to 1, the chance for the whole crew
```

The survivors have at most half of their health left. If they can't stand where the vehicle or aircraft was destroyed, for example on water, they are lost. This also happens to the crew of an aircraft on a landing pad.

The crew of a [transport](/systems/transports/#losing-a-transport) only gets out if no passenger does, for example because the transport is empty. The crew of a vehicle with [`DeathFrames`](/systems/destruction-and-debris/#vehicle-wrecks) never gets out.

If the vehicle or aircraft was stolen, the [thief](/systems/capture/#vehicle-thieves) normally gets out instead of the crew, regardless of `CrewEscape`. Like the crew, the thief dies if a passenger gets out.

### Building survivors

The number of infantry that can get out of a building with [`Crewed=yes`](/keys/crewed/) depends on its cost:

```ini title="rules.ini"
[General]
SurvivorRate=.5         ; float, higher is more survivors
SurvivorDivisor=100     ; integer, higher is fewer survivors, 0 is none

[SOMESIDE]              ; a side, such as [GDI]
SurvivorDivisor=-1      ; integer, below 0 uses the one in [General]
```

```text
survivors = Cost × SurvivorRate / SurvivorDivisor,
            rounded down, at least 1 and at most 5
```

If the building has ever been captured, the game uses twice the `SurvivorDivisor`.

- **Sold:** up to this many get out, with full health.
- **Destroyed:** each cell of the foundation has a chance of 1 in 3 to release one, until the number is reached. If the building has ever been captured, the chance is 1 in 9. So small buildings often release nobody. The survivors have a random part of their health left.

Nobody gets out if a [demolition charge](/systems/capture/#demolition-charges) destroys the building, or if it is destroyed while it is being sold.

### Survivor types

Three settings determine which infantry gets out of vehicles, aircraft and buildings with [`Crewed=yes`](/keys/crewed/), and each side can have its own:

```ini title="rules.ini"
[General]
Crew=                   ; InfantryType, the usual survivor
Technician=             ; InfantryType, sometimes if there is a weapon
Engineer=               ; InfantryType, sometimes from Construction Yards

[SOMESIDE]              ; a side, such as [GDI]
Crew=                   ; InfantryType, default is the one in [General]
Technician=             ; InfantryType, default is the one in [General]
Engineer=               ; InfantryType, default is the one in [General]
```

For each survivor, the game goes through these types in order:

| Survivor | Chance |
| --- | --- |
| `Engineer` | 25% from buildings with [`Factory=BuildingType`](/keys/factory/) that have never been captured |
| `Technician` | 15% if the vehicle, aircraft or building has a primary weapon, and always if the country of its owner has no [`Side`](/keys/side/#scope-housetype) |
| `Crew` | In all other cases |

If the chosen type is set neither for the side nor in `[General]`, this survivor doesn't get out.

The current owner's side counts. In a campaign, a map can change it with [`ActsLike`](/keys/actslike/).

## Damage states

Damage has two states for units and buildings: yellow health and red health. These settings determine when they start:

```ini title="rules.ini"
[AudioVisual]
ConditionYellow=.5      ; float, share of full health
ConditionRed=.5         ; float, share, set it lower than ConditionYellow
BlowupSound=            ; VocType, when a hit damages a building heavily
```

The health bar shows them, and they have other effects too. At [yellow health](/keys/conditionyellow/), for example, buildings show their damaged artwork and many vehicles are slower. At [red health](/keys/conditionred/), the AI can sell the building.

When a hit takes a building below half of its health or below `ConditionRed`, `BlowupSound` plays and the building [catches fire](/systems/destruction-and-debris/#burning-buildings). Half is fixed here: it doesn't change with `ConditionYellow`.

## Smoke and sparks

Damaged units and buildings can give off smoke and sparks:

```ini title="rules.ini"
[SOMETECHNO]            ; TechnoType
DamageParticleSystems=  ; list of ParticleSystemTypes
DamageSmokeOffset=0,0,0 ; X,Y,Z, leptons, moves the smoke and the sparks

[General]
ConditionYellowSparkingProbability=.01 ; float, chance per frame
ConditionRedSparkingProbability=.02    ; float, chance per frame
```

In `DamageParticleSystems`, set [particle systems](/systems/particle-systems/) with [`BehavesLike=Smoke`](/keys/behaveslike/#scope-particlesystemtype) for smoke and with `BehavesLike=Spark` for sparks. All others have no effect. If there are several for smoke or for sparks, the game chooses one at random each time.

- **Smoke** starts when a hit takes the health below half, or below [`ConditionRed`](/keys/conditionred/), but only at yellow health or below. It ends when the unit or building is repaired above [`ConditionYellow`](/keys/conditionyellow/), or earlier if the particle system ends by itself.
- **Sparks** come and go at random while the health is below `ConditionYellow`. Below `ConditionRed`, `ConditionRedSparkingProbability` is used instead of `ConditionYellowSparkingProbability`.

## Fires

Destroyed buildings burn, and animations can start fires around themselves. Both use the same two animations:

```ini title="rules.ini"
[AudioVisual]
SmallFire=              ; AnimType, has to be set
LargeFire=              ; AnimType, has to be set
```

```ini title="art.ini"
[SOMEANIM]              ; AnimType
Flamer=no               ; boolean, starts fires around the animation
```

Each cell of a destroyed building has a 50% chance of a `SmallFire`. If it gets one, it also has a 50% chance of a `LargeFire`. You can't turn this off for a single building.

An animation with `Flamer=yes`, such as the explosion of a fire bomb, starts one or two `SmallFire` animations and sometimes a `LargeFire`.

Fires only do damage if their [animations](/systems/animations/) have a [`Damage`](/keys/damage/#scope-animtype). They all use the warhead in [`FlameDamage2`](/keys/flamedamage2/).

### Burning buildings

When a hit takes a building below half of its health or below [`ConditionRed`](/keys/conditionred/), it may have small fires appear on it. The warhead determines which ones:

```ini title="rules.ini"
[SOMEWARHEAD]           ; WarheadType
Sparky=no               ; boolean, yes to use the animations in OnFire

[AudioVisual]
OnFire=                 ; list of AnimTypes, three, the most common one first

[CombatDamage]
BuildingFlameSpawnBlockFrames=0  ; integer, frames between each time a building can catch on fire
```

With `Sparky=yes`, most cells of the building burn. With any other warhead, each cell has a 50% chance of a [`SmallFire`](/keys/smallfire/).

Once a build catches on fire, it cannot catch on fire again for the duration of frames set by the [`BuildingFlameSpawnBlockFrames`](/keys/buildingflamespawnblockframes/) key.

### Burning trees

A tree catches fire when it is damaged by a warhead with both `Sparky=yes` and `Wood=yes`. The fire can spread to the trees in the eight cells around it:

```ini title="rules.ini"
[SOMEWARHEAD]           ; WarheadType
Sparky=no               ; boolean, yes: sets trees on fire
Wood=no                 ; boolean, yes: damages trees

[AudioVisual]
TreeFire=               ; list of AnimTypes, two, one is chosen at random

[General]
TreeFlammability=.1     ; float, 0 to 1, chance to spread to each tree
```

About every 100 frames, each of these trees has the chance in `TreeFlammability` to catch fire too.

This works for all terrain objects with [`Armor=wood`](/keys/armor/#scope-aircrafttype), which is their default.

To let the fire destroy trees, set a [`Damage`](/keys/damage/#scope-animtype) on the animations in `TreeFire`, and `Wood=yes` on the warhead in [`FlameDamage2`](/keys/flamedamage2/).
