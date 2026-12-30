---
title: Target selection
summary: "Which enemies units and buildings attack by themselves, when they fire back, and how their mission changes this."
category: combat-targeting
keys:
  - AA
  - AARate
  - AG
  - FireSupress
  - GuardRange
  - HasStupidGuardMode
  - LegalTarget
  - MyEffectivenessCoefficient
  - MyEffectivenessCoefficientDefault
  - NoAutoFire
  - NoThreat
  - Organic
  - Paralyzed
  - PlayerReturnFire
  - Primary
  - Projectile
  - Rate
  - Recruitable
  - Retaliate
  - SAM
  - Scatter
  - SpecialThreatValue
  - Supress
  - TargetDistanceCoefficient
  - TargetDistanceCoefficientDefault
  - TargetEffectivenessCoefficient
  - TargetEffectivenessCoefficientDefault
  - TargetSpecialThreatCoefficient
  - TargetSpecialThreatCoefficientDefault
  - TargetStrengthCoefficient
  - TargetStrengthCoefficientDefault
  - TargetZoneScan
  - TreeTargeting
  - Zombie
related:
  - type: enum
    id: MissionType
  - type: enum
    id: QuarryType
  - type: system
    id: veterancy
---

Armed units and buildings look for enemies by themselves. How far they look depends on their mission, which is what they are doing at the moment:

