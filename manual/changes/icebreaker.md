---
title: Add icebreakers and stop other ships breaking ice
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

A vehicle with the new `Icebreaker=yes` breaks the ice around every cell it reaches, whatever its `Weight`. A vehicle whose `MovementZone` is `Water` or `WaterBeach` and that is not an icebreaker no longer breaks or cracks ice, however heavy it is. Other vehicles still break or crack ice by weight. No stock vehicle type uses either movement zone.
