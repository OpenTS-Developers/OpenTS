---
title: Crates
summary: "Where crates come from, what they give and how often, and how to use them in missions."
category: maps-scenarios
keys:
  - ArmorCrateStacks
  - ArmorCrateStacksAdditively
  - CarriesCrate
  - Crate
  - CrateGoodie
  - CrateImg
  - CrateMaximum
  - CrateMinimum
  - CrateMoneyBonus
  - CrateRadius
  - CrateRegen
  - CrateTrigger
  - Crates
  - FirepowerCrateStacks
  - FirepowerCrateStacksAdditively
  - FlameDamage
  - HealCrateSound
  - SilverCrate
  - SoloCrateMoney
  - TrainCrate
  - TruckCrate
  - UnitCrateType
  - WaterCrate
  - WaterCrateImg
  - WoodCrate
  - WoodCrateImg
related:
  - type: enum
    id: CrateType
  - type: system
    id: veterancy
  - type: system
    id: cloaking
  - type: system
    id: tiberium
  - type: system
    id: superweapons
  - type: event
    id: TEVENT_PICKUP_CRATE
  - type: event
    id: TEVENT_PICKUP_CRATE_ANY
  - type: action
    id: TACTION_TOGGLE_TRAIN_CARGO
---

A crate gives something to the player whose unit picks it up, such as money, a vehicle or a bonus for the units nearby. It can also contain an explosion.

Crates can come from three places:

