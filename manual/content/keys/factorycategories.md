---
key: FactoryCategories
summary: Production categories that a factory builds.
section: production#production-categories
see_also: ["ProductionCategory", "Factory", "AIParallelProduction"]
when_omitted:
  kind: context-dependent
  note: "`Naval` for a vehicle factory with `Naval=yes`, `Default` and `Defense` for a Construction Yard, and `Default` for all other factories."
---

The list replaces the default, so enter `Default` too if the factory should still build everything else.

The factory still builds only the units or buildings that its [`Factory`](/keys/factory/) allows.
