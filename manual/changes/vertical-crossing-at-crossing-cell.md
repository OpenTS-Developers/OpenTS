---
title: Spring tags with both crossing events where the lines cross
category: fix
release: 0.3.0
targets:
- type: event
  id: TEVENT_CROSS_VERTICAL
  effect: changed
- type: system
  id: trigger-springing
  effect: changed
credit:
- JoyfulShush
---

An infantryman or vehicle that finishes a move onto a cell where a horizontal and a vertical line cross now springs tags with both crossing events. Previously, the game checked for the vertical crossing only if the last cell of the map row also lay on a vertical line. Most moves onto a crossing therefore sprang tags only with the horizontal event. The cell the infantryman or vehicle enters now determines the vertical crossing.
