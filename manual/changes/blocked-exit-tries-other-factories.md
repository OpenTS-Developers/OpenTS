---
title: Finished units come out of another factory if theirs is blocked
category: fix
release: 0.3.0
targets:
- type: system
  id: production
  effect: changed
- type: key
  id: WeaponsFactory
  effect: changed
credit: [ZivDero, Rampastring]
---

If a finished vehicle or infantry unit can't leave its factory yet, it now comes out of the nearest other factory of the player that can build it and has a free exit. It then goes to the [rally point](/systems/production/#rally-points) of that factory. This happens when a war factory or barracks is still letting out the previous unit, and when all cells next to a factory are occupied. Before, only units from a busy war factory did this, and only if there was a free war factory of exactly the same type. A ship waited at a busy naval yard even if a naval yard of another type was free.

The AI does the same with its factories that aren't building anything and have no finished unit waiting. If none of them is free, it waits for the time in [`PlacementDelay`](/keys/placementdelay/).

Infantry that a map brings as reinforcements out of a war factory doesn't use another war factory anymore. If the war factory is still letting out a vehicle, this infantry doesn't appear. Before, that only happened if the house had no other free war factory of the same type.

Rampastring wrote the Vinifera change that this is based on.
