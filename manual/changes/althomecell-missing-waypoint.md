---
title: Fix the starting view of missions without the waypoint from AltHomeCell
category: fix
release: 0.3.0
targets:
- type: key
  id: AltHomeCell
  effect: changed
- type: key
  id: HomeCell
  effect: changed
credit:
- JoyfulShush
- ZivDero
---

If the map didn't have the waypoint from [`AltHomeCell`](/keys/althomecell/), the view normally started near the edge of the map. Now it starts in the middle, as it already did for [`HomeCell`](/keys/homecell/).

A number that can't be a waypoint, such as `-1`, has the same effect now. Before, the game could crash.
