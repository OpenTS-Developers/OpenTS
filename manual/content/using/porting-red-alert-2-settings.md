---
title: Porting Red Alert 2 settings
summary: What to change in settings from Red Alert 2 and Yuri's Revenge before you use them in OpenTS.
category: compatibility-migration
source_files:
  - code/vocini.cpp
  - code/audio/audioevent.h
  - code/unit.cpp
  - code/unittype.cpp
  - code/techtype.cpp
  - code/bullettype.cpp
  - code/techno.cpp
  - code/foot.cpp
  - code/building.cpp
  - code/team.cpp
  - code/crate.cpp
  - code/cell.cpp
  - code/powerup.cpp
  - code/armortype.cpp
  - code/tevent.cpp
related:
  - type: using
    id: porting-tiberian-sun-mods
  - type: using
    id: porting-vinifera-mods
  - type: format
    id: sound-ini
---

Many settings of OpenTS come from Red Alert 2 and Yuri's Revenge, and most of them can be copied into a Tiberian Sun mod without changes. This page only lists those that work differently or have another name. Settings that OpenTS doesn't have yet are ignored and aren't listed here.

"Red Alert 2" means both games here, unless a row is only about Yuri's Revenge.

## sound.ini

These are for sounds from `soundmd.ini` of Yuri's Revenge.

