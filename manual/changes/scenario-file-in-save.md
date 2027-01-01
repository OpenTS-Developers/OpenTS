---
title: Allow saved games to include the map file, for restarting a loaded mission
category: feature
release: 0.2.0
targets:
- type: format
  id: save-games
  effect: changed
- type: system
  id: campaign-progression
  effect: changed
- type: format
  id: spawn-ini
  effect: changed
- type: format
  id: opents-ini
  effect: changed
credit:
- ZivDero
---

With [`CarryScenarioFile=yes`](/formats/opents-ini/#saved-games) in `[Saves]` of `opents.ini`, each saved game contains a copy of the map file, except on random maps. If the player then restarts the mission, or plays it again after a loss, the game uses this copy instead of the file on the disk.

This makes it possible to restart a mission that was loaded in the CnCNet client. Before, the restart read the `spawnmap.ini` that the client writes when it loads a saved game, which doesn't contain the mission.
