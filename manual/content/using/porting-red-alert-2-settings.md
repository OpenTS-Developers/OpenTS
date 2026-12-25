---
title: Porting Red Alert 2 settings
summary: The edits settings written for Red Alert 2 or Yuri's Revenge need before OpenTS reads them the way those games did.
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
    id: porting-vinifera-mods
  - type: format
    id: sound-ini
---

Some OpenTS features follow Red Alert 2 and Yuri's Revenge and read the same keys, so settings copied from those games into a Tiberian Sun mod mostly work unchanged. The tables below list the settings that need an edit, grouped by file. Each row links the page that gives the accepted values and defaults.

The tables list features that OpenTS implements differently from Red Alert 2 and Yuri's Revenge or will not implement. A setting from those games that OpenTS does not read has no row.

## SOUND.INI

These rows apply to sections copied from Yuri's Revenge's `SOUNDMD.INI` into `SOUND.INI` or `SOUND01.INI`.

| In the Yuri's Revenge file | Change for OpenTS |
| --- | --- |
| `Volume` or `MinVolume` above `0` and no higher than `1` | Divide it by 100: `Volume=1` becomes `Volume=0.01`. Yuri's Revenge reads every value as a percentage, while OpenTS reads a value of 1 or less as a fraction of full loudness. See [`Volume`](/keys/volume/#scope-sounds). |
| No `Volume`, `MinVolume`, `Priority`, `Range` or `Limit` in `[Defaults]` | Add each missing key to `[Defaults]` with Yuri's Revenge's default: `Volume=80`, `MinVolume=20`, `Priority=NORMAL`, `Range=10` and `Limit=5`. OpenTS defaults to full loudness, `0`, `10` (`LOW`), 28 cells and three copies. See [`[Defaults]`](/formats/sound-ini/#defaults). |
| `FShift` with one value, such as `FShift=-10` | Write the value twice, as in `FShift=-10 -10`. Yuri's Revenge shifts the pitch of every play by that value. OpenTS reads one value as a range from minus to plus that value and draws the shift at random. See [`FShift`](/keys/fshift/). |

## rules.ini

These rows apply to object types, weapons and `[General]` settings copied from Red Alert 2's or Yuri's Revenge's `RULES.INI` or `RULESMD.INI`.

| In the Red Alert 2 file | Change for OpenTS |
| --- | --- |
| A `Naval=yes` type with `Organic=yes`, at or above [`ShipSinkingWeight`](/keys/shipsinkingweight/) | Add `Sinks=no` to keep it from sinking. Red Alert 2 never sinks such a type, but OpenTS reads [`Organic=`](/keys/organic/) only on warheads and sinks it. An [`Underwater=yes`](/keys/underwater/) type needs no edit. See [`Sinks`](/keys/sinks/). |
| A ship destroyed on a shore cell | No setting restores the Red Alert 2 behavior. Red Alert 2 sinks a ship destroyed on any water or shore tile. OpenTS sinks it only on a cell whose land type is `Water`, and a ship on a beach explodes. |
| A mod that counts losses or kills, such as through score or mission triggers | No edit needed, but expect lower counts. Red Alert 2 records a sinking ship's loss a second time, with no attacker, when it goes under. OpenTS records it once, when the ship is destroyed. |
| `Verses` on a warhead | Reorder the list. Red Alert 2's eleven entries are for `none`, `flak`, `plate`, `light`, `medium`, `heavy`, `wood`, `steel`, `concrete`, `special_1` and `special_2`. OpenTS reads `none`, `wood`, `light`, `heavy` and `concrete` first, then the classes your mod adds. |
| A `0%`, `1%` or `2%` entry in `Verses` | Keep the entry and add permissions for that armor class. OpenTS gives these values no special meaning. For `0%`, set [`ForceFire.<armor>=no`](/keys/forcefire/#scope-warheadtype). For `1%`, set [`PassiveAcquire.<armor>=no`](/keys/passiveacquire/#scope-warheadtype), and for a Yuri's Revenge mod also [`Retaliate.<armor>=no`](/keys/retaliate/#scope-warheadtype). For `2%` in a Yuri's Revenge mod, set `PassiveAcquire.<armor>=no`. |
| `Armor` set to `flak`, `plate`, `medium`, `steel`, `special_1` or `special_2` | Register the class in [`[ArmorTypes]`](/formats/rules-registries/#armor-types). OpenTS reads an unregistered name as `none`. |
| `NeverUse=yes` on a weapon named by `Primary` or `ElitePrimary` | Remove it if the type should fire the weapon. Red Alert 2 reads the key only for the second weapon slot, while OpenTS never fires a `NeverUse=yes` weapon from either slot. See [`NeverUse`](/keys/neveruse/). |
| A structure with two weapons of different ranges | No edit is needed to let the second weapon reach past the first. Both games check the [chosen weapon's range](/systems/target-selection/#weapon-range). If both weapons can hit the same target, check which one [OpenTS chooses](/systems/target-selection/#which-weapon-the-score-assumes). |
| `SensorsSight` on infantry, a vehicle or an aircraft | Keep the radius. The owner [senses the cells](/systems/cloaking/#sensor-coverage) as the object moves. |
| A structure with a positive `SensorsSight` and no `SensorArray=yes` | Remove `SensorsSight` if it should give no coverage. Red Alert 2 requires [`SensorArray=yes`](/keys/sensorarray/), while OpenTS lets the structure sense while operational. |
| A `SensorArray=yes` structure without a positive `SensorsSight` | Set [`CloakRadiusInCells=0`](/keys/cloakradiusincells/) if it should sense nothing. OpenTS uses that radius for detection in this case. It also sizes any cloak field on the same structure. |
| `WaterCrateImg=WCRATE` in `[CrateRules]` | Register an OverlayType of that name in `[OverlayTypes]`, with `Crate=yes` and its own art, or remove the key. Tiberian Sun has no such overlay. With the key removed, random crates drawn on water move to land. See [`WaterCrateImg`](/keys/watercrateimg/). |
| A `[Powerups]` entry without the `yes` or `no` water field, such as one in a map | Add the water field. Red Alert 2 keeps the earlier water setting for such an entry, while OpenTS makes the result not allowed on water. See [The water field](/formats/powerups/#the-water-field). |
| `Unit` with `yes` in its `[Powerups]` water field | No setting restores the Red Alert 2 behavior. Red Alert 2 turns a `Unit` result on water or a beach into money. OpenTS has no beach rule, and on water it follows the water field. |
| `LeadershipRating` below `0` | No setting restores the Red Alert 2 behavior, which differs only for a team whose members that can lead all have negative ratings. Red Alert 2 then lets the most recently joined member lead, even one out of formation. OpenTS lets the highest-rated of them lead. See [The team leader](/systems/ai-team-execution/#the-team-leader). |

### Naval and land targeting

OpenTS does not read `NavalTargeting=` or `LandTargeting=`. When a type sets either key, the debug log gets one line naming the type and the key. What a weapon may hit is set on its projectile instead, with [`AA`](/keys/aa/), [`AG`](/keys/ag/), [`AN`](/keys/an/) and [`AS`](/keys/as/), and the object then picks between its weapons by the [usual scoring](/systems/target-selection/#which-weapon-the-score-assumes). Red Alert 2 picks the weapon by `NavalTargeting=` alone for a target on water.

| In the Red Alert 2 type | Change for OpenTS |
| --- | --- |
| `NavalTargeting=0`, or the key omitted | No edit needed. Neither game lets such a weapon hit a submerged target. |
| `NavalTargeting=1`, as on the destroyer | Leave the first weapon's projectile alone, and give the second weapon's projectile `AS=yes`, `AN=no` and `AG=no`. Red Alert 2 also fires the second weapon at a submarine that has surfaced; OpenTS fires the first one, since a surfaced submarine is a surface target. |
| `NavalTargeting=2` | Give the first weapon's projectile `AS=yes` and `AN=no`. |
| `NavalTargeting=5`, as on the submarine | Give the first weapon's projectile `AN=yes` and `AS=yes`. |
| `NavalTargeting=6` | Give each weapon's projectile `AN=no`. |
| `LandTargeting=1` | Give each weapon's projectile `AG=no`. With `AN=` omitted, that also stops the weapon hitting targets on water, so add `AN=yes` where the weapon should still hit them. |
| `NavalTargeting=3` or `4`, as on the giant squid and the Navy SEAL | No setting reproduces these yet. They choose the weapon by whether the target is organic or a hover vehicle. |

A projectile can be shared by several weapons and types. Copy it under a new name before changing it for one type, or the change reaches every weapon that names it. A Red Alert 2 projectile with `Level=yes` flies the same way in OpenTS, but it crosses shore tiles whose cells are water or beach, where Red Alert 2's explodes at the first shore tile: see [`Level`](/keys/level/#scope-bullettype).

## Maps

These rows apply to triggers copied from a Red Alert 2 or Yuri's Revenge map.

| In the Red Alert 2 map | Change for OpenTS |
| --- | --- |
| Event 55, all naval units destroyed | Change the number to 81, [Destroyed, Units, Naval...](/mapping/events/tevent-naval-units-destroyed/). In OpenTS, event 55 is [Limped](/mapping/events/tevent-limped/). |
| Event 56, all land units destroyed | Change the number to 82, [Destroyed, Units, Land...](/mapping/events/tevent-land-units-destroyed/). OpenTS gives event 56 no meaning. |
| Event 57, Building does not exist | Change the number to 80, [Building does not exist](/mapping/events/tevent-building-does-not-exist/). Use the building type's position in the OpenTS mod's `[BuildingTypes]`, counting from zero. |
| Events 55 and 56, in a mod with ships that carry passengers or with naval types that do not sail only on water | Check which units the event counts. Red Alert 2 counts a `Naval=yes` vehicle as naval unless it has passenger room. OpenTS counts a vehicle as naval when its `MovementZone` is `Water` or `WaterBeach`, transports included, whatever its `Naval` setting. |
