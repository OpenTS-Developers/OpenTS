---
title: Particle systems
summary: "How to add or change smoke, gas, flames, sparks, the trails of railguns and the smoke of buildings."
category: weapons-projectiles
keys:
  - BehavesLike
  - ColorList
  - ColorSpeed
  - Damage
  - Deacc
  - DeleteOnStateLimit
  - EndStateAI
  - FinalDamageState
  - HoldsWhat
  - Laser
  - LaserColor
  - Lifetime
  - LightSize
  - MaxDC
  - MaxEC
  - MinZVelocity
  - MovementPerturbationCoefficient
  - NaturalParticleLocation
  - NaturalParticleSystem
  - NextParticle
  - NextParticleOffset
  - Normalized
  - OneFrameLight
  - ParticleCap
  - ParticlesPerCoord
  - PositionPerturbationCoefficient
  - Radius
  - Slowdown
  - SparkSpawnFrames
  - SpawnCutoff
  - SpawnDirection
  - SpawnFrames
  - SpawnRadius
  - SpawnSparkPercentage
  - SpawnTranslucencyCutoff
  - SpiralDeltaPerCoord
  - SpiralRadius
  - StartColor1
  - StartColor2
  - StartStateAI
  - StateAIAdvance
  - Translucency
  - Translucent25State
  - Translucent50State
  - Velocity
  - VelocityPerturbationCoefficient
  - Warhead
  - WindDirection
  - WindEffect
  - XVelocity
  - YVelocity
  - ZVelocityRange
related:
  - type: format
    id: rules-registries
  - type: system
    id: cloaking
  - type: action
    id: TACTION_PARTICLE_ANIM
  - type: action
    id: TACTION_REMOVE_PARTICLE_ANIM
---

Smoke, gas, flames, sparks and the trails of railguns consist of particles. To add one of these effects, make a particle system and a particle, and then set the system on the weapon, warhead, unit or building that should have it.

## Particles

Every effect needs two sections. The particle system determines when and where particles appear, and the particle is a single puff of smoke, flame or spark:

```ini title="rules.ini"
[SOMESYSTEM]            ; ParticleSystemType, list it in [ParticleSystems]
BehavesLike=            ; type of effect from the table below, required
HoldsWhat=              ; ParticleType, required
Lifetime=-1             ; integer, frames, 0 or less is no limit

[SOMEPARTICLE]          ; ParticleType, list it in [Particles]
BehavesLike=            ; normally the same as on the system, required
MaxEC=1                 ; integer, frames, at least 1, how long it lasts
```

