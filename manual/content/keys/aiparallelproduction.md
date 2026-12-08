---
key: AIParallelProduction
summary: Whether a computer house's factory of this type builds in all its production categories at the same time.
see_also: ["FactoryCategories", "AISharedQueues", "system:production"]
when_omitted:
  kind: value
  value: "no"
---

```ini title="rules.ini"
[GACNST]         ; a BuildingType registered in [BuildingTypes]
AIParallelProduction=yes ; build a defense alongside another structure
```

With `AIParallelProduction=yes`, a computer house's factory of this type builds one object of its own in each [production category](/keys/productioncategory/) it builds, at the same time. With `no`, it builds one object of its own at a time. When it is idle, it starts the first category for which its house has chosen an object, in the order `Default`, `Naval`, `Defense`, then the categories [`[ProductionCategories]`](/formats/rules-registries/#production-categories) adds in list order. A factory holding a finished object that it cannot let out yet starts nothing else either.

The key matters only for a factory that builds more than one category: a construction yard, or a factory whose [`FactoryCategories=`](/keys/factorycategories/) lists several. Separate factories always build at the same time. It does not affect a category that [`AISharedQueues`](/keys/aisharedqueues/) lists, where the house builds one object at a time for all its factories, or a player's house. [Computer production](/systems/production/#computer-production) describes the rest.
