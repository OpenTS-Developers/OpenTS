---
title: Skirmish and multiplayer setup now starts with the player's game speed
category: fix
release: 0.3.0
targets:
- type: key
  id: GameSpeed
  effect: changed
credit:
- ZivDero
---

The skirmish menu and the host's screen for a multiplayer game used to start with the speed of the last game that was set up in one of them, or with the fastest speed if there was none. Now they start with the player's [`GameSpeed`](/keys/gamespeed/).
