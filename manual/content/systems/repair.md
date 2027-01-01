---
title: Repair and healing
summary: "How units and buildings are repaired or healed, and how infantry is promoted in an armory."
category: buildings-economy
keys:
  - Ammo
  - Armory
  - ConditionYellow
  - Cost
  - EliteAbilities
  - Hospital
  - IRepairRate
  - IRepairStep
  - ManualReload
  - Mechanic
  - OmniHealer
  - RepairBay
  - RepairPercent
  - RepairRate
  - RepairStep
  - Repairable
  - SelfHealCap
  - SelfHealRate
  - SelfHealStep
  - SelfHealing
  - SelfHealingCap
  - SelfHealingRate
  - SelfHealingStep
  - Strength
  - TiberiumHeal
  - URepairRate
  - UnitRepair
  - VeteranAbilities
  - VeteranCap
related:
  - type: system
    id: ai-base-building
  - type: system
    id: veterancy
  - type: internal
    id: radio
  - type: command
    id: ToggleRepair
---

Some ways to repair buildings and units share settings, and the names don't always show which ones they use:

| Way to repair or heal | Health per step | Time between two steps | Cost |
| --- | --- | --- | --- |
| [Building repair](/systems/repair/#building-repair) | `RepairStep` | `RepairRate` | Depends on `RepairPercent` |
| [Service depot](/systems/repair/#service-depots) | `RepairStep` | `URepairRate` | Depends on `RepairPercent` |
| [Hospital](/systems/repair/#hospitals) | `IRepairStep` | `IRepairRate` | Free |
| [Self-healing](/systems/repair/#self-healing) | `SelfHealingStep` | `SelfHealingRate` | Free |
| [Tiberium](/systems/tiberium/), for units that heal on it | `IRepairStep` for infantry, `RepairStep` for others | `TiberiumHeal` in `[General]` | Free |
| [Healing weapon](/systems/repair/#healing-weapons) | `Damage` of the weapon | `ROF` of the weapon | Free |

## Building repair

In [Repair Mode](/commands/togglerepair/), a building regains health in steps, and each step costs credits:

```ini title="rules.ini"
[SOMEBUILDING]          ; BuildingType
Repairable=yes          ; boolean

[General]
RepairStep=5            ; integer, health per step, at least 1
RepairRate=.016         ; float, minutes at 15 fps between steps, .0012 or more
RepairPercent=.25       ; float, cost of a full repair, share of Cost
```

Faster repairs normally cost about the same in total.

If the player can't pay for a step, the repair ends, and they have to click the building again. The AI [repairs its buildings](/systems/ai-base-building/#ai-building-repair) automatically.

Vehicles and aircraft need a [service depot](/systems/repair/#service-depots) or a unit with a [healing weapon](/systems/repair/#healing-weapons). Only such a unit can also repair buildings with [`UndeploysInto`](/keys/undeploysinto/), such as deployed artillery, except for Construction Yards.

## Service depots

A service depot repairs vehicles and aircraft of its owner and allies, one at a time:

```ini title="rules.ini"
[SOMEBUILDING]          ; BuildingType
UnitRepair=no           ; boolean, needs an odd-sized Foundation, such as 3x3

[General]
URepairRate=.016        ; float, minutes at 15 fps between two steps
RepairBay=              ; BuildingType with UnitRepair=yes, always set one
```

Each step restores [`RepairStep`](/keys/repairstep/) health. The cost depends on [`RepairPercent`](/keys/repairpercent/) and the unit's `Cost`, as with buildings. The owner of the unit pays, even at an ally's service depot. Without enough credits, the unit stays there, and the repair continues when there are enough.

If the service depot is busy, other units wait near it. A repaired unit normally goes to the rally point of the service depot if it can get there, or to a free cell next to the building.

Low power doesn't stop a service depot, even with [`Powered=yes`](/keys/powered/), but no unit can enter while it is switched off.

A service depot first [reloads vehicles](/systems/weapons/#ammo) with `ManualReload=yes` and removes limpet drones, both for free. Players can also [sell](/systems/production/) a vehicle or aircraft that is standing on it.

Damaged vehicles of the AI that are on guard drive to a service depot of their owner by themselves if one is within about 28 cells, except harvesters.

## Hospitals

A hospital heals infantry of its owner and allies to full health, one at a time and for free:

```ini title="rules.ini"
[SOMEBUILDING]          ; BuildingType
Hospital=no             ; boolean
Ammo=-1                 ; integer, infantry units it can heal, -1 is unlimited
PipScale=none           ; PipScaleType, Ammo shows how many it can still heal

[General]
IRepairStep=1           ; integer, health per step
IRepairRate=.016        ; float, minutes at 15 fps between two steps
```

`Ammo` goes down by 1 whenever infantry enters, and never goes up again. At `0`, nobody can enter anymore.

If the hospital is busy, other infantry waits next to it and enters one after another. Healed infantry goes to the rally point of the hospital, if it has one. When you place a hospital on a map, leave free cells around it, because infantry that has no room to come out is lost.

Low power doesn't stop a hospital, but nobody can enter while it is switched off. The AI doesn't send its infantry there by itself.

## Armories

An armory promotes infantry of its owner and allies, one at a time. It doesn't heal them:

```ini title="rules.ini"
[SOMEBUILDING]          ; BuildingType
Armory=no               ; boolean

[General]
VeteranCap=1            ; float, highest rank, 1 is veteran, 2 is elite
IRepairRate=.016        ; float, minutes at 15 fps, higher is slower

[Repair]
Rate=.016               ; float, minutes at 15 fps, higher is slower
```

Regular and veteran infantry is promoted directly to elite if [`VeteranCap`](/keys/veterancap/) is `2` or more. With the default, regular infantry becomes veteran, and veterans don't get promoted.

A promotion takes much longer than a healing step in a hospital, although both use `IRepairRate`:

```text
steps     = IRepairRate × 900, rounded up, at least 1
promotion = about steps × Rate, in minutes at 15 fps
```

To change the time in the armory without changing hospitals much, use `Rate`. In hospitals and service depots, it mainly changes the short wait before the first step.

To limit how many infantry units an armory can promote, set `Ammo` as for a [hospital](/systems/repair/#hospitals). Infantry also waits and comes out as at a hospital, so leave free cells around the armory too. The AI doesn't send its infantry there by itself.

## Self-healing

A unit or building can heal itself, free of charge:

```ini title="rules.ini"
[SOMETECHNO]            ; TechnoType
SelfHealing=no          ; boolean
SelfHealingStep=        ; integer, health per step, default is SelfHealStep
SelfHealingRate=        ; float, minutes at 15 fps, default is SelfHealRate
SelfHealingCap=         ; float, share of full health, default is SelfHealCap
```

By default, it stops healing as soon as its health is above yellow ([`ConditionYellow`](/keys/conditionyellow/)). Set `SelfHealingCap=100%` to let it heal completely.

To turn on self-healing with a promotion, set the ability `SELF_HEAL` in [`VeteranAbilities`](/keys/veteranabilities/) or [`EliteAbilities`](/keys/eliteabilities/) instead of `SelfHealing`. The other three settings work the same way.

### Global defaults

The settings that start with `SelfHeal` instead of `SelfHealing` are the defaults for all units and buildings:

```ini title="rules.ini"
[General]
SelfHealStep=1          ; integer, health per step
SelfHealRate=           ; float, minutes at 15 fps, default is RepairRate
SelfHealCap=            ; float, share of full health, default ConditionYellow
```

Units and buildings that [heal themselves](/systems/repair/#self-healing) use each of them if they don't have their own value for it.

## Healing weapons

A weapon with negative `Damage` normally heals its target. Infantry and vehicles with a healing weapon look for damaged units of their owner and allies instead of enemies, and heal them completely:

```ini title="rules.ini"
[SOMEUNIT]              ; InfantryType or UnitType
Primary=                ; WeaponType

[SOMEWEAPON]            ; WeaponType
Damage=0                ; integer, negative, health restored per shot
Range=0                 ; float, cells
ROF=0                   ; integer, frames between shots
Projectile=             ; BulletType, best with Inviso=yes
Warhead=                ; WarheadType, without AnimList, Conventional=no
```

Each shot only heals its target, not the units around it. The armor type and [`Verses`](/keys/verses/) don't change the amount. Arcing and inaccurate projectiles can miss, so use one with [`Inviso=yes`](/systems/projectile-flight/#instant-hits).

Don't combine a healing weapon with a normal one. The unit then either doesn't heal or doesn't attack enemies, and it can damage the units that it should heal.

Buildings and aircraft also fire their healing weapons at enemies, so only give healing weapons to infantry and vehicles.

A weapon with `IsSonic=yes` or `UseFireParticles=yes` doesn't heal, and neither does a warhead with `EMEffect=yes` or `Webby=yes`. A warhead with an `AnimList` or `Conventional=yes` can crash the game.

A healing shot also removes limpet drones from its target.

A healer can't heal itself. Give it [`SelfHealing=yes`](/systems/repair/#self-healing) for that.

### Healing targets

Whether a unit with a [healing weapon](/systems/repair/#healing-weapons) heals infantry or vehicles depends on the unit, not on its weapon:

```ini title="rules.ini"
[SOMEUNIT]              ; InfantryType or UnitType
Mechanic=no             ; boolean, only for infantry
OmniHealer=no           ; boolean
```

| Healer | By default | `Mechanic=yes` | `OmniHealer=yes` |
| --- | --- | --- | --- |
| Infantry | Infantry | Vehicles | Infantry and vehicles |
| Vehicle | Vehicles | Vehicles | Infantry and vehicles |

Healers of vehicles also repair aircraft on the ground, but not on a helipad or another building. They don't repair vehicles with [`NonVehicle=yes`](/keys/nonvehicle/), such as visceroids. The only buildings that they repair are those with [`UndeploysInto`](/keys/undeploysinto/), except construction yards.

These settings of the warhead can prevent healing:

- [`AffectsAllies=no`](/keys/affectsallies/): the weapon doesn't heal anything of its owner or allies.
- [`ForceFire=no`](/keys/forcefire/#scope-warheadtype) for an armor type: the healer can't heal targets with this armor.
- [`PassiveAcquire=no`](/keys/passiveacquire/#scope-warheadtype) for an armor type: it only heals them when the player orders it to.
- [`SnapToCellCenter=yes`](/keys/snaptocellcenter/): infantry normally isn't healed, because it doesn't stand at the center of its cell.

### Guarding

On `Guard`, a unit with a [healing weapon](/systems/repair/#healing-weapons) only looks for damaged units in its own cell and the cells around it. In `Area Guard`, it looks up to twice its `GuardRange` away, but not farther than 16 cells:

```ini title="rules.ini"
[SOMEUNIT]              ; InfantryType or UnitType
GuardRange=0            ; float, cells, 0 uses the Range of the weapon
```

Players can switch an infantry healer to `Area Guard` by selecting it and clicking on it again.
