---
title: Fix crashes and randomly revealed areas because of a negative sight range
category: fix
release: 0.2.0
targets:
- type: key
  id: AttackingAircraftSightRange
  effect: changed
- type: system
  id: map-visibility
  effect: changed
credit: [ZivDero, Rampastring]
---

A negative sight range, such as in [`AttackingAircraftSightRange`](/keys/attackingaircraftsightrange/), could reveal any area of the map or crash the game. Now a sight range of `0` or less doesn't reveal anything.

Rampastring wrote the Vinifera fix that this is based on.
