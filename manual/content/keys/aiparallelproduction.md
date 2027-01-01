---
key: AIParallelProduction
summary: Lets a factory of the AI build one thing for each of its production categories at the same time.
section: ai-base-building#production
see_also: ["FactoryCategories", "AISharedQueues", "system:production"]
when_omitted:
  kind: value
  value: "no"
---

A Construction Yard has the categories `Default` and `Defense`. To let the AI build base defenses and other buildings at the same time, put the defenses into `Defense`:

```ini title="rules.ini"
[GACNST]            ; Construction Yard, GDI and Nod
AIParallelProduction=yes

[NALASR]            ; Laser Turret
ProductionCategory=Defense
```

`IsBaseDefense=yes` alone doesn't change the category.

`AIParallelProduction` has no effect in these cases:

- The factory only has one [production category](/keys/factorycategories/).
- All of its categories are in [`AISharedQueues`](/keys/aisharedqueues/).
- The factory is a Construction Yard, and the AI has a [base plan from a map](/systems/ai-base-building/#base-plans-in-maps). It builds these buildings one after another.
- The factory belongs to a player.
