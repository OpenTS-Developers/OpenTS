---
title: Debris
summary: "Pieces that fly out of destroyed units and buildings, how to make new ones, and meteors."
category: weapons-projectiles
keys:
  - AttachedSystem
  - BounceAnim
  - Bouncer
  - BounceSound
  - CraterLevel
  - Damage
  - DamageRadius
  - DebrisMaximums
  - DebrisTypes
  - Duration
  - Elasticity
  - ExpireAnim
  - ExpireSound
  - Image
  - IsMeteor
  - IsTiberium
  - MaxAngularVelocity
  - MaxDebris
  - MaxXYVel
  - MaxZVel
  - MetallicDebris
  - MinAngularVelocity
  - MinZVel
  - ShareBarrelData
  - ShareBodyData
  - ShareSource
  - ShareTurretData
  - SpawnCount
  - Spawns
  - StartSound
  - TiberiumSpawnType
  - TiberiumSpreadRadius
  - TrailerAnim
  - Translucent
  - VoxelIndex
  - Warhead
related:
  - type: system
    id: destruction-and-debris
  - type: system
    id: animations
  - type: system
    id: unit-artwork
  - type: system
    id: particle-systems
  - type: system
    id: warheads
  - type: system
    id: tiberium
---

Debris flies through the air and can explode where it lands. There are two types of it:

