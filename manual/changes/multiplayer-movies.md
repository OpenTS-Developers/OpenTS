---
title: Allow clients to turn on the movies of a map in skirmish and multiplayer
category: feature
release: 0.2.0
targets:
- type: system
  id: multiplayer-movies
  effect: added
- type: format
  id: spawn-ini
  effect: changed
- type: format
  id: vqa
  effect: changed
- type: key
  id: Win
  effect: changed
- type: key
  id: Lose
  effect: changed
- type: action
  id: TACTION_PLAY_MOVIE
  effect: changed
- type: action
  id: TACTION_PLAY_INGAME_MOVIE
  effect: changed
credit: [ZivDero, Rampastring]
---

With `PlayMoviesInMultiplayer=yes` in `[Settings]` of [`spawn.ini`](/formats/spawn-ini/), skirmish and multiplayer matches now play the [movies of the map](/systems/starting-forces/#movies). These are the movies at the start, those from triggers and scripts, movies on the radar, and `Win` or `Lose` after the score screen. Before, the game read this setting, but it had no effect.

In a network game, a full-screen movie only ends early when all players have pressed Escape. `Win` and `Lose` after the score screen are different: each player can skip them alone.

Rampastring wrote the Vinifera feature that this is based on.
