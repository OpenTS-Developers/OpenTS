---
title: Fix multiplayer games overwriting the player's game speed setting
category: fix
release: 0.3.0
targets:
- type: key
  id: GameSpeed
  effect: changed
credit:
- ZivDero
---

A multiplayer game changed the player's [`GameSpeed`](/keys/gamespeed/) to the speed chosen in its setup screen, and then to every speed that any player chose during the match. The next time the settings were saved, this speed was written to `sun.ini`. Now a multiplayer game doesn't change the setting, even if the player chooses another speed during the match.
