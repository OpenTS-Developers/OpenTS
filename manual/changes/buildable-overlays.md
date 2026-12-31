---
title: Allow buildings on certain overlays
category: feature
release: 0.2.0
targets:
- type: key
  id: BuildableOver
  effect: added
- type: format
  id: save-games
  effect: changed
credit: [ZivDero, Rampastring]
---

Players and the AI can place buildings on an overlay with [`BuildableOver=yes`](/keys/buildableover/). The land type of the cell still has to allow buildings, and the setting has no effect on walls.
