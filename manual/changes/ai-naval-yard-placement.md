---
title: Allow the AI to build naval yards and ships
category: feature
release: 0.3.0
targets:
- type: key
  id: AINavalYardAdjacency
  effect: added
- type: key
  id: AINavalYardMinimumWater
  effect: added
- type: system
  id: ai-base-building
  effect: changed
credit: [ZivDero]
---

The AI now looks for a place on the coast for buildings with `WaterBound=yes`. Before, it looked for one on land, as for any other building. One side of the [naval yard](/systems/ai-base-building/#naval-yards) has to be open to the water. [`AINavalYardAdjacency`](/keys/ainavalyardadjacency/) sets how far it can be from the AI's other buildings, and [`AINavalYardMinimumWater`](/keys/ainavalyardminimumwater/) how many cells of connected water it needs. Without a suitable place, the AI goes on with its base and looks again after the time in [`PlacementDelay`](/keys/placementdelay/).

The AI's new ships now go to a reachable cell in the water near the base. Before, they were sent to a cell on land.
