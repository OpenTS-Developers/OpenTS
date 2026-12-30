---
title: Fix rules from a map staying active in later games
category: fix
release: 0.3.0
targets:
- type: format
  id: multiplayer-rules
  effect: changed
- type: format
  id: powerups
  effect: changed
credit:
- ZivDero
---

A map or [`mplayer.ini`](/formats/multiplayer-rules/) can set values in sections such as `[General]`, `[CombatDamage]`, [`[Powerups]`](/formats/powerups/) or the sections of the land types. If the rules files didn't set the same key, the value was also used in later games, until the game was restarted. Now these sections are reset each time a map is loaded.
