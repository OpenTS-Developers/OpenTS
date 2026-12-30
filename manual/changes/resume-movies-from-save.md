---
title: Resumed games now take PlayMoviesInMultiplayer from the save
category: fix
release: 0.3.0
targets:
- type: format
  id: spawn-ini
  effect: changed
credit:
- ZivDero
---

A game resumed with `LoadSaveGame=yes` in [`spawn.ini`](/formats/spawn-ini/#resuming-a-saved-game) used the `PlayMoviesInMultiplayer` of this file. Now the setting is stored in the save, and the resumed game plays movies only if movie playback was enabled when the game was saved.
