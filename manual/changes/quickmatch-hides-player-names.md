---
title: Allow clients to hide the names of the players in a quick match
category: feature
release: 0.2.0
targets:
- type: format
  id: spawn-ini
  effect: changed
- type: system
  id: chat
  effect: changed
- type: system
  id: multiplayer-score-screen
  effect: changed
credit:
- ZivDero
- dkeeton
---

With `QuickMatch=yes` in the `[Settings]` section of [`spawn.ini`](/formats/spawn-ini/), the match shows `Player 1` to `Player 8` instead of the names. Each player has the same number on all computers. The real names are still in `spawn.ini` and in the debug log.

A player name with 40 or more characters overwrote memory when the radar showed the list of players. This no longer happens.

dkeeton is credited for the ts-patches patch that first hid the names in a quick match.
