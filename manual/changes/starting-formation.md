---
title: Starting units are placed farther from the MCV and no longer move at the start
category: feature
release: 0.2.0
targets:
- type: system
  id: starting-forces
  effect: changed
credit: [ZivDero, CCHyper]
---

The random [starting units](/systems/starting-forces/#starting-units) are now placed about three cells or more from the starting position, and don't move from there. Before, they were placed as close as one cell from the starting position, and human players' units then moved another cell outward, so they were still moving around the MCV when the match began.

The MCV is placed as before, on the starting position or on the nearest cell with enough room. If Bases is turned off or the MCV couldn't be placed on the starting position, the first random unit is placed there if possible.

With the same seed, the units now start in different places than they did in earlier versions.

CCHyper wrote the Vinifera version that this is based on.
