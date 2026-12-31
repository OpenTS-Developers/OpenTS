---
title: Superweapons
summary: "How to add superweapons and give them to players, how they charge, and the settings of the ion cannon, missiles and hunter-seekers."
category: superweapons-special
keys:
  - Action
  - AIIonCannonAPCValue
  - AIIonCannonBaseDefenseValue
  - AIIonCannonConYardValue
  - AIIonCannonEngineerValue
  - AIIonCannonHarvesterValue
  - AIIonCannonHelipadValue
  - AIIonCannonMCVValue
  - AIIonCannonPlugValue
  - AIIonCannonPowerValue
  - AIIonCannonTempleValue
  - AIIonCannonThiefValue
  - AIIonCannonWarFactoryValue
  - AuxBuilding
  - CameoSortOrder
  - ChargeToDrainRatio
  - ChargingVoice
  - Description
  - GDIHunterSeeker
  - HSBuilding
  - HunterSeeker
  - HunterSeekerAscentSpeed
  - HunterSeekerDescendProximity
  - HunterSeekerDescentSpeed
  - HunterSeekerDetonateProximity
  - HunterSeekerEmergeSpeed
  - ImpatientVoice
  - IonBeam
  - IonBlast
  - IonCannonDamage
  - IonCannonWarhead
  - IsPlug
  - IsPowered
  - IsTemple
  - ManualControl
  - NodHunterSeeker
  - NukeSilo
  - RechargeTime
  - RechargeVoice
  - SidebarImage
  - SuperWeapon
  - SuperWeapon2
  - SuspendVoice
  - Type
  - UseChargeDrain
  - WeaponType
related:
  - type: system
    id: drop-pods
  - type: system
    id: emp-pulse
  - type: system
    id: power
  - type: action
    id: TACTION_1_SPECIAL
  - type: action
    id: TACTION_FULL_SPECIAL
  - type: action
    id: TACTION_ACTIVATE_FIRESTORM
  - type: action
    id: TACTION_DEACTIVATE_FIRESTORM
---

## New superweapons

A superweapon charges for a while and is then ready to be used. It has a section of its own, and a building gives it to the player:

```ini title="rules.ini"
[SuperWeaponTypes]
7=SOMESUPERWEAPON       ; add new ones at the end of the list

[SOMESUPERWEAPON]       ; superweapon
Type=                   ; one of the types in the table, required
Action=None             ; ActionType, how the player chooses the target
RechargeTime=5          ; float, minutes at 15 fps

[SOMEBUILDING]          ; BuildingType
SuperWeapon=            ; superweapon, name of the section above
```

`Owner`, `TechLevel` and `Prerequisite` have no effect on a superweapon. The player gets it as soon as the building stands, so set them on the building. A superweapon has no price either.

`Type` determines what the superweapon does and what else it needs:

