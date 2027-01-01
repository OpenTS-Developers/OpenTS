---
title: Screenshots are now PNG files in the Screenshots folder
category: feature
release: 0.2.0
targets:
- type: command
  id: ScreenCapture
  effect: changed
credit:
- ZivDero
- Rampastring
- dkeeton
---

[Screenshots](/commands/screencapture/) are now saved as PNG files in the folder `Screenshots`, which is in the game's folder, or in the [user folder](/using/command-line/#user-directory) if there is one. Before, they were PCX files in the game's folder. Old screenshots aren't moved.

A screenshot now always has the resolution of the game. Before, it was scaled and shifted at some window sizes.

Rampastring and dkeeton are credited for the ts-patches patches that first saved screenshots in a folder and as PNG.
