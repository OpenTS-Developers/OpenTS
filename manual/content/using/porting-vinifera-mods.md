---
title: Porting a Vinifera mod
summary: What to change in a mod for Vinifera so that it works the same way in OpenTS.
category: compatibility-migration
source_files:
  - code/uicontrol.cpp
  - code/init.cpp
  - code/rules.cpp
  - code/side.cpp
  - code/theater.cpp
  - code/techtype.cpp
  - code/aitrig.cpp
  - code/campaign.cpp
  - code/tutorial.cpp
  - code/themeini.cpp
  - code/vocini.cpp
  - code/launch/launchini.cpp
  - code/scenario.cpp
  - code/house.cpp
  - code/techno.cpp
  - code/weapon.cpp
  - code/warhead.cpp
  - code/bullet.cpp
related:
  - type: using
    id: porting-tiberian-sun-mods
  - type: using
    id: configuration-files
  - type: format
    id: ui-ini
  - type: format
    id: sound-ini
  - type: format
    id: theme-ini
---

Most settings from [Vinifera](https://github.com/Vinifera-Developers/Vinifera) work in OpenTS without changes. This page only lists those that work differently or have another name. Settings that OpenTS doesn't have yet are ignored and aren't listed here.

## ui.ini

| In the Vinifera mod | In OpenTS |
| --- | --- |
| `UnitGroupNumberOffset`, `InfantryGroupNumberOffset`, `AircraftGroupNumberOffset`, `BuildingGroupNumberOffset`, `UnitWithPipGroupNumberOffset`, `InfantryWithPipGroupNumberOffset`, `AircraftWithPipGroupNumberOffset`, `BuildingWithPipGroupNumberOffset` | Move them from `[Ingame]` to [`[Pips]`](/systems/band-selection/#group-numbers). The values are the same. |
| [`InfantryHealthBarPos`](/keys/infantryhealthbarpos/), [`UnitHealthBarPos`](/keys/unithealthbarpos/) | Swap the two numbers. OpenTS reads the horizontal one first, Vinifera the vertical one. |
| No `UnitHealthBarPos` | To put the health bar where Vinifera has it, set `UnitHealthBarPos=-16,-25`. The default in OpenTS is one pixel further to the right. |
| The file `uioverrides.ini` | Add its settings to `ui.ini`, because OpenTS doesn't read `uioverrides.ini`. If they are different for each side, put a complete `ui.ini` into the [archive of each side](/formats/ui-ini/#sides), and no loose one into the game folder. |

## Sidebar

| In the Vinifera mod | In OpenTS |
| --- | --- |
| [`Cameo`](/keys/cameo/) or [`SidebarImage`](/keys/sidebarimage/) with a PCX, PNG or BMP file | Convert the picture to an [SHP file](/systems/sidebar/#cameos) with a name of up to 24 characters. Superweapons can only use `SidebarImage`, in their section of `rules.ini`. |
| `SortDefensesAsLast=no` in `sun.ini` | OpenTS has no such option and sorts base defenses after the other buildings, unless they have a lower [`CameoSortOrder`](/keys/cameosortorder/). To sort one with the normal buildings, set [`SortCameoAsBaseDefense=no`](/keys/sortcameoasbasedefense/) on it in `rules.ini`. |
| `SortCameoAsBaseDefense=no`, or a building with `IsBaseDefense=yes` and without this setting | Set `SortCameoAsBaseDefense=no` in every rules file and map that has the section of the building. Otherwise, OpenTS uses the value of `IsBaseDefense`. In Vinifera, the default is always `no`. |
| Cameos sorted by side, ships after all other vehicles, superweapons by recharge time | OpenTS doesn't sort by any of these. Give the units, buildings and superweapons a [`CameoSortOrder`](/systems/sidebar/#cameo-order). |

## rules.ini

### Buildings and the AI

| In the Vinifera mod | In OpenTS |
| --- | --- |
| A side without a [`RegularPowerPlant`](/keys/regularpowerplant/), [`AdvancedPowerPlant`](/keys/advancedpowerplant/), [`PowerTurbine`](/keys/powerturbine/) or [`HunterSeeker`](/keys/hunterseeker/#scope-side) | Set them for every side after the second. See [Power plants and hunter-seekers](#power-plants-and-hunter-seekers). |
| [`AINavalYardAdjacency`](/keys/ainavalyardadjacency/) in `[AI]` | Lower it if the AI builds its naval yards too far away. When the AI looks for a place, OpenTS measures from all of its buildings, Vinifera only from its Construction Yards. These [settings for naval yards](/systems/ai-base-building/#naval-yards) apply to buildings with `WaterBound=yes`, not to those with `Naval=yes`. |
| [`FreeRadarOnLowPower=yes`](/keys/freeradaronlowpower/) in `[General]` | Move it to `[Basic]` in every map where it should apply. The map also needs `FreeRadar=yes`. |
| [`ProduceCashBudget`](/keys/producecashbudget/) | Set it to the total that the building really pays in Vinifera. With a budget of `1000` and payments of `100`, Vinifera stops after 900 credits, and OpenTS after 1000. Don't set `0`, which means no limit. |
| [`ProduceCashResetOnCapture=yes`](/keys/producecashresetoncapture/) | Check if you still want it. In OpenTS, every capture refills the budget, even if it was used up. In Vinifera, only a capture from a neutral owner does, and only if there was something left. |
| [`ProduceCashStartupOneTime=yes`](/keys/producecashstartuponetime/) | Set it to `no` if the bonus should be paid more than once. Vinifera only accepts a number such as `1` here and treats `yes` as `no`. |

### Theaters

| In the Vinifera mod | In OpenTS |
| --- | --- |
| `[TheaterTypes]` | Rename it to [`[Theaters]`](/formats/rules-registries/#theaters). This list replaces the original theaters, so enter `TEMPERATE` and `SNOW` too if you want to keep them. |
| `MMSuffix`, `ImageLetter`, `LowRadarBrightness`, `HighRadarBrightness` | Rename them to [`MM`](/keys/mm/), [`Char`](/keys/char/), [`BrightnessStart`](/keys/brightnessstart/) and [`BrightnessEnd`](/keys/brightnessend/). |
| A new theater without `HighRadarBrightness` | Set `BrightnessEnd=1.0`. The default in OpenTS is `1.6`, which makes high ground brighter on the radar. |

### Multiplayer

| In the Vinifera mod | In OpenTS |
| --- | --- |
| `BuildOffAlly` in `[MultiplayerDefaults]`, or no such setting | Players can only [build next to allies](/systems/base-adjacency/#building-next-to-allies) if the client sets `BuildOffAlly` in [`spawn.ini`](/formats/spawn-ini/#game-options) or in the [launch request](/formats/launch-request/). In Vinifera, it is also possible without any setting, except in games that its own spawner has started. |
| `EligibleForAllyBuilding` | Remove it. If the client allows it, players can by default build next to all buildings of their allies that have [`BaseNormal=yes`](/keys/basenormal/). To allow only Construction Yards, as Vinifera does by default, set [`BuildOffAllyAnyStructure=no`](/keys/buildoffallyanystructure/) in `[MultiplayerDefaults]`. |
| `AutoDeployMCV=yes` in `[MultiplayerDefaults]` | The client has to set it in [`spawn.ini`](/formats/spawn-ini/#game-options) or in the [launch request](/formats/launch-request/) instead. It then also deploys the starting MCVs of the AI, and works with any number of starting units. |
| A client that continues matches with `spawnSG.ini` | The client has to keep a copy of [`spawn.ini`](/formats/spawn-ini/#multiplayer-saves) itself when it starts a match. OpenTS doesn't write `spawnSG.ini`. |

### Units and Tiberium

| In the Vinifera mod | In OpenTS |
| --- | --- |
| [`ImmuneToEMP=no`](/keys/immunetoemp/) on a vehicle or building with `IsCoreDefender=yes` | Remove the line or set `yes` if it should be immune. In OpenTS, `yes` is the default for core defenders, and `no` turns the immunity off. |
| [`ReloadRate`](/keys/reloadrate/#scope-aircrafttype) of `0` or less on an aircraft | Set a very small number instead, such as `.001`. OpenTS uses the `ReloadRate` in `[General]` for `0` and negative numbers. |
| `DecloakToFire=no` on a unit or building | Set it on the [weapon](/keys/decloaktofire/) instead. If other units with this weapon should uncloak, give them a copy of it without the setting. |
| A Tiberium type without [`DamageToInfantry`](/keys/damagetoinfantry/), if a map or later file changes its `Power` | Set `DamageToInfantry`. Otherwise it changes together with `Power`. In Vinifera, it depends only on the first `Power`. |

### Weapons and warheads

| In the Vinifera mod | In OpenTS |
| --- | --- |
| `Torpedo=yes` on a projectile | Use `Level=yes`. See [Torpedoes](#torpedoes). |
| [`Suicide=yes`](/keys/suicide/#scope-weapontype) on a weapon | OpenTS doesn't fire the weapon, so its `Damage` has no effect. Set `Explodes=yes` on the unit. On the weapon, set `Range` below the explosion radius and remove `DeleteOnSuicide=yes`. The damage then depends on the unit's `Strength`. See [Suicide weapons](/systems/weapons/#suicide-weapons). This also destroys aircraft. In Vinifera, they are only destroyed with `DeleteOnSuicide=yes`. |
| `Explodes=yes` on a unit or building whose weapon has a warhead with [`CellSpread`](/keys/cellspread/) | Check how much damage it does when it is destroyed. In OpenTS, it explodes once, in Vinifera in several cells, and the damage adds up. The same goes for [`TiberiumExplosive=yes`](/keys/tiberiumexplosive/) if the warhead in [`C4Warhead`](/keys/c4warhead/) has a `CellSpread`. |
| `CellSpread` on a warhead against aircraft | Raise it if the explosions should reach as far as before. In Vinifera, aircraft in the air are hit at up to twice the distance. |
| `PassiveAcquire=no` for an armor type, on a unit with two weapons | Set it in the [warheads of both weapons](/keys/passiveacquire/#scope-warheadtype). OpenTS checks the weapon that the unit would use against the target, Vinifera mostly the primary one. |
| [`InfantryModifier`](/keys/infantrymodifier/), [`VehicleModifier`](/keys/vehiclemodifier/), [`AircraftModifier`](/keys/aircraftmodifier/), [`BuildingModifier`](/keys/buildingmodifier/) | Check which targets your units choose. In OpenTS, these settings also influence that, and how the AI rates its base defenses. With `0%`, units don't fire back at this type of attacker. |
| A warhead whose damage to `heavy` is changed to or from `0%` in a map or later file | Set [`Organic`](/keys/organic/) on the warhead: `yes` if the first file has `0%`, otherwise `no`. Without it, OpenTS uses the last value to determine what infantry with this warhead attacks by itself, Vinifera the first one. |

### Power plants and hunter-seekers

`[General]` contains power plants and hunter-seekers for GDI and Nod, such as [`GDIPowerPlant`](/keys/gdipowerplant/) and [`NodHunterSeeker`](/keys/nodhunterseeker/). OpenTS and Vinifera use them for different sides:

| Settings in `[General]` | OpenTS | Vinifera |
| --- | --- | --- |
| For GDI | The first side in `[Sides]` | All sides with `GDI` in their ID |
| For Nod | The second side | All other sides |

So a third side has none of them in OpenTS: its hunter-seeker superweapon doesn't launch a hunter-seeker, and its AI only builds [power plants from `BuildPower`](/systems/ai-base-building/#power-plants). Set them in the section of the side. With these, a side without `GDI` in its ID has the same ones as in Vinifera:

```ini title="rules.ini"
[SOMESIDE]                  ; side from [Sides]
RegularPowerPlant=NAPOWR
AdvancedPowerPlant=NAAPWR
HunterSeeker=NHUNTER        ; the value of NodHunterSeeker
```

Do the same for the first two sides if the ID of the first one doesn't contain `GDI`, or if the ID of the second one does. There, also set the type that the side shouldn't have to `none`: `PowerTurbine=none` for a side like Nod, `AdvancedPowerPlant=none` for one like GDI.

### Torpedoes

In place of `Torpedo=yes`, a projectile needs these three settings:

```ini title="rules.ini"
[SOMEPROJECTILE]        ; BulletType
Level=yes
AG=no                   ; not at targets on land
AN=yes                  ; at targets on water and beaches
```

[Torpedoes](/systems/projectile-flight/#torpedoes) of OpenTS behave differently in a few ways:

- They can be fired at targets on beaches and go on over beaches. They explode when they reach other land. In Vinifera, they stop at the beach.
- Enemy ships in their way don't stop them.
- To hit [submerged](/systems/cloaking/#submarines) units, they also need [`AS=yes`](/keys/as/).

## ai.ini

| In the Vinifera mod | In OpenTS |
| --- | --- |
| The Side field of an [AI trigger](/mapping/ai-triggers/) | Enter the side's position in `[Sides]`, not the country's position in `[Houses]`. Both are counted from `1`, and `0` is still for everyone. |

If each country has the same position in `[Houses]` as its side in `[Sides]`, you don't have to change anything. This is an example where it isn't the same:

```ini title="rules.ini"
[Houses]
0=GDI
1=Nod
2=Neutral
3=Special
4=Forgotten             ; example country

[Sides]
GDI=GDI
Nod=Nod
Civilian=Neutral
Mutant=Special,Forgotten
```

An AI trigger for `Forgotten` has a `5` in Vinifera, because it is the fifth country. In OpenTS, it needs a `4`, because `Mutant` is the fourth side.

The AI trigger is then for all countries of this side. With [`ActsLike`](/keys/actslike/), the side of the country in `ActsLike` counts. In missions, you can still limit it to one country with the Owner field. In skirmish and multiplayer, this isn't possible.

## Campaigns and maps

| In the Vinifera mod | In OpenTS |
| --- | --- |
| Trigger events `56` to `79`, which compare variables | Replace them with [Global is set...](/mapping/events/tevent-global-set/), [Local is set...](/mapping/events/tevent-local-set/) and similar events, because variables in OpenTS can only be set or cleared. Delete all fields of the old event: it has four or five, and OpenTS expects [three](/formats/scenario-triggers/#events). If you don't replace it, it is always true, and all events after it are wrong. |
| `IntroMovie` in `battle.ini` | Rename the movie. Its name depends on the [`CD`](/keys/cd/) of the campaign, such as `INTR0.VQA` for `CD=0`. Campaigns with the same `CD` have the same movie. If there is no such file, OpenTS plays `INTRO.VQA`. For a campaign without a movie, set `CD=2`. |
| `HELLO=...` or another name instead of a number in [`[Tutorial]`](/formats/tutorial-ini/) | Give it a whole number, and enter this number in the [trigger action](/mapping/actions/taction-text-trigger/) too. OpenTS skips all other lines. |
| `{{g_...}}` or `{{l_...}}` in a text of `[Tutorial]`, for the value of a variable | OpenTS shows this as it is written. Write a separate message for each case and use a different trigger to show each message. |

## theme.ini

| In the Vinifera mod | In OpenTS |
| --- | --- |
| `FadeOutSeconds` in `[General]` | Rename it to [`FadeOut`](/keys/fadeout/). |
| `CrossFading=yes` and `CrossFadeSeconds` in `[General]` | Replace both with [`CrossFade`](/keys/crossfade/) and the value of `CrossFadeSeconds`. If that is missing, use `CrossFade=10`. With `CrossFading=no`, remove both and don't set `CrossFade`. |
| The same number in front of a track in `theme.ini` and `theme01.ini` | Use a different number in [`theme01.ini`](/formats/theme-ini/#track-list). In OpenTS, the track replaces the one in `theme.ini`. |
| A track ID with more than 31 characters | Shorten it in `[Themes]` and in the name of its section. Then set [`Sound`](/keys/sound/) to the name of the audio file, or rename the file too. |
| [`Name`](/keys/name/#scope-themes) with more than 63 characters | Shorten it, or the end is cut off. |
| [`Volume`](/keys/volume/#scope-themes) with a `%`, or above `1` | Write a number from `0` to `1`: `50%` becomes `0.5`, and everything above `1` becomes `1`. OpenTS ignores values with a `%`, and reads `1.5` as 1.5%. |
| [`Side`](/keys/side/#scope-themes) of the same track in both `theme.ini` and `theme01.ini` | Write all sides into `theme01.ini`. OpenTS only uses this list, Vinifera both together. |
| [`RequiredAddon=1`](/keys/requiredaddon-campaign/#scope-themes) | Set it to `0` if the track should also be in the playlist while Firestorm is turned off. For Vinifera, it is enough that Firestorm is installed. |

If a track exists in several formats, the rule for [audio files](#audio-files) applies.

## sound.ini

### Defaults

| In the Vinifera mod | In OpenTS |
| --- | --- |
| No [`Range`](/keys/range/#scope-sounds) in `[Defaults]` | Add `Range=10`. The default in OpenTS is `28`, so sounds can be heard from much farther away. |
| No [`Limit`](/keys/limit/) in `[Defaults]` | Add `Limit=5`. The default in OpenTS is `3`. OpenTS counts the copies of a sound. Vinifera counts the copies of an audio file, so sounds with the same file share the limit. |
| Settings in `[Defaults]` other than `Limit`, `Range`, `Priority`, `Volume` and `MinVolume` | Remove them if they shouldn't apply to all sounds. OpenTS [uses them](/formats/sound-ini/#defaults) for sounds that don't have the setting, except `Sounds`. Vinifera ignores them. |

### Sounds

| In the Vinifera mod | In OpenTS |
| --- | --- |
| The same number in front of a sound in `sound.ini` and `sound01.ini` | Use a different number in [`sound01.ini`](/formats/sound-ini/#soundlist). In OpenTS, the sound replaces the one in `sound.ini`. |
| A sound ID or the name of an audio file with more than 31 characters | Shorten it everywhere, including the name of the section or file. |
| More than 32 files in [`Sounds`](/keys/sounds/) | Remove some. OpenTS only uses the first 32. |
| [`Volume`](/keys/volume/#scope-sounds) or [`MinVolume`](/keys/minvolume/) with a `%`, or above `1` | Write a number from `0` to `1`: `50%` becomes `0.5`, and everything above `1` becomes `1`. OpenTS ignores values with a `%`, and reads `1.5` as 1.5%. |
| [`Delay`](/keys/delay/) in whole seconds | Add a decimal point: `Delay=2,5` becomes `Delay=2.0,5.0`. Without it, the numbers are milliseconds. OpenTS only pauses between the repeats of a loop, not between the files with `Control=ALL`. With `PREDELAY`, there is a pause before the start and between repeats, but in Vinifera only before the start. |
| `Limit=0` or `Range=0` to turn a sound off | Set `Volume=0`. In OpenTS, `Limit=0` means no limit, and `Range=0` works like `1`. |
| [`VShift`](/keys/vshift/) | OpenTS can only make a sound quieter at random, not louder. Raise `Volume` to the highest value that you want, and write how much quieter it can be: `Volume=0.8` with `VShift=0,20` becomes `Volume=1` with `VShift=20`. |
| [`FShift`](/keys/fshift/) below `-50` | The lowest value in OpenTS is `-50`, which is half the pitch. For a deeper sound, change the audio file. |
| [`Control=LOOP SEQUENTIAL`](/keys/control/) | Use `LOOP ALL` to play the files one after another. With `SEQUENTIAL`, OpenTS repeats the same file until the sound ends. With `LOOP ALL`, [`Loop`](/keys/loop/) counts how often the whole list is played, so divide it by the number of files. The result has to be at least `1`, because `0` repeats the sound forever. |
| `Control=LOOP RANDOM` | OpenTS chooses one file at the start and repeats it. If it should change, use `LOOP ALL`, which plays the files in a fixed order. |
| `Control=ATTACK DECAY` with only two files in `Sounds` | Remove `DECAY`. The first file is then the [attack](/systems/sound-effects/#attack-and-decay) and the second one the main part, as in Vinifera. |

`LoopLimit` still works. OpenTS uses it if the sound has no `Loop`.

### Audio files

If a sound or track exists in several formats, such as `GUN5.FLAC` and `GUN5.WAV`, only include the one that you want. Vinifera looks for `.FLAC` first, OpenTS for `.WAV`, then `.OGG` and [the others](/systems/sound-effects/#audio-files).
