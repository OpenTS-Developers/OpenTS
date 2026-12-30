---
title: Add automatic saves at regular intervals
category: feature
release: 0.2.0
targets:
- type: key
  id: AutoSaveInterval
  effect: added
- type: format
  id: save-games
  effect: changed
- type: format
  id: spawn-ini
  effect: changed
credit:
- ZivDero
- Rampastring
---

Missions and skirmish games are now [saved automatically](/systems/game-options/#autosaves). [`AutoSaveInterval`](/keys/autosaveinterval/) in `[Options]` of `sun.ini` sets the number of frames between two saves. The game uses five files in turn, `AUTOSAVE1.SAV` to `AUTOSAVE5.SAV` for missions and `AUTOSAVE_SKIRMISH1.SAV` to `AUTOSAVE_SKIRMISH5.SAV` for skirmishes, and continues with the next one after a saved game is loaded. Multiplayer games that are started from the menu have no automatic saves.

Clients set the interval with `AutoSaveGame` in `[Settings]` of the [launch file](/formats/spawn-ini/#automatic-saves), `spawn.ini`. In multiplayer, the computers of all players then write a [numbered multiplayer save](/formats/save-games/#numbered-multiplayer-saves) on the same frame. `NextSPAutoSaveId` and `NextSkirmishAutoSaveId` in the same section set the number of the first automatic save for missions and skirmishes.
