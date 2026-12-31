---
title: Weapons
summary: How to give units and buildings weapons and turrets, and how firing positions, bursts, ammo, charging and suicide weapons work.
category: weapons-projectiles
keys:
  - Ammo
  - Anim
  - Bright
  - Burst
  - BurstDelay0
  - BurstDelay1
  - BurstDelay2
  - BurstDelay3
  - ChargeAnim
  - Charges
  - Damage
  - DeleteOnSuicide
  - FiringSyncFrame1
  - FiringSyncFrame2
  - ManualReload
  - MinimumRange
  - NeverUse
  - NoMovingFire
  - PBarrelLength
  - PBarrelThickness
  - Primary
  - PrimaryFireFLH
  - PrimaryFirePixelOffset
  - Projectile
  - Range
  - Report
  - ROF
  - SBarrelLength
  - SBarrelThickness
  - Secondary
  - SecondaryFireFLH
  - Speed
  - Suicide
  - TeslaCharge
  - Turret
  - TurretAnimIsExclusive
  - TurretChargeAnimRate
  - TurretOffset
  - TurretSpins
  - Warhead
related:
  - type: system
    id: projectile-flight
  - type: system
    id: target-selection
  - type: system
    id: veterancy
---

## Weapons

To arm a unit or building, give it a `Primary` weapon. The weapon's projectile determines how the shot flies and which targets it can hit. The warhead determines how much damage each armor type takes.

```ini title="rules.ini"
[SOMETECHNO]            ; TechnoType
Primary=                ; WeaponType

[SOMEWEAPON]            ; WeaponType
Projectile=             ; BulletType
Warhead=                ; WarheadType
Damage=0                ; integer, negative values heal
Range=0                 ; float, cells, with 0 it hits almost nothing
ROF=0                   ; integer, frames between shots, higher is slower
```

