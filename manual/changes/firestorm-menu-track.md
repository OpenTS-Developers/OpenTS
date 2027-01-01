---
title: Fix the Firestorm menu music playing in Tiberian Sun
category: fix
release: 0.2.0
targets:
- type: system
  id: music
  effect: changed
credit: [ZivDero]
---

If Firestorm was installed, the main menu played the track `FSMENU` even when the game was running as Tiberian Sun. Now it plays [`INTRO`](/systems/music/#menus-and-screens) then, and `FSMENU` only while Firestorm is running.