| Source | Types of games | Disappears after a while |
| --- | --- | --- |
| [Random crates](/systems/crates/#random-crates) | Skirmish and multiplayer, with the game option `Crates` | Yes |
| Overlays placed on the map | All | No |
| [Destroyed vehicles](/systems/crates/#crates-from-vehicles) | All, if the map allows it | No |

In skirmish and multiplayer, it is random [what a crate gives](/systems/crates/#contents). In missions, it depends on [the overlay](/systems/crates/#campaign-crates).

## Crate overlays

A crate is an overlay that infantry and vehicles pick up when they move into its cell, but not while they fly:

```ini title="rules.ini"
[SOMEOVERLAY]           ; OverlayType
Crate=no                ; boolean, yes: units can pick it up
CrateTrigger=no         ; boolean, yes: picking it up can spring triggers
```

The trigger events [Pickup Crate](/mapping/events/tevent-pickup-crate/) and [Pickup Crate (any)](/mapping/events/tevent-pickup-crate-any/) only work with crates that have `CrateTrigger=yes`.

A new crate also needs an entry in `[OverlayTypes]` and artwork, like any other [overlay](/systems/terrain/#overlays).

## Random crates

In skirmish and multiplayer, the game places crates at random if the game option [`Crates`](/keys/crates/) is on:

```ini title="rules.ini"
[CrateRules]
WoodCrateImg=           ; OverlayType with Crate=yes, always set it
CrateMinimum=1          ; integer, fewest crates at the start
CrateMaximum=255        ; integer, most crates at the start, at most 256
CrateRegen=10           ; float, minutes at 15 fps, above 0, higher is longer
```

At the start, there is one crate for each human player or [observer](/systems/observers/) (a skirmish from the game's own menu counts nobody), but at least `CrateMinimum` and at most `CrateMaximum`.

Each random crate disappears after a random time between half and double the time in `CrateRegen`, and a new one appears somewhere else. A crate that is picked up is replaced too, even if it came from the map or a vehicle, unless you set `Crates=no` in `[MultiplayerDefaults]`.

The crates can appear on all free ground in the playable area that tracked vehicles can drive on, even in a base or on a plateau that nobody can get to. If the place that the game has picked is blocked, there is one crate fewer for a while.

## Crates on water

Random crates only appear on water if you set an overlay for them:

```ini title="rules.ini"
[CrateRules]
WaterCrateImg=          ; OverlayType

[SOMEOVERLAY]           ; the overlay in WaterCrateImg
Crate=no                ; boolean, yes: units can pick it up
NoUseTileLandType=yes   ; boolean, no: its cell is still water
```

The overlay needs `Crate=yes` and `NoUseTileLandType=no`, or ships normally can't get to the crate.

With these settings, a crate on water gives money in skirmish and multiplayer unless its type is allowed there. To allow it, add a `yes` after the animation in [`[Powerups]`](/formats/powerups/):

```ini title="rules.ini"
[Powerups]
Armor=33,ARMOR,yes,2    ; yes: allowed on water
```

## Contents

What a crate gives depends on its type. The section [`[Powerups]`](/formats/powerups/) sets how often each type appears in skirmish and multiplayer, its animation, and for some types a number:

```ini title="rules.ini"
[Powerups]
Money=55,MONEY,2000     ; 55 shares, MONEY animation, at least 2000 credits
Unit=40,<none>          ; 40 shares, no animation
Armor=33,ARMOR,2        ; 33 shares, ARMOR animation, half the damage
; and all other types that should appear
```

The chance of a type is its shares divided by the shares of all types together.

:::caution
Always list all types that should appear, even in a map. A type that is missing in the section gets no shares.
:::

In this table, "the unit" is the one that picks up the crate, and "the player" is its owner. The last column only applies to skirmish and multiplayer:

| Type | What it gives | Number in `[Powerups]` | The player gets money instead if |
| --- | --- | --- | --- |
| `Money` | [Money](/systems/crates/#money-and-vehicles) | Smallest amount, in credits | |
| `Unit` | [A vehicle](/systems/crates/#money-and-vehicles) | Can be left out. Smallest amount of money if there is no room for the vehicle | The player has more than 50 vehicles |
| `Armor` | Units and buildings near the crate [take less damage](/systems/crates/#armor-speed-and-firepower) | Multiplier above `0`. `2` halves the damage | The unit already has this bonus, and `ArmorCrateStacks=no` |
| `Speed` | Infantry and vehicles near the crate [move faster](/systems/crates/#armor-speed-and-firepower) | Multiplier above `0`. `2` doubles the speed | The unit already has this bonus |
| `Firepower` | Units and buildings near the crate [do more damage](/systems/crates/#armor-speed-and-firepower) | Multiplier above `0`. `2` doubles the damage | The unit already has this bonus, and `FirepowerCrateStacks=no`. Or it has no `Primary` weapon |
| `Cloak` | Units and buildings near the crate can [cloak](/systems/cloaking/#cloaking) from now on | None | The unit has `Cloakable=yes` or this bonus already |
| `Veteran` | Units and buildings near the crate [get promoted](/systems/veterancy/#promotion-without-kills) | Number of ranks | |
| `HealBase` | All of the player's units and buildings except passengers in transports get [full health](/systems/crates/#healing-and-damage) | None | |
| `Reveal` | Removes the [shroud](/systems/map-visibility/) from the whole map for the player, but not the fog | None | |
| `Darkness` | Covers the whole map with [shroud](/systems/map-visibility/) again for the player | None | |
| `ICBM` | A [missile superweapon](/systems/superweapons/#missiles) that can be used once. Needs a superweapon with `Type=MultiMissile` and `Action=Nuke`, and the weapon `[MultiLauncher]` | None | |
| `Tiberium` | Tiberium up to 3 cells around the crate. Its type is random, but never the second in `[Tiberiums]` | None | |
| `Explosion` | [Damages](/systems/crates/#healing-and-damage) the unit, and explodes 5 times up to 2 cells around the crate | Damage of each explosion | |
| `Napalm` | [Damages](/systems/crates/#healing-and-damage) the unit, and explodes once next to it | Damage of the explosion | |
| `Gas` | [Gas](/systems/crates/#healing-and-damage) in the cell of the crate and the 8 cells around it | Damage in each cell | |
| `Squad` | The same as `Money` | None | |
| `Invulnerability`, `IonStorm`, `Pod` | Nothing, so set their shares to `0` | None | |

### Money and vehicles

`Money` crates give a random amount, and `Unit` crates a vehicle:

```ini title="rules.ini"
[CrateRules]
CrateMoneyBonus=900     ; integer, credits, highest random addition
UnitCrateType=          ; UnitType, all unit crates give this vehicle

[SOMEVEHICLE]           ; UnitType
CrateGoodie=no          ; boolean, yes: unit crates can give this vehicle
```

The amount is at least the number set for `Money` in [`[Powerups]`](/formats/powerups/) and at most that number plus `CrateMoneyBonus`. Missions normally use [`SoloCrateMoney`](/keys/solocratemoney/) instead.

A `Unit` crate gives the first of these that applies:

1. The vehicle in `UnitCrateType`.
2. An MCV from [`BaseUnit`](/keys/baseunit/), if the player has more than 1500 credits, but no buildings and no MCV.
3. A harvester from [`HarvesterUnit`](/keys/harvesterunit/), if the player has a refinery from [`BuildRefinery`](/keys/buildrefinery/), but no harvester.
4. A random vehicle with `CrateGoodie=yes` whose [`Owner`](/keys/owner/) includes the player's country.

The MCV is only for skirmish and multiplayer with the game option [`Bases`](/keys/bases/). For a player who meets its conditions, every crate is normally a `Unit` crate, regardless of the shares.

### Armor, speed and firepower

`Armor`, `Speed`, `Firepower`, `Cloak` and `Veteran` crates affect the units and buildings on the ground near the crate, even those of enemies:

```ini title="rules.ini"
[CrateRules]
CrateRadius=2.5                    ; float, cells, only reliable from 3
ArmorCrateStacks=no                ; boolean, yes: a second crate works too
ArmorCrateStacksAdditively=no      ; boolean, adds instead of multiplying
FirepowerCrateStacks=no            ; boolean, yes: a second crate works too
FirepowerCrateStacksAdditively=no  ; boolean, adds instead of multiplying
```

`Speed` only works on infantry and vehicles, `Veteran` only on units and buildings with [`Trainable=yes`](/keys/trainable/).

These effects are permanent, even if the unit or building is captured. But when a vehicle deploys into a building or undeploys, it keeps its [rank](/systems/veterancy/#deployed-vehicles) and loses all other crate bonuses. When you select a unit with more armor, speed or firepower, it has a different selection bracket.

For `Armor`, `Speed` and `Firepower`, the number in [`[Powerups]`](/formats/powerups/) is a multiplier: with `2`, a unit takes half the damage, moves twice as fast or does twice the damage. Normally, a second crate of the same type has no effect on a unit that already has the bonus. For armor and firepower, you can change this. With `Armor=33,ARMOR,1.5`, a unit gets these multipliers:

| `ArmorCrateStacks` | `ArmorCrateStacksAdditively` | After 1 crate | After 2 crates | After 3 crates |
| --- | --- | --- | --- | --- |
| `no` | `no` | 1.5 | 1.5 | 1.5 |
| `yes` | `no` | 1.5 | 2.25 | 3.375 |
| `yes` | `yes` | 2.5 | 4 | 5.5 |
| `no` | `yes` | 2.5 | 2.5 | 2.5 |

`ArmorCrateStacksAdditively=yes` adds the number to the multiplier, which is `1` without a crate. So enter only the increase: `0.5` instead of `1.5`. The two settings for firepower work the same way.

### Healing and damage

`HealBase` crates heal, and three other types do damage:

```ini title="rules.ini"
[CrateRules]
HealCrateSound=         ; VocType, when the player picks up a HealBase crate

[CombatDamage]
FlameDamage=            ; WarheadType, for Napalm crates
```

`HealBase` heals all units and buildings of the player, wherever they are on the map, except passengers in transports.

`Explosion` crates use the [`C4Warhead`](/keys/c4warhead/), `Napalm` crates `FlameDamage`. The unit that picks up the crate first takes the number in `[Powerups]` as damage, regardless of its armor. After that, the explosions damage everything nearby.

`Gas` crates use the warhead with the name `GAS`, and do no damage without it. The gas of neighboring cells overlaps, so a unit can be hit several times.

## Campaign crates

In missions, the overlay of a crate determines what it gives:

```ini title="rules.ini"
[CrateRules]
WoodCrateImg=           ; OverlayType, also for crates from vehicles
WoodCrate=Money         ; crate type, what WoodCrateImg gives
CrateImg=               ; OverlayType
SilverCrate=HealBase    ; crate type, what CrateImg gives
WaterCrateImg=          ; OverlayType
WaterCrate=Money        ; crate type, what WaterCrateImg gives
SoloCrateMoney=2000     ; integer, credits, for all money crates
```

Set a different overlay for each of the three, all with [`Crate=yes`](/keys/crate/). All other crate overlays give money. The [crate types](/systems/crates/#contents) are the same as in skirmish and multiplayer, with their numbers and animations from `[Powerups]`. Their shares are ignored.

There are no random crates in missions, so place the overlays on the map. A crate that is picked up isn't replaced.

If a crate has no effect on the unit, the player doesn't get money instead.

## Crates from vehicles

A vehicle can drop a crate when it is destroyed. Both the vehicle and the map have to allow it:

```ini title="rules.ini"
[SOMEVEHICLE]           ; UnitType
CarriesCrate=no         ; boolean, yes: can drop a crate
```

```ini title="map file"
[Basic]
TruckCrate=no           ; boolean, yes: vehicles drop their crates
TrainCrate=no           ; boolean, the same for vehicles with IsTrain=yes
```

The crate appears on the nearest free cell that tracked vehicles can drive on, and has the overlay in [`WoodCrateImg`](/keys/woodcrateimg/), which needs [`Crate=yes`](/keys/crate/). In missions, it gives what [`WoodCrate`](/keys/woodcrate/) sets, otherwise something random.

This works in all types of games, even if the game option `Crates` is off.

## AI

The AI never drives to a crate on purpose. In skirmish and multiplayer, its vehicles pick up crates that are in their way. They get the same as those of other players, but `Reveal` and `Darkness` have no effect.

AI infantry never enters a cell with a crate, and in missions, neither do AI vehicles. On a map, don't place a crate in a passage that is only one cell wide if AI units have to get through.
