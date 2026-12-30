---
title: Allow mods to replace the icon of the game's window
category: feature
release: 0.2.0
targets:
- type: system
  id: ui-files
  effect: changed
credit:
- ZivDero
---

A file with the name `icon.png` now replaces the [icon of the window](/systems/ui-files/#window-icon), which Alt+Tab shows too. Put it into the `ui` folder next to the executable, or into a folder that is searched before it, and restart the game. It can't be in a MIX archive.
