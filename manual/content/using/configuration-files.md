---
title: Configuration files
summary: Which INI file to edit for what, and what to do so that the game uses your changes.
category: configuration
source_files:
  - code/init.cpp
  - code/options.cpp
  - code/sun.h
related:
  - type: using
    id: game-data
---

## Mods

| To change | File | For Firestorm |
| --- | --- | --- |
| [Units, buildings, weapons and general rules](/formats/rules-registries/) | `rules.ini` | `firestrm.ini` |
| [Rules for skirmish and multiplayer only](/formats/multiplayer-rules/) | `mplayer.ini` | `mplayerfs.ini` |
| [Graphics of units](/systems/unit-artwork/), buildings and animations | `art.ini` | `artfs.ini` |
| Teams of the AI: [AI triggers](/mapping/ai-triggers/), TeamTypes, scripts and TaskForces | `ai.ini` | `aifs.ini` |
| [Sounds](/formats/sound-ini/) | `sound.ini` | `sound01.ini` |
| [Music](/formats/theme-ini/) | `theme.ini` | `theme01.ini` |
| [List of campaigns](/systems/campaign-progression/) | `battle.ini`, or your own file with a name such as `battlemymod.ini`, not in a MIX archive | `battlefs.ini` |
| [Map selection between missions](/formats/mapsel-ini/) | `mapsel.ini` | `mapsel01.ini` |
| [Tile sets of a theater](/formats/theater-control/) | `temperat.ini`, `snow.ini` | The same |
| [Changing light](/systems/map-generation/#time-of-day) and [ion storms](/systems/map-generation/#ion-storms) on random maps | `morning.ini`, `day.ini`, `dusk.ini`, `night.ini`, `ion.ini` | The same |
| [Action lines, health bars and control group numbers](/formats/ui-ini/) | `ui.ini` | The same |
| [Look of the dialogs](/systems/ui-files/) | Files in the folder `ui` | The same |
| [Names of most of these files, and the folders for them](/formats/opents-ini/) | `opents.ini` | The same |

The files for Firestorm normally only contain what is new or different. In most cases, the game reads them [after the normal ones](/formats/opents-ini/#the-files-it-reads). `mapsel01.ini` is used instead of `mapsel.ini`. `sound01.ini`, `theme01.ini` and `battlefs.ini` also apply when Firestorm is turned off.

You can look up settings in the [INI reference](/reference/), and how to write them in [INI syntax](/formats/ini-syntax/). Settings from [mods for the original game](/using/porting-tiberian-sun-mods/), from [Red Alert 2](/using/porting-red-alert-2-settings/) and from mods for [Vinifera](/using/porting-vinifera-mods/) can need changes.

### Translations

Put the translated names of units and buildings into `langfs.ini`. The game uses it with and without Firestorm:

```ini title="langfs.ini"
[MMCH]
Name=Titan              ; your translation
```

Don't edit or create a `langrule.ini`. The game reads this file too, but doesn't start if the checksum in its `[Digest]` section is wrong or missing.

## Maps and missions

Triggers, teams and all other parts of a mission are in the [map file](/mapping/). It can also change [rules](/systems/mission-settings/#rules-in-maps) for this map only.

Some texts of missions can be in other files:

| To change | File | For Firestorm |
| --- | --- | --- |
| [Texts that triggers show](/formats/tutorial-ini/) | Map, or `tutorial.ini` | The same |
| [Name and briefing](/systems/campaign-progression/#briefing-text) | Map, or `mission.ini` | `mission1.ini` |

## Player options

| To change | File |
| --- | --- |
| [Resolution, volume and other options](/systems/game-options/) | `sun.ini` |
| [Hotkeys](/formats/keyboard-ini/) | `keyboard.ini` |

Edit `sun.ini` only while the game is closed, because the game overwrites it.

Programs that start the game, such as clients, use [`spawn.ini`](/formats/spawn-ini/) or a [launch request](/formats/launch-request/). There are also [command line options](/using/command-line/).

## Editing a file

The INI files of the original game are in MIX archives. Extract the one that you need with a program for MIX files, change it, and put it into the game's folder. A mod can also have its own [folders](/formats/opents-ini/#folders) for INI files. Files in folders are used [before those in archives](/formats/mix/#search-order).

Many of these files are in several archives. Take the one from the archive that comes first in the [search order](/formats/mix/#search-order): the original `rules.ini`, `art.ini` and `ai.ini` are in `PATCH.MIX`, and there is an older version of them in `TIBSUN.MIX`.

The game only uses the first copy that it finds, and doesn't combine it with others of the same name. So your file has to be complete, not only contain your changes. If a player has [saved](/formats/opents-ini/#files-the-game-writes) a `sun.ini` or `keyboard.ini`, it is normally used instead of the one from a mod. If you want to include one of these two with a mod, put it into the folder `INI`, because the game overwrites the ones next to `Game.exe`.

## Testing changes

- After changing an INI file, restart the game.
- After changing a map, start it again from the menu. If you restart the mission instead, the game normally uses the old version.

If a change has no effect, there may be another copy of the file that is found first. The debug log also lists some [mistakes in INI files](/formats/ini-syntax/#debug-log), such as settings that appear twice.
