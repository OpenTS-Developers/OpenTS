---
title: Porting a Tiberian Sun mod
summary: What to change in the original game, or in a mod or map made for it, so that it works the same way in OpenTS.
category: compatibility-migration
source_files:
  - code/deploymentconfig.cpp
  - code/init.cpp
  - code/ini.cpp
  - code/rules.cpp
  - code/objtype.cpp
  - code/techtype.cpp
  - code/builtype.cpp
  - code/animtype.cpp
  - code/weapon.cpp
  - code/warhead.cpp
  - code/tiberium.cpp
  - code/techno.cpp
  - code/building.cpp
  - code/unit.cpp
  - code/fly.cpp
  - code/cell.cpp
  - code/house.cpp
  - code/houstype.cpp
  - code/aitrig.cpp
  - code/team.cpp
  - code/overlay.cpp
  - code/scenario.cpp
  - code/trigtype.cpp
  - code/taction.cpp
  - code/tutorial.cpp
  - code/voc.cpp
  - code/vocini.cpp
  - code/theme.cpp
related:
  - type: using
    id: porting-vinifera-mods
  - type: using
    id: porting-red-alert-2-settings
  - type: using
    id: configuration-files
  - type: using
    id: compatibility-and-saves
---

Most mods and maps for the original Tiberian Sun work in OpenTS without changes. This page only lists what needs attention. If your mod uses Vinifera, go to [Porting a Vinifera mod](/using/porting-vinifera-mods/) instead.

## Without a mod

The original game has a few fixed values in its program, which are different from those in its INI files. OpenTS uses the INI files. So with the original files, the Mammoth Mk. II has less health and walls are cheaper, for example. You can restore the old values in one file for skirmish and multiplayer, and in another one for missions.

