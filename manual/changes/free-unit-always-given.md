---
title: Fix missing free units when players pay less for a building
category: fix
release: 0.2.0
targets:
- type: key
  id: FreeUnit
  effect: changed
credit: [ZivDero, dkeeton]
---

Players didn't get the [`FreeUnit`](/keys/freeunit/) of a building if they had paid too little for it, for example because of a low cost multiplier. What they paid had to be more than the `Cost` of the building minus the cost of the unit. Now everyone gets the unit when the buildup ends, or its price if there is no room for it.

dkeeton is credited for the ts-patches change this follows.
