---
title: Add naval and defense production
category: feature
release: 0.3.0
targets:
- type: key
  id: ProductionCategory
  effect: added
- type: key
  id: Naval
  effect: added
- type: key
  id: FactoryCategories
  effect: added
- type: key
  id: AIParallelProduction
  effect: added
- type: system
  id: production
  effect: changed
- type: system
  id: ai-team-production
  effect: changed
credit:
- ZivDero
---

A player can now build a naval vehicle while building another vehicle, and a defense while building another structure. A vehicle type with the new `Naval=yes` key is built only at a vehicle factory that also sets `Naval=yes`, and `ProductionCategory=Defense` gives a structure type its own queue at the construction yard. A computer house builds naval vehicles alongside its other vehicles, and its construction yards build defenses after other structures, or alongside them with the new `AIParallelProduction=yes` on the yard's type. The new `FactoryCategories=` on a factory type lists the categories it builds, so one factory can build several, and a factory is primary separately for each category it builds. The new `[ProductionCategories]` section adds categories of its own, and `AISharedQueues=` names a slot as a kind and category, such as `Vehicle:Hover`. Rules that use neither key build as before, except that a computer house now chooses a vehicle, infantry type or aircraft only while it owns a finished factory that can build it. Before, it could choose one with no such factory and start it once the factory was built.