| In Yuri's Revenge | In OpenTS |
| --- | --- |
| [`Volume`](/keys/volume/#scope-sounds) or [`MinVolume`](/keys/minvolume/) above `0` and up to `1` | Divide it by 100: `Volume=1` becomes `Volume=0.01`. Yuri's Revenge reads all numbers as percentages, but in OpenTS, `1` is full volume. Numbers above `1` work without changes. |
| No `Volume`, `MinVolume`, `Priority`, `Range` or `Limit` in [`[Defaults]`](/formats/sound-ini/#defaults) | Add the missing ones with the default of Yuri's Revenge: `Volume=80`, `MinVolume=20`, `Priority=NORMAL`, `Range=10`, `Limit=5`. The defaults in OpenTS are full volume, `0`, `LOW`, `28` and `3`. |
| A `Priority` other than `NORMAL` in `[Defaults]` | Set it to `NORMAL`. Yuri's Revenge doesn't use this value for sounds without a `Priority`, but OpenTS does. |
| [`FShift`](/keys/fshift/) with one number, such as `FShift=-10` | Write the number twice: `FShift=-10 -10`. With only one, OpenTS changes the pitch at random in both directions, here from -10% to +10%. The lowest value is `-50` and the highest `100`. |
| `VIOLENT` or `PLAYER` in [`Type`](/keys/type/#scope-sounds) | They have no effect. |

## theme.ini

| In Red Alert 2 | In OpenTS |
| --- | --- |
| [`Name`](/keys/name/#scope-themes) of a track with a label from the string table | Write the title itself. |

## rules.ini

### Names and cameos

| In Red Alert 2 | In OpenTS |
| --- | --- |
| `UIName` with a label from the string table | Use [`Name`](/keys/name/) with the text itself, up to 48 bytes. |
| `CameoPCX` of the Ares extension | Convert the picture to an [SHP file](/systems/sidebar/#cameos) with a name of up to 24 characters. Then set it as [`Cameo`](/keys/cameo/) in `art.ini`, or as [`SidebarImage`](/keys/sidebarimage/) of the superweapon in `rules.ini`. |

### Weapons and armor

| In Red Alert 2 | In OpenTS |
| --- | --- |
| [`Verses`](/keys/verses/) | Change the order of the values. See [Verses](#verses). |
| `Armor` with `flak`, `plate`, `medium`, `steel`, `special_1` or `special_2` | Add the armor type to [`[ArmorTypes]`](/formats/rules-registries/#armor-types), or the unit or building gets `none`. |
| `0%` in `Verses` | Keep it, and add [`ForceFire.<armor>=no`](/keys/forcefire/#scope-warheadtype), or players can still order an attack. |
| `1%` in `Verses` | Keep it, and add [`PassiveAcquire.<armor>=no`](/keys/passiveacquire/#scope-warheadtype), or units attack such targets automatically. For a mod of Yuri's Revenge, also add [`Retaliate.<armor>=no`](/keys/retaliate/#scope-warheadtype). |
| `2%` in `Verses`, only Yuri's Revenge | Keep it, and add `PassiveAcquire.<armor>=no`. |
| A warhead without [`CellSpread`](/keys/cellspread/) | Add `CellSpread=0`. Without it, OpenTS uses [`Spread`](/keys/spread/#scope-warheadtype), and the explosion can damage everything within 1.5 cells. |
| `CellSpread` above `0` on a warhead | Set [`BuildingDamagePerCell=yes`](/keys/buildingdamagepercell/#scope-global-rules) in `[CombatDamage]`. In Red Alert 2, an explosion damages a building once for each of its cells in the radius, in OpenTS normally only once. |
| [`MinDamage`](/keys/mindamage/#scope-global-rules) in `[CombatDamage]` | Set it to `0`. It has no effect in Red Alert 2. In OpenTS, armor types with `0%` in `Verses` would still take this damage. |
| `ElitePrimary` | Rename it to [`Elite`](/keys/elite/). |
| `EliteSecondary` | There is no second elite weapon. The unit still uses its `Secondary`. |
| [`NeverUse=yes`](/keys/neveruse/) on a `Primary` or `ElitePrimary` weapon | Remove it, or the weapon is never fired. In Red Alert 2, it only works on the second weapon. |
| Two weapons with different ranges on a building | Check which one the building fires if both can hit the target. A longer range doesn't mean that OpenTS [chooses the weapon](/systems/weapons/#secondary-weapon). |
| `NavalTargeting`, `LandTargeting` | Specify which targets each projectile can hit in its settings. See [Naval and land targeting](#naval-and-land-targeting). |

### Vehicles, ships and aircraft

| In Red Alert 2 | In OpenTS |
| --- | --- |
| A vehicle with `Naval=yes` and `Organic=yes` | Add [`Sinks=no`](/keys/sinks/) if its `Weight` is [`ShipSinkingWeight`](/keys/shipsinkingweight/) or more. Without `Sinks=no`, a ship of at least this weight sinks when it is destroyed on water. With [`Underwater=yes`](/keys/underwater/), it doesn't need this. |
| Scores that count lost ships | OpenTS counts a sinking ship as one loss. Red Alert 2 counts it again for its owner when it has gone under. |
| [`Locomotor`](/keys/locomotor/) | Set one from [this table](/systems/locomotors/#choosing-a-locomotor). An unknown one crashes the game as soon as the unit is created. The locomotor of ships, `{2BEA74E1-7CCA-11D3-BE14-00104B62A16C}`, works and is the same as Drive. |
| `MovementZone=CrusherAll`, only Yuri's Revenge | Use `Crusher` or [another value](/keys/movementzone/) that OpenTS has. An unknown one can crash the game. |
| `Reload`, `EmptyReload`, `ReloadIncrement` on a vehicle | Set [`NoMovingFire=yes`](/keys/nomovingfire/) to let it reload one round every 450 frames while it stands still, or [`ManualReload=yes`](/keys/manualreload/) to let it reload at a service depot. With neither of them, it [never reloads](/systems/weapons/#ammo). |
| `ReloadRate` in `[General]` for aircraft | It works, but each aircraft can also have a [`ReloadRate`](/keys/reloadrate/#scope-aircrafttype). The [landing pad](/systems/aircraft-operations/#landing-pads) needs `Helipad=yes` and `UnitReload=yes`, but no `UnitRepair=yes`. Aircraft only choose it by themselves if it is in their `Dock` list. |
| [`LeadershipRating`](/keys/leadershiprating/) below `0` on all units of a team | The unit with the highest value leads, out of those that have reached the team. In Red Alert 2, it's the one that joined last. There is no setting for this. |

### Infantry

| In Red Alert 2 | In OpenTS |
| --- | --- |
| [`Agent=yes`](/keys/agent/) on a spy | Also set [`Infiltrate=yes`](/keys/infiltrate/), and don't set `Engineer=yes`. The enemy buildings need [`Capturable=yes`](/keys/capturable/). [Spies](/systems/capture/#spies) only show what a building does. They don't steal credits, turn off the power or reset superweapons. |
| `Thief=yes` | Use [`VehicleThief=yes`](/keys/vehiclethief/) for infantry that steals vehicles. |
| `CanDisguise`, `PermaDisguise` | Use [`Disguised=yes`](/keys/disguised/). It is only for infantry, which then always looks like the infantry type in [`Disguise`](/systems/capture/#disguise) to enemy players. |

### Buildings and power

| In Red Alert 2 | In OpenTS |
| --- | --- |
| [`SensorsSight`](/keys/sensorssight/) on a building without `SensorArray=yes` | Remove it if the building shouldn't detect anything. In Red Alert 2, only a building with `SensorArray=yes` does. On units, `SensorsSight` works the same in both games. |
| [`SensorArray=yes`](/keys/sensorarray/) without `SensorsSight` | Set [`CloakRadiusInCells=0`](/keys/cloakradiusincells/) if the building shouldn't detect anything. Otherwise OpenTS uses this radius, which is `20` by default. It is also the radius of a cloak generator. |
| `SAM=yes` on a building | Set [`AG=no`](/keys/ag/) on the projectile of its weapon if it should only attack targets in the air. OpenTS ignores `SAM`, so the building also attacks jumpjets, and it no longer fires both weapons at the same time. |
| `PrerequisiteProc` in `[General]`, or `PROC` in [`Prerequisite`](/keys/prerequisite/) | Replace `PROC` with the ID of a refinery. OpenTS can't check for any refinery, and ignores `PROC` if there is no building with this ID. |
| `MinLowPowerProductionSpeed` | Rename it to [`MinProductionSpeed`](/keys/minproductionspeed/), and set [`WorstLowPowerBuildRateCoefficient`](/keys/worstlowpowerbuildratecoefficient/) to the same value or lower. The higher one of the two counts. |
| `MaxLowPowerProductionSpeed` | Rename it to [`BestLowPowerBuildRateCoefficient`](/keys/bestlowpowerbuildratecoefficient/), and don't set it lower than [the other two settings](/systems/power/#build-speed) for the build speed. If the mod doesn't have this setting, add `BestLowPowerBuildRateCoefficient=0.9`, the default of Yuri's Revenge. |
| `LowPowerPenaltyModifier` | There is no such setting. Between the two limits, the build speed is the same percentage as the power. |
| [`ProduceCashAmount`](/keys/producecashamount/) on a building with `Powered=yes` that uses no power | Set `Powered=no` if it should also pay during low power. It then also pays while it is hit by an EMP, and players can't switch it off. In Red Alert 2, an EMP and switching it off both stop the payments. |
| `MinDebris` | Remove it. OpenTS only has a maximum, [`MaxDebris`](/keys/maxdebris/). |
| `DebrisAnims` | For voxel debris, use [`DebrisTypes`](/keys/debristypes/), with one number in [`DebrisMaximums`](/keys/debrismaximums/) for each entry, none of them negative, or the game can crash. Animations can only be set for all units and buildings together, with [`MetallicDebris`](/keys/metallicdebris/) in `[AudioVisual]`. |

### Crates

| In Red Alert 2 | In OpenTS |
| --- | --- |
| [`WaterCrateImg=WCRATE`](/keys/watercrateimg/) | Remove it, and crates that would appear on water are placed on land nearby, if there is any. To have them on water, add `WCRATE` to `[OverlayTypes]`. It needs artwork and a section with `Crate=yes` and `NoUseTileLandType=no`. |
| A line in [`[Powerups]`](/formats/powerups/) of a map or later file without `yes` or `no` for water | Add it. Without it, OpenTS doesn't allow this content on water, even if an earlier file does. |
| `Unit` in `[Powerups]` with `yes` for water | Set `no` to get money instead of a vehicle on water, as in Red Alert 2. This only works in skirmish and multiplayer. It has no effect on beaches, where Red Alert 2 also gives money. |

### Verses

Red Alert 2 has eleven armor types. OpenTS has five and adds those in `[ArmorTypes]` after them, so the values have to be in a different order. This example has all eleven:

```ini title="rules.ini"
[ArmorTypes]
0=flak
1=plate
2=medium
3=steel
4=special_1
5=special_2

[SOMEWARHEAD]
; Red Alert 2: none, flak, plate, light, medium, heavy, wood, steel,
;              concrete, special_1, special_2
; Verses=100%,90%,80%,70%,60%,50%,45%,40%,30%,100%,0%

; OpenTS: none, wood, light, heavy, concrete, flak, plate, medium,
;         steel, special_1, special_2
Verses=100%,45%,70%,50%,30%,90%,80%,60%,40%,100%,0%
ForceFire.special_2=no
```

If the mod only uses some of the six new armor types, remove the others from `[ArmorTypes]` and from `Verses`.

If `heavy` has `0%`, infantry with this warhead on its primary weapon normally only looks for other infantry to attack. To change this, set [`Organic=no`](/keys/organic/) on the warhead.

### Naval and land targeting

In Red Alert 2, `NavalTargeting` and `LandTargeting` on a unit or building determine which weapon it uses against which targets. OpenTS doesn't read them, and writes a line to the debug log for each one that it finds. In Red Alert 2 too, a weapon with `0%` against the armor of the target isn't chosen if the other one works. Instead, use these settings to specify which targets each projectile can hit:

```ini title="rules.ini"
[SOMEPROJECTILE]        ; BulletType
AA=no                   ; boolean, targets in the air
AG=yes                  ; boolean, targets on land
AN=                     ; boolean, targets on water, default is AG
AS=no                   ; boolean, submerged submarines
```

If both weapons can hit a target, OpenTS [chooses the better one](/systems/weapons/#secondary-weapon). So if only one of them should be used, turn off this kind of target for the other.

| In Red Alert 2 | In OpenTS |
| --- | --- |
| `NavalTargeting=0`, or not set | Don't set `AS`. |
| `NavalTargeting=1`, as on the destroyer | On the secondary weapon's projectile, set `AS=yes`, `AN=no` and `AG=no`. In Red Alert 2, this weapon is also used against surfaced submarines. In OpenTS, it's the primary one, if that can hit them. |
| `NavalTargeting=2` | On the primary weapon's projectile, set `AS=yes` and `AN=no`. |
| `NavalTargeting=3`, as on the giant squid | There is no such setting. Red Alert 2 uses the secondary weapon against targets with `Organic=yes` or `Unnatural=yes`. |
| `NavalTargeting=4`, as on the Navy SEAL | There is no such setting. Red Alert 2 uses the secondary weapon against everything except organic targets and hover units. |
| `NavalTargeting=5`, as on the submarine, or `7` | On the primary weapon's projectile, set `AN=yes` and `AS=yes`. |
| `NavalTargeting=6` | On the projectiles of both weapons, set `AN=no`. Don't set `AS`. |
| `LandTargeting=1` | On the projectiles of both weapons, set `AG=no`. Also set `AN=yes` if they should hit targets on water. |
| `LandTargeting=2` | On the primary weapon's projectile, set `AG=no`, and `AN=yes` if it should hit targets on water. On the secondary weapon's projectile, set `AG=yes`, so that it attacks targets on land. In OpenTS, the unit also looks for such targets by itself. |

Other weapons can have the same projectile. To change it for only one unit, copy the projectile under a new ID and set it as [`Projectile`](/keys/projectile/) of the weapon. If other units have this weapon, copy it too.

Projectiles with [`Level=yes`](/keys/level/#scope-bullettype) work too, but don't explode on the first shore tile as in Red Alert 2. They fly on over water and beaches, and explode when they reach other land.

## Maps

| In Red Alert 2 | In OpenTS |
| --- | --- |
| Trigger event `55`, all naval units destroyed | Change it to `81`, [Destroyed, Units, Naval...](/mapping/events/tevent-naval-units-destroyed/). In OpenTS, `55` is [Limped](/mapping/events/tevent-limped/). |
| Trigger event `56`, all land units destroyed | Change it to `82`, [Destroyed, Units, Land...](/mapping/events/tevent-land-units-destroyed/). In OpenTS, `56` is always true. |
| Trigger event `57`, building does not exist | Change it to `80`, [Building does not exist](/mapping/events/tevent-building-does-not-exist/). Also change the number of the building to its position in `[BuildingTypes]` of your mod, counted from 0. |

Events `81` and `82` don't use `Naval` to determine what a naval unit is. For OpenTS, it's every vehicle with `MovementZone=Water` or `WaterBeach`, including transports. Event `82` also waits for infantry and for vehicles that are deployed as buildings, but not for Construction Yards. In Red Alert 2, a naval unit is every vehicle with `Naval=yes` that can't have passengers. Vehicles with [`Insignificant=yes`](/keys/insignificant/) don't count in either game.
