---
title: Fix a freeze when a line ends in the top left corner of the screen
category: fix
release: 0.3.0
targets:
- type: system
  id: action-lines
  effect: changed
credit:
- ZivDero
- tomsons26
- Rampastring
---

The game could freeze when it drew a line, such as an [action line](/systems/action-lines/), from outside the visible part of the map to exactly its top left corner.

tomsons26 and Rampastring are credited for the Vinifera fix that this follows.
