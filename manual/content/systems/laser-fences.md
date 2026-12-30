---
title: Firestorm defense
summary: "How to make a firestorm wall and its generator, what the active wall destroys or lets through, and how long it stays active."
category: buildings-economy
keys:
  - ChargeToDrainRatio
  - DamageToFirestormDamageCoefficient
  - DefaultFirestormExplosionSystem
  - FirestormActiveAnim
  - FirestormAirAnim
  - FirestormGroundAnim
  - FirestormIdleAnim
  - FirestormWall
  - FirestormWarhead
  - GDIFirestormGenerator
  - GuardRange
  - IgnoresFirestorm
  - IsPowered
  - RechargeTime
  - SuperWeapon
  - Type
  - UseChargeDrain
related:
  - type: system
    id: walls-and-gates
  - type: system
    id: power
  - type: system
    id: emp-pulse
  - type: system
    id: superweapons
  - type: action
    id: TACTION_ACTIVATE_FIRESTORM
  - type: action
    id: TACTION_DEACTIVATE_FIRESTORM
---

The firestorm defense is a superweapon that the player switches on and off. While it is on, the player's firestorm walls are active: they block ground units, stop projectiles, and destroy units that fly over them, even the owner's and allied ones.

## Setup

The player builds the wall section by section. Another building, the generator, gives the superweapon that switches all sections on and off together:

```ini title="rules.ini"
[SOMEWALL]              ; BuildingType, one section, foundation 1x1
FirestormWall=no        ; boolean, don't set Wall=yes on the same building

[SOMEGENERATOR]         ; BuildingType
SuperWeapon=            ; SuperWeaponType, required, the one below

[SuperWeaponTypes]
3=FirestormSpecial      ; only one with Type=Firestorm

[FirestormSpecial]      ; SuperWeaponType
Type=                   ; set it to Firestorm
UseChargeDrain=no       ; boolean, set it to yes, or you can't switch it off
```

The player clicks on the cameo to switch the wall on, and again to switch it off. The other settings of the superweapon, such as its cameo, work as for any other [superweapon](/systems/superweapons/).

Use the same superweapon for all sides. If there are several with `Type=Firestorm`, damage only shortens the time of the first one in `[SuperWeaponTypes]`.

While the wall is active, ground units can't enter it, regardless of who owns them. Only subterranean units can pass below it. While it is off, all units can walk and drive through it, even enemies, and the sections can be damaged like any other building.

## Wall sections

When a player places a section in line with another one, the game fills the gap between them for free:

```ini title="rules.ini"
[SOMEWALL]              ; BuildingType with FirestormWall=yes
GuardRange=0            ; float, cells, 2 or more to fill gaps
```

