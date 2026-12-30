---
title: Fix games started with spawn.ini overwriting the player's game speed setting
category: fix
release: 0.3.0
targets:
- type: key
  id: GameSpeed
  effect: changed
credit:
- ZivDero
---

If the settings were saved during a game that was started with [`spawn.ini`](/formats/spawn-ini/), such as when the player confirmed Game Controls, the speed from this file was written to `sun.ini`. Now the [`GameSpeed`](/keys/gamespeed/) in `sun.ini` only changes if the player chooses another speed during a mission or skirmish.
