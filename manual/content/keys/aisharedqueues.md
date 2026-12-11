---
key: AISharedQueues
summary: The production slots in which a computer house builds one object at a time, as a player's house does.
see_also: ["AIParallelProduction", "PlacementDelay", "ProductionCategory", "MultipleFactory", "system:production"]
when_omitted:
  kind: value
  value: ""
---

```ini title="rules.ini"
[General]
AISharedQueues=Vehicle,Infantry ; one vehicle and one infantryman at a time
```

In each production slot listed here, a computer house builds one object at a time, no matter how many factories it owns for the slot. A finished vehicle, aircraft or infantryman leaves through the primary factory, or through another factory that can build it, and a finished structure is placed through a construction yard. With the example above, a computer house that owns six war factories builds one vehicle at a time, and the extra factories affect only its build time, through [`MultipleFactory`](/keys/multiplefactory/). In a slot not listed here, every idle factory of the computer house builds an object of its own. Whether one factory that builds several categories builds in all of them at once depends on [`AIParallelProduction`](/keys/aiparallelproduction/) on its type. See [Computer production](/systems/production/#computer-production).

A name is a kind, optionally followed by a colon and a [production category](/keys/productioncategory/). A kind alone stands for its `Default` category.

| Name | Production slot |
| --- | --- |
| `Infantry` | Infantry in the `Default` category |
| `Vehicle` | Vehicles in the `Default` category |
| `Aircraft` | Aircraft in the `Default` category |
| `Building` | Structures in the `Default` category |
| `Vehicle:Naval`, or `Naval` alone | Vehicles in the `Naval` category |
| `Building:Defense`, or `Defense` alone | Structures in the `Defense` category |
| A kind and a category, such as `Vehicle:Hover` | That kind in that category, which may be one that [`[ProductionCategories]`](/formats/rules-registries/#production-categories) adds |

Separate names with commas. Case and spaces around a name do not matter, but write no spaces around the colon. An unknown name is ignored and noted in the debug log. A map that sets the key replaces the whole list from `rules.ini`, so an empty `AISharedQueues=` in a map turns shared production off.

The key does not affect a player's house.
