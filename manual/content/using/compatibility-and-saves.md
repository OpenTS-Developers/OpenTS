---
title: Compatibility and saved games
summary: Which saved games still work after an update of OpenTS or a mod, and what has to be the same for all players in a match.
category: compatibility-migration
source_files:
  - README.md
  - code/loaddlg.cpp
  - code/saveload.cpp
  - code/savever.cpp
related:
  - type: using
    id: project-status
---

| To do this | What has to be the same |
| --- | --- |
| Load a saved game | The version of OpenTS that wrote it. Use the same mod too, but the game doesn't check this |
| Play a LAN game | The version of OpenTS, the mod and the map, for all players. The lobby checks the version and most INI files |
| Play a match started by a client | The same as in a LAN game, but only the client can check it before the start |

The version is in the corner of the title screen.

## Updating OpenTS

**After an update to a new version, the old saved games normally can't be loaded anymore.** They also don't work in a version that is older than the one that saved them, and there is no way to convert them. Saved games of the original Tiberian Sun can't be loaded either.

Before you update, finish the mission or skirmish that you want to continue. You can also make a copy of the whole game folder and use the old version there until you have finished.

An update doesn't delete the old files, but they aren't in the list anymore. Quick Load says `No quick save to load.` if the quick save is from another version. If you go back to the old version, they work again, as long as the new one hasn't replaced them: autosaves and quick saves always have the [same file names](/formats/save-games/#files), and a new multiplayer match deletes the multiplayer saves.

With developer builds, saved games can stop working even if both builds show the same version. These builds have a hidden number that changes when the format of saved games or the simulation changes. A client can read it from the [version stamp](/formats/save-games/#version-stamp) in the file.

## Changing a mod

A saved game contains the units, weapons and other settings from the rules, but no graphics or sounds. So if you change your mod and then load an older save:

- Changes in `rules.ini` normally have no effect, and neither do many of those in `art.ini`. To test them, start the mission again. [`ToTile`](/systems/base-adjacency/#pavement) is an exception: buildings that are placed later use the new value.
- New versions of existing graphics and sounds are used immediately. If you have removed a file that the save needs, the graphic or sound is missing in the game, or the save can't be loaded.
- If the player restarts the mission or goes on to the next one, the game uses the new rules and maps. If the game was saved with [`CarryScenarioFile=yes`](/formats/opents-ini/#saved-games), a restart uses the map from the save instead.

The game doesn't notice if a save is from another mod. It shows it in the list and tries to load it. To avoid this, give each mod its own game folder, or start it with its own folder for the player's files, with [`-USERDIR`](/using/command-line/).

Saved games of a mission or skirmish with Firestorm can normally only be loaded if Firestorm is installed.

## Multiplayer

All players need the same version of OpenTS, the same mod and the same map. If the mod is different, the match can end with [`Scenarios don't match.`](/systems/reconnect-dialog/#scenarios-dont-match) at the start or [go out of sync](/systems/reconnect-dialog/#out-of-sync-games) later.

It isn't enough to have the same INI files. Tiles and the SHP files of animations also affect the match: tiles determine where units can move and where players can build, and the number of frames in an SHP file can determine how long an animation does damage. So give all players the complete mod. Sounds, music, movies and the player's own options can be different.

In a LAN game, players can't join if they have another version or if one of the [compared INI files](/formats/multiplayer-rules/#same-files-for-everyone) is different. If only the files are different, they also see `Game versions incompatible.` The lobby doesn't compare graphics, tiles or the hidden number of developer builds, so with these, everyone should use the same build.

In a match started by a client, the game itself doesn't compare versions or files before loading. After loading, it finds many differences, but not all. If a match has gone out of sync, the [reports](/using/out-of-sync-reports/#different-files) can show which files are different.

To continue a multiplayer match from a save, each player needs [their own save file](/formats/save-games/#numbered-multiplayer-saves).

## Win32 and x64

All players in a match should use the same program, Win32 or x64, because matches between the two haven't been tested. This also applies to saved games: load them with the program that wrote them. The game doesn't warn about this, because both programs have the same version.
