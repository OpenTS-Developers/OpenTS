---
title: Add an option that draws maps as PNG pictures, for example for a lobby
category: feature
release: 0.2.0
targets:
- type: command
  id: launch:capture
  effect: added
- type: command
  id: launch:capture-map
  effect: added
- type: command
  id: launch:capture-output
  effect: added
- type: format
  id: capture-ini
  effect: added
credit: [ZivDero]
---

The new command line option `-CAPTURE=<file>` draws a map with its own lighting and without the interface. The [INI file](/formats/capture-ini/) that you enter there sets the map, the area, the shroud, the players, and how many frames the game runs before it draws the picture. For a picture with the default settings, `-CAPTUREMAP` and `-CAPTUREOUT` are enough.

The game doesn't open a window or display a message, and its exit code says whether it worked. So a script can make new pictures for all maps of a map pack.
