---
format_id: opents-ini
title: OPENTS.INI
summary: Sets the folders in which the game looks for files, the names of the INI files, the first palettes, and whether saved games include the map.
kind: file
source_files:
  - code/deploymentconfig.cpp
  - code/gamedirs.cpp
  - code/init.cpp
filenames:
  - OPENTS.INI
related:
  - type: command
    id: launch:data-directory
  - type: command
    id: launch:user-directory
  - type: using
    id: game-data
---

With `opents.ini`, a mod can sort its files into folders and use other names for its INI files. The file is optional, and so is every setting in it. The options of the player are in another file, [`sun.ini`](/systems/game-options/).

With this example, the game looks for files in the folders `Mod`, `INI` and `MIX`, and uses `modrules.ini` instead of `rules.ini`:

```ini title="opents.ini"
[Paths]
SearchPaths=Mod,INI,MIX

[Files]
Rules=modrules.ini
```

Put the file into the game's own folder, or into its `INI` or `MIX` folder. If the game was started with [`-DATADIR`](/using/command-line/#data-directory), it looks in that folder and its `INI` and `MIX` folders instead. `opents.ini` can't be in a MIX file. The game only reads it when it starts.

## Folders

```ini title="opents.ini"
[Paths]
SearchPaths=INI,MIX,Maps ; folders, with commas between them
```

The game always looks in its own folder, and then in these folders in this order. Your list replaces the default, so repeat `INI`, `MIX` and `Maps` if you use them. Don't put semicolons between the folders, because everything after a semicolon is a comment.

The folders are inside the game's own folder, or inside the one set with [`-DATADIR`](/using/command-line/#data-directory).

If all files are in the game's own folder, use `SearchPaths=.` to turn off the default folders. An empty `SearchPaths=` doesn't do that.

## The files it reads

These are all file names that can be changed, with their defaults:

```ini title="opents.ini"
[Files]
Rules=RULES.INI
RulesExpansion=FIRESTRM.INI ; without this file, there is no Firestorm
Art=ART.INI
ArtExpansion=ARTFS.INI
AI=AI.INI
AIExpansion=AIFS.INI
Sound=SOUND.INI
SoundExpansion=SOUND01.INI
Theme=THEME.INI         ; music
ThemeExpansion=THEME01.INI
Battle=BATTLE.INI       ; campaigns
BattleExpansion=BATTLEFS.INI
LanguageRules=LANGRULE.INI
LanguageRulesExpansion=LANGFS.INI ; translated names
MultiplayerRules=MPLAYER.INI ; rules for skirmish and multiplayer
MultiplayerRulesExpansion=MPLAYERFS.INI
Tutorial=TUTORIAL.INI   ; texts of missions
UI=UI.INI               ; action lines, health bars, group numbers
Settings=SUN.INI        ; options of the player
```

Enter only the name of the file. The game looks for it in the [usual folders](/formats/opents-ini/#the-order-files-are-searched-for-in) and in the MIX files, except for `Settings`, which can't be in a MIX file. If you add a folder to the name in `Settings`, players with their own [user folder](/using/command-line/#user-directory) no longer have their own options.

The names with `Expansion` are the Firestorm versions. If they are used, the game reads them after the normal file:

| Setting | When the file is used |
| --- | --- |
| `RulesExpansion`, `ArtExpansion`, `AIExpansion`, `MultiplayerRulesExpansion` | Only in games with Firestorm, except for the lists below |
| `SoundExpansion`, `ThemeExpansion`, `BattleExpansion`, `LanguageRulesExpansion` | Always, if the file exists |

Even in games without Firestorm, the game uses the [theaters](/formats/rules-registries/#theaters) from `RulesExpansion` and the `[Movies]` list from `ArtExpansion`.

The rules files are read in this order, and a later one overrides the ones before it:

1. `Rules`
2. `LanguageRules`
3. `RulesExpansion`
4. `LanguageRulesExpansion`
5. `MultiplayerRules` and then `MultiplayerRulesExpansion`, only in skirmish and [multiplayer](/formats/multiplayer-rules/)

Put translated names into the file from `LanguageRulesExpansion`. The game doesn't start if the file from `LanguageRules` has a wrong or missing checksum in `[Digest]`.

You don't need a setting to add campaigns. The game reads all files in its folders whose names start with `battle` and end with `.ini`, such as `battle2.ini`, in alphabetical order. The file from `BattleExpansion` is always the last one. A later file can also change a campaign of an earlier one, but only if it lists it in its `[Battles]` too.

## Palettes

The game has two palettes for the time before the first map is loaded:

```ini title="opents.ini"
[Palettes]
Scheme=UNITSNO.PAL      ; for units, buildings and the colors of players
Game=TEMPERAT.PAL       ; for everything else
```

Each map then normally uses the palettes of its theater instead, which depend on [`Root`](/keys/root/) and [`Suffix`](/keys/suffix/#scope-theater). Only terrain objects with [`SpawnsTiberium=yes`](/keys/spawnstiberium/) and voxel animations without an owner have the `Scheme` palette on every map.

Both files have to be in a [cached archive](/formats/mix/#caching), such as `CACHE.MIX`. If the game doesn't find one, it starts without it and writes the name to the [debug log](/using/debug-logging/).

## Saved games

```ini title="opents.ini"
[Saves]
CarryScenarioFile=no    ; boolean, yes: saved games include the map file
```

When a player loads a saved game and then restarts the mission, the game normally reads the map from its file again. Set this to `yes` if the file may be different by then. This happens with clients that write each mission to `spawnmap.ini`: after they load a saved game, this file can be missing or contain another mission.

Each saved game gets larger by about the compressed size of the map. The setting only changes new saves, and randomly generated maps are never included.

## The order files are searched for in

The game uses the first file with the right name that it finds in these folders:

1. the user folder, if the game was started with [`-USERDIR`](/using/command-line/#user-directory)
2. the game's own folder
3. the data folder, if the game was started with [`-DATADIR`](/using/command-line/#data-directory)
4. the folders in `SearchPaths`, in their order
5. the `ui` folder in the game's own folder

It only looks in the [MIX files](/formats/mix/#search-order) after that, so a file in a folder normally replaces one in a MIX file. There are exceptions: movies, the palettes above and most SHP files are normally only read from MIX files.

Some files are found by a part of their name: campaigns (`BATTLE*.INI`), multiplayer maps (`*.MPR` and `*.PKT`), and the archives `MAPS*.MIX` and `MOVIES*.MIX`. The game uses all of them, from all folders. If two have the same name, only the one from the first folder is used.

This order doesn't apply to the file of a [launch request](/formats/launch-request/), which the game opens at the path that was given. [Saved games](/formats/save-games/) are always in the folder `Saved Games`, and [screenshots](/commands/screencapture/) in `Screenshots`. Both are in the user folder, or in the game's own folder if there is none.

## Files the game writes

The game saves options, hotkeys and all other files of the player in the user folder, or in its own folder if there is none. A few files don't follow this rule: [crash reports](/using/crash-reports/) and `mpstats.txt` are always in the game's own folder.

If your mod comes with its own `sun.ini` or `keyboard.ini`, put it into the `INI` folder, not into the game's own folder. The game reads it as long as the player has no file with this name. After that, the player's file is used, and an update of the mod doesn't overwrite it. If the player deletes that file, the game uses yours again. In the game's own folder, the game would overwrite your file, or delete it when the player resets the hotkeys.
