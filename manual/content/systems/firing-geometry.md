---
title: Beam and flame weapons
summary: How to make lasers, railguns, sonic weapons, flamethrowers and weapons with sparks.
category: weapons-projectiles
keys:
  - Warhead
  - MaxDC
  - Damage
  - AmbientDamage
  - AttachedParticleSystem
  - IsBigLaser
  - IsLaser
  - IsRailgun
  - IsSonic
  - LaserDuration
  - LaserInnerColor
  - LaserOuterColor
  - LaserOuterSpread
  - RailgunDamageRadius
  - UseFireParticles
  - UseSparkParticles
related:
  - type: system
    id: weapons
  - type: system
    id: projectile-flight
  - type: system
    id: particle-systems
  - type: system
    id: target-selection
  - type: system
    id: veterancy
---

These settings give a weapon a special effect. Only some of the effects do damage themselves:

| Setting | What the player sees | What does the damage |
| --- | --- | --- |
| [`IsLaser=yes`](/systems/firing-geometry/#lasers) | A laser beam | The projectile, with the `Damage` of the weapon |
| [`IsRailgun=yes`](/systems/firing-geometry/#railguns) | A trail of particles | The beam, with `AmbientDamage`, and the projectile, with `Damage` |
| [`IsSonic=yes`](/systems/firing-geometry/#sonic-weapons) | A wave | The wave, with `AmbientDamage` in each frame |
| [`UseFireParticles=yes`](/systems/firing-geometry/#fire-weapons) | Flames | The flames, with the `Damage` of their particle |
| [`UseSparkParticles=yes`](/systems/firing-geometry/#spark-weapons) | Sparks | The projectile, with the `Damage` of the weapon |

All of them still need a [`Projectile`](/keys/projectile/), which determines the targets that they can be fired at, and a [`Warhead`](/keys/warhead/#scope-weapontype). The projectile normally has [`Inviso=yes`](/keys/inviso/).

The beam, wave, flames or sparks start at the [end of the barrel](/systems/weapons/#barrel-end).

## Lasers

The beam of a laser is only a picture: the projectile does the damage.

```ini title="rules.ini"
[SOMEWEAPON]            ; WeaponType, set it as Primary
IsLaser=no              ; boolean
LaserInnerColor=0,0,0   ; RGB color, always set it: 0,0,0 is normally invisible
LaserDuration=10        ; integer, frames, 1 to 127, how long it is visible
Projectile=             ; BulletType, normally with Inviso=yes
Warhead=                ; WarheadType, required
```

Set a laser as [`Primary`](/keys/primary/). The beam always gets its colors, duration and width from the primary weapon, even if the secondary weapon fires it.

On a building, a laser can also [charge](/systems/weapons/#charging-weapons) before each shot.

### Laser glow

You can add another line on each side of the beam. At the highest [detail level](/keys/detaillevel/#scope-client-settings), the game also adds a red glow:

```ini title="rules.ini"
[SOMEWEAPON]            ; WeaponType with IsLaser=yes, set it as Primary
LaserOuterColor=0,0,0   ; RGB color, lines on both sides, normally only the red is used
LaserOuterSpread=0,0,0  ; RGB color, how much LaserOuterColor flickers
IsBigLaser=no           ; boolean, makes the red glow wider
```

The glow is red for all lasers. It starts with the shot and fades out over about 22 frames, regardless of [`LaserDuration`](/keys/laserduration/).

## Railguns

The beam of a railgun immediately damages all units and buildings on its way to the target, even friendly ones:

```ini title="rules.ini"
[SOMEWEAPON]            ; WeaponType
IsRailgun=no            ; boolean
Projectile=             ; BulletType, required, normally with Inviso=yes
Warhead=                ; WarheadType, required
AmbientDamage=0         ; integer, damage of the beam
Damage=0                ; integer, damage of the projectile
AttachedParticleSystem= ; ParticleSystemType, the visible trail, required

[CombatDamage]
RailgunDamageRadius=128 ; integer, leptons, units this close to the beam are hit
```

The beam ends at the target, which takes both `AmbientDamage` and `Damage`. For a weapon that only does the damage of the beam, use `Damage=0`.

With [`AffectsAllies=no`](/keys/affectsallies/) on the warhead, the beam doesn't damage friendly units. Aircraft in the air are only hit if they are the target.

If a hill is in the way, the beam ends there and damages nobody, not even units in front of the hill.

### Railgun trail

The beam itself is invisible. To make a new trail, you need a [particle system](/systems/particle-systems/#railgun-trails) and a particle:

```ini title="rules.ini"
[SOMESYSTEM]            ; ParticleSystemType, list it in [ParticleSystems]
BehavesLike=            ; has to be Railgun
HoldsWhat=              ; ParticleType, required
Laser=no                ; boolean, adds a straight line for 10 frames
LaserColor=0,0,0        ; RGB color of this line

[SOMEPARTICLE]          ; ParticleType, list it in [Particles]
BehavesLike=            ; has to be Railgun
ColorList=              ; (R,G,B),(R,G,B), at least two colors, required
MaxEC=1                 ; integer, frames, at least 1, how long it lasts
```

The weapon [can't fire again](/systems/firing-geometry/#rate-of-fire) while the trail is visible, so a high `MaxEC` can also slow it down.

:::danger
Without a particle in `HoldsWhat`, or with fewer than two colors, the game can crash when the weapon fires.
:::

## Sonic weapons

The wave of a sonic weapon damages everything on the ground below it in each frame, even friendly units:

```ini title="rules.ini"
[SOMEWEAPON]            ; WeaponType, set it as Primary
IsSonic=no              ; boolean
Projectile=             ; BulletType, required
Warhead=                ; WarheadType, required
AmbientDamage=0         ; integer, damage in each frame
Range=0                 ; float, cells, up to 6.5, on large buildings up to 5
ROF=0                   ; integer, frames, below 100 it is rarely faster
```

The wave gets to the target after about 20 frames and damages it about 80 times before it fades out, so a low `AmbientDamage` is enough. If the unit or the target moves, the wave moves with them.

It fades out early if the target is destroyed, if the unit gets another target or none, or if the two are more than about 8.5 cells apart. If the unit itself is destroyed, the wave does no more damage.

Set a sonic weapon as [`Primary`](/keys/primary/). The wave always uses the `AmbientDamage` and the warhead of the primary weapon, even if the secondary weapon fires it.

With [`AffectsAllies=no`](/keys/affectsallies/) on the warhead, the wave doesn't damage friendly units. It needs no particle system, and you can't change what it looks like.

## Fire weapons

Only the flames do damage, and they hit everything on the ground in their way, even friendly units:

```ini title="rules.ini"
[SOMEWEAPON]            ; WeaponType
UseFireParticles=no     ; boolean
Projectile=             ; BulletType, required
AttachedParticleSystem= ; ParticleSystemType, required
Warhead=                ; WarheadType, preferably the same as on the particle
Damage=0                ; integer, best above 0, not used for the flames

[SOMESYSTEM]            ; ParticleSystemType, list it in [ParticleSystems]
BehavesLike=            ; has to be Fire
HoldsWhat=              ; ParticleType, the flames, required
Lifetime=-1             ; integer, frames, how long it sprays, set it above 0
SpawnFrames=1           ; integer, frames between two flames, at least 1
```

The [`Damage`](/keys/damage/#scope-weapontype) and `Warhead` of the weapon don't change the flames. With `Damage=0`, a unit with only this weapon doesn't retaliate when attacked. The weapon's `Warhead` affects which targets the unit attacks and which weapon it uses.

Vehicles and infantry can't fire the weapon while they have a move order. A move order also stops the spray, and so does a new target that is out of range.

### Flames

The particle sets the damage of the flames and how far they fly:

```ini title="rules.ini"
[SOMEPARTICLE]          ; ParticleType, list it in [Particles]
BehavesLike=            ; has to be Fire
Image=                  ; filename, without extension, default [SOMEPARTICLE]
Damage=0                ; integer, damage of one hit
Warhead=                ; WarheadType, preferably the same as on the weapon
MaxDC=0                 ; integer, frames between two hits, set it to 1 or more
Velocity=0              ; float, leptons per frame
MaxEC=1                 ; integer, frames, at least 1, flames fly up to twice as long
EndStateAI=0            ; integer, frames of the animation for each direction
FinalDamageState=       ; integer, last frame with damage, default EndStateAI
Normalized=no           ; boolean, fits the animation to the distance
DeleteOnStateLimit=no   ; boolean, removes the flame after its animation
```

A cell is 256 leptons wide. For the flames to get to the target, `Velocity` × `MaxEC` has to be clearly higher than the weapon's `Range` × 256. `MaxDC` has to be lower than 256 / `Velocity`, or a flame can fly through a cell without damaging anything there.

The image needs four animations, one after the other, for these directions on the screen: up and down, upper right and lower left, right and left, lower right and upper left. Each has `EndStateAI` frames.

Flames fly on behind the target and do damage there too. To limit this, set `Normalized=yes`, `DeleteOnStateLimit=yes` and the `EndStateAI` of your artwork. Hills stop them.

## Spark weapons

The sparks at the barrel are only a picture: the projectile does the normal `Damage`.

```ini title="rules.ini"
[SOMEWEAPON]            ; WeaponType
UseSparkParticles=no    ; boolean
Projectile=             ; BulletType, required
Warhead=                ; WarheadType, required
AttachedParticleSystem= ; ParticleSystemType, required

[SOMESYSTEM]            ; ParticleSystemType, list it in [ParticleSystems]
BehavesLike=            ; has to be Spark
HoldsWhat=              ; ParticleType, the sparks, required
SparkSpawnFrames=0      ; integer, frames, how long new sparks appear, above 0
SpawnSparkPercentage=0  ; float, 0 to 1, chance of new sparks in each frame
ParticleCap=50          ; integer, at least 2, higher makes more sparks
SpawnDirection=0,0,0    ; X,Y,Z, direction, 0,0,0 is all directions
```

With `SpawnSparkPercentage=0`, there are only sparks once, in the last frame of `SparkSpawnFrames`.

Vehicles can't fire the weapon while they have a move order.

### Sparks

The particle sets the colors of the sparks and how they fly:

```ini title="rules.ini"
[SOMEPARTICLE]          ; ParticleType, list it in [Particles]
BehavesLike=            ; has to be Spark
ColorList=              ; (R,G,B),(R,G,B), two or more colors, required
MaxEC=1                 ; integer, frames, above 1, sparks fly up to twice as long
XVelocity=1             ; integer, leptons per frame, not 0
YVelocity=1             ; integer, leptons per frame, not 0
MinZVelocity=0          ; integer, leptons per frame, upward
ZVelocityRange=1        ; integer, leptons per frame, random addition, not 0
```

With these defaults, the sparks hardly move and disappear almost immediately, so set higher velocities and a higher `MaxEC`. They don't fly toward the target.

:::danger
The game crashes when the weapon fires if one of the two sideways velocities or `ZVelocityRange` is `0`, or if the `ParticleCap` is below `2`.
:::

## Rate of fire

Railguns, sonic weapons, fire weapons and spark weapons can't fire again until the effect of the last shot is gone. The other weapon of the unit or building can't fire during this time either.

| Weapon | How long it waits |
| --- | --- |
| Railgun | The `MaxEC` of the particle, or up to 9 frames longer |
| Sonic weapon | About 100 frames, less if the wave ends early |
| Fire weapon | `Lifetime` of the particle system and until the last flame is gone, or until a move order or a new target out of range stops the spray |
| Spark weapon | `SparkSpawnFrames` of the particle system and until the last spark is gone |

If the [`ROF`](/keys/rof/#scope-weapontype) of the weapon is longer than this, they normally wait for the `ROF`. Difficulty, country and rank don't make them faster, and with a [`Burst`](/keys/burst/), they wait the full `ROF` after each shot.

Lasers reload like any other weapon and can fire bursts.
