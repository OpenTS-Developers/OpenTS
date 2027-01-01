---
title: Fix laser fences destroying units in other cells
category: fix
release: 0.3.0
targets:
- type: system
  id: laser-fences
  effect: changed
credit:
- JoyfulShush
---

If a tag for [Crosses Horizontal Line](/mapping/events/tevent-cross-horizontal/) was in the same row of cells, a unit that wasn't fully cloaked could be destroyed by a [laser fence](/systems/walls-and-gates/#laser-fences) at the far end of the row. It could also survive in a cell with a fence that was switched on. Now a fence destroys the units that move into its own cell.
