---
title: Allow ships and base defenses to have their own build queues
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

With the new [production categories](/systems/production/#production-categories), players can build a ship and another vehicle at the same time, or a base defense and another building:

- **Ships:** vehicles with [`Naval=yes`](/keys/naval/#scope-unittype) have their own queue, and are built in vehicle factories that also have [`Naval=yes`](/keys/naval/#scope-buildingtype).
- **Base defenses:** buildings with [`ProductionCategory=Defense`](/keys/productioncategory/) have their own queue in the Construction Yard.
- **Your own categories:** you can add more in [`[ProductionCategories]`](/formats/rules-registries/#production-categories).

[`FactoryCategories`](/keys/factorycategories/) sets which categories a factory builds, and it can be more than one. Each category can have a primary factory, and the same factory can be the primary factory for several categories.

The AI also builds ships at the same time as other vehicles. Its Construction Yards build defenses and other buildings one after another, unless they have [`AIParallelProduction=yes`](/keys/aiparallelproduction/). In [`AISharedQueues`](/keys/aisharedqueues/), a category of your own is written as `Vehicle:Hover`.

Without these settings, only one thing changes: the AI now chooses a unit to build only while it has a finished factory for it. Before, it could choose one earlier and start it when the factory was built.
