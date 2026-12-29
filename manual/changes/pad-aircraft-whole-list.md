---
title: Fix crashes with fewer than two aircraft in PadAircraft
category: fix
release: 0.2.0
targets:
- type: key
  id: PadAircraft
  effect: changed
credit: [ZivDero]
---

With an empty [`PadAircraft`](/keys/padaircraft/), the game crashed. With only one aircraft in the list, it could crash or calculate a wrong cost for the landing pad. Now the list can have any length. If it is empty, landing pads come without a [free aircraft](/systems/aircraft-operations/#free-aircraft).

The [repair cost of the pad](/keys/separateaircraft/) can depend on the average cost of the listed aircraft. This is now the average of the whole list. Before, it was always that of the first two.