This works like the [gaps of other walls](/systems/walls-and-gates/#filling-gaps). On a map, place every section, because the game only fills gaps when a player builds the wall.

Don't give the section a [`Buildup`](/keys/buildup/). Without one, players can only sell it while the wall is off, and there is no refund. With one, they can sell it even while the wall is active, and normally get a refund even for the sections that were free. To prevent selling, set [`Unsellable=yes`](/keys/unsellable/).

## Units

When the wall is switched on, it normally destroys all units on the ground in its cells, and those that are just moving into one. While it is active, it also destroys aircraft and jumpjets that fly over it, at any height:

```ini title="rules.ini"
[SOMETECHNO]            ; InfantryType, UnitType or AircraftType
IgnoresFirestorm=no     ; boolean, yes: survives, except flying jumpjets

[CombatDamage]
FirestormWarhead=       ; WarheadType, its InfDeath is used for infantry
DefaultFirestormExplosionSystem=  ; ParticleSystemType, explosion, required
```

This includes the owner's and allied units, and units that are immune to damage.

## Projectiles

An active wall stops projectiles that get into its cells, at any height. They disappear without exploding. This includes the missiles of superweapons.

```ini title="rules.ini"
[SOMEPROJECTILE]        ; BulletType
IgnoresFirestorm=no     ; boolean, yes: gets through, not with Inviso=yes
```

Projectiles of the wall's owner normally get through, but projectiles of allies don't.

The shots of [lasers](/keys/islaser/) are stopped too, although the beam is still drawn up to the target. The flames of weapons with [`UseFireParticles=yes`](/keys/usefireparticles/) and the [`AmbientDamage`](/keys/ambientdamage/) of railguns and sonic weapons get through.

## Duration

The wall stays active until the charge of its superweapon is used up. After that, the superweapon has to charge again:

```ini title="rules.ini"
[FirestormSpecial]      ; SuperWeaponType
RechargeTime=5          ; float, minutes at 15 fps, above 0

[General]
ChargeToDrainRatio=3    ; float, above 0, active time per charge time
DamageToFirestormDamageCoefficient=.1 ; float, frames per point of damage
```

With a full charge and without damage, the wall stays active for `RechargeTime` × `ChargeToDrainRatio`. If the player switches it off earlier, the rest of the [charge](/systems/superweapons/) isn't lost. `ChargeToDrainRatio` applies to all superweapons with [`UseChargeDrain=yes`](/keys/usechargedrain/).

An active section can't be damaged or destroyed. Instead, the damage shortens the time that is left. Projectiles that the wall stops don't cost any time, but explosions next to it and weapons that get through do.

## Switching off

The wall also goes off when the player has low power or loses the generator:

```ini title="rules.ini"
[FirestormSpecial]      ; SuperWeaponType
IsPowered=yes           ; boolean, no: stays active during low power
UseChargeDrain=no       ; boolean, set it to yes

[General]
GDIFirestormGenerator=  ; BuildingType, optional
```

With `IsPowered=yes`, this happens during [low power](/systems/power/), and when no building with the superweapon is [switched on](/systems/power/#switching-buildings-off). The whole charge is lost, and the superweapon only starts to charge again when there is enough power and a generator is on.

When the last building with the superweapon is destroyed, sold or captured, the player loses the superweapon and the wall goes off, even with `IsPowered=no`.

With `GDIFirestormGenerator`, the wall also goes off when the last working building of that type is destroyed, sold or switched off, even if another building still gives the superweapon.

An [EMP](/systems/emp-pulse/) doesn't switch the wall off, even if it hits the generator.

## Animations

These animations appear on the active wall, and where it stops something:

```ini title="rules.ini"
[AudioVisual]
FirestormActiveAnim=    ; AnimType, required, while the wall is active
FirestormIdleAnim=      ; AnimType, required, from time to time
FirestormGroundAnim=    ; AnimType, required, stops something near the ground
FirestormAirAnim=       ; AnimType, required, stops something in the air
```

The first two only appear on ends, corners, junctions and single sections. Don't set [`SpecialAnim`](/keys/specialanim/) or [`SpecialAnimTwo`](/keys/specialanimtwo/) on the wall, or `FirestormActiveAnim` and `FirestormIdleAnim` may be missing.

For the sound of the wall, set the [`Report`](/keys/report/#scope-animtype) of these animations.

## Wall artwork

The SHP file of a section needs 48 frames, followed by their shadows in the same order:

| Frames | What they show |
| --- | --- |
| `0` to `15` | The wall while it is off, with different connections |
| `16` to `31` | Never shown, but they have to be in the file |
| `32` to `47` | The active wall, with the same connections as the first row |

The connections have the same order as for [other walls](/systems/walls-and-gates/#wall-artwork), so frames `5` and `37` are part of a wall from north to south. There are no frames for damaged sections.

## Missions

The AI never switches its firestorm defense on. In a mission, the trigger action [Activate Firestorm Defense](/mapping/actions/taction-activate-firestorm/) can do this, even if the AI has no generator. The wall of the AI then has no time limit. It goes off with [Deactivate Firestorm Defense](/mapping/actions/taction-deactivate-firestorm/). If the AI has a generator, low power or the loss of the generator can [switch it off](/systems/laser-fences/#switching-off) too.

Before you destroy a section with the trigger action [Destroy attached building](/mapping/actions/taction-destroy-object/), switch the wall off, or the game hangs.
