---
key: AISharedQueues
summary: What the AI only builds one at a time, regardless of how many factories it has.
section: ai-base-building#production
see_also: ["AIParallelProduction", "PlacementDelay", "ProductionCategory", "MultipleFactory", "system:production"]
when_omitted:
  kind: value
  value: ""
---

More factories then only change the build time, by [`MultipleFactory`](/keys/multiplefactory/), as for players. You can use these names, separated by commas:

| Name | One at a time |
| --- | --- |
| `Infantry` | Infantry, except in other categories |
| `Vehicle` | Vehicles, except those in other categories, such as ships |
| `Aircraft` | Aircraft, except in other categories |
| `Building` | Buildings, except those in other categories, such as `Defense` |
| `Naval` | Vehicles in the category `Naval` |
| `Defense` | Buildings in the category `Defense` |
| `Vehicle:Hover` | Vehicles in the category `Hover` |

Your own [production categories](/systems/production/#production-categories) need `Infantry:`, `Vehicle:`, `Aircraft:` or `Building:` in front. Don't write spaces around the colon. A map that sets this list replaces all names from `rules.ini`. A name that doesn't exist is ignored and noted in the [debug log](/using/debug-logging/).
