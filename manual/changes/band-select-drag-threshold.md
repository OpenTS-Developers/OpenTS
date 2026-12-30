---
title: The selection box uses the drag distance of Windows
category: fix
release: 0.2.0
targets:
- type: system
  id: band-selection
  effect: changed
credit: [ZivDero, dkeeton]
---

The [selection box](/systems/band-selection/#selection-box) now starts when the mouse pointer has moved farther than the drag distance of Windows, horizontally or vertically. Before, it always started after more than four pixels. On a normal display, the Windows distance is four pixels too, but the scaling of the display and the settings of Windows can change it.
