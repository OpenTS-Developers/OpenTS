---
title: Game data
summary: How to install OpenTS, which files of the original game it needs, where a player's files are, and what to do if the game doesn't start.
category: getting-started
source_files:
  - README.md
  - code/addon.cpp
  - code/gamedirs.cpp
  - docs/BUILDING.md
  - Run/place_steam_build_here
related:
  - type: using
    id: build-and-run
  - type: using
    id: configuration-files
  - type: format
    id: opents-ini
  - type: command
    id: launch:data-directory
  - type: command
    id: launch:user-directory
---

OpenTS only contains the program. The maps, graphics, sounds and movies come from Tiberian Sun.

## Installing

The easiest way is the [Tiberian Sun Client](https://www.moddb.com/mods/tiberian-sun-client). It is a complete game with OpenTS, so you don't need an installation of Tiberian Sun. You can also play online with it.

To add OpenTS to an installation that you already have:

1. [Download](/using/project-status/#downloads) the zip of an OpenTS release. If you aren't sure which one, take `Win32`.
2. Extract everything in it into the folder of the game, where `TIBSUN.MIX` is, and replace the files that are already there.
3. Start `Game.exe`.

With the files of the original game, a few things are different from before, such as the health of the Mammoth Mk. II. You can [restore the old values](/using/porting-tiberian-sun-mods/#without-a-mod).

`Game.exe` doesn't work alone: `Language.dll` contains its texts, and the folder `ui` its dialogs.

If you want to go on playing the original version too, put OpenTS into [another folder](/using/game-data/#keeping-the-data-somewhere-else) instead. OpenTS [can't load](/using/compatibility-and-saves/) saved games of the original version.

## Required files

A complete installation of the game has everything. If you copy the files yourself, these are the important ones:

| File | Contents | Required |
| --- | --- | --- |
| `TIBSUN.MIX` | Rules, graphics and sounds | Yes, unless a mod has [the archives in it](/formats/mix/#search-order) as separate files |
| `PATCH.MIX` | Rules from the last update of the original game | No, but without it, the rules can be older |
| `MAPS01.MIX`, `MAPS02.MIX` | Missions of GDI and Nod | For the campaigns |
| `MULTI.MIX` | Maps for skirmish and multiplayer | For these maps |
| `SCORES.MIX` | Music | No |
| `MOVIES01.MIX`, `MOVIES02.MIX` | Movies | No |
| `GMENU.MIX` | Pictures of the main menu, also in `EXPAND01.MIX` | No. Without them, the game has a simple menu |
| `SIDECD01.MIX`, `SIDECD02.MIX` | Files that are only used in missions, for GDI and Nod | No |

The game can use other archives too, and looks for them in [a certain order](/formats/mix/#search-order).

## Firestorm

Firestorm has its own files:

| File | Contents |
| --- | --- |
| `EXPAND01.MIX` | Rules, graphics and sounds |
| `MAPS03.MIX` | Missions |
| `SCORES01.MIX` | Music |
| `MOVIES03.MIX` | Movies |

If a mod has the contents of `EXPAND01.MIX` in other places, the game has to find two of its files there. Without `firestrm.ini`, the menu doesn't offer Firestorm. This file can be in a folder, in `PATCH.MIX` or in an `EXPAND` archive, but not in `TIBSUN.MIX`. If there is a `firestrm.ini` but no `SOUNDS01.MIX`, the game doesn't start. See the [search order](/formats/mix/#search-order).

## Keeping the data somewhere else

OpenTS can be in one folder, the original game in another, and the files of the player in a third:

```text title="Command Prompt"
Game.exe -DATADIR="C:\Games\Tiberian Sun" -USERDIR="D:\Saves\Tiberian Sun"
```

You can use one of these options without the other:

- [`-DATADIR`](/using/command-line/#data-directory) is the folder with the original game. The folder has to exist. OpenTS doesn't save anything there, unless you also choose it for `-USERDIR`.
- [`-USERDIR`](/using/command-line/#user-directory) is the folder for the [files of the player](/using/game-data/#files-of-the-player). The game creates it if it doesn't exist. With a different folder for each player, everyone has their own options and saved games.

Put a path with spaces in quotes. A path without a drive, such as `-DATADIR=Data`, starts in the folder with `Game.exe`. To start the game with a double-click, create a shortcut to `Game.exe` and add the options to the end of its target.

The game looks for a file in the folder from `-USERDIR` first, then next to `Game.exe`, and then in the folder from `-DATADIR`. After that, it looks in the folders [`INI`, `MIX` and `Maps`](/formats/opents-ini/#folders) inside the folder from `-DATADIR`, or next to `Game.exe` without this option. You can sort the files of a mod into them, or set other folders in [`opents.ini`](/formats/opents-ini/#folders). This file has to be in the folder from `-DATADIR`, or next to `Game.exe` without this option. It can also be in the folder `INI` or `MIX` there.

## Files of the player

These files are in the folder from `-USERDIR`, or next to `Game.exe` without this option:

| File or folder | Contents |
| --- | --- |
| [`sun.ini`](/systems/game-options/) | Options |
| [`keyboard.ini`](/formats/keyboard-ini/) | Hotkeys, if the player has changed them |
| [`Saved Games`](/formats/save-games/) | Saved games. The game doesn't list saves from other folders |
| [`Screenshots`](/commands/screencapture/) | Screenshots |
| [`stats.dmp`](/formats/stats-dmp/) | Result of a multiplayer match, if a client asks for it |
| `Debug` | [Debug logs](/using/debug-logging/) and [out-of-sync reports](/using/out-of-sync-reports/) |
| `.MPR` files | [Maps](/systems/starting-forces/#lan-games) that the game has downloaded from other players |

[Crash reports](/using/crash-reports/) are in the folder `Exceptions` next to `Game.exe`, even with `-USERDIR`.

## Startup errors

| Message | What to do |
| --- | --- |
| `Failed to initialize. Please reinstall.` | A file is missing or damaged. Usually `TIBSUN.MIX` isn't in the folder with `Game.exe` or in the one from `-DATADIR`. If it is, look into the [debug log](/using/game-data/#missing-files) |
| `Unable to initialize Language.dll, please reinstall Tiberian Sun.` | Extract `Language.dll` from the zip again, into the folder with `Game.exe` |
| `The data directory cannot be used:` | The game can't find the folder after `-DATADIR=`. Check the path, and whether it needs quotes |
| `The user directory cannot be used:` | The game can't create the folder after `-USERDIR=`. Choose one that you can write to |
| `The game could not start Direct3D, Vulkan or OpenGL on this computer, so it cannot be displayed.` | Update the driver of your graphics card. If `sun.ini` has a [`Renderer`](/keys/renderer/), set it to `0` |
| `Cannot open ...` and `Restore the ui folder supplied with this build beside the executable.` | Extract the folder `ui` from the zip again. If a mod [replaces files](/systems/ui-files/#replacing-files) from `ui`, try it without them |
| No message, the game closes immediately | OpenTS is already running, and a second copy needs [`-MULTIINSTANCE`](/using/command-line/#multiple-instances). Or the command line has an [option with `-X`](/using/command-line/) that this build doesn't know |
| The game starts, but there are no sides to choose from | The game hasn't found `rules.ini`, or no country in it has [`Multiplay=yes`](/keys/multiplay/). Check its name, folder and contents |

If a window with the title `OpenTS - fatal error` appears, the game has crashed and written a [crash report](/using/crash-reports/).

### Missing files

After `Failed to initialize. Please reinstall.`, the end of the [debug log](/using/debug-logging/#where-the-log-is-written) usually shows which file is the problem:

| Last lines of the log | File |
| --- | --- |
| `Failed to initialize bootstrap mixfiles!` | `CACHE.MIX`, which is in the original `TIBSUN.MIX` |
| `Failed to initialize fonts!` | A font in `CACHE.MIX`, such as `8POINT.FNT` |
| `Init Secondary Mixfiles.....` with `...Failed!!!` at the end | The last archive in this line |
| `Init Bulk Data` | `CONQUER.MIX`, `SOUNDS.MIX` or `SOUNDS01.MIX` is damaged |
| `Failed to load ART.INI!` | `art.ini` |
| `Failed to read SOUND.INI or SOUND01.INI!` | Both are missing, or have no sections |
| `Failed to read THEME.INI or THEME01.INI!` | Both are missing, or have no sections |
| `Failed to initialize Rules!` without `Failed to load` before it | `langrule.ini`. Remove it, and use [`langfs.ini`](/using/configuration-files/#translations) instead |

If a mod uses [other names](/formats/opents-ini/#the-files-it-reads) for its INI files, the log shows those.