Every weapon that is fired needs a [`Projectile`](/keys/projectile/) and a [`Warhead`](/keys/warhead/#scope-weapontype), even lasers, railguns and sonic weapons.

### Secondary weapon

With two weapons, a unit or building normally uses one or the other, depending on the target:

```ini title="rules.ini"
[SOMETECHNO]            ; TechnoType
Primary=                ; WeaponType, needed even with a Secondary
Secondary=              ; WeaponType, not for aircraft

[SOMEWEAPON]            ; WeaponType
NeverUse=no             ; boolean, never fired, only its Range is used
```

If only one of them can hit the target, it uses that one. If both can, it normally uses the one with the higher damage percentage against this target ([`Verses`](/keys/verses/), multiplied by settings such as [`VehicleModifier`](/keys/vehiclemodifier/)), and `Primary` if they are equal. `Damage` doesn't matter for this.

If only one weapon has the target in range, its percentage is doubled for this comparison. So the unit may fire the less effective weapon from a distance instead of moving closer.

Both weapons share one reload time. After either of them has fired, neither can fire until that weapon has reloaded.

### Rate of fire

After each shot, or after the last shot of a [burst](#bursts), the weapon has to reload:

```ini title="rules.ini"
[SOMEWEAPON]            ; WeaponType
ROF=0                   ; integer, frames, higher is slower
```

The time is multiplied by the [`ROF` of the difficulty level](/keys/rof/#scope-difficulty-settings) and, outside of campaigns, by the [`ROF` of the country](/keys/rof/#scope-housetype). For units and buildings with the `ROF` [ability](/keys/veteranabilities/), it is then divided by 1 + [`VeteranROF`](/keys/veteranrof/).

Normally, 0 to 2 frames are also added at random. Infantry can fire more slowly, because its [firing animation](/systems/unit-artwork/#infantry-firing) has to fit into this time.

### Minimum range

Vehicles and infantry move closer until their target is in range. If the target is closer than the `MinimumRange` of the weapon, they back off:

```ini title="rules.ini"
[SOMEWEAPON]            ; WeaponType
Range=0                 ; float, cells
MinimumRange=0          ; float, cells, at least 0.34 less than Range
```

A [secondary weapon](#secondary-weapon) without a `MinimumRange` can cover the area close to the unit. This only works if its damage percentage against the target is more than half of the primary weapon's. Otherwise the unit normally backs off instead of switching.

### Projectile speed

Homing projectiles, those with a [`ROT`](/keys/rot/#scope-bullettype) above `0`, accelerate to the `Speed` of the weapon, or to 50 if they come from a projectile that [splits](/systems/projectile-flight/#splitting). For all others, `Speed` has no effect:

```ini title="rules.ini"
[SOMEWEAPON]            ; WeaponType
Projectile=             ; BulletType
Speed=0                 ; integer, 0 to 100, only for homing projectiles
Range=0                 ; float, cells, sets the speed of the others

[SOMEPROJECTILE]        ; BulletType
ROT=0                   ; integer, above 0 makes it homing
```

The game normally calculates the speed of other projectiles from [`Range`](/keys/range/#scope-weapontype) and [`Gravity`](/keys/gravity/). A longer `Range` also makes them faster.

### Firing effects

A shot can have a sound, an animation such as a muzzle flash, and a light where it hits:

```ini title="rules.ini"
[SOMEWEAPON]            ; WeaponType
Report=                 ; list of VocTypes, the sound of the shot
Anim=                   ; list of AnimTypes, plays at the firing position
Bright=no               ; boolean, lights up the ground at the explosion
```

This animation appears in the center of a unit unless you set a [firing position](#firing-position) in `art.ini`.

## Turrets

A vehicle with a turret can fire in any direction while it drives. Without one, it has to stop to turn to its target, and while it drives it can only fire roughly straight ahead.

```ini title="rules.ini"
[SOMETECHNO]            ; vehicle or building
Turret=no               ; boolean
ROT=0                   ; integer, turning speed, up to 127, 0 is instant
TurretSpins=no          ; boolean, vehicles only, turns all the time, no aiming
```

[`ROT`](/keys/rot/#scope-aircrafttype) applies to a vehicle and its turret, so both turn at the same speed.

A building with a turret has to turn it to the target before it fires. Without one, it normally fires in all directions immediately.

To make the turret visible, a voxel vehicle needs another model with `TUR` after the name of its image, such as `SONICTUR.VXL` for `SONIC.VXL`. An SHP vehicle needs turret frames in the same file ([`StartTurretFrame`](/keys/startturretframe/)), and a building needs a [`TurretAnim`](/systems/building-turrets/).

### Stopping to fire

Vehicles can fire most weapons while they drive, but infantry always have to stop. To make a vehicle stop too:

```ini title="rules.ini"
[SOMEVEHICLE]           ; UnitType
NoMovingFire=no         ; boolean, yes to fire only while it has no move order
```

## Firing position

You can set a firing position for each of the two weapons. All these settings are read from the section of the unit's or building's image:

```ini title="art.ini"
[SOMETECHNO]
PrimaryFireFLH=0,0,0    ; X,Y,Z, leptons, to the front, left and up
SecondaryFireFLH=0,0,0  ; X,Y,Z, leptons, same for Secondary
TurretOffset=0          ; integer, leptons, turret and both positions forward
```

A cell is 256 leptons wide. The position is measured from the center of a unit. For a building, it is measured from its turret if that is a voxel, otherwise from the top corner of its foundation. A building with [`BarrelAnimIsVoxel=yes`](/keys/barrelanimisvoxel/) uses [`VoxelBarrelOffsetToBarrelEnd`](/keys/voxelbarreloffsettobarrelend/) instead of these settings.

The position turns with the turret, or with the unit if it has none. For a building without a turret, "front" is the direction of the target.

If the weapon has a [`Burst`](/keys/burst/) above `1`, the second number changes sides with each shot. For a gun with two barrels, set it to half the distance between them.

### Barrel end

Muzzle flashes ([`Anim`](/keys/anim/)), lasers, railguns, sonic waves and the particles of fire and spark weapons can appear farther ahead than the projectile, at the end of the barrel:

```ini title="art.ini"
[SOMETECHNO]
PrimaryFireFLH=0,0,0    ; X,Y,Z, leptons, where projectiles start
PBarrelLength=0         ; integer, leptons, from the firing position to the barrel end
PBarrelThickness=0      ; integer, leptons, moves the end up
SBarrelLength=0         ; integer, leptons, for Secondary
SBarrelThickness=0      ; integer, leptons, for Secondary
```

For infantry, projectiles start at the end of the barrel too.

### Fixed firing point

If a building always fires from the same spot on its image, you can set this spot in pixels:

```ini title="art.ini"
[SOMEBUILDING]
PrimaryFirePixelOffset=65535,65535 ; X,Y, pixels to the right and down
```

It is measured on the screen from the top corner of the building's foundation, so a point above this corner needs a negative second number. It applies to both weapons. By default, the building uses its normal firing position.

This is best for lasers on buildings without a turret. For anything else, use the [firing position](/systems/weapons/#firing-position).

## Bursts

A weapon can fire several shots before it has to reload:

```ini title="rules.ini"
[SOMEWEAPON]            ; WeaponType
Burst=1                 ; integer, number of shots
ROF=0                   ; integer, frames, wait after the last shot
BurstDelay0=-1          ; integer, frames, delay after the first shot
BurstDelay1=-1          ; integer, frames, after the second shot
BurstDelay2=-1          ; integer, frames, after the third shot
BurstDelay3=-1          ; integer, frames, after the fourth shot
```

With `-1`, the delay is a random 3 to 5 frames each time. Difficulty, country and rank only change the `ROF`, not these delays.

Each shot does the full [`Damage`](/keys/damage/#scope-weapontype). To alternate between two barrels, set the second number of the [firing position](/systems/weapons/#firing-position).

### Firing animation

An SHP vehicle normally fires first and then plays its firing animation. You can fire the first two shots of its primary weapon on certain frames of the animation instead:

```ini title="art.ini"
[SOMEVEHICLE]
FiringFrames=0          ; integer, above 0, number of animation frames
FiringSyncFrame1=-1     ; integer, when the first shot is fired, -1 is off
FiringSyncFrame2=-1     ; integer, same for the second shot of a burst
```

While the animation plays, the game counts down from 2 × `FiringFrames` − 1 to `0`, by one each game frame, and fires when it reaches your value. With `FiringFrames=4`, you can use `0` to `7`.

If you set both, `FiringSyncFrame2` has to be lower than `FiringSyncFrame1`.

## Ammo

A unit or building can have limited ammo:

```ini title="rules.ini"
[SOMETECHNO]            ; TechnoType
Ammo=-1                 ; integer, number of rounds, -1 is unlimited
ManualReload=no         ; boolean, only for vehicles
NoMovingFire=no         ; boolean, only for vehicles, can't fire on the move
```

Except on aircraft, each shot uses one round, even within a [burst](/systems/weapons/#bursts). An aircraft uses one round for each [`Salvo`](/keys/salvo/), regardless of how many shots that has.

| Unit or building | How it reloads |
| --- | --- |
| Vehicle with `ManualReload=yes` | Completely, free of charge, at a service depot |
| Vehicle with `NoMovingFire=yes` | One round every 450 frames while it stands still |
| Other vehicle | Never |
| Aircraft | One round every [`ReloadRate`](/keys/reloadrate/) minutes at 15 fps, on a building with [`UnitReload=yes`](/keys/unitreload/) |
| Infantry | Completely, but usually only after it has taken damage, see [`Ammo`](/keys/ammo/) |
| Building, except hospitals and armories | Completely, as soon as it is out of ammo |

Don't set both `ManualReload` and `NoMovingFire`, or the vehicle normally reloads each round immediately after the shot.

To show players how many rounds are left, set [`PipScale=Ammo`](/keys/pipscale/).

## Charging weapons

A building can have a weapon that charges before it fires:

```ini title="rules.ini"
[SOMEWEAPON]            ; WeaponType, Primary of the building
Charges=no              ; boolean
IsLaser=no              ; boolean, yes: charges again for each shot, or after the last round of ammo

[SOMEBUILDING]          ; BuildingType
TurretAnim=             ; AnimType, listed in [Animations]
TurretChargeAnimRate=3  ; integer, game frames per animation frame, at least 1

[AudioVisual]
TeslaCharge=            ; VocType, when any building starts to charge
```

The building starts to charge when it has a target in range, has reloaded and is switched on. If it is [`Powered=yes`](/keys/powered/) and uses power, there also has to be enough power. The charge time is added to the `ROF`:

```text
game frames = (LoopEnd − Start) × TurretChargeAnimRate
```

[`Start`](/keys/start/) and [`LoopEnd`](/keys/loopend/) are settings of the `TurretAnim`. If `LoopEnd` isn't set, use [`End`](/keys/end/). If neither is set, use the number of frames. A building without a `TurretAnim` charges as if there were 12 frames.

A weapon with [`IsLaser=yes`](/keys/islaser/) normally uses up the charge when it fires. Any other weapon charges once and then fires at its `ROF` for as long as the building has a target.

### Charging animation

The building's `TurretAnim` can show how far a weapon with [`Charges=yes`](/systems/weapons/#charging-weapons) has charged:

```ini title="art.ini"
[SOMEBUILDING]
ChargeAnim=no           ; boolean, TurretAnim shows the charge
ActiveAnimTwo=          ; AnimType, the animation that can be replaced
```

```ini title="rules.ini"
[SOMEBUILDING]          ; BuildingType
TurretAnim=             ; AnimType
TurretAnimIsExclusive=no ; boolean, yes: TurretAnim only while charging or charged
```

With `ChargeAnim=yes`, the building shows the first frame of `TurretAnim` while it waits, and plays the others while it charges.

With `TurretAnimIsExclusive=yes`, `TurretAnim` is only visible while the building charges or is charged. During this time, it replaces [`ActiveAnimTwo`](/keys/activeanimtwo/).

## Suicide weapons

Instead of firing, a unit or building can self-destruct as soon as its target is in range:

```ini title="rules.ini"
[SOMEWEAPON]            ; WeaponType
Suicide=no              ; boolean
Range=0                 ; float, cells, less than the explosion radius
DeleteOnSuicide=no      ; boolean, it disappears without exploding

[SOMETECHNO]            ; TechnoType
Explodes=no             ; boolean, damages everything around it
```

The weapon itself does no damage. For an explosion, set [`Explodes=yes`](/keys/explodes/#scope-aircrafttype) on the unit. The damage of the explosion is based on the unit's full `Strength`, multiplied by its [`CollateralDamageCoefficient`](/keys/collateraldamagecoefficient/), and it uses the warhead of the unit's primary weapon.

This explosion reaches the cells next to the unit, unless the warhead has a [`CellSpread`](/systems/warheads/#explosion-radius) below `1.5`. For the unit to explode when its target is in the next cell, set `Range` to at least `1.34`, because the actual range of a weapon is normally a third of a cell shorter than `Range`.

The weapon still needs a `Projectile`, which determines what the unit can attack, and a `Warhead`.