| Mission | Where they look for enemies |
| --- | --- |
| [`Guard`](/systems/target-selection/#guarding) | Within the range of their weapon. This is the mission of units that stand still |
| [`Area Guard`](/systems/target-selection/#area-guard) | Farther around them, and they chase their targets |
| `Move` | The player's units don't look for enemies. The AI's infantry and vehicles do, as on `Guard` |
| `Hunt` | On the whole map |

## Guarding

A unit or building on `Guard` attacks enemies that come close to it:

```ini title="rules.ini"
[SOMETECHNO]            ; TechnoType
GuardRange=0            ; float, cells, 0 uses the Range of the weapon
NoAutoFire=no           ; boolean, yes: doesn't look for targets for human players
```

With a [`GuardRange`](/keys/guardrange/) above the [`Range`](/keys/range/#scope-weapontype) of their weapon, vehicles drive toward targets that are too far away. They don't return afterward. Infantry doesn't walk to its targets on `Guard`.

Some units don't attack enemies on `Guard`, even with a weapon:

- the player's units that can [cloak](/systems/cloaking/). On `Area Guard`, they do
- the player's [aircraft](/systems/aircraft-operations/) while they are on the ground
- the player's vehicles with [`DeployToFire=yes`](/systems/deploying/), which don't on any other mission either
- [engineers](/systems/capture/)
- units with a [healing weapon](/systems/repair/#guarding), which look for damaged allies instead

### Area Guard

On `Area Guard`, a unit guards a place. It chases enemies that come near, and returns if it gets too far away:

```ini title="rules.ini"
[SOMETECHNO]            ; TechnoType
GuardRange=0            ; float, cells, 0 uses the longest Range of its weapons
```

The unit looks for enemies up to about twice this distance away, but not farther than 16 cells. When the unit stops and isn't shooting, it returns if it is farther than three quarters of its search distance from the place that it guards. Otherwise, it stays where it is.

Players start this with the [Guard hotkey](/commands/guardobject/), or by holding Ctrl and Alt and clicking on a cell, a unit or a building. If a unit guards another unit, it follows it. After a move, the player's units normally switch to `Guard`, but armed ones with the `GUARD_AREA` [ability](/systems/veterancy/#abilities) switch to `Area Guard`.

For buildings, `Area Guard` is the same as `Guard`.

### Air defenses

A building can fire at aircraft if the projectile of its weapon has `AA=yes`:

```ini title="rules.ini"
[SOMEBUILDING]          ; BuildingType
Primary=                ; WeaponType
SAM=no                  ; boolean, only attacks aircraft, with both weapons

[SOMEWEAPON]            ; WeaponType
Projectile=             ; BulletType

[SOMEPROJECTILE]        ; BulletType
AA=no                   ; boolean, yes: can be fired at targets in the air
AG=yes                  ; boolean, no if it can't be fired at the ground
```

You don't need [`SAM`](/keys/sam/) for this. Without it, the building also attacks jumpjet infantry in the air, and it can have a [second weapon](/systems/weapons/#secondary-weapon) for targets on the ground.

## Choosing a target

On `Guard` and `Area Guard`, units and buildings usually attack one of the nearer enemies, but not always the nearest. They don't attack these by themselves:

- enemies that none of their weapons can be fired at, because of the [projectile](/systems/projectile-flight/#projectile-targets) or the [armor type](/systems/warheads/#targets-by-armor-type)
- [cloaked](/systems/cloaking/) enemies that aren't detected
- infantry with [`Disguised=yes`](/keys/disguised/), except for units with [`DetectDisguise=yes`](/keys/detectdisguise/), and for the AI with [`AIDetectDisguise=yes`](/keys/aidetectdisguise/)
- units that haven't entered the playable area yet
- units and buildings with [`LegalTarget=no`](/systems/target-selection/#legal-targets)
- units and buildings on a mission with [`NoThreat=yes`](/systems/target-selection/#unit-missions)
- harvesters during a [harvester truce](/systems/harvesting/#harvester-truce)
- neutral units and buildings in skirmish and multiplayer. With [`AttackNeutralUnits=yes`](/formats/spawn-ini/), they attack the armed ones
- in missions, for the player's units: everything that the player hasn't discovered yet, except aircraft

Which buildings they attack by themselves depends on who owns the attacker:

| Attacker | Buildings it attacks |
| --- | --- |
| The AI's units and buildings | All |
| The player's vehicles and aircraft | Ones with a `Primary` weapon |
| The player's infantry and defenses | None |

A building with [`UndeploysInto`](/keys/undeploysinto/) that isn't a Construction Yard is treated as a vehicle, so all of them attack it.

Infantry whose primary weapon has a warhead with [`Organic=yes`](/keys/organic/) only looks for other infantry, but AI infantry with C4 also looks for buildings.

### Target preferences

You can make a unit prefer or avoid certain targets. Each possible target then gets a score, and the unit attacks the one with the highest:

```ini title="rules.ini"
[SOMETECHNO]            ; TechnoType, the attacker, defaults are in [General]
MyEffectivenessCoefficient=     ; float, × damage percentage of its weapon
TargetEffectivenessCoefficient= ; float, × damage percentage of the target's
TargetStrengthCoefficient=      ; float, × health of the target, 0 to 1
TargetDistanceCoefficient=      ; float, × distance, normally only beyond range
TargetSpecialThreatCoefficient= ; float, × SpecialThreatValue of the target

[SOMETARGET]            ; TechnoType, the target
SpecialThreatValue=0    ; float
```

Each setting is multiplied by what the comment says, and the results are added up. Targets that belong to the [main enemy](/keys/enemyhousethreatbonus/) of the attacker's owner also get a bonus. The damage percentage is the [`Verses`](/keys/verses/) against the other one's armor type, multiplied by settings such as [`VehicleModifier`](/keys/vehiclemodifier/), and `100%` is `1`.

A positive number makes the unit prefer targets with a high value, and a negative one makes it avoid them. With a negative `TargetStrengthCoefficient`, for example, it prefers damaged targets. `TargetEffectivenessCoefficient` works the other way round for enemies that are already attacking the unit. If there is no other target, it also attacks the ones that it avoids.

Use numbers in the hundreds for `MyEffectivenessCoefficient`, `TargetEffectivenessCoefficient` and `TargetStrengthCoefficient`. Scores are rounded down, so with small numbers many targets have the same score.

The preferences only matter in these cases:

- on the `Hunt` and `Rescue` missions
- when a [team](/systems/ai-team-production/#choosing-targets) looks for targets on the `Attack` script mission. The settings of its leader are used
- for targets in the air, on all missions
- when an AI unit that already has a target is attacked. It only switches to the attacker if that one's score is at least as high

They usually don't change which target on the ground a unit chooses on `Guard` or `Area Guard`.

### Global defaults

Units and buildings without a value for one of the [target preferences](/systems/target-selection/#target-preferences) use the default from `[General]`:

```ini title="rules.ini"
[General]
MyEffectivenessCoefficientDefault=0     ; float
TargetEffectivenessCoefficientDefault=0 ; float
TargetStrengthCoefficientDefault=0      ; float
TargetDistanceCoefficientDefault=0      ; float
TargetSpecialThreatCoefficientDefault=0 ; float
```

### Targets that can't be reached

When vehicles and infantry look for targets on the whole map, on the `Hunt` mission or in a [team](/systems/ai-team-production/#choosing-targets) that attacks, they normally ignore enemies that they can't drive or walk to. For ships that should attack units and buildings on the coast, set `InRange`:

```ini title="rules.ini"
[SOMEUNIT]              ; InfantryType or UnitType
TargetZoneScan=Same     ; Same, InRange or Any
```

This setting has no effect on `Guard` and `Area Guard`. On `Guard`, these units also attack enemies in range that they can't get to. On `Area Guard`, they normally ignore such enemies, even in range. So to guard a coast with ships, use `Guard`.

## Returning fire

Units and buildings attack an enemy that damages them, if one of their weapons can hit it and their [mission](/systems/target-selection/#unit-missions) allows it:

```ini title="rules.ini"
[SOMEMISSION]           ; such as [Guard]
Retaliate=yes           ; boolean

[CombatDamage]
PlayerReturnFire=no     ; boolean, yes: the player's units on more missions
```

With the default, the player's units only return fire on `Guard`, `Area Guard` and `Patrol`, so not while they drive or harvest. With `PlayerReturnFire=yes`, they do it on every mission with `Retaliate=yes`, and interrupt what they were doing.

The player's units also only do this if they have no target, and the attacker has to be in range of their weapon or within their [`Sight`](/keys/sight/) plus half a cell. They follow it when it moves away and afterward resume what they were doing.

The AI's units return fire on every mission with `Retaliate=yes`, and from any distance.

Units don't return fire if their weapon does `0%` damage to the armor type of the attacker, or if its warhead has [`Retaliate=no`](/systems/warheads/#targets-by-armor-type) for this armor type. Units without a primary weapon or with only a healing weapon don't either.

## Friendly fire

Units can avoid targets that are close to their own or allied buildings:

```ini title="rules.ini"
[SOMEWEAPON]            ; WeaponType, set as Primary
Supress=no              ; boolean, yes: avoids such targets, spelled with one p

[CombatDamage]
FireSupress=1           ; float, cells, set it to 2 or more
```

Each cell with such a building near the target halves the [score](/systems/target-selection/#target-preferences) of the target, so the unit prefers others. If the score falls below 1, it ignores the target.

This works where the [target preferences](/systems/target-selection/#target-preferences) matter. It usually has no effect on which ground targets units and buildings attack on `Guard` or `Area Guard`, and never on attack orders and returning fire.

It also doesn't protect the buildings from the explosion. For that, set [`AffectsAllies=no`](/systems/warheads/#allies) on the warhead.

## Legal targets

You can exclude units and buildings, such as scenery, from automatic attacks, and choose which trees and walls get the attack cursor:

```ini title="rules.ini"
[SOMETECHNO]            ; TechnoType
LegalTarget=yes         ; boolean

[SOMETREE]              ; TerrainType
LegalTarget=no          ; boolean

[SOMEWALL]              ; OverlayType
LegalTarget=yes         ; boolean

[CombatDamage]
TreeTargeting=no        ; boolean, attack cursor over all TerrainTypes
```

Units and buildings with `LegalTarget=no` aren't attacked automatically, and the player gets no attack cursor over them. By holding Ctrl, the player can still attack them.

Trees and other terrain objects are never attacked automatically. By default, players have to hold Ctrl to attack them. To change this for a single type, set `LegalTarget=yes` on it, and for all of them `TreeTargeting=yes`.

An enemy wall gets the attack cursor if the primary weapon of the selected unit can [destroy it](/systems/warheads/#walls-and-trees). With `LegalTarget=no`, players have to hold Ctrl.

## Unit missions

A mission is what a unit or building is doing, such as `Guard`, `Move` or `Harvest`. Each [mission](/reference/enums/mission/) has a section with its name, which applies to all units and buildings while they are on it:

```ini title="rules.ini"
[SOMEMISSION]           ; such as [Guard] or [Area Guard]
NoThreat=no             ; boolean, yes: not attacked automatically
Retaliate=yes           ; boolean, attacks enemies that damage it
Scatter=yes             ; boolean, can move away when it is hit
Recruitable=yes         ; boolean, AI teams can take it
```

Missions change during the game. After a move or attack order, a unit usually switches to `Guard`. Units on `Guard` that attack a target in range stay on `Guard`, so the settings in `[Attack]` don't apply to them.

`NoThreat=yes` doesn't stop a unit from attacking. Set `Retaliate=no` too if it shouldn't fight back.

### Starting missions

Each unit on a map has a mission in [its line](/formats/scenario-objects/) in the map file. These are the most useful ones:

| Mission | What the unit does |
| --- | --- |
| `Guard` | Attacks [enemies nearby](/systems/target-selection/#guarding) |
| `Area Guard` | Also follows them, and [can return](/systems/target-selection/#area-guard) afterward |
| `Sticky` | Like `Guard`, but doesn't drive or walk to targets that it finds. The AI's units can still follow an enemy that damages them, unless you set `Retaliate=no` |
| `Hunt` | Looks for enemies on the whole map and attacks them |
| `Sleep` | Nothing, but it can [return fire](/systems/target-selection/#returning-fire) if the settings allow it |
| `Harmless` | The same as on `Sleep`, but with the settings in `[Harmless]` |

In skirmish and multiplayer, the AI's units ignore the mission from the map.

### Reaction time

You can set how often units and buildings on a mission decide what to do next. On `Guard` and `Area Guard`, this is how often they look for targets:

```ini title="rules.ini"
[SOMEMISSION]           ; such as [Guard] or [Area Guard]
Rate=.016               ; float, minutes at 15 fps
AARate=                 ; float, minutes at 15 fps, default is Rate
```

With a lower value, they notice enemies sooner, but the game needs more processing power.

Armed buildings on `Guard`, `Area Guard` and `Sticky` use `AARate` instead of `Rate`. So you can let base defenses react faster than units.

To get the time in frames, multiply the value by 900 and round down. The game adds a few random frames.

### Staying on a mission

Infantry and armed vehicles that have nothing left to do usually switch to `Guard` or `Area Guard`. Units with `NoThreat=yes` on their mission also do this when they are damaged. You can prevent both:

```ini title="rules.ini"
[SOMEMISSION]           ; such as [Sleep] or [Sticky]
Zombie=no               ; boolean, stays when idle or damaged
Paralyzed=no            ; boolean, stays when idle
```

Units still follow orders and can return fire. After returning fire, they go back to the mission.

For units that stay out of the fighting even when they are damaged, such as civilians, use `Harmless` in the map and set:

```ini title="rules.ini"
[Harmless]
NoThreat=yes
Zombie=yes
Retaliate=no
```
