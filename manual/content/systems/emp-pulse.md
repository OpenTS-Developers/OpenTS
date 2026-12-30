---
title: EMP
summary: "How to make weapons, EMP cannons and vehicles that cause an EMP, what it affects and what stops working."
category: weapons-projectiles
keys:
  - Damage
  - EMEffect
  - EMPulseCannon
  - EMPulseSparkles
  - ImmuneToEMP
  - IsMobileEMP
  - MaxCharge
  - Spread
  - StartCharge
related:
  - type: action
    id: TACTION_DO_EXPLOSION
---

An EMP disables vehicles, cyborgs and buildings around it for a while. Aircraft crash if they are taking off or landing close to the ground. There are three ways to cause an EMP:

- a [weapon](/systems/emp-pulse/#emp-weapons) of a unit or building
- an [EMP cannon](/systems/emp-pulse/#emp-cannon), which is a building with a superweapon
- a [vehicle](/systems/emp-pulse/#mobile-emp) that causes an EMP around itself when it deploys

In a mission, the trigger action [Do Explosion At](/mapping/actions/taction-do-explosion/) with the weapon `EMPulseWeapon` causes both an EMP and a normal explosion. The `Damage` of the weapon is the duration of the EMP in frames and the damage of the explosion.

## EMP weapons

The projectile of a normal weapon can cause an EMP where it explodes. The shot then does no damage:

```ini title="rules.ini"
[SOMEWEAPON]            ; WeaponType
Damage=0                ; integer, frames, set it above 0, duration of the EMP
Range=0                 ; float, cells, set it above 0
Projectile=             ; BulletType, required
Warhead=                ; WarheadType, required, the section below

[SOMEWARHEAD]           ; WarheadType, registered in [Warheads]
EMEffect=no             ; boolean, yes: causes an EMP
Spread=1                ; integer, cells, radius of the EMP
```

Anything that increases a unit's [damage](/keys/damage/#scope-weapontype), such as a firepower crate or the `FIREPOWER` [ability](/systems/veterancy/#abilities), also makes its EMPs last longer. These bonuses don't count for EMP cannons and mobile EMPs.

## EMP cannon

An EMP cannon is a building with a superweapon. When the player chooses a target for the superweapon, the cannon fires its primary weapon at it:

```ini title="rules.ini"
[SuperWeaponTypes]
2=EMPulseSpecial        ; only one EMP superweapon can be used

[EMPulseSpecial]        ; SuperWeaponType
Type=                   ; set it to EMPulse
Action=                 ; set it to EMPulse

[SOMEBUILDING]          ; BuildingType
EMPulseCannon=no        ; boolean, yes: fires the EMP
SuperWeapon=            ; SuperWeaponType, set it to EMPulseSpecial
Primary=                ; WeaponType, required

[SOMEWEAPON]            ; WeaponType
Damage=0                ; integer, frames, set it above 0, duration of the EMP
Range=0                 ; float, cells, rounded down, set it to 2 or more
Projectile=             ; BulletType, required, with ROT=0
Warhead=                ; WarheadType, required
Lobber=no               ; boolean, yes: high arc, no: flat arc
Report=                 ; list of VocTypes, set at least one

[SOMEWARHEAD]           ; WarheadType, registered in [Warheads]
EMEffect=no             ; boolean, yes: causes an EMP
Spread=1                ; integer, cells, radius of the EMP
```

The weapon's `Speed`, `ROF`, `Burst` and `Anim` have no effect.

If the player has several cannons, the one nearest to the target fires. The target has to be in range of this cannon, or the cursor changes and a click has no effect. The next cannon takes over if the nearest one is switched off, disabled by an EMP, or stopped by [low power](/systems/power/#buildings-that-need-power).

Different types of EMP cannons can share the superweapon. If several superweapons have `Action=EMPulse`, only the first one in `[SuperWeaponTypes]` can be used. The EMP superweapon charges like any other [superweapon](/systems/superweapons/).

The AI never uses this superweapon. If a trigger gives it to the player for a single use, it is used up without firing.

## Mobile EMP

A mobile EMP is a vehicle that causes an EMP around itself when the player deploys it. After that, it has to charge again, unless `MaxCharge` is `0`:

```ini title="rules.ini"
[SOMEVEHICLE]           ; UnitType
IsMobileEMP=no          ; boolean
MaxCharge=0             ; integer, frames, 0 or more, time to charge
StartCharge=0           ; integer, frames, 0 or more, charge of a new vehicle
PipScale=               ; Charge: shows the charge, set MaxCharge above 0

[Weapons]
1=MobileEMPulseWeapon   ; or the game doesn't read its section

[MobileEMPulseWeapon]   ; WeaponType, always with this name
Damage=0                ; integer, frames, set it above 0, duration of the EMP
Projectile=             ; BulletType, required, but never visible
Warhead=                ; WarheadType, required

[SOMEWARHEAD]           ; WarheadType, registered in [Warheads]
EMEffect=no             ; boolean, yes: causes an EMP
Spread=1                ; integer, cells, radius of the EMP
```

All mobile EMPs use this weapon, so they have the same duration and radius. Its `Range`, `ROF`, `Speed` and `Report` have no effect.

The vehicle can only deploy when it is fully charged. It doesn't charge while it is disabled by another EMP. Its own EMP doesn't disable it.

Don't set [`DeploysInto`](/keys/deploysinto/), [`Passengers`](/keys/passengers/), `Harvester=yes` or `Weeder=yes` on the vehicle, because these replace the EMP when it deploys.

With [`DeployToFire=yes`](/keys/deploytofire/) and a `Primary` weapon, the vehicle also causes an EMP when it attacks, if it is charged. It never fires its primary weapon, but drives until the target is within the range of this weapon. Set this range one or two cells below the `Spread` of the EMP, so that the EMP reaches the target. Without `DeployToFire=yes`, the AI doesn't use the EMP by itself.

## Affected units

An EMP only affects units and buildings that are within its radius at this moment, not those that enter the area later. This includes the units and buildings of its owner and allies, even with [`AffectsAllies=no`](/keys/affectsallies/). To make a unit or building immune:

```ini title="rules.ini"
[SOMETECHNO]            ; TechnoType
ImmuneToEMP=no          ; boolean, default is yes with IsCoreDefender=yes
```

| Unit or building | Effect of the EMP |
| --- | --- |
| Vehicles, except visceroids | Disabled, even underground |
| Infantry with [`Cyborg=yes`](/keys/cyborg/) | Disabled |
| All other infantry | None |
| Aircraft on the ground | Disabled |
| Aircraft that are taking off or landing | Crash with their passengers when they are less than one height level above the ground |
| Aircraft and jumpjets in the air | None |
| Buildings | Disabled if their center is within the radius |
| [Limpet mines](/systems/deploying/#limpet-drones) | Destroyed |

Units in the same cell as a building are not disabled, such as a harvester in a refinery or a vehicle on a service depot. Units on a bridge aren't disabled either. Only those below it are.

The `Verses` of the warhead don't change the duration and don't make anything immune.

## Disabled units and buildings

A disabled unit can't move, attack or deploy until the EMP is over. A second EMP replaces the remaining time with its own duration, even if that is shorter.

- Vehicles that are driving stop in the next cell. They may need a new order afterward.
- [Hover units](/systems/locomotors/#ion-storms-and-emp) sink to the ground. Above water, they are usually destroyed.
- [Subterranean units](/systems/locomotors/#subterranean-units) that are underground normally surface at the nearest possible place. If there is none, they are destroyed.
- Cloaked units [uncloak](/systems/cloaking/) and can't cloak again until the EMP is over, except in the field of a cloak generator or with the ability `CLOAK`.

| Building | During the EMP |
| --- | --- |
| Defense, EMP cannon | Can't fire |
| Radar | Goes off, unless another radar building works or the map has [`FreeRadar=yes`](/keys/freeradar/) |
| Laser fence, cloak field, sensors | Stop |
| Spotlight, light post | Goes out |
| [Cash production](/systems/produce-cash/) | Pauses with `Powered=yes` |
| Deployed vehicle | Can't undeploy |

Unlike a [switched-off building](/systems/power/#switched-off-buildings), a disabled one still produces and uses power. Factories, service depots, refineries and the charging of superweapons usually work as before, and the player can sell or repair the building as usual.

The player can't switch on a disabled building. If it was switched off before the EMP, it is still off afterward.

## Animation

An animation shows which units are disabled:

```ini title="rules.ini"
[AudioVisual]
EMPulseSparkles=        ; AnimType, required
```

```ini title="art.ini"
[SOMEANIM]              ; AnimType, the one in EMPulseSparkles
LoopCount=0             ; integer, -1: plays until the EMP is over
```

Buildings only have this animation if they are one of the [special types](/systems/deploying/#special-types) of deployed vehicles.
