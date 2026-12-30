---
title: Add hotkeys to save and load without a menu
category: feature
release: 0.2.0
targets:
- type: command
  id: QuickSave
  effect: added
- type: command
  id: QuickLoad
  effect: added
- type: format
  id: save-games
  effect: changed
credit: [ZivDero]
---

[Quick Save](/commands/quicksave/) saves a mission or skirmish immediately, and [Quick Load](/commands/quickload/) loads this save. There is one file for missions, `QUICKSAVE.SAV`, and one for skirmishes, `QUICKSAVE_SKIRMISH.SAV`. A message says whether saving has worked, or that there is no quick save that can be loaded, for example because it is from another version.

Neither hotkey has a default key. They don't work in multiplayer, while a recording is playing, while the player has no control, or when the game is already won or lost.