- **Voxel debris** has a voxel model and its settings in `rules.ini`. Each unit or building can have different pieces, such as its turret.
- **[Debris animations](/systems/debris/#debris-animations)** are SHP animations from `art.ini`. All units and buildings without voxel debris throw the same ones.

Both types can also be used for [meteors](/systems/debris/#meteors).

## Debris

Units and buildings can throw debris when they are destroyed:

```ini title="rules.ini"
[SOMETECHNO]            ; TechnoType
MaxDebris=0             ; integer, set it above 0, most pieces in total
DebrisTypes=            ; list of VoxelAnimTypes from [VoxelAnims]
DebrisMaximums=         ; list of integers, 0 or more, one for each type

[AudioVisual]
MetallicDebris=         ; list of AnimTypes, for units without DebrisTypes
```

With `DebrisTypes`, the game goes through the list and throws a random number of each type, from 0 up to its number in `DebrisMaximums`. It stops when there are `MaxDebris` pieces.

Without `DebrisTypes`, it throws from 0 up to `MaxDebris` pieces, each a random animation from `MetallicDebris`.

This tank loses its turret half of the time. Together with the pieces of scrap, it throws at most 4 pieces:

```ini title="rules.ini"
[4TNK]
MaxDebris=4
DebrisTypes=4TNKTURRET,PIECE
DebrisMaximums=1,4
```

### Model

Voxel debris shows one part of a voxel model:

```ini title="rules.ini"
[VoxelAnims]
; after the original entries
900=SOMEDEBRIS

[SOMEDEBRIS]            ; VoxelAnimType
Image=                  ; filename, without extension, VXL and HVA required
VoxelIndex=0            ; integer, which part of the model, counted from 0
Translucent=no          ; boolean
ShareSource=            ; TechnoType, use its model instead of Image
ShareBodyData=no        ; boolean, yes to use the body of ShareSource
ShareTurretData=no      ; boolean, yes to use its turret
ShareBarrelData=no      ; boolean, yes to use its barrel
```

Without `Image`, the files need the name of the section.

To use a part of a voxel vehicle, set its file as `Image`. The turret has `TUR` at the end of its filename, and the barrel `BARL`:

```ini title="rules.ini"
[4TNKTURRET]
Image=4TNKTUR           ; without ShareSource and ShareTurretData
```

`ShareSource` together with one of the three settings below it does the same without a filename. But after a saved game is loaded, this debris is normally invisible, so `Image` is the better choice.

### Flight

Debris is thrown up and to a random side, and turns while it flies:

```ini title="rules.ini"
[SOMEDEBRIS]            ; VoxelAnimType
MinZVel=3.5             ; float, leptons per frame, lowest upward speed
MaxZVel=5               ; float, leptons per frame, at least MinZVel
MaxXYVel=15             ; float, leptons per frame, at least 0.5, sideways
Duration=30             ; integer, frames, longer than the flight
MinAngularVelocity=-1   ; float, degrees per frame, how fast it turns
MaxAngularVelocity=-1   ; float, degrees per frame, set it to the same value
```

With the default speeds, debris hardly leaves the ground. On level ground, a piece with the highest upward speed flies about this high and this long:

```text
height = MaxZVel² / 2.8, in leptons
time   = MaxZVel / 0.7, in frames
```

When `Duration` is over, the debris explodes, even in the air. Set it higher than the calculated time, because the ground can be lower where the debris lands, and bounces take time too. The default of `30` is too short for speeds above `20`.

`Gravity` has no effect on debris.

Both angular velocities are [resetting keys](/formats/ini-syntax/#resetting-keys). Repeat them in every rules file or map that has the section of the debris, or they are reset to `-1`.

### Landing

Debris bounces until it lies still or its [`Duration`](/keys/duration/) is over, and then explodes. With `Elasticity=0`, it explodes where it first lands:

```ini title="rules.ini"
[SOMEDEBRIS]            ; VoxelAnimType
Elasticity=0.8          ; float, share of its speed left after a bounce
ExpireAnim=             ; AnimType, explosion, required for its damage
ExpireSound=            ; VocType, with the explosion
Damage=0                ; integer, of the explosion and of each bounce
Warhead=                ; WarheadType, required for any damage
DamageRadius=0          ; integer, leptons, only for the damage of bounces
BounceAnim=             ; AnimType, at each bounce
BounceSound=            ; VocType, at each bounce
```

Without `ExpireAnim`, there is no explosion, and no damage at the end. With `Elasticity=0`, the last three settings have no effect when it lands.

Debris also bounces off bridges, and off buildings and walls in its way. If it falls into water, it only makes a splash and doesn't explode.

The damage also hits units and buildings of the player who lost the unit and of allies, even with [`AffectsAllies=no`](/keys/affectsallies/) on the warhead. Nobody gets experience for it.

### Flight effects

Debris can leave a trail of smoke and make a sound when it is thrown:

```ini title="rules.ini"
[SOMEDEBRIS]            ; VoxelAnimType
AttachedSystem=         ; ParticleSystemType, with BehavesLike=Smoke
StartSound=             ; VocType
TrailerAnim=            ; AnimType, use AttachedSystem for smoke instead
```

The [particle system](/systems/particle-systems/) has to last longer than the debris. `DebrisSmokeSys` from the original rules does.

## Debris animations

Debris can also be an animation. With `Bouncer=yes`, an animation is thrown up wherever it appears, and it ends when it hits the ground:

```ini title="art.ini"
[SOMEANIM]              ; AnimType
Bouncer=no              ; boolean, yes: is thrown up in an arc
LoopCount=0             ; integer, set it to -1
MinZVel=3.5             ; float, leptons per frame, upward, set 5.5 or more
MaxXYVel=15             ; float, leptons per frame, sideways, at least 0.5
```

The frames keep playing during the flight. If they run out before the animation lands, it disappears in the air and does no damage. `LoopCount=-1` prevents this.

With the default speeds, it hardly leaves the ground. A higher `MinZVel` makes it fly higher and longer.

Add the animation to [`MetallicDebris`](/keys/metallicdebris/), so that units and buildings without voxel debris can throw it. They need a [`MaxDebris`](/keys/maxdebris/) above `0`. These are the main differences between the two types:

| | Voxel debris | Debris animations |
| --- | --- | --- |
| Remap | Color of the destroyed unit | None |
| Landing | Can bounce several times | Ends immediately |
| Trail | [`AttachedSystem`](/keys/attachedsystem/) | [`TrailerAnim`](/keys/traileranim/#scope-animtype) together with [`TrailerSeperation`](/keys/trailerseperation/) |
| Sound at the start | [`StartSound`](/keys/startsound/) | [`Report`](/keys/report/#scope-animtype) |
| Changes in a map file | Possible | Not possible, because the settings are in `art.ini` |

### Impact

When a debris animation or a [meteor animation](/systems/debris/#meteors) lands, it can explode and break into other animations:

```ini title="art.ini"
[SOMEANIM]              ; AnimType, with Bouncer=yes or IsMeteor=yes
ExpireAnim=             ; AnimType, the explosion, required for its damage
ExpireSound=            ; VocType
Damage=0                ; float, fractions are ignored
Warhead=                ; WarheadType, required for damage
Spawns=                 ; AnimType, what it breaks into
SpawnCount=0            ; integer, average number, set it above 0 for Spawns
```

Hitting a bridge, a building or a wall has the same effect as hitting the ground. In water, a splash replaces the explosion, the sound and the new animations. The [extra impact effects](/systems/debris/#extra-impact-effects) still work.

The explosion [damages everything](/systems/warheads/#explosion-damage) normally within about 1.5 cells, including units of the player who lost the unit.

This makes a piece of debris that explodes, with the artwork of an original one:

```ini title="rules.ini"
[Animations]
800=SHRAPNEL
```

```ini title="art.ini"
[SHRAPNEL]              ; example animation
Image=METDEBRI
Bouncer=yes
LoopCount=-1
MinZVel=20
MaxXYVel=30
ExpireAnim=TWLT070
Damage=40
Warhead=TankOGas
```

Then add `SHRAPNEL` to the end of the list in [`MetallicDebris`](/keys/metallicdebris/).

### Extra impact effects

Debris animations and meteor animations can have a second animation, sound and damage when they land:

```ini title="art.ini"
[SOMEANIM]              ; AnimType, with Bouncer=yes or IsMeteor=yes
Elasticity=0.8          ; float, 0 turns off the other three
BounceAnim=             ; AnimType
BounceSound=            ; VocType
DamageRadius=0          ; integer, leptons, only in the cell where it lands
```

They are added to the [explosion](/systems/debris/#impact), and also work in water. With a `DamageRadius`, units close to the landing point take the [`Damage`](/keys/damage/#scope-animtype), and normally once more if there is an explosion.

## Tiberium

Debris and meteors can plant Tiberium where they land. For voxel debris, one setting is enough:

```ini title="rules.ini"
[SOMEDEBRIS]            ; VoxelAnimType
IsTiberium=no           ; boolean
```

[Debris animations](/systems/debris/#debris-animations) and meteor animations also need an overlay:

```ini title="art.ini"
[SOMEANIM]              ; AnimType, with Bouncer=yes or IsMeteor=yes
IsTiberium=no           ; boolean
TiberiumSpawnType=      ; OverlayType, required, such as TIB01
TiberiumSpreadRadius=0  ; integer, 0 to 4, for up to 1, 3, 5, 7 or 8 cells
```

| | Cells with Tiberium | Type of Tiberium |
| --- | --- | --- |
| Voxel debris | The cell where it ends | Normally the first one in `[Tiberiums]` with [`Image=3`](/keys/image/#scope-tiberium) |
| Voxel meteors | The eight cells around it | The same |
| Animations | One or more of the eight cells around it | From `TiberiumSpawnType` |

Only cells where Tiberium [can spread](/systems/tiberium/#terrain) get Tiberium, so water and bridges don't.

Tiberium from animations may not grow at first. To start new fields, use voxel debris or voxel meteors.

## Meteors

A meteor flies in from high above, in a straight line to its target. It can be a voxel or an animation:

```ini title="rules.ini"
[SOMEDEBRIS]            ; VoxelAnimType
IsMeteor=no             ; boolean, yes: flies in as a meteor
MinZVel=3.5             ; float, leptons per frame, has to be negative
MaxXYVel=15             ; float, leptons per frame, sideways, at least 0.5
Duration=30             ; integer, frames, set it well above 20
Elasticity=0.8          ; float, set it to 0, or slow meteors can bounce
Spawns=                 ; VoxelAnimType, what it breaks into
SpawnCount=0            ; integer, average number, set it above 0 for Spawns
```

```ini title="art.ini"
[SOMEANIM]              ; AnimType
IsMeteor=no             ; boolean, yes: flies in as a meteor
MinZVel=3.5             ; float, leptons per frame, has to be negative
MaxXYVel=15             ; float, leptons per frame, sideways, at least 0.5
LoopCount=0             ; integer, set it to -1, or it can disappear in the air
```

A meteor with `MinZVel=-100` falls about twice as fast as one with `MinZVel=-50`. The sideways speed is random up to `MaxXYVel`: the higher this is compared to the falling speed, the flatter meteors can come in. They never come from the lower side of the screen.

The explosion of a voxel meteor has the same settings as for [other voxel debris](/systems/debris/#landing). A meteor animation uses the settings of [debris animations](/systems/debris/#impact), even for what it breaks into. In water, there is a splash instead of the explosion.

### Craters

Meteors lower the ground where they hit. One setting is for all of them:

```ini title="rules.ini"
[General]
CraterLevel=4           ; integer, 0 to 4, size of the area, 0 is off
```

There are no craters on bridges, in water, or where the ground [can't sink](/systems/warheads/#craters).

### Meteor strikes

These are the usual ways to create meteors:

- The trigger action [Meteor Impact At...](/mapping/actions/taction-meteor-impact/) drops a voxel from the list `[VoxelAnims]`.
- The trigger action [Meteor Shower At...](/mapping/actions/taction-meteor-shower/) drops one or more animations, each of them `METLARGE` or `METSMALL`. To change these meteors, edit their sections in `art.ini`.
- A meteor animation in the [`AnimList`](/keys/animlist/) of a warhead falls where the weapon hits, if the game chooses it from the list.
