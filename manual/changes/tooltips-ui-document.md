---
title: Allow mods to change the font and colors of the tooltips
category: feature
release: 0.2.0
targets:
- type: system
  id: ui-files
  effect: changed
- type: system
  id: sidebar
  effect: changed
credit:
- ZivDero
---

The tooltips on the map and the sidebar are now made with `gametip.rml` in the [`ui` folder](/systems/ui-files/#tooltips). They have the same font, colors and border as before. A mod can change them in `gametip.rcss`, and use any other [font of the game](/systems/ui-files/#game-fonts).