| `Type` | What it does | `Action` | Also needed |
| --- | --- | --- | --- |
| `IonCannon` | Hits a cell with the [ion cannon](/systems/superweapons/#ion-cannon) | `IonCannon` | |
| `MultiMissile` | Launches a [missile](/systems/superweapons/#missiles) | `Nuke` | A missile silo and a `WeaponType` |
| `ChemMissile` | The same, but can also [charge with veins](/systems/superweapons/#charging-with-veins) | `ChemBomb` | A missile silo and a `WeaponType` |
| `HunterSeeker` | Releases a [hunter-seeker](/systems/superweapons/#hunter-seekers) | `None` | A building from [`HSBuilding`](/keys/hsbuilding/) and a hunter-seeker for the side |
| `EMPulse` | Fires the [EMP cannon](/systems/emp-pulse/) | `EMPulse` | A building with [`EMPulseCannon=yes`](/keys/empulsecannon/) |
| `Firestorm` | Activates the [firestorm defense](/systems/laser-fences/) | `None` | [`UseChargeDrain=yes`](/systems/superweapons/#charge-drain-superweapons) and buildings with [`FirestormWall=yes`](/keys/firestormwall/) |
| `DropPod` | Lands infantry by [drop pod](/systems/drop-pods/) | `DropPod` | The infantry types `E1` and `E2` |

With `Action=None`, the superweapon is used as soon as the player clicks its cameo. With any other `Action`, the player then clicks a target on the map. **Each superweapon that needs a target also needs an `Action` that no other one uses,** or the click can fire the wrong one. For a second superweapon of any type except `EMPulse`, take one of the unused [actions](/reference/enums/cursor-action/), such as `DontUse4`:

```ini title="rules.ini"
[SuperWeaponTypes]
7=ORBITALSTRIKE

[ORBITALSTRIKE]         ; example, a second ion cannon
Name=Orbital Strike
Type=IonCannon
Action=DontUse4         ; not used by any other superweapon
RechargeTime=6
SidebarImage=IONCICON

[GATECH]                ; GDI Tech Center
SuperWeapon=ORBITALSTRIKE
```

## Buildings with superweapons

A building gives its superweapons to its owner as long as it stands. An [upgrade](/systems/base-adjacency/#upgrades) can do the same:

```ini title="rules.ini"
[SOMEBUILDING]          ; BuildingType
SuperWeapon=            ; superweapon
SuperWeapon2=           ; superweapon, a second one

[SOMESUPERWEAPON]       ; superweapon
AuxBuilding=            ; BuildingType, the player needs one of these too
IsPowered=yes           ; boolean, yes: stops during low power
```

A player with several of these buildings still has the superweapon only once, and it doesn't charge faster. When the last one is sold, captured or destroyed, the superweapon is lost with its charge. If the player who captures the building doesn't have the superweapon yet, it starts to charge from the beginning.

With `IsPowered=yes`, the superweapon stops charging and can't be used during [low power](/systems/power/#low-power), or while all buildings that give it are switched off. After that, it normally continues where it stopped. An EMP only stops it by causing low power.

## Charge-drain superweapons

The player can turn the [firestorm defense](/systems/laser-fences/) on and off by clicking its cameo. While it is active, it uses up its charge:

```ini title="rules.ini"
[SOMESUPERWEAPON]       ; superweapon
Type=                   ; Firestorm, the only type that this works for
UseChargeDrain=no       ; boolean, yes: stays active until the charge runs out
RechargeTime=5          ; float, minutes at 15 fps

[General]
ChargeToDrainRatio=3    ; float, above 0, higher stays active longer
```

The wall itself is made of buildings with [`FirestormWall=yes`](/keys/firestormwall/). With a full charge, the superweapon can stay active for `RechargeTime` × `ChargeToDrainRatio`, or less if the firestorm walls are hit.

When the player turns it off early, the rest of the charge isn't lost: the superweapon charges on from there and can be activated again immediately. When the charge runs out, the superweapon turns off and has to charge completely before the player can use it again.

## Charging with veins

A chemical missile can charge with the [veins](/systems/veins/) that the player's vein harvesters collect:

```ini title="rules.ini"
[SOMESUPERWEAPON]       ; superweapon
Type=                   ; ChemMissile, the only type that this works for
ManualControl=no        ; boolean, yes: only charges with veins
IsPowered=yes           ; boolean, set it to no, so that low power can't stop it
RechargeTime=5          ; float, minutes at 15 fps, after the harvesting

[General]
WeedCapacity=0          ; integer, veins needed for a missile, set it above 0
```

When the player has collected `WeedCapacity` veins, the storage is full. It is then emptied, and the missile charges for its `RechargeTime`. Set a short time, because the charge starts again from the beginning if the storage is full before the missile is ready.

While the missile is ready, the vein harvesters can fill the storage for the next one, which then starts to charge right after the launch.

The missile also needs a [silo and a weapon](/systems/superweapons/#missiles).

## Cameo and EVA

These settings change what the player sees and hears:

```ini title="rules.ini"
[SOMESUPERWEAPON]       ; superweapon
Name=                   ; string, in the tooltip
Description=            ; string, in the tooltip below the name
SidebarImage=           ; filename, without .SHP, default is the section name
CameoSortOrder=0        ; integer, lower comes first with SidebarSorting=yes
ChargingVoice=          ; VoxType, when it starts to charge
RechargeVoice=          ; VoxType, when it is ready
ImpatientVoice=         ; VoxType, clicked while it is charging
SuspendVoice=           ; VoxType, clicked while it is on hold
```

Only the owner of the superweapon hears these messages. The cameo shows a clock while the superweapon charges, and one of these texts:

| Text | When |
| --- | --- |
| "Ready" | It can be used. For a hunter-seeker, the text is "Release" |
| "On Hold" | It has stopped because of [low power or switched-off buildings](/systems/superweapons/#buildings-with-superweapons) |
| "Charging..." | It is a [charge-drain superweapon](/systems/superweapons/#charge-drain-superweapons) and charges. Others have no text during this time |
| "Activated" | It is a charge-drain superweapon and active |

## Superweapons from triggers and crates

In a map, a house can get a superweapon without the building that normally gives it:

- [Add 1-time special weapon...](/mapping/actions/taction-1-special/) gives a superweapon that is ready immediately and can be used once. The [missile crate](/systems/crates/#contents) does the same with a missile.
- [Add repeating special weapon...](/mapping/actions/taction-full-special/) gives a superweapon that charges again after each use, even without a building or enough power.

If the house already has the superweapon, the first action and the crate have no effect. The second one makes sure that it isn't lost with its building.

A hunter-seeker still needs a building from [`HSBuilding`](/keys/hsbuilding/), and a repeating missile needs a [silo](/systems/superweapons/#missiles). A 1-time missile comes from the edge of the map instead. It is always the missile of the weapon `[MultiLauncher]`, or of `[ChemLauncher]` if it is a chemical one. If this weapon is missing, the game can crash. The [EMP cannon](/systems/emp-pulse/) only works with the repeating action.

Both actions use the position in `[SuperWeaponTypes]` as the number, counted from `0`. Add new superweapons at the end of the list, or existing triggers give the wrong ones. Superweapons from `firestrm.ini` come after all those from `rules.ini`, so a new one in `rules.ini` changes their numbers too.

[Ion-cannon strike...](/mapping/actions/taction-ion-cannon/), [Nuke strike...](/mapping/actions/taction-multi-missile/) and [Chem-missile strike...](/mapping/actions/taction-chem-missile/) hit a waypoint directly, without any superweapon or building.

## AI superweapons

The AI only builds the building of a superweapon if it is in its [base plan](/systems/ai-base-building/), which normally needs [`AIBuildThis=yes`](/keys/aibuildthis/).

It uses a superweapon soon after it is ready, if it has an [enemy](/systems/base-attacked/#enemies). In skirmish and multiplayer games, it chooses its enemy itself.

In missions, a house has no enemy until somebody attacks it, for example. It also needs an [`IQ`](/keys/iq/) at least as high as [`SuperWeapons`](/keys/superweapons/) in `[IQ]`.

Houses with [`MultiplayPassive=yes`](/keys/multiplaypassive/) normally don't use their superweapons.

| `Type` | Target of the AI |
| --- | --- |
| `IonCannon` | The unit or building with the highest [value](/systems/superweapons/#ai-ion-cannon-targets) |
| `MultiMissile`, `ChemMissile` | The enemy's building in the area with the highest threat, which comes from [`ThreatPosed`](/keys/threatposed/) of the units and buildings there |
| `HunterSeeker` | None, the [hunter-seeker](/systems/superweapons/#hunter-seekers) finds one itself |
| `DropPod` | A place near its own base |
| `EMPulse`, `Firestorm` | Never used |

In a map, the trigger action [Activate Firestorm Defense](/mapping/actions/taction-activate-firestorm/) turns on the firestorm walls of the AI.

## Missiles

A missile silo launches a missile at the cell that the player chooses. The missile is the projectile of a weapon:

```ini title="rules.ini"
[SOMESUPERWEAPON]       ; superweapon
Type=                   ; MultiMissile or ChemMissile
Action=None             ; ActionType, normally Nuke or ChemBomb
WeaponType=             ; WeaponType, required

[SOMEBUILDING]          ; BuildingType
NukeSilo=no             ; boolean, yes: launches the missiles
SuperWeapon=            ; superweapon, the one above
SuperWeapon2=           ; superweapon, for a second missile

[SOMEWEAPON]            ; WeaponType
Projectile=             ; BulletType, required
Warhead=                ; WarheadType, required
Damage=0                ; integer
Speed=0                 ; integer, up to 100, top speed, set it to 16 or more
```

The missile starts straight up, so give it a [homing projectile](/systems/projectile-flight/#homing-projectiles) that then turns toward the target. When it is launched, EVA warns all other players.

If the player has the superweapon but no silo for it, the charge is lost and no missile is launched. Only the 1-time missiles from triggers and crates don't need a silo.

A silo launches one missile at a time. If the player launches a second missile before the first one has left its silo, the first one is lost, or flies to the second target if the two come from different silos.

## Ion cannon

An ion cannon hits the chosen cell immediately. These settings apply to all superweapons with [`Type=IonCannon`](/keys/type/#scope-superweapontype), and to the trigger action [Ion-cannon strike...](/mapping/actions/taction-ion-cannon/):

```ini title="rules.ini"
[CombatDamage]
IonCannonDamage=700     ; integer, set it above 0
IonCannonWarhead=       ; WarheadType, required

[AudioVisual]
IonBeam=                ; AnimType, the beam
IonBlast=               ; AnimType, the explosion on land
SplashList=             ; list of AnimTypes, the last one is for water
```

The strike normally does damage in the target cell and the eight cells around it, like any other [explosion](/systems/warheads/#explosion-damage). It also damages the player's own and allied units and buildings. Nobody gets experience for what it destroys.

Infantry and vehicles near the target usually stop for a moment while the shock wave passes.

## AI ion cannon targets

When the AI [uses an ion cannon](/systems/superweapons/#ai-superweapons), it fires at the unit or building of its current enemy that has the highest value. If several have the same value, it picks one of them at random. You can set the value of these targets:

```ini title="rules.ini"
[General]
AIIonCannonConYardValue=     ; list of integers, Factory=BuildingType
AIIonCannonWarFactoryValue=  ; list of integers, Factory=UnitType
AIIonCannonPowerValue=       ; list of integers, buildings with Power above 0
AIIonCannonBaseDefenseValue= ; list of integers, IsBaseDefense=yes
AIIonCannonPlugValue=        ; list of integers, IsPlug=yes
AIIonCannonTempleValue=      ; list of integers, IsTemple=yes
AIIonCannonHelipadValue=     ; list of integers, HoverPad=yes
AIIonCannonEngineerValue=    ; list of integers, infantry with Engineer=yes
AIIonCannonThiefValue=       ; list of integers, VehicleThief=yes
AIIonCannonHarvesterValue=   ; list of integers, vehicles with Harvester=yes
AIIonCannonMCVValue=         ; list of integers, deploys into a BuildConst entry
AIIonCannonAPCValue=         ; list of integers, vehicles with Passengers

[SOMEBUILDING]          ; BuildingType
IsPlug=no               ; boolean, yes: uses AIIonCannonPlugValue
IsTemple=no             ; boolean, yes: uses AIIonCannonTempleValue
```

Each list has three values: for the hard, the normal and the easy [AI](/systems/difficulty/), in this order. Always set all three, even in a map, or the game can crash.

If several of these lines fit a target, the first one in this order is used.

The settings only apply to targets with low health, which means at most [`IonCannonDamage`](/keys/ioncannondamage/). All other values are fixed:

| Target | Low health | More health |
| --- | --- | --- |
| Building | Its setting, or `4` if none fits | `3` |
| Infantry or vehicle | Its setting, or `2` if none fits | `1` |
| Aircraft on the ground | `1` | `1` |

So with a value below `3`, a nearly destroyed Construction Yard is less important to the AI than any building with more health than `IonCannonDamage`. With `0`, a target with low health is only attacked if there is nothing else, and with a negative value normally never.

A cloaked target gets a random value instead, which can be higher than all others.

Units in the air are normally never targets.

## Hunter-seekers

A superweapon with [`Type=HunterSeeker`](/keys/type/#scope-superweapontype) launches a hunter-seeker, which flies to a random enemy unit or building and explodes there. It appears next to one of the player's buildings:

```ini title="rules.ini"
[SpecialWeapons]
HSBuilding=             ; list of BuildingTypes, where they can appear

[SOMESIDE]              ; side from [Sides]
HunterSeeker=           ; UnitType, the hunter-seeker of this side

[General]
GDIHunterSeeker=        ; UnitType, older setting for the first side
NodHunterSeeker=        ; UnitType, older setting for the second side
```

The building with the [`SuperWeapon`](/keys/superweapon/) doesn't have to be in `HSBuilding` itself.

If the player has no building from `HSBuilding`, or no hunter-seeker is set for their side, the superweapon is used up without launching anything.

### Hunter-seeker vehicles

A hunter-seeker is a vehicle with the [locomotor](/systems/locomotors/#choosing-a-locomotor) of aircraft. With these settings, it chooses its target and flies there automatically:

```ini title="rules.ini"
[SOMEVEHICLE]           ; UnitType
HunterSeeker=no         ; boolean, yes: explodes at a random target
Locomotor=              ; has to be {4A582746-9839-11D1-B709-00A024DDAFD1}
Speed=0                 ; integer, up to 100, set it above 0
Primary=                ; WeaponType, required, for the explosion
Selectable=yes          ; boolean, no: players can't give it another target

[SOMEWEAPON]            ; WeaponType, the one in Primary
Damage=0                ; integer, set it above 0
Range=0                 ; float, cells, set it below 1
Projectile=             ; BulletType, required, but never visible
Warhead=                ; WarheadType, required

[General]
HunterSeekerEmergeSpeed=0       ; integer, leptons per frame, set it above 0
HunterSeekerAscentSpeed=0       ; integer, leptons per frame, set it above 0
HunterSeekerDescentSpeed=0      ; integer, leptons per frame, set it above 0
HunterSeekerDescendProximity=0  ; integer, leptons, set it above 0
HunterSeekerDetonateProximity=0 ; integer, leptons, set it above 0
```

A hunter-seeker never fires the weapon. But with a long `Range`, it doesn't take off if its target is already within this range.

Set `HunterSeekerDetonateProximity` lower than `HunterSeekerDescendProximity`, or hunter-seekers explode before they dive.

The target takes the full `Damage` of the primary weapon, regardless of its armor type. Everything around the hunter-seeker is damaged by a normal explosion with the weapon's `Damage` and `Warhead`. Set `Damage` to at least the `Strength` of the hunter-seeker, or it can survive and attack again.

The target can be anywhere on the map, even if it is cloaked. Hunter-seekers never choose units and buildings with [`LegalTarget=no`](/keys/legaltarget/#scope-aircrafttype) or [`Invisible=yes`](/keys/invisible/), or harvesters during the [harvester truce](/systems/harvesting/#harvester-truce). If the target is destroyed before the hunter-seeker arrives, it chooses another one.

In missions, hunter-seekers attack anyone who isn't an ally, including civilians. In skirmish and multiplayer, a player's hunter-seekers only attack neutral units and buildings if there are no other enemies left, and an AI's hunter-seekers normally attack its current enemy.

[Ion storms](/systems/ion-storms/) don't stop hunter-seekers. Active [firestorm walls](/systems/laser-fences/) destroy them, unless they have [`IgnoresFirestorm=yes`](/keys/ignoresfirestorm/#scope-aircrafttype).
