---
title: Projectiles
summary: "How projectiles fly, what they can be fired at and what they look like."
category: weapons-projectiles
keys:
  - AA
  - Acceleration
  - AG
  - Airburst
  - AirburstWeapon
  - AN
  - AnimHigh
  - AnimLow
  - AnimPalette
  - AnimRate
  - Arcing
  - Arm
  - AS
  - AV
  - BallisticScatter
  - Bouncy
  - Cluster
  - Color
  - Degenerates
  - Dropping
  - Elasticity
  - Floater
  - Gravity
  - Height
  - High
  - Image
  - Inaccurate
  - Inviso
  - Level
  - Lobber
  - MissileROTVar
  - Projectile
  - ProjectileRange
  - Range
  - Ranged
  - RetargetAccuracy
  - ROT
  - Rotates
  - Shadow
  - Speed
  - Splits
  - Trailer
  - VeryHigh
  - Voxel
related:
  - type: system
    id: weapons
  - type: system
    id: firing-geometry
  - type: system
    id: emp-pulse
  - type: system
    id: walls-and-gates
  - type: system
    id: particle-systems
  - type: system
    id: target-selection
---

The [weapon](/systems/weapons/#weapons) sets the damage, the warhead and the range of a shot. The rest depends on its projectile:

```ini title="rules.ini"
[SOMEWEAPON]            ; WeaponType
Projectile=             ; BulletType, the section below

[SOMEPROJECTILE]        ; BulletType, not registered in any list
ROT=0                   ; integer, above 0 makes it homing
Arcing=no               ; boolean, flies in an arc
Inviso=no               ; boolean, hits immediately
```

Set at most one of these three settings on a projectile:

| Setting | How the projectile flies |
| --- | --- |
| `ROT` above `0` | [Turns toward its target](/systems/projectile-flight/#homing-projectiles) during the flight, such as a missile |
| `Arcing=yes` | [In an arc](/systems/projectile-flight/#arcing-projectiles) that ends at the target, as an artillery shell does |
| `Inviso=yes` | Not at all: it is invisible and [hits immediately](/systems/projectile-flight/#instant-hits), such as the shot of a machine gun |
| None of them | Starts level and falls, usually to the ground before it gets to the target. This is for bombs from aircraft |

## Projectile targets

A weapon can only be fired at targets that its projectile allows:

```ini title="rules.ini"
[SOMEPROJECTILE]        ; BulletType
AA=no                   ; boolean, targets in the air
AG=yes                  ; boolean, targets on land
AN=                     ; boolean, on water and beaches, default is AG
AS=no                   ; boolean, submerged targets
AV=no                   ; boolean, only looks for vehicles by itself
```

Everything on a bridge is on land, even above water. Landed aircraft are on land too, or on water if they stand there. Units and buildings with `Underwater=yes` are submerged while they are cloaked, cloaking or uncloaking. During that time, only `AS=yes` works on them.

For a weapon that can only hit targets in the air, set `AA=yes` and `AG=no`, and don't set `AN` or `AS`.

A unit normally ignores targets that none of its weapons can be fired at.

## Homing projectiles

A homing projectile turns toward its target during the flight, so it can follow a moving one:

```ini title="rules.ini"
[SOMEPROJECTILE]        ; BulletType
ROT=0                   ; integer, above 0 is homing, higher turns more sharply
Acceleration=3          ; integer, leptons per frame gained each frame
Arm=0                   ; integer, frames, raise if missiles explode too early

[SOMEWEAPON]            ; WeaponType
Projectile=             ; BulletType
Speed=0                 ; integer, up to 100, top speed, set it to 16 or more

[General]
MissileROTVar=.25       ; float, how much all of them weave, 0 is off
```

The projectile normally starts in the direction that the turret or unit is facing, or straight up if it is a [voxel](/systems/projectile-flight/#voxel-projectiles).

On its way, it flies past other units and buildings without hitting them. Cliffs, bridges and [walls](/systems/projectile-flight/#flying-over-walls) can stop it.

If the target is destroyed or captured, cloaks, or enters a transport or building, the projectile normally explodes at once.

### Flight height

Homing projectiles normally fly up to 5 height levels above the ground, fly lower as they get closer, and dive at their target over the last 3 cells. You can make them fly higher:

```ini title="rules.ini"
[SOMEPROJECTILE]        ; BulletType
ROT=0                   ; integer, set it to 2 or more
VeryHigh=no             ; boolean, 10 levels, dives over the last 6 cells
Airburst=no             ; boolean, 10 levels, explodes above the target
AirburstWeapon=         ; WeaponType, required for Airburst unless Splits=no
```

They climb gradually, so they don't get that high on a short flight. Against aircraft, all homing projectiles fly straight at the target.

`Airburst=yes` also makes the projectile [split into others](/systems/projectile-flight/#splitting), unless you set `Splits=no`.

## Torpedoes

A torpedo is a [homing projectile](/systems/projectile-flight/#homing-projectiles) that only turns left and right, and explodes when it gets to land:

```ini title="rules.ini"
[SOMEPROJECTILE]        ; BulletType
Level=no                ; boolean
ROT=0                   ; integer, set it above 0
AG=yes                  ; boolean, no to exclude targets on land
AN=                     ; boolean, yes for ships, default is AG
AS=no                   ; boolean, yes for submerged units

[SOMEWEAPON]            ; WeaponType
Speed=0                 ; integer, set it to 16 or more
```

`Level=yes` doesn't change what the weapon can be fired at, so set `AG`, `AN` and `AS` for the targets that it should have.

A torpedo normally flies at the height of the weapon's [firing position](/systems/weapons/#firing-position). Set the third number of [`PrimaryFireFLH`](/keys/primaryfireflh/) low enough, or the torpedo passes over its target. Other ships in its way don't stop it.

## Arcing projectiles

An arcing projectile, such as an artillery shell or a grenade, flies in an arc that ends at its target, unless an aircraft fires it:

```ini title="rules.ini"
[SOMEPROJECTILE]        ; BulletType
Arcing=no               ; boolean, only with ROT=0
Floater=no              ; boolean, falls more slowly

[SOMEWEAPON]            ; WeaponType
Projectile=             ; BulletType
Range=0                 ; float, cells, also sets the projectile's speed
Lobber=no               ; boolean, uses the high arc instead of the flat one
```

The weapon's [`Speed`](/keys/speed/#scope-weapontype) has no effect.

The projectile can hit something on its way: a hill, a bridge, a [wall](/systems/projectile-flight/#flying-over-walls), an enemy unit, or a building that isn't its owner's or an ally's. If it lands within the [damage radius](/systems/warheads/#explosion-damage), normally about 1.5 cells, the target is still hit.

It is aimed ahead of moving vehicles, but not of infantry or aircraft, so these can get away from it.

### Inaccurate shots

An inaccurate projectile is aimed at a random point near its target:

```ini title="rules.ini"
[SOMEPROJECTILE]        ; BulletType
Arcing=no               ; boolean, yes: flies in an arc, required for Inaccurate
Inaccurate=no           ; boolean

[CombatDamage]
BallisticScatter=1      ; float, cells, maximum for all inaccurate projectiles
```

Its distance from the target is random too, from half of `BallisticScatter` up to the full value. It doesn't depend on the range.

With the default of `1`, most shots still hit, because [arcing projectiles](/systems/projectile-flight/#arcing-projectiles) that land close to their target hit it anyway. To make them miss, set [`Bouncy=yes`](/keys/bouncy/) and [`Elasticity=0`](/keys/elasticity/#scope-bullettype) on the projectile, and it normally explodes where it lands. Or set a higher `BallisticScatter`, which changes all inaccurate projectiles.

### Gravity

`Gravity` sets how fast arcing projectiles fly:

```ini title="rules.ini"
[AudioVisual]
Gravity=3               ; integer, at least 1, higher is faster
```

With a higher value, they also land sooner. Their range and arc hardly change, because the game calculates their speed from `Gravity` and the weapon's [`Range`](/keys/range/#scope-weapontype).

To slow down a single projectile, set [`Floater=yes`](/keys/floater/) on it instead.

## Bouncing projectiles

A projectile can bounce off the ground instead of exploding where it lands:

```ini title="rules.ini"
[SOMEPROJECTILE]        ; BulletType
Bouncy=no               ; boolean, only with ROT=0
Elasticity=.75          ; float, share of its speed left after a bounce
```

It explodes when it lands for the third time, has nearly stopped, or hits an enemy unit or building. It doesn't explode on contact with units or buildings belonging to its owner or its owner's allies. On a slope, it bounces downhill.

## Instant hits

An invisible projectile hits its target immediately. This is the usual projectile for machine guns and lasers:

```ini title="rules.ini"
[SOMEPROJECTILE]        ; BulletType
Inviso=no               ; boolean, hits immediately and is never visible
```

The projectile needs no artwork or `ROT`, and the weapon needs no `Speed`. Of everything on the way to the target, only an active [firestorm wall](/systems/laser-fences/#projectiles) can stop it.

## Cluster projectiles

To damage a larger area, make the projectile explode several times:

```ini title="rules.ini"
[SOMEPROJECTILE]        ; BulletType
Cluster=1               ; integer, number of explosions
```

The first explosion is where the projectile hits. The others are 1 to 2 cells away from it in random directions. Each one does the full damage of the shot.

### Splitting

A projectile can also split into several new ones, which can hit different targets. They come from a second weapon:

```ini title="rules.ini"
[SOMEPROJECTILE]        ; BulletType
Splits=                 ; boolean, default is the value of Airburst
AirburstWeapon=         ; WeaponType, required, list it in [Weapons]
Cluster=1               ; integer, number of new projectiles
RetargetAccuracy=0      ; float, 0 to 1, chance to keep the target

[SOMEAIRBURSTWEAPON]    ; WeaponType
Projectile=             ; BulletType, the new projectiles, required
Warhead=                ; WarheadType, required
Damage=0                ; integer, each one does 10 times as much
Speed=0                 ; integer, set it above 0 for homing ones
```

The first projectile explodes with the damage and warhead of its own weapon and splits at the same place. A homing projectile with [`Airburst=yes`](/keys/airburst/) normally does this high above its target.

To hit their targets, the new projectiles need a [`ROT`](/keys/rot/#scope-bullettype) above `0` or [`Inviso=yes`](/keys/inviso/). Any others fall straight down.

Each new projectile either keeps the target of the first one or gets a random target nearby, depending on `RetargetAccuracy`.

## Flight distance

You can limit how far a projectile flies, so that a missile doesn't follow its target across the whole map. A projectile can also lose damage on the way:

```ini title="rules.ini"
[SOMEPROJECTILE]        ; BulletType
Ranged=no               ; boolean, explodes after ProjectileRange
Degenerates=no          ; boolean, loses 1 damage per frame, down to 5

[SOMEWEAPON]            ; WeaponType
ProjectileRange=390.625 ; float, cells, set it higher than Range
```

## Flying over walls

Walls and other overlays with `High=yes` stop projectiles that fly less than about one height level above the ground, even if the player who fires owns the overlays. With `High=yes` on the projectile, it normally flies past them:

```ini title="rules.ini"
[SOMEOVERLAY]           ; OverlayType
High=no                 ; boolean, low projectiles explode there

[SOMEPROJECTILE]        ; BulletType
High=no                 ; boolean, flies past these overlays
```

Projectiles with [`Inviso=yes`](/keys/inviso/) are never stopped by these overlays.

## Projectile artwork

A visible projectile needs an SHP or a voxel. Set its name as `Image`. The other settings are read from the section with this name in `art.ini`:

```ini title="rules.ini"
[SOMEPROJECTILE]        ; BulletType
Image=                  ; filename, without extension, always set it
Shadow=yes              ; boolean, SHP has a shadow on the ground
```

```ini title="art.ini"
[SOMEIMAGE]             ; the Image of the projectile
Rotates=no              ; boolean, SHP with 32 frames, one per direction
AnimPalette=no          ; boolean, SHP uses ANIM.PAL
Trailer=                ; AnimType, trail behind the projectile
```

Without `Rotates` or a [flight animation](/systems/projectile-flight/#flight-animation), an SHP projectile always shows its first frame.

Set `Image` even if it is the name of the projectile itself, or these settings in `art.ini` are ignored. Repeat it in every rules file or map that has the section of the projectile. Otherwise an SHP projectile is invisible after a saved game is loaded, and a voxel projectile crashes the game.

### Flight animation

An SHP projectile can play an animation while it flies:

```ini title="art.ini"
[SOMEIMAGE]             ; the Image of the projectile
AnimHigh=0              ; integer, 0 to 254, last frame, counted from 0
AnimLow=0               ; integer, up to AnimHigh, first frame when it repeats
AnimRate=0              ; integer, game frames per frame, set it to 1 or more
```

The animation starts with frame `0` and plays up to `AnimHigh`. After that, it repeats from `AnimLow` to `AnimHigh`.

### Voxel projectiles

A voxel projectile always points in the direction in which it flies, without any extra settings:

```ini title="rules.ini"
[SOMEPROJECTILE]        ; BulletType
Image=                  ; filename, without extension, VXL and HVA required
ROT=0                   ; integer, set it above 0, or use Arcing=yes
Color=                  ; ColorScheme, default is the first in [Colors]
```

```ini title="art.ini"
[SOMEIMAGE]             ; the Image of the projectile
Voxel=no                ; boolean
```

A homing voxel projectile normally starts straight up and then turns to its target. With neither [`ROT`](/keys/rot/#scope-bullettype) nor [`Arcing=yes`](/keys/arcing/), it can only be used as a bomb for aircraft. Fired from the ground, it falls back down in the same place.

`Rotates`, `AnimPalette` and flight animations have no effect on voxel projectiles, and they have no shadow.