If you play with the [Tiberian Sun Client](https://www.moddb.com/mods/tiberian-sun-client), you only need `[MultiLauncher]` and `[ChemLauncher]` from this section. For everything else, the client comes with adjusted files.

### Skirmish and multiplayer

Create a text file with the name `mplayer.ini` in the game folder, next to `Game.exe`, and copy this into it. You don't need a program for MIX files:

```ini title="mplayer.ini"
[HMEC]                  ; Mammoth Mk. II
Strength=1200           ; instead of 800

[GAWALL]                ; GDI wall
Cost=250                ; instead of 50

[NAWALL]                ; Nod wall
Cost=250                ; instead of 50

[GAFSDF]                ; firestorm wall
Cost=250                ; instead of 50

[E2]                    ; Disc Thrower
Explodes=yes            ; explodes when it is killed

[NAFNCE]                ; laser fence
BaseNormal=no           ; doesn't extend the building area

[Vinifera]              ; blue Tiberium
Power=17                ; instead of 100, damage of explosions

[155mm]                 ; Nod artillery
Damage=115              ; instead of 150
ROF=150                 ; instead of 110, higher is slower

[MultiLauncher]         ; multi-missile
Damage=200              ; instead of 130

[ChemLauncher]          ; chemical missile
Damage=200              ; instead of 100

[ARTYHE]                ; warhead of the artillery and the Juggernaut
Verses=40%,85%,68%,35%,35% ; instead of 100% for the first
ProneDamage=30%         ; instead of 150%
```

Then restart the game. In multiplayer, all players need [the same files](/formats/multiplayer-rules/#same-files-for-everyone).

### Missions

Missions don't use `mplayer.ini`, so they need a changed `rules.ini`:

1. Extract `rules.ini` from `PATCH.MIX` with a program for MIX files, and put it into the game folder. It has to be the [complete file](/using/configuration-files/#editing-a-file), not only the lines below.
2. Find these sections in it, and change or add the lines:

```ini title="rules.ini"
[HMEC]
Strength=1200

[GAWALL]
Cost=250

[NAWALL]
Cost=250

[GAFSDF]
Cost=250

[E2]
Explodes=yes

[NAFNCE]
BaseNormal=no

[Vinifera]
Power=17

[MultiLauncher]
Damage=200

[ChemLauncher]
Damage=200
```

Don't change `[155mm]` and `[ARTYHE]` here. In missions, the original game uses the values from the file too. For Firestorm, you don't have to change anything else.

### Other differences

- The cameos in the sidebar are sorted. To add each new one at the end, as in the original game, set [`SidebarSorting=no`](/keys/sidebarsorting/) under `[Options]` in `sun.ini` while the game is closed.
- Large blue Tiberium crystals can explode when they are hit. To prevent this, set [`ChainReaction=no`](/keys/chainreaction/) in all sections from `[BTIB01]` to `[BTIB12]`, in the same files as above.

## Files

| In the mod | In OpenTS |
| --- | --- |
| A file with the name `mplayer.ini` or `mplayerfs.ini` | Rename or remove it if it isn't meant for this. OpenTS uses them as [rules for skirmish and multiplayer](/formats/multiplayer-rules/). |
| The same file in an archive of a side, such as `SIDEC01.MIX`, and in a normal or theater archive | Only include the one that you want. During a game, OpenTS uses the copy in the side's archive unless there is another copy in a `PATCH`, `PCACHE`, `EXPAND` or `ECACHE` archive. See the [search order](/formats/mix/#search-order). |
| A section or setting that appears twice in a file | Only keep the one that you want. OpenTS [reads both sections as one](/formats/ini-syntax/#repeats-and-later-files), and uses the later value of a setting. |
| Cyrillic or other text that isn't in Windows-1252, the encoding for Western Europe | Save the file as [UTF-8](/formats/ini-syntax/#encoding). |

## rules.ini

### Fixed values

The original game always uses these values, regardless of the INI files. OpenTS uses the ones from your files. If your mod should play as before, enter these:

| Section | Values of the original game |
| --- | --- |
| `[HMEC]` | [`Strength=1200`](/keys/strength/#scope-aircrafttype) |
| `[GAWALL]`, `[NAWALL]`, `[GAFSDF]` | [`Cost=250`](/keys/cost/#scope-aircrafttype) and [`GuardRange=5`](/keys/guardrange/) |
| `[E2]` | [`Explodes=yes`](/keys/explodes/#scope-aircrafttype) |
| `[NAFNCE]`, `[NAPOST]` | [`BaseNormal=no`](/keys/basenormal/) |
| `[Vinifera]` | [`Power=17`](/keys/power/#scope-tiberium) |
| `[MultiLauncher]`, `[ChemLauncher]`, only for missiles from a silo | [`Damage=200`](/keys/damage/#scope-weapontype) |
| `[General]` | [`BestLowPowerBuildRateCoefficient=.75`](/keys/bestlowpowerbuildratecoefficient/) and [`WorstLowPowerBuildRateCoefficient=.5`](/keys/worstlowpowerbuildratecoefficient/) |
| `[155mm]`, only in skirmish and multiplayer | [`Damage=115`](/keys/damage/#scope-weapontype) and [`ROF=150`](/keys/rof/#scope-weapontype) |
| `[ARTYHE]`, only in skirmish and multiplayer | [`Verses=40%,85%,68%,35%,35%`](/keys/verses/) and [`ProneDamage=30%`](/keys/pronedamage/) |

Put the values for `[155mm]` and `[ARTYHE]` into `mplayer.ini`. If a map or a later file also changes one of these settings, change it there too.

The [missiles from triggers and crates](/systems/superweapons/#superweapons-from-triggers-and-crates) use `[MultiLauncher]` and `[ChemLauncher]` too, and did the damage from the file in the original game. If they should stay as they are, give the silos weapons of their own with `Damage=200`.

### Ignored settings

The original game doesn't use these settings, or not for everything that is listed here:

| In the mod | In OpenTS |
| --- | --- |
| [`Airspeed`](/keys/airspeed/) of a country or difficulty level, other than `1` | Set it to `1` if aircraft should be as fast as before. |
| [`GameSpeedBias`](/keys/gamespeedbias/) above `0`, but not `1` | It now changes the speed of aircraft too. To prevent this, divide 1 by it and enter the result as [`Airspeed`](/keys/airspeed/#scope-difficulty-settings) in `[Easy]`, `[Normal]` and `[Difficult]`: `Airspeed=0.5` for `GameSpeedBias=2`. |
| `FASTER` or `SIGHT` in [`VeteranAbilities`](/keys/veteranabilities/) or [`EliteAbilities`](/keys/eliteabilities/) of an aircraft | Remove them if promoted aircraft shouldn't get faster or see farther. |
| [`Cloakable=yes`](/keys/cloakable/) on an aircraft | Remove it if the aircraft shouldn't cloak. |
| [`Sight`](/keys/sight/), [`AttackingAircraftSightRange`](/keys/attackingaircraftsightrange/), [`AircraftFogReveal`](/keys/aircraftfogreveal/), [`RevealTriggerRadius`](/keys/revealtriggerradius/) or [`DropZoneRadius`](/keys/dropzoneradius/) above `10` | Set it to `10` if units shouldn't see farther than before. In the original game, 10 cells is the limit, even for promoted units and on high ground. |
| [`Size`](/keys/size/#scope-aircrafttype) or [`SizeLimit`](/keys/sizelimit/) | Remove both if each passenger should take up one place, as in the original game. |
| [`Totable=no`](/keys/totable/) on a vehicle | Remove it if carryalls should be able to lift the vehicle. |
| [`ImmuneToEMP=no`](/keys/immunetoemp/) on a vehicle or building with `IsCoreDefender=yes` | Remove the setting if the vehicle or building should be immune to EMPs. |
| [`Warhead`](/keys/warhead/#scope-animtype) on an animation that does [`Damage`](/keys/damage/#scope-animtype) while it plays, such as a fire | Remove it if the animation should still use [`FlameDamage2`](/keys/flamedamage2/). |
| The section of a Tiberium type in a map or later file without a `[Tiberiums]` list | Remove the section if its settings shouldn't apply. |

Change `Airspeed` of a difficulty level in the file that has the complete section. If a later file or map has a section with only this line, the other settings of the level are [reset](/formats/ini-syntax/#resetting-keys).

### Units and buildings

| In the mod | In OpenTS |
| --- | --- |
| [`MultipleFactory`](/keys/multiplefactory/) above `0`, or no such setting | Divide 1 by the old number: `2` becomes `0.5`. The build time with two factories is then the same. OpenTS multiplies it by this number again for each further factory, so it is different with more factories. With `1`, or without the setting, more factories have no effect. |
| [`Ammo`](/keys/ammo/) of `-1`, or none, on a hospital or armory | Set `Ammo=1` if it should only work once, as in the original game. Without this, it has no limit in OpenTS. |
| A unit or building with [`Explodes=yes`](/keys/explodes/#scope-aircrafttype) whose section is in more than one rules file or map | Check its [`CollateralDamageCoefficient`](/keys/collateraldamagecoefficient/). OpenTS keeps the value of the earlier file. The original game resets it to `1`, or `.66` for infantry and `.33` for cyborgs, if the later file doesn't have the setting. |
| [`VeteranCap`](/keys/veterancap/) below `2`, or no such setting | Set it to `2` if crates, armories, triggers or maps should make units elite. In the original game, the limit only applies to experience from kills. |
| [`Trainable=no`](/keys/trainable/) on a unit, or a building without `Trainable=yes` | Set `Trainable=yes` if veteran crates should promote it. It then also gets experience for its kills. |
| A building with [`SensorArray=yes`](/keys/sensorarray/) that should still work during an EMP | Set [`ImmuneToEMP=yes`](/keys/immunetoemp/). In OpenTS, an EMP disables the sensors, and so do low power and switching the building off. |
| `SAM=yes` on a building | Set [`AG=no`](/keys/ag/) on the projectile of its weapon if it should only attack targets in the air. OpenTS ignores `SAM`, so the building also attacks jumpjets, and it no longer fires both weapons at the same time. |
| An armed vehicle with [`Harvester=yes`](/keys/harvester/#scope-unittype) or [`Weeder=yes`](/keys/weeder/#scope-unittype) | Remove this setting if the vehicle is only meant for fighting. OpenTS sends it to harvest [automatically](/systems/harvesting/#automatic-harvesting), like an unarmed one. |

### Weapons and warheads

| In the mod | In OpenTS |
| --- | --- |
| A warhead without [`Verses`](/keys/verses/) in a map or later file that changes something else in its section | Add `Verses=100%,100%,100%,100%,100%` there if it should do full damage to every armor type. OpenTS uses the percentages of the earlier file, and the original game resets them. |
| [`AmbientDamage`](/keys/ambientdamage/) of a railgun | Lower it if the beam does too much damage. In OpenTS, it also increases with firepower crates, the `FIREPOWER` ability, the `FirePower` of the difficulty level and, outside campaigns, the `Firepower` of the country. |
| A building that [charges its weapon](/systems/weapons/#charging-weapons) and shouldn't fire during low power | Set [`Powered=yes`](/keys/powered/) and a negative [`Power`](/keys/power/#scope-buildingtype), such as `-1`. In the original game, it also loses its charge during low power. In OpenTS, it doesn't. |

### Countries and sides

| In the mod | In OpenTS |
| --- | --- |
| A country whose [`Side`](/keys/side/#scope-housetype) differs from the side that lists it in `[Sides]` | Move the country to the right side in [`[Sides]`](/formats/rules-registries/#sides). OpenTS ignores its `Side`. Nod is such a case in the original rules, but you don't have to change anything there. |
| A side that isn't in `[Sides]`, but in `Side` of a country or music track or in [`SpeechSide`](/keys/speechside/) of a map | Add the side to `[Sides]`, with its countries. OpenTS doesn't create it automatically. |
| The ID of another side in the list of a side, such as `ALLIANCE=Mutant` | Enter the countries instead: `ALLIANCE=Special`. |
| An AI for a third side that uses the power plants of Nod | Set [`RegularPowerPlant`](/keys/regularpowerplant/) and [`AdvancedPowerPlant`](/keys/advancedpowerplant/) in the section of the side, such as `NAPOWR` and `NAAPWR`. In the original game, all countries except GDI use the Nod power plants. |

### Tiberium and crates

| In the mod | In OpenTS |
| --- | --- |
| [`[Tiberiums]`](/systems/tiberium/#tiberium-types) with more than four IDs, or with new IDs for the same numbers in `firestrm.ini` or a map | Restore the four original IDs, `Riparius`, `Cruentus`, `Vinifera` and `Aboreus`, and change their sections instead. OpenTS ignores all types after the fourth. |
| A Tiberium type with [`Image=2`](/keys/image/#scope-tiberium), the large crystals | They now have 12 growth stages like the others, and start with higher ones in large fields. Set [`ChainReaction=no`](/keys/chainreaction/) in the sections of their overlays if they shouldn't explode. If units can harvest them, check [`Value`](/keys/value/), because a cell contains more than before. |
| `Armor=33,ARMOR,0.5` or another number between `0` and `1` in [`[Powerups]`](/formats/powerups/) | Divide 1 by the number at the end: `0.5` becomes `2`. In OpenTS, a higher number means [more armor](/systems/crates/#armor-speed-and-firepower), in the original game less. |

The original line, `Armor=33,ARMOR,2.0`, needs no change: these crates now protect units instead of making them weaker. If you change `[Powerups]` in a map or later file, [repeat all crate types](/formats/powerups/#several-files) there.

## art.ini

| In the mod | In OpenTS |
| --- | --- |
| Artwork of a building or artwork with [`NewTheater=yes`](/keys/newtheater/), if the second letter of its name is `A` or `T` and the name doesn't start with `GA`, `NA`, `CA`, `GT`, `NT` or `CT` | Rename it, or include a file for each theater. OpenTS changes the second letter of these names too: `BASTION.SHP` is `BTSTION.SHP` in temperate and `BASTION.SHP` in snow. |
| An animation without [`End`](/keys/end/) whose `Image` has a different number of frames than the SHP with the ID of the animation | Set `End` to the number of frames that it should play, and [`LoopEnd`](/keys/loopend/) to `Start` + `End`. OpenTS counts the frames of the `Image`. |
| [`ProductionAnim`](/keys/productionanim/) on a barracks, or on a war factory without [`WeaponsFactory=yes`](/keys/weaponsfactory/) | Remove it if you don't want to see it. OpenTS plays it each time a unit leaves the building. |
| Your own `BUILDNGZ.SHP` | Remove it, because OpenTS doesn't use this file. If a building then hides units next to it, or doesn't hide those behind it, adjust its [`ZShapePointMove`](/keys/zshapepointmove/). |

## AI

| In the mod | In OpenTS |
| --- | --- |
| Several entries in [`BuildConst`](/keys/buildconst/), [`BuildRefinery`](/keys/buildrefinery/) or [`HarvesterUnit`](/keys/harvesterunit/), or more than two in [`BuildWeapons`](/keys/buildweapons/) | Remove those that the AI shouldn't treat as a Construction Yard, refinery, harvester or war factory. When the original game checks what the AI still has, it often only looks for the first entry, or for the first two in `BuildWeapons`. OpenTS looks for all of them. |
| A `3` or higher in the Side field of an [AI trigger](/mapping/ai-triggers/) | Enter `0` if it is for all sides. In OpenTS, `3` is only for the third side in `[Sides]`, and so on. |
| The team mission [Move to Cell...](/mapping/missions/tmission-movecell/) on a map with [`NewINIFormat=4`](/keys/newiniformat/) or higher | Convert the cell. X is the remainder when you divide the old number by 128, and Y is the result without the remainder. The new number is `X + 1000 * Y`, so `4,5790` with X 30 and Y 45 becomes `4,45030`. |
| The team mission [Goto nearby shroud](/mapping/missions/tmission-goto-shroud/) for an AI team that should go near the player | Use [Move to waypoint...](/mapping/missions/tmission-move/) instead. OpenTS looks for cells that the AI hasn't explored, the original game for those that the player hasn't. |

## Maps and campaigns

### Triggers

| In the map | In OpenTS |
| --- | --- |
| A `0` for easy, medium or hard in [`[Triggers]`](/formats/scenario-triggers/#triggers) | Set all three to `1` if the trigger should work at every [difficulty level](/systems/trigger-springing/#difficulty). The original game ignores a `0`. |
| A trigger whose owner in a multiplayer map is a country that nobody plays, such as `GDI` | In OpenTS, the trigger doesn't exist if its [owner](/systems/trigger-springing/#trigger-owner) isn't in the game. Set the owner to `Neutral`, which is in every match, if the events and actions don't depend on the owner. Otherwise, use [`Spawn1` to `Spawn8`](/formats/scenario-objects/#spawn-houses) for the player at a starting position. |
| [Enable Trigger](/mapping/actions/taction-enable-trigger/) to restart the time of a trigger that is already enabled | Add [Disable Trigger](/mapping/actions/taction-disable-trigger/) for the same trigger before it. |
| [Text Trigger...](/mapping/actions/taction-text-trigger/) or [Reveal around waypoint...](/mapping/actions/taction-reveal-some/) with numbers other than `0` after the text or waypoint | Set the four fields after it to `0`. OpenTS uses the first two, for the color and time of the text or for the radius of the reveal and whether high ground blocks the view. |
| [Sell building](/mapping/actions/taction-sell-attached/) to turn a deployed vehicle back into a vehicle | OpenTS sells it for credits. Bring in a new vehicle with [Reinforcement (team) \[at waypoint\]...](/mapping/actions/taction-reinforcements-special/) if you still need one. |
| A [`[Tutorial]`](/formats/tutorial-ini/) section in the map | Remove it if the texts from `tutorial.ini` should be shown. OpenTS uses the ones from the map first. |
| Text in place of a number in front of a line in `[Tutorial]`, such as `HELLO=...` | Give the line a whole number, and enter it in the trigger action too. OpenTS skips all others. |

### Houses

| In the map | In OpenTS |
| --- | --- |
| A house other than `GDI` or `Nod` that builds a base and has no [`ActsLike`](/keys/actslike/), such as `NOD2` | Set `ActsLike=Nod` if its name starts with `Nod`, otherwise `ActsLike=GDI`. This is what the original game does automatically. In OpenTS, the house keeps its own country, which normally isn't in the `Owner` of any building, so it [has nothing to build](/systems/mission-settings/#additional-houses). |
| A [`Player`](/keys/player/) other than `GDI` or `Nod` | Check the side of this country in `[Sides]`: it determines the sidebar and EVA. In the original game, the player always gets the Nod ones. To change only the voice, set [`SpeechSide`](/keys/speechside/) in `[Basic]`. |
| [`Allies`](/keys/allies/) in only one of two houses, if their harvesters should share refineries | Enter each house in the list of the other. OpenTS only lets harvesters unload if the alliance is mutual. |

### Units and crates

| In the map | In OpenTS |
| --- | --- |
| Units of the AI with the mission `Ambush` | Use `Guard` if they should wait where they are. In OpenTS, they start to hunt when the player discovers them, in the original game only when another AI does. |
| Crates on a multiplayer map | Delete them if you don't want them. The original game removes them. OpenTS places them even if crates are turned off. |

### Campaigns

| In the mission | In OpenTS |
| --- | --- |
| No [`Brief`](/keys/brief/) movie, or its file is missing | Write a [`[Briefing]`](/systems/campaign-progression/#briefing-text). OpenTS shows it when a player starts the mission, and without a text, the screen is empty. If the mission has a text in `mission.ini` or `mission1.ini`, that one is used instead. |
| Settings in `[SpecialFlags]`, such as [`DestroyableBridges=no`](/keys/destroyablebridges/), that are only in the map of an earlier mission | Repeat them in every map that needs them. OpenTS resets them before each mission. |
| [Local variables](/systems/trigger-springing/#variables) that are still set from the mission before | Use global variables. OpenTS clears local ones at the start, unless the map [sets a start value](/formats/scenario-triggers/#variables). |
| A movie with the name `INTR0.VQA` or `INTR1.VQA` | Rename it if `INTRO.VQA` should be played before the first mission. OpenTS looks for the one that belongs to the [`CD`](/keys/cd/) of the campaign first. |

## Sound and music

| In the mod | In OpenTS |
| --- | --- |
| A sound in `[SoundList]` of `sound.ini` whose number isn't in the list of `sound01.ini` | Move it to the [end of the list in `sound01.ini`](/formats/sound-ini/#soundlist). OpenTS always reads both files, so otherwise it comes before all sounds of `sound01.ini`, and triggers in existing maps play the wrong ones. If Firestorm is installed, the original game ignores `sound.ini`. |
| [`Volume`](/keys/volume/#scope-sounds) of a sound with a `%` | Write a number from `0` to `1`: `50%` becomes `0.5`. OpenTS ignores values with a `%`. |
| The same sound or track as `.AUD` and in another format, such as `.WAV` | Only include the one that you want. OpenTS also plays `.WAV`, `.OGG`, `.FLAC` and `.MP3`, and uses them [before `.AUD`](/systems/sound-effects/#audio-files). |
| No track that fits the [playlist](/systems/music/#playlist) of a side or mission | Set [`Normal=yes`](/keys/normal/) on at least one track without a `Side`, `Scenario` or `RequiredAddon`. Otherwise there is no music. The original game then plays the first track in the list. |
