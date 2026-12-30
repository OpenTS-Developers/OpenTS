---
title: Veterancy
summary: "How units and buildings get promoted, and which abilities, sight and weapon a promotion gives them."
category: combat-targeting
keys:
  - Armory
  - CrateRadius
  - Elite
  - EliteAbilities
  - EliteFlashTimer
  - EliteSight
  - IRepairRate
  - InitialVeteran
  - Sight
  - Trainable
  - UpgradeEliteSound
  - UpgradeVeteranSound
  - VeteranAbilities
  - VeteranArmor
  - VeteranCap
  - VeteranCombat
  - VeteranFlashTimer
  - VeteranLevel
  - VeteranROF
  - VeteranRatio
  - VeteranSight
  - VeteranSpeed
  - VoxUnitPromoted
related:
  - type: system
    id: drop-pods
  - type: format
    id: teamtypes
  - type: enum
    id: CrateType
---

Units and buildings get experience when they destroy enemies, and are promoted when they have enough:

| Rank | Experience | What the rank can give |
| --- | --- | --- |
| Green | Below `0` | Nothing. Units can only [start](/systems/veterancy/#promotion-without-kills) with this rank |
| Regular | `0` | Nothing |
| Veteran | `1` | [Abilities](/systems/veterancy/#abilities) and a different [sight](/systems/veterancy/#sight) |
| Elite | `2` | More abilities, another sight and an [elite weapon](/systems/veterancy/#elite-weapon) |

A promotion doesn't make a unit stronger by itself. The unit needs at least one of the settings in the table.

By default, units can't become elite. To allow it, set [`VeteranCap=2`](/keys/veterancap/).

## Promotion

A unit or building with `Trainable=yes` gets experience for each enemy that it destroys. How much it gets depends on what both of them cost:

```ini title="rules.ini"
[SOMETECHNO]            ; TechnoType
Trainable=              ; boolean, default is yes for units, no for buildings
Cost=0                  ; integer, credits, set it above 0

[General]
VeteranRatio=10         ; float, above 0, higher is slower
VeteranCap=1            ; float, highest rank, 1 is veteran, 2 is elite
```

A unit becomes a veteran when it has destroyed enemies that cost at least `VeteranRatio` times as much as the unit itself, and elite at twice that amount. With the same kills, cheap units are promoted faster than expensive ones.

For each kill, it gets:

```text
experience = cost of the enemy / (own cost × VeteranRatio)
```

Units and buildings keep their experience when they are captured.

### Kills

Only the unit that does the last damage gets the experience, even if others helped. These count too:

- everything else that its shot destroys, such as units next to the target
- infantry that it crushes
- a building that it blows up with C4, if the unit still lives when the charge goes off
- the passengers that die with a [transport](/systems/transports/), but not those in an aircraft that is destroyed on the ground
- everything that is destroyed by the explosion of a target with [`Explodes=yes`](/keys/explodes/#scope-aircrafttype)

Neutral and civilian units and buildings count like enemies. The player's own and allied ones don't, and neither do walls, trees, bridges or types with [`DontScore=yes`](/keys/dontscore/).

Nobody gets experience for damage by:

- the flames of weapons with [`UseFireParticles=yes`](/keys/usefireparticles/), and other particles such as sparks and gas
- debris and animations
- superweapons such as the ion cannon, but a missile silo gets it for its missiles
- triggers, crates, ion storms, Tiberium and veins

Capturing a building gives no experience either.

## Promotion without kills

These also promote units and buildings:

| What | Which units and buildings | Rank |
| --- | --- | --- |
| [Veteran crate](/systems/crates/) | All on the ground near the crate, even enemies, if they have `Trainable=yes` | One rank higher for each step that the crate gives |
| [Armory](/systems/repair/#armories) | Infantry that enters it | Elite |
| [Drop pods](/systems/drop-pods/) superweapon | The infantry in the pods | Elite |
| [`InitialVeteran=yes`](/keys/initialveteran/) | Random starting units in skirmish and multiplayer, but not the MCV | Elite |
| [`VeteranLevel`](/keys/veteranlevel/) of a TeamType | Reinforcements | As set there |
| [Make Elite](/mapping/actions/taction-make-elite/) action | All units and buildings on the map that the trigger is attached to | Elite |
| A number in the [map file](/formats/scenario-objects/) | Units placed on the map, but not buildings | `100` is veteran, `200` is elite |

[`VeteranCap`](/keys/veterancap/) limits all of them. With the default of `1`, they give the rank of a veteran instead of elite. Only the crate needs [`Trainable=yes`](/keys/trainable/).

Units with `VeteranLevel=0`, or with a negative number in the map file, start as green units. They fight like regular ones, but need more experience to become veterans, and an armory only promotes them to veteran.

There is no setting that lets players build units that are already veterans.

## Deployed vehicles

A vehicle keeps its experience when it [deploys](/systems/deploying/) into a building, and when it undeploys again. But while it is deployed, only the settings of the building are used.

If the vehicle fights while it is deployed, set `Trainable=yes` on the building too. Also repeat the abilities, the sight and the elite weapon that it should have there.

## Abilities

Abilities are bonuses that units and buildings get with a promotion:

```ini title="rules.ini"
[SOMETECHNO]            ; TechnoType
VeteranAbilities=       ; list of abilities, for veterans and elites
EliteAbilities=         ; list of abilities, only for elites

[General]
VeteranCap=1            ; float, at least 2, or nobody becomes elite
```

Write the names without spaces after the commas: in `FASTER, ROF`, the game ignores `ROF`. Elites have the abilities of both lists, so don't repeat any in `EliteAbilities`.

| Ability | Works on | Effect |
| --- | --- | --- |
| `FIREPOWER` | All | Does more damage, depending on [`VeteranCombat`](/keys/veterancombat/) |
| `ROF` | All | Reloads faster, depending on [`VeteranROF`](/keys/veteranrof/) |
| `STRONGER` | All | Takes less damage, depending on [`VeteranArmor`](/keys/veteranarmor/) |
| `FASTER` | Units | Moves faster, depending on [`VeteranSpeed`](/keys/veteranspeed/). Has no effect on jumpjets in flight or levitating units |
| `SIGHT` | All | Sees farther, depending on [`VeteranSight`](/keys/veteransight/#scope-global-rules) in `[General]` |
| `SELF_HEAL` | All | [Heals itself](/systems/repair/#self-healing), like with [`SelfHealing=yes`](/keys/selfhealing/) |
| `TIBERIUM_HEAL` | Units | [Heals on Tiberium](/systems/tiberium/#tiberium-healing). Infantry without `TIBERIUM_PROOF` or [`TiberiumProof=yes`](/keys/tiberiumproof/) still takes damage when it walks there |
| `TIBERIUM_PROOF` | Infantry | Takes no damage from walking on Tiberium, but still from gas, like with [`TiberiumProof=yes`](/keys/tiberiumproof/) |
| `VEIN_PROOF` | All | Takes no damage from veins, like with [`ImmuneToVeins=yes`](/keys/immunetoveins/) |
| `CLOAK` | All | [Cloaks](/systems/cloaking/), like with [`Cloakable=yes`](/keys/cloakable/) |
| `SENSORS` | All | Uncloaks enemy units that move next to it, like with [`Sensors=yes`](/keys/sensors/). It doesn't uncloak buildings |
| `RADAR_INVISIBLE` | Units | Isn't shown on the radar of other players, unless they have [sensor coverage](/systems/cloaking/#sensor-coverage) there. [`RadarVisible=yes`](/keys/radarvisible/) turns this off |
| `CRUSHER` | Vehicles | Crushes infantry and other crushable things, like with [`Crusher=yes`](/keys/crusher/) |
| `C4` | Infantry | Blows up buildings, almost like with [`C4=yes`](/keys/c4/) |
| `FEARLESS` | Infantry | Doesn't lie down or panic under fire, like with [`Fearless=yes`](/keys/fearless/). Infantry with [`Fraidycat=yes`](/keys/fraidycat/) still panics |
| `SCATTER` | Infantry, vehicles | Tries to get out of the way when attacked, even with [`PlayerScatter=no`](/keys/playerscatter/) |
| `GUARD_AREA` | Infantry, vehicles | Switches to the `Area Guard` mission instead of `Guard` when idle. Has no effect on harvesters, unarmed vehicles, members of a team or infantry of the AI |
| `EXPLODES` | All | Explodes when destroyed, like with [`Explodes=yes`](/keys/explodes/#scope-aircrafttype). Needs a primary weapon |

With `CLOAK`, a player's units on `Guard` no longer look for targets by themselves, like all units that can cloak.

When an aircraft fires at an elite unit, the infantry and vehicles in the cell of that unit try to [scatter](/keys/playerscatter/), even without `SCATTER`.

### Ability bonuses

These settings determine how strong the [abilities](/systems/veterancy/#abilities) `FIREPOWER`, `ROF`, `STRONGER`, `FASTER` and `SIGHT` are. They are the same for all types, and for veterans and elites:

```ini title="rules.ini"
[General]
VeteranCombat=1         ; float, at least 0, damage with FIREPOWER
VeteranROF=1            ; float, at least 0, reload time with ROF
VeteranArmor=1          ; float, at least 0, damage taken with STRONGER
VeteranSpeed=1          ; float, at least 0, speed with FASTER
VeteranSight=1          ; float, at least 0, sight with SIGHT
```

Damage, speed and sight are multiplied by 1 + the value. The reload time and the damage taken are divided by it. So `.5` gives 50% more damage, but only a third less reload time.

They only work on types that have the ability in [`VeteranAbilities`](/keys/veteranabilities/) or [`EliteAbilities`](/keys/eliteabilities/).

## Sight

You can set how far a type sees at each rank:

```ini title="rules.ini"
[SOMETECHNO]            ; TechnoType
VeteranSight=-1         ; integer, cells, above 0 replaces Sight
EliteSight=-1           ; integer, cells, above 0 replaces VeteranSight
```

These values replace [`Sight`](/keys/sight/) and aren't added to it. Without an `EliteSight`, elites use `VeteranSight` too. Nobody becomes elite with a [`VeteranCap`](/keys/veterancap/) below `2`.

`VeteranSight` in `[General]` is a different setting: the bonus for the [ability](/systems/veterancy/#ability-bonuses) `SIGHT`. A type can have both. The sight at its rank is then multiplied by 1 + the bonus.

## Elite weapon

Elite units and buildings can have a different primary weapon:

```ini title="rules.ini"
[SOMETECHNO]            ; TechnoType
Elite=                  ; WeaponType, replaces Primary

[General]
VeteranCap=1            ; float, at least 2, or nobody becomes elite
```

Veterans still use `Primary`, and there is no setting for a veteran weapon. The secondary weapon is the same at every rank.

The [abilities](/systems/veterancy/#abilities) `FIREPOWER` and `ROF` also work on the elite weapon.

## Sounds and flashing

When one of the player's units or buildings gets promoted, EVA can announce it, and the unit can play a sound and flash:

```ini title="rules.ini"
[AudioVisual]
VoxUnitPromoted=        ; VoxType, for both ranks
UpgradeVeteranSound=    ; VocType
UpgradeEliteSound=      ; VocType
VeteranFlashTimer=0     ; integer, frames, 0 for no flashing
EliteFlashTimer=0       ; integer, frames, 0 for no flashing
```

This only happens for promotions by kills, [crates](/systems/crates/) and [armories](/systems/repair/#armories). Other players don't see or hear it.

If a regular unit becomes elite directly, only the sound and flashing for elites are used. Those for elites need a [`VeteranCap`](/keys/veterancap/) of `2` or more.

## Rank symbols

All units and buildings except regular ones have a symbol for their rank next to them, even when they aren't selected. Their owner and allies see it, and so do [observers](/systems/observers/) when the whole map is revealed. Enemies only see it on buildings that one of their spies has entered.

There is no setting for the symbols, but you can change the pictures in `PIPS.SHP`:

| Frame, counted from `0` | Rank |
| --- | --- |
| `7` | Veteran |
| `8` | Elite |
| `12` | Green |
