---
title: Fix new units driving to a rally point in the shroud that they can't be ordered to
category: fix
release: 0.2.0
targets:
- type: system
  id: production
  effect: changed
- type: key
  id: MoveToShroud
  effect: changed
- type: key
  id: AllowShroudedSubteranneanMoves
  effect: changed
credit: [ZivDero, dkeeton]
---

A player's new units now ignore a rally point under the shroud if they can't be ordered into it. They leave the factory as if there were no rally point. Once the player has explored the place, new units go there again.

This applies to units with [`MoveToShroud=no`](/keys/movetoshroud/), and to subterranean units unless [`AllowShroudedSubteranneanMoves=yes`](/keys/allowshroudedsubteranneanmoves/) is set.

dkeeton is credited for the ts-patches patch this follows, which rejected such a rally point at the cursor instead and exempted every barracks.