| `BehavesLike` | Effect | Where to set the system |
| --- | --- | --- |
| `Smoke` | [Smoke](/systems/particle-systems/#smoke) | [`Particle`](/keys/particle/) of a warhead, [`DamageParticleSystems`](/keys/damageparticlesystems/) of a unit or building, [`NaturalParticleSystem`](/keys/naturalparticlesystem/) of a building, [`AttachedSystem`](/keys/attachedsystem/) of voxel debris |
| `Gas` | [Gas](/systems/particle-systems/#gas) that does damage | `Particle` of a warhead |
| `WeakGas` | A [second gas](/systems/particle-systems/#second-gas) for some of the weapons | `Particle` of a warhead |
| `Fire` | [Flames](/systems/particle-systems/#flames) | [`AttachedParticleSystem`](/keys/attachedparticlesystem/) of a weapon with `UseFireParticles=yes` |
| `Spark` | [Sparks](/systems/particle-systems/#sparks) | `AttachedParticleSystem` of a weapon with `UseSparkParticles=yes`, `DamageParticleSystems`, `Particle` of a warhead |
| `Railgun` | [Trail of a railgun](/systems/particle-systems/#railgun-trails) | `AttachedParticleSystem` of a weapon with `IsRailgun=yes` |
| `Web` | [Web](/systems/warheads/#webs) that catches infantry | `Particle` of a warhead with `Webby=yes` |

Each type has its own settings and ignores the settings of the others.

After its `Lifetime`, a system normally creates no more particles. Those that are already there last as long as they normally would.

In a mission, a [trigger action](/mapping/actions/taction-particle-anim/) can also start smoke or sparks at a waypoint.

### Animation

The images of smoke, gas, flames and webs are SHP files. Sparks and the trails of railguns are only single pixels and ignore these settings:

```ini title="rules.ini"
[SOMEPARTICLE]          ; ParticleType
Image=                  ; filename, without extension, default [SOMEPARTICLE]
EndStateAI=0            ; integer, up to 127, normally the number of frames
StartStateAI=0          ; integer, first frame, less than EndStateAI
StateAIAdvance=4        ; integer, 1 to 127, higher is slower
DeleteOnStateLimit=no   ; boolean, removes the particle after its animation
Translucency=0          ; 0, 25, 50 or 75, higher is more translucent
```

With `DeleteOnStateLimit=yes`, the particle disappears at the end of its animation. Otherwise, it lasts until its [`MaxEC`](/keys/maxec/) is over. Gas and webs repeat the animation until then. Smoke stays on the frame with the number in `EndStateAI`, so set it to the number of frames minus 1 there. For flames, always set `DeleteOnStateLimit=yes`.

If the `MaxEC` is too low, a particle disappears in the middle of its animation. To always show all of it for smoke and gas, set `MaxEC` to at least `EndStateAI` × (`StateAIAdvance` + 1).

The image of a flame needs [four animations](/systems/firing-geometry/#flames) for different directions, and `EndStateAI` is the number of frames in one of them.

Particles are only translucent at the highest [detail level](/keys/detaillevel/#scope-client-settings) of the player. At the lowest one, smoke and sparks are invisible.

### Next particle

When a particle disappears, others can take its place. That way, smoke spreads as it rises, or a cloud of gas gets thinner at the end:

```ini title="rules.ini"
[SOMEPARTICLE]            ; ParticleType, only for Smoke, Gas, WeakGas and Web
NextParticle=             ; ParticleType
Radius=0                  ; integer, leptons, only for Smoke, set it to 8 or more
NextParticleOffset=0,0,0  ; X,Y,Z, leptons, not for Smoke
```

Smoke turns into two new particles on opposite sides of the old one, and `Radius` determines how far away they are. All others turn into one new particle.

## Smoke

A smoke system creates one puff after the other, and each of them rises:

```ini title="rules.ini"
[SOMESYSTEM]            ; ParticleSystemType with BehavesLike=Smoke
HoldsWhat=              ; ParticleType, the section below, required
SpawnFrames=1           ; integer, frames between two puffs, at least 1
SpawnCutoff=0           ; float, frames, set it higher than SpawnFrames
SpawnRadius=0           ; integer, leptons, how far apart the puffs start

[SOMEPARTICLE]          ; ParticleType with BehavesLike=Smoke
Velocity=0              ; float, leptons per frame, how fast it rises
Deacc=0                 ; float, leptons per frame it loses each frame, up to 2
```

It also needs an [image](/systems/particle-systems/#animation) and a [`MaxEC`](/keys/maxec/).

Smoke normally continues until the end of the match unless you set `Slowdown` or `Lifetime`. So always limit the [duration](/systems/particle-systems/#duration) of smoke that comes from an explosion.

### Duration

Smoke can get thinner over time and then end:

```ini title="rules.ini"
[SOMESYSTEM]               ; ParticleSystemType with BehavesLike=Smoke
Slowdown=0                 ; float, 0 or more, higher ends earlier
SpawnCutoff=0              ; float, frames, set it higher than SpawnFrames
SpawnTranslucencyCutoff=0  ; float, frames, between SpawnFrames and SpawnCutoff
```

At first, there is a new puff every [`SpawnFrames`](/keys/spawnframes/) frames. In each frame, `Slowdown` is added to this time, so the puffs appear less and less often. When the time is longer than `SpawnTranslucencyCutoff`, new puffs are more translucent, and when it is longer than `SpawnCutoff`, there are no more.

For example, this smoke starts with a puff every 10 frames and ends when there are more than 15 frames between two of them:

```ini title="rules.ini"
[BigGreySmokeSys]
SpawnFrames=10
Slowdown=.0025
SpawnTranslucencyCutoff=13
SpawnCutoff=15
```

With `Slowdown=0`, the smoke doesn't get thinner. To end it, set a [`Lifetime`](/keys/lifetime/).

### Wind

Smoke and gas can drift with the wind. It blows in the same direction on the whole map and for the whole match:

```ini title="rules.ini"
[General]
WindDirection=-1        ; integer, set it to a direction from 0 to 7

[SOMEPARTICLE]          ; ParticleType, only for Smoke, Gas and WeakGas
WindEffect=0            ; integer, 0 to 10, higher drifts faster
```

## Gas

An explosion can release gas. It sinks to the ground, spreads out and damages everything on the ground in its cell, even the player's own units and buildings:

```ini title="rules.ini"
[SOMEWARHEAD]           ; WarheadType
Particle=               ; ParticleSystemType with BehavesLike=Gas

[GasCloudSys]           ; ParticleSystemType, always has this name
BehavesLike=            ; has to be Gas
HoldsWhat=              ; ParticleType, the gas, required

[SOMEPARTICLE]          ; ParticleType with BehavesLike=Gas
Damage=0                ; integer, damage of one hit
Warhead=                ; WarheadType, required
MaxDC=0                 ; integer, frames between two hits, set it to 1 or more
```

The weapon needs a [`Damage`](/keys/damage/#scope-weapontype) above `0`, or its explosion releases no gas. The particle also needs an [image](/systems/particle-systems/#animation) and a [`MaxEC`](/keys/maxec/).

The explosion releases the particle from `[GasCloudSys]`, even if the `Particle` of the warhead is another system with `BehavesLike=Gas`.

Each particle does its damage separately, so several in the same cell do more. Nobody gets experience for what gas destroys, and infantry and anything with [`Crewed=yes`](/keys/crewed/) that it kills normally turns into a [visceroid](/systems/tiberium/#visceroids).

### Second gas

To give one weapon a different gas, make a new system with `BehavesLike=WeakGas` and set it as the `Particle` of the warhead. The explosion then releases the particle in the `HoldsWhat` of this system. For a gas that does damage, the particle still needs `BehavesLike=Gas`.

Set [`Lifetime=1`](/keys/lifetime/) on the new system. The gas lasts just as long with it, but without it, the empty systems of all explosions are only removed at the end of the match.

## Flames

Flames are the particles of a [fire weapon](/systems/firing-geometry/#fire-weapons). That page has the settings for their damage, range and image. These set how they slow down, and how their animation fits the distance:

```ini title="rules.ini"
[SOMEPARTICLE]          ; ParticleType with BehavesLike=Fire
Velocity=0              ; float, leptons per frame, set it above 0
Deacc=0                 ; float, subtracted from its speed in each frame
EndStateAI=0            ; integer, up to 127, frames for each direction
FinalDamageState=       ; integer, last frame with damage, default EndStateAI
Normalized=no           ; boolean, fits the animation to the distance
DeleteOnStateLimit=no   ; boolean, removes the flame after its animation
```

The frames are counted from `0` for each direction. A flame that has slowed down to `0` disappears.

With `Normalized=yes`, a flame shows the frame in `FinalDamageState` at about the time it gets to the target, near or far, so set it lower than `EndStateAI`. The frames after it do no damage and can show the flame burning out behind the target. Set `DeleteOnStateLimit=yes` as well, so that the flame disappears when they are over.

### Fading out

A flame can become more translucent during its animation:

```ini title="rules.ini"
[SOMEPARTICLE]          ; ParticleType with BehavesLike=Fire
Translucent25State=-1   ; integer, frame from which it is 25% translucent
Translucent50State=-1   ; integer, frame from which it is 50% translucent
```

With `-1`, the flame doesn't change. Any other number has to be above `StartStateAI` and below `EndStateAI`, because the flame only changes when its animation gets to this frame. For a flame that fades out, set `Translucent50State` to the higher number.

Players only see this at the highest [detail level](/keys/detaillevel/#scope-client-settings).

## Sparks

A spark system throws one or more bursts of sparks. You can use it for a [spark weapon](/systems/firing-geometry/#spark-weapons), as the [`Particle`](/keys/particle/) of a warhead, or for damaged units and buildings with [`DamageParticleSystems`](/keys/damageparticlesystems/).

```ini title="rules.ini"
[SOMESYSTEM]            ; ParticleSystemType, list it in [ParticleSystems]
BehavesLike=            ; has to be Spark
HoldsWhat=              ; ParticleType with BehavesLike=Spark, required
SparkSpawnFrames=0      ; integer, frames, how long there are bursts, above 0
SpawnSparkPercentage=0  ; float, 0 to 1, chance of a burst in each frame
ParticleCap=50          ; integer, at least 2, higher makes larger bursts
```

There is always a burst in the last frame of `SparkSpawnFrames`. For a single burst, set `SparkSpawnFrames=1`. The chance doesn't matter then.

Each spark is a single pixel and needs no image, but at least two [colors](/systems/particle-systems/#colors) and a [`MaxEC`](/keys/maxec/) above `1`, or it disappears immediately.

### Speed

Each spark gets a random speed and direction, within the limits that you set on the particle:

```ini title="rules.ini"
[SOMEPARTICLE]          ; ParticleType with BehavesLike=Spark
MaxEC=1                 ; integer, frames, set it longer than their flight
XVelocity=1             ; integer, leptons per frame, sideways, not 0
YVelocity=1             ; integer, leptons per frame, sideways, not 0
MinZVelocity=0          ; integer, leptons per frame, upward
ZVelocityRange=1        ; integer, leptons per frame, random addition, not 0

[SOMESYSTEM]            ; ParticleSystemType with BehavesLike=Spark
SpawnDirection=0,0,0    ; X,Y,Z, direction, 0,0,0 is all directions
```

With the defaults, you don't see any sparks, so set a higher `MaxEC` and higher velocities.

The sparks fly in an arc and disappear when they hit the ground, a bridge or a building, even if `MaxEC` isn't over. On a building, sparks that are lower than 150 leptons disappear immediately, because they hit the building itself. To let a damaged building spark, let them start higher with [`DamageSmokeOffset`](/keys/damagesmokeoffset/).

### Colors

Sparks and the particles of [railgun trails](/systems/particle-systems/#railgun-trails) change their color while they are visible:

```ini title="rules.ini"
[SOMEPARTICLE]          ; ParticleType, BehavesLike=Spark or Railgun
ColorList=              ; (R,G,B),(R,G,B), at least two colors, required
ColorSpeed=0            ; float, higher changes the color faster
StartColor1=0,0,0       ; RGB color
StartColor2=0,0,0       ; RGB color
```

Each particle fades from one color in the list to the next. The last color doesn't change anymore.

To give the particles different colors at the start, set `StartColor1` and `StartColor2`. Each particle then starts with a random color between these two and fades to the second color in the list. The first one is no longer used, but has to be there:

```ini title="rules.ini"
[WeldingSpark]
ColorList=(0,128,255),(255,255,255),(200,200,150),(80,80,80),(0,0,0)
StartColor1=80,255,255  ; light blue
StartColor2=255,255,100 ; yellow
ColorSpeed=.13
```

### Light

A particle system can light up the ground around it:

```ini title="rules.ini"
[SOMESYSTEM]            ; ParticleSystemType
LightSize=0             ; integer, up to 64, higher is larger and brighter
OneFrameLight=no        ; boolean
ParticleCap=50          ; integer, number of particles for the full light
```

`OneFrameLight` determines when there is light:

| `OneFrameLight` | Light |
| --- | --- |
| `no` | A flash of 10 frames, only from spark systems and only at the highest [detail level](/keys/detaillevel/#scope-client-settings). It needs a burst in the first frame, so use `SparkSpawnFrames=1` or `SpawnSparkPercentage=1` |
| `yes` | Light from any particle system, as long as it has particles. With fewer particles than `ParticleCap`, the light is weaker |

## Railgun trails

The particles of a [railgun](/systems/firing-geometry/#railguns) form a spiral around its beam. The whole trail appears immediately, from the barrel to the end of the beam. A trail also needs the settings under [Railgun trail](/systems/firing-geometry/#railgun-trail), such as `HoldsWhat` and `ColorList`. These change its shape:

```ini title="rules.ini"
[SOMESYSTEM]            ; ParticleSystemType with BehavesLike=Railgun
ParticlesPerCoord=.1    ; float, particles per lepton of the beam
SpiralRadius=25         ; float, leptons, distance from the beam
SpiralDeltaPerCoord=.025 ; float, radians per lepton, higher is more turns
Laser=no                ; boolean, adds a straight line for 10 frames
LaserColor=0,0,0        ; RGB color of this line, 0,0,0 is invisible

[SOMEPARTICLE]          ; ParticleType with BehavesLike=Railgun
Velocity=0              ; float, leptons per frame, away from the beam
```

If you raise `SpiralDeltaPerCoord`, raise `ParticlesPerCoord` too. With only a few particles for each turn, the trail doesn't look like a spiral.

With a `Velocity` above `0`, the spiral gets wider while it is visible. Values below `1` are usually enough, because the particles move this far in each frame.

### Irregular trails

By default, the spiral is regular. These settings change each particle at random:

```ini title="rules.ini"
[SOMESYSTEM]            ; ParticleSystemType with BehavesLike=Railgun
PositionPerturbationCoefficient=0 ; float, leptons, changes its position
MovementPerturbationCoefficient=0 ; float, changes its direction
VelocityPerturbationCoefficient=0 ; float, changes its speed
```

If `PositionPerturbationCoefficient` is much higher than `SpiralRadius`, the trail looks like a cloud around the beam instead of a spiral.

## Building smoke

A building can give off smoke all the time, such as from a chimney, even if it isn't damaged and has no power:

```ini title="rules.ini"
[SOMEBUILDING]          ; BuildingType
NaturalParticleSystem=  ; ParticleSystemType, the smoke
NaturalParticleLocation=0,0,0 ; X,Y,Z, leptons, where the smoke starts

[SOMESYSTEM]            ; ParticleSystemType, list it in [ParticleSystems]
BehavesLike=            ; has to be Smoke
Slowdown=0              ; float, above 0 the smoke ends after a while
SpawnCutoff=0           ; float, set it much higher than SpawnFrames
```

The system and its particle also need the other settings for [smoke](/systems/particle-systems/#smoke). The smoke starts as soon as the building is placed.

When the building is destroyed or sold, the smoke continues at the same place. You can limit this with a [`Lifetime`](/keys/lifetime/) on the system, but then the smoke also ends while the building is still there.

Smoke that only appears on [damaged buildings](/systems/destruction-and-debris/) needs [`DamageParticleSystems`](/keys/damageparticlesystems/) instead.
