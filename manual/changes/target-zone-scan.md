---
title: Let units choose targets outside their movement zone
category: feature
release: 0.3.0
targets:
- type: key
  id: TargetZoneScan
  effect: added
credit: [ZivDero, Rampastring]
---

A vehicle or infantryman scanning the whole map for a target skipped every target in a movement zone it could not reach, so a boat ignored structures on the shore. The new `TargetZoneScan=` key on a unit type accepts such a target always with `Any`, or with `InRange` when the unit's weapon reaches it from a cell the unit can reach. The default, `Same`, keeps the old behavior for these scans. Team script actions that send a team to a building of a given type also apply each member's value.
