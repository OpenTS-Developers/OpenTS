---
title: Vehicles can be icebreakers, and normal ships no longer break ice
category: feature
release: 0.3.0
targets:
- type: key
  id: Icebreaker
  effect: added
- type: key
  id: IceBreakingWeight
  effect: changed
- type: key
  id: IceCrackingWeight
  effect: changed
credit: [ZivDero]
---

A vehicle with [`Icebreaker=yes`](/keys/icebreaker/) breaks the ice that it drives over, regardless of its `Weight`.

Other vehicles with `MovementZone=Water` or `WaterBeach` no longer break or crack ice, even if they are heavy enough. None of the original vehicles has one of these movement zones. For all others, [`IceBreakingWeight`](/keys/icebreakingweight/) and [`IceCrackingWeight`](/keys/icecrackingweight/) work as before.
